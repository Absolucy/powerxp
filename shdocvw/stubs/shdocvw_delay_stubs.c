/* Clean fallback stubs for shdocvw.dll delay-loaded optional DLLs not built in this stack. */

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

#define STUB_HRESULT(name) HRESULT name(void) { return E_NOTIMPL; }

/* P3P private exports (not exported from wininet.def), inetcomm, msrating, advpack */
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
