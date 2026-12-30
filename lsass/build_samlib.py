#!/usr/bin/env python3
"""Build Windows XP SP1 PowerPC samlib.dll (SAM RPC client library)."""

from __future__ import annotations

import argparse
from pathlib import Path
import shlex
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = ROOT / "out"
SRC = OUT / "src"
GEN = OUT / "gen"
LIB = OUT / "lib"
OBJ = HERE / "obj_samlib"
XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM = Path("/opt/llvm-ppc-nt/bin")

sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(HERE))
from build_security_deps import parse_def_exports, verify_dll
from idl import generate as generate_idl
from sources import stage_component


def esc(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return shlex.join(flags).replace("$", "$$")


def build(jobs: int, clean: bool) -> int:
	if clean and OBJ.exists():
		shutil.rmtree(OBJ)
	OBJ.mkdir(parents=True, exist_ok=True)

	idl_gen = generate_idl()
	stage_component(ROOT, XP, "win32-headers")
	lsasrv_layer = stage_component(ROOT, XP, "lsasrv", subtrees=["ds/security/base/lsa/server"]) if any(
		(ROOT / kind / "lsasrv").is_dir() for kind in ("patches", "overlays")
	) else None
	has_layer = any((ROOT / kind / "samlib").is_dir() for kind in ("patches", "overlays"))
	layer = stage_component(ROOT, XP, "samlib") if has_layer else None
	layer_deps = [OUT / "components/win32-headers.layers"]
	if lsasrv_layer is not None:
		layer_deps.append(OUT / "components/lsasrv.layers")
	if layer is not None:
		layer_deps.append(OUT / "components/samlib.layers")

	def resolve(rel: str) -> Path:
		for lyr in (layer, lsasrv_layer):
			if lyr is not None:
				cand = lyr / rel
				if cand.exists():
					return cand
		return XP / rel

	includes = [
		idl_gen,
		XP / "ds/ds/src/sam/client",
		XP / "ds/ds/src/sam",
		XP / "ds/ds/src/sam/inc",
		XP / "ds/ds/src/sam/idl",
		XP / "ds/security/common/wxlpc/inc",
		XP / "ds/security/common/wxlpc/client",
		XP / "ds/security/inc",
		XP / "ds/inc",
		XP / "com/inc",
		GEN / "inc",
		SRC / "base/ntos/inc",
		SRC / "public/internal/base/inc",
		XP / "public/internal/ds/inc",
		XP / "public/internal/ds/inc/crypto",
		XP / "public/internal/com/inc",
		XP / "public/internal/net/inc",
		OUT / "components/win32-headers/@prepared/public/sdk/inc",
		SRC / "public/sdk/inc",
		SRC / "public/sdk/inc/crt",
		SRC / "public/oak/inc",
		XP / "public/sdk/inc",
		XP / "public/sdk/inc/crt",
	]

	flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603",
		"-mhard-float",
		"-std=gnu89",
		"-fcommon",
		"-fno-builtin",
		"-fno-strict-aliasing",
		"-ftrivial-auto-var-init=zero",
		"-fasync-exceptions",
		"-ffunction-sections",
		"-fdata-sections",
		"-O2",
		"-D_WIN32_WINNT=0x0501",
		"-DWINVER=0x0501",
		"-DNTDDI_VERSION=0x05010100",
		"-DWIN32=100",
		"-DWINNT=1",
		"-DPPC=1",
		"-D_PPC_=1",
		"-D_M_PPC",
		"-DDEVL=1",
		"-D_NTSDK",
		"-DFPO=1",
		"-DLANGUAGE_C",
		"-DUNICODE",
		"-D_UNICODE",
		"-DRPC_NO_WINDOWS_H",
		"-D__stdcall=",
		"-D__cdecl=",
		"-D__fastcall=",
		"-Werror=jump-seh-finally",
		"-Wno-pragma-pack",
		"-Wno-nonportable-include-path",
		"-Wno-microsoft-anon-tag",
		"-Wno-ignored-attributes",
		"-Wno-unknown-pragmas",
		"-Wno-visibility",
		"-Wno-comment",
		"-Wno-macro-redefined",
		"-Wno-writable-strings",
		"-Wno-ignored-pragma-intrinsic",
		"-Wno-incompatible-pointer-types",
		"-Wno-incompatible-function-pointer-types",
		"-Wno-int-conversion",
		"-Wno-implicit-function-declaration",
		"-Wno-implicit-int",
		"-Wno-return-type",
		"-Wno-extra-tokens",
		*[f"-I{d}" for d in includes],
	]

	sources = [
		resolve("ds/ds/src/sam/client/bind.c"),
		resolve("ds/ds/src/sam/client/dllentry.c"),
		resolve("ds/ds/src/sam/client/password.c"),
		resolve("ds/ds/src/sam/client/wrappers.c"),
		resolve("com/rpcutil/client.c"),
		resolve("com/rpcutil/midluser.c"),
		resolve("ds/security/common/wxlpc/client/wxcli.c"),
		resolve("ds/security/common/wxlpc/client/rng.c"),
		idl_gen / "samrpc_c.c",
		HERE / "samlib_stubs.c",
		ROOT / "ksecdd/rsa32k.c",
	]

	samlib_def = resolve("ds/ds/src/sam/client/samlib.def")
	out_dll = OUT / "samlib.dll"
	out_lib = LIB / "samlib.lib"

	lines = [
		"ninja_required_version = 1.5",
		f"cflags = {qflags(flags)}",
		"rule cc",
		f"  command = {LLVM}/clang $cflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule rc",
		f"  command = {LLVM}/llvm-rc /C 1252 /I{esc(XP / 'ds/ds/src/sam/client')} "
		f"/I{esc(SRC / 'public/sdk/inc')} /I{esc(SRC / 'public/sdk/inc/crt')} /I{esc(SRC / 'public/oak/inc')} "
		f"/D_PPC_=1 /DPPC=1 /DWINNT=1 /U_WIN64 /FO$out $in",
		"  description = RC $out",
		"rule link",
		f"  command = {LLVM}/lld-link /machine:ppc /nodefaultlib /dll /opt:ref /errorlimit:0 "
		f"/subsystem:windows,5.01 /version:5.01 /base:0x75E00000 /entry:InitializeDll "
		f"/dynamicbase:no /nxcompat:no /tsaware:no /merge:.reldata=.rdata "
		f"/def:{esc(samlib_def)} /implib:{esc(out_lib)} /out:$out $in",
		"  description = LINK $out",
	]

	dep_str = " | " + " ".join(esc(d) for d in layer_deps)
	objs: list[Path] = []
	for src in sources:
		obj = OBJ / f"{src.stem}.obj"
		lines.append(f"build {esc(obj)}: cc {esc(src)}{dep_str}")
		objs.append(obj)

	rc_obj = OBJ / "sam_rev.res"
	lines.append(f"build {esc(rc_obj)}: rc {esc(resolve('ds/ds/src/sam/client/sam_rev.rc'))}")
	objs.append(rc_obj)

	libs = [LIB / n for n in ("rpcrt4.lib", "advapi32.lib", "user32.lib", "kernel32.lib", "msvcrt.lib", "ntdll.lib", "libcntpr.lib")]
	lines.append(f"build {esc(out_dll)} | {esc(out_lib)}: link {' '.join(esc(p) for p in [*objs, *libs])} | {esc(samlib_def)}")
	lines.append(f"default {esc(out_dll)}")

	(HERE / "build_samlib.ninja").write_text("\n".join(lines) + "\n")
	rc = subprocess.run(["ninja", "-f", "build_samlib.ninja", "-k", "0", "-j", str(jobs)], cwd=HERE).returncode
	if rc != 0:
		return rc
	print(f"[samlib] OK {out_dll} ({out_dll.stat().st_size:,} bytes)")
	verify_dll(out_dll, parse_def_exports(samlib_def))
	return 0


if __name__ == "__main__":
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC samlib.dll")
	parser.add_argument("-j", "--jobs", type=int, default=8)
	parser.add_argument("--clean", action="store_true")
	args = parser.parse_args()
	sys.exit(build(args.jobs, args.clean))
