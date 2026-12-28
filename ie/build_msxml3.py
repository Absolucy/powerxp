#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for full Wine/ReactOS msxml3.dll (with static libxml2, libxslt, zlib, win_iconv) on Windows XP SP1 PowerPC."""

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

MOD_DIR = IE_DIR / "msxml3"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
MSXML3_SRC = REACTOS_ROOT / "dll/win32/msxml3"
LIBXML2_SRC = REACTOS_ROOT / "sdk/lib/3rdparty/libxml2"
LIBXSLT_SRC = REACTOS_ROOT / "dll/3rdparty/libxslt"
LIBXSLT_PUB_INC = REACTOS_ROOT / "sdk/include/reactos/libs/libxslt"
ZLIB_SRC = REACTOS_ROOT / "sdk/lib/3rdparty/zlib"
ZLIB_PUB_INC = REACTOS_ROOT / "sdk/include/reactos/libs/zlib"
ICONV_SRC = REACTOS_ROOT / "sdk/lib/3rdparty/libwin-iconv"
REACTOS_WINE_INC = REACTOS_ROOT / "sdk/include/wine"
REACTOS_PSDK_INC = REACTOS_ROOT / "sdk/include/psdk"
REACTOS_DXSDK_INC = REACTOS_ROOT / "sdk/include/dxsdk"

ZLIB_SOURCES = [
	"adler32.c", "compress.c", "crc32.c", "deflate.c",
	"gzclose.c", "gzlib.c", "gzread.c", "gzwrite.c",
	"infback.c", "inffast.c", "inflate.c", "inftrees.c",
	"trees.c", "uncompr.c", "zutil.c",
]

LIBXML2_SOURCES = [
	"buf.c", "catalog.c", "chvalid.c", "debugXML.c", "dict.c",
	"encoding.c", "entities.c", "error.c", "globals.c", "hash.c",
	"HTMLparser.c", "HTMLtree.c", "list.c", "parser.c",
	"parserInternals.c", "pattern.c", "relaxng.c", "SAX.c", "SAX2.c",
	"threads.c", "tree.c", "uri.c", "valid.c", "xinclude.c",
	"xmlIO.c", "xmlmemory.c", "xmlreader.c", "xmlregexp.c",
	"xmlsave.c", "xmlschemas.c", "xmlschemastypes.c", "xmlunicode.c",
	"xpath.c", "xpointer.c", "xmlstring.c",
]

LIBXSLT_SOURCES = [
	"attributes.c", "attrvt.c", "documents.c", "extensions.c",
	"extra.c", "functions.c", "imports.c", "keys.c", "namespaces.c",
	"numbers.c", "pattern.c", "preproc.c", "security.c", "templates.c",
	"transform.c", "variables.c", "xslt.c", "xsltlocale.c", "xsltutils.c",
]

MSXML3_SOURCES = [
	"attribute.c", "bsc.c", "cdata.c", "comment.c", "dispex.c",
	"docfrag.c", "doctype.c", "domdoc.c", "domimpl.c", "element.c",
	"entityref.c", "factory.c", "httprequest.c", "main.c",
	"mxnamespace.c", "mxwriter.c", "node.c", "nodelist.c", "nodemap.c",
	"parseerror.c", "pi.c", "reactos.c", "saxreader.c", "schema.c",
	"selection.c", "stylesheet.c", "text.c", "uuid.c", "xdr.c",
	"xmldoc.c", "xmlelem.c", "xmlparser.c", "xmlview.c",
]

WINE_CONFIG_H = """\
#pragma once
#define HAVE_LIBXML2 1
#define HAVE_LIBXSLT 1
#define HAVE_ISNAN 1
#define HAVE_ISINF 1
#define HAVE_FINITE 1
#define HAVE_SYS_STAT_H 1
#define HAVE_STAT 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_TIME_H 1
#define HAVE_MATH_H 1
#define HAVE_FLOAT_H 1
#define HAVE_LIMITS_H 1
#define HAVE_CTYPE_H 1
#define HAVE_ERRNO_H 1
#define HAVE_FCNTL_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_LOCALTIME 1
#define HAVE_GMTIME 1
#define HAVE_STRFTIME 1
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
#ifndef __WINE_PRINTF_ATTR
#define __WINE_PRINTF_ATTR(f, a)
#endif

enum __wine_debug_class {
	__WINE_DBCL_FIXME,
	__WINE_DBCL_ERR,
	__WINE_DBCL_WARN,
	__WINE_DBCL_TRACE,
};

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

static inline int __wine_dbg_output(const char *str) { (void)str; return 0; }
static inline int wine_dbg_log(enum __wine_debug_class cls, struct __wine_debug_channel *ch,
	const char *func, const char *fmt, ...)
{ (void)cls; (void)ch; (void)func; (void)fmt; return 0; }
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

MSXML3_COMPAT_H = """\
#pragma once
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <math.h>
#include <float.h>

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef ARRAYSIZE
#define ARRAYSIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef __WINE_ALLOC_SIZE
#define __WINE_ALLOC_SIZE(x)
#endif
#ifndef __WINE_PRINTF_ATTR
#define __WINE_PRINTF_ATTR(f, a)
#endif
#ifndef C_ASSERT
#define C_ASSERT(e) typedef char __msxml3_c_assert__[(e) ? 1 : -1]
#endif
#ifndef WC_ERR_INVALID_CHARS
#define WC_ERR_INVALID_CHARS 0
#endif
#ifndef NAN
#define NAN __builtin_nanf("")
#endif
#ifndef INFINITY
#define INFINITY __builtin_inff()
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
#ifndef wcsdup
#define wcsdup _wcsdup
#endif
#ifndef strdup
#define strdup _strdup
#endif
#ifndef snprintf
#define snprintf _snprintf
#endif
#ifndef vsnprintf
#define vsnprintf _vsnprintf
#endif
#ifndef strtoll
#define strtoll _strtoi64
#endif
#ifndef strtoull
#define strtoull _strtoui64
#endif

static inline int msxml3_swprintf(wchar_t *buf, size_t n, const wchar_t *fmt, ...)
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
#define swprintf msxml3_swprintf

#ifndef _WINE_GET_OS_WIN32
#define _WINE_GET_OS_WIN32 1
#endif
#ifndef CP_UNIXCP
#define CP_UNIXCP CP_ACP
#endif
#define YY_NO_UNISTD_H 1
extern const struct _GUID CLSID_XMLSchemaCache60;
"""

MSXML3_EXTRA_C = """\
#define COBJMACROS
#include <windows.h>
#include <ole2.h>
#include <wininet.h>
#include <shlwapi.h>
#include "urlmon.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

HRESULT WINAPI DllRegisterServer(void)
{
	return S_OK;
}

HRESULT WINAPI DllUnregisterServer(void)
{
	return S_OK;
}

HRESULT WINAPI MSXML3_6(void)  { return E_NOTIMPL; }
HRESULT WINAPI MSXML3_7(void)  { return E_NOTIMPL; }
HRESULT WINAPI MSXML3_8(void)  { return E_NOTIMPL; }
HRESULT WINAPI MSXML3_9(void)  { return E_NOTIMPL; }
HRESULT WINAPI MSXML3_10(void) { return E_NOTIMPL; }
HRESULT WINAPI MSXML3_11(void) { return E_NOTIMPL; }
HRESULT WINAPI MSXML3_12(void) { return E_NOTIMPL; }

/* XP msvcrt lacks strtoll/strtoull/_strtoi64/_strtoui64; provide clean C99 helpers. */
long long _strtoi64(const char *s, char **endptr, int base)
{
	const char *p = s;
	int neg = 0;
	unsigned long long acc = 0;
	while (*p == ' ' || *p == '\\t' || *p == '\\n' || *p == '\\r') p++;
	if (*p == '-') { neg = 1; p++; }
	else if (*p == '+') { p++; }
	if (base == 0) {
		if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) { base = 16; p += 2; }
		else if (p[0] == '0') { base = 8; }
		else { base = 10; }
	} else if (base == 16 && p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) {
		p += 2;
	}
	const char *start = p;
	for (; *p; p++) {
		int d;
		if (*p >= '0' && *p <= '9') d = *p - '0';
		else if (*p >= 'a' && *p <= 'z') d = *p - 'a' + 10;
		else if (*p >= 'A' && *p <= 'Z') d = *p - 'A' + 10;
		else break;
		if (d >= base) break;
		acc = acc * (unsigned long long)base + (unsigned long long)d;
	}
	if (endptr) *endptr = (char *)(p == start ? s : p);
	return neg ? -(long long)acc : (long long)acc;
}

unsigned long long _strtoui64(const char *s, char **endptr, int base)
{
	return (unsigned long long)_strtoi64(s, endptr, base);
}

/*
 * IE7 IUri / IUriBuilder compatibility layer for XP SP1 urlmon.dll (IE6).
 * Backed by XP's wininet InternetCrackUrlW, shlwapi UrlCanonicalizeW, and urlmon CreateURLMonikerEx.
 */
typedef struct {
	IUri IUri_iface;
	LONG ref;
	BSTR raw;
	BSTR absolute;
	BSTR scheme_name;
	BSTR host;
	BSTR user;
	BSTR pass;
	BSTR path;
	BSTR query;
	DWORD scheme;
	DWORD port;
} SimpleUri;

static inline SimpleUri *uri_from_iface(IUri *iface)
{
	return (SimpleUri *)iface;
}

static DWORD scheme_from_name(const WCHAR *name)
{
	if (!name || !*name) return URL_SCHEME_UNKNOWN;
	if (!_wcsicmp(name, L"http")) return URL_SCHEME_HTTP;
	if (!_wcsicmp(name, L"https")) return URL_SCHEME_HTTPS;
	if (!_wcsicmp(name, L"file")) return URL_SCHEME_FILE;
	if (!_wcsicmp(name, L"ftp")) return URL_SCHEME_FTP;
	if (!_wcsicmp(name, L"gopher")) return URL_SCHEME_GOPHER;
	if (!_wcsicmp(name, L"res")) return URL_SCHEME_RES;
	if (!_wcsicmp(name, L"about")) return URL_SCHEME_ABOUT;
	return URL_SCHEME_UNKNOWN;
}

static HRESULT WINAPI SimpleUri_QueryInterface(IUri *iface, REFIID riid, void **ppv)
{
	if (!ppv) return E_POINTER;
	if (IsEqualGUID(riid, &IID_IUnknown) || IsEqualGUID(riid, &IID_IUri)) {
		*ppv = iface;
		IUri_AddRef(iface);
		return S_OK;
	}
	*ppv = NULL;
	return E_NOINTERFACE;
}

static ULONG WINAPI SimpleUri_AddRef(IUri *iface)
{
	return (ULONG)InterlockedIncrement(&uri_from_iface(iface)->ref);
}

static ULONG WINAPI SimpleUri_Release(IUri *iface)
{
	SimpleUri *u = uri_from_iface(iface);
	ULONG r = (ULONG)InterlockedDecrement(&u->ref);
	if (!r) {
		SysFreeString(u->raw);
		SysFreeString(u->absolute);
		SysFreeString(u->scheme_name);
		SysFreeString(u->host);
		SysFreeString(u->user);
		SysFreeString(u->pass);
		SysFreeString(u->path);
		SysFreeString(u->query);
		HeapFree(GetProcessHeap(), 0, u);
	}
	return r;
}

static HRESULT dup_bstr_prop(BSTR src, BSTR *out)
{
	if (!out) return E_POINTER;
	if (!src || !*src) {
		*out = SysAllocString(L"");
		return S_FALSE;
	}
	*out = SysAllocString(src);
	return *out ? S_OK : E_OUTOFMEMORY;
}

static HRESULT WINAPI SimpleUri_GetPropertyBSTR(IUri *iface, Uri_PROPERTY prop, BSTR *out, DWORD flags)
{
	SimpleUri *u = uri_from_iface(iface);
	(void)flags;
	switch (prop) {
	case Uri_PROPERTY_ABSOLUTE_URI:
	case Uri_PROPERTY_DISPLAY_URI:
		return dup_bstr_prop(u->absolute ? u->absolute : u->raw, out);
	case Uri_PROPERTY_RAW_URI:
		return dup_bstr_prop(u->raw, out);
	case Uri_PROPERTY_SCHEME_NAME:
		return dup_bstr_prop(u->scheme_name, out);
	case Uri_PROPERTY_HOST:
	case Uri_PROPERTY_DOMAIN:
		return dup_bstr_prop(u->host, out);
	case Uri_PROPERTY_USER_NAME:
		return dup_bstr_prop(u->user, out);
	case Uri_PROPERTY_PASSWORD:
		return dup_bstr_prop(u->pass, out);
	case Uri_PROPERTY_PATH:
	case Uri_PROPERTY_PATH_AND_QUERY:
		return dup_bstr_prop(u->path, out);
	case Uri_PROPERTY_QUERY:
		return dup_bstr_prop(u->query, out);
	default:
		return dup_bstr_prop(NULL, out);
	}
}

static HRESULT WINAPI SimpleUri_GetPropertyLength(IUri *iface, Uri_PROPERTY prop, DWORD *len, DWORD flags)
{
	BSTR b = NULL;
	HRESULT hr = SimpleUri_GetPropertyBSTR(iface, prop, &b, flags);
	if (len) *len = b ? SysStringLen(b) : 0;
	SysFreeString(b);
	return hr;
}

static HRESULT WINAPI SimpleUri_GetPropertyDWORD(IUri *iface, Uri_PROPERTY prop, DWORD *val, DWORD flags)
{
	SimpleUri *u = uri_from_iface(iface);
	(void)flags;
	if (!val) return E_POINTER;
	switch (prop) {
	case Uri_PROPERTY_SCHEME:
		*val = u->scheme;
		return S_OK;
	case Uri_PROPERTY_PORT:
		*val = u->port;
		return u->port ? S_OK : S_FALSE;
	case Uri_PROPERTY_HOST_TYPE:
		*val = u->host && *u->host ? Uri_HOST_DNS : Uri_HOST_UNKNOWN;
		return S_OK;
	case Uri_PROPERTY_ZONE:
		*val = URLZONE_INTERNET;
		return S_OK;
	default:
		*val = 0;
		return S_FALSE;
	}
}

static HRESULT WINAPI SimpleUri_HasProperty(IUri *iface, Uri_PROPERTY prop, BOOL *has)
{
	DWORD len = 0;
	if (!has) return E_POINTER;
	if (prop == Uri_PROPERTY_SCHEME) { *has = uri_from_iface(iface)->scheme != URL_SCHEME_UNKNOWN; return S_OK; }
	if (prop == Uri_PROPERTY_PORT) { *has = uri_from_iface(iface)->port != 0; return S_OK; }
	*has = (SimpleUri_GetPropertyLength(iface, prop, &len, 0) == S_OK && len > 0);
	return S_OK;
}

static HRESULT WINAPI SimpleUri_GetAbsoluteUri(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_ABSOLUTE_URI, o, 0); }
static HRESULT WINAPI SimpleUri_GetAuthority(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_HOST, o, 0); }
static HRESULT WINAPI SimpleUri_GetDisplayUri(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_DISPLAY_URI, o, 0); }
static HRESULT WINAPI SimpleUri_GetDomain(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_DOMAIN, o, 0); }
static HRESULT WINAPI SimpleUri_GetExtension(IUri *i, BSTR *o) { (void)i; return dup_bstr_prop(NULL, o); }
static HRESULT WINAPI SimpleUri_GetFragment(IUri *i, BSTR *o) { (void)i; return dup_bstr_prop(NULL, o); }
static HRESULT WINAPI SimpleUri_GetHost(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_HOST, o, 0); }
static HRESULT WINAPI SimpleUri_GetPassword(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_PASSWORD, o, 0); }
static HRESULT WINAPI SimpleUri_GetPath(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_PATH, o, 0); }
static HRESULT WINAPI SimpleUri_GetPathAndQuery(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_PATH_AND_QUERY, o, 0); }
static HRESULT WINAPI SimpleUri_GetQuery(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_QUERY, o, 0); }
static HRESULT WINAPI SimpleUri_GetRawUri(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_RAW_URI, o, 0); }
static HRESULT WINAPI SimpleUri_GetSchemeName(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_SCHEME_NAME, o, 0); }
static HRESULT WINAPI SimpleUri_GetUserInfo(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_USER_NAME, o, 0); }
static HRESULT WINAPI SimpleUri_GetUserName(IUri *i, BSTR *o) { return SimpleUri_GetPropertyBSTR(i, Uri_PROPERTY_USER_NAME, o, 0); }
static HRESULT WINAPI SimpleUri_GetHostType(IUri *i, DWORD *o) { return SimpleUri_GetPropertyDWORD(i, Uri_PROPERTY_HOST_TYPE, o, 0); }
static HRESULT WINAPI SimpleUri_GetPort(IUri *i, DWORD *o) { return SimpleUri_GetPropertyDWORD(i, Uri_PROPERTY_PORT, o, 0); }
static HRESULT WINAPI SimpleUri_GetScheme(IUri *i, DWORD *o) { return SimpleUri_GetPropertyDWORD(i, Uri_PROPERTY_SCHEME, o, 0); }
static HRESULT WINAPI SimpleUri_GetZone(IUri *i, DWORD *o) { return SimpleUri_GetPropertyDWORD(i, Uri_PROPERTY_ZONE, o, 0); }
static HRESULT WINAPI SimpleUri_GetProperties(IUri *i, LPDWORD o) { (void)i; if (o) *o = 0; return S_OK; }
static HRESULT WINAPI SimpleUri_IsEqual(IUri *i, IUri *other, BOOL *eq)
{
	BSTR a = NULL, b = NULL;
	if (!eq) return E_POINTER;
	*eq = FALSE;
	if (!other) return S_OK;
	SimpleUri_GetAbsoluteUri(i, &a);
	IUri_GetAbsoluteUri(other, &b);
	if (a && b) *eq = (wcscmp(a, b) == 0);
	SysFreeString(a);
	SysFreeString(b);
	return S_OK;
}

static const IUriVtbl SimpleUri_vtbl = {
	SimpleUri_QueryInterface,
	SimpleUri_AddRef,
	SimpleUri_Release,
	SimpleUri_GetPropertyBSTR,
	SimpleUri_GetPropertyLength,
	SimpleUri_GetPropertyDWORD,
	SimpleUri_HasProperty,
	SimpleUri_GetAbsoluteUri,
	SimpleUri_GetAuthority,
	SimpleUri_GetDisplayUri,
	SimpleUri_GetDomain,
	SimpleUri_GetExtension,
	SimpleUri_GetFragment,
	SimpleUri_GetHost,
	SimpleUri_GetPassword,
	SimpleUri_GetPath,
	SimpleUri_GetPathAndQuery,
	SimpleUri_GetQuery,
	SimpleUri_GetRawUri,
	SimpleUri_GetSchemeName,
	SimpleUri_GetUserInfo,
	SimpleUri_GetUserName,
	SimpleUri_GetHostType,
	SimpleUri_GetPort,
	SimpleUri_GetScheme,
	SimpleUri_GetZone,
	SimpleUri_GetProperties,
	SimpleUri_IsEqual,
};

HRESULT WINAPI CreateUri(LPCWSTR pwzURI, DWORD dwFlags, DWORD_PTR dwReserved, IUri **ppURI)
{
	SimpleUri *u;
	WCHAR canon[2048];
	WCHAR scheme_buf[64], host_buf[256], user_buf[256], pass_buf[256], path_buf[1024], extra_buf[512];
	URL_COMPONENTSW uc;
	DWORD canon_len = ARRAY_SIZE(canon);
	const WCHAR *effective;
	(void)dwReserved;

	if (!ppURI) return E_POINTER;
	*ppURI = NULL;
	if (!pwzURI) return E_INVALIDARG;

	/* Convert implicit drive/UNC file paths when Uri_CREATE_ALLOW_IMPLICIT_FILE_SCHEME is set. */
	if ((dwFlags & Uri_CREATE_ALLOW_IMPLICIT_FILE_SCHEME) &&
		((pwzURI[0] && pwzURI[1] == L':') || (pwzURI[0] == L'\\\\' && pwzURI[1] == L'\\\\'))) {
		if (SUCCEEDED(UrlCreateFromPathW(pwzURI, canon, &canon_len, 0)))
			effective = canon;
		else
			effective = pwzURI;
	} else if (SUCCEEDED(UrlCanonicalizeW(pwzURI, canon, &canon_len, 0))) {
		effective = canon;
	} else {
		effective = pwzURI;
	}

	u = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*u));
	if (!u) return E_OUTOFMEMORY;
	u->IUri_iface.lpVtbl = &SimpleUri_vtbl;
	u->ref = 1;
	u->raw = SysAllocString(pwzURI);
	u->absolute = SysAllocString(effective);

	memset(&uc, 0, sizeof(uc));
	uc.dwStructSize = sizeof(uc);
	uc.lpszScheme = scheme_buf; uc.dwSchemeLength = ARRAY_SIZE(scheme_buf);
	uc.lpszHostName = host_buf; uc.dwHostNameLength = ARRAY_SIZE(host_buf);
	uc.lpszUserName = user_buf; uc.dwUserNameLength = ARRAY_SIZE(user_buf);
	uc.lpszPassword = pass_buf; uc.dwPasswordLength = ARRAY_SIZE(pass_buf);
	uc.lpszUrlPath = path_buf; uc.dwUrlPathLength = ARRAY_SIZE(path_buf);
	uc.lpszExtraInfo = extra_buf; uc.dwExtraInfoLength = ARRAY_SIZE(extra_buf);

	if (InternetCrackUrlW(effective, 0, 0, &uc)) {
		u->scheme_name = SysAllocStringLen(uc.lpszScheme, uc.dwSchemeLength);
		u->scheme = scheme_from_name(u->scheme_name);
		u->host = SysAllocStringLen(uc.lpszHostName, uc.dwHostNameLength);
		u->user = SysAllocStringLen(uc.lpszUserName, uc.dwUserNameLength);
		u->pass = SysAllocStringLen(uc.lpszPassword, uc.dwPasswordLength);
		u->path = SysAllocStringLen(uc.lpszUrlPath, uc.dwUrlPathLength);
		u->query = SysAllocStringLen(uc.lpszExtraInfo, uc.dwExtraInfoLength);
		u->port = uc.nPort;
	} else {
		const WCHAR *colon = wcschr(effective, L':');
		if (colon && colon > effective && (size_t)(colon - effective) < ARRAY_SIZE(scheme_buf)) {
			u->scheme_name = SysAllocStringLen(effective, (UINT)(colon - effective));
			u->scheme = scheme_from_name(u->scheme_name);
		} else {
			u->scheme = URL_SCHEME_UNKNOWN;
		}
	}

	if (!(dwFlags & Uri_CREATE_ALLOW_RELATIVE) && u->scheme == URL_SCHEME_UNKNOWN) {
		SimpleUri_Release(&u->IUri_iface);
		return E_INVALIDARG;
	}

	*ppURI = &u->IUri_iface;
	return S_OK;
}

HRESULT WINAPI CoInternetCombineUrlEx(IUri *pBaseUri, LPCWSTR pwzRelativeUrl, DWORD dwCombineFlags,
	IUri **ppCombinedUri, DWORD_PTR dwReserved)
{
	BSTR base_str = NULL;
	WCHAR combined[2048];
	DWORD combined_len = ARRAY_SIZE(combined);
	HRESULT hr;
	(void)dwReserved;

	if (!ppCombinedUri) return E_POINTER;
	*ppCombinedUri = NULL;
	if (!pBaseUri)
		return CreateUri(pwzRelativeUrl, Uri_CREATE_ALLOW_IMPLICIT_FILE_SCHEME, 0, ppCombinedUri);
	hr = IUri_GetAbsoluteUri(pBaseUri, &base_str);
	if (FAILED(hr) || !base_str)
		return CreateUri(pwzRelativeUrl, Uri_CREATE_ALLOW_IMPLICIT_FILE_SCHEME, 0, ppCombinedUri);
	hr = CoInternetCombineUrl(base_str, pwzRelativeUrl, dwCombineFlags, combined, combined_len, &combined_len, 0);
	SysFreeString(base_str);
	if (FAILED(hr))
		return CreateUri(pwzRelativeUrl, Uri_CREATE_ALLOW_IMPLICIT_FILE_SCHEME, 0, ppCombinedUri);
	return CreateUri(combined, Uri_CREATE_ALLOW_IMPLICIT_FILE_SCHEME, 0, ppCombinedUri);
}

HRESULT WINAPI CoInternetCombineIUri(IUri *pBaseUri, IUri *pRelativeUri, DWORD dwCombineFlags,
	IUri **ppCombinedUri, DWORD_PTR dwReserved)
{
	BSTR rel = NULL;
	HRESULT hr;
	if (!pRelativeUri) return E_INVALIDARG;
	hr = IUri_GetRawUri(pRelativeUri, &rel);
	if (FAILED(hr) || !rel)
		hr = IUri_GetAbsoluteUri(pRelativeUri, &rel);
	if (FAILED(hr) || !rel)
		return E_INVALIDARG;
	hr = CoInternetCombineUrlEx(pBaseUri, rel, dwCombineFlags, ppCombinedUri, dwReserved);
	SysFreeString(rel);
	return hr;
}

HRESULT WINAPI CreateURLMonikerEx2(LPMONIKER pMkCtx, IUri *pUri, LPMONIKER *ppmk, DWORD dwFlags)
{
	BSTR url = NULL;
	HRESULT hr;
	if (!pUri || !ppmk) return E_INVALIDARG;
	hr = IUri_GetAbsoluteUri(pUri, &url);
	if (FAILED(hr) || !url)
		hr = IUri_GetRawUri(pUri, &url);
	if (FAILED(hr) || !url)
		return E_INVALIDARG;
	hr = CreateURLMonikerEx(pMkCtx, url, ppmk, dwFlags);
	SysFreeString(url);
	return hr;
}

/* Minimal IUriBuilder supporting SetUserName/SetPassword/CreateUri for XMLHTTPRequest. */
typedef struct {
	IUriBuilder IUriBuilder_iface;
	LONG ref;
	IUri *base;
	BSTR user;
	BSTR pass;
} SimpleUriBuilder;

static inline SimpleUriBuilder *ub_from_iface(IUriBuilder *iface) { return (SimpleUriBuilder *)iface; }

static HRESULT WINAPI SimpleUB_QueryInterface(IUriBuilder *iface, REFIID riid, void **ppv)
{
	if (!ppv) return E_POINTER;
	if (IsEqualGUID(riid, &IID_IUnknown) || IsEqualGUID(riid, &IID_IUriBuilder)) {
		*ppv = iface;
		IUriBuilder_AddRef(iface);
		return S_OK;
	}
	*ppv = NULL;
	return E_NOINTERFACE;
}
static ULONG WINAPI SimpleUB_AddRef(IUriBuilder *iface) { return (ULONG)InterlockedIncrement(&ub_from_iface(iface)->ref); }
static ULONG WINAPI SimpleUB_Release(IUriBuilder *iface)
{
	SimpleUriBuilder *b = ub_from_iface(iface);
	ULONG r = (ULONG)InterlockedDecrement(&b->ref);
	if (!r) {
		if (b->base) IUri_Release(b->base);
		SysFreeString(b->user);
		SysFreeString(b->pass);
		HeapFree(GetProcessHeap(), 0, b);
	}
	return r;
}
static HRESULT WINAPI SimpleUB_CreateUri(IUriBuilder *iface, DWORD cf, DWORD mask, DWORD_PTR res, IUri **out)
{
	SimpleUriBuilder *b = ub_from_iface(iface);
	(void)cf; (void)mask; (void)res;
	if (!out) return E_POINTER;
	*out = NULL;
	if (!b->base) return E_UNEXPECTED;
	IUri_AddRef(b->base);
	*out = b->base;
	return S_OK;
}
static HRESULT WINAPI SimpleUB_CreateUriSimple(IUriBuilder *i, DWORD m, DWORD_PTR r, IUri **o) { return SimpleUB_CreateUri(i, 0, m, r, o); }
static HRESULT WINAPI SimpleUB_CreateUriWithFlags(IUriBuilder *i, DWORD c, DWORD u, DWORD m, DWORD_PTR r, IUri **o) { (void)u; return SimpleUB_CreateUri(i, c, m, r, o); }
static HRESULT WINAPI SimpleUB_GetIUri(IUriBuilder *i, IUri **o) { return SimpleUB_CreateUri(i, 0, 0, 0, o); }
static HRESULT WINAPI SimpleUB_SetIUri(IUriBuilder *i, IUri *u)
{
	SimpleUriBuilder *b = ub_from_iface(i);
	if (b->base) IUri_Release(b->base);
	b->base = u;
	if (u) IUri_AddRef(u);
	return S_OK;
}
static HRESULT WINAPI SimpleUB_GetStr(IUriBuilder *i, DWORD *l, LPCWSTR *p) { (void)i; if (l) *l = 0; if (p) *p = L""; return S_FALSE; }
static HRESULT WINAPI SimpleUB_GetPort(IUriBuilder *i, BOOL *h, DWORD *p) { (void)i; if (h) *h = FALSE; if (p) *p = 0; return S_FALSE; }
static HRESULT WINAPI SimpleUB_SetStr(IUriBuilder *i, LPCWSTR v) { (void)i; (void)v; return S_OK; }
static HRESULT WINAPI SimpleUB_SetPort(IUriBuilder *i, BOOL h, DWORD v) { (void)i; (void)h; (void)v; return S_OK; }
static HRESULT WINAPI SimpleUB_SetUserName(IUriBuilder *i, LPCWSTR v)
{
	SimpleUriBuilder *b = ub_from_iface(i);
	SysFreeString(b->user);
	b->user = v ? SysAllocString(v) : NULL;
	return S_OK;
}
static HRESULT WINAPI SimpleUB_SetPassword(IUriBuilder *i, LPCWSTR v)
{
	SimpleUriBuilder *b = ub_from_iface(i);
	SysFreeString(b->pass);
	b->pass = v ? SysAllocString(v) : NULL;
	return S_OK;
}
static HRESULT WINAPI SimpleUB_RemoveProperties(IUriBuilder *i, DWORD m) { (void)i; (void)m; return S_OK; }
static HRESULT WINAPI SimpleUB_HasBeenModified(IUriBuilder *i, BOOL *m) { (void)i; if (m) *m = FALSE; return S_OK; }

static const IUriBuilderVtbl SimpleUB_vtbl = {
	SimpleUB_QueryInterface,
	SimpleUB_AddRef,
	SimpleUB_Release,
	SimpleUB_CreateUriSimple,
	SimpleUB_CreateUri,
	SimpleUB_CreateUriWithFlags,
	SimpleUB_GetIUri,
	SimpleUB_SetIUri,
	SimpleUB_GetStr,
	SimpleUB_GetStr,
	SimpleUB_GetStr,
	SimpleUB_GetStr,
	SimpleUB_GetPort,
	SimpleUB_GetStr,
	SimpleUB_GetStr,
	SimpleUB_GetStr,
	SimpleUB_SetStr,
	SimpleUB_SetStr,
	SimpleUB_SetPassword,
	SimpleUB_SetStr,
	SimpleUB_SetPort,
	SimpleUB_SetStr,
	SimpleUB_SetStr,
	SimpleUB_SetUserName,
	SimpleUB_RemoveProperties,
	SimpleUB_HasBeenModified,
};

HRESULT WINAPI CreateIUriBuilder(IUri *pIUri, DWORD dwFlags, DWORD_PTR dwReserved, IUriBuilder **ppIUriBuilder)
{
	SimpleUriBuilder *b;
	(void)dwFlags; (void)dwReserved;
	if (!ppIUriBuilder) return E_POINTER;
	b = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*b));
	if (!b) return E_OUTOFMEMORY;
	b->IUriBuilder_iface.lpVtbl = &SimpleUB_vtbl;
	b->ref = 1;
	b->base = pIUri;
	if (pIUri) IUri_AddRef(pIUri);
	*ppIUriBuilder = &b->IUriBuilder_iface;
	return S_OK;
}
"""

MSXML3_GUIDS_C = """\
#include <windows.h>
#include <initguid.h>
#include <oaidl.h>
#include <ocidl.h>
#include <servprov.h>
#include <urlmon.h>
#include <objsafe.h>
#include "msxml.h"
#include "msxml6.h"
#include "xmlparser.h"

DEFINE_GUID(IID_IUnknown, 0x00000000, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IClassFactory, 0x00000001, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IStream, 0x0000000c, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ISequentialStream, 0x0c733a30, 0x2a1c, 0x11ce, 0xad, 0xe5, 0x00, 0xaa, 0x00, 0x44, 0x77, 0x3d);
DEFINE_GUID(IID_IPersist, 0x0000010c, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IPersistStream, 0x00000109, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IPersistStreamInit, 0x7fd52380, 0x4e07, 0x101b, 0xae, 0x2d, 0x08, 0x00, 0x2b, 0x2e, 0xc7, 0x13);
DEFINE_GUID(IID_IPersistMoniker, 0x79eac9c9, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(IID_ISupportErrorInfo, 0xdf0b3d60, 0x548f, 0x101b, 0x8e, 0x65, 0x08, 0x00, 0x2b, 0x2b, 0xd1, 0x19);
DEFINE_GUID(IID_IDispatch, 0x00020400, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IEnumVARIANT, 0x00020404, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IServiceProvider, 0x6d5140c1, 0x7436, 0x11ce, 0x80, 0x34, 0x00, 0xaa, 0x00, 0x60, 0x09, 0xfa);
DEFINE_GUID(IID_IObjectWithSite, 0xfc4801a3, 0x2ba9, 0x11cf, 0xa2, 0x29, 0x00, 0xaa, 0x00, 0x3d, 0x73, 0x52);
DEFINE_GUID(IID_IConnectionPointContainer, 0xb196b284, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IConnectionPoint, 0xb196b286, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IEnumConnections, 0xb196b287, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IEnumConnectionPoints, 0xb196b285, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IPropertyNotifySink, 0x9bfbbc02, 0xeff1, 0x101a, 0x84, 0xed, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IBindStatusCallback, 0x79eac9c1, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(IID_IHttpNegotiate, 0x79eac9d2, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(IID_IAuthenticate, 0x79eac9d0, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(IID_IHttpSecurity, 0x79eac9d7, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(IID_IWindowForBindingUI, 0x79eac9d5, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(IID_IWinInetHttpInfo, 0x79eac9d8, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(IID_IInternetHostSecurityManager, 0x3af280b6, 0xcb3f, 0x11d0, 0x89, 0x1e, 0x00, 0xc0, 0x4f, 0xb6, 0xbf, 0xc4);
DEFINE_GUID(IID_IInternetSecurityManager, 0x79eac9ee, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(IID_IProfferService, 0xcb728b20, 0xf786, 0x11ce, 0x92, 0xad, 0x00, 0xaa, 0x00, 0xa7, 0x4c, 0xd0);
DEFINE_GUID(IID_IDispatchEx, 0xa6ef9860, 0xc720, 0x11d0, 0x93, 0x37, 0x00, 0xa0, 0xc9, 0x0d, 0xca, 0xa9);
DEFINE_GUID(IID_IMonikerProp, 0xa5ca5f7f, 0x1847, 0x4d87, 0x9c, 0x5b, 0x91, 0x85, 0x09, 0xf7, 0x51, 0x1d);
DEFINE_GUID(GUID_NULL, 0x00000000, 0x0000, 0x0000, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
DEFINE_GUID(CLSID_StdGlobalInterfaceTable, 0x00000323, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IGlobalInterfaceTable, 0x00000146, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IObjectIdentity, 0xca04b7e6, 0x0d21, 0x11d1, 0x8c, 0xc5, 0x00, 0xc0, 0x4f, 0xc2, 0xb0, 0x85);
DEFINE_GUID(SID_SContainerDispatch, 0xb722be00, 0x4e68, 0x101b, 0xa2, 0xbc, 0x00, 0xaa, 0x00, 0x40, 0x47, 0x70);
DEFINE_GUID(CLSID_HTMLDocument, 0x25336920, 0x03f9, 0x11cf, 0x8f, 0xd0, 0x00, 0xaa, 0x00, 0x68, 0x6f, 0x13);
DEFINE_GUID(IID_IHTMLDocument2, 0x332c4425, 0x26cb, 0x11d0, 0xb4, 0x83, 0x00, 0xc0, 0x4f, 0xd9, 0x01, 0x19);
DEFINE_GUID(IID_IPersistHistory, 0x91a565c1, 0xe38f, 0x11d0, 0x94, 0xbf, 0x00, 0xa0, 0xc9, 0x05, 0x5c, 0xbf);
DEFINE_GUID(IID_IOleCommandTarget, 0xb722bccb, 0x4e68, 0x101b, 0xa2, 0xbc, 0x00, 0xaa, 0x00, 0x40, 0x47, 0x70);
DEFINE_GUID(IID_IOleObject, 0x00000112, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IMoniker, 0x0000000f, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IBinding, 0x79eac9c0, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(IID_IUri, 0xa39ee748, 0x6a27, 0x4817, 0xa6, 0xf2, 0x13, 0x91, 0x4b, 0xef, 0x58, 0x90);
DEFINE_GUID(IID_IUriBuilder, 0x4221b2e1, 0x8955, 0x46c0, 0xbd, 0x5b, 0xde, 0x98, 0x97, 0x56, 0x5d, 0xe7);
"""

MSXML3_DEF = """\
LIBRARY msxml3.dll
EXPORTS
	MSXML3_6 @6
	MSXML3_7 @7
	MSXML3_8 @8
	MSXML3_9 @9
	MSXML3_10 @10
	MSXML3_11 @11
	MSXML3_12 @12
	DllCanUnloadNow PRIVATE
	DllGetClassObject
	DllRegisterServer PRIVATE
	DllUnregisterServer PRIVATE
"""

MSXML3_RC = """\
#include <windows.h>
#include "resource.h"

VS_VERSION_INFO VERSIONINFO
FILEVERSION 8,110,7601,24402
PRODUCTVERSION 8,110,7601,24402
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
			VALUE "FileDescription", "Wine MSXML 3.0"
			VALUE "FileVersion", "8.110.7601.24402"
			VALUE "InternalName", "msxml3.dll"
			VALUE "OriginalFilename", "msxml3.dll"
			VALUE "ProductName", "Wine MSXML 3.0"
			VALUE "ProductVersion", "8.110.7601.24402"
		END
	END
	BLOCK "VarFileInfo"
	BEGIN
		VALUE "Translation", 0x0409, 0x04b0
	END
END

1 TYPELIB "msxml3_v1.tlb"
DATATYPES XML "datatypes.xsd"
IDI_XML_FILE ICON "res/128.ico"
IDI_XSL_FILE ICON "res/129.ico"
"""


def stage_shims() -> None:
	wine_dir = INC_DIR / "wine"
	wine_dir.mkdir(parents=True, exist_ok=True)
	write_if_changed(wine_dir / "config.h", WINE_CONFIG_H)
	write_if_changed(wine_dir / "port.h", WINE_PORT_H)
	write_if_changed(wine_dir / "debug.h", WINE_DEBUG_H)
	write_if_changed(wine_dir / "list.h", f'#include "{REACTOS_WINE_INC / "list.h"}"\n')
	write_if_changed(wine_dir / "rbtree.h", f'#include "{REACTOS_WINE_INC / "rbtree.h"}"\n')
	write_if_changed(wine_dir / "unicode.h", f'#include "{REACTOS_WINE_INC / "unicode.h"}"\n')
	write_if_changed(wine_dir / "typeof.h", "#pragma once\n")
	write_if_changed(INC_DIR / "config.h", WINE_CONFIG_H)
	write_if_changed(INC_DIR / "inttypes.h", "#pragma once\n#include <stdint.h>\n")
	write_if_changed(INC_DIR / "msxml3_compat.h", MSXML3_COMPAT_H)
	write_if_changed(INC_DIR / "xml2_posix.h", "#pragma once\n#include <sys/stat.h>\n#define stat(x, y) _stat((x), (struct _stat *)(y))\n")
	write_if_changed(INC_DIR / "msxml2did.h", f'#include "{REACTOS_PSDK_INC / "msxml2did.h"}"\n')
	write_if_changed(INC_DIR / "oleauto.h", f'#include "{REACTOS_ROOT / "sdk/include/vcruntime/sal.h"}"\n#include "{REACTOS_PSDK_INC / "oleauto.h"}"\n')
	# Provide a clean libxslt/ directory symlink/wrapper inside INC_DIR so <libxslt/*.h> resolves cleanly.
	xslt_inc_link = INC_DIR / "libxslt"
	if not xslt_inc_link.exists():
		os.symlink(LIBXSLT_PUB_INC, xslt_inc_link)
	write_if_changed(GEN_DIR / "msxml3_extra.c", MSXML3_EXTRA_C)
	write_if_changed(GEN_DIR / "msxml3_guids.c", MSXML3_GUIDS_C)
	write_if_changed(GEN_DIR / "msxml3.def", MSXML3_DEF)
	write_if_changed(GEN_DIR / "msxml3_rsrc.rc", MSXML3_RC)

	# MXXMLWriter ISAXContentHandler::putDocumentLocator must return S_OK (matching VBSAXContentHandler)
	# so SAXXMLReader::parse does not abort with E_NOTIMPL when piping directly to MXXMLWriter.
	mx = (MSXML3_SRC / "mxwriter.c").read_text(errors="replace")
	old_loc = (
		"static HRESULT WINAPI SAXContentHandler_putDocumentLocator(\n"
		"    ISAXContentHandler *iface,\n"
		"    ISAXLocator *locator)\n"
		"{\n"
		"    mxwriter *This = impl_from_ISAXContentHandler( iface );\n"
		"    FIXME(\"(%p)->(%p)\\n\", This, locator);\n"
		"    return E_NOTIMPL;\n"
		"}"
	)
	new_loc = (
		"static HRESULT WINAPI SAXContentHandler_putDocumentLocator(\n"
		"    ISAXContentHandler *iface,\n"
		"    ISAXLocator *locator)\n"
		"{\n"
		"    mxwriter *This = impl_from_ISAXContentHandler( iface );\n"
		"    TRACE(\"(%p)->(%p)\\n\", This, locator);\n"
		"    return S_OK;\n"
		"}"
	)
	assert old_loc in mx, "SAXContentHandler_putDocumentLocator pattern not found in mxwriter.c"
	write_if_changed(GEN_DIR / "mxwriter_patched.c", mx.replace(old_loc, new_loc, 1))


def run_bison(y_file: Path, out_c: Path, prefix: str) -> None:
	out_h = out_c.with_suffix(".h")
	if out_c.exists() and out_h.exists() and out_c.stat().st_mtime >= y_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(["bison", "-p", prefix, "-d", "-o", str(out_c), str(y_file)], check=True)


def run_flex(l_file: Path, out_c: Path) -> None:
	if out_c.exists() and out_c.stat().st_mtime >= l_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(["flex", "-o", str(out_c), str(l_file)], check=True)


def run_widl_header(idl_file: Path, out_h: Path) -> None:
	if out_h.exists() and out_h.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-h", "-H", str(out_h),
			f"-I{MSXML3_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def run_widl_uuids(idl_file: Path, out_c: Path) -> None:
	if out_c.exists() and out_c.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-u", "-U", str(out_c),
			f"-I{MSXML3_SRC}",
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
			f"-I{MSXML3_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "zlib").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "libxml2").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "libxslt").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "msxml3").mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	stage_shims()
	run_bison(MSXML3_SRC / "xslpattern.y", GEN_DIR / "xslpattern.tab.c", "xslpattern_")
	run_flex(MSXML3_SRC / "xslpattern.l", GEN_DIR / "xslpattern.yy.c")
	run_widl_header(REACTOS_PSDK_INC / "asptlb.idl", GEN_DIR / "asptlb.h")
	run_widl_header(REACTOS_PSDK_INC / "urlmon.idl", GEN_DIR / "urlmon.h")
	run_widl_header(REACTOS_PSDK_INC / "msxml.idl", GEN_DIR / "msxml.h")
	run_widl_uuids(REACTOS_PSDK_INC / "msxml.idl", GEN_DIR / "msxml_i.c")
	run_widl_header(REACTOS_PSDK_INC / "msxml2.idl", GEN_DIR / "msxml2.h")
	run_widl_header(REACTOS_PSDK_INC / "msxml6.idl", GEN_DIR / "msxml6.h")
	run_widl_header(MSXML3_SRC / "xmlparser.idl", GEN_DIR / "xmlparser.h")
	run_widl_typelib(MSXML3_SRC / "msxml3_v1.idl", GEN_DIR / "msxml3_v1.tlb")

	common_cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2", "-ffunction-sections", "-fdata-sections",
		"-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-fms-extensions", "-fms-compatibility",
		"-std=gnu99", "-fasync-exceptions",
		*BASE_DEFINES,
		"-include", str(INC_DIR / "msxml3_compat.h"),
		*COMMON_WARNINGS,
		"-Wno-incompatible-library-redeclaration",
		"-Wno-deprecated-non-prototype",
	]

	zlib_cflags = [
		*common_cflags,
		"-DNO_VIZ",
		"-Dopen=_open", "-Dread=_read", "-Dclose=_close", "-Dwrite=_write",
		f"-I{ZLIB_PUB_INC}",
		f"-I{ZLIB_SRC}",
		*standard_sdk_includes(),
	]

	iconv_cflags = [
		*common_cflags,
		f"-I{ICONV_SRC}",
		*standard_sdk_includes(),
	]

	xml2_cflags = [
		*common_cflags,
		"-DLIBXML_STATIC",
		"-D_REENTRANT",
		"-D_MBCS",
		"-D_WINDOWS",
		"-DHAVE_CONFIG_H",
		"-DICONV_CONST=const",
		"-Dopen=_open", "-Dread=_read", "-Dclose=_close", "-Dwrite=_write", "-Dgetcwd=_getcwd",
		"-include", str(INC_DIR / "xml2_posix.h"),
		f"-I{LIBXML2_SRC / 'include'}",
		f"-I{LIBXML2_SRC / 'include/libxml'}",
		f"-I{ICONV_SRC}",
		f"-I{ZLIB_PUB_INC}",
		f"-I{INC_DIR}",
		*standard_sdk_includes(),
	]

	xslt_cflags = [
		*common_cflags,
		"-DLIBXML_STATIC",
		"-DLIBXSLT_STATIC",
		"-DIN_LIBXSLT",
		"-DHAVE_CONFIG_H",
		"-DHAVE_WIN32_THREADS",
		"-D_REENTRANT",
		"-D_MBCS",
		"-D_WINDOWS",
		"-include", str(INC_DIR / "xml2_posix.h"),
		f"-I{LIBXSLT_SRC}",
		f"-I{LIBXSLT_PUB_INC}",
		f"-I{LIBXML2_SRC / 'include'}",
		f"-I{INC_DIR}",
		*standard_sdk_includes(),
	]

	msxml_cflags = [
		*common_cflags,
		"-D__REACTOS__=1",
		"-D_WINE",
		"-DLIBXML_STATIC",
		"-DLIBXSLT_STATIC",
		"-DCOM_NO_WINDOWS_H",
		"-D__WINE_ALLOC_SIZE(x)=",
		"-include", str(MSXML3_SRC / "msvc.h"),
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{MSXML3_SRC}",
		f"-I{LIBXML2_SRC / 'include'}",
		f"-I{LIBXSLT_PUB_INC}",
		*standard_sdk_includes(),
	]

	ninja = [
		f"cc = {CLANG}",
		f"zlib_cflags = {qflags(zlib_cflags)}",
		f"iconv_cflags = {qflags(iconv_cflags)}",
		f"xml2_cflags = {qflags(xml2_cflags)}",
		f"xslt_cflags = {qflags(xslt_cflags)}",
		f"msxml_cflags = {qflags(msxml_cflags)}",
		"",
		"rule cc_zlib",
		"  command = $cc $zlib_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(zlib) $out",
		"rule cc_iconv",
		"  command = $cc $iconv_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(iconv) $out",
		"rule cc_xml2",
		"  command = $cc $xml2_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(libxml2) $out",
		"rule cc_xslt",
		"  command = $cc $xslt_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(libxslt) $out",
		"rule cc_msxml",
		"  command = $cc $msxml_cflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(msxml3) $out",
		"",
	]

	objs: list[Path] = []
	for s in ZLIB_SOURCES:
		src = ZLIB_SRC / s
		obj = OBJ_DIR / "zlib" / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_zlib {esc(str(src))}")

	iconv_obj = OBJ_DIR / "zlib" / "win_iconv.obj"
	objs.append(iconv_obj)
	ninja.append(f"build {esc(str(iconv_obj))}: cc_iconv {esc(str(ICONV_SRC / 'win_iconv.c'))}")

	for s in LIBXML2_SOURCES:
		src = LIBXML2_SRC / s
		obj = OBJ_DIR / "libxml2" / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_xml2 {esc(str(src))}")

	for s in LIBXSLT_SOURCES:
		src = LIBXSLT_SRC / s
		obj = OBJ_DIR / "libxslt" / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_xslt {esc(str(src))}")

	msxml_all: list[Path] = [
		*(
			GEN_DIR / "mxwriter_patched.c" if s == "mxwriter.c"
			else MSXML3_SRC / s
			for s in MSXML3_SOURCES
		),
		GEN_DIR / "xslpattern.tab.c",
		GEN_DIR / "xslpattern.yy.c",
		GEN_DIR / "msxml_i.c",
		GEN_DIR / "msxml3_extra.c",
		GEN_DIR / "msxml3_guids.c",
	]
	for src in msxml_all:
		obj = OBJ_DIR / "msxml3" / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_msxml {esc(str(src))}")
		if src.name in ("msxml3_guids.c", "msxml3_extra.c"):
			ninja.append("  extra = -UCOM_NO_WINDOWS_H")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "msxml3.res"
	if not res_out.exists() or res_out.stat().st_mtime < (GEN_DIR / "msxml3_rsrc.rc").stat().st_mtime:
		compile_rc(
			GEN_DIR / "msxml3_rsrc.rc",
			res_out,
			[
				GEN_DIR,
				MSXML3_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501"],
		)

	out_dll = OUT_DIR / "msxml3.dll"
	out_lib = LIB_DIR / "msxml3.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73800000", "/entry:DllMain",
		f"/def:{GEN_DIR / 'msxml3.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(LIB_DIR / "urlmon.lib"),
		str(LIB_DIR / "wininet.lib"),
		str(LIB_DIR / "ws2_32.lib"),
		str(LIB_DIR / "shlwapi.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] msxml3.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in msxml3.dll: {missing}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)
	return 0


if __name__ == "__main__":
	sys.exit(main())
