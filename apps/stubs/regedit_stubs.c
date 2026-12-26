/*
 * Minimal helpers and optional-DLL fallbacks for Windows XP SP1 PowerPC
 * regedit.exe (shell32, aclui, authz, ole32, htmlhelp, resource viewer).
 */

#include <windows.h>
#include <objbase.h>
#include <initguid.h>
#include <coguid.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>
#include <aclapi.h>

DEFINE_GUID(IID_IPrintDialogCallback, 0x5852a2c3, 0x6530, 0x11d1, 0xb6, 0xa3, 0x00, 0x00, 0xf8, 0x75, 0x7b, 0xf9);

/* ---- Hardware resource descriptor / read-only binary viewer fallbacks ---- */

typedef struct _EDITVALUEPARAM {
	PTSTR pValueName;
	PBYTE pValueData;
	UINT cbValueData;
} EDITVALUEPARAM, *LPEDITVALUEPARAM;

void PrintResourceData(PBYTE pbData, UINT uSize, DWORD dwType)
{
	UNREFERENCED_PARAMETER(pbData);
	UNREFERENCED_PARAMETER(uSize);
	UNREFERENCED_PARAMETER(dwType);
}

void DisplayResourceData(HWND hWnd, DWORD dwType, LPEDITVALUEPARAM lpEditValueParam)
{
	WCHAR buf[256];
	UNREFERENCED_PARAMETER(dwType);
	wsprintfW(
		buf,
		L"Hardware resource descriptor (%u bytes).\nUse Modify Binary Data to inspect raw bytes.",
		lpEditValueParam ? lpEditValueParam->cbValueData : 0
	);
	MessageBoxW(hWnd, buf, L"Resource Data", MB_OK | MB_ICONINFORMATION);
}

void DisplayBinaryData(HWND hWnd, LPEDITVALUEPARAM lpEditValueParam, DWORD dwValueType)
{
	WCHAR buf[1024];
	UINT i, n, pos = 0;
	UNREFERENCED_PARAMETER(dwValueType);
	if (lpEditValueParam == NULL || lpEditValueParam->pValueData == NULL) {
		MessageBoxW(hWnd, L"(empty)", L"Binary Data", MB_OK | MB_ICONINFORMATION);
		return;
	}
	n = lpEditValueParam->cbValueData;
	if (n > 128) {
		n = 128;
	}
	for (i = 0; i < n && pos + 8 < 1024; ++i) {
		pos += (UINT)wsprintfW(buf + pos, L"%02X%s", lpEditValueParam->pValueData[i], ((i & 15) == 15) ? L"\n" : L" ");
	}
	if (lpEditValueParam->cbValueData > n && pos + 32 < 1024) {
		wsprintfW(buf + pos, L"\n... (%u bytes total)", lpEditValueParam->cbValueData);
	}
	MessageBoxW(hWnd, buf, lpEditValueParam->pValueName ? lpEditValueParam->pValueName : L"Binary Data", MB_OK | MB_ICONINFORMATION);
}

/* ---- shell32 / htmlhelp / aclui / authz / ole32 fallbacks ---- */

HWND WINAPI HtmlHelpW(HWND hwndCaller, LPCWSTR pszFile, UINT uCommand, DWORD_PTR dwData)
{
	UNREFERENCED_PARAMETER(hwndCaller);
	UNREFERENCED_PARAMETER(pszFile);
	UNREFERENCED_PARAMETER(uCommand);
	UNREFERENCED_PARAMETER(dwData);
	return NULL;
}

INT WINAPI ShellAboutW(HWND hWnd, LPCWSTR szApp, LPCWSTR szOtherStuff, HICON hIcon)
{
	WCHAR buf[512];
	UNREFERENCED_PARAMETER(hIcon);
	wsprintfW(
		buf,
		L"%s\n%s\nWindows XP SP1 (Build 2600) PowerPC",
		szApp ? szApp : L"Registry Editor",
		szOtherStuff ? szOtherStuff : L""
	);
	MessageBoxW(hWnd, buf, szApp ? szApp : L"About Registry Editor", MB_OK | MB_ICONINFORMATION);
	return 1;
}

UINT WINAPI DragQueryFileW(HDROP hDrop, UINT iFile, LPWSTR lpszFile, UINT cch)
{
	UNREFERENCED_PARAMETER(hDrop);
	UNREFERENCED_PARAMETER(iFile);
	UNREFERENCED_PARAMETER(lpszFile);
	UNREFERENCED_PARAMETER(cch);
	return 0;
}

VOID WINAPI DragFinish(HDROP hDrop)
{
	UNREFERENCED_PARAMETER(hDrop);
}

LPITEMIDLIST WINAPI SHBrowseForFolderW(LPBROWSEINFOW lpbi)
{
	UNREFERENCED_PARAMETER(lpbi);
	return NULL;
}

void WINAPI SHFree(void *pv)
{
	if (pv != NULL) {
		HeapFree(GetProcessHeap(), 0, pv);
	}
}

BOOL WINAPI EditSecurity(HWND hwndOwner, void *psi)
{
	UNREFERENCED_PARAMETER(psi);
	MessageBoxW(hwndOwner, L"Registry Permissions UI requires aclui.dll.", L"Permissions", MB_OK | MB_ICONINFORMATION);
	return FALSE;
}

BOOL WINAPI AuthzInitializeResourceManager(DWORD Flags, void *a, void *b, void *c, LPCWSTR Name, PVOID *phRM)
{
	UNREFERENCED_PARAMETER(Flags);
	UNREFERENCED_PARAMETER(a);
	UNREFERENCED_PARAMETER(b);
	UNREFERENCED_PARAMETER(c);
	UNREFERENCED_PARAMETER(Name);
	if (phRM != NULL) *phRM = NULL;
	return FALSE;
}

BOOL WINAPI AuthzFreeResourceManager(PVOID hRM)
{
	UNREFERENCED_PARAMETER(hRM);
	return TRUE;
}

BOOL WINAPI AuthzInitializeContextFromSid(DWORD Flags, PSID UserSid, PVOID hRM, PLARGE_INTEGER pExp, LUID Id, PVOID DynGroupArgs, PVOID *pAuthzClientContext)
{
	UNREFERENCED_PARAMETER(Flags);
	UNREFERENCED_PARAMETER(UserSid);
	UNREFERENCED_PARAMETER(hRM);
	UNREFERENCED_PARAMETER(pExp);
	UNREFERENCED_PARAMETER(Id);
	UNREFERENCED_PARAMETER(DynGroupArgs);
	if (pAuthzClientContext != NULL) *pAuthzClientContext = NULL;
	return FALSE;
}

BOOL WINAPI AuthzAccessCheck(DWORD Flags, PVOID hCtx, PVOID pReq, PVOID hAudit, PSECURITY_DESCRIPTOR pSD, PSECURITY_DESCRIPTOR *pOptSD, DWORD cOptSD, PVOID pReply, PVOID *phAccessCheckResults)
{
	UNREFERENCED_PARAMETER(Flags);
	UNREFERENCED_PARAMETER(hCtx);
	UNREFERENCED_PARAMETER(pReq);
	UNREFERENCED_PARAMETER(hAudit);
	UNREFERENCED_PARAMETER(pSD);
	UNREFERENCED_PARAMETER(pOptSD);
	UNREFERENCED_PARAMETER(cOptSD);
	UNREFERENCED_PARAMETER(pReply);
	if (phAccessCheckResults != NULL) *phAccessCheckResults = NULL;
	return FALSE;
}

BOOL WINAPI AuthzFreeContext(PVOID hCtx)
{
	UNREFERENCED_PARAMETER(hCtx);
	return TRUE;
}

DWORD WINAPI GetNamedSecurityInfoW(LPWSTR pObjectName, SE_OBJECT_TYPE ObjectType, SECURITY_INFORMATION SecurityInfo, PSID *ppsidOwner, PSID *ppsidGroup, PACL *ppDacl, PACL *ppSacl, PSECURITY_DESCRIPTOR *ppSecurityDescriptor)
{
	UNREFERENCED_PARAMETER(pObjectName);
	UNREFERENCED_PARAMETER(ObjectType);
	UNREFERENCED_PARAMETER(SecurityInfo);
	if (ppsidOwner) *ppsidOwner = NULL;
	if (ppsidGroup) *ppsidGroup = NULL;
	if (ppDacl) *ppDacl = NULL;
	if (ppSacl) *ppSacl = NULL;
	if (ppSecurityDescriptor) *ppSecurityDescriptor = NULL;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD WINAPI SetSecurityInfo(HANDLE handle, SE_OBJECT_TYPE ObjectType, SECURITY_INFORMATION SecurityInfo, PSID psidOwner, PSID psidGroup, PACL pDacl, PACL pSacl)
{
	UNREFERENCED_PARAMETER(handle);
	UNREFERENCED_PARAMETER(ObjectType);
	UNREFERENCED_PARAMETER(SecurityInfo);
	UNREFERENCED_PARAMETER(psidOwner);
	UNREFERENCED_PARAMETER(psidGroup);
	UNREFERENCED_PARAMETER(pDacl);
	UNREFERENCED_PARAMETER(pSacl);
	return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD WINAPI SetNamedSecurityInfoW(LPWSTR pObjectName, SE_OBJECT_TYPE ObjectType, SECURITY_INFORMATION SecurityInfo, PSID psidOwner, PSID psidGroup, PACL pDacl, PACL pSacl)
{
	UNREFERENCED_PARAMETER(pObjectName);
	UNREFERENCED_PARAMETER(ObjectType);
	UNREFERENCED_PARAMETER(SecurityInfo);
	UNREFERENCED_PARAMETER(psidOwner);
	UNREFERENCED_PARAMETER(psidGroup);
	UNREFERENCED_PARAMETER(pDacl);
	UNREFERENCED_PARAMETER(pSacl);
	return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD WINAPI GetInheritanceSourceW(LPWSTR pObjectName, SE_OBJECT_TYPE ObjectType, SECURITY_INFORMATION SecurityInfo, BOOL Container, GUID **pObjectClassGuids, DWORD GuidCount, PACL pAcl, PFN_OBJECT_MGR_FUNCTS pfnArray, PGENERIC_MAPPING pGenericMapping, PINHERITED_FROMW pInheritArray)
{
	UNREFERENCED_PARAMETER(pObjectName);
	UNREFERENCED_PARAMETER(ObjectType);
	UNREFERENCED_PARAMETER(SecurityInfo);
	UNREFERENCED_PARAMETER(Container);
	UNREFERENCED_PARAMETER(pObjectClassGuids);
	UNREFERENCED_PARAMETER(GuidCount);
	UNREFERENCED_PARAMETER(pAcl);
	UNREFERENCED_PARAMETER(pfnArray);
	UNREFERENCED_PARAMETER(pGenericMapping);
	UNREFERENCED_PARAMETER(pInheritArray);
	return ERROR_CALL_NOT_IMPLEMENTED;
}

HRESULT STDAPICALLTYPE CoInitializeEx(LPVOID pvReserved, DWORD dwCoInit)
{
	UNREFERENCED_PARAMETER(pvReserved);
	UNREFERENCED_PARAMETER(dwCoInit);
	return S_OK;
}

HRESULT STDAPICALLTYPE CoCreateInstance(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD dwClsContext, REFIID riid, LPVOID *ppv)
{
	UNREFERENCED_PARAMETER(rclsid);
	UNREFERENCED_PARAMETER(pUnkOuter);
	UNREFERENCED_PARAMETER(dwClsContext);
	UNREFERENCED_PARAMETER(riid);
	if (ppv != NULL) *ppv = NULL;
	return REGDB_E_CLASSNOTREG;
}

void STDAPICALLTYPE CoUninitialize(void)
{
}

void STDAPICALLTYPE ReleaseStgMedium(LPSTGMEDIUM pmedium)
{
	UNREFERENCED_PARAMETER(pmedium);
}

/* __imp_ pointers for dllimport references */
void *__imp_ShellAboutW = (void *)ShellAboutW;
void *__imp_EditSecurity = (void *)EditSecurity;
void *__imp_DragQueryFileW = (void *)DragQueryFileW;
void *__imp_DragFinish = (void *)DragFinish;
void *__imp_SHBrowseForFolderW = (void *)SHBrowseForFolderW;
void *__imp_SHFree = (void *)SHFree;
void *__imp_AuthzInitializeResourceManager = (void *)AuthzInitializeResourceManager;
void *__imp_AuthzFreeResourceManager = (void *)AuthzFreeResourceManager;
void *__imp_AuthzInitializeContextFromSid = (void *)AuthzInitializeContextFromSid;
void *__imp_AuthzAccessCheck = (void *)AuthzAccessCheck;
void *__imp_AuthzFreeContext = (void *)AuthzFreeContext;
void *__imp_GetNamedSecurityInfoW = (void *)GetNamedSecurityInfoW;
void *__imp_SetSecurityInfo = (void *)SetSecurityInfo;
void *__imp_SetNamedSecurityInfoW = (void *)SetNamedSecurityInfoW;
void *__imp_GetInheritanceSourceW = (void *)GetInheritanceSourceW;
void *__imp_CoInitializeEx = (void *)CoInitializeEx;
void *__imp_CoCreateInstance = (void *)CoCreateInstance;
void *__imp_CoUninitialize = (void *)CoUninitialize;
void *__imp_ReleaseStgMedium = (void *)ReleaseStgMedium;
