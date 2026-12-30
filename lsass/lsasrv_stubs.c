/* Peer and delay-load stubs for full XP lsasrv.dll on PowerXP.
 * Covers unported peer subsystems (DC promotion, DPAPI, Active Directory NTDSA,
 * CryptoAPI/EFS certs, UserEnv, NetAPI/NTDSAPI). */
#define WIN32_LEAN_AND_MEAN
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <wxlpc.h>

extern void *MIDL_user_allocate(size_t size);
extern void MIDL_user_free(void *ptr);

/* --- DNS name comparison (dnsapi.dll extended helper) --- */
int WINAPI
DnsNameCompareEx_W(LPCWSTR pName1, LPCWSTR pName2, DWORD dwReserved)
{
	(void)dwReserved;
	if (!pName1 && !pName2)
		return 0; /* DnsNameCompareEqual */
	if (!pName1 || !pName2)
		return 1; /* DnsNameCompareNotEqual */
	return _wcsicmp(pName1, pName2) == 0 ? 0 : 1;
}

/* --- Netlib / Credential / Misc helpers --- */
LPWSTR WINAPI
NetpAllocWStrFromWStr(LPCWSTR InString)
{
	SIZE_T bytes;
	LPWSTR out;
	if (!InString)
		return NULL;
	bytes = (wcslen(InString) + 1) * sizeof(WCHAR);
	out = (LPWSTR)LocalAlloc(LMEM_FIXED, bytes);
	if (out)
		RtlCopyMemory(out, InString, bytes);
	return out;
}

DWORD WINAPI
I_NetNameCanonicalize(LPCWSTR ServerName, LPWSTR Name, LPWSTR Outbuf,
	DWORD OutbufLen, DWORD NameType, DWORD Flags)
{
	SIZE_T need;
	(void)ServerName; (void)NameType; (void)Flags;
	if (!Name || !Outbuf)
		return ERROR_INVALID_PARAMETER;
	need = (wcslen(Name) + 1) * sizeof(WCHAR);
	if (OutbufLen < need)
		return ERROR_INSUFFICIENT_BUFFER;
	RtlCopyMemory(Outbuf, Name, need);
	return ERROR_SUCCESS;
}

HANDLE WINAPI
NetpEventlogOpen(LPCWSTR Source, ULONG Interval)
{
	(void)Source; (void)Interval;
	return NULL;
}

DWORD WINAPI
NetpEventlogWriteEx(HANDLE Log, DWORD EventId, DWORD EventType,
	LPBYTE RawData, DWORD RawSize, LPWSTR *Strings, DWORD StringCount)
{
	(void)Log; (void)EventId; (void)EventType;
	(void)RawData; (void)RawSize; (void)Strings; (void)StringCount;
	return ERROR_SUCCESS;
}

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

BOOL WINAPI
FileEncryptionStatusW(LPCWSTR lpFileName, LPDWORD lpStatus)
{
	(void)lpFileName;
	if (lpStatus)
		*lpStatus = 0;
	return FALSE;
}

VOID WINAPI
CredFree(PVOID Buffer)
{
	if (Buffer)
		LocalFree(Buffer);
}

BOOL WINAPI
CredUnmarshalCredentialW(LPCWSTR MarshaledCredential, PULONG CredType, PVOID *Credential)
{
	(void)MarshaledCredential; (void)CredType;
	if (Credential)
		*Credential = NULL;
	SetLastError(ERROR_NOT_SUPPORTED);
	return FALSE;
}

NTSTATUS NTAPI
CredpEncodeCredential(PVOID p1, PVOID p2, PVOID p3, PVOID p4)
{
	(void)p1; (void)p2; (void)p3; (void)p4;
	return STATUS_NOT_SUPPORTED;
}

NTSTATUS NTAPI
CredpDecodeCredential(PVOID p1, PVOID p2, PVOID p3, PVOID p4)
{
	(void)p1; (void)p2; (void)p3; (void)p4;
	return STATUS_NOT_SUPPORTED;
}

/* --- Cross-domain remote LSA lookup client stubs (workstation has no DC trust) --- */
NTSTATUS NTAPI
LsaICLookupNames(PVOID h, ULONG f, ULONG c, PVOID n, PVOID *r, PVOID *s, ULONG l, PULONG m, ULONG cl, ULONG o)
{
	(void)h; (void)f; (void)c; (void)n; (void)r; (void)s; (void)l; (void)m; (void)cl; (void)o;
	return STATUS_NONE_MAPPED;
}

NTSTATUS NTAPI
LsaICLookupNamesWithCreds(PVOID s, PVOID a, PVOID p, ULONG f, ULONG c, PVOID n, PVOID *r, PVOID *ts, ULONG l, PULONG m, ULONG cl, ULONG o)
{
	(void)s; (void)a; (void)p; (void)f; (void)c; (void)n; (void)r; (void)ts; (void)l; (void)m; (void)cl; (void)o;
	return STATUS_NONE_MAPPED;
}

NTSTATUS NTAPI
LsaICLookupSids(PVOID h, PVOID sl, PVOID *r, PVOID *n, ULONG l, PULONG m, ULONG cl, ULONG o)
{
	(void)h; (void)sl; (void)r; (void)n; (void)l; (void)m; (void)cl; (void)o;
	return STATUS_NONE_MAPPED;
}

NTSTATUS NTAPI
LsaICLookupSidsWithCreds(PVOID s, PVOID a, PVOID p, PVOID sl, PVOID *r, PVOID *n, ULONG l, PULONG m, ULONG cl, ULONG o)
{
	(void)s; (void)a; (void)p; (void)sl; (void)r; (void)n; (void)l; (void)m; (void)cl; (void)o;
	return STATUS_NONE_MAPPED;
}

/* --- DPAPI server stubs (dpapisvc depends on unported crypt32) --- */
NTSTATUS NTAPI
DPAPIInitialize(PVOID FunctionTable)
{
	(void)FunctionTable;
	return STATUS_SUCCESS;
}

NTSTATUS NTAPI
LsaICryptProtectData(PVOID p1, ULONG u1, PVOID p2, ULONG u2, PVOID p3, ULONG u3,
	PVOID p4, PVOID p5, ULONG u4, PVOID *out, PULONG outLen)
{
	(void)p1; (void)u1; (void)p2; (void)u2; (void)p3; (void)u3;
	(void)p4; (void)p5; (void)u4;
	if (out) *out = NULL;
	if (outLen) *outLen = 0;
	return STATUS_NOT_SUPPORTED;
}

NTSTATUS NTAPI
LsaICryptUnprotectData(PVOID p1, ULONG u1, PVOID p2, ULONG u2, PVOID p3, ULONG u3,
	PVOID p4, PVOID p5, ULONG u4, PVOID *out, PULONG outLen)
{
	(void)p1; (void)u1; (void)p2; (void)u2; (void)p3; (void)u3;
	(void)p4; (void)p5; (void)u4;
	if (out) *out = NULL;
	if (outLen) *outLen = 0;
	return STATUS_NOT_SUPPORTED;
}

/* --- DC Promote/Demote stubs (dsrolsrv.lib, not applicable to workstation) --- */
NTSTATUS NTAPI DsRolepInitialize(VOID) { return STATUS_SUCCESS; }
NTSTATUS NTAPI DsRolepInitializePhase2(VOID) { return STATUS_SUCCESS; }
DWORD NTAPI DsRolerDcAsDc(PVOID a, PVOID b, PVOID c, PVOID d, PVOID e, PVOID f, PVOID g, PVOID h, PVOID i, PVOID j, PVOID k, PVOID l, PVOID m, PVOID n, PVOID o, PVOID p)
{
	(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;
	(void)i;(void)j;(void)k;(void)l;(void)m;(void)n;(void)o;(void)p;
	return ERROR_NOT_SUPPORTED;
}
DWORD NTAPI DsRolerDcAsReplica(PVOID a, PVOID b, PVOID c, PVOID d, PVOID e, PVOID f, PVOID g, PVOID h, PVOID i, PVOID j, PVOID k, PVOID l, PVOID m, PVOID n)
{
	(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;
	(void)h;(void)i;(void)j;(void)k;(void)l;(void)m;(void)n;
	return ERROR_NOT_SUPPORTED;
}
DWORD NTAPI DsRolerDemoteDc(PVOID a, PVOID b, PVOID c, PVOID d, PVOID e, PVOID f, PVOID g, PVOID h, PVOID i, PVOID j)
{
	(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;(void)i;(void)j;
	return ERROR_NOT_SUPPORTED;
}
DWORD NTAPI DsRolerGetDcOperationProgress(PVOID a, PVOID b, PVOID c)
{
	(void)a;(void)b;(void)c;
	return ERROR_NOT_SUPPORTED;
}
DWORD NTAPI DsRolerGetDcOperationResults(PVOID a, PVOID b, PVOID c)
{
	(void)a;(void)b;(void)c;
	return ERROR_NOT_SUPPORTED;
}

/* --- Delay-loaded Active Directory (ntdsa.dll) stubs (unused on workstation) --- */
BOOLEAN NTAPI SampExistsDsTransaction(VOID) { return FALSE; }
VOID NTAPI SampSetDsa(BOOLEAN f) { (void)f; }
NTSTATUS NTAPI SampGetClassAttribute(ULONG a, ULONG b, PULONG c) { (void)a; (void)b; if (c) *c = 0; return STATUS_NOT_SUPPORTED; }
ULONG NTAPI AppendRDN(PVOID a, PVOID b, ULONG c, PVOID d, ULONG e, ULONG f) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; return 1; }
ULONG NTAPI CrackSingleName(ULONG a, ULONG b, PVOID c, ULONG d, ULONG e, PVOID f, ULONG g, PVOID h, PULONG i, PVOID j)
{ (void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;(void)i;(void)j; return 1; }
ULONG NTAPI DirAddEntry(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirBind(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirFindEntry(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
PVOID NTAPI DirGetDomainHandle(PVOID a) { (void)a; return NULL; }
ULONG NTAPI DirModifyDN(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirModifyEntry(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirNotifyRegister(PVOID a, PVOID b, PVOID *c) { (void)a; (void)b; if (c) *c = NULL; return 1; }
ULONG NTAPI DirNotifyUnRegister(ULONG a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirPrepareForImpersonate(ULONG a, ULONG b, PVOID *c) { (void)a; (void)b; if (c) *c = NULL; return 1; }
ULONG NTAPI DirRead(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirRemoveEntry(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
ULONG NTAPI DirSearch(PVOID a, PVOID *b) { (void)a; if (b) *b = NULL; return 1; }
VOID NTAPI DirStopImpersonating(ULONG a, ULONG b, PVOID c) { (void)a; (void)b; (void)c; }
ULONG NTAPI DirTransactControl(ULONG a) { (void)a; return 1; }
BOOL NTAPI DsIsBeingBackSynced(VOID) { return FALSE; }
NTSTATUS NTAPI FindNetbiosDomainName(PVOID a, PULONG b, PVOID c) { (void)a; (void)b; (void)c; return STATUS_NOT_SUPPORTED; }
NTSTATUS NTAPI GetConfigurationName(ULONG a, PULONG b, PVOID c) { (void)a; (void)b; (void)c; return STATUS_NOT_SUPPORTED; }
ULONG NTAPI GetRDNInfoExternal(PVOID a, PVOID b, PULONG c, PULONG d) { (void)a; (void)b; (void)c; (void)d; return 1; }
ULONG NTAPI ImpersonateAnyClient(VOID) { return 1; }
VOID NTAPI UnImpersonateAnyClient(VOID) {}
VOID NTAPI InitCommarg(PVOID a) { (void)a; }
BOOL NTAPI IsMangledRDNExternal(PVOID a, ULONG b, PULONG c) { (void)a; (void)b; (void)c; return FALSE; }
ULONG NTAPI MatchCrossRefByNetbiosName(PVOID a, PVOID b, ULONG c) { (void)a; (void)b; (void)c; return 1; }
ULONG NTAPI MatchDomainDnByDnsName(PVOID a, PVOID b, ULONG c) { (void)a; (void)b; (void)c; return 1; }
ULONG NTAPI MatchDomainDnByNetbiosName(PVOID a, PVOID b, ULONG c) { (void)a; (void)b; (void)c; return 1; }
ULONG NTAPI TrimDSNameBy(PVOID a, ULONG b, PVOID c) { (void)a; (void)b; (void)c; return 1; }
PVOID NTAPI THAlloc(ULONG sz) { return LocalAlloc(LPTR, sz); }
VOID NTAPI THFree(PVOID p) { if (p) LocalFree(p); }
VOID NTAPI THClearErrors(VOID) {}
ULONG NTAPI THCreate(ULONG t) { (void)t; return 1; }
ULONG NTAPI THDestroy(VOID) { return 0; }
BOOL NTAPI THQuery(VOID) { return FALSE; }
PVOID NTAPI THSave(VOID) { return NULL; }
VOID NTAPI THRestore(PVOID p) { (void)p; }

/* --- Delay-loaded NetAPI / NTDSAPI / UserEnv / AutoEnroll / CryptoAPI stubs --- */
DWORD WINAPI NetApiBufferFree(LPVOID p) { if (p) LocalFree(p); return ERROR_SUCCESS; }
DWORD WINAPI NetShareGetInfo(LPWSTR s, LPWSTR n, DWORD l, LPBYTE *b) { (void)s;(void)n;(void)l; if (b) *b = NULL; return ERROR_NOT_SUPPORTED; }
DWORD WINAPI NetUserGetInfo(LPCWSTR s, LPCWSTR u, DWORD l, LPBYTE *b) { (void)s;(void)u;(void)l; if (b) *b = NULL; return ERROR_NOT_SUPPORTED; }
DWORD WINAPI DsGetDcNameW(LPCWSTR c, LPCWSTR d, GUID *g, LPCWSTR s, ULONG f, PVOID *i) { (void)c;(void)d;(void)g;(void)s;(void)f; if (i) *i = NULL; return ERROR_NO_SUCH_DOMAIN; }
DWORD WINAPI DsEnumerateDomainTrustsW(LPWSTR s, ULONG f, PVOID *d, PULONG c) { (void)s;(void)f; if (d) *d = NULL; if (c) *c = 0; return ERROR_NO_SUCH_DOMAIN; }
DWORD WINAPI DsBindW(LPCWSTR d, LPCWSTR n, HANDLE *h) { (void)d;(void)n; if (h) *h = NULL; return ERROR_NO_SUCH_DOMAIN; }
DWORD WINAPI DsUnBindW(HANDLE *h) { if (h) *h = NULL; return ERROR_SUCCESS; }
DWORD WINAPI DsCrackNamesW(HANDLE h, DWORD f, DWORD o, DWORD d, DWORD c, LPCWSTR *n, PVOID *r) { (void)h;(void)f;(void)o;(void)d;(void)c;(void)n; if (r) *r = NULL; return ERROR_NO_SUCH_DOMAIN; }
DWORD WINAPI DsCrackSpn3W(LPCWSTR s, DWORD l, DWORD *a, LPWSTR b, DWORD *c, LPWSTR d, DWORD *e, LPWSTR f, DWORD *g, LPWSTR h, DWORD *i, LPWSTR j)
{ (void)s;(void)l;(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;(void)i;(void)j; return ERROR_INVALID_PARAMETER; }
VOID WINAPI DsFreeNameResultW(PVOID r) { (void)r; }

BOOL WINAPI LoadUserProfileW(HANDLE t, PVOID p) { (void)t; (void)p; SetLastError(ERROR_NOT_SUPPORTED); return FALSE; }
BOOL WINAPI UnloadUserProfile(HANDLE t, HANDLE p) { (void)t; (void)p; return TRUE; }
BOOL WINAPI RegisterGPNotification(HANDLE e, BOOL m) { (void)e; (void)m; return FALSE; }
BOOL WINAPI UnregisterGPNotification(HANDLE e) { (void)e; return TRUE; }
HRESULT WINAPI CACreateLocalAutoEnrollmentObject(LPCWSTR a, PVOID b, PVOID c, DWORD d) { (void)a;(void)b;(void)c;(void)d; return E_NOTIMPL; }

BOOL WINAPI CryptUIWizCertRequest(DWORD a, HWND b, LPCWSTR c, PVOID d, PVOID e, PVOID f) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; SetLastError(ERROR_NOT_SUPPORTED); return FALSE; }
BOOL WINAPI CertAddCertificateContextToStore(PVOID a, PVOID b, DWORD c, PVOID *d) { (void)a;(void)b;(void)c; if (d) *d = NULL; return FALSE; }
BOOL WINAPI CertCloseStore(PVOID a, DWORD b) { (void)a;(void)b; return TRUE; }
PVOID WINAPI CertCreateCertificateContext(DWORD a, const BYTE *b, DWORD c) { (void)a;(void)b;(void)c; return NULL; }
PVOID WINAPI CertCreateSelfSignCertificate(ULONG_PTR a, PVOID b, DWORD c, PVOID d, PVOID e, PVOID f, PVOID g, PVOID h) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h; return NULL; }
BOOL WINAPI CertDeleteCertificateFromStore(PVOID a) { (void)a; return FALSE; }
PVOID WINAPI CertDuplicateCertificateContext(PVOID a) { (void)a; return NULL; }
PVOID WINAPI CertFindCertificateInStore(PVOID a, DWORD b, DWORD c, DWORD d, const void *e, PVOID f) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; return NULL; }
PVOID WINAPI CertFindExtension(LPCSTR a, DWORD b, PVOID c) { (void)a;(void)b;(void)c; return NULL; }
BOOL WINAPI CertFreeCertificateContext(PVOID a) { (void)a; return TRUE; }
BOOL WINAPI CertGetCertificateContextProperty(PVOID a, DWORD b, void *c, DWORD *d) { (void)a;(void)b;(void)c;(void)d; return FALSE; }
BOOL WINAPI CertGetEnhancedKeyUsage(PVOID a, DWORD b, PVOID c, DWORD *d) { (void)a;(void)b;(void)c;(void)d; return FALSE; }
DWORD WINAPI CertGetNameStringW(PVOID a, DWORD b, DWORD c, void *d, LPWSTR e, DWORD f) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; return 0; }
PVOID WINAPI CertOpenStore(LPCSTR a, DWORD b, ULONG_PTR c, DWORD d, const void *e) { (void)a;(void)b;(void)c;(void)d;(void)e; return NULL; }
BOOL WINAPI CertSetCertificateContextProperty(PVOID a, DWORD b, DWORD c, const void *d) { (void)a;(void)b;(void)c;(void)d; return FALSE; }
BOOL WINAPI CertStrToNameW(DWORD a, LPCWSTR b, DWORD c, void *d, BYTE *e, DWORD *f, LPCWSTR *g) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g; return FALSE; }
LONG WINAPI CertVerifyTimeValidity(PFILETIME a, PVOID b) { (void)a;(void)b; return 0; }
BOOL WINAPI CryptAcquireCertificatePrivateKey(PVOID a, DWORD b, void *c, ULONG_PTR *d, DWORD *e, BOOL *f) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; return FALSE; }
BOOL WINAPI CryptDecodeObject(DWORD a, LPCSTR b, const BYTE *c, DWORD d, DWORD e, void *f, DWORD *g) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g; return FALSE; }
BOOL WINAPI CryptDecrypt(ULONG_PTR a, ULONG_PTR b, BOOL c, DWORD d, BYTE *e, DWORD *f) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; return FALSE; }
BOOL WINAPI CryptDestroyKey(ULONG_PTR a) { (void)a; return TRUE; }
BOOL WINAPI CryptEncodeObject(DWORD a, LPCSTR b, const void *c, BYTE *d, DWORD *e) { (void)a;(void)b;(void)c;(void)d;(void)e; return FALSE; }
BOOL WINAPI CryptEncrypt(ULONG_PTR a, ULONG_PTR b, BOOL c, DWORD d, BYTE *e, DWORD *f, DWORD g) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g; return FALSE; }
BOOL WINAPI CryptExportPublicKeyInfo(ULONG_PTR a, DWORD b, DWORD c, PVOID d, DWORD *e) { (void)a;(void)b;(void)c;(void)d;(void)e; return FALSE; }
BOOL WINAPI CryptGenKey(ULONG_PTR a, unsigned int b, DWORD c, ULONG_PTR *d) { (void)a;(void)b;(void)c;(void)d; return FALSE; }
BOOL WINAPI CryptGetUserKey(ULONG_PTR a, DWORD b, ULONG_PTR *c) { (void)a;(void)b;(void)c; return FALSE; }
BOOL WINAPI CryptImportKey(ULONG_PTR a, const BYTE *b, DWORD c, ULONG_PTR d, DWORD e, ULONG_PTR *f) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; return FALSE; }
BOOL WINAPI CryptImportPublicKeyInfo(ULONG_PTR a, DWORD b, PVOID c, ULONG_PTR *d) { (void)a;(void)b;(void)c;(void)d; return FALSE; }
BOOL WINAPI CryptSetProvParam(ULONG_PTR a, DWORD b, const BYTE *c, DWORD d) { (void)a;(void)b;(void)c;(void)d; return FALSE; }
