#!/usr/bin/env python3
"""Build Windows XP SP1 PowerPC networking CLI tools:
dhcpc.exe, ipconfig.exe, ping.exe, tracert.exe, netstat.exe, nettest.exe, reminput.exe.
"""

from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

NET_DIR = Path(__file__).resolve().parent
HARNESS_DIR = NET_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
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

TOOL_OBJ = NET_DIR / "tool_obj"
TOOL_SRC = NET_DIR / "tool_src"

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
	"-D__unaligned=",
	"-DWIN32_LEAN_AND_MEAN",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-microsoft-enum-forward-reference",
	"-Wno-microsoft-extra-qualification",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-visibility",
	"-Wno-comment",
	"-Wno-pointer-sign",
	"-Wno-parentheses",
	"-Wno-switch",
	"-Wno-unused-value",
	"-Wno-format",
	"-Wno-deprecated-declarations",
]

SDK_INC_DIRS = [
	NET_DIR / "gen/um_inc",
	GEN_DIR / "inc",
	SRC_DIR / "public/sdk/inc",
	SRC_DIR / "public/sdk/inc/crt",
	SRC_DIR / "public/internal/base/inc",
	SRC_DIR / "public/internal/net/inc",
	SRC_DIR / "public/internal/windows/inc",
	SRC_DIR / "public/ddk/inc",
	SRC_DIR / "public/oak/inc",
	XP_ROOT / "net/inc",
	XP_ROOT / "public/internal/net/inc",
	XP_ROOT / "public/internal/base/inc",
	XP_ROOT / "public/ddk/inc",
	XP_ROOT / "public/sdk/inc",
	XP_ROOT / "public/sdk/inc/crt",
	XP_ROOT / "base/ntos/inc",
]


def is_stale(dst: Path, deps: list[Path]) -> bool:
	if not dst.exists():
		return True
	dst_m = dst.stat().st_mtime
	return any(d.exists() and d.stat().st_mtime > dst_m for d in deps)


def inc_flags(extra: list[Path]) -> list[str]:
	return [f"-I{d}" for d in (extra + SDK_INC_DIRS) if d.exists()]


def compile_c(src: Path, obj: Path, flags: list[str], force: bool = False) -> Path:
	obj.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(obj, [src, Path(__file__)]):
		return obj
	cmd = [str(CLANG)] + COMMON_FLAGS + ["-std=gnu89"] + flags + ["-c", str(src), "-o", str(obj)]
	res = subprocess.run(cmd, capture_output=True, text=True)
	if res.returncode != 0:
		raise RuntimeError(f"compile failed for {src}:\n{res.stdout}\n{res.stderr}")
	return obj


def compile_rc(rc_in: Path, res_out: Path, inc_dirs: list[Path], force: bool = False) -> Path:
	res_out.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(res_out, [rc_in, Path(__file__)]):
		return res_out
	rc_incs = inc_dirs + [
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "net/inc",
		GEN_DIR / "inc",
		SRC_DIR / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/oak/inc",
	]
	rc_cmd = [
		str(LLVM_RC), "/C", "1252",
		*[f"/I{d}" for d in rc_incs if d.exists()],
		"/D_PPC_=1", "/DPPC=1", "/DWINNT=1", "/U_WIN64",
		f"/FO{res_out}",
		str(rc_in),
	]
	res = subprocess.run(rc_cmd, capture_output=True, text=True)
	if res.returncode != 0:
		raise RuntimeError(f"llvm-rc failed for {rc_in}:\n{res.stdout}\n{res.stderr}")
	return res_out


def link_exe(out_exe: Path, objs: list[Path], libs: list[Path], entry: str = "mainCRTStartup") -> None:
	out_exe.parent.mkdir(parents=True, exist_ok=True)
	cmd = [
		str(LLD_LINK),
		"/nologo",
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:console,5.01",
		"/version:5.01",
		f"/entry:{entry}",
		"/stack:1048576,1048576",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/out:{out_exe}",
	] + [str(o) for o in objs] + [str(l) for l in libs]
	res = subprocess.run(cmd, capture_output=True, text=True)
	if res.returncode != 0:
		sys.stderr.write(res.stdout + res.stderr)
		raise RuntimeError(f"lld-link failed for {out_exe.name}")
	print(f"[link] OK {out_exe} ({out_exe.stat().st_size:,} bytes)")


def read_exports(pe_path: Path) -> set[str]:
	res = subprocess.run([str(LLVM_READOBJ), "--coff-exports", str(pe_path)], capture_output=True, text=True, check=True)
	out: set[str] = set()
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name:"):
			out.add(s.split(":", 1)[1].strip())
	return out


def verify_pe(pe_path: Path, export_tables: dict[str, set[str]]) -> None:
	res = subprocess.run([str(LLVM_READOBJ), "--coff-imports", str(pe_path)], capture_output=True, text=True, check=True)
	cur_dll = None
	missing: list[str] = []
	checked = 0
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name:") and not s.startswith("Name: "):
			continue
		if line.startswith("  Name:"):
			cur_dll = s.split(":", 1)[1].strip().lower()
		elif s.startswith("Symbol:") and cur_dll:
			sym = s.split(":", 1)[1].strip()
			if "(" in sym:
				sym = sym.split("(", 1)[0].strip()
			checked += 1
			exps = export_tables.get(cur_dll)
			if exps is None or sym not in exps:
				missing.append(f"{cur_dll}!{sym}")
	if missing:
		raise RuntimeError(f"{pe_path.name}: {len(missing)} unresolved imports: {missing[:15]}")
	print(f"[verify] {pe_path.name}: {checked}/{checked} imports verified")


def run_windmc(mc_src: Path, mc_dir: Path, target_base: str) -> None:
	mc_dir.mkdir(parents=True, exist_ok=True)
	dst_mc = mc_dir / f"{target_base}.mc"
	if is_stale(mc_dir / f"{target_base}.h", [mc_src]):
		dst_mc.write_bytes(mc_src.read_bytes())
		subprocess.run([WINDMC, "-U", "-h", str(mc_dir), "-r", str(mc_dir), str(dst_mc)], check=True)
		if (mc_dir / "MSG00001.bin").exists() and not (mc_dir / "MSG00001.BIN").exists():
			(mc_dir / "MSG00001.BIN").write_bytes((mc_dir / "MSG00001.bin").read_bytes())


def main() -> int:
	ap = argparse.ArgumentParser(description="Build XP SP1 PPC networking CLI tools")
	ap.add_argument("targets", nargs="*")
	ap.add_argument("--force", action="store_true")
	args = ap.parse_args()

	TOOL_OBJ.mkdir(parents=True, exist_ok=True)
	TOOL_SRC.mkdir(parents=True, exist_ok=True)

	all_targets = ["dhcpc", "ipconfig", "ping", "tracert", "netstat", "nettest", "reminput"]
	targets = args.targets or all_targets
	built: list[Path] = []

	if "dhcpc" in targets:
		src = NET_DIR / "src/dhcpc/dhcpc.c"
		obj = compile_c(src, TOOL_OBJ / "dhcpc/dhcpc.obj", inc_flags([]), args.force)
		link_exe(
			OUT_DIR / "dhcpc.exe",
			[obj],
			[LIB_DIR / "ws2_32.lib", LIB_DIR / "iphlpapi.lib", LIB_DIR / "advapi32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "dhcpc.exe")

	if "ipconfig" in targets:
		src = NET_DIR / "src/ipconfig/ipconfig.c"
		obj = compile_c(src, TOOL_OBJ / "ipconfig/ipconfig.obj", inc_flags([]), args.force)
		link_exe(
			OUT_DIR / "ipconfig.exe",
			[obj],
			[LIB_DIR / "iphlpapi.lib", LIB_DIR / "ws2_32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "ipconfig.exe")

	if "ping" in targets:
		p_dir = XP_ROOT / "net/tcpip/commands/ping"
		cmn = XP_ROOT / "net/tcpip/commands/common"
		mc_dir = TOOL_OBJ / "ping/mc"
		run_windmc(p_dir / "localmsg.mc", mc_dir, "nlstxt")
		flags = inc_flags([p_dir, cmn, mc_dir])
		obj = compile_c(p_dir / "ping.c", TOOL_OBJ / "ping/ping.obj", flags, args.force)
		res = compile_rc(p_dir / "ping.rc", TOOL_OBJ / "ping/ping.res", [p_dir, cmn, mc_dir], args.force)
		link_exe(
			OUT_DIR / "ping.exe",
			[obj, res],
			[LIB_DIR / "iphlpapi.lib", LIB_DIR / "ws2_32.lib", LIB_DIR / "advapi32.lib", LIB_DIR / "user32.lib", LIB_DIR / "kernl32p.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "ping.exe")

	if "tracert" in targets:
		t_dir = XP_ROOT / "net/tcpip/commands/tracert"
		cmn = XP_ROOT / "net/tcpip/commands/common"
		mc_dir = TOOL_OBJ / "tracert/mc"
		run_windmc(t_dir / "localmsg.mc", mc_dir, "nlstxt")
		flags = inc_flags([t_dir, cmn, mc_dir])
		obj = compile_c(t_dir / "tracert.c", TOOL_OBJ / "tracert/tracert.obj", flags, args.force)
		res = compile_rc(t_dir / "tracert.rc", TOOL_OBJ / "tracert/tracert.res", [t_dir, cmn, mc_dir], args.force)
		link_exe(
			OUT_DIR / "tracert.exe",
			[obj, res],
			[LIB_DIR / "icmp.lib", LIB_DIR / "iphlpapi.lib", LIB_DIR / "ws2_32.lib", LIB_DIR / "advapi32.lib", LIB_DIR / "user32.lib", LIB_DIR / "kernl32p.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "tracert.exe")

	if "netstat" in targets:
		src = NET_DIR / "src/netstat/netstat.c"
		obj = compile_c(src, TOOL_OBJ / "netstat/netstat.obj", inc_flags([]), args.force)
		link_exe(
			OUT_DIR / "netstat.exe",
			[obj],
			[LIB_DIR / "iphlpapi.lib", LIB_DIR / "ws2_32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "netstat.exe")

	if "nettest" in targets:
		src = NET_DIR / "src/nettest/nettest.c"
		obj = compile_c(src, TOOL_OBJ / "nettest/nettest.obj", inc_flags([]), args.force)
		link_exe(
			OUT_DIR / "nettest.exe",
			[obj],
			[LIB_DIR / "icmp.lib", LIB_DIR / "iphlpapi.lib", LIB_DIR / "ws2_32.lib", LIB_DIR / "advapi32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "nettest.exe")

	if "reminput" in targets:
		src = NET_DIR / "src/reminput/reminput.c"
		obj = compile_c(src, TOOL_OBJ / "reminput/reminput.obj", inc_flags([]), args.force)
		link_exe(
			OUT_DIR / "reminput.exe",
			[obj],
			[LIB_DIR / "ws2_32.lib", LIB_DIR / "user32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "msvcrt.lib", LIB_DIR / "ntdll.lib", LIB_DIR / "libcntpr.lib"],
		)
		built.append(OUT_DIR / "reminput.exe")

	export_tables: dict[str, set[str]] = {}
	for mod in ("ntdll.dll", "kernel32.dll", "advapi32.dll", "user32.dll", "msvcrt.dll", "ws2_32.dll", "mswsock.dll", "iphlpapi.dll", "icmp.dll"):
		p = OUT_DIR / mod
		if p.exists():
			export_tables[mod] = read_exports(p)
	for pe in built:
		verify_pe(pe, export_tables)
	return 0


if __name__ == "__main__":
	sys.exit(main())
