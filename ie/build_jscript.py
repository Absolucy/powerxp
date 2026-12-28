#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Wine/ReactOS jscript.dll on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import subprocess
from pathlib import Path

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

MOD_DIR = IE_DIR / "jscript"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
JSCRIPT_SRC = REACTOS_ROOT / "dll/win32/jscript"
REACTOS_WINE_INC = REACTOS_ROOT / "sdk/include/wine"
REACTOS_PSDK_INC = REACTOS_ROOT / "sdk/include/psdk"
REACTOS_DXSDK_INC = REACTOS_ROOT / "sdk/include/dxsdk"

JSCRIPT_SOURCES = [
	"activex.c",
	"array.c",
	"arraybuf.c",
	"bool.c",
	"compile.c",
	"date.c",
	"decode.c",
	"dispex.c",
	"engine.c",
	"enumerator.c",
	"error.c",
	"function.c",
	"global.c",
	"guid.c",
	"jscript.c",
	"jscript_main.c",
	"json.c",
	"jsregexp.c",
	"jsstr.c",
	"jsutils.c",
	"lex.c",
	"math.c",
	"number.c",
	"object.c",
	"regexp.c",
	"set.c",
	"string.c",
	"vbarray.c",
]

WINE_CONFIG_H = """\
#pragma once
#define HAVE_ISNAN 1
#define HAVE_ISINF 1
#define HAVE_FINITE 1
"""

JSCRIPT_COMPAT_H = """\
#pragma once
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#ifndef NAN
#define NAN __builtin_nanf("")
#endif
#ifndef INFINITY
#define INFINITY __builtin_inff()
#endif
#ifndef ARRAYSIZE
#define ARRAYSIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
/* XP WideCharToMultiByte(CP_UTF8) rejects non-zero flags with ERROR_INVALID_FLAGS */
#ifndef WC_ERR_INVALID_CHARS
#define WC_ERR_INVALID_CHARS 0
#endif
#ifndef SCRIPTPROP_INVOKEVERSIONING
#define SCRIPTPROP_INVOKEVERSIONING 0x00004000
#endif
#ifndef SCRIPT_E_REPORTED
#define SCRIPT_E_REPORTED ((HRESULT)0x80020101L)
#endif

#ifndef wcsnicmp
#define wcsnicmp _wcsnicmp
#endif
#ifndef wcsicmp
#define wcsicmp _wcsicmp
#endif
#ifndef wcsdup
#define wcsdup _wcsdup
#endif

/* XP msvcrt swprintf() takes 2 args (buf, fmt); Wine jscript uses C99 3-arg swprintf(buf, n, fmt, ...). */
static inline int jscript_swprintf(wchar_t *buf, size_t n, const wchar_t *fmt, ...)
{
	va_list ap;
	int r;
	va_start(ap, fmt);
	r = _vsnwprintf(buf, n, fmt, ap);
	va_end(ap);
	if (n && (r < 0 || (size_t)r >= n))
		buf[n - 1] = 0;
	return r;
}
#define swprintf jscript_swprintf

#ifndef RtlGenRandom
unsigned char SystemFunction036(void *buf, unsigned long len);
#define RtlGenRandom SystemFunction036
#endif

static inline const unsigned short *jscript_wmemchr(const unsigned short *s, unsigned short c, size_t n)
{
	while (n--) {
		if (*s == c)
			return s;
		s++;
	}
	return NULL;
}
#ifndef wmemchr
#define wmemchr(s, c, n) ((wchar_t *)jscript_wmemchr((const unsigned short *)(s), (unsigned short)(c), (n)))
#endif
"""

WINE_PORT_H = """\
#pragma once
#include <math.h>
#include <float.h>

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

#ifndef __WINE_ALLOC_SIZE
#define __WINE_ALLOC_SIZE(x)
#endif

#ifndef isnan
#define isnan(x) __builtin_isnan(x)
#endif

#ifndef isinf
#define isinf(x) __builtin_isinf(x)
#endif

#ifndef isfinite
#define isfinite(x) __builtin_isfinite(x)
#endif

#ifndef finite
#define finite(x) __builtin_isfinite(x)
#endif

static inline double jscript_round(double x)
{
	if (!__builtin_isfinite(x))
		return x;
	return x >= 0.0 ? floor(x + 0.5) : ceil(x - 0.5);
}

static inline double jscript_rint(double x)
{
	if (!__builtin_isfinite(x))
		return x;
	double f = floor(x);
	double d = x - f;
	if (d > 0.5)
		return f + 1.0;
	if (d < 0.5)
		return f;
	/* ties to even */
	return fmod(f, 2.0) == 0.0 ? f : f + 1.0;
}

#ifndef round
#define round(x) jscript_round(x)
#endif

#ifndef rint
#define rint(x) jscript_rint(x)
#endif
"""

WINE_DEBUG_H = """\
#pragma once
#include <stdarg.h>
#include <stdio.h>
#include <windef.h>
#ifndef GUID_DEFINED
#include <guiddef.h>
#endif

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

#ifndef __WINE_ALLOC_SIZE
#define __WINE_ALLOC_SIZE(x)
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

static inline const char *wine_dbg_sprintf(const char *fmt, ...)
{
	(void)fmt;
	return "";
}

static inline const char *debugstr_w(const WCHAR *s) { (void)s; return ""; }
static inline const char *debugstr_wn(const WCHAR *s, int n) { (void)s; (void)n; return ""; }
static inline const char *debugstr_a(const char *s) { (void)s; return ""; }
static inline const char *debugstr_an(const char *s, int n) { (void)s; (void)n; return ""; }
static inline const char *debugstr_guid(const GUID *id) { (void)id; return ""; }
static inline const char *wine_dbgstr_longlong(ULONGLONG ll) { (void)ll; return ""; }
static inline const char *debugstr_vt(unsigned short vt) { (void)vt; return ""; }
struct tagVARIANT;
static inline const char *debugstr_variant(const struct tagVARIANT *v) { (void)v; return ""; }
"""

JSCRIPT_REG_C = """\
#include <windows.h>

HRESULT WINAPI DllRegisterServer(void)
{
	return S_OK;
}

HRESULT WINAPI DllUnregisterServer(void)
{
	return S_OK;
}
"""

JSCRIPT_GUIDS_C = """\
#include <windows.h>
#include <initguid.h>
#include <oaidl.h>
#include <ocidl.h>
#include <servprov.h>
#include <urlmon.h>

DEFINE_GUID(IID_IUnknown, 0x00000000, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IClassFactory, 0x00000001, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IClassFactoryEx, 0x342d1ea0, 0xae25, 0x11d1, 0x89, 0xc5, 0x00, 0x60, 0x08, 0xc3, 0xfb, 0xfc);
DEFINE_GUID(IID_IDispatch, 0x00020400, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ITypeInfo, 0x00020401, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ITypeComp, 0x00020403, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IEnumVARIANT, 0x00020404, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_StdOle, 0x00020430, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IServiceProvider, 0x6d5140c1, 0x7436, 0x11ce, 0x80, 0x34, 0x00, 0xaa, 0x00, 0x60, 0x09, 0xfa);
DEFINE_GUID(IID_IObjectWithSite, 0xfc4801a3, 0x2ba9, 0x11cf, 0xa2, 0x29, 0x00, 0xaa, 0x00, 0x3d, 0x73, 0x52);
DEFINE_GUID(IID_IInternetHostSecurityManager, 0x3af280b6, 0xcb3f, 0x11d0, 0x89, 0x1e, 0x00, 0xc0, 0x4f, 0xb6, 0xbf, 0xc4);
"""

JSCRIPT_DEF = """\
LIBRARY jscript.dll
EXPORTS
	DllCanUnloadNow PRIVATE
	DllGetClassObject PRIVATE
	DllRegisterServer PRIVATE
	DllUnregisterServer PRIVATE
"""

JSCRIPT_RC = """\
#include <windows.h>
#include "resource.h"

VS_VERSION_INFO VERSIONINFO
FILEVERSION 5,8,7601,16982
PRODUCTVERSION 5,8,7601,16982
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
			VALUE "FileDescription", "Wine JScript"
			VALUE "FileVersion", "5.8.7601.16982"
			VALUE "InternalName", "jscript.dll"
			VALUE "OriginalFilename", "jscript.dll"
			VALUE "ProductName", "Wine JScript"
			VALUE "ProductVersion", "5.8.7601.16982"
		END
	END
	BLOCK "VarFileInfo"
	BEGIN
		VALUE "Translation", 0x0409, 0x04b0
	END
END

#include "lang/jscript_En.rc"
"""


def stage_shims() -> None:
	wine_dir = INC_DIR / "wine"
	wine_dir.mkdir(parents=True, exist_ok=True)
	write_if_changed(wine_dir / "config.h", WINE_CONFIG_H)
	write_if_changed(wine_dir / "port.h", WINE_PORT_H)
	write_if_changed(wine_dir / "debug.h", WINE_DEBUG_H)
	write_if_changed(wine_dir / "list.h", f'#include "{REACTOS_WINE_INC / "list.h"}"\n')
	write_if_changed(wine_dir / "rbtree.h", f'#include "{REACTOS_WINE_INC / "rbtree.h"}"\n')
	write_if_changed(INC_DIR / "jscript_compat.h", JSCRIPT_COMPAT_H)
	write_if_changed(GEN_DIR / "jscript_reg.c", JSCRIPT_REG_C)
	write_if_changed(GEN_DIR / "jscript_guids.c", JSCRIPT_GUIDS_C)
	write_if_changed(GEN_DIR / "jscript.def", JSCRIPT_DEF)
	write_if_changed(GEN_DIR / "jscript_rsrc.rc", JSCRIPT_RC)

	# PowerPC LE requires 8-byte alignment for 32-bit/64-bit struct fields allocated from heap_pool_t.
	jsu = (JSCRIPT_SRC / "jsutils.c").read_text(errors="replace")
	old_pool = (
		"    if(heap->offset + size <= block_size(heap->last_block)) {\n"
		"        tmp = ((BYTE*)heap->blocks[heap->last_block])+heap->offset;\n"
		"        heap->offset += size;\n"
		"        return tmp;\n"
		"    }"
	)
	new_pool = (
		"    {\n"
		"        DWORD aligned_off = (heap->offset + 7) & ~7u;\n"
		"        if(aligned_off + size <= block_size(heap->last_block)) {\n"
		"            tmp = ((BYTE*)heap->blocks[heap->last_block]) + aligned_off;\n"
		"            heap->offset = aligned_off + size;\n"
		"            return tmp;\n"
		"        }\n"
		"    }"
	)
	assert old_pool in jsu, "heap_pool_alloc pattern not found in jsutils.c"
	write_if_changed(GEN_DIR / "jsutils_patched.c", jsu.replace(old_pool, new_pool, 1))


def run_bison(y_file: Path, out_c: Path) -> None:
	out_h = out_c.with_suffix(".h")
	if out_c.exists() and out_h.exists() and out_c.stat().st_mtime >= y_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		["bison", "-d", "-o", str(out_c), str(y_file)],
		check=True,
	)


def run_widl(idl_file: Path, out_h: Path) -> None:
	if out_h.exists() and out_h.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-h", "-H", str(out_h),
			f"-I{JSCRIPT_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	stage_shims()
	run_bison(JSCRIPT_SRC / "parser.y", GEN_DIR / "parser.tab.c")
	run_bison(JSCRIPT_SRC / "cc_parser.y", GEN_DIR / "cc_parser.tab.c")
	run_widl(JSCRIPT_SRC / "jsdisp.idl", GEN_DIR / "jsdisp.h")
	run_widl(JSCRIPT_SRC / "jscript_classes.idl", GEN_DIR / "jscript_classes.h")

	cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2", "-ffunction-sections", "-fdata-sections",
		"-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-fms-extensions", "-fms-compatibility",
		"-std=gnu99", "-fasync-exceptions",
		*BASE_DEFINES,
		"-D__REACTOS__=1",
		"-D__WINE_ALLOC_SIZE(x)=",
		"-include", str(INC_DIR / "jscript_compat.h"),
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{JSCRIPT_SRC}",
		*standard_sdk_includes(),
		*COMMON_WARNINGS,
		"-Wno-incompatible-library-redeclaration",
	]

	ninja = [
		f"cc = {CLANG}",
		f"cflags = {qflags(cflags)}",
		"",
		"rule cc",
		"  command = $cc $cflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
	]

	objs: list[Path] = []
	all_sources: list[Path] = [
		*(
			GEN_DIR / "jsutils_patched.c" if s == "jsutils.c"
			else JSCRIPT_SRC / s
			for s in JSCRIPT_SOURCES
		),
		GEN_DIR / "parser.tab.c",
		GEN_DIR / "cc_parser.tab.c",
		GEN_DIR / "jscript_reg.c",
		GEN_DIR / "jscript_guids.c",
	]
	for src in all_sources:
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")
		if src.name == "guid.c":
			ninja.append("  extra = -include windows.h")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "jscript.res"
	if not res_out.exists() or res_out.stat().st_mtime < (GEN_DIR / "jscript_rsrc.rc").stat().st_mtime:
		compile_rc(
			GEN_DIR / "jscript_rsrc.rc",
			res_out,
			[
				JSCRIPT_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501"],
		)

	out_dll = OUT_DIR / "jscript.dll"
	out_lib = LIB_DIR / "jscript.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73200000", "/entry:DllMain",
		f"/def:{GEN_DIR / 'jscript.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] jscript.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in jscript.dll: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
