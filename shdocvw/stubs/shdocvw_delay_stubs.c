/* Clean fallback stubs for shdocvw.dll delay-loaded optional IE/internet DLLs. */

typedef int BOOL;
typedef unsigned long DWORD;
typedef long HRESULT;
typedef unsigned long ULONG_PTR;

#define TRUE 1
#define FALSE 0
#define ERROR_CALL_NOT_IMPLEMENTED 120UL
#define E_NOTIMPL ((HRESULT)0x80004001L)
#define S_FALSE   ((HRESULT)1L)

extern void SetLastError(DWORD dwErrCode);
extern void *CreatePropertySheetPageW(const void *lppsp);

#define DEFINE_IMP(name) void * const __imp_##name = (void *)&name
#define STUB_HRESULT(name) HRESULT name(void) { return E_NOTIMPL; }
#define STUB_BOOL(name)    BOOL name(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return FALSE; }
#define STUB_DWORD(name)   DWORD name(void) { return ERROR_CALL_NOT_IMPLEMENTED; }
#define STUB_ZERO(name)    ULONG_PTR name(void) { return 0; }
#define STUB_VOID(name)    void name(void) {}

BOOL DelayLoadCC(void) { return TRUE; }
void *SHNoFusionCreatePropertySheetPageW(const void *lppsp) { return CreatePropertySheetPageW(lppsp); }

/* urlmon */
STUB_HRESULT(CoInternetCreateSecurityManager)
STUB_HRESULT(CoInternetGetSecurityUrl)
STUB_HRESULT(CoInternetParseUrl)
STUB_HRESULT(CoInternetQueryInfo)
STUB_HRESULT(CreateAsyncBindCtxEx)
STUB_HRESULT(CreateURLMoniker)
STUB_HRESULT(FaultInIEFeature)
STUB_HRESULT(FindMimeFromData)
STUB_HRESULT(GetMarkOfTheWeb)
STUB_HRESULT(GetSoftwareUpdateInfo)
STUB_HRESULT(IsValidURL)
STUB_HRESULT(ObtainUserAgentString)
STUB_HRESULT(RegisterBindStatusCallback)
STUB_HRESULT(RegisterMediaTypeClass)
STUB_VOID(ReleaseBindInfo)
STUB_HRESULT(RevokeBindStatusCallback)
STUB_HRESULT(SetSoftwareUpdateAdvertisementState)
STUB_HRESULT(URLDownloadToCacheFileW)
STUB_HRESULT(URLDownloadToFileW)
STUB_HRESULT(UrlMkGetSessionOption)
STUB_HRESULT(URLOpenBlockingStreamW)

/* wininet */
STUB_BOOL(CommitUrlCacheEntryA)
STUB_BOOL(CreateUrlCacheContainerA)
STUB_BOOL(CreateUrlCacheEntryW)
STUB_BOOL(DeleteUrlCacheContainerA)
STUB_BOOL(DeleteUrlCacheEntryA)
STUB_BOOL(DeleteUrlCacheEntryW)
STUB_BOOL(ExportCookieFileW)
STUB_BOOL(FindCloseUrlCache)
STUB_ZERO(FindFirstUrlCacheContainerA)
STUB_ZERO(FindFirstUrlCacheContainerW)
STUB_ZERO(FindFirstUrlCacheEntryA)
STUB_ZERO(FindFirstUrlCacheEntryW)
STUB_BOOL(FindNextUrlCacheContainerA)
STUB_BOOL(FindNextUrlCacheContainerW)
STUB_BOOL(FindNextUrlCacheEntryA)
STUB_BOOL(FindNextUrlCacheEntryW)
STUB_BOOL(FreeUrlCacheSpaceW)
STUB_BOOL(GetUrlCacheConfigInfoA)
STUB_BOOL(GetUrlCacheConfigInfoW)
STUB_BOOL(GetUrlCacheEntryInfoA)
STUB_BOOL(GetUrlCacheEntryInfoExA)
STUB_BOOL(GetUrlCacheEntryInfoExW)
STUB_BOOL(GetUrlCacheEntryInfoW)
STUB_BOOL(HttpAddRequestHeadersA)
STUB_ZERO(HttpOpenRequestA)
STUB_BOOL(HttpQueryInfoW)
STUB_BOOL(HttpSendRequestA)
STUB_BOOL(ImportCookieFileW)
STUB_BOOL(InternetCanonicalizeUrlW)
STUB_DWORD(InternetClearAllPerSiteCookieDecisions)
STUB_BOOL(InternetCloseHandle)
STUB_DWORD(InternetConfirmZoneCrossingW)
STUB_ZERO(InternetConnectA)
STUB_BOOL(InternetCrackUrlA)
STUB_BOOL(InternetCrackUrlW)
DEFINE_IMP(InternetCrackUrlW);
STUB_BOOL(InternetCreateUrlW)
DEFINE_IMP(InternetCreateUrlW);
STUB_BOOL(InternetEnumPerSiteCookieDecisionA)
STUB_BOOL(InternetGetConnectedState)
STUB_BOOL(InternetGetConnectedStateExA)
STUB_BOOL(InternetGetPerSiteCookieDecisionW)
STUB_BOOL(InternetGoOnlineW)
STUB_BOOL(InternetInitializeAutoProxyDll)
STUB_ZERO(InternetOpenA)
STUB_BOOL(InternetQueryOptionA)
STUB_BOOL(InternetSetOptionA)
STUB_BOOL(InternetSetOptionW)
STUB_BOOL(InternetSetPerSiteCookieDecisionW)
STUB_ZERO(InternetSetStatusCallbackA)
STUB_BOOL(InternetShowSecurityInfoByURLW)
STUB_BOOL(InternetTimeToSystemTimeW)
STUB_BOOL(IsDomainLegalCookieDomainW)
STUB_BOOL(IsProfilesEnabled)
STUB_DWORD(PrivacySetZonePreferenceW)
STUB_BOOL(ReadUrlCacheEntryStream)
STUB_HRESULT(RegisterUrlCacheNotification)
STUB_ZERO(RetrieveUrlCacheEntryStreamW)
STUB_BOOL(SetUrlCacheEntryGroupW)
STUB_BOOL(SetUrlCacheEntryInfoW)
STUB_BOOL(UnlockUrlCacheEntryStream)

/* mshtml / mlang / inetcomm / msrating / advpack / version */
STUB_HRESULT(ConvertINetMultiByteToUnicode)
STUB_HRESULT(LcidToRfc1766W)
STUB_HRESULT(Rfc1766ToLcidW)
STUB_HRESULT(FindP3PPolicySymbol)
STUB_HRESULT(FreeP3PObject)
STUB_HRESULT(GetP3PPolicy)
STUB_HRESULT(GetP3PRequestStatus)
STUB_HRESULT(MapResourceToPolicy)
STUB_HRESULT(MimeOleCreateMessage)
STUB_HRESULT(MimeOleCreateVirtualStream)
STUB_HRESULT(MimeOleParseMhtmlUrl)
STUB_HRESULT(MimeOleSetCompatMode)
STUB_HRESULT(RatingAccessDeniedDialog2)
STUB_HRESULT(RatingCheckUserAccess)
STUB_HRESULT(RatingCustomCrackData)
STUB_HRESULT(RatingCustomDeleteCrackedData)
HRESULT RatingEnabledQuery(void) { return S_FALSE; }
STUB_HRESULT(RatingFreeDetails)
STUB_HRESULT(RatingObtainCancel)
STUB_HRESULT(RatingObtainQuery)
STUB_HRESULT(RunSetupCommand)
STUB_HRESULT(ShowHTMLDialog)
STUB_HRESULT(ShowHTMLDialogEx)
STUB_HRESULT(ShowModelessHTMLDialog)
STUB_ZERO(GetFileVersionInfoSizeW)
STUB_BOOL(GetFileVersionInfoW)
STUB_BOOL(VerQueryValueW)
