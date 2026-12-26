/*
 * Safe in-module stubs for optional delayloaded DLLs (powrprof.dll, winsta.dll),
 * Terminal Services spooler init, and COM IIDs (uuid.lib) so built GUI DLLs
 * carry zero runtime imports from unshipped binaries.
 */

#include <windows.h>
#include <guiddef.h>

typedef LONG NTSTATUS;
#ifndef STATUS_SUCCESS
#define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
#endif

const GUID IID_IUnknown = {
	0x00000000, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 }
};

const GUID IID_IDropTarget = {
	0x00000122, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 }
};

NTSTATUS
MultiUserSpoolerInit(
	VOID
	)
{
	return STATUS_SUCCESS;
}

BOOLEAN
WINAPI
GetActivePwrScheme(
	PUINT puiID
	)
{
	if (puiID != NULL) {
		*puiID = 0;
	}
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOLEAN
WINAPI
ReadPwrScheme(
	UINT uiID,
	PVOID pPowerPolicy
	)
{
	UNREFERENCED_PARAMETER(uiID);
	UNREFERENCED_PARAMETER(pPowerPolicy);
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOLEAN
WINAPI
SetActivePwrScheme(
	UINT uiID,
	PVOID pGlobalPowerPolicy,
	PVOID pPowerPolicy
	)
{
	UNREFERENCED_PARAMETER(uiID);
	UNREFERENCED_PARAMETER(pGlobalPowerPolicy);
	UNREFERENCED_PARAMETER(pPowerPolicy);
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOLEAN
WINAPI
WinStationQueryInformationW(
	HANDLE hServer,
	ULONG LogonId,
	ULONG WinStationInformationClass,
	PVOID pWinStationInformation,
	ULONG WinStationInformationLength,
	PULONG pReturnLength
	)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(LogonId);
	UNREFERENCED_PARAMETER(WinStationInformationClass);
	UNREFERENCED_PARAMETER(pWinStationInformation);
	UNREFERENCED_PARAMETER(WinStationInformationLength);
	if (pReturnLength != NULL) {
		*pReturnLength = 0;
	}
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOLEAN
WINAPI
WinStationGetTermSrvCountersValue(
	HANDLE hServer,
	ULONG dwEntries,
	PVOID pCounter
	)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(dwEntries);
	UNREFERENCED_PARAMETER(pCounter);
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOLEAN
WINAPI
WinStationSendMessageW(
	HANDLE hServer,
	ULONG LogonId,
	LPWSTR pTitle,
	ULONG TitleLength,
	LPWSTR pMessage,
	ULONG MessageLength,
	ULONG Style,
	ULONG Timeout,
	PULONG pResponse,
	BOOLEAN DoNotWait
	)
{
	UNREFERENCED_PARAMETER(hServer);
	UNREFERENCED_PARAMETER(LogonId);
	UNREFERENCED_PARAMETER(pTitle);
	UNREFERENCED_PARAMETER(TitleLength);
	UNREFERENCED_PARAMETER(pMessage);
	UNREFERENCED_PARAMETER(MessageLength);
	UNREFERENCED_PARAMETER(Style);
	UNREFERENCED_PARAMETER(Timeout);
	UNREFERENCED_PARAMETER(pResponse);
	UNREFERENCED_PARAMETER(DoNotWait);
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}
