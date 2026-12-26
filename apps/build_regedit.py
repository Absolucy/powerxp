#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC regedit.exe."""

from __future__ import annotations

import argparse
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

APPS_DIR = Path(__file__).resolve().parent
BUILD_ROOT = APPS_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
OBJ_DIR = APPS_DIR / "obj" / "regedit"
GEN_LOCAL_DIR = APPS_DIR / "gen" / "regedit"
STUBS_DIR = APPS_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
REGEDIT_SRC = XP_ROOT / "base/fs/utils/regedit"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_EXE = OUT_DIR / "regedit.exe"

REGEDIT_C_SRCS = [
	"regbined.c",
	"regcdhk.c",
	"regdebug.c",
	"regdwded.c",
	"regedit.c",
	"regfile.c",
	"regfind.c",
	"regkey.c",
	"regmain.c",
	"regmisc.c",
	"regnet.c",
	"regporte.c",
	"regprint.c",
	"regstred.c",
	"regvalue.c",
]

REGEDIT_CXX_SRCS = [
	"regsec.cpp",
	"regobjpkr.cpp",
]

BASE_FLAGS = [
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
	"-DDEVL=1",
	"-DNDEBUG=1",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-D_WIN32_IE=0x0600",
	"-DNTDDI_VERSION=0x05010100",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-D_MT",
	"-D_DLL",
	"-DUNICODE",
	"-D_UNICODE",
	"-DLITTLEENDIAN=1",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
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
	"-Wno-c++11-narrowing",
	"-Wno-reserved-user-defined-literal",
	"-Wno-microsoft-exception-spec",
	"-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations",
	"-Wno-switch",
	"-Wno-register",
	"-Wno-microsoft-goto",
	"-Wno-format-security",
	"-Wno-extra-tokens",
	"-Wno-invalid-source-encoding",
	"-Wno-microsoft-cast",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = ["-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation", "-fno-threadsafe-statics"]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_if_changed(path: Path, text: str) -> None:
	if path.exists() and path.read_text(errors="replace") == text:
		return
	path.write_text(text)


def build(jobs: int, keep_going: int) -> int:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	STUBS_DIR.mkdir(parents=True, exist_ok=True)

	write_if_changed(GEN_LOCAL_DIR / "TCHAR.h", "#include <tchar.h>\n")
	regfile_h = (REGEDIT_SRC / "regfile.h").read_text(errors="replace").replace(
		"VOID RegEdit_OnCommandUnloadHive(hWnd);",
		"VOID RegEdit_OnCommandUnloadHive(HWND hWnd);",
	)
	write_if_changed(GEN_LOCAL_DIR / "regfile.h", regfile_h)
	for fn in ["regedit.c", "regfile.c", "regmain.c", "regporte.c"]:
		write_if_changed(GEN_LOCAL_DIR / fn, (REGEDIT_SRC / fn).read_text(errors="replace"))

	rc_txt = (REGEDIT_SRC / "regedit.rc").read_text(errors="replace")
	rc_txt = re.sub(
		r'"([A-Za-z0-9_]+\.(?:ICO|CUR|BMP))"',
		lambda m: f'"{m.group(1).lower()}"',
		rc_txt,
	)
	write_if_changed(GEN_LOCAL_DIR / "regedit.rc", rc_txt)

	incs = [
		GEN_LOCAL_DIR,
		REGEDIT_SRC,
		XP_ROOT / "base/fs/utils/wintools/clb",
		XP_ROOT / "base/fs/utils/wintools/lib",
		XP_ROOT / "shell/inc",
		CRT_INC_DIR,
		MSVCRT_GEN_INC,
		GEN_DIR / "inc",
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/base/inc",
		XP_ROOT / "public/internal/ds/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "base/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
	]
	inc_flags = [f"-I{d}" for d in incs]
	cflags = BASE_FLAGS + C_ONLY_FLAGS + inc_flags
	cxxflags = BASE_FLAGS + CXX_ONLY_FLAGS + inc_flags

	rc_flags = [
		"/nologo",
		"/c1252",
		"/DWIN32",
		"/D_WIN32",
		"/DWINNT=1",
		"/D_REGEDT32_",
		"/DUNICODE",
		"/D_UNICODE",
		f"/I{GEN_LOCAL_DIR}",
		f"/I{REGEDIT_SRC}",
		f"/I{XP_ROOT / 'base/fs/utils/wintools/clb'}",
		f"/I{XP_ROOT / 'public/internal/shell/inc'}",
		f"/I{XP_ROOT / 'public/internal/windows/inc'}",
		f"/I{XP_ROOT / 'public/internal/base/inc'}",
		f"/I{XP_ROOT / 'public/sdk/inc'}",
		f"/I{XP_ROOT / 'public/sdk/inc/crt'}",
		f"/I{GEN_DIR / 'inc'}",
	]

	lines = [
		"ninja_required_version = 1.8",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"rc = {LLVM_RC}",
		f"cflags = {qflags(cflags)}",
		f"cxxflags = {qflags(cxxflags)}",
		f"rcflags = {qflags(rc_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $in",
		"",
		"rule cxx",
		"  command = $cxx $cxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $in",
		"",
		"rule rc",
		"  command = $rc $rcflags /fo $out $in",
		"  description = RC $in",
		"",
	]

	objs: list[Path] = []
	for fname in REGEDIT_C_SRCS:
		src = GEN_LOCAL_DIR / fname if (GEN_LOCAL_DIR / fname).exists() else REGEDIT_SRC / fname
		obj = OBJ_DIR / f"{Path(fname).stem}.obj"
		objs.append(obj)
		lines.append(f"build {esc(str(obj))}: cc {esc(str(src))}")

	for fname in REGEDIT_CXX_SRCS:
		src = GEN_LOCAL_DIR / fname if (GEN_LOCAL_DIR / fname).exists() else REGEDIT_SRC / fname
		obj = OBJ_DIR / f"{Path(fname).stem}.obj"
		objs.append(obj)
		lines.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")

	stub_c = STUBS_DIR / "regedit_stubs.c"
	if stub_c.exists():
		stub_obj = OBJ_DIR / "regedit_stubs.obj"
		objs.append(stub_obj)
		lines.append(f"build {esc(str(stub_obj))}: cc {esc(str(stub_c))}")

	rc_src = GEN_LOCAL_DIR / "regedit.rc" if (GEN_LOCAL_DIR / "regedit.rc").exists() else REGEDIT_SRC / "regedit.rc"
	res_file = OBJ_DIR / "regedit.res"
	lines.append(f"build {esc(str(res_file))}: rc {esc(str(rc_src))}")

	ninja_path = APPS_DIR / "regedit.ninja"
	ninja_path.write_text("\n".join(lines) + "\n")

	rc = subprocess.run(["ninja", "-f", str(ninja_path), "-j", str(jobs), "-k", str(keep_going)]).returncode
	if rc != 0:
		return rc

	link_cmd = [
		str(LLD_LINK),
		"/nologo",
		"/machine:powerpc",
		"/nodefaultlib",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/entry:ModuleEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/opt:ref",
		"/opt:noicf",
		"/ignore:4049",
		"/ignore:4217",
		"/errorlimit:0",
		f"/out:{OUT_EXE}",
		*[str(o) for o in objs],
		str(res_file),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "comctlp.lib"),
		str(LIB_DIR / "comdlg32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	print("LINK:", OUT_EXE)
	return subprocess.run(link_cmd).returncode


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("-k", "--keep-going", type=int, default=1)
	args = ap.parse_args()
	return build(args.jobs, args.keep_going)


if __name__ == "__main__":
	sys.exit(main())
