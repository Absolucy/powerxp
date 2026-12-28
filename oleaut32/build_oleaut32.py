#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Wine/ReactOS oleaut32.dll + stdole2.tlb on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

MOD_DIR = Path(__file__).resolve().parent
BUILD_ROOT = MOD_DIR.parent
sys.path.insert(0, str(BUILD_ROOT / "ie"))

from ie_common import (
	BASE_DEFINES,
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

OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
OLEAUT_SRC = REACTOS_ROOT / "dll/win32/oleaut32"
REACTOS_WINE_INC = REACTOS_ROOT / "sdk/include/wine"
REACTOS_PSDK_INC = REACTOS_ROOT / "sdk/include/psdk"
REACTOS_DXSDK_INC = REACTOS_ROOT / "sdk/include/dxsdk"

OLEAUT_SOURCES = [
	"connpt.c",
	"dispatch.c",
	"hash.c",
	"oleaut.c",
	"olefont.c",
	"olepicture.c",
	"olepropframe.c",
	"recinfo.c",
	"safearray.c",
	"typelib.c",
	"varformat.c",
	"variant.c",
	"vartype.c",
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
#define MESSAGE(...) WINE_NO_LOG(__VA_ARGS__)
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

OLEAUT_COMPAT_H = """\
#pragma once
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <math.h>

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef ARRAYSIZE
#define ARRAYSIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef __WINE_ALLOC_SIZE
#define __WINE_ALLOC_SIZE(x)
#endif
#ifndef C_ASSERT
#define C_ASSERT(e) typedef char __oleaut_c_assert__[(e) ? 1 : -1]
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
#define RegDeleteKeyExW(k, s, f, r) RegDeleteKeyW((k), (s))

static inline int oleaut_swprintf(wchar_t *buf, size_t n, const wchar_t *fmt, ...)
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
#define swprintf oleaut_swprintf

#ifndef LOCALE_SNAME
#define LOCALE_SNAME 0x0000005c
#endif
#ifndef LOCALE_RETURN_GENITIVE_NAMES
#define LOCALE_RETURN_GENITIVE_NAMES 0x10000000
#endif
#ifndef MUI_LANGUAGE_NAME
#define MUI_LANGUAGE_NAME 0x8
#endif
#ifndef CAL_SSHORTESTDAYNAME1
#define CAL_SSHORTESTDAYNAME1 0x00000031
#endif
#ifndef WC_ERR_INVALID_CHARS
#define WC_ERR_INVALID_CHARS 0
#endif
#ifndef CSTR_LESS_THAN
#define CSTR_LESS_THAN 1
#define CSTR_EQUAL 2
#define CSTR_GREATER_THAN 3
#endif
#ifndef DECLSPEC_HOTPATCH
#define DECLSPEC_HOTPATCH
#endif
#ifndef FADF_DATADELETED
#define FADF_DATADELETED 0x1000
#endif
#ifndef FADF_CREATEVECTOR
#define FADF_CREATEVECTOR 0x2000
#endif
#ifndef FILE_NAME_NORMALIZED
#define FILE_NAME_NORMALIZED 0x0
#endif
#ifndef VOLUME_NAME_DOS
#define VOLUME_NAME_DOS 0x0
#endif
static inline unsigned long oleaut_GetFinalPathNameByHandleW(void *h, wchar_t *buf, unsigned long cch, unsigned long flags)
{
	(void)h; (void)buf; (void)cch; (void)flags;
	return 0;
}
#define GetFinalPathNameByHandleW oleaut_GetFinalPathNameByHandleW
#ifndef SORT_DIGITSASNUMBERS
#define SORT_DIGITSASNUMBERS 0x00000008
#endif
"""

OLEAUT_STUBS_C = """\
#include <windows.h>
#include <commctrl.h>
#include <urlmon.h>
#include <lzexpand.h>

HINSTANCE hProxyDll = NULL;

HRESULT WINAPI DllCanUnloadNow(void)
{
	return S_FALSE;
}

/* Forward ErrorInfo APIs to ole32.dll (real implementations live in ole32). */
HRESULT WINAPI GetErrorInfo(ULONG dwReserved, IErrorInfo **pperrinfo)
{
	typedef HRESULT (WINAPI *fn_t)(ULONG, IErrorInfo **);
	HMODULE hm = GetModuleHandleW(L"ole32.dll");
	fn_t fn = hm ? (fn_t)GetProcAddress(hm, "GetErrorInfo") : NULL;
	return fn ? fn(dwReserved, pperrinfo) : S_FALSE;
}

HRESULT WINAPI SetErrorInfo(ULONG dwReserved, IErrorInfo *perrinfo)
{
	typedef HRESULT (WINAPI *fn_t)(ULONG, IErrorInfo *);
	HMODULE hm = GetModuleHandleW(L"ole32.dll");
	fn_t fn = hm ? (fn_t)GetProcAddress(hm, "SetErrorInfo") : NULL;
	return fn ? fn(dwReserved, perrinfo) : S_OK;
}

HRESULT WINAPI CreateErrorInfo(ICreateErrorInfo **pperrinfo)
{
	typedef HRESULT (WINAPI *fn_t)(ICreateErrorInfo **);
	HMODULE hm = GetModuleHandleW(L"ole32.dll");
	fn_t fn = hm ? (fn_t)GetProcAddress(hm, "CreateErrorInfo") : NULL;
	return fn ? fn(pperrinfo) : E_NOTIMPL;
}

/* Lazy forwarders for delay-loaded DLLs so oleaut32 has zero circular deps. */
HPROPSHEETPAGE WINAPI CreatePropertySheetPageW(LPCPROPSHEETPAGEW lppsp)
{
	typedef HPROPSHEETPAGE (WINAPI *fn_t)(LPCPROPSHEETPAGEW);
	HMODULE hm = LoadLibraryW(L"comctl32.dll");
	fn_t fn = hm ? (fn_t)GetProcAddress(hm, "CreatePropertySheetPageW") : NULL;
	return fn ? fn(lppsp) : NULL;
}

INT_PTR WINAPI PropertySheetW(LPCPROPSHEETHEADERW lppsph)
{
	typedef INT_PTR (WINAPI *fn_t)(LPCPROPSHEETHEADERW);
	HMODULE hm = LoadLibraryW(L"comctl32.dll");
	fn_t fn = hm ? (fn_t)GetProcAddress(hm, "PropertySheetW") : NULL;
	return fn ? fn(lppsph) : -1;
}

HRESULT WINAPI CreateURLMoniker(LPMONIKER pMkCtx, LPCWSTR szURL, LPMONIKER *ppmk)
{
	typedef HRESULT (WINAPI *fn_t)(LPMONIKER, LPCWSTR, LPMONIKER *);
	HMODULE hm = LoadLibraryW(L"urlmon.dll");
	fn_t fn = hm ? (fn_t)GetProcAddress(hm, "CreateURLMoniker") : NULL;
	return fn ? fn(pMkCtx, szURL, ppmk) : E_NOTIMPL;
}

HRESULT WINAPI CoInternetParseUrl(LPCWSTR pwzUrl, PARSEACTION ParseAction, DWORD dwFlags,
	LPWSTR pszResult, DWORD cchResult, DWORD *pcchResult, DWORD dwReserved)
{
	typedef HRESULT (WINAPI *fn_t)(LPCWSTR, PARSEACTION, DWORD, LPWSTR, DWORD, DWORD *, DWORD);
	HMODULE hm = LoadLibraryW(L"urlmon.dll");
	fn_t fn = hm ? (fn_t)GetProcAddress(hm, "CoInternetParseUrl") : NULL;
	return fn ? fn(pwzUrl, ParseAction, dwFlags, pszResult, cchResult, pcchResult, dwReserved) : E_NOTIMPL;
}

LONG WINAPI GdiGetCharDimensions(HDC hdc, LPTEXTMETRICW lptm, LONG *height)
{
	TEXTMETRICW tm;
	if (!GetTextMetricsW(hdc, &tm))
		return 0;
	if (lptm) *lptm = tm;
	if (height) *height = tm.tmHeight;
	return tm.tmAveCharWidth;
}

/* Minimal Win32 file-backed LZOpenFileW/LZSeek/LZRead/LZClose for TLB_ReadTypeLib. */
static HANDLE g_lz_handles[64];
static CRITICAL_SECTION g_lz_cs;
static LONG g_lz_cs_init = 0;

static void lz_init(void)
{
	if (InterlockedCompareExchange(&g_lz_cs_init, 1, 0) == 0)
		InitializeCriticalSection(&g_lz_cs);
}

INT WINAPI LZOpenFileW(LPWSTR lpszFile, LPOFSTRUCT lpOf, WORD style)
{
	HANDLE h;
	INT i;
	(void)lpOf; (void)style;
	lz_init();
	h = CreateFileW(lpszFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (h == INVALID_HANDLE_VALUE)
		return LZERROR_BADINHANDLE;
	EnterCriticalSection(&g_lz_cs);
	for (i = 0; i < 64; i++) {
		if (!g_lz_handles[i]) {
			g_lz_handles[i] = h;
			LeaveCriticalSection(&g_lz_cs);
			return i;
		}
	}
	LeaveCriticalSection(&g_lz_cs);
	CloseHandle(h);
	return LZERROR_BADINHANDLE;
}

LONG WINAPI LZSeek(INT hFile, LONG lOffset, INT nOrigin)
{
	HANDLE h;
	DWORD method;
	if (hFile < 0 || hFile >= 64 || !g_lz_handles[hFile])
		return LZERROR_BADINHANDLE;
	h = g_lz_handles[hFile];
	method = (nOrigin == 1) ? FILE_CURRENT : (nOrigin == 2 ? FILE_END : FILE_BEGIN);
	return (LONG)SetFilePointer(h, lOffset, NULL, method);
}

INT WINAPI LZRead(INT hFile, LPSTR lpvBuf, INT cbread)
{
	DWORD rd = 0;
	if (hFile < 0 || hFile >= 64 || !g_lz_handles[hFile])
		return LZERROR_BADINHANDLE;
	if (!ReadFile(g_lz_handles[hFile], lpvBuf, (DWORD)cbread, &rd, NULL))
		return LZERROR_READ;
	return (INT)rd;
}

VOID WINAPI LZClose(INT hFile)
{
	if (hFile < 0 || hFile >= 64)
		return;
	lz_init();
	EnterCriticalSection(&g_lz_cs);
	if (g_lz_handles[hFile]) {
		CloseHandle(g_lz_handles[hFile]);
		g_lz_handles[hFile] = NULL;
	}
	LeaveCriticalSection(&g_lz_cs);
}

HRESULT WINAPI WICConvertBitmapSource(REFGUID dstFormat, void *pISrc, void **ppIDst)
{
	(void)dstFormat; (void)pISrc;
	if (ppIDst) *ppIDst = NULL;
	return E_NOTIMPL;
}

BOOL WINAPI OLEAUTPS_DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
	(void)reserved;
	if (reason == DLL_PROCESS_ATTACH)
		hProxyDll = hinst;
	return TRUE;
}

HRESULT WINAPI OLEAUTPS_DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID *ppv)
{
	(void)rclsid; (void)riid;
	if (ppv) *ppv = NULL;
	return CLASS_E_CLASSNOTAVAILABLE;
}

HRESULT WINAPI OLEAUTPS_DllRegisterServer(void)
{
	return S_OK;
}

HRESULT WINAPI OLEAUTPS_DllUnregisterServer(void)
{
	return S_OK;
}

HRESULT WINAPI CreateProxyFromTypeInfo(ITypeInfo *pTypeInfo, IUnknown *pUnkOuter, REFIID riid,
	IRpcProxyBuffer **ppProxy, void **ppv)
{
	(void)pTypeInfo; (void)pUnkOuter; (void)riid;
	if (ppProxy) *ppProxy = NULL;
	if (ppv) *ppv = NULL;
	return E_NOTIMPL;
}

HRESULT WINAPI CreateStubFromTypeInfo(ITypeInfo *pTypeInfo, REFIID riid, IUnknown *pUnkServer,
	IRpcStubBuffer **ppStub)
{
	(void)pTypeInfo; (void)riid; (void)pUnkServer;
	if (ppStub) *ppStub = NULL;
	return E_NOTIMPL;
}

const void *oleaut32_oaidl_ProxyFileInfo[1] = { NULL };

HRESULT WINAPI __wine_register_resources(HMODULE hmod)
{
	(void)hmod;
	return S_OK;
}

HRESULT WINAPI __wine_unregister_resources(HMODULE hmod)
{
	(void)hmod;
	return S_OK;
}

/* Math helpers missing from XP msvcrt.dll (which only exports double ceil/floor). */
float ceilf(float x) { return (float)ceil((double)x); }
float floorf(float x) { return (float)floor((double)x); }

unsigned int get_type_size(ULONG *pFlags, VARTYPE vt)
{
	(void)pFlags;
	if (vt & VT_ARRAY) return 4;
	switch (vt & ~VT_BYREF) {
	case VT_EMPTY:
	case VT_NULL: return 0;
	case VT_I1:
	case VT_UI1: return 1;
	case VT_I2:
	case VT_UI2:
	case VT_BOOL: return 2;
	case VT_I4:
	case VT_UI4:
	case VT_INT:
	case VT_UINT:
	case VT_R4:
	case VT_ERROR:
	case VT_HRESULT:
	case VT_BSTR:
	case VT_UNKNOWN:
	case VT_DISPATCH: return 4;
	case VT_I8:
	case VT_UI8:
	case VT_R8:
	case VT_DATE:
	case VT_CY: return 8;
	case VT_VARIANT:
	case VT_DECIMAL: return 16;
	default: return 0;
	}
}

/* User marshal stubs */
ULONG WINAPI BSTR_UserSize(ULONG *a, ULONG b, BSTR *c) { (void)a; (void)c; return b; }
BYTE * WINAPI BSTR_UserMarshal(ULONG *a, BYTE *b, BSTR *c) { (void)a; (void)c; return b; }
BYTE * WINAPI BSTR_UserUnmarshal(ULONG *a, BYTE *b, BSTR *c) { (void)a; (void)c; return b; }
void WINAPI BSTR_UserFree(ULONG *a, BSTR *b) { (void)a; (void)b; }
ULONG WINAPI VARIANT_UserSize(ULONG *a, ULONG b, VARIANT *c) { (void)a; (void)c; return b; }
BYTE * WINAPI VARIANT_UserMarshal(ULONG *a, BYTE *b, VARIANT *c) { (void)a; (void)c; return b; }
BYTE * WINAPI VARIANT_UserUnmarshal(ULONG *a, BYTE *b, VARIANT *c) { (void)a; (void)c; return b; }
void WINAPI VARIANT_UserFree(ULONG *a, VARIANT *b) { (void)a; (void)b; }
ULONG WINAPI LPSAFEARRAY_UserSize(ULONG *a, ULONG b, LPSAFEARRAY *c) { (void)a; (void)c; return b; }
BYTE * WINAPI LPSAFEARRAY_UserMarshal(ULONG *a, BYTE *b, LPSAFEARRAY *c) { (void)a; (void)c; return b; }
BYTE * WINAPI LPSAFEARRAY_UserUnmarshal(ULONG *a, BYTE *b, LPSAFEARRAY *c) { (void)a; (void)c; return b; }
void WINAPI LPSAFEARRAY_UserFree(ULONG *a, LPSAFEARRAY *b) { (void)a; (void)b; }

/* Spec stubs */
#define STUB_HR(name) HRESULT WINAPI name(void) { return E_NOTIMPL; }
STUB_HR(OACreateTypeLib2)
STUB_HR(LPSAFEARRAY_Size)
STUB_HR(LPSAFEARRAY_Marshal)
STUB_HR(LPSAFEARRAY_Unmarshal)
STUB_HR(SetVarConversionLocaleSetting)
STUB_HR(GetVarConversionLocaleSetting)
STUB_HR(UserHWND_from_local)
STUB_HR(UserHWND_to_local)
STUB_HR(UserHWND_free_inst)
STUB_HR(UserHWND_free_local)
STUB_HR(UserBSTR_from_local)
STUB_HR(UserBSTR_to_local)
STUB_HR(UserBSTR_free_inst)
STUB_HR(UserBSTR_free_local)
STUB_HR(UserVARIANT_from_local)
STUB_HR(UserVARIANT_to_local)
STUB_HR(UserVARIANT_free_inst)
STUB_HR(UserVARIANT_free_local)
STUB_HR(UserEXCEPINFO_from_local)
STUB_HR(UserEXCEPINFO_to_local)
STUB_HR(UserEXCEPINFO_free_inst)
STUB_HR(UserEXCEPINFO_free_local)
STUB_HR(UserMSG_from_local)
STUB_HR(UserMSG_to_local)
STUB_HR(UserMSG_free_inst)
STUB_HR(UserMSG_free_local)
STUB_HR(OleLoadPictureFileEx)
"""

OLEAUT_GUIDS_C = """\
#include <windows.h>
#include <initguid.h>
#include <oaidl.h>
#include <ocidl.h>
#include <olectl.h>
#include <wincodec.h>

DEFINE_GUID(IID_IUnknown, 0x00000000, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IClassFactory, 0x00000001, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IMarshal, 0x00000003, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IStream, 0x0000000c, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IStorage, 0x0000000b, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IRootStorage, 0x00000012, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IPersist, 0x0000010c, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IPersistStream, 0x00000109, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IPersistStreamInit, 0x7fd52380, 0x4e07, 0x101b, 0xae, 0x2d, 0x08, 0x00, 0x2b, 0x2e, 0xc7, 0x13);
DEFINE_GUID(IID_IPersistPropertyBag, 0x37d84f60, 0x42cb, 0x11ce, 0x81, 0x35, 0x00, 0xaa, 0x00, 0x4b, 0xb8, 0x51);
DEFINE_GUID(IID_IPropertyBag, 0x55272a00, 0x42cb, 0x11ce, 0x81, 0x35, 0x00, 0xaa, 0x00, 0x4b, 0xb8, 0x51);
DEFINE_GUID(IID_ISupportErrorInfo, 0xdf0b3d60, 0x548f, 0x101b, 0x8e, 0x65, 0x08, 0x00, 0x2b, 0x2b, 0xd1, 0x19);
DEFINE_GUID(IID_ICreateErrorInfo, 0x22f03340, 0x547d, 0x101b, 0x8e, 0x65, 0x08, 0x00, 0x2b, 0x2b, 0xd1, 0x19);
DEFINE_GUID(IID_IErrorInfo, 0x1cf2b120, 0x547d, 0x101b, 0x8e, 0x65, 0x08, 0x00, 0x2b, 0x2b, 0xd1, 0x19);
DEFINE_GUID(IID_IDispatch, 0x00020400, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ITypeInfo, 0x00020401, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ITypeLib, 0x00020402, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ITypeComp, 0x00020403, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IEnumVARIANT, 0x00020404, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ICreateTypeInfo, 0x00020405, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ICreateTypeLib, 0x00020406, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ICreateTypeInfo2, 0x0002040e, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ICreateTypeLib2, 0x0002040f, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ITypeLib2, 0x00020411, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ITypeInfo2, 0x00020412, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IRecordInfo, 0x0000002f, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_StdOle, 0x00020430, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IConnectionPointContainer, 0xb196b284, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IConnectionPoint, 0xb196b286, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IEnumConnections, 0xb196b287, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IEnumConnectionPoints, 0xb196b285, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IPropertyNotifySink, 0x9bfbbc02, 0xeff1, 0x101a, 0x84, 0xed, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IFont, 0xbef6e002, 0xa874, 0x101a, 0x8b, 0xba, 0x00, 0xaa, 0x00, 0x30, 0x0c, 0xab);
DEFINE_GUID(IID_IFontDisp, 0xbef6e003, 0xa874, 0x101a, 0x8b, 0xba, 0x00, 0xaa, 0x00, 0x30, 0x0c, 0xab);
DEFINE_GUID(IID_IFontEventsDisp, 0x4ef6100a, 0xaf88, 0x11d0, 0x98, 0x46, 0x00, 0xc0, 0x4f, 0xc2, 0x99, 0x93);
DEFINE_GUID(IID_IPicture, 0x7bf80980, 0xbf32, 0x101a, 0x8b, 0xbb, 0x00, 0xaa, 0x00, 0x30, 0x0c, 0xab);
DEFINE_GUID(IID_IPictureDisp, 0x7bf80981, 0xbf32, 0x101a, 0x8b, 0xbb, 0x00, 0xaa, 0x00, 0x30, 0x0c, 0xab);
DEFINE_GUID(IID_IPicture2, 0xf5185dd8, 0x2012, 0x4b0b, 0xaa, 0xd9, 0xf0, 0x52, 0xc6, 0xbd, 0x48, 0x2b);
DEFINE_GUID(IID_IPropertyPage, 0xb196b28d, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IPropertyPage2, 0x01e44665, 0x24ac, 0x101b, 0x84, 0xed, 0x08, 0x00, 0x2b, 0x2e, 0xc7, 0x13);
DEFINE_GUID(IID_IPropertyPageSite, 0xb196b28c, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IPerPropertyBrowsing, 0x376bd3aa, 0x3845, 0x101b, 0x84, 0xed, 0x08, 0x00, 0x2b, 0x2e, 0xc7, 0x13);
DEFINE_GUID(IID_ISpecifyPropertyPages, 0xb196b28b, 0xbab4, 0x101a, 0xb6, 0x9c, 0x00, 0xaa, 0x00, 0x34, 0x1d, 0x07);
DEFINE_GUID(IID_IPSFactoryBuffer, 0xd5f569d0, 0x593b, 0x101a, 0xb5, 0x69, 0x08, 0x00, 0x2b, 0x2d, 0xbf, 0x7a);
DEFINE_GUID(IID_IRpcProxyBuffer, 0xd5f56a34, 0x593b, 0x101a, 0xb5, 0x69, 0x08, 0x00, 0x2b, 0x2d, 0xbf, 0x7a);
DEFINE_GUID(IID_IRpcStubBuffer, 0xd5f56afc, 0x593b, 0x101a, 0xb5, 0x69, 0x08, 0x00, 0x2b, 0x2d, 0xbf, 0x7a);
DEFINE_GUID(IID_IRpcChannelBuffer, 0xd5f56b60, 0x593b, 0x101a, 0xb5, 0x69, 0x08, 0x00, 0x2b, 0x2d, 0xbf, 0x7a);
DEFINE_GUID(IID_ITypeMarshal, 0x0000002d, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IBindStatusCallback, 0x79eac9c1, 0xbaf9, 0x11ce, 0x8c, 0x82, 0x00, 0xaa, 0x00, 0x4b, 0xa9, 0x0b);
DEFINE_GUID(CLSID_StdFont, 0x0be35203, 0x8f91, 0x11ce, 0x9d, 0xe3, 0x00, 0xaa, 0x00, 0x4b, 0xb8, 0x51);
DEFINE_GUID(CLSID_StdPicture, 0x0be35204, 0x8f91, 0x11ce, 0x9d, 0xe3, 0x00, 0xaa, 0x00, 0x4b, 0xb8, 0x51);
DEFINE_GUID(CLSID_PSFactoryBuffer, 0x00020424, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(CLSID_PSDispatch, 0x00020420, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(CLSID_PSEnumVariant, 0x00020421, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(CLSID_PSTypeInfo, 0x00020422, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(CLSID_PSTypeLib, 0x00020423, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(CLSID_PSTypeComp, 0x00020425, 0x0000, 0x0000, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(GUID_NULL, 0x00000000, 0x0000, 0x0000, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
"""

OLEAUT_RC = """\
#include <windows.h>
#include "resource.h"

VS_VERSION_INFO VERSIONINFO
FILEVERSION 5,1,2600,1106
PRODUCTVERSION 5,1,2600,1106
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
			VALUE "FileDescription", "Wine OLE Automation"
			VALUE "FileVersion", "5.1.2600.1106"
			VALUE "InternalName", "oleaut32.dll"
			VALUE "OriginalFilename", "oleaut32.dll"
			VALUE "ProductName", "Wine OLE Automation"
			VALUE "ProductVersion", "5.1.2600.1106"
		END
	END
	BLOCK "VarFileInfo"
	BEGIN
		VALUE "Translation", 0x0409, 0x04b0
	END
END

#include "lang/oleaut32_En.rc"
"""

PPC_DISPCALLFUNC = """\
#elif defined(_M_PPC) || defined(_PPC_)

extern LONGLONG ppc_call_method(void *func, int nwords, const DWORD *words, const double *fregs);
extern float ppc_call_float_method(void *func, int nwords, const DWORD *words, const double *fregs);
extern double ppc_call_double_method(void *func, int nwords, const DWORD *words, const double *fregs);

HRESULT WINAPI DispCallFunc( void* pvInstance, ULONG_PTR oVft, CALLCONV cc, VARTYPE vtReturn,
                             UINT cActuals, VARTYPE* prgvt, VARIANTARG** prgpvarg, VARIANT* pvargResult )
{
    void *func;
    UINT i;
    DWORD *words;
    double fregs[13];
    int nwords = 0;
    int nfregs = 0;

    if (cc != CC_STDCALL && cc != CC_CDECL)
        return E_INVALIDARG;

    if (pvInstance)
    {
        const FARPROC *vtable = *(FARPROC **)pvInstance;
        func = vtable[oVft / sizeof(void *)];
    }
    else
    {
        func = (void *)oVft;
    }

    memset(fregs, 0, sizeof(fregs));
    words = calloc(cActuals * 4 + 16, sizeof(DWORD));
    if (!words)
        return E_OUTOFMEMORY;

    if (pvInstance)
        words[nwords++] = (DWORD)(ULONG_PTR)pvInstance;

    switch (vtReturn)
    {
    case VT_DECIMAL:
    case VT_VARIANT:
        words[nwords++] = (DWORD)(ULONG_PTR)pvargResult;
        break;
    case VT_HRESULT:
        free(words);
        return E_INVALIDARG;
    default:
        break;
    }

    for (i = 0; i < cActuals; i++)
    {
        VARIANT *arg = prgpvarg[i];
        switch (prgvt[i])
        {
        case VT_R8:
        case VT_DATE:
            if (nwords & 1) nwords++;
            if (nfregs < 13) fregs[nfregs++] = V_R8(arg);
            memcpy(&words[nwords], &V_R8(arg), sizeof(double));
            nwords += 2;
            break;
        case VT_R4:
            if (nfregs < 13) fregs[nfregs++] = (double)V_R4(arg);
            words[nwords++] = V_UI4(arg);
            break;
        case VT_I8:
        case VT_UI8:
        case VT_CY:
            if (nwords & 1) nwords++;
            memcpy(&words[nwords], &V_UI8(arg), sizeof(ULONGLONG));
            nwords += 2;
            break;
        case VT_VARIANT:
        case VT_DECIMAL:
            if (nwords & 1) nwords++;
            memcpy(&words[nwords], arg, sizeof(VARIANT));
            nwords += sizeof(VARIANT) / sizeof(DWORD);
            break;
        case VT_I1:
            words[nwords++] = (DWORD)(LONG)V_I1(arg);
            break;
        case VT_UI1:
            words[nwords++] = (DWORD)V_UI1(arg);
            break;
        case VT_I2:
            words[nwords++] = (DWORD)(LONG)V_I2(arg);
            break;
        case VT_UI2:
            words[nwords++] = (DWORD)V_UI2(arg);
            break;
        case VT_BOOL:
            words[nwords++] = (DWORD)(LONG)V_BOOL(arg);
            break;
        default:
            words[nwords++] = V_UI4(arg);
            break;
        }
    }

    switch (vtReturn)
    {
    case VT_DECIMAL:
    case VT_VARIANT:
        ppc_call_method(func, nwords, words, fregs);
        break;
    case VT_R4:
        V_R4(pvargResult) = ppc_call_float_method(func, nwords, words, fregs);
        break;
    case VT_R8:
    case VT_DATE:
        V_R8(pvargResult) = ppc_call_double_method(func, nwords, words, fregs);
        break;
    case VT_I8:
    case VT_UI8:
    case VT_CY:
        V_UI8(pvargResult) = (ULONGLONG)ppc_call_method(func, nwords, words, fregs);
        break;
    case VT_EMPTY:
    case VT_VOID:
        ppc_call_method(func, nwords, words, fregs);
        break;
    default:
        V_UI4(pvargResult) = (ULONG)ppc_call_method(func, nwords, words, fregs);
        break;
    }

    free(words);
    if (vtReturn != VT_VARIANT)
        V_VT(pvargResult) = vtReturn;
    return S_OK;
}

#else  /* __aarch64__ */
"""


def generate_def_from_spec(spec_path: Path, def_path: Path) -> None:
	lines = ["LIBRARY oleaut32.dll", "EXPORTS"]
	for raw in spec_path.read_text(errors="replace").splitlines():
		s = raw.strip()
		if not s or s.startswith("#"):
			continue
		parts = s.split()
		if len(parts) < 3:
			continue
		ord_tok = parts[0]
		kind = parts[1]
		idx = 2
		private = False
		while idx < len(parts) and parts[idx].startswith("-"):
			if parts[idx] == "-private":
				private = True
			idx += 1
		if idx >= len(parts):
			continue
		sym = parts[idx].split("(")[0]
		if ord_tok == "@":
			suffix = " PRIVATE" if private else ""
			lines.append(f"\t{sym}{suffix}")
		else:
			suffix = " PRIVATE" if private else ""
			lines.append(f"\t{sym} @{ord_tok}{suffix}")
	write_if_changed(def_path, "\n".join(lines) + "\n")


def stage_shims() -> None:
	wine_dir = INC_DIR / "wine"
	wine_dir.mkdir(parents=True, exist_ok=True)
	write_if_changed(wine_dir / "config.h", WINE_CONFIG_H)
	write_if_changed(wine_dir / "port.h", WINE_PORT_H)
	write_if_changed(wine_dir / "debug.h", WINE_DEBUG_H)
	write_if_changed(wine_dir / "list.h", f'#include "{REACTOS_WINE_INC / "list.h"}"\n')
	write_if_changed(wine_dir / "asm.h", "#pragma once\n")
	write_if_changed(INC_DIR / "config.h", WINE_CONFIG_H)
	write_if_changed(INC_DIR / "oleaut_compat.h", OLEAUT_COMPAT_H)
	write_if_changed(INC_DIR / "oleauto.h", f'#include "{REACTOS_ROOT / "sdk/include/vcruntime/sal.h"}"\n#include "{REACTOS_PSDK_INC / "oleauto.h"}"\n')
	write_if_changed(GEN_DIR / "oleaut_stubs.c", OLEAUT_STUBS_C)
	write_if_changed(GEN_DIR / "oleaut_guids.c", OLEAUT_GUIDS_C)
	write_if_changed(GEN_DIR / "oleaut32_rsrc.rc", OLEAUT_RC)
	generate_def_from_spec(OLEAUT_SRC / "oleaut32.spec", GEN_DIR / "oleaut32.def")

	# Patch typelib.c to add PowerPC NT DispCallFunc.
	tl = (OLEAUT_SRC / "typelib.c").read_text(errors="replace")
	marker = "#else  /* __aarch64__ */"
	assert marker in tl, "DispCallFunc marker not found in typelib.c"
	write_if_changed(GEN_DIR / "typelib_patched.c", tl.replace(marker, PPC_DISPCALLFUNC, 1))

	# Patch usrmarshal.c for nameless VARIANT union in XP oaidl.h.
	um = (OLEAUT_SRC / "usrmarshal.c").read_text(errors="replace")
	um = um.replace("->n1.n2.wReserved", "->wReserved")
	write_if_changed(GEN_DIR / "usrmarshal_patched.c", um)


def run_widl_header(idl_file: Path, out_h: Path) -> None:
	if out_h.exists() and out_h.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-h", "-H", str(out_h),
			f"-I{OLEAUT_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def build_stdole2_tlb() -> Path:
	tlb_out = OUT_DIR / "stdole2.tlb"
	idl_src = REACTOS_PSDK_INC / "stdole2.idl"
	if tlb_out.exists() and tlb_out.stat().st_mtime >= idl_src.stat().st_mtime:
		return tlb_out
	OUT_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-t", "-o", str(tlb_out),
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_src),
		],
		check=True,
	)
	print(f"[ok] stdole2.tlb ({tlb_out.stat().st_size:,} bytes)")
	return tlb_out


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

	build_stdole2_tlb()
	stage_shims()
	run_widl_header(OLEAUT_SRC / "oleaut32_oaidl.idl", GEN_DIR / "oleaut32_oaidl.h")
	run_widl_header(REACTOS_PSDK_INC / "dxgiformat.idl", GEN_DIR / "dxgiformat.h")
	run_widl_header(REACTOS_PSDK_INC / "wincodec.idl", GEN_DIR / "wincodec.h")

	cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2", "-ffunction-sections", "-fdata-sections",
		"-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-fms-extensions", "-fms-compatibility",
		"-std=gnu99", "-fasync-exceptions",
		*BASE_DEFINES,
		"-D__REACTOS__=1",
		"-D_OLEAUT32_",
		"-D_COMCTL32_",
		"-fno-builtin-ceilf",
		"-fno-builtin-floorf",
		"-DPROXY_DELEGATION",
		"-DWINE_REGISTER_DLL",
		"-DENTRY_PREFIX=OLEAUTPS_",
		"-DPROXY_CLSID=CLSID_PSFactoryBuffer",
		"-D__WINE_ALLOC_SIZE(x)=",
		"-include", str(INC_DIR / "oleaut_compat.h"),
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{OLEAUT_SRC}",
		*standard_sdk_includes(),
		*COMMON_WARNINGS,
		"-Wno-incompatible-library-redeclaration",
	]

	asmflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603",
	]

	ninja = [
		f"cc = {CLANG}",
		f"cflags = {qflags(cflags)}",
		f"asmflags = {qflags(asmflags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule asm",
		"  command = $cc $asmflags -c $in -o $out",
		"  description = ASM $out",
		"",
	]

	objs: list[Path] = []
	for s in OLEAUT_SOURCES:
		if s == "typelib.c":
			src = GEN_DIR / "typelib_patched.c"
		elif s == "usrmarshal.c":
			src = GEN_DIR / "usrmarshal_patched.c"
		else:
			src = OLEAUT_SRC / s
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")

	for extra in (GEN_DIR / "oleaut_stubs.c", GEN_DIR / "oleaut_guids.c"):
		obj = OBJ_DIR / f"{extra.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(extra))}")

	asm_src = MOD_DIR / "ppc_call_method.s"
	asm_obj = OBJ_DIR / "ppc_call_method.obj"
	objs.append(asm_obj)
	ninja.append(f"build {esc(str(asm_obj))}: asm {esc(str(asm_src))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "oleaut32.res"
	if not res_out.exists() or res_out.stat().st_mtime < (GEN_DIR / "oleaut32_rsrc.rc").stat().st_mtime:
		compile_rc(
			GEN_DIR / "oleaut32_rsrc.rc",
			res_out,
			[
				OLEAUT_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501"],
		)

	out_dll = OUT_DIR / "oleaut32.dll"
	out_lib = LIB_DIR / "oleaut32.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x76100000", "/entry:DllMain",
		f"/def:{GEN_DIR / 'oleaut32.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "rpcrt4.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] oleaut32.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in oleaut32.dll: {missing}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)
	return 0


if __name__ == "__main__":
	sys.exit(main())
