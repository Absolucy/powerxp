/*
 * Minimal helpers and optional-DLL fallbacks for Windows XP SP1 PowerPC
 * taskmgr.exe (shell32, iphlpapi, wtsapi32, winsta, utildll, vdmdbg,
 * msgina, secur32, htmlhelp, mirror, CPrivilegeEnable).
 */

#include <windows.h>
#include <objbase.h>
#include <iphlpapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <wtsapi32.h>
#include <tokenutil.h>

/* ---- CPrivilegeEnable (enable SeDebugPrivilege / SeShutdownPrivilege / etc.) ---- */

static BOOL LookupWellKnownPrivilegeLuid(LPCWSTR pszPrivilege, LUID *pluid)
{
	if (pszPrivilege == NULL || pluid == NULL) {
		return FALSE;
	}
	pluid->HighPart = 0;
	if (lstrcmpiW(pszPrivilege, L"SeDebugPrivilege") == 0) {
		pluid->LowPart = 20;
		return TRUE;
	}
	if (lstrcmpiW(pszPrivilege, L"SeShutdownPrivilege") == 0) {
		pluid->LowPart = 19;
		return TRUE;
	}
	if (lstrcmpiW(pszPrivilege, L"SeIncreaseBasePriorityPrivilege") == 0) {
		pluid->LowPart = 14;
		return TRUE;
	}
	if (lstrcmpiW(pszPrivilege, L"SeRestorePrivilege") == 0) {
		pluid->LowPart = 18;
		return TRUE;
	}
	if (lstrcmpiW(pszPrivilege, L"SeBackupPrivilege") == 0) {
		pluid->LowPart = 17;
		return TRUE;
	}
	return FALSE;
}

CPrivilegeEnable::CPrivilegeEnable(const WCHAR *pszName)
{
	_hToken = NULL;
	_fSet = FALSE;
	if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &_hToken)) {
		_hToken = NULL;
		return;
	}
	LUID luid;
	if (!LookupWellKnownPrivilegeLuid(pszName, &luid)) {
		CloseHandle(_hToken);
		_hToken = NULL;
		return;
	}
	TOKEN_PRIVILEGES tp;
	DWORD cbPrev = sizeof(_tokenPrivilegePrevious);
	tp.PrivilegeCount = 1;
	tp.Privileges[0].Luid = luid;
	tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	if (AdjustTokenPrivileges(_hToken, FALSE, &tp, sizeof(tp), &_tokenPrivilegePrevious, &cbPrev)) {
		_fSet = true;
	}
}

CPrivilegeEnable::~CPrivilegeEnable()
{
	if (_hToken != NULL) {
		if (_fSet) {
			AdjustTokenPrivileges(_hToken, FALSE, &_tokenPrivilegePrevious, sizeof(_tokenPrivilegePrevious), NULL, NULL);
		}
		CloseHandle(_hToken);
		_hToken = NULL;
	}
}

extern "C" {

/* ---- RTL mirroring helpers ---- */

#ifndef WS_EX_LAYOUTRTL
#define WS_EX_LAYOUTRTL 0x00400000L
#endif
#ifndef WS_EX_NOINHERITLAYOUT
#define WS_EX_NOINHERITLAYOUT 0x00100000L
#endif

DWORD dwExStyleRTLMirrorWnd = WS_EX_LAYOUTRTL;
DWORD dwExStyleNoInheritLayout = WS_EX_NOINHERITLAYOUT;

BOOL Mirror_IsEnabledOS(VOID)
{
	return TRUE;
}

BOOL Mirror_IsWindowMirroredRTL(HWND hWnd)
{
	return (GetWindowLongW(hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
}

/* ---- shell32 / shdocvw / msgina helpers ---- */

int WINAPI RunFileDlg(HWND hwndParent, HICON hIcon, LPCWSTR pszWorkingDir, LPCWSTR pszTitle, LPCWSTR pszPrompt, DWORD dwFlags)
{
	UNREFERENCED_PARAMETER(hIcon);
	UNREFERENCED_PARAMETER(pszWorkingDir);
	UNREFERENCED_PARAMETER(pszPrompt);
	UNREFERENCED_PARAMETER(dwFlags);
	MessageBoxW(hwndParent, L"Run dialog requires shell32.dll.", pszTitle ? pszTitle : L"Create New Task", MB_OK | MB_ICONINFORMATION);
	return 0;
}

BOOL WINAPI SHTestTokenPrivilegeW(HANDLE hToken, LPCWSTR pszPrivilegeName)
{
	UNREFERENCED_PARAMETER(hToken);
	UNREFERENCED_PARAMETER(pszPrivilegeName);
	return TRUE;
}

BOOL WINAPI SHTestTokenMembership(HANDLE hToken, ULONG ulRID)
{
	UNREFERENCED_PARAMETER(hToken);
	UNREFERENCED_PARAMETER(ulRID);
	return TRUE;
}

HRESULT WINAPI SHGetUserDisplayName(LPWSTR pszDisplayName, PULONG uLen)
{
	if (pszDisplayName == NULL || uLen == NULL || *uLen == 0) {
		return E_INVALIDARG;
	}
	if (!GetUserNameW(pszDisplayName, uLen)) {
		lstrcpynW(pszDisplayName, L"Administrator", (int)*uLen);
		*uLen = (ULONG)lstrlenW(pszDisplayName) + 1;
	}
	return S_OK;
}

DWORD WINAPI SHRestricted(RESTRICTIONS rest)
{
	UNREFERENCED_PARAMETER(rest);
	return 0;
}

BOOL WINAPI ShellSwitchUser(BOOL fWait)
{
	UNREFERENCED_PARAMETER(fWait);
	return FALSE;
}

INT WINAPI ShellAboutW(HWND hWnd, LPCWSTR szApp, LPCWSTR szOtherStuff, HICON hIcon)
{
	WCHAR buf[512];
	UNREFERENCED_PARAMETER(hIcon);
	wsprintfW(
		buf,
		L"%s\n%s\nWindows XP SP1 (Build 2600) PowerPC",
		szApp ? szApp : L"Windows Task Manager",
		szOtherStuff ? szOtherStuff : L""
	);
	MessageBoxW(hWnd, buf, szApp ? szApp : L"About Task Manager", MB_OK | MB_ICONINFORMATION);
	return 1;
}

BOOL WINAPI Shell_NotifyIconW(DWORD dwMessage, PNOTIFYICONDATAW lpData)
{
	UNREFERENCED_PARAMETER(dwMessage);
	UNREFERENCED_PARAMETER(lpData);
	return FALSE;
}

HWND WINAPI HtmlHelpA(HWND hwndCaller, LPCSTR pszFile, UINT uCommand, DWORD_PTR dwData)
{
	UNREFERENCED_PARAMETER(hwndCaller);
	UNREFERENCED_PARAMETER(pszFile);
	UNREFERENCED_PARAMETER(uCommand);
	UNREFERENCED_PARAMETER(dwData);
	return NULL;
}

/* ---- iphlpapi / ole32 fallbacks ---- */

DWORD WINAPI GetNumberOfInterfaces(PDWORD pdwNumIf)
{
	if (pdwNumIf != NULL) {
		*pdwNumIf = 0;
	}
	return NO_ERROR;
}

DWORD WINAPI GetInterfaceInfo(PIP_INTERFACE_INFO pIfTable, PULONG dwOutBufLen)
{
	if (dwOutBufLen == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	if (pIfTable == NULL || *dwOutBufLen < sizeof(IP_INTERFACE_INFO)) {
		*dwOutBufLen = sizeof(IP_INTERFACE_INFO);
		return ERROR_INSUFFICIENT_BUFFER;
	}
	pIfTable->NumAdapters = 0;
	return NO_ERROR;
}

DWORD WINAPI GetIfEntry(PMIB_IFROW pIfRow)
{
	UNREFERENCED_PARAMETER(pIfRow);
	return ERROR_INVALID_DATA;
}

DWORD WINAPI NhGetInterfaceNameFromDeviceGuid(GUID *pGuid, LPWSTR pwszBuffer, PULONG pulBufferSize, BOOL bCache, BOOL bRefresh)
{
	UNREFERENCED_PARAMETER(pGuid);
	UNREFERENCED_PARAMETER(bCache);
	UNREFERENCED_PARAMETER(bRefresh);
	if (pwszBuffer != NULL && pulBufferSize != NULL && *pulBufferSize >= sizeof(WCHAR)) {
		pwszBuffer[0] = L'\0';
		*pulBufferSize = sizeof(WCHAR);
	}
	return ERROR_NOT_FOUND;
}

HRESULT STDAPICALLTYPE CLSIDFromString(LPOLESTR lpsz, LPCLSID pclsid)
{
	UNREFERENCED_PARAMETER(lpsz);
	if (pclsid != NULL) {
		ZeroMemory(pclsid, sizeof(*pclsid));
	}
	return CO_E_CLASSSTRING;
}

/* ---- wtsapi32 / winsta / utildll / secur32 / vdmdbg fallbacks ---- */

BOOL WINAPI WinStationGetProcessSid(HANDLE hServer, DWORD ProcessId, FILETIME ProcessStartTime, PBYTE pProcessUserSid, PDWORD dwSidSize)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(ProcessId);
	UNREFERENCED_PARAMETER(ProcessStartTime);
	UNREFERENCED_PARAMETER(pProcessUserSid);
	if (dwSidSize != NULL) *dwSidSize = 0;
	return FALSE;
}

VOID WINAPI CachedGetUserFromSid(PSID pSid, PWCHAR pUserName, PULONG cbUserName)
{
	UNREFERENCED_PARAMETER(pSid);
	if (pUserName != NULL && cbUserName != NULL && *cbUserName > 0) {
		lstrcpynW(pUserName, L"SYSTEM", (int)*cbUserName);
		*cbUserName = (ULONG)lstrlenW(pUserName);
	}
}

VOID WINAPI CurrentDateTimeString(LPWSTR pString)
{
	if (pString != NULL) {
		pString[0] = L'\0';
	}
}

BOOLEAN WINAPI GetUserNameExW(int NameFormat, LPWSTR lpNameBuffer, PULONG nSize)
{
	UNREFERENCED_PARAMETER(NameFormat);
	if (lpNameBuffer == NULL || nSize == NULL || *nSize == 0) {
		return FALSE;
	}
	if (!GetUserNameW(lpNameBuffer, nSize)) {
		lstrcpynW(lpNameBuffer, L"Administrator", (int)*nSize);
		*nSize = (ULONG)lstrlenW(lpNameBuffer) + 1;
	}
	return TRUE;
}

INT WINAPI VDMEnumTaskWOWEx(DWORD dwProcessId, void *fp, LPARAM lparam)
{
	UNREFERENCED_PARAMETER(dwProcessId);
	UNREFERENCED_PARAMETER(fp);
	UNREFERENCED_PARAMETER(lparam);
	return 0;
}

BOOL WINAPI VDMTerminateTaskWOW(DWORD dwProcessId, WORD htask)
{
	UNREFERENCED_PARAMETER(dwProcessId);
	UNREFERENCED_PARAMETER(htask);
	return FALSE;
}

BOOL WINAPI WTSEnumerateSessionsW(HANDLE hServer, DWORD Reserved, DWORD Version, PWTS_SESSION_INFOW *ppSessionInfo, DWORD *pCount)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(Reserved);
	UNREFERENCED_PARAMETER(Version);
	if (ppSessionInfo != NULL) *ppSessionInfo = NULL;
	if (pCount != NULL) *pCount = 0;
	return FALSE;
}

BOOL WINAPI WTSQuerySessionInformationW(HANDLE hServer, DWORD SessionId, WTS_INFO_CLASS WTSInfoClass, LPWSTR *ppBuffer, DWORD *pBytesReturned)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(SessionId);
	UNREFERENCED_PARAMETER(WTSInfoClass);
	if (ppBuffer != NULL) *ppBuffer = NULL;
	if (pBytesReturned != NULL) *pBytesReturned = 0;
	return FALSE;
}

VOID WINAPI WTSFreeMemory(PVOID pMemory)
{
	if (pMemory != NULL) {
		LocalFree(pMemory);
	}
}

BOOL WINAPI WTSLogoffSession(HANDLE hServer, DWORD SessionId, BOOL bWait)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(SessionId);
	UNREFERENCED_PARAMETER(bWait);
	return FALSE;
}

BOOL WINAPI WTSDisconnectSession(HANDLE hServer, DWORD SessionId, BOOL bWait)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(SessionId);
	UNREFERENCED_PARAMETER(bWait);
	return FALSE;
}

BOOL WINAPI WTSSendMessageW(HANDLE hServer, DWORD SessionId, LPWSTR pTitle, DWORD TitleLength, LPWSTR pMessage, DWORD MessageLength, DWORD Style, DWORD Timeout, DWORD *pResponse, BOOL bWait)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(SessionId);
	UNREFERENCED_PARAMETER(pTitle);
	UNREFERENCED_PARAMETER(TitleLength);
	UNREFERENCED_PARAMETER(pMessage);
	UNREFERENCED_PARAMETER(MessageLength);
	UNREFERENCED_PARAMETER(Style);
	UNREFERENCED_PARAMETER(Timeout);
	UNREFERENCED_PARAMETER(pResponse);
	UNREFERENCED_PARAMETER(bWait);
	return FALSE;
}

BOOLEAN WINAPI WinStationConnectW(HANDLE hServer, ULONG LogonId, ULONG TargetLogonId, PWSTR pPassword, BOOLEAN bWait)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(LogonId);
	UNREFERENCED_PARAMETER(TargetLogonId);
	UNREFERENCED_PARAMETER(pPassword);
	UNREFERENCED_PARAMETER(bWait);
	return FALSE;
}

BOOLEAN WINAPI WinStationQueryInformationW(HANDLE hServer, ULONG LogonId, ULONG WinStationInformationClass, PVOID pWinStationInformation, ULONG WinStationInformationLength, PULONG pReturnLength)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(LogonId);
	UNREFERENCED_PARAMETER(WinStationInformationClass);
	UNREFERENCED_PARAMETER(pWinStationInformation);
	UNREFERENCED_PARAMETER(WinStationInformationLength);
	if (pReturnLength != NULL) *pReturnLength = 0;
	return FALSE;
}

BOOLEAN WINAPI WinStationShadow(HANDLE hServer, PWSTR pTargetServerName, ULONG TargetLogonId, BYTE HotkeyVk, USHORT HotkeyModifier)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(pTargetServerName);
	UNREFERENCED_PARAMETER(TargetLogonId);
	UNREFERENCED_PARAMETER(HotkeyVk);
	UNREFERENCED_PARAMETER(HotkeyModifier);
	return FALSE;
}

} /* extern "C" */
