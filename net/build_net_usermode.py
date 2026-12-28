#!/usr/bin/env python3
"""Build Windows XP SP1 PowerPC user-mode networking stack:
ws2help.dll, ws2_32.dll, wshtcpip.dll, dnsapi.dll, msafd.dll, mswsock.dll, wsock32.dll, iphlpapi.dll, icmp.dll.
"""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import publish, stage_component

NET_DIR = Path(__file__).resolve().parent
HARNESS_DIR = NET_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
ROS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"
WINDMC = "x86_64-w64-mingw32-windmc"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

UM_INC = NET_DIR / "gen/um_inc"
UM_OBJ = NET_DIR / "um_obj"

COMMON_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32",
	"-DWIN32",
	"-DNT",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-D_MT",
	"-D_DLL",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Dtry=__try",
	"-Dexcept=__except",
	"-Dfinally=__finally",
	"-Dleave=__leave",
	"-Werror=jump-seh-finally",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-implicit-int",
	"-Wno-return-type",
	"-Wno-microsoft-enum-forward-reference",
	"-Wno-visibility",
	"-Wno-gnu-folding-constant",
	"-Wno-comment",
	"-Wno-dangling-else",
	"-Wno-invalid-token-paste",
	"-Wno-parentheses",
	"-Wno-pointer-sign",
	"-Wno-unsequenced",
	"-Wno-macro-redefined",
	"-Wno-writable-strings",
	"-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations",
	"-Wno-switch",
	"-Wno-extra-tokens",
	"-Wno-multichar",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = [
	"-x", "c++",
	"-std=gnu++14",
	"-fno-rtti",
	"-fno-exceptions",
	"-fno-sized-deallocation",
	"-fno-assume-sane-operator-new",
	"-fcheck-new",
	"-fms-extensions",
	"-fms-compatibility",
	"-Wno-c++11-narrowing",
	"-Wno-register",
	"-Wno-invalid-offsetof",
	"-Wno-delete-non-virtual-dtor",
	"-Wno-non-pod-varargs",
	"-Wno-conversion-null",
]

WS2HELP_SOURCES = [
	"apc.c",
	"handle.c",
	"newctx.c",
	"notify.c",
]

WS2_32_CPP_SOURCES = [
	"addrconv.cpp",
	"addrinfo.cpp",
	"async.cpp",
	"autodial.cpp",
	"bhook.cpp",
	"dcatalog.cpp",
	"dcatitem.cpp",
	"dllmain.cpp",
	"dprocess.cpp",
	"dprovide.cpp",
	"dsocket.cpp",
	"dthook.cpp",
	"dthread.cpp",
	"dupsock.cpp",
	"enumprot.cpp",
	"event.cpp",
	"getproto.cpp",
	"getxbyy.cpp",
	"ioctl.cpp",
	"nscatalo.cpp",
	"nscatent.cpp",
	"nspinstl.cpp",
	"nspins64.cpp",
	"nsprovid.cpp",
	"nsquery.cpp",
	"perthrd.cpp",
	"qos.cpp",
	"qshelpr.cpp",
	"recv.cpp",
	"rnr.cpp",
	"scihlpr.cpp",
	"select.cpp",
	"send.cpp",
	"sockctrl.cpp",
	"socklife.cpp",
	"spinstal.cpp",
	"spinst64.cpp",
	"sputil.cpp",
	"startup.cpp",
	"wsautil.cpp",
]

MSAFD_SOURCES = [
	"misc/dllmain.c",
	"misc/event.c",
	"misc/helpers.c",
	"misc/sndrcv.c",
	"misc/stubs.c",
]

MSWSOCK_SOURCES = [
	"extensions.c",
	"mswhelper.c",
	"nsplookup.c",
	"stubs.c",
]


def is_stale(out_path: Path, inputs: list[Path]) -> bool:
	if not out_path.exists() or out_path.stat().st_size == 0:
		return True
	out_mtime = out_path.stat().st_mtime
	return any(p.exists() and p.stat().st_mtime > out_mtime for p in inputs)


def um_include_flags(extra: list[Path]) -> list[str]:
	dirs = [
		UM_INC,
		*extra,
		SRC_DIR / "public/sdk/inc",
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "net/inc",
		XP_ROOT / "public/internal/base/inc",
		XP_ROOT / "public/internal/ds/inc",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/oak/inc",
		XP_ROOT / "public/ddk/inc",
		HARNESS_DIR / "crt/inc",
	]
	return [f"-I{d}" for d in dirs]


def compile_one(src: Path, obj: Path, extra_flags: list[str], is_cxx: bool, force: bool = False) -> tuple[Path, int, str]:
	obj.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(obj, [src, OUT_DIR / "components/net-usermode.layers", *UM_INC.rglob("*.h")]):
		return obj, 0, ""
	lang_flags = CXX_ONLY_FLAGS if is_cxx else C_ONLY_FLAGS
	cmd = [str(CLANG), *COMMON_FLAGS, *lang_flags, *extra_flags, "-c", str(src), "-o", str(obj)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	return obj, res.returncode, res.stderr


def compile_rc(rc_in: Path, res_out: Path, extra_inc: list[Path], force: bool = False) -> None:
	res_out.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(res_out, [rc_in]):
		return
	inc_dirs = [
		*extra_inc,
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "net/inc",
		SRC_DIR / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/oak/inc",
	]
	cmd = [
		str(LLVM_RC),
		"/C", "1252",
		*[f"/I{d}" for d in inc_dirs],
		"/D_PPC_=1", "/DPPC=1", "/DWINNT=1", "/U_WIN64",
		f"/FO{res_out}",
		str(rc_in),
	]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.returncode != 0:
		raise RuntimeError(f"llvm-rc failed for {rc_in}:\n{res.stdout}\n{res.stderr}")


def preprocess_def(src_def: Path, dst_def: Path, defines: list[str] | None = None) -> None:
	dst_def.parent.mkdir(parents=True, exist_ok=True)
	if not is_stale(dst_def, [src_def, Path(__file__)]):
		return
	cmd = [str(CLANG), "-E", "-P", "-x", "c", "-DWINNT=1", *(defines or []), str(src_def)]
	res = subprocess.run(cmd, text=True, capture_output=True, check=True)
	lines = []
	in_sections = False
	for line in res.stdout.splitlines():
		s = line.strip()
		if not s or s.startswith(";"):
			continue
		if s.upper().startswith("SECTIONS"):
			in_sections = True
			continue
		if in_sections:
			if s.upper().startswith(("EXPORTS", "LIBRARY", "NAME", "VERSION")):
				in_sections = False
			else:
				continue
		lines.append(line)
	dst_def.write_text("\n".join(lines) + "\n")


def link_dll(
	out_dll: Path,
	implib: Path | None,
	base: str,
	entry: str | None,
	def_file: Path,
	objs: list[Path],
	libs: list[Path],
	extra_link: list[str] | None = None,
) -> None:
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/dll",
		"/nodefaultlib",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/subsystem:windows,5.01",
		"/version:5.01",
		f"/base:{base}",
		f"/def:{def_file}",
		f"/out:{out_dll}",
	]
	if entry:
		cmd.append(f"/entry:{entry}")
	else:
		cmd.append("/noentry")
	if implib:
		cmd.append(f"/implib:{implib}")
	if extra_link:
		cmd.extend(extra_link)
	cmd.extend(str(o) for o in objs)
	cmd.extend(str(l) for l in libs)
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout, end="")
	if res.stderr:
		print(res.stderr, end="", file=sys.stderr)
	if res.returncode != 0:
		raise RuntimeError(f"lld-link failed for {out_dll.name} (rc={res.returncode})")
	print(f"[link] OK {out_dll} ({out_dll.stat().st_size:,} bytes)")


def compile_batch(name: str, tasks: list[tuple[Path, Path, list[str], bool]], force: bool) -> list[Path]:
	objs: list[Path] = []
	failures: list[tuple[Path, str]] = []
	with ThreadPoolExecutor(max_workers=os.cpu_count() or 8) as pool:
		futs = [pool.submit(compile_one, s, o, fl, cxx, force) for s, o, fl, cxx in tasks]
		for (s, o, _, _), fut in zip(tasks, futs):
			_, rc, err = fut.result()
			if rc != 0:
				failures.append((s, err))
			else:
				objs.append(o)
	if failures:
		print(f"[{name}] {len(failures)} compile failure(s):", file=sys.stderr)
		for s, err in failures:
			errs = [ln for ln in err.splitlines() if ": error:" in ln or ": fatal error:" in ln]
			print(f"--- {s.name} ({len(errs)} err) ---", file=sys.stderr)
			for ln in errs[:8]:
				print(ln, file=sys.stderr)
		raise RuntimeError(f"{name}: compilation failed")
	print(f"[{name}] compiled {len(objs)}/{len(tasks)} objects")
	return objs


def read_exports(pe_path: Path) -> set[str]:
	res = subprocess.run([str(LLVM_READOBJ), "--coff-exports", str(pe_path)], text=True, capture_output=True, check=True)
	exports: set[str] = set()
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name: "):
			exports.add(s[6:].strip())
	return exports


def verify_dll(dll_path: Path, export_tables: dict[str, set[str]]) -> None:
	res = subprocess.run([str(LLVM_READOBJ), "--coff-imports", str(dll_path)], text=True, capture_output=True, check=True)
	cur_dll: str | None = None
	missing: list[str] = []
	total = 0
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name: ") and "." in s:
			cur_dll = s[6:].strip().lower()
		elif s.startswith("Symbol: "):
			sym = s[8:].split("(", 1)[0].strip()
			total += 1
			if cur_dll in export_tables and sym not in export_tables[cur_dll]:
				missing.append(f"{cur_dll}!{sym}")
	if missing:
		raise RuntimeError(f"{dll_path.name}: unresolved imports: {missing}")
	print(f"[verify] {dll_path.name}: {total}/{total} imports verified")


def prepare_ros_compat() -> Path:
	layer = stage_component(HARNESS_DIR, XP_ROOT, "net-usermode")
	for name in ("exfuncs.h", "iofuncs.h", "obfuncs.h", "rtlfuncs.h", "umtypes.h"):
		publish(layer / "inc/ndk.h", UM_INC / "ndk" / name)
	for name in ("wine/debug.h", "reactos/debug.h", "debug.h"):
		publish(layer / "inc/debug.h", UM_INC / name)
	for name in ("ros_nt_pre.h", "sal.h", "svc.h"):
		publish(layer / "inc" / name, UM_INC / name)
	publish(layer / "@reactos/sdk/include/reactos/drivers/afd/shared.h", UM_INC / "afd/shared.h")
	publish(layer / "net/sockets/winsock2/ws2_32/inc/qshelpr.h", UM_INC / "ws2_32/qshelpr.h")
	return layer


def main() -> int:
	ap = argparse.ArgumentParser(description="Build XP SP1 PPC user-mode networking DLLs")
	ap.add_argument("targets", nargs="*", help="Subset: ws2help ws2_32 wshtcpip dnsapi msafd mswsock wsock32")
	ap.add_argument("--force", action="store_true")
	args = ap.parse_args()

	UM_INC.mkdir(parents=True, exist_ok=True)
	UM_OBJ.mkdir(parents=True, exist_ok=True)
	layer = prepare_ros_compat()

	all_targets = ["ws2help", "ws2_32", "wshtcpip", "dnsapi", "msafd", "mswsock", "wsock32", "iphlpapi", "icmp"]
	targets = args.targets or all_targets
	built: list[Path] = []

	if "ws2help" in targets:
		h_root = XP_ROOT / "net/sockets/winsock2/ws2help/ws2help"
		h_nt = h_root / "nt"
		stubs_c = layer / "src/ws2help_stubs.c"
		flags = ["-D_WS2HELP_=1"] + um_include_flags([h_root, h_nt, XP_ROOT / "net/sockets/winsock2/ws2help/inc", XP_ROOT / "net/sockets/winsock2/inc"])
		tasks = [(h_nt / f, UM_OBJ / "ws2help" / f"{Path(f).stem}.obj", flags, False) for f in WS2HELP_SOURCES]
		tasks.append((h_root / "context.c", UM_OBJ / "ws2help/context.obj", flags, False))
		tasks.append((stubs_c, UM_OBJ / "ws2help/ws2help_stubs.obj", flags, False))
		objs = compile_batch("ws2help", tasks, args.force)
		res = UM_OBJ / "ws2help/ws2help.res"
		compile_rc(h_root / "ws2help.rc", res, [h_root, h_nt], force=args.force)
		objs.append(res)
		h_def = UM_OBJ / "ws2help/ws2help.def"
		preprocess_def(h_nt / "ws2help.def", h_def)
		link_dll(
			OUT_DIR / "ws2help.dll",
			LIB_DIR / "ws2help.lib",
			"0x71E00000",
			"DllMain",
			h_def,
			objs,
			[LIB_DIR / "advapi32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "user32.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "ws2help.dll")

	if "ws2_32" in targets:
		w_root = XP_ROOT / "net/sockets/winsock2/ws2_32"
		w_src = w_root / "src"
		w_cmn = w_root / "common"
		w_inc = UM_INC / "ws2_32"
		w_def = UM_OBJ / "ws2_32/ws2_32.def"
		preprocess_def(w_src / "ws2_32.src", w_def)
		flags = ["-DINC_OLE2", "-D_WS2_32_"] + um_include_flags([w_inc, w_src, w_root / "inc", XP_ROOT / "net/sockets/winsock2/inc"])
		tasks = [(w_src / f, UM_OBJ / "ws2_32" / f"{Path(f).stem}.obj", flags, True) for f in WS2_32_CPP_SOURCES]
		tasks.append((w_src / "ipconst.c", UM_OBJ / "ws2_32/ipconst.obj", flags, False))
		tasks.append((w_cmn / "trace.c", UM_OBJ / "ws2_32/trace.obj", flags, False))
		tasks.append((HARNESS_DIR / "rpcrt4/stubs/new_array.cpp", UM_OBJ / "ws2_32/new_array.obj", flags, True))
		objs = compile_batch("ws2_32", tasks, args.force)
		res = UM_OBJ / "ws2_32/ws2_32.res"
		compile_rc(w_src / "ws2_32.rc", res, [w_src, w_root / "inc"], force=args.force)
		objs.append(res)
		link_dll(
			OUT_DIR / "ws2_32.dll",
			LIB_DIR / "ws2_32.lib",
			"0x71E20000",
			"DllMain",
			w_def,
			objs,
			[LIB_DIR / "ws2help.lib", LIB_DIR / "advapi32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "user32.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "ws2_32.dll")

	if "wshtcpip" in targets:
		t_dir = XP_ROOT / "net/tcpip/winsock"
		flags = um_include_flags([t_dir])
		tasks = [(t_dir / "wshtcpip.c", UM_OBJ / "wshtcpip/wshtcpip.obj", flags, False)]
		objs = compile_batch("wshtcpip", tasks, args.force)
		res = UM_OBJ / "wshtcpip/wshtcpip.res"
		compile_rc(t_dir / "wshtcpip.rc", res, [t_dir], force=args.force)
		objs.append(res)
		link_dll(
			OUT_DIR / "wshtcpip.dll",
			None,
			"0x71EA0000",
			"DllInitialize",
			t_dir / "wshtcpip.def",
			objs,
			[LIB_DIR / "advapi32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "ws2_32.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "wshtcpip.dll")

	if "dnsapi" in targets:
		d_dir = NET_DIR / "src/dnsapi"
		flags = um_include_flags([d_dir])
		tasks = [(d_dir / "dnsapi.c", UM_OBJ / "dnsapi/dnsapi.obj", flags, False)]
		objs = compile_batch("dnsapi", tasks, args.force)
		link_dll(
			OUT_DIR / "dnsapi.dll",
			LIB_DIR / "dnsapi.lib",
			"0x76F20000",
			"DllMain",
			d_dir / "dnsapi.def",
			objs,
			[LIB_DIR / "ws2_32.lib", LIB_DIR / "advapi32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "dnsapi.dll")

	if "msafd" in targets:
		m_dir = ROS_ROOT / "dll/win32/msafd"
		m_def = layer / "src/msafd.def"
		msafd = layer / "@reactos/dll/win32/msafd"
		flags = ["-DUNICODE", "-D_UNICODE", "-include", str(UM_INC / "ros_nt_pre.h")] + um_include_flags([m_dir, m_dir / "include"])
		tasks = [
			(
				(msafd / f) if (msafd / f).is_file() else (m_dir / f),
				UM_OBJ / "msafd" / f"{Path(f).stem}.obj",
				flags,
				False,
			)
			for f in MSAFD_SOURCES
		]
		objs = compile_batch("msafd", tasks, args.force)
		link_dll(
			OUT_DIR / "msafd.dll",
			LIB_DIR / "msafd.lib",
			"0x71EC0000",
			"DllMain",
			m_def,
			objs,
			[LIB_DIR / "advapi32.lib", LIB_DIR / "ws2_32.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "msafd.dll")

	if "mswsock" in targets:
		s_dir = ROS_ROOT / "dll/win32/mswsock"
		s_def = layer / "src/mswsock.def"
		flags = ["-DUNICODE", "-D_UNICODE", "-DPDNS_RECORDW=PDNS_RECORD", "-include", str(UM_INC / "ros_nt_pre.h")] + um_include_flags([s_dir])
		tasks = [(s_dir / f, UM_OBJ / "mswsock" / f"{Path(f).stem}.obj", flags, False) for f in MSWSOCK_SOURCES]
		objs = compile_batch("mswsock", tasks, args.force)
		link_dll(
			OUT_DIR / "mswsock.dll",
			LIB_DIR / "mswsock.lib",
			"0x71F20000",
			"DllMain",
			s_def,
			objs,
			[LIB_DIR / "ws2_32.lib", LIB_DIR / "advapi32.lib", LIB_DIR / "dnsapi.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "mswsock.dll")

	if "wsock32" in targets:
		w32_dir = XP_ROOT / "net/sockets/winsock2/wsock32"
		mc_dir = UM_OBJ / "wsock32/mc"
		mc_dir.mkdir(parents=True, exist_ok=True)
		if is_stale(mc_dir / "nlstxt.rc", [w32_dir / "localmsg.mc"]):
			subprocess.run([WINDMC, "-U", "-h", str(mc_dir), "-r", str(mc_dir), str(w32_dir / "localmsg.mc")], check=True)
			(mc_dir / "nlstxt.rc").write_text((mc_dir / "localmsg.rc").read_text(errors="replace"))
		flags = ["-DUNICODE", "-D_UNICODE", "-DWIN32_LEAN_AND_MEAN"] + um_include_flags([w32_dir, mc_dir, XP_ROOT / "net/sockets/winsock2/inc"])
		tasks = [(w32_dir / "sockopt.c", UM_OBJ / "wsock32/sockopt.obj", flags, False)]
		objs = compile_batch("wsock32", tasks, args.force)
		res = UM_OBJ / "wsock32/winsock.res"
		compile_rc(w32_dir / "winsock.rc", res, [w32_dir, mc_dir], force=args.force)
		objs.append(res)
		link_dll(
			OUT_DIR / "wsock32.dll",
			LIB_DIR / "wsock32.lib",
			"0x71F80000",
			None,
			w32_dir / "wsock32.def",
			objs,
			[LIB_DIR / "mswsock.lib", LIB_DIR / "ws2_32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "wsock32.dll")

	if "iphlpapi" in targets:
		ip_dll = XP_ROOT / "net/tcpip/apis/iphlpapi/dll"
		ip_lib = XP_ROOT / "net/tcpip/apis/iphlpapi/lib"
		ip_cmn2 = XP_ROOT / "net/tcpip/commands/common2"
		mc_dir = UM_OBJ / "iphlpapi/mc"
		mc_dir.mkdir(parents=True, exist_ok=True)
		if is_stale(mc_dir / "MSG00001.BIN", [ip_dll / "localmsg.mc"]):
			subprocess.run([WINDMC, "-U", "-h", str(mc_dir), "-r", str(mc_dir), str(ip_dll / "localmsg.mc")], check=True)
			if (mc_dir / "MSG00001.bin").exists():
				(mc_dir / "MSG00001.BIN").write_bytes((mc_dir / "MSG00001.bin").read_bytes())
		c_flags = ["-DNT=1", "-D_PNP_POWER_=1", "-DCOBJMACROS=1", "-DWIN32_LEAN_AND_MEAN"] + um_include_flags([ip_dll, ip_lib, ip_cmn2, mc_dir])
		ipconfig_ov = layer / "net/tcpip/apis/iphlpapi/lib/ipconfig.c"
		stackex_ov = layer / "net/tcpip/apis/iphlpapi/dll/stackex.c"
		ip_c_files = [
			(stackex_ov if f == "stackex.c" else ip_dll / f) for f in (
				"add2stra.c", "add2strw.c", "compare.c", "extapi.c", "error.c",
				"guid.c", "icmp.c", "internal.c", "iphlpapi.c", "lanmap.c",
				"map.c", "namemap.c", "rasmap.c", "stack.c", "stackex.c",
				"str2adda.c", "str2addw.c",
			)
		] + [
			(ipconfig_ov if f == "ipconfig.c" else ip_lib / f) for f in (
				"adaptlst.c", "debug.c", "entity.c", "ipconfig-x.c",
				"ipconfig.c", "wins.c", "wsctrl.c",
			)
		]
		stubs_c = layer / "src/iphlpapi/iphlpapi_stubs.c"
		ip_cxx_files = [ip_dll / f for f in ("fltapis.cxx", "fltclass.cxx", "mscapis.cxx")]
		tasks = [
			(p, UM_OBJ / "iphlpapi" / f"{p.parent.name}_{p.stem}.obj", c_flags, False)
			for p in ip_c_files + [stubs_c]
		] + [
			(p, UM_OBJ / "iphlpapi" / f"{p.parent.name}_{p.stem}.obj", c_flags, True)
			for p in ip_cxx_files
		]
		objs = compile_batch("iphlpapi", tasks, args.force)
		res = UM_OBJ / "iphlpapi/iphlpapi.res"
		compile_rc(ip_dll / "iphlpapi.rc", res, [ip_dll, mc_dir], force=args.force)
		objs.append(res)
		link_dll(
			OUT_DIR / "iphlpapi.dll",
			LIB_DIR / "iphlpapi.lib",
			"0x76D60000",
			"DllMain",
			ip_dll / "iphlpapi.def",
			objs,
			[
				LIB_DIR / "ws2_32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "ole32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "ntdll.lib",
				LIB_DIR / "libcntpr.lib",
			],
		)
		built.append(OUT_DIR / "iphlpapi.dll")

	if "icmp" in targets:
		ic_dir = XP_ROOT / "net/tcpip/apis/icmp"
		res = UM_OBJ / "icmp/icmp.res"
		compile_rc(ic_dir / "icmp.rc", res, [ic_dir], force=args.force)
		link_dll(
			OUT_DIR / "icmp.dll",
			LIB_DIR / "icmp.lib",
			"0x76DE0000",
			None,
			ic_dir / "icmp.def",
			[res],
			[LIB_DIR / "iphlpapi.lib"],
		)
		built.append(OUT_DIR / "icmp.dll")

	export_tables: dict[str, set[str]] = {}
	for mod in ("ntdll.dll", "kernel32.dll", "advapi32.dll", "user32.dll", "msvcrt.dll", "ole32.dll", "ws2help.dll", "ws2_32.dll", "dnsapi.dll", "msafd.dll", "mswsock.dll", "wsock32.dll", "iphlpapi.dll", "icmp.dll"):
		p = OUT_DIR / mod
		if p.exists():
			export_tables[mod] = read_exports(p)
	for dll_path in built:
		verify_dll(dll_path, export_tables)
	return 0


if __name__ == "__main__":
	sys.exit(main())
