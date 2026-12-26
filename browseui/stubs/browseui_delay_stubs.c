/* Clean fallback stubs for browseui.dll delay-loaded optional DLLs (wininet, urlmon, imm32, mpr). */

typedef int BOOL;
typedef unsigned long DWORD;
typedef long HRESULT;
typedef unsigned long ULONG_PTR;

#define TRUE 1
#define FALSE 0
#define ERROR_CALL_NOT_IMPLEMENTED 120UL
#define E_NOTIMPL ((HRESULT)0x80004001L)

extern void SetLastError(DWORD dwErrCode);

#define DEFINE_IMP(name) void * const __imp_##name = (void *)&name
#define STUB_HRESULT(name) HRESULT name(void) { return E_NOTIMPL; }
#define STUB_BOOL(name)    BOOL name(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return FALSE; }
#define STUB_DWORD(name)   DWORD name(void) { return ERROR_CALL_NOT_IMPLEMENTED; }
#define STUB_ZERO(name)    ULONG_PTR name(void) { return 0; }

BOOL DelayLoadCC(void) { return TRUE; }

/* urlmon */
STUB_HRESULT(CoInternetParseUrl)
STUB_HRESULT(CoInternetQueryInfo)
STUB_HRESULT(CreateURLMoniker)
STUB_HRESULT(FaultInIEFeature)

/* wininet */
STUB_BOOL(GetUrlCacheEntryInfoExA)
STUB_BOOL(GetUrlCacheEntryInfoExW)
STUB_DWORD(InternetConfirmZoneCrossingW)
STUB_BOOL(InternetCrackUrlW)
DEFINE_IMP(InternetCrackUrlW);
STUB_BOOL(InternetCreateUrlW)
DEFINE_IMP(InternetCreateUrlW);
STUB_BOOL(InternetFortezzaCommand)
STUB_BOOL(InternetGoOnlineW)
STUB_BOOL(InternetQueryFortezzaStatus)

/* imm32 */
STUB_ZERO(ImmGetDefaultIMEWnd)
STUB_DWORD(ImmGetVirtualKey)

/* mpr */
STUB_DWORD(WNetCloseEnum)
STUB_DWORD(WNetDisconnectDialog)
STUB_DWORD(WNetEnumResourceW)
STUB_DWORD(WNetGetLastErrorW)
STUB_DWORD(WNetOpenEnumW)
