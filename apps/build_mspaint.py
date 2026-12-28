#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Paint (gdiplus.dll consumer) on Windows XP SP1 PowerPC."""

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
	CLANGXX,
	COMMON_WARNINGS,
	CXX_ONLY_FLAGS,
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
MP_SRC = REACTOS_ROOT / "base/applications/mspaint"
ROS_ATL = REACTOS_ROOT / "sdk/lib/atl"
ROS_INC = REACTOS_ROOT / "sdk/include/reactos"

MOD_DIR = APPS_DIR / "mspaint"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
ATL_DIR = MOD_DIR / "atl"

MP_SOURCES = [
	"canvas.cpp", "dialogs.cpp", "dib.cpp", "drawing.cpp",
	"fullscreen.cpp", "history.cpp", "main.cpp", "miniature.cpp",
	"mouse.cpp", "palette.cpp", "palettemodel.cpp", "registry.cpp",
	"selectionmodel.cpp", "sizebox.cpp", "textedit.cpp", "toolbox.cpp",
	"toolsettings.cpp", "toolsmodel.cpp",
]

MP_COMPAT_H = """\
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <limits.h>
#include <wchar.h>
#include <sal.h>
#include <windows.h>
#include <winnetwk.h>

#ifndef _countof
#define _countof(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef __analysis_noreturn
#define __analysis_noreturn
#endif
#ifndef __MINGW_ATTRIB_UNUSED
#define __MINGW_ATTRIB_UNUSED
#endif
#ifndef _ASSERTE
#define _ASSERTE(x) ((void)0)
#endif
#ifndef _TRUNCATE
#define _TRUNCATE ((size_t)-1)
#endif
#ifndef _vswprintf
#define _vswprintf vswprintf
#endif
#ifndef UNREACHABLE
#define UNREACHABLE __builtin_unreachable()
#endif

#ifdef __cplusplus
extern "C" {
#endif
BOOL WINAPI GdiTransparentBlt(HDC, int, int, int, int, HDC, int, int, int, int, UINT);

typedef struct _MapiFileDescW {
	ULONG ulReserved;
	ULONG flFlags;
	ULONG nPosition;
	PWSTR lpszPathName;
	PWSTR lpszFileName;
	PVOID lpFileType;
} MapiFileDescW, *lpMapiFileDescW;

typedef struct _MapiMessageW {
	ULONG ulReserved;
	PWSTR lpszSubject;
	PWSTR lpszNoteText;
	PWSTR lpszMessageType;
	PWSTR lpszDateReceived;
	PWSTR lpszConversationID;
	ULONG flFlags;
	PVOID lpOriginator;
	ULONG nRecipCount;
	PVOID lpRecips;
	ULONG nFileCount;
	lpMapiFileDescW lpFiles;
} MapiMessageW, *lpMapiMessageW;
#ifdef __cplusplus
}
#endif
"""

ROS_DEBUG_H = """\
#pragma once
#define UNIMPLEMENTED
#define DPRINT(...) ((void)0)
#define DPRINT1(...) ((void)0)
#define ERR(...) ((void)0)
#define WARN(...) ((void)0)
#define TRACE(...) ((void)0)
#define FIXME(...) ((void)0)
"""

PPC_ATL_THUNK = """\
#elif defined(_M_PPC)

#pragma pack(push,4)
struct thunkCode
{
    DWORD desc[2];
    DWORD code[8];

    void
    Init(WNDPROC proc, void *pThis)
    {
        DWORD p = (DWORD)(DWORD_PTR)pThis;
        DWORD f = (DWORD)(DWORD_PTR)proc;
        desc[0] = (DWORD)(DWORD_PTR)&code[0];
        desc[1] = 0;
        code[0] = 0x3C600000 | ((p >> 16) & 0xFFFF);
        code[1] = 0x60630000 | (p & 0xFFFF);
        code[2] = 0x3D800000 | ((f >> 16) & 0xFFFF);
        code[3] = 0x618C0000 | (f & 0xFFFF);
        code[4] = 0x804C0004;
        code[5] = 0x818C0000;
        code[6] = 0x7D8903A6;
        code[7] = 0x4E800420;
        FlushInstructionCache(GetCurrentProcess(), this, sizeof(thunkCode));
    }
};
#pragma pack(pop)

#else"""

MP_MANIFEST = """\
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
<assemblyIdentity
    version="5.1.0.0"
    processorArchitecture="ppc"
    name="Microsoft.Windows.MSPaint"
    type="win32"
/>
<description>Paint</description>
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
<dependency>
    <dependentAssembly>
        <assemblyIdentity
            type="win32"
            name="Microsoft.Windows.GdiPlus"
            version="1.0.10.0"
            processorArchitecture="ppc"
            publicKeyToken="6595b64144ccf1df"
            language="*"
        />
    </dependentAssembly>
</dependency>
</assembly>
"""

MP_RC = """\
#include <windows.h>
#include <commctrl.h>
#include <ntverp.h>
#include "resource.h"

#define VER_FILETYPE              VFT_APP
#define VER_FILESUBTYPE           VFT2_UNKNOWN
#define VER_FILEDESCRIPTION_STR   "Paint"
#define VER_INTERNALNAME_STR      "mspaint"
#define VER_ORIGINALFILENAME_STR  "mspaint.exe"
#include "common.ver"

1 24 "mspaint.manifest"

IDI_APPICON ICON "img/paint.ico"
IDB_TOOLBARICONS BITMAP "img/iconbar.bmp"

IDI_TRANSPARENT ICON "img/transparent.ico"
IDI_NONTRANSPARENT ICON "img/nontransparent.ico"

IDC_FILL CURSOR "img/fill.cur"
IDC_COLOR CURSOR "img/color.cur"
IDC_ZOOM CURSOR "img/zoom.cur"
IDC_PEN CURSOR "img/pen.cur"
IDC_AIRBRUSH CURSOR "img/airbrush.cur"
IDC_HANDDRAG CURSOR "img/handdrag.cur"

IDI_HORZSTRETCH ICON "img/horzstretch.ico"
IDI_VERTSTRETCH ICON "img/vertstretch.ico"
IDI_HORZSKEW ICON "img/horzskew.ico"
IDI_VERTSKEW ICON "img/vertskew.ico"

#include "lang/en-US.rc"
"""

MP_CRT_CPP = """\
#include <windows.h>
#include <stdlib.h>

extern int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int);

typedef void (__cdecl *_PVFV)(void);
void * __cdecl operator new(size_t sz) { return malloc(sz ? sz : 1); }
void __cdecl operator delete(void *p) { free(p); }
void * __cdecl operator new[](size_t sz) { return malloc(sz ? sz : 1); }
void __cdecl operator delete[](void *p) { free(p); }

extern "C" {
extern const GUID GUID_NULL = { 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } };
#pragma section(".CRT$XCA", read)
#pragma section(".CRT$XCZ", read)
__declspec(allocate(".CRT$XCA")) _PVFV __xc_a[1] = { 0 };
__declspec(allocate(".CRT$XCZ")) _PVFV __xc_z[1] = { 0 };
extern _PVFV *__onexitbegin;
extern _PVFV *__onexitend;
void __cdecl _initterm(_PVFV *, _PVFV *);
typedef struct { int newmode; } _startupinfo;
int __cdecl __wgetmainargs(int *, wchar_t ***, wchar_t ***, int, _startupinfo *);
void __cdecl __set_app_type(int);

HWND HtmlHelpW(HWND hwndCaller, LPCWSTR pszFile, UINT uCommand, DWORD_PTR dwData)
{
	(void)hwndCaller; (void)pszFile; (void)uCommand; (void)dwData;
	return NULL;
}

void __cdecl wWinMainCRTStartup(void)
{
	int argc = 0;
	wchar_t **argv = NULL;
	wchar_t **envp = NULL;
	_startupinfo st = { 0 };
	__set_app_type(2);
	__onexitbegin = __onexitend = (_PVFV *)(-1);
	__wgetmainargs(&argc, &argv, &envp, 0, &st);
	_initterm(__xc_a, __xc_z);
	STARTUPINFOW si;
	LPWSTR cmd = GetCommandLineW();
	int show = SW_SHOWDEFAULT;
	si.cb = sizeof(si);
	GetStartupInfoW(&si);
	if (si.dwFlags & STARTF_USESHOWWINDOW)
		show = si.wShowWindow;
	if (*cmd == L'"') {
		cmd++;
		while (*cmd && *cmd != L'"') cmd++;
		if (*cmd == L'"') cmd++;
	} else {
		while (*cmd && *cmd != L' ' && *cmd != L'\\t') cmd++;
	}
	while (*cmd == L' ' || *cmd == L'\\t') cmd++;
	int rc = wWinMain(GetModuleHandleW(NULL), NULL, cmd, show);
	ExitProcess((UINT)rc);
}
}
"""


def stage_atl() -> None:
	ATL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	for f in ROS_ATL.iterdir():
		if not f.is_file() or f.name in ("atlwin.h", "atlbase.h"):
			continue
		dst = ATL_DIR / f.name
		if dst.is_symlink():
			dst.unlink()
		if not dst.exists():
			dst.symlink_to(f.resolve())

	# Patch ReactOS atlwin.h to add PowerPC NT thunkCode
	aw_dst = ATL_DIR / "atlwin.h"
	if aw_dst.is_symlink():
		aw_dst.unlink()
	aw_txt = (ROS_ATL / "atlwin.h").read_text(errors="replace")
	target = "#else\n#error ARCH not supported"
	if target not in aw_txt:
		raise RuntimeError("ReactOS atlwin.h patch mismatch")
	aw_txt = aw_txt.replace(target, PPC_ATL_THUNK + "\n#error ARCH not supported", 1)
	write_if_changed(aw_dst, aw_txt)

	# Patch ReactOS atlbase.h to recognize _M_PPC
	ab_dst = ATL_DIR / "atlbase.h"
	if ab_dst.is_symlink():
		ab_dst.unlink()
	ab_txt = (ROS_ATL / "atlbase.h").read_text(errors="replace")
	ab_old = "#elif defined(_M_IA64) || defined(_M_AMD64) || (_M_ARM) || defined(_M_ARM64)"
	ab_new = "#elif defined(_M_IA64) || defined(_M_AMD64) || defined(_M_ARM) || defined(_M_ARM64) || defined(_M_PPC)"
	if ab_old not in ab_txt:
		raise RuntimeError("ReactOS atlbase.h patch mismatch")
	write_if_changed(ab_dst, ab_txt.replace(ab_old, ab_new, 1))

	# Minimal pseh/pseh2.h shim for ReactOS ATL
	(INC_DIR / "pseh").mkdir(parents=True, exist_ok=True)
	write_if_changed(
		INC_DIR / "pseh/pseh2.h",
		"#pragma once\n"
		"#define _SEH2_TRY if (1) {\n"
		"#define _SEH2_EXCEPT(x) } else {\n"
		"#define _SEH2_FINALLY } if (1) {\n"
		"#define _SEH2_END }\n"
		"#define _SEH2_YIELD(x) x\n"
		"#define _SEH2_GetExceptionCode() 0\n",
	)

	# Forward Gdiplus*.h + debug.h + strsafe.h helpers
	write_if_changed(INC_DIR / "debug.h", ROS_DEBUG_H)
	write_if_changed(INC_DIR / "mp_compat.h", MP_COMPAT_H)
	for alias, target in {
		"GdiplusBase.h": "gdiplusbase.h",
		"GdiplusBitmap.h": "gdiplusbitmap.h",
		"GdiplusBrush.h": "gdiplusbrush.h",
		"GdiplusCachedBitmap.h": "gdipluscachedbitmap.h",
		"GdiplusColor.h": "gdipluscolor.h",
		"GdiplusColorMatrix.h": "gdipluscolormatrix.h",
		"GdiplusEnums.h": "gdiplusenums.h",
		"GdiplusFlat.h": "gdiplusflat.h",
		"GdiplusFont.h": "gdiplusfont.h",
		"GdiplusFontCollection.h": "gdiplusfontcollection.h",
		"GdiplusFontFamily.h": "gdiplusfontfamily.h",
		"GdiplusGpStubs.h": "gdiplusgpstubs.h",
		"GdiplusGraphics.h": "gdiplusgraphics.h",
		"GdiplusHeaders.h": "gdiplusheaders.h",
		"GdiplusImageAttributes.h": "gdiplusimageattributes.h",
		"GdiplusImageCodec.h": "gdiplusimagecodec.h",
		"GdiplusImaging.h": "gdiplusimaging.h",
		"GdiplusInit.h": "gdiplusinit.h",
		"GdiplusLineCaps.h": "gdipluslinecaps.h",
		"GdiplusMatrix.h": "gdiplusmatrix.h",
		"GdiplusMem.h": "gdiplusmem.h",
		"GdiplusMetaHeader.h": "gdiplusmetaheader.h",
		"GdiplusMetafile.h": "gdiplusmetafile.h",
		"GdiplusPath.h": "gdipluspath.h",
		"GdiplusPen.h": "gdipluspen.h",
		"GdiplusPixelFormats.h": "gdipluspixelformats.h",
		"GdiplusRegion.h": "gdiplusregion.h",
		"GdiplusStringFormat.h": "gdiplusstringformat.h",
		"GdiplusTypes.h": "gdiplustypes.h",
	}.items():
		write_if_changed(INC_DIR / alias, f"#include <{target}>\n")


def build(jobs: int, regen_rc: bool = False) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	stage_atl()

	write_if_changed(GEN_DIR / "mspaint.manifest", MP_MANIFEST)
	write_if_changed(GEN_DIR / "mspaint.rc", MP_RC)
	crt_cpp = GEN_DIR / "mp_crt.cpp"
	write_if_changed(crt_cpp, MP_CRT_CPP)

	cxx_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fdelayed-template-parsing",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DUNICODE", "-D_UNICODE", "-DINITGUID", "-D__REACTOS__", "-D_ATL_NO_EXCEPTIONS",
		*COMMON_WARNINGS,
		*CXX_ONLY_FLAGS,
		f"-include{INC_DIR / 'mp_compat.h'}",
		f"-I{INC_DIR}",
		f"-I{ATL_DIR}",
		f"-I{REACTOS_ROOT / 'sdk/include/vcruntime'}",
		f"-I{ROS_INC}",
		f"-I{MP_SRC}",
		f"-I{XP_ROOT / 'public/sdk/inc/gdiplus'}",
		*standard_sdk_includes(),
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cxx = {CLANGXX}",
		f"cxxflags = {qflags(cxx_flags)}",
		"",
		"rule cxx",
		"  command = $cxx $cxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(mspaint) $out",
		"",
	]

	objs: list[Path] = []
	for fn in MP_SOURCES:
		src = MP_SRC / fn
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")

	crt_obj = OBJ_DIR / "mp_crt.obj"
	objs.append(crt_obj)
	ninja.append(f"build {esc(str(crt_obj))}: cxx {esc(str(crt_cpp))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "mspaint.res"
	if regen_rc or not res_out.exists():
		compile_rc(
			GEN_DIR / "mspaint.rc",
			res_out,
			[
				GEN_DIR,
				MP_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/internal/base/inc",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE", "LANGUAGE_EN_US"],
			cwd=MP_SRC,
		)

	out_exe = OUT_DIR / "mspaint.exe"
	rsp = GEN_DIR / "mspaint.link.rsp"
	rsp_args = [
		"/machine:ppc", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01",
		"/base:0x01000000", "/entry:wWinMainCRTStartup",
		"/stack:1048576,16384",
		"/opt:ref", "/opt:icf",
		"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/out:{out_exe}",
		*(str(o) for o in objs),
		str(res_out),
		str(LIB_DIR / "gdiplus.lib"),
		str(LIB_DIR / "comdlg32.lib"),
		str(LIB_DIR / "comctl32.lib"),
		str(LIB_DIR / "shlwapi.lib"),
		str(LIB_DIR / "shell32.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "rpcrt4.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32p.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	write_if_changed(rsp, "\n".join(rsp_args) + "\n")
	subprocess.run([str(LLD_LINK), f"@{rsp}"], check=True)
	n_imp, miss = verify_imports(out_exe)
	print(f"[mspaint] OK {out_exe} ({out_exe.stat().st_size:,} B), {n_imp} imports, {len(miss)} missing")
	if miss:
		raise SystemExit(f"mspaint.exe missing imports: {miss}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("--regen-rc", action="store_true")
	args = ap.parse_args()
	build(args.jobs, regen_rc=args.regen_rc)
	return 0


if __name__ == "__main__":
	raise SystemExit(main())
