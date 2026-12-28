#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Wine/ReactOS vbscript.dll on Windows XP SP1 PowerPC."""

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

MOD_DIR = IE_DIR / "vbscript"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
VBSCRIPT_SRC = REACTOS_ROOT / "dll/win32/vbscript"
REACTOS_WINE_INC = REACTOS_ROOT / "sdk/include/wine"
REACTOS_PSDK_INC = REACTOS_ROOT / "sdk/include/psdk"
REACTOS_DXSDK_INC = REACTOS_ROOT / "sdk/include/dxsdk"

VBSCRIPT_SOURCES = [
	"compile.c",
	"global.c",
	"guid.c",
	"interp.c",
	"lex.c",
	"regexp.c",
	"utils.c",
	"vbdisp.c",
	"vbregexp.c",
	"vbscript.c",
	"vbscript_main.c",
]

WINE_CONFIG_H = """\
#pragma once
#define HAVE_ISNAN 1
#define HAVE_ISINF 1
#define HAVE_FINITE 1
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
#define FIXME_ON(ch) 0
#define ERR_ON(ch) 0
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
static inline const char *debugstr_guid(const GUID *id) { (void)id; return ""; }
static inline const char *wine_dbgstr_longlong(ULONGLONG ll) { (void)ll; return ""; }
static inline const char *debugstr_vt(unsigned short vt) { (void)vt; return ""; }
struct tagVARIANT;
static inline const char *debugstr_variant(const struct tagVARIANT *v) { (void)v; return ""; }
"""

VBSCRIPT_COMPAT_H = """\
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
#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef WC_ERR_INVALID_CHARS
#define WC_ERR_INVALID_CHARS 0
#endif
#ifndef SCRIPTPROP_INVOKEVERSIONING
#define SCRIPTPROP_INVOKEVERSIONING 0x00004000
#endif
#ifndef SCRIPT_E_REPORTED
#define SCRIPT_E_REPORTED ((HRESULT)0x80020101L)
#endif
#ifndef SCRIPT_E_RECORDED
#define SCRIPT_E_RECORDED ((HRESULT)0x86664004L)
#endif
#ifndef FIND_STARTSWITH
#define FIND_STARTSWITH 0x00100000
#define FIND_ENDSWITH   0x00200000
#define FIND_FROMSTART  0x00400000
#define FIND_FROMEND    0x00800000
#endif
int FindStringOrdinal(unsigned long flags, const wchar_t *src, int src_len,
	const wchar_t *val, int val_len, int ignore_case);
#ifndef wcsnicmp
#define wcsnicmp _wcsnicmp
#endif
#ifndef wcsicmp
#define wcsicmp _wcsicmp
#endif
#ifndef wcsdup
#define wcsdup _wcsdup
#endif
#ifndef strnicmp
#define strnicmp _strnicmp
#endif
#ifndef stricmp
#define stricmp _stricmp
#endif

static inline int vbscript_swprintf(wchar_t *buf, size_t n, const wchar_t *fmt, ...)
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
#define swprintf vbscript_swprintf

static inline const unsigned short *vbscript_wmemchr(const unsigned short *s, unsigned short c, size_t n)
{
	while (n--) {
		if (*s == c)
			return s;
		s++;
	}
	return NULL;
}
#ifndef wmemchr
#define wmemchr(s, c, n) ((wchar_t *)vbscript_wmemchr((const unsigned short *)(s), (unsigned short)(c), (n)))
#endif

#ifndef SORT_DIGITSASNUMBERS
#define SORT_DIGITSASNUMBERS 0x00000008
#endif
#ifndef CSTR_EQUAL
#define CSTR_LESS_THAN 1
#define CSTR_EQUAL 2
#define CSTR_GREATER_THAN 3
#endif
"""

VBSCRIPT_EXTRA_C = """\
#include <windows.h>

HRESULT WINAPI DllCanUnloadNow(void)
{
	return S_FALSE;
}

HRESULT WINAPI DllRegisterServer(void)
{
	return S_OK;
}

HRESULT WINAPI DllUnregisterServer(void)
{
	return S_OK;
}

/* Vista CompareStringEx fallback onto XP CompareStringW for invariant/system/user locales. */
int WINAPI CompareStringEx(LPCWSTR locale, DWORD flags, LPCWSTR s1, int c1, LPCWSTR s2, int c2,
	void *ver, void *res, LPARAM lparam)
{
	LCID lcid = LOCALE_USER_DEFAULT;
	(void)ver; (void)res; (void)lparam;
	if (!locale || !*locale)
		lcid = LOCALE_INVARIANT;
	return CompareStringW(lcid, flags & ~0x00000008u, s1, c1, s2, c2);
}

/* Vista FindStringOrdinal implementation for XP (used by InStr, InStrRev, Replace, RegExp). */
static int vbs_match_at(const WCHAR *a, const WCHAR *b, int len, BOOL ignore_case)
{
	if (!ignore_case)
		return memcmp(a, b, (size_t)len * sizeof(WCHAR)) == 0;
	return CompareStringW(LOCALE_INVARIANT, NORM_IGNORECASE, a, len, b, len) == CSTR_EQUAL;
}

int WINAPI FindStringOrdinal(DWORD flags, LPCWSTR src, int src_len, LPCWSTR val, int val_len, BOOL ignore_case)
{
	int i;
	if (!src || !val) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return -1;
	}
	if (src_len < 0) src_len = lstrlenW(src);
	if (val_len < 0) val_len = lstrlenW(val);
	if (val_len == 0) {
		if (flags & (FIND_ENDSWITH | FIND_FROMEND))
			return src_len;
		return 0;
	}
	if (val_len > src_len) {
		SetLastError(0);
		return -1;
	}
	if (flags & FIND_STARTSWITH)
		return vbs_match_at(src, val, val_len, ignore_case) ? 0 : -1;
	if (flags & FIND_ENDSWITH)
		return vbs_match_at(src + src_len - val_len, val, val_len, ignore_case) ? (src_len - val_len) : -1;
	if (flags & FIND_FROMEND) {
		for (i = src_len - val_len; i >= 0; i--) {
			if (vbs_match_at(src + i, val, val_len, ignore_case))
				return i;
		}
		SetLastError(0);
		return -1;
	}
	for (i = 0; i <= src_len - val_len; i++) {
		if (vbs_match_at(src + i, val, val_len, ignore_case))
			return i;
	}
	SetLastError(0);
	return -1;
}

wchar_t *wmemset(wchar_t *s, wchar_t c, size_t n)
{
	size_t i;
	for (i = 0; i < n; i++)
		s[i] = c;
	return s;
}
"""

VBSCRIPT_GUIDS_C = """\
#include <windows.h>
#include <initguid.h>
#include <oaidl.h>
#include <ocidl.h>
#include <servprov.h>
#include <urlmon.h>
#include <objsafe.h>
#include "activscp.h"
#include "vbsregexp55.h"

DEFINE_GUID(IID_IUnknown, 0x00000000, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IClassFactory, 0x00000001, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IClassFactoryEx, 0x342d1ea0, 0xae25, 0x11d1, 0x89, 0xc5, 0x00, 0x60, 0x08, 0xc3, 0xfb, 0xfc);
DEFINE_GUID(IID_IActiveScriptDebug32, 0x51973c10, 0xcb0c, 0x11d0, 0xb5, 0xc9, 0x00, 0xa0, 0x24, 0x4a, 0x0e, 0x7a);
DEFINE_GUID(IID_IDispatch, 0x00020400, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ITypeInfo, 0x00020401, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ITypeComp, 0x00020403, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IEnumVARIANT, 0x00020404, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_StdOle, 0x00020430, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IServiceProvider, 0x6d5140c1, 0x7436, 0x11ce, 0x80, 0x34, 0x00, 0xaa, 0x00, 0x60, 0x09, 0xfa);
DEFINE_GUID(IID_IObjectWithSite, 0xfc4801a3, 0x2ba9, 0x11cf, 0xa2, 0x29, 0x00, 0xaa, 0x00, 0x3d, 0x73, 0x52);
DEFINE_GUID(IID_IInternetHostSecurityManager, 0x3af280b6, 0xcb3f, 0x11d0, 0x89, 0x1e, 0x00, 0xc0, 0x4f, 0xb6, 0xbf, 0xc4);
DEFINE_GUID(IID_IProvideClassInfo, 0xb196b283, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
"""

VBSCRIPT_DEF = """\
LIBRARY vbscript.dll
EXPORTS
	DllCanUnloadNow PRIVATE
	DllGetClassObject PRIVATE
	DllRegisterServer PRIVATE
	DllUnregisterServer PRIVATE
"""

VBSCRIPT_RC = """\
#include <windows.h>
#include "vbscript_defs.h"

VS_VERSION_INFO VERSIONINFO
FILEVERSION 5,8,7601,16978
PRODUCTVERSION 5,8,7601,16978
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
			VALUE "FileDescription", "Wine VBScript"
			VALUE "FileVersion", "5.8.7601.16978"
			VALUE "InternalName", "vbscript.dll"
			VALUE "OriginalFilename", "vbscript.dll"
			VALUE "ProductName", "Wine VBScript"
			VALUE "ProductVersion", "5.8.7601.16978"
		END
	END
	BLOCK "VarFileInfo"
	BEGIN
		VALUE "Translation", 0x0409, 0x04b0
	END
END

1 TYPELIB "vbsglobal.tlb"
2 TYPELIB "vbsregexp10.tlb"
3 TYPELIB "vbsregexp55.tlb"

STRINGTABLE
BEGIN
	VBSE_ILLEGAL_FUNC_CALL             "Invalid procedure call or argument"
	VBSE_OVERFLOW                      "Overflow"
	VBSE_OUT_OF_MEMORY                 "Out of memory"
	VBSE_OUT_OF_BOUNDS                 "Subscript out of range"
	VBSE_ARRAY_LOCKED                  "This array is fixed or temporarily locked"
	VBSE_TYPE_MISMATCH                 "Type mismatch"
	VBSE_FILE_NOT_FOUND                "File not found"
	VBSE_IO_ERROR                      "Device I/O error"
	VBSE_FILE_ALREADY_EXISTS           "File already exists"
	VBSE_DISK_FULL                     "Disk full"
	VBSE_TOO_MANY_FILES                "Too many files"
	VBSE_PERMISSION_DENIED             "Permission denied"
	VBSE_PATH_FILE_ACCESS              "Path/File access error"
	VBSE_PATH_NOT_FOUND                "Path not found"
	VBSE_OBJECT_VARIABLE_NOT_SET       "Object variable not set"
	VBSE_ILLEGAL_NULL_USE              "Invalid use of Null"
	VBSE_CANT_CREATE_TMP_FILE          "Can't create necessary temporary file"
	VBSE_CANT_CREATE_OBJECT            "ActiveX component can't create object"
	VBSE_OLE_NOT_SUPPORTED             "Class doesn't support Automation"
	VBSE_OLE_FILE_NOT_FOUND            "File name or class name not found during Automation operation"
	VBSE_OLE_NO_PROP_OR_METHOD         "Object doesn't support this property or method"
	VBSE_ACTION_NOT_SUPPORTED          "Object doesn't support this action"
	VBSE_NAMED_ARGS_NOT_SUPPORTED      "Object doesn't support named arguments"
	VBSE_LOCALE_SETTING_NOT_SUPPORTED  "Object doesn't support current locale setting"
	VBSE_NAMED_PARAM_NOT_FOUND         "Named argument not found"
	VBSE_PARAMETER_NOT_OPTIONAL        "Named argument not found"
	VBSE_FUNC_ARITY_MISMATCH           "Wrong number of arguments or invalid property assignment"
	VBSE_NOT_ENUM                      "Object not a collection"
	VBSE_INVALID_DLL_FUNCTION_NAME     "Specified DLL function not found"
	VBSE_INVALID_TYPELIB_VARIABLE      "Variable uses an Automation type not supported in VBScript"
	VBSE_SERVER_NOT_FOUND              "The remote server machine does not exist or is unavailable"
	VBSE_UNQUALIFIED_REFERENCE         "Invalid or unqualified reference"
	VBS_COMPILE_ERROR                  "Microsoft VBScript compilation error"
	VBS_RUNTIME_ERROR                  "Microsoft VBScript runtime error"
	VBS_UNKNOWN_RUNTIME_ERROR          "Unknown runtime error"
END
"""


def stage_shims() -> None:
	wine_dir = INC_DIR / "wine"
	wine_dir.mkdir(parents=True, exist_ok=True)
	write_if_changed(wine_dir / "config.h", WINE_CONFIG_H)
	write_if_changed(wine_dir / "port.h", WINE_PORT_H)
	write_if_changed(wine_dir / "debug.h", WINE_DEBUG_H)
	write_if_changed(wine_dir / "list.h", f'#include "{REACTOS_WINE_INC / "list.h"}"\n')
	write_if_changed(wine_dir / "rbtree.h", f'#include "{REACTOS_WINE_INC / "rbtree.h"}"\n')
	write_if_changed(INC_DIR / "vbscript_compat.h", VBSCRIPT_COMPAT_H)
	write_if_changed(INC_DIR / "oleauto.h", f'#include "{REACTOS_ROOT / "sdk/include/vcruntime/sal.h"}"\n#include "{REACTOS_PSDK_INC / "oleauto.h"}"\n')
	write_if_changed(GEN_DIR / "vbscript_extra.c", VBSCRIPT_EXTRA_C)
	write_if_changed(GEN_DIR / "vbscript_guids.c", VBSCRIPT_GUIDS_C)
	write_if_changed(GEN_DIR / "vbscript.def", VBSCRIPT_DEF)
	write_if_changed(GEN_DIR / "vbscript_rsrc.rc", VBSCRIPT_RC)

	# PowerPC LE requires 8-byte alignment for heap_pool_alloc (same fix as jscript).
	vm = (VBSCRIPT_SRC / "vbscript_main.c").read_text(errors="replace")
	old_align = "    size = (size+3)&~3;"
	new_align = "    size = (size+7)&~7;"
	assert old_align in vm, "heap_pool_alloc alignment line not found in vbscript_main.c"
	vm = vm.replace(old_align, new_align, 1)
	old_grow = (
		"    if(mem == (BYTE*)heap->blocks[heap->last_block] + heap->offset-size\n"
		"            && heap->offset+inc < block_size(heap->last_block)) {\n"
		"        heap->offset += inc;\n"
		"        return mem;\n"
		"    }"
	)
	new_grow = (
		"    {\n"
		"        DWORD aligned_size = (size + 7) & ~7u;\n"
		"        DWORD aligned_inc = ((size + inc + 7) & ~7u) - aligned_size;\n"
		"        if(mem == (BYTE*)heap->blocks[heap->last_block] + heap->offset - aligned_size\n"
		"                && heap->offset + aligned_inc <= block_size(heap->last_block)) {\n"
		"            heap->offset += aligned_inc;\n"
		"            return mem;\n"
		"        }\n"
		"    }"
	)
	assert old_grow in vm, "heap_pool_grow pattern not found in vbscript_main.c"
	vm = vm.replace(old_grow, new_grow, 1)
	write_if_changed(GEN_DIR / "vbscript_main_patched.c", vm)

	# Allow CreateObject() in Active Scripting hosts that do not expose IServiceProvider.
	gl = (VBSCRIPT_SRC / "global.c").read_text(errors="replace")
	old_site = (
		"    ax_site = create_ax_site(ctx);\n"
		"    if(ax_site) {\n"
		"        hres = IObjectWithSite_SetSite(obj_site, ax_site);\n"
		"        IUnknown_Release(ax_site);\n"
		"    }\n"
		"    else\n"
		"        hres = E_OUTOFMEMORY;"
	)
	new_site = (
		"    ax_site = create_ax_site(ctx);\n"
		"    if(ax_site) {\n"
		"        hres = IObjectWithSite_SetSite(obj_site, ax_site);\n"
		"        IUnknown_Release(ax_site);\n"
		"    }\n"
		"    else\n"
		"        hres = S_OK;"
	)
	assert old_site in gl, "set_object_site pattern not found in global.c"
	write_if_changed(GEN_DIR / "global_patched.c", gl.replace(old_site, new_site, 1))


def run_bison(y_file: Path, out_c: Path) -> None:
	out_h = out_c.with_suffix(".h")
	if out_c.exists() and out_h.exists() and out_c.stat().st_mtime >= y_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(["bison", "-d", "-o", str(out_c), str(y_file)], check=True)


def run_widl_header(idl_file: Path, out_h: Path) -> None:
	if out_h.exists() and out_h.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-h", "-H", str(out_h),
			f"-I{VBSCRIPT_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def run_widl_typelib(idl_file: Path, out_tlb: Path) -> None:
	if out_tlb.exists() and out_tlb.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-t", "-o", str(out_tlb),
			f"-L{OUT_DIR}",
			f"-I{VBSCRIPT_SRC}",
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
	run_bison(VBSCRIPT_SRC / "parser.y", GEN_DIR / "parser.tab.c")
	run_widl_header(REACTOS_PSDK_INC / "activscp.idl", GEN_DIR / "activscp.h")
	run_widl_header(VBSCRIPT_SRC / "vbscript_classes.idl", GEN_DIR / "vbscript_classes.h")
	run_widl_header(VBSCRIPT_SRC / "vbsglobal.idl", GEN_DIR / "vbsglobal.h")
	run_widl_header(VBSCRIPT_SRC / "vbsregexp55.idl", GEN_DIR / "vbsregexp55.h")
	run_widl_typelib(VBSCRIPT_SRC / "vbsglobal.idl", GEN_DIR / "vbsglobal.tlb")
	run_widl_typelib(VBSCRIPT_SRC / "vbsregexp10.idl", GEN_DIR / "vbsregexp10.tlb")
	run_widl_typelib(VBSCRIPT_SRC / "vbsregexp55.idl", GEN_DIR / "vbsregexp55.tlb")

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
		"-include", str(INC_DIR / "vbscript_compat.h"),
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{VBSCRIPT_SRC}",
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
			GEN_DIR / "vbscript_main_patched.c" if s == "vbscript_main.c"
			else GEN_DIR / "global_patched.c" if s == "global.c"
			else VBSCRIPT_SRC / s
			for s in VBSCRIPT_SOURCES
		),
		GEN_DIR / "parser.tab.c",
		GEN_DIR / "vbscript_extra.c",
		GEN_DIR / "vbscript_guids.c",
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

	res_out = OBJ_DIR / "vbscript.res"
	if not res_out.exists() or res_out.stat().st_mtime < (GEN_DIR / "vbscript_rsrc.rc").stat().st_mtime:
		compile_rc(
			GEN_DIR / "vbscript_rsrc.rc",
			res_out,
			[
				GEN_DIR,
				VBSCRIPT_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501"],
		)

	out_dll = OUT_DIR / "vbscript.dll"
	out_lib = LIB_DIR / "vbscript.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73700000", "/entry:DllMain",
		f"/def:{GEN_DIR / 'vbscript.def'}",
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
	print(f"[ok] vbscript.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in vbscript.dll: {missing}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)
	return 0


if __name__ == "__main__":
	sys.exit(main())
