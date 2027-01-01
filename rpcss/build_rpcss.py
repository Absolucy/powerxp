#!/usr/bin/env python3
"""Build the XP endpoint mapper, COM service controller and object resolver."""

from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path[:0] = [str(ROOT), str(ROOT / "tools")]
from ole32 import build_ole32 as ole
from rpcrt4 import build_rpcrt4 as rpc
from midl import generated_stub
from sources import stage_component

GEN = HERE / "gen"
OBJ = HERE / "obj"
OUT = ROOT / "out"
XP = ole.XP_ROOT
OLE = ole.OLE_SRC
RUNTIME = rpc.RPC_ROOT / "runtime"


def generate_stubs() -> None:
	raw = GEN / "midl"
	raw.mkdir(parents=True, exist_ok=True)
	for name, options in [("epmp", ["/D_SERVER_PASS_"]), ("DbgIdl", [])]:
		header = raw / (name + ".h")
		server = raw / (name + "_s.c")
		rpc.run_midl(name.lower() + ".idl", [
			*options, "/client", "none", "/header", rpc.win_path(header),
			"/sstub", rpc.win_path(server),
		], [header, server])

	# RpcSs calls its own SCM over RPC as well as serving other processes.
	files = [raw / name for name in ("scm.h", "scm_z.c", "scm_s.c")]
	ole.run_midl(OLE / "idl/internal", "scm.idl", [
		"/prefix", "cstub", "_", "/dlldata", "nul", "/proxy", "nul",
		"/header", ole.win_path(files[0]), "/cstub", ole.win_path(files[1]),
		"/sstub", ole.win_path(files[2]),
	], files)
	for src in raw.glob("*.c"):
		text = generated_stub(src, ole=True)
		# EPMP uses a pointer typedef in MIDL's non-standard lvalue casts.
		text = re.sub(r"\(\s*twr_p_t\s*\)(\w+) = 0;", r"\1 = 0;", text)
		ole.write_if_changed(GEN / src.name, text)


def shared_library() -> Path:
	"""Reuse XP's COM and RPC static libraries without linking OLE32 into RpcSs."""
	objects = [rpc.OBJ_DIR / f"dbglib_{Path(src).stem.lower()}.obj" for src in rpc.DBGLIB_SOURCES]
	for directory, tag in ole.SUBLIBS:
		if tag not in ("cmole32", "actprops", "cominc", "rot", "catalog", "uuid",
				"wx86grpa", "pubidl", "priidl", "prvidl"):
			continue
		for src in ole.parse_sources_list(directory):
			if src.name.lower() not in ("access.cxx", "objex_s.c", "remact_s.c", "lclor_s.c"):
				objects.append(ole.OBJ_DIR / f"{tag}_{src.stem.lower()}.obj")
	# Link comutil_w32new.obj alongside stub_new_array.obj so every global
	# operator new/delete/new[]/delete[] in rpcss uses g_hHeap (matching
	# objex/misc.hxx's inlined operators) instead of falling back to msvcrt.
	objects.extend(ole.OBJ_DIR / name for name in (
		"oleprx32_mega_i.obj", "gen_ole_guids.obj", "comutil_w32new.obj", "stub_new_array.obj", "cmole32_xtow.obj",
	))
	archive = OBJ / "common.lib"
	subprocess.run([rpc.LLVM_LIB, f"/out:{archive}", *objects], check=True)
	return archive


def build(jobs: int) -> None:
	for obj, builder in ((ole.OBJ_DIR / "oleprx32_mega_i.obj", "ole32/build_ole32.py"),
	                     (rpc.OBJ_DIR / "dbglib_cellutil.obj", "rpcrt4/build_rpcrt4.py")):
		if not obj.is_file():
			raise SystemExit(f"Missing {obj}. Run python3 -P {builder} first.")
	OBJ.mkdir(exist_ok=True)
	generate_stubs()
	stage = stage_component(ROOT, XP, "rpcss", subtrees=[
		"com/ole32/dcomss", "com/rpc/runtime/epmap",
	])
	dcom = stage / "com/ole32/dcomss"
	epmap = stage / "com/rpc/runtime/epmap"
	includes = [
		GEN, GEN / "midl", ole.INC_DIR, ole.INC_DIR / "fwd", ole.PATCHED_DIR / "idl", ole.IDL_GEN_DIR,
		dcom, dcom / "objex", dcom / "olescm",
		*(OLE / p for p in ("ih", "common", "common/daytona", "cs/inc", "com/inc", "com/rot",
			"actprops", "idl/public", "idl/private", "idl/internal")),
		XP / "com/inc", XP / "com/inc/ndrshared",
		rpc.PATCHED_DIR / "inc", rpc.INC_DIR / "fwd", rpc.RTIFS_GEN_DIR,
		OUT / "components/rpcrt4/com/rpc/runtime/mtrt", rpc.MTRT_SRC,
		RUNTIME / "inc", rpc.DBGLIB_SRC, rpc.CHARCONV_SRC,
		ole.MSVCRT_GEN_INC, ole.CRT_INC_DIR, OUT / "gen/inc",
		*(XP / "public/internal" / p / "inc" for p in ("com", "base", "net", "ds", "windows", "termsrv")),
		*(OUT / "src" / p for p in ("public/internal/windows/inc", "public/internal/base/inc",
			"base/inc", "public/sdk/inc", "public/sdk/inc/crt")),
		XP / "public/ddk/inc", XP / "public/sdk/inc", XP / "public/sdk/inc/crt", XP / "base/ntos/inc",
	]
	flags = [
		"--target=powerpcle-pc-windows-msvc", "-O2", "-fms-extensions", "-fms-compatibility",
		"-fms-compatibility-version=13.00", "-fasync-exceptions", "-fno-builtin",
		"-ffunction-sections", "-fdata-sections", *ole.COMMON_DEFINES, *ole.COMMON_WARNINGS,
		"-D_WINSOCKAPI_", "-DNTENV", "-DWIN32RPC", "-DNTWIN32RPC", *(f"-I{p}" for p in includes),
	]
	lines = [f"flags = {ole.qflags(flags)}"]
	for rule, cc, extra in [("cc", ole.CLANG, ole.C_ONLY_FLAGS), ("cxx", ole.CLANGXX, ole.CXX_ONLY_FLAGS)]:
		lines += [
			f"rule {rule}",
			f"  command = {cc} $flags {ole.qflags(extra)} $extra -MMD -MF $out.d -c $in -o $out",
			"  depfile = $out.d", "  deps = gcc", "  description = CC $out",
		]
	objects = []

	def compile_unit(src: Path, extra: str = "") -> None:
		obj = OBJ / f"{src.parent.name}_{src.stem}.obj"
		rule = "cc" if src.suffix == ".c" else "cxx"
		lines.append(f"build {obj}: {rule} {src} | {stage}.layers")
		if extra:
			lines.append(f"  extra = {extra}")
		objects.append(obj)

	for part in ("wrapper", "objex", "olescm"):
		for src in ole.parse_sources_list(f"dcomss/{part}/daytona"):
			extra = "-DPERUSER_REGISTRY -DOLESCM -DWX86OLE" if part == "olescm" else ""
			compile_unit(dcom / part / src.name, extra)
	for name in ("epmap.c", "worker.c", "util.c", "dbgsvr.cxx"):
		compile_unit(epmap / name)
	for name in ("epmp_s.c", "DbgIdl_s.c"):
		compile_unit(GEN / name)
	for name in ("objex_s.c", "remact_s.c", "lclor_s.c"):
		compile_unit(ole.PATCHED_DIR / "idl" / name)
	compile_unit(XP / "net/ndis/lib/ndisapi.c", f"-I{XP}/net/inc")
	compile_unit(XP / "net/ndis/lib/nthlpr.c", f"-include {OUT}/src/public/internal/base/inc/ntosp.h")
	# Unlike Ole32, RpcSs has its own ROT SID and no per-apartment OLE TLS.
	compile_unit(OLE / "common/rwlock.cxx", "-D__NOOLETLS__")
	compile_unit(OLE / "com/rot/access.cxx")
	compile_unit(HERE / "session.cxx")
	res = OBJ / "rpcss.res"
	lines += [
		"rule rc",
		f"  command = {ole.LLVM_RC} /c 1252 /I{XP}/public/sdk/inc /fo $out $in",
		f"build {res}: rc {dcom}/wrapper/dcomss.rc",
	]
	ole.write_if_changed(HERE / "build.ninja", "\n".join(lines) + "\n")
	subprocess.run(["ninja", "-C", HERE, "-k0", f"-j{jobs}"], check=True)
	output = OUT / "rpcss.dll"
	# The private Kernel32 import library includes all public symbols. Mixing
	# both libraries leaves the private imports beyond the IAT terminator.
	libs = ("rpcrt4", "advapi32", "user32", "secur32", "ws2_32", "kernl32p", "ntdll", "msvcrt")
	subprocess.run([
		ole.LLD_LINK, "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib", "/opt:ref",
		"/errorlimit:0", "/entry:_DllMainCRTStartup", "/base:0x75500000",
		f"/def:{dcom}/wrapper/dcomss.def", f"/out:{output}", f"/implib:{OUT}/lib/rpcss.lib",
		f"/map:{OUT}/rpcss.map", *objects, res, shared_library(),
		*(OUT / "lib" / (lib + ".lib") for lib in libs),
	], check=True)
	print(f"[ok] {output} ({output.stat().st_size:,} bytes)")


if __name__ == "__main__":
	parser = argparse.ArgumentParser()
	parser.add_argument("--clean", action="store_true")
	parser.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = parser.parse_args()
	if args.clean:
		for path in (GEN, OBJ):
			if path.exists():
				shutil.rmtree(path)
	build(args.j)
