/* PowerPC glue and optional-driver stubs for Windows XP SP1 win32k.sys. */

#define WATCHDOG_EXPORTS
#include <ntosp.h>
#include <watchdog.h>

/* Compiler-intrinsic fallbacks emitted under -fno-builtin for PPC NT drivers. */
unsigned short _byteswap_ushort(unsigned short x) {
	return __builtin_bswap16(x);
}

unsigned long _byteswap_ulong(unsigned long x) {
	return __builtin_bswap32(x);
}

unsigned long long _byteswap_uint64(unsigned long long x) {
	return __builtin_bswap64(x);
}

/* DirectDraw VPE/WDM kernel helper (dxapi.sys is optional for core GDI/User). */
ULONG DxApiGetVersion(VOID) {
	return 0x100;
}

/* DDI watchdog stubs (watchdog.sys is optional; NULL disables per-PDEV watchdogs cleanly). */
PDEFERRED_WATCHDOG WdAllocateDeferredWatchdog(
	IN PDEVICE_OBJECT DeviceObject,
	IN WD_TIME_TYPE TimeType,
	IN ULONG Tag
) {
	UNREFERENCED_PARAMETER(DeviceObject);
	UNREFERENCED_PARAMETER(TimeType);
	UNREFERENCED_PARAMETER(Tag);
	return NULL;
}

VOID WdFreeDeferredWatchdog(IN PDEFERRED_WATCHDOG Watch) {
	UNREFERENCED_PARAMETER(Watch);
}

VOID WdStartDeferredWatch(IN PDEFERRED_WATCHDOG Watch, IN PKDPC Dpc, IN LONG Period) {
	UNREFERENCED_PARAMETER(Watch);
	UNREFERENCED_PARAMETER(Dpc);
	UNREFERENCED_PARAMETER(Period);
}

VOID WdStopDeferredWatch(IN PDEFERRED_WATCHDOG Watch) {
	UNREFERENCED_PARAMETER(Watch);
}

VOID FASTCALL WdEnterMonitoredSection(IN PDEFERRED_WATCHDOG Watch) {
	UNREFERENCED_PARAMETER(Watch);
}

VOID FASTCALL WdExitMonitoredSection(IN PDEFERRED_WATCHDOG Watch) {
	UNREFERENCED_PARAMETER(Watch);
}

VOID FASTCALL WdSuspendDeferredWatch(IN PDEFERRED_WATCHDOG Watch) {
	UNREFERENCED_PARAMETER(Watch);
}

VOID FASTCALL WdResumeDeferredWatch(IN PDEFERRED_WATCHDOG Watch, IN BOOLEAN Incremental) {
	UNREFERENCED_PARAMETER(Watch);
	UNREFERENCED_PARAMETER(Incremental);
}

VOID WdDdiWatchdogDpcCallback(
	IN PKDPC Dpc,
	IN PVOID DeferredContext,
	IN PVOID SystemArgument1,
	IN PVOID SystemArgument2
) {
	UNREFERENCED_PARAMETER(Dpc);
	UNREFERENCED_PARAMETER(DeferredContext);
	UNREFERENCED_PARAMETER(SystemArgument1);
	UNREFERENCED_PARAMETER(SystemArgument2);
}
