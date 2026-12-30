/* Peer/delay-load stubs for full XP samsrv.dll on PowerXP.
 * Covers unported DC-only dependencies: ntdsa.dll (AD/DS backend, unused in
 * workstation registry mode), kdcsvc.dll, setupapi.dll, and dsupgrad.lib. */
#define WIN32_LEAN_AND_MEAN
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <rpc.h>

/* Local named-pipe user session key (matches samlib_stubs.c SystemFunction028). */
NTSTATUS WINAPI
SystemFunction029(PVOID Handle, PVOID SessionKey)
{
	static const UCHAR localKey[16] = "SystemLibraryDTC";
	(void)Handle;
	if (!SessionKey)
		return STATUS_INVALID_PARAMETER;
	RtlCopyMemory(SessionKey, localKey, sizeof(localKey));
	return STATUS_LOCAL_USER_SESSION_KEY;
}

/* --- Delay-loaded ntdsa.dll / DS loopback stubs (SampUseDsData == FALSE on workstation) --- */
ULONG NTAPI AppendRDN(PVOID a, PVOID b, ULONG c, PVOID d, ULONG e, ULONG f) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; return 1; }
ULONG NTAPI DirAddEntry(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
NTSTATUS NTAPI DirErrorToNtStatus(ULONG e, PVOID r) { (void)e;(void)r; return STATUS_NOT_SUPPORTED; }
DWORD NTAPI DirErrorToWinError(ULONG e, PVOID r) { (void)e;(void)r; return ERROR_NOT_SUPPORTED; }
ULONG NTAPI DirFindEntry(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
PVOID NTAPI DirGetDomainHandle(PVOID a) { (void)a; return NULL; }
ULONG NTAPI DirModifyDN(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirModifyEntry(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirNotifyRegister(PVOID a, PVOID b, PVOID *c) { (void)a;(void)b; if (c) *c = NULL; return 1; }
ULONG NTAPI DirNotifyUnRegister(ULONG a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirOperationControl(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirProtectEntry(PVOID a) { (void)a; return 1; }
ULONG NTAPI DirRead(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirRemoveEntry(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirSearch(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }

NTSTATUS NTAPI DsChangeBootOptions(ULONG a, ULONG b, PVOID c, ULONG d) { (void)a;(void)b;(void)c;(void)d; return STATUS_NOT_SUPPORTED; }
ULONG NTAPI DsCheckConstraint(ULONG a, PVOID b, ULONG c) { (void)a;(void)b;(void)c; return 1; }
NTSTATUS NTAPI DsGetBootOptions(PVOID a, PULONG b) { (void)a; if (b) *b = 0; return STATUS_NOT_SUPPORTED; }
NTSTATUS NTAPI DsInitialize(ULONG a, PVOID b, PVOID c) { (void)a;(void)b;(void)c; return STATUS_NOT_SUPPORTED; }
NTSTATUS NTAPI DsUninitialize(BOOL a) { (void)a; return STATUS_SUCCESS; }
DWORD NTAPI DsaWaitUntilServiceIsRunning(LPWSTR a) { (void)a; return ERROR_SERVICE_NOT_ACTIVE; }
BOOL NTAPI fNullUuid(const UUID *u) {
	static const UUID z = {0};
	return (!u || RtlEqualMemory(u, &z, sizeof(UUID))) ? TRUE : FALSE;
}
NTSTATUS NTAPI GCVerifyCacheLookup(PVOID a, ULONG b, PVOID *c) { (void)a;(void)b; if (c) *c = NULL; return STATUS_NOT_SUPPORTED; }
DWORD NTAPI GetConfigParam(char *k, void *v, DWORD s) { (void)k;(void)v;(void)s; return ERROR_FILE_NOT_FOUND; }
DWORD NTAPI GetConfigParamW(WCHAR *k, void *v, DWORD s) { (void)k;(void)v;(void)s; return ERROR_FILE_NOT_FOUND; }
NTSTATUS NTAPI GetConfigurationName(ULONG a, PULONG b, PVOID c) { (void)a;(void)b;(void)c; return STATUS_NOT_SUPPORTED; }
ULONG NTAPI GetRDNInfoExternal(PVOID a, PVOID b, PULONG c, PULONG d) { (void)a;(void)b;(void)c;(void)d; return 1; }
ULONG NTAPI ImpersonateAnyClient(VOID) { return 1; }
VOID NTAPI UnImpersonateAnyClient(VOID) {}
VOID NTAPI InitCommarg(PVOID a) { (void)a; }
ULONG NTAPI NameMatched(PVOID a, PVOID b) { (void)a;(void)b; return 0; }
ULONG NTAPI QuoteRDNValue(LPCWSTR a, ULONG b, LPWSTR c, ULONG d) { (void)a;(void)b;(void)c;(void)d; return 0; }
ULONG NTAPI TrimDSNameBy(PVOID a, ULONG b, PVOID c) { (void)a;(void)b;(void)c; return 1; }
VOID NTAPI UpdateDSPerfStats(ULONG a, LONG b, ULONG c) { (void)a;(void)b;(void)c; }

PVOID NTAPI THAlloc(ULONG sz) { return LocalAlloc(LPTR, sz); }
VOID NTAPI THFree(PVOID p) { if (p) LocalFree(p); }
VOID NTAPI THClearErrors(VOID) {}
ULONG NTAPI THCreate(ULONG t) { (void)t; return 1; }
ULONG NTAPI THDestroy(VOID) { return 0; }
BOOL NTAPI THQuery(VOID) { return FALSE; }
PVOID NTAPI THSave(VOID) { return NULL; }
VOID NTAPI THRestore(PVOID p) { (void)p; }

/* ntdsa.dll SAM-DS loopback helpers */
NTSTATUS NTAPI SampAddLoopbackTask(PVOID a) { (void)a; return STATUS_NOT_SUPPORTED; }
BOOLEAN NTAPI SampAmIGC(VOID) { return FALSE; }
NTSTATUS NTAPI SampComputeGroupType(ULONG a, ULONG b, PULONG c, PVOID d, PULONG e) { (void)a;(void)b;(void)c;(void)d;(void)e; return STATUS_NOT_SUPPORTED; }
ULONG NTAPI SampDeriveMostBasicDsClass(ULONG c) { return c; }
ULONG NTAPI SampDsAttrFromSamAttr(ULONG a, ULONG b) { (void)a;(void)b; return 0; }
ULONG NTAPI SampDsClassFromSamObjectType(ULONG a) { (void)a; return 0; }
BOOLEAN NTAPI SampExistsDsLoopback(PVOID *a) { if (a) *a = NULL; return FALSE; }
BOOLEAN NTAPI SampExistsDsTransaction(VOID) { return FALSE; }
NTSTATUS NTAPI SampGCLookupNames(ULONG a, PVOID b, PVOID *c) { (void)a;(void)b; if (c) *c = NULL; return STATUS_NONE_MAPPED; }
NTSTATUS NTAPI SampGCLookupSids(ULONG a, PVOID b, PVOID *c) { (void)a;(void)b; if (c) *c = NULL; return STATUS_NONE_MAPPED; }
NTSTATUS NTAPI SampGetAccountCounts(PVOID a, BOOLEAN b, PULONG c, PULONG d, PULONG e) {
	(void)a;(void)b;
	if (c) *c = 0; if (d) *d = 0; if (e) *e = 0;
	return STATUS_NOT_SUPPORTED;
}
NTSTATUS NTAPI SampGetClassAttribute(ULONG a, ULONG b, PULONG c) { (void)a;(void)b; if (c) *c = 0; return STATUS_NOT_SUPPORTED; }
NTSTATUS NTAPI SampGetDisplayEnumerationIndex(PVOID a, ULONG b, PVOID c, PULONG d, PVOID *e) {
	(void)a;(void)b;(void)c;
	if (d) *d = 0; if (e) *e = NULL;
	return STATUS_NOT_SUPPORTED;
}
ULONG NTAPI SampGetDsAttrIdByName(PVOID a) { (void)a; return 0; }
NTSTATUS NTAPI SampGetEnterpriseSidList(PULONG a, PSID **b) { if (a) *a = 0; if (b) *b = NULL; return STATUS_NOT_SUPPORTED; }
NTSTATUS NTAPI SampGetGroupsForToken(PVOID a, ULONG b, PULONG c, PVOID *d) { (void)a;(void)b; if (c) *c = 0; if (d) *d = NULL; return STATUS_NOT_SUPPORTED; }
ULONG NTAPI SampGetLoopbackObjectClassId(PULONG a) { if (a) *a = 0; return 0; }
NTSTATUS NTAPI SampGetMemberships(PVOID a, ULONG b, PVOID c, ULONG d, PULONG e, PVOID *f, PVOID *g, PVOID *h) {
	(void)a;(void)b;(void)c;(void)d;
	if (e) *e = 0; if (f) *f = NULL; if (g) *g = NULL; if (h) *h = NULL;
	return STATUS_NOT_SUPPORTED;
}
NTSTATUS NTAPI SampGetQDIRestart(PVOID a, ULONG b, ULONG c, PVOID *d) { (void)a;(void)b;(void)c; if (d) *d = NULL; return STATUS_NOT_SUPPORTED; }
NTSTATUS NTAPI SampGetServerRoleFromFSMO(PULONG r) { if (r) *r = 3; return STATUS_SUCCESS; }
BOOLEAN NTAPI SampIsSecureLdapConnection(VOID) { return FALSE; }
BOOLEAN NTAPI SampIsWriteLockHeldByDs(VOID) { return FALSE; }
NTSTATUS NTAPI SampMaybeBeginDsTransaction(ULONG a) { (void)a; return STATUS_NOT_SUPPORTED; }
NTSTATUS NTAPI SampMaybeEndDsTransaction(ULONG a) { (void)a; return STATUS_SUCCESS; }
NTSTATUS NTAPI SampNetlogonPing(ULONG a, PVOID b, PVOID c, PVOID d) { (void)a;(void)b;(void)c;(void)d; return STATUS_NOT_SUPPORTED; }
ULONG NTAPI SampSamAttrFromDsAttr(ULONG a, ULONG b) { (void)a;(void)b; return 0; }
ULONG NTAPI SampSamObjectTypeFromDsClass(ULONG a) { (void)a; return 0; }
VOID NTAPI SampSetDsa(BOOLEAN f) { (void)f; }
NTSTATUS NTAPI SampSetIndexRanges(ULONG a, ULONG b, PVOID c, ULONG d, PVOID e, ULONG f, PVOID g, ULONG h, PVOID i, ULONG j) {
	(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;(void)i;(void)j;
	return STATUS_NOT_SUPPORTED;
}
VOID NTAPI SampSetSam(BOOLEAN f) { (void)f; }
VOID NTAPI SampSignalStart(VOID) {}
NTSTATUS NTAPI SampVerifySids(ULONG a, PSID *b, PVOID **c) { (void)a;(void)b; if (c) *c = NULL; return STATUS_NOT_SUPPORTED; }

/* Delay-loaded kdcsvc.dll, setupapi.dll, dsupgrad.lib */
NTSTATUS NTAPI KdcAccountChangeNotification(PSID a, ULONG b, PVOID c, PVOID d, ULONG e, ULONG f, LONG g) {
	(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;
	return STATUS_SUCCESS;
}
BOOL WINAPI SetupOpenLog(BOOL Erase) { (void)Erase; return TRUE; }
BOOL WINAPI SetupLogErrorW(LPCWSTR MessageString, DWORD Severity) { (void)MessageString;(void)Severity; return TRUE; }
VOID WINAPI SetupCloseLog(VOID) {}
NTSTATUS NTAPI SampRegistryToDsUpgrade(WCHAR *a) { (void)a; return STATUS_NOT_SUPPORTED; }
