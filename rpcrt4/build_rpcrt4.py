#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC rpcrt4.dll."""

from __future__ import annotations

import argparse
import os
import shlex
import subprocess
import sys
from pathlib import Path
from string import Template

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from midl import generated_stub
from sources import publish, stage_component

RPC_DIR = Path(__file__).resolve().parent
BUILD_ROOT = RPC_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
OBJ_DIR = RPC_DIR / "obj"
GEN_LOCAL_DIR = RPC_DIR / "gen"
RTIFS_GEN_DIR = GEN_LOCAL_DIR / "rtifs"
PPC_DIR = GEN_LOCAL_DIR / "ppc"
PATCHED_DIR = GEN_LOCAL_DIR / "midl"
INC_DIR = GEN_LOCAL_DIR / "include"
STUBS_DIR = RPC_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
RPC_ROOT = XP_ROOT / "com/rpc"
MTRT_SRC = RPC_ROOT / "runtime/mtrt"
DBGLIB_SRC = RPC_ROOT / "runtime/dbglib"
CHARCONV_SRC = RPC_ROOT / "runtime/charconv"
TRANS_SRC = RPC_ROOT / "runtime/trans/common"
RTIFS_SRC = RPC_ROOT / "runtime/rtifs"
DLL_SRC = RPC_ROOT / "runtime/dll"
NDR20_SRC = RPC_ROOT / "ndr20"
NDRLIB_SRC = RPC_ROOT / "ndrlib"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_DLL = OUT_DIR / "rpcrt4.dll"
OUT_IMP = LIB_DIR / "rpcrt4.lib"

MTRT_SOURCES = [
	"startsvc.c",
	"lpcclnt.cxx",
	"lpcsvr.cxx",
	"async.cxx",
	"bcache.cxx",
	"binding.cxx",
	"bitset.cxx",
	"bufapi.cxx",
	"CellHeap.cxx",
	"clntapip.cxx",
	"dcebind.cxx",
	"dcecmisc.cxx",
	"dcecmmn.cxx",
	"dcestrng.cxx",
	"dcesvr.cxx",
	"dcethunk.cxx",
	"dceuuid.cxx",
	"delaytab.cxx",
	"dgclnt.cxx",
	"dgpkt.cxx",
	"dgsvr.cxx",
	"dispatch.c",
	"eeinfo.cxx",
	"epclnt.cxx",
	"epmapper.cxx",
	"epmgmt.cxx",
	"eventwrp.cxx",
	"gc.cxx",
	"handle.cxx",
	"hashtabl.cxx",
	"hndlsvr.cxx",
	"init.cxx",
	"LinkList.cxx",
	"locks.cxx",
	"memory.cxx",
	"miscnt.cxx",
	"msgapi.cxx",
	"mutex.cxx",
	"osfclnt.cxx",
	"osfpcket.cxx",
	"osfsvr.cxx",
	"principal.cxx",
	"ProtBind.cxx",
	"queue.cxx",
	"rpcobj.cxx",
	"rpcuuid.cxx",
	"sdict.cxx",
	"sdict2.cxx",
	"secclnt.cxx",
	"sinfoapi.cxx",
	"sset.cxx",
	"svrapip.cxx",
	"svrbind.cxx",
	"svrmgmt.c",
	"swmr.cxx",
	"threads.cxx",
	"tower.cxx",
	"uuidsup.cxx",
	"util.cxx",
]

DBGLIB_SOURCES = [
	"CellUtil.cxx",
	"DbgInit.cxx",
	"DbgPrint.cxx",
	"SecName.cxx",
	"SecUtil.cxx",
	"SvrUtil.cxx",
]

TRANS_SOURCES = [
	"afd.cxx",
	"complete.cxx",
	"Cookie.cxx",
	"loader.cxx",
	"cotrans.cxx",
	"dgtrans.cxx",
	"HndlCach.cxx",
	"HTTP2.cxx",
	"HttpRTS.cxx",
	"nptrans.cxx",
	"wsload.cxx",
	"wstrans.cxx",
	"tower.cxx",
	"httptran.cxx",
	"httpreg.cxx",
	"regexp.cxx",
	"util.cxx",
	"Protocol.cxx",
	"WHttpImp.cxx",
	"ipxname.cxx",
]

NDR20_SOURCES = [
	"async.cxx",
	"asyncu.cxx",
	"attack.cxx",
	"auxilary.cxx",
	"bufsize.cxx",
	"cltcall.cxx",
	"cvtf.cxx",
	"cvtg.cxx",
	"cvtglo.cxx",
	"cvtibm.cxx",
	"endian.cxx",
	"factory.cxx",
	"free.cxx",
	"fullptr.cxx",
	"global.cxx",
	"hndl.cxx",
	"iid.cxx",
	"memsize.cxx",
	"misc.cxx",
	"mrshl.cxx",
	"mrshlp.cxx",
	"pickle.cxx",
	"pipes.cxx",
	"proxy.cxx",
	"registry.cxx",
	"rpcssm.cxx",
	"sh.cxx",
	"srvcall.cxx",
	"srvout.cxx",
	"stream.cxx",
	"stub.cxx",
	"tiutil.cxx",
	"typeinfo.cxx",
	"udt.cxx",
	"unmrshl.cxx",
	"relmrl.cxx",
	"unmrshlp.cxx",
	"mulsyntx.cxx",
	"pointerq.cxx",
]

NDRLIB_SOURCES = [
	"ccontext.cxx",
	"CtxColl.cxx",
	"scontext.cxx",
	"charconv.cxx",
	"dataconv.cxx",
	"intconv.cxx",
	"floatc.cxx",
	"help.c",
]

RTIFS_C_SOURCES = [
	"conv_c.c",
	"conv_s.c",
	"convc_c.c",
	"convc_s.c",
	"DbgIdl_c.c",
	"EEInfo_c.c",
	"epmp_c.c",
	"mgmt_c.c",
	"mgmt_s.c",
	"mqmgr_c.c",
]

COMMON_DEFINES = [
	"-D_M_PPC",
	"-D_PPC_=1",
	"-DWIN32=100",
	"-D_WIN32=1",
	"-DWINNT=1",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-D_WIN32_IE=0x0600",
	"-DNT",
	"-DNTENV",
	"-DWIN32RPC",
	"-DNTWIN32RPC",
	"-D_RPCRT4_",
	"-DMSWMSG",
	"-DSTD_CALL",
	"-DCONDITION_HANDLING=1",
	"-DNT_INST=0",
	"-DDEVL=1",
	"-DNDEBUG=1",
	"-D__RPC_WIN32__",
]

COMMON_WARNINGS = [
	"-Wno-pragma-pack",
	"-Wno-ignored-attributes",
	"-Wno-ignored-pragma-intrinsic",
	"-Wno-unknown-pragmas",
	"-Wno-microsoft-include",
	"-Wno-microsoft-anon-tag",
	"-Wno-microsoft-enum-value",
	"-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-template",
	"-Wno-microsoft-cast",
	"-Wno-nonportable-include-path",
	"-Wno-macro-redefined",
	"-Wno-parentheses",
	"-Wno-unused-value",
	"-Wno-unused-variable",
	"-Wno-unused-function",
	"-Wno-pointer-sign",
	"-Wno-int-conversion",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-implicit-function-declaration",
	"-Wno-implicit-int",
	"-Wno-return-type",
	"-Wno-comment",
	"-Wno-uninitialized",
	"-Wno-sometimes-uninitialized",
	"-Wno-enum-conversion",
	"-Wno-writable-strings",
	"-Wno-c++11-narrowing",
	"-Wno-delete-incomplete",
	"-Wno-invalid-offsetof",
	"-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations",
	"-Wno-switch",
	"-Wno-register",
	"-Wno-microsoft-goto",
	"-Wno-format-security",
	"-Wno-extra-tokens",
	"-Wno-invalid-source-encoding",
	"-Wno-tautological-compare",
	"-Wno-logical-op-parentheses",
	"-Wno-bitwise-op-parentheses",
	"-Wno-invalid-token-paste",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = ["-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation", "-fno-threadsafe-statics", "-Xclang", "-fno-wchar"]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.is_symlink():
		path.unlink()
	if path.exists() and path.read_text(errors="replace") == text:
		return
	path.write_text(text)


_CI_CACHE: dict[Path, dict[str, Path]] = {}


def resolve_ci(directory: Path, name: str) -> Path:
	p = directory / name
	if p.exists():
		return p
	idx = _CI_CACHE.get(directory)
	if idx is None:
		idx = {c.name.lower(): c for c in directory.iterdir()} if directory.exists() else {}
		_CI_CACHE[directory] = idx
	hit = idx.get(name.lower())
	if hit is None:
		raise FileNotFoundError(f"Missing source {name} in {directory}")
	return hit


def win_path(p: Path) -> str:
	return "Z:" + str(p.resolve()).replace("/", "\\")


def run_midl(idl_name: str, extra_args: list[str], outputs: list[Path]) -> None:
	if all(p.exists() for p in outputs):
		return
	RTIFS_GEN_DIR.mkdir(parents=True, exist_ok=True)
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	cmd = [
		"wine",
		str(XP_ROOT / "tools/x86/midl.exe"),
		"/env", "win32",
		"/Os",
		"/c_ext",
		"/ms_ext",
		"/oldnames",
		"/DNTENV",
		"/D_M_PPC",
		"/D_PPC_=1",
		"/DWIN32",
		"/D_WIN32",
		"/I", "..\\mtrt",
		"/I", win_path(XP_ROOT / "public/sdk/inc"),
		"/I", win_path(XP_ROOT / "public/internal/base/inc"),
		*extra_args,
		idl_name,
	]
	print(f"[midl] {idl_name}")
	r = subprocess.run(cmd, cwd=RTIFS_SRC, env=env, capture_output=True, text=True)
	if r.returncode != 0:
		sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
		raise SystemExit(f"midl failed for {idl_name}")


def generate_rtifs() -> None:
	g = RTIFS_GEN_DIR
	run_midl("nbase.idl", ["/server", "none", "/client", "none", "/header", win_path(g / "nbase.h")], [g / "nbase.h"])
	run_midl("mgmt.idl", ["/prefix", "client", "_", "/header", win_path(g / "mgmt.h"), "/cstub", win_path(g / "mgmt_c.c"), "/sstub", win_path(g / "mgmt_s.c")], [g / "mgmt.h", g / "mgmt_c.c", g / "mgmt_s.c"])
	run_midl("conv.idl", ["/prefix", "client", "_", "/header", win_path(g / "conv.h"), "/cstub", win_path(g / "conv_c.c"), "/sstub", win_path(g / "conv_s.c")], [g / "conv.h", g / "conv_c.c", g / "conv_s.c"])
	run_midl("convc.idl", ["/prefix", "client", "_", "/header", win_path(g / "convc.h"), "/cstub", win_path(g / "convc_c.c"), "/sstub", win_path(g / "convc_s.c")], [g / "convc.h", g / "convc_c.c", g / "convc_s.c"])
	run_midl("epmp.idl", ["/D_CLIENT_PASS_", "/server", "none", "/header", win_path(g / "epmp.h"), "/cstub", win_path(g / "epmp_c.c")], [g / "epmp.h", g / "epmp_c.c"])
	run_midl("mqmgr.idl", ["/server", "none", "/header", win_path(g / "mqmgr.h"), "/cstub", win_path(g / "mqmgr_c.c")], [g / "mqmgr.h", g / "mqmgr_c.c"])
	run_midl("dbgidl.idl", ["/server", "none", "/header", win_path(g / "DbgIdl.h"), "/cstub", win_path(g / "DbgIdl_c.c")], [g / "DbgIdl.h", g / "DbgIdl_c.c"])
	run_midl("eeinfo.idl", ["/server", "none", "/header", win_path(g / "EEInfo.h"), "/cstub", win_path(g / "EEInfo_c.c")], [g / "EEInfo.h", g / "EEInfo_c.c"])


def generate_ppc_ndr20(ppc: Path) -> None:
	"""Generate forwarding thunks and the stubless dispatch table for COM slots 3..511."""
	PPC_DIR.mkdir(parents=True, exist_ok=True)
	forward = Template((ppc / "forward.s.in").read_text())
	stub = Template((ppc / "stubless.s.in").read_text())
	methods = range(3, 512)
	fwd = "".join(forward.substitute(symbol=f"NdrProxyForwardingFunction{n}", offset=n * 4) for n in methods)
	stubs = "".join(stub.substitute(symbol=f"ObjectStublessClient{n}", index=n) for n in methods)
	write_if_changed(PPC_DIR / "forward.s", "\t.text\n" + fwd)
	write_if_changed(PPC_DIR / "stubless.s", (ppc / "invoke.s").read_text() + stubs)
	publish(ppc / "stblsclt.cxx", PPC_DIR / "stblsclt.cxx")
	decls = "".join(f"void ObjectStublessClient{n}(void);\n" for n in methods)
	entries = "".join(f"    (void *)ObjectStublessClient{n},\n" for n in range(3, 128))
	write_if_changed(PPC_DIR / "stubdecls.inc", decls)
	write_if_changed(PPC_DIR / "stubtable.inc", entries)


def stage_overlays() -> tuple[Path, Path]:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	pinc = PATCHED_DIR / "inc"
	finc = INC_DIR / "fwd"
	pinc.mkdir(parents=True, exist_ok=True)
	finc.mkdir(parents=True, exist_ok=True)

	# Preprocess rpcrt4.src -> rpcrt4.def
	pub_def = GEN_LOCAL_DIR / "rpcrt4.def"
	cmd = [
		str(CLANG), "-E", "-P", "-x", "c",
		"-DWINNT=1", "-D_M_PPC", "-D_PPC_=1",
		"-DEXPORT_RT", "-DEXPORT_NDR",
		str(DLL_SRC / "rpcrt4.src"),
	]
	r = subprocess.run(cmd, capture_output=True, text=True, check=True)
	lines = [l for l in r.stdout.splitlines() if l.strip() and not l.strip().startswith(";")]
	write_if_changed(pub_def, "\n".join(lines) + "\n")

	shared = stage_component(BUILD_ROOT, XP_ROOT, "com-headers")
	publish(shared / "public/sdk/inc/ndr64types.h", pinc / "ndr64types.h")
	layer = stage_component(BUILD_ROOT, XP_ROOT, "rpcrt4", subtrees=[
		"com/rpc/runtime/mtrt", "com/rpc/ndr20",
	])
	generate_ppc_ndr20(layer / "ppc")
	rpc = layer / "com/rpc"
	for name in ("tokntbl.h", "ndr64tkn.h"):
		publish(rpc / "midl/inc" / name, pinc / name)
	for name in ("rpctrans.hxx", "swmr.hxx", "threads.hxx", "mutexwrp.hxx", "hndlsvr.hxx", "dgpkt.hxx"):
		publish(rpc / "runtime/mtrt" / name, pinc / name)

	for name in RTIFS_C_SOURCES:
		p = resolve_ci(RTIFS_GEN_DIR, name)
		write_if_changed(PATCHED_DIR / "rtifs" / p.name, generated_stub(p))

	# Generate forwarding headers for mixed-case #include names on Linux (pinc wins)
	hdr_dirs = [
		pinc,
		MTRT_SRC,
		RPC_ROOT / "runtime/inc",
		RPC_ROOT / "runtime/trans",
		TRANS_SRC,
		CHARCONV_SRC,
		DBGLIB_SRC,
		NDRLIB_SRC,
		RTIFS_GEN_DIR,
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/internal/base/inc",
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "public/internal/ds/inc",
		XP_ROOT / "public/internal/com/inc",
	]
	hdr_map: dict[str, Path] = {}
	for d in hdr_dirs:
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in {".h", ".hxx", ".hpp"}:
				hdr_map.setdefault(f.name.lower(), f)

	mixed_names = [
		"BitSet.hxx", "CellDef.hxx", "CellHeap.hxx", "Charconv.hxx", "CharConv.hxx",
		"CompFlag.hxx", "Cookie.hxx", "CtxColl.hxx", "DbgComn.h", "Dbg.hxx",
		"DbgIdl.h", "DbgLib.hxx", "DbgSvr.hxx", "EEInfo.h", "eeinfo.h", "EEInfo.hxx",
		"HndlCach.hxx", "HndlSvr.hxx", "Http2Log.hxx", "HttpRTS.hxx",
		"Mutex.hxx", "MutexWrp.hxx", "OsfClnt.hxx", "OsfPcket.hxx", "OSFPcket.hxx",
		"ProtBind.hxx", "Protocol.hxx", "Queue.hxx", "SContext.hxx", "SWMR.hxx",
		"WHttpImp.hxx", "WinHttp.h", "LinkList.hxx", "Http2.hxx",
	]
	for name in mixed_names:
		real = hdr_map.get(name.lower())
		if real is not None and real.name != name:
			write_if_changed(finc / name, f'#include "{real}"\n')

	return pub_def, rpc


def build(clean: bool, jobs: int) -> None:
	if clean:
		for p in [OBJ_DIR, GEN_LOCAL_DIR]:
			if p.exists():
				import shutil
				shutil.rmtree(p)

	generate_rtifs()
	def_file, rpc = stage_overlays()

	OBJ_DIR.mkdir(parents=True, exist_ok=True)

	ndr20_stage = rpc / "ndr20"
	mtrt_stage = rpc / "runtime/mtrt"
	pinc = PATCHED_DIR / "inc"
	finc = INC_DIR / "fwd"
	base_inc = [
		f"-I{pinc}",
		f"-I{finc}",
		f"-I{RTIFS_GEN_DIR}",
		f"-I{mtrt_stage}",
		f"-I{MTRT_SRC}",
		f"-I{RPC_ROOT / 'runtime/inc'}",
		f"-I{RPC_ROOT / 'runtime/trans'}",
		f"-I{TRANS_SRC}",
		f"-I{CHARCONV_SRC}",
		f"-I{DBGLIB_SRC}",
		f"-I{ndr20_stage}",
		f"-I{NDRLIB_SRC}",
		f"-I{RPC_ROOT / 'midl/inc'}",
		f"-I{RPC_ROOT / 'inc/ndrshared'}",
		f"-I{XP_ROOT / 'com/inc/ndrshared'}",
		f"-I{MSVCRT_GEN_INC}",
		f"-I{CRT_INC_DIR}",
		f"-I{GEN_DIR / 'inc'}",
		f"-I{XP_ROOT / 'public/internal/com/inc'}",
		f"-I{XP_ROOT / 'public/internal/base/inc'}",
		f"-I{XP_ROOT / 'public/internal/net/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc/crypto'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc'}",
		f"-I{SRC_DIR / 'public/internal/windows/inc'}",
		f"-I{SRC_DIR / 'public/internal/base/inc'}",
		f"-I{SRC_DIR / 'base/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'public/ddk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'base/ntos/inc'}",
	]

	base_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-O2",
		"-fms-extensions",
		"-fms-compatibility",
		"-fms-compatibility-version=13.00",
		"-fasync-exceptions",
		"-fno-builtin",
		"-ffunction-sections",
		"-fdata-sections",
		*COMMON_DEFINES,
		*COMMON_WARNINGS,
		*base_inc,
	]

	c_flags = base_flags + C_ONLY_FLAGS
	cxx_flags = base_flags + CXX_ONLY_FLAGS
	mtrt_cxx_flags = cxx_flags + ["-DUNICODE", "-D_UNICODE"]
	mtrt_c_flags = c_flags + ["-DUNICODE", "-D_UNICODE"]
	trans_cxx_flags = [f"-I{pinc}", f"-I{finc}", f"-I{TRANS_SRC}"] + mtrt_cxx_flags + ["-D_RPCTRANS_"]
	dbglib_cxx_flags = [f"-I{pinc}", f"-I{finc}", f"-I{DBGLIB_SRC}"] + mtrt_cxx_flags
	charconv_cxx_flags = [f"-I{pinc}", f"-I{finc}", f"-I{CHARCONV_SRC}"] + mtrt_cxx_flags
	asm_flags = ["--target=powerpcle-pc-windows-msvc"]

	rc_flags = [
		"/c", "1252",
		"/DWINNT=1",
		"/D_M_PPC",
		"/D_PPC_=1",
		"/DWIN32=100",
		f"/I{DLL_SRC}",
		f"/I{XP_ROOT / 'public/sdk/inc'}",
		f"/I{XP_ROOT / 'public/internal/base/inc'}",
		f"/I{XP_ROOT / 'public/ddk/inc'}",
	]

	layout = esc(str(OUT_DIR / "components/rpcrt4.layers"))
	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"rc = {LLVM_RC}",
		f"cflags = {qflags(c_flags)}",
		f"cxxflags = {qflags(cxx_flags)}",
		f"mtrtcflags = {qflags(mtrt_c_flags)}",
		f"mtrtcxxflags = {qflags(mtrt_cxx_flags)}",
		f"transcxxflags = {qflags(trans_cxx_flags)}",
		f"dbglibcxxflags = {qflags(dbglib_cxx_flags)}",
		f"charconvcxxflags = {qflags(charconv_cxx_flags)}",
		f"asmflags = {qflags(asm_flags)}",
		f"rcflags = {qflags(rc_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		"  command = $cxx $cxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule mtrtc",
		"  command = $cc $mtrtcflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(W) $out",
		"rule mtrtcxx",
		"  command = $cxx $mtrtcxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(W) $out",
		"rule transcxx",
		"  command = $cxx $transcxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(T) $out",
		"rule dbglibcxx",
		"  command = $cxx $dbglibcxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(D) $out",
		"rule charconvcxx",
		"  command = $cxx $charconvcxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(C) $out",
		"rule asm",
		"  command = $cc $asmflags -c $in -o $out",
		"  description = ASM $out",
		"rule rc",
		"  command = $rc $rcflags /fo $out $in",
		"  description = RC $out",
		"",
	]

	objs: list[Path] = []

	def add(src: Path, tag: str, rule: str) -> None:
		obj = OBJ_DIR / f"{tag}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))} | {layout}")

	for name in MTRT_SOURCES:
		rule = "mtrtc" if name.endswith(".c") else "mtrtcxx"
		add(resolve_ci(mtrt_stage, name), f"mtrt_{Path(name).stem.lower()}", rule)

	for name in DBGLIB_SOURCES:
		add(resolve_ci(DBGLIB_SRC, name), f"dbglib_{Path(name).stem.lower()}", "dbglibcxx")

	add(resolve_ci(CHARCONV_SRC, "CharConv.cxx"), "charconv_charconv", "charconvcxx")

	patched_trans = {
		"loader.cxx": rpc / "runtime/trans/common" / "loader.cxx",
		"tower.cxx": rpc / "runtime/trans/common" / "tower.cxx",
	}
	for name in TRANS_SOURCES:
		src = patched_trans.get(name.lower(), resolve_ci(TRANS_SRC, name))
		add(src, f"trans_{Path(name).stem.lower()}", "transcxx")

	for name in NDR20_SOURCES:
		add(resolve_ci(ndr20_stage, name), f"ndr20_{Path(name).stem.lower()}", "cxx")

	add(PPC_DIR / "stblsclt.cxx", "ndr20_stblsclt", "cxx")
	add(PPC_DIR / "stubless.s", "ndr20_stubless", "asm")
	add(PPC_DIR / "forward.s", "ndr20_forward", "asm")

	for name in NDRLIB_SOURCES:
		rule = "cc" if name.endswith(".c") else "cxx"
		src = (rpc / "ndrlib" / "scontext.cxx") if name.lower() == "scontext.cxx" else resolve_ci(NDRLIB_SRC, name)
		add(src, f"ndrlib_{Path(name).stem.lower()}", rule)

	for name in RTIFS_C_SOURCES:
		add(resolve_ci(PATCHED_DIR / "rtifs", name), f"rtifs_{Path(name).stem.lower()}", "cc")

	add(STUBS_DIR / "rc4_rand.c", "stub_rc4_rand", "cc")
	add(STUBS_DIR / "new_array.cpp", "stub_new_array", "cxx")

	res_file = OBJ_DIR / "rpcrt4.res"
	ninja.append(f"build {esc(str(res_file))}: rc {esc(str(DLL_SRC / 'rpcrt4.rc'))}")

	ninja_path = RPC_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")

	cmd = ["ninja", "-f", str(ninja_path), "-k", "0"]
	if jobs:
		cmd.extend(["-j", str(jobs)])
	r = subprocess.run(cmd)
	if r.returncode != 0:
		raise SystemExit(r.returncode)

	# Link rpcrt4.dll + rpcrt4.lib
	link_cmd = [
		str(LLD_LINK),
		"/nologo",
		"/machine:powerpc",
		"/dll",
		"/nodefaultlib",
		"/opt:ref",
		"/base:0x77800000",
		"/entry:InitializeDLL",
		f"/def:{def_file}",
		f"/out:{OUT_DLL}",
		f"/implib:{OUT_IMP}",
		*[str(o) for o in objs],
		str(res_file),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "ntdll.lib"),
		str(LIB_DIR / "msvcrt.lib"),
	]
	print("[link] rpcrt4.dll")
	subprocess.run(link_cmd, check=True)
	print(f"[ok] {OUT_DLL} ({OUT_DLL.stat().st_size:,} bytes)")
	print(f"[ok] {OUT_IMP} ({OUT_IMP.stat().st_size:,} bytes)")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("--clean", action="store_true")
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.clean, args.j)


if __name__ == "__main__":
	main()
