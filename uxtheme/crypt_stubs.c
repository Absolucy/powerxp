typedef int BOOL;
typedef unsigned long DWORD;

#define FALSE 0
#define ERROR_CALL_NOT_IMPLEMENTED 120UL

extern void SetLastError(DWORD dwErrCode);

#define STUB_BOOL(name) BOOL name(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return FALSE; }

STUB_BOOL(CryptCreateHash)
STUB_BOOL(CryptDestroyKey)
STUB_BOOL(CryptDestroyHash)
STUB_BOOL(CryptImportKey)
STUB_BOOL(CryptVerifySignatureW)
STUB_BOOL(CryptHashData)
STUB_BOOL(CryptSignHashW)
STUB_BOOL(CryptGenKey)
STUB_BOOL(CryptExportKey)
