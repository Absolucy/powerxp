/*
 * Minimal stubs for optional DLLs not yet built on XP PPC (htmlhelp, ksuser, etc.).
 */

#include <windows.h>
#include <setupapi.h>

HWND WINAPI HtmlHelpW(HWND hwndCaller, LPCWSTR pszFile, UINT uCommand, DWORD_PTR dwData)
{
	(void)hwndCaller;
	(void)pszFile;
	(void)uCommand;
	(void)dwData;
	return NULL;
}

HWND WINAPI HtmlHelpA(HWND hwndCaller, LPCSTR pszFile, UINT uCommand, DWORD_PTR dwData)
{
	(void)hwndCaller;
	(void)pszFile;
	(void)uCommand;
	(void)dwData;
	return NULL;
}

/* Optional PnP device registry lookup in sndvol32 (falls back cleanly to winmm mixer) */
HDEVINFO WINAPI SetupDiCreateDeviceInfoList(const GUID *ClassGuid, HWND hwndParent)
{
	(void)ClassGuid;
	(void)hwndParent;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return INVALID_HANDLE_VALUE;
}

BOOL WINAPI SetupDiOpenDeviceInterfaceW(
	HDEVINFO DeviceInfoSet,
	PCWSTR DevicePath,
	DWORD OpenFlags,
	PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData)
{
	(void)DeviceInfoSet;
	(void)DevicePath;
	(void)OpenFlags;
	(void)DeviceInterfaceData;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL WINAPI SetupDiGetDeviceInterfaceDetailW(
	HDEVINFO DeviceInfoSet,
	PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData,
	PSP_DEVICE_INTERFACE_DETAIL_DATA_W DeviceInterfaceDetailData,
	DWORD DeviceInterfaceDetailDataSize,
	PDWORD RequiredSize,
	PSP_DEVINFO_DATA DeviceInfoData)
{
	(void)DeviceInfoSet;
	(void)DeviceInterfaceData;
	(void)DeviceInterfaceDetailData;
	(void)DeviceInterfaceDetailDataSize;
	(void)RequiredSize;
	(void)DeviceInfoData;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

HKEY WINAPI SetupDiOpenDevRegKey(
	HDEVINFO DeviceInfoSet,
	PSP_DEVINFO_DATA DeviceInfoData,
	DWORD Scope,
	DWORD HwProfile,
	DWORD KeyType,
	REGSAM samDesired)
{
	(void)DeviceInfoSet;
	(void)DeviceInfoData;
	(void)Scope;
	(void)HwProfile;
	(void)KeyType;
	(void)samDesired;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return INVALID_HANDLE_VALUE;
}

BOOL WINAPI SetupDiDestroyDeviceInfoList(HDEVINFO DeviceInfoSet)
{
	(void)DeviceInfoSet;
	return TRUE;
}

/* Optional IME hooks used by control.exe and timedate.cpl */
BOOL WINAPI ImmDisableIME(DWORD dwThreadId)
{
	(void)dwThreadId;
	return TRUE;
}

HIMC WINAPI ImmAssociateContext(HWND hWnd, HIMC hIMC)
{
	(void)hWnd;
	(void)hIMC;
	return NULL;
}

/* Forward imagehlp!ImageDirectoryEntryToData (used by rundll32) to ntdll */
PVOID WINAPI RtlImageDirectoryEntryToData(PVOID Base, BOOLEAN MappedAsImage, USHORT DirectoryEntry, PULONG Size);

PVOID WINAPI ImageDirectoryEntryToData(PVOID Base, BOOLEAN MappedAsImage, USHORT DirectoryEntry, PULONG Size)
{
	return RtlImageDirectoryEntryToData(Base, MappedAsImage, DirectoryEntry, Size);
}
