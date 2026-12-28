/* Clean fallback stubs for optional crypt32/tapi32/htmlhelp/dialup APIs in wininet.dll. */
typedef int BOOL;
typedef unsigned long DWORD;
typedef unsigned long ULONG_PTR;

#define FALSE 0
#define ERROR_CALL_NOT_IMPLEMENTED 120UL

extern void SetLastError(DWORD dwErrCode);
extern void *GetModuleHandleA(const char *lpModuleName);
extern void *GetProcAddress(void *hModule, const char *lpProcName);

typedef const void *(*PFN_SCH_CERT_DUP)(const void *);
typedef BOOL (*PFN_SCH_CERT_FREE)(const void *);
typedef DWORD (*PFN_SCH_CERT_NAME)(DWORD, const void *, DWORD, char *, DWORD);

static void *schannel_proc(const char *name) {
	void *hm = GetModuleHandleA("schannel");
	return hm ? GetProcAddress(hm, name) : (void *)0;
}

const void *CertDuplicateCertificateContext(const void *pCert) {
	PFN_SCH_CERT_DUP fn = (PFN_SCH_CERT_DUP)schannel_proc("SchannelCertDuplicate");
	if (fn)
		return fn(pCert);
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return (const void *)0;
}

BOOL CertFreeCertificateContext(const void *pCert) {
	PFN_SCH_CERT_FREE fn = (PFN_SCH_CERT_FREE)schannel_proc("SchannelCertFree");
	if (fn)
		return fn(pCert);
	return 1;
}

DWORD CertNameToStrA(DWORD enc, const void *pName, DWORD strType, char *psz, DWORD csz) {
	PFN_SCH_CERT_NAME fn = (PFN_SCH_CERT_NAME)schannel_proc("SchannelCertNameToStrA");
	if (fn)
		return fn(enc, pName, strType, psz, csz);
	if (psz && csz > 0)
		psz[0] = '\0';
	return 1;
}

#define STUB_BOOL(n) BOOL n(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return FALSE; }
#define STUB_ZERO(n) ULONG_PTR n(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return 0; }
#define STUB_VOID(n) void n(void) {}
#define STUB_TAPI(n) long n(void) { return -2147483600L; }

STUB_BOOL(CertCloseStore)
STUB_BOOL(CertControlStore)
STUB_ZERO(CertCreateCertificateContext)
STUB_ZERO(CertFindCertificateInStore)
STUB_ZERO(CertFindRDNAttr)
STUB_BOOL(CertGetCertificateContextProperty)
STUB_BOOL(CertGetIntendedKeyUsage)
STUB_ZERO(CertOpenSystemStoreA)
STUB_ZERO(CertRDNValueToStrA)
STUB_BOOL(CertSetCertificateContextProperty)
STUB_BOOL(CryptAcquireContextA)
STUB_BOOL(CryptDecodeObject)
STUB_BOOL(CryptGetProvParam)
STUB_BOOL(CryptSetProvParam)
STUB_BOOL(CryptUnprotectData)
void * const __imp_CryptUnprotectData = (void *)&CryptUnprotectData;
STUB_BOOL(EnumServicesStatusA)
STUB_ZERO(OpenSCManagerA)
STUB_ZERO(HtmlHelpA)
STUB_TAPI(lineInitialize)
STUB_TAPI(lineTranslateAddress)
STUB_VOID(MD5Init)
STUB_VOID(MD5Update)
STUB_VOID(MD5Final)
