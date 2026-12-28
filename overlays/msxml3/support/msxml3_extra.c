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
	while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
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
		((pwzURI[0] && pwzURI[1] == L':') || (pwzURI[0] == L'\\' && pwzURI[1] == L'\\'))) {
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
