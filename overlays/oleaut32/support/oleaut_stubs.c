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
