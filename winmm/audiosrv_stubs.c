/*
 * No-AudioSrv / no-GFX client stubs for Windows XP SP1 PowerPC winmm.dll.
 *
 * Legacy MME drivers (macsnd.dll via HKLM\...\Drivers32) do not require the
 * WDM AudioSrv RPC service. Returning ERROR_SERVICE_NOT_ACTIVE immediately
 * avoids a 120-second SCM wait loop and lets winmm load Drivers32 directly.
 */

#define UNICODE
#define _UNICODE

#include "winmmi.h"

LONG AudioSrvBinding(void)
{
	return ERROR_SERVICE_NOT_ACTIVE;
}

void AudioSrvBindingFree(void)
{
}

BOOL winmmWaitForService(void)
{
	return FALSE;
}

LONG winmmRegisterSessionNotificationEvent(HANDLE hEvent, PHANDLE phRegNotify)
{
	UNREFERENCED_PARAMETER(hEvent);
	if (phRegNotify != NULL) {
		*phRegNotify = NULL;
	}
	return ERROR_SERVICE_NOT_ACTIVE;
}

LONG winmmUnregisterSessionNotification(HANDLE hRegNotify)
{
	UNREFERENCED_PARAMETER(hRegNotify);
	return ERROR_SUCCESS;
}

LONG winmmSessionConnectState(PINT ConnectState)
{
	if (ConnectState != NULL) {
		*ConnectState = 0; /* WTSActive */
	}
	return ERROR_SUCCESS;
}

LONG wdmDriverOpenDrvRegKey(IN PCTSTR DeviceInterface, IN REGSAM samDesired, OUT HKEY *phkey)
{
	UNREFERENCED_PARAMETER(DeviceInterface);
	UNREFERENCED_PARAMETER(samDesired);
	if (phkey != NULL) {
		*phkey = NULL;
	}
	return ERROR_SERVICE_NOT_ACTIVE;
}

void winmmAdvisePreferredDeviceChange(void)
{
}

LONG winmmGetPnpInfo(OUT LONG *pcbPnpInfo, OUT PMMPNPINFO *ppPnpInfo)
{
	if (pcbPnpInfo != NULL) {
		*pcbPnpInfo = 0;
	}
	if (ppPnpInfo != NULL) {
		*ppPnpInfo = NULL;
	}
	return ERROR_SERVICE_NOT_ACTIVE;
}

WINMMAPI LONG WINAPI gfxModifyGfx(DWORD Id, ULONG Order)
{
	UNREFERENCED_PARAMETER(Id);
	UNREFERENCED_PARAMETER(Order);
	return ERROR_SERVICE_NOT_ACTIVE;
}

WINMMAPI LONG WINAPI gfxAddGfx(
	IN PCWSTR ZoneFactoryDi,
	IN PCWSTR GfxFactoryDi,
	IN ULONG Type,
	IN ULONG Order,
	OUT PULONG pNewId
	)
{
	UNREFERENCED_PARAMETER(ZoneFactoryDi);
	UNREFERENCED_PARAMETER(GfxFactoryDi);
	UNREFERENCED_PARAMETER(Type);
	UNREFERENCED_PARAMETER(Order);
	if (pNewId != NULL) {
		*pNewId = 0;
	}
	return ERROR_SERVICE_NOT_ACTIVE;
}

WINMMAPI LONG WINAPI gfxRemoveGfx(DWORD Id)
{
	UNREFERENCED_PARAMETER(Id);
	return ERROR_SERVICE_NOT_ACTIVE;
}

WINMMAPI LONG WINAPI gfxDestroyDeviceInterfaceList(PDEVICEINTERFACELIST pDiList)
{
	UNREFERENCED_PARAMETER(pDiList);
	return ERROR_SUCCESS;
}

WINMMAPI LONG WINAPI gfxEnumerateGfxs(PCWSTR ZoneFactoryDi, GFXENUMCALLBACK pGfxEnumCallback, PVOID Context)
{
	UNREFERENCED_PARAMETER(ZoneFactoryDi);
	UNREFERENCED_PARAMETER(pGfxEnumCallback);
	UNREFERENCED_PARAMETER(Context);
	return ERROR_SUCCESS;
}

WINMMAPI LONG WINAPI gfxCreateGfxFactoriesList(PCWSTR ZoneFactoryDi, OUT PDEVICEINTERFACELIST *ppDiList)
{
	UNREFERENCED_PARAMETER(ZoneFactoryDi);
	if (ppDiList != NULL) {
		*ppDiList = NULL;
	}
	return ERROR_SERVICE_NOT_ACTIVE;
}

WINMMAPI LONG WINAPI gfxCreateZoneFactoriesList(OUT PDEVICEINTERFACELIST *ppDiList)
{
	if (ppDiList != NULL) {
		*ppDiList = NULL;
	}
	return ERROR_SERVICE_NOT_ACTIVE;
}

WINMMAPI LONG WINAPI gfxBatchChange(
	PGFXREMOVEREQUEST paGfxRemoveRequests,
	ULONG cGfxRemoveRequests,
	PGFXMODIFYREQUEST paGfxModifyRequests,
	ULONG cGfxModifyRequests,
	PGFXADDREQUEST paGfxAddRequests,
	ULONG cGfxAddRequests
	)
{
	UNREFERENCED_PARAMETER(paGfxRemoveRequests);
	UNREFERENCED_PARAMETER(cGfxRemoveRequests);
	UNREFERENCED_PARAMETER(paGfxModifyRequests);
	UNREFERENCED_PARAMETER(cGfxModifyRequests);
	UNREFERENCED_PARAMETER(paGfxAddRequests);
	UNREFERENCED_PARAMETER(cGfxAddRequests);
	return ERROR_SERVICE_NOT_ACTIVE;
}

WINMMAPI LONG WINAPI gfxOpenGfx(DWORD dwGfxId, PHANDLE pFileHandle)
{
	UNREFERENCED_PARAMETER(dwGfxId);
	if (pFileHandle != NULL) {
		*pFileHandle = NULL;
	}
	return ERROR_SERVICE_NOT_ACTIVE;
}

WINMMAPI void WINAPI gfxLogon(DWORD dwProcessId)
{
	UNREFERENCED_PARAMETER(dwProcessId);
}

WINMMAPI void WINAPI gfxLogoff(void)
{
}
