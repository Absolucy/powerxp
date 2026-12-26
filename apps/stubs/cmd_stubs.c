/*
 * Minimal delay-load fallback stubs for XP cmd.exe until shell32.dll and mpr.dll
 * are ported (cmd.exe normally delay-loads SHELL32.DLL and MPR.DLL).
 */

#include <windows.h>
#include <shellapi.h>
#include <winnetwk.h>

BOOL WINAPI
ShellExecuteExW(
	LPSHELLEXECUTEINFOW lpExecInfo
)
{
	(void)lpExecInfo;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

DWORD WINAPI
WNetGetConnectionW(
	LPCWSTR lpLocalName,
	LPWSTR lpRemoteName,
	LPDWORD lpnLength
)
{
	(void)lpLocalName;
	(void)lpRemoteName;
	(void)lpnLength;
	return ERROR_NOT_CONNECTED;
}

DWORD WINAPI
WNetAddConnection2W(
	LPNETRESOURCEW lpNetResource,
	LPCWSTR lpPassword,
	LPCWSTR lpUserName,
	DWORD dwFlags
)
{
	(void)lpNetResource;
	(void)lpPassword;
	(void)lpUserName;
	(void)dwFlags;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD WINAPI
WNetCancelConnection2W(
	LPCWSTR lpName,
	DWORD dwFlags,
	BOOL fForce
)
{
	(void)lpName;
	(void)dwFlags;
	(void)fForce;
	return ERROR_NOT_CONNECTED;
}

void WINAPI
SHChangeNotify(
	LONG wEventId,
	UINT uFlags,
	LPCVOID dwItem1,
	LPCVOID dwItem2
)
{
	(void)wEventId;
	(void)uFlags;
	(void)dwItem1;
	(void)dwItem2;
}
