#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Wine/ReactOS usp10.dll on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ie_common import (
	BASE_DEFINES,
	CLANG,
	COMMON_WARNINGS,
	IE_DIR,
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

MOD_DIR = IE_DIR / "usp10"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
USP10_SRC = REACTOS_ROOT / "dll/win32/usp10"
REACTOS_WINE_INC = REACTOS_ROOT / "sdk/include/wine"
REACTOS_PSDK_INC = REACTOS_ROOT / "sdk/include/psdk"

USP10_SOURCES = [
	"bidi.c",
	"bracket.c",
	"breaking.c",
	"direction.c",
	"indic.c",
	"indicsyllable.c",
	"linebreak.c",
	"mirror.c",
	"opentype.c",
	"shape.c",
	"shaping.c",
	"usp10.c",
]

USP10_COMPAT_H = """\
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef ARRAYSIZE
#define ARRAYSIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

static inline unsigned short usp10_bswap16(unsigned short x)
{
	return __builtin_bswap16(x);
}
static inline unsigned long usp10_bswap32(unsigned long x)
{
	return __builtin_bswap32(x);
}
#define RtlUshortByteSwap(x) usp10_bswap16((unsigned short)(x))
#define RtlUlongByteSwap(x) usp10_bswap32((unsigned long)(x))

#ifndef wcsicmp
#define wcsicmp _wcsicmp
#endif
#ifndef wcsnicmp
#define wcsnicmp _wcsnicmp
#endif
#ifndef stricmp
#define stricmp _stricmp
#endif
#ifndef strnicmp
#define strnicmp _strnicmp
#endif
#ifndef C_ASSERT
#define C_ASSERT(e) typedef char __usp10_c_assert__[(e) ? 1 : -1]
#endif
#ifndef LANG_PERSIAN
#define LANG_PERSIAN 0x29
#endif
#ifndef LANG_TIBETAN
#define LANG_TIBETAN 0x51
#endif
#ifndef LANG_LAO
#define LANG_LAO 0x54
#endif
#ifndef LANG_SINHALESE
#define LANG_SINHALESE 0x5b
#endif
#ifndef IS_HIGH_SURROGATE
#define IS_HIGH_SURROGATE(wch) (((wch) >= 0xd800) && ((wch) <= 0xdbff))
#endif
#ifndef IS_LOW_SURROGATE
#define IS_LOW_SURROGATE(wch) (((wch) >= 0xdc00) && ((wch) <= 0xdfff))
#endif
#ifndef IS_SURROGATE_PAIR
#define IS_SURROGATE_PAIR(hs, ls) (IS_HIGH_SURROGATE(hs) && IS_LOW_SURROGATE(ls))
#endif
"""

WINE_DEBUG_H = """\
#pragma once
#include <stdarg.h>
#include <stdio.h>
#include <windef.h>

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

struct __wine_debug_channel {
	unsigned char flags;
	char name[15];
};

#define WINE_DEFAULT_DEBUG_CHANNEL(ch) \
	static struct __wine_debug_channel __wine_dbch_##ch = { 0, #ch }; \
	static struct __wine_debug_channel * const __wine_dbch___default = &__wine_dbch_##ch

#define WINE_DECLARE_DEBUG_CHANNEL(ch) \
	static struct __wine_debug_channel __wine_dbch_##ch = { 0, #ch }

#define TRACE_ON(ch) 0
#define WARN_ON(ch) 0
#define WINE_NO_LOG(...) do { } while (0)
#define TRACE(...) WINE_NO_LOG(__VA_ARGS__)
#define WARN(...) WINE_NO_LOG(__VA_ARGS__)
#define FIXME(...) WINE_NO_LOG(__VA_ARGS__)
#define ERR(...) WINE_NO_LOG(__VA_ARGS__)
#define TRACE_(ch) WINE_NO_LOG
#define WARN_(ch) WINE_NO_LOG
#define FIXME_(ch) WINE_NO_LOG
#define ERR_(ch) WINE_NO_LOG

static inline const char *wine_dbg_sprintf(const char *fmt, ...) { (void)fmt; return ""; }
static inline const char *debugstr_w(const WCHAR *s) { (void)s; return ""; }
static inline const char *debugstr_wn(const WCHAR *s, int n) { (void)s; (void)n; return ""; }
static inline const char *debugstr_a(const char *s) { (void)s; return ""; }
static inline const char *debugstr_an(const char *s, int n) { (void)s; (void)n; return ""; }
"""

USP10_EXTRA_C = """\
#include <windows.h>

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
	(void)reserved;
	if (reason == DLL_PROCESS_ATTACH)
		DisableThreadLibraryCalls(hinst);
	return TRUE;
}

HRESULT WINAPI ScriptPositionSingleGlyph(
	HDC hdc, void *psc, void *psa, unsigned long tagScript, unsigned long tagLangSys,
	unsigned long tagFeature, unsigned long lParameter, unsigned short wGlyphId,
	int iAdvance, int goOffsetX, int goOffsetY, int *piOutAdvance, int *pOutGoOffset)
{
	(void)hdc; (void)psc; (void)psa; (void)tagScript; (void)tagLangSys;
	(void)tagFeature; (void)lParameter; (void)wGlyphId; (void)iAdvance;
	(void)goOffsetX; (void)goOffsetY; (void)piOutAdvance; (void)pOutGoOffset;
	return E_NOTIMPL;
}

HRESULT WINAPI ScriptSubstituteSingleGlyph(
	HDC hdc, void *psc, void *psa, unsigned long tagScript, unsigned long tagLangSys,
	unsigned long tagFeature, unsigned long lParameter, unsigned short wGlyphId,
	unsigned short *pwOutGlyphId)
{
	(void)hdc; (void)psc; (void)psa; (void)tagScript; (void)tagLangSys;
	(void)tagFeature; (void)lParameter; (void)wGlyphId;
	if (pwOutGlyphId)
		*pwOutGlyphId = wGlyphId;
	return E_NOTIMPL;
}

HRESULT WINAPI UspAllocCache(int size, void **ptr)
{
	if (!ptr)
		return E_INVALIDARG;
	*ptr = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, (SIZE_T)(size > 0 ? size : 1));
	return *ptr ? S_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI UspAllocTemp(int size, void **ptr)
{
	return UspAllocCache(size, ptr);
}

HRESULT WINAPI UspFreeMem(void *ptr)
{
	if (ptr)
		HeapFree(GetProcessHeap(), 0, ptr);
	return S_OK;
}
"""

USP10_DEF = """\
LIBRARY usp10.dll
EXPORTS
	LpkPresent
	ScriptApplyDigitSubstitution
	ScriptApplyLogicalWidth
	ScriptBreak
	ScriptCPtoX
	ScriptCacheGetHeight
	ScriptFreeCache
	ScriptGetCMap
	ScriptGetFontAlternateGlyphs
	ScriptGetFontFeatureTags
	ScriptGetFontLanguageTags
	ScriptGetFontProperties
	ScriptGetFontScriptTags
	ScriptGetGlyphABCWidth
	ScriptGetLogicalWidths
	ScriptGetProperties
	ScriptIsComplex
	ScriptItemize
	ScriptItemizeOpenType
	ScriptJustify
	ScriptLayout
	ScriptPlace
	ScriptPlaceOpenType
	ScriptPositionSingleGlyph
	ScriptRecordDigitSubstitution
	ScriptShape
	ScriptShapeOpenType
	ScriptStringAnalyse
	ScriptStringCPtoX
	ScriptStringFree
	ScriptStringGetLogicalWidths
	ScriptStringGetOrder
	ScriptStringOut
	ScriptStringValidate
	ScriptStringXtoCP
	ScriptString_pLogAttr
	ScriptString_pSize
	ScriptString_pcOutChars
	ScriptSubstituteSingleGlyph
	ScriptTextOut
	ScriptXtoCP
	UspAllocCache
	UspAllocTemp
	UspFreeMem
"""

USP10_RC = """\
#include <windows.h>

VS_VERSION_INFO VERSIONINFO
FILEVERSION 1,420,2600,1106
PRODUCTVERSION 1,420,2600,1106
FILEFLAGSMASK 0x3fL
FILEFLAGS 0x0L
FILEOS VOS__WINDOWS32
FILETYPE VFT_DLL
FILESUBTYPE 0x0L
BEGIN
	BLOCK "StringFileInfo"
	BEGIN
		BLOCK "040904b0"
		BEGIN
			VALUE "CompanyName", "Wine Project"
			VALUE "FileDescription", "Uniscribe Unicode script processor"
			VALUE "FileVersion", "1.0420.2600.1106"
			VALUE "InternalName", "usp10.dll"
			VALUE "OriginalFilename", "usp10.dll"
			VALUE "ProductName", "Uniscribe"
			VALUE "ProductVersion", "1.0420.2600.1106"
		END
	END
	BLOCK "VarFileInfo"
	BEGIN
		VALUE "Translation", 0x0409, 0x04b0
	END
END
"""


def stage_shims() -> None:
	wine_dir = INC_DIR / "wine"
	wine_dir.mkdir(parents=True, exist_ok=True)
	write_if_changed(wine_dir / "debug.h", WINE_DEBUG_H)
	write_if_changed(wine_dir / "list.h", f'#include "{REACTOS_WINE_INC / "list.h"}"\n')
	write_if_changed(INC_DIR / "usp10.h", f'#include "{REACTOS_ROOT / "sdk/include/vcruntime/sal.h"}"\n#include "{REACTOS_PSDK_INC / "usp10.h"}"\n')
	write_if_changed(INC_DIR / "usp10_compat.h", USP10_COMPAT_H)
	write_if_changed(GEN_DIR / "usp10_extra.c", USP10_EXTRA_C)
	write_if_changed(GEN_DIR / "usp10.def", USP10_DEF)
	write_if_changed(GEN_DIR / "usp10_rsrc.rc", USP10_RC)


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	stage_shims()

	cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2", "-ffunction-sections", "-fdata-sections",
		"-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-fms-extensions", "-fms-compatibility",
		"-std=gnu99", "-fasync-exceptions",
		*BASE_DEFINES,
		"-D__REACTOS__=1",
		"-include", str(INC_DIR / "usp10_compat.h"),
		f"-I{INC_DIR}",
		f"-I{USP10_SRC}",
		*standard_sdk_includes(),
		*COMMON_WARNINGS,
		"-Wno-incompatible-library-redeclaration",
	]

	ninja = [
		f"cc = {CLANG}",
		f"cflags = {qflags(cflags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
	]

	objs: list[Path] = []
	all_sources: list[Path] = [
		*(USP10_SRC / s for s in USP10_SOURCES),
		GEN_DIR / "usp10_extra.c",
	]
	for src in all_sources:
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "usp10.res"
	if not res_out.exists() or res_out.stat().st_mtime < (GEN_DIR / "usp10_rsrc.rc").stat().st_mtime:
		compile_rc(
			GEN_DIR / "usp10_rsrc.rc",
			res_out,
			[
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501"],
		)

	out_dll = OUT_DIR / "usp10.dll"
	out_lib = LIB_DIR / "usp10.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73600000", "/entry:DllMain",
		f"/def:{GEN_DIR / 'usp10.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] usp10.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in usp10.dll: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
