#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for WordPad (riched20.dll consumer) on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

APPS_DIR = Path(__file__).resolve().parent
BUILD_ROOT = APPS_DIR.parent
sys.path.insert(0, str(BUILD_ROOT / "ie"))

from ie_common import (
	BASE_DEFINES,
	C_ONLY_FLAGS,
	CLANG,
	COMMON_WARNINGS,
	LIB_DIR,
	LLD_LINK,
	OUT_DIR,
	XP_ROOT,
	compile_rc,
	esc,
	qflags,
	standard_sdk_includes,
	verify_imports,
	write_if_changed,
)

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
WP_SRC = REACTOS_ROOT / "base/applications/wordpad"
MOD_DIR = APPS_DIR / "wordpad"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"

WP_SOURCES = ["olecallback.c", "print.c", "registry.c", "wordpad.c"]

WINE_DEBUG_H = """\
#pragma once
#define WINE_DEFAULT_DEBUG_CHANNEL(x)
#define TRACE(...) ((void)0)
#define WARN(...) ((void)0)
#define ERR(...) ((void)0)
#define FIXME(...) ((void)0)
#define WINE_TRACE(...) ((void)0)
#define WINE_WARN(...) ((void)0)
#define WINE_ERR(...) ((void)0)
#define WINE_FIXME(...) ((void)0)
#define wine_dbgstr_w(s) ""
#define wine_dbgstr_a(s) ""
#define debugstr_w(s) ""
#define debugstr_a(s) ""
#define wine_dbgstr_guid(g) ""
"""

WINE_UNICODE_H = """\
#pragma once
#include <wchar.h>
#include <wctype.h>
#define strlenW wcslen
#define strcpyW wcscpy
#define strcatW wcscat
#define strcmpW wcscmp
#define strncmpW wcsncmp
#define strcmpiW _wcsicmp
#define strncmpiW _wcsnicmp
#define strchrW wcschr
#define strrchrW wcsrchr
#define strstrW wcsstr
#define strncpyW wcsncpy
#define sprintfW swprintf
#define vsprintfW vswprintf
#define atoiW _wtoi
#define isspaceW iswspace
#define isdigitW iswdigit
#define isalnumW iswalnum
#define isalphaW iswalpha
#define tolowerW towlower
#define toupperW towupper
static inline WCHAR *strlwrW(WCHAR *s) { return _wcslwr(s); }
"""

WP_COMPAT_H = """\
#pragma once
#include <stddef.h>
#include <wchar.h>
#include <windows.h>
#include <ole2.h>
#include <commctrl.h>
#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef CP_UTF8
#define CP_UTF8 65001
#endif
#ifndef _countof
#define _countof(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef REBARBANDINFOW_V6_SIZE
#define REBARBANDINFOW_V6_SIZE sizeof(REBARBANDINFOW)
#endif
#ifndef RICHEDIT_CLASS20W
#define RICHEDIT_CLASS20W L"RichEdit20W"
#endif
"""

WP_MANIFEST = """\
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
<assemblyIdentity
    version="5.1.0.0"
    processorArchitecture="ppc"
    name="Microsoft.Windows.WordPad"
    type="win32"
/>
<description>WordPad</description>
<dependency>
    <dependentAssembly>
        <assemblyIdentity
            type="win32"
            name="Microsoft.Windows.Common-Controls"
            version="6.0.0.0"
            processorArchitecture="ppc"
            publicKeyToken="6595b64144ccf1df"
            language="*"
        />
    </dependentAssembly>
</dependency>
</assembly>
"""

WP_RC = """\
#include <windows.h>
#include <ntverp.h>
#include "wordpad.h"

#define VER_FILETYPE              VFT_APP
#define VER_FILESUBTYPE           VFT2_UNKNOWN
#define VER_FILEDESCRIPTION_STR   "Windows WordPad"
#define VER_INTERNALNAME_STR      "wordpad"
#define VER_ORIGINALFILENAME_STR  "wordpad.exe"
#include "common.ver"

1 24 "wordpad.manifest"

MAINACCELTABLE ACCELERATORS
BEGIN
    "1",          ID_BACK_1,          VIRTKEY, CONTROL
    "2",          ID_BACK_2,          VIRTKEY, CONTROL
    VK_F3,        ID_FIND_NEXT,       VIRTKEY
    "L",          ID_ALIGN_LEFT,      VIRTKEY, CONTROL
    "E",          ID_ALIGN_CENTER,    VIRTKEY, CONTROL
    "R",          ID_ALIGN_RIGHT,     VIRTKEY, CONTROL
    "F",          ID_FIND,            VIRTKEY, CONTROL
    "H",          ID_REPLACE,         VIRTKEY, CONTROL
    "A",          ID_EDIT_SELECTALL,  VIRTKEY, CONTROL
    "X",          ID_EDIT_CUT,        VIRTKEY, CONTROL
    "C",          ID_EDIT_COPY,       VIRTKEY, CONTROL
    "Z",          ID_EDIT_UNDO,       VIRTKEY, CONTROL
    "Y",          ID_EDIT_REDO,       VIRTKEY, CONTROL
    "B",          ID_FORMAT_BOLD,     VIRTKEY, CONTROL
    "I",          ID_FORMAT_ITALIC,   VIRTKEY, CONTROL
    "U",          ID_FORMAT_UNDERLINE,VIRTKEY, CONTROL
    "N",          ID_FILE_NEW,        VIRTKEY, CONTROL
    "O",          ID_FILE_OPEN,       VIRTKEY, CONTROL
    "S",          ID_FILE_SAVE,       VIRTKEY, CONTROL
    "P",          ID_PRINT,           VIRTKEY, CONTROL
END

IDB_TOOLBAR   BITMAP "res/toolbar.bmp"
IDB_FORMATBAR BITMAP "res/formatbar.bmp"
IDI_WORDPAD   ICON   "res/wordpad.ico"
IDI_RTFDOC    ICON   "res/document.ico"
IDC_ZOOM      CURSOR "res/zoom.cur"

#include "lang/en-US.rc"
"""

WP_IIDS_C = """\
#include <windows.h>
const GUID IID_IUnknown = { 0x00000000, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
const GUID IID_IRichEditOleCallback = { 0x00020D03, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
"""

WP_CRT_C = """\
#include <windows.h>
#include <stdlib.h>

extern int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int);
extern int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int);

void __cdecl WinMainCRTStartup(void)
{
	STARTUPINFOA si;
	LPSTR cmd = GetCommandLineA();
	int show = SW_SHOWDEFAULT;
	si.cb = sizeof(si);
	GetStartupInfoA(&si);
	if (si.dwFlags & STARTF_USESHOWWINDOW)
		show = si.wShowWindow;
	if (*cmd == '"') {
		cmd++;
		while (*cmd && *cmd != '"') cmd++;
		if (*cmd == '"') cmd++;
	} else {
		while (*cmd && *cmd != ' ' && *cmd != '\\t') cmd++;
	}
	while (*cmd == ' ' || *cmd == '\\t') cmd++;
	ExitProcess((UINT)WinMain(GetModuleHandleA(NULL), NULL, cmd, show));
}
"""


def build(jobs: int, regen_rc: bool = False) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	(INC_DIR / "wine").mkdir(parents=True, exist_ok=True)

	write_if_changed(INC_DIR / "wine/debug.h", WINE_DEBUG_H)
	write_if_changed(INC_DIR / "wine/unicode.h", WINE_UNICODE_H)
	write_if_changed(INC_DIR / "wp_compat.h", WP_COMPAT_H)
	write_if_changed(GEN_DIR / "wordpad.manifest", WP_MANIFEST)
	write_if_changed(GEN_DIR / "wordpad.rc", WP_RC)
	write_if_changed(GEN_DIR / "wp_iids.c", WP_IIDS_C)
	write_if_changed(GEN_DIR / "wp_crt.c", WP_CRT_C)

	c_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DUNICODE", "-D_UNICODE", "-D_WIN32_IE=0x0500", "-DCOBJMACROS",
		*COMMON_WARNINGS,
		*C_ONLY_FLAGS,
		f"-include{INC_DIR / 'wp_compat.h'}",
		f"-I{INC_DIR}",
		f"-I{WP_SRC}",
		*standard_sdk_includes(),
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cflags = {qflags(c_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(wordpad) $out",
		"",
	]

	objs: list[Path] = []
	for name in WP_SOURCES:
		src = WP_SRC / name
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")
	for extra in ("wp_iids.c", "wp_crt.c"):
		src = GEN_DIR / extra
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "wordpad.res"
	if regen_rc or not res_out.exists():
		compile_rc(
			GEN_DIR / "wordpad.rc",
			res_out,
			[
				GEN_DIR,
				WP_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/internal/base/inc",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE", "LANGUAGE_EN_US"],
			cwd=WP_SRC,
		)

	out_exe = OUT_DIR / "wordpad.exe"
	rsp = GEN_DIR / "wordpad.link.rsp"
	rsp_args = [
		"/machine:ppc", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01",
		"/base:0x01000000", "/entry:WinMainCRTStartup",
		"/stack:1048576,16384",
		"/opt:ref", "/opt:icf",
		"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/out:{out_exe}",
		*(str(o) for o in objs),
		str(res_out),
		str(LIB_DIR / "comdlg32.lib"),
		str(LIB_DIR / "comctl32.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "shell32.lib"),
		str(LIB_DIR / "shlwapi.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	write_if_changed(rsp, "\n".join(rsp_args) + "\n")
	subprocess.run([str(LLD_LINK), f"@{rsp}"], check=True)
	n_imp, miss = verify_imports(out_exe)
	print(f"[wordpad] OK {out_exe} ({out_exe.stat().st_size:,} B), {n_imp} imports, {len(miss)} missing")
	if miss:
		raise SystemExit(f"wordpad.exe missing imports: {miss}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("--regen-rc", action="store_true")
	args = ap.parse_args()
	build(args.jobs, regen_rc=args.regen_rc)
	return 0


if __name__ == "__main__":
	raise SystemExit(main())
