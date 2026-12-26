#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC taskmgr.exe."""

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
OBJ_DIR = APPS_DIR / "obj" / "taskmgr"
GEN_LOCAL_DIR = APPS_DIR / "gen" / "taskmgr"
STUBS_DIR = APPS_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
TASKMGR_SRC = XP_ROOT / "shell/applets/taskmgr"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_EXE = OUT_DIR / "taskmgr.exe"

TASKMGR_SRCS = [
	"main.cpp",
	"perfpage.cpp",
	"netpage.cpp",
	"procpage.cpp",
	"ptrarray.cpp",
	"taskpage.cpp",
	"debug.cpp",
	"trayicon.cpp",
	"userdlgs.cpp",
	"userpage.cpp",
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
	"-DUSE_MIRRORING",
	"-DSECURITY_WIN32",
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

	write_if_changed(GEN_LOCAL_DIR / "Iphlpapi.h", "#include <iphlpapi.h>\n")
	write_if_changed(GEN_LOCAL_DIR / "TokenUtil.h", "#include <tokenutil.h>\n")

	# Small Clang/llvm-rc compatibility overlays generated from nt5src
	rc_txt = (TASKMGR_SRC / "taskmgr.rc").read_text(errors="replace")
	rc_txt = re.sub(
		r'(MENUITEM\s+"[^"]+")(\s+IDM_\w+)',
		r"\1,\2",
		rc_txt,
	)
	write_if_changed(GEN_LOCAL_DIR / "taskmgr.rc", rc_txt)

	main_txt = (TASKMGR_SRC / "main.cpp").read_text(errors="replace")
	main_txt = main_txt.replace(
		"    static const cchTipTextSize = (2 * SHORTSTRLEN);",
		"    static const int cchTipTextSize = (2 * SHORTSTRLEN);",
	).replace(
		"    for (UINT i = 0; i < g_cTrayIcons; i++)",
		"    UINT i;\n    for (i = 0; i < g_cTrayIcons; i++)",
	)
	write_if_changed(GEN_LOCAL_DIR / "main.cpp", main_txt)

	proc_txt = (TASKMGR_SRC / "procpage.cpp").read_text(errors="replace")
	proc_txt = proc_txt.replace(
		"            for (int i = 0; i < NUM_COLUMN; i++)",
		"            int i;\n            for (i = 0; i < NUM_COLUMN; i++)",
	).replace(
		"static const _aIDColNames[NUM_COLUMN] =",
		"static const int _aIDColNames[NUM_COLUMN] =",
	).replace(
		"    for (int iCurrent = 0, iCurrListViewItem = 0;",
		"    int iCurrent, iCurrListViewItem;\n    for (iCurrent = 0, iCurrListViewItem = 0;",
	)
	write_if_changed(GEN_LOCAL_DIR / "procpage.cpp", proc_txt)

	ptr_txt = (TASKMGR_SRC / "ptrarray.cpp").read_text(errors="replace")
	ptr_txt = ptr_txt.replace(
		"CPtrArray::CPtrArray()\n{\n    CPtrArray::CPtrArray(GetProcessHeap());\n}",
		"CPtrArray::CPtrArray()\n{\n    m_hHeap = GetProcessHeap();\n    m_pData = NULL;\n    m_nSize = 0;\n    m_nMaxSize = 0;\n    m_nGrowBy = 0;\n}",
	)
	write_if_changed(GEN_LOCAL_DIR / "ptrarray.cpp", ptr_txt)

	net_txt = (TASKMGR_SRC / "netpage.cpp").read_text(errors="replace")
	net_txt = net_txt.replace(
		"static const _aIDNetColNames[NUM_NETCOLUMN] =",
		"static const int _aIDNetColNames[NUM_NETCOLUMN] =",
	).replace(
		"            for (int i = 0; i < ARRAYSIZE(g_aNetDlgColIDs) /*NUM_NETCOLUMN*/; i++)",
		"            int i;\n            for (i = 0; i < ARRAYSIZE(g_aNetDlgColIDs) /*NUM_NETCOLUMN*/; i++)",
	).replace(
		"    for (int i = (ulSquareSize) + 1; i < prcGraph->bottom - prcGraph->top; i+= ulSquareSize)",
		"    int i;\n    for (i = (ulSquareSize) + 1; i < prcGraph->bottom - prcGraph->top; i+= ulSquareSize)",
	)
	write_if_changed(GEN_LOCAL_DIR / "netpage.cpp", net_txt)

	perf_txt = (TASKMGR_SRC / "perfpage.cpp").read_text(errors="replace")
	perf_txt = perf_txt.replace(
		"    for (i = 0; i < cPanes; i++)",
		"    for (int i = 0; i < cPanes; i++)",
	).replace(
		"    for (int i = GRAPHPAPERSIZE - 1; i < prcGraph->bottom - prcGraph->top; i+= GRAPHPAPERSIZE)",
		"    int i;\n    for (i = GRAPHPAPERSIZE - 1; i < prcGraph->bottom - prcGraph->top; i+= GRAPHPAPERSIZE)",
	).replace(
		"            for (int iCPU = 0; iCPU < g_cProcessors; iCPU++)",
		"            int iCPU;\n            for (iCPU = 0; iCPU < g_cProcessors; iCPU++)",
	).replace(
		"        for (int iCPU = 0; iCPU < g_cProcessors; iCPU++)",
		"        int iCPU;\n        for (iCPU = 0; iCPU < g_cProcessors; iCPU++)",
	).replace(
		"    for (UINT i = 1; i < g_cProcessors && i < NUMPANES; i++)",
		"    UINT i;\n    for (i = 1; i < g_cProcessors && i < NUMPANES; i++)",
	)
	write_if_changed(GEN_LOCAL_DIR / "perfpage.cpp", perf_txt)

	task_txt = (TASKMGR_SRC / "taskpage.cpp").read_text(errors="replace")
	task_txt = task_txt.replace(
		"    for (INT iCurrent = 0;",
		"    INT iCurrent;\n    for (iCurrent = 0;",
	)
	write_if_changed(GEN_LOCAL_DIR / "taskpage.cpp", task_txt)

	user_txt = (TASKMGR_SRC / "userpage.cpp").read_text(errors="replace")
	user_txt = user_txt.replace(
		"    for (INT iCurrent = 0;",
		"    INT iCurrent;\n    for (iCurrent = 0;",
	).replace(
		'(pszClientName == NULL) ? TEXT("") : pszClientName',
		'(pszClientName == NULL) ? (LPTSTR)TEXT("") : pszClientName',
	)
	write_if_changed(GEN_LOCAL_DIR / "userpage.cpp", user_txt)

	incs = [
		GEN_LOCAL_DIR,
		TASKMGR_SRC,
		XP_ROOT / "shell/applets/inc",
		XP_ROOT / "shell/inc",
		CRT_INC_DIR,
		MSVCRT_GEN_INC,
		GEN_DIR / "inc",
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/base/inc",
		XP_ROOT / "public/internal/termsrv/inc",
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
		"/DUNICODE",
		"/D_UNICODE",
		f"/I{GEN_LOCAL_DIR}",
		f"/I{TASKMGR_SRC}",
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
	for fname in TASKMGR_SRCS:
		src = GEN_LOCAL_DIR / fname if (GEN_LOCAL_DIR / fname).exists() else TASKMGR_SRC / fname
		obj = OBJ_DIR / f"{Path(fname).stem}.obj"
		objs.append(obj)
		lines.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")

	stub_cpp = STUBS_DIR / "taskmgr_stubs.cpp"
	if stub_cpp.exists():
		stub_obj = OBJ_DIR / "taskmgr_stubs.obj"
		objs.append(stub_obj)
		lines.append(f"build {esc(str(stub_obj))}: cxx {esc(str(stub_cpp))}")

	rc_src = GEN_LOCAL_DIR / "taskmgr.rc" if (GEN_LOCAL_DIR / "taskmgr.rc").exists() else TASKMGR_SRC / "taskmgr.rc"
	res_file = OBJ_DIR / "taskmgr.res"
	lines.append(f"build {esc(str(res_file))}: rc {esc(str(rc_src))}")

	ninja_path = APPS_DIR / "taskmgr.ninja"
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
