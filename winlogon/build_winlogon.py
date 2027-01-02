#!/usr/bin/env python3
"""Ninja builder for XP SP1 PowerPC winlogon.exe, xpgui_demo.exe and the optional service test."""

from __future__ import annotations

import shlex
import subprocess
import sys
from pathlib import Path

WL_DIR = Path(__file__).resolve().parent
HARNESS_DIR = WL_DIR.parent
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
LLD_LINK = LLVM_BIN / "lld-link"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"
OBJ_DIR = WL_DIR / "obj"

CFLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
	"-DLANGUAGE_C",
	"-DUNICODE",
	"-D_UNICODE",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-visibility",
	"-Wno-comment",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def main() -> int:
	required = [
		LIB_DIR / "ntdll.lib",
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "advapi32.lib",
		LIB_DIR / "gdi32.lib",
		LIB_DIR / "user32p.lib",
	]
	missing = [str(p) for p in required if not p.exists()]
	if missing:
		print(f"[winlogon] missing prerequisites: {missing}", file=sys.stderr)
		return 1

	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	incs = [
		WL_DIR / "inc",
		GEN_DIR / "inc",
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT/public/internal/ds/inc"),
		Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT/shell/published/inc"),
	]
	cflags = CFLAGS + [f"-I{d}" for d in incs]
	base_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/entry:WinMainCRTStartup",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
	]

	wl_libs = " ".join(
		esc(str(LIB_DIR / n))
		for n in ("user32p.lib", "gdi32.lib", "advapi32.lib", "kernel32.lib", "ntdll.lib", "libcntpr.lib")
	)
	test_libs = " ".join(
		esc(str(LIB_DIR / n))
		for n in ("samlib.lib", "ole32.lib", "oleaut32.lib", "rpcrt4.lib", "user32p.lib", "gdi32.lib", "advapi32.lib", "kernel32.lib", "ntdll.lib", "libcntpr.lib")
	)
	demo_libs = " ".join(
		esc(str(LIB_DIR / n))
		for n in ("shell32.lib", "ole32.lib", "rpcrt4.lib", "user32.lib", "gdi32.lib", "kernel32.lib", "ntdll.lib", "libcntpr.lib")
	)

	wl_obj = OBJ_DIR / "winlogon.obj"
	ts_obj = OBJ_DIR / "themesrv_min.obj"
	demo_obj = OBJ_DIR / "xpgui_demo.obj"
	test_units = ("svctest", "svchost_test", "eventlog_test", "audit_test", "rpcss_test", "com_protocol_test", "com_apartment_test", "wowcom_native")
	test_objects = " ".join(esc(str(OBJ_DIR / f"{name}.obj")) for name in test_units)
	test_out = OUT_DIR / "svctest.exe"
	wl_out = OUT_DIR / "winlogon.exe"
	demo_out = OUT_DIR / "xpgui_demo.exe"

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"lld_link = {LLD_LINK}",
		f"cflags = {qflags(cflags)}",
		f"wl_lflags = {qflags(base_lflags + ['/base:0x01000000'])}",
		f"demo_lflags = {qflags(base_lflags + ['/base:0x01000000'])}",
		"",
		"rule cc",
		"  command = $clang $cflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule link",
		"  command = $lld_link $lflags /out:$out $in $libs",
		"  description = LINK $out",
		"",
		f"build {esc(str(wl_obj))}: cc {esc(str(WL_DIR / 'winlogon.c'))}",
		f"build {esc(str(ts_obj))}: cc {esc(str(WL_DIR / 'themesrv_min.c'))}",
		f"build {esc(str(wl_out))}: link {esc(str(wl_obj))} {esc(str(ts_obj))} | {wl_libs}",
		"  lflags = $wl_lflags",
		f"  libs = {wl_libs}",
		"",
		f"build {esc(str(demo_obj))}: cc {esc(str(WL_DIR / 'xpgui_demo.c'))}",
		f"build {esc(str(demo_out))}: link {esc(str(demo_obj))} | {demo_libs}",
		"  lflags = $demo_lflags",
		f"  libs = {demo_libs}",
		"",
		*(f"build {esc(str(OBJ_DIR / (name + '.obj')))}: cc {esc(str(HARNESS_DIR / 'tests' / (name + '.c')))}" for name in test_units),
		f"build {esc(str(test_out))}: link {test_objects} | {test_libs}",
		"  lflags = $wl_lflags",
		f"  libs = {test_libs}",
		"",
		f"default {esc(str(wl_out))} {esc(str(demo_out))} {esc(str(test_out))}",
	]
	(WL_DIR / "build.ninja").write_text("\n".join(lines) + "\n")
	rc = subprocess.run(["ninja", "-C", str(WL_DIR)]).returncode
	if rc == 0:
		print(f"[winlogon] OK {wl_out} ({wl_out.stat().st_size:,} B), {demo_out} ({demo_out.stat().st_size:,} B)")
	return rc


if __name__ == "__main__":
	sys.exit(main())
