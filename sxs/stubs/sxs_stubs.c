/*
 * DllMain bridge, GUIDs, and delay-load stubs for Windows XP SP1 PowerPC sxs.dll.
 */

#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0501
#include <windows.h>
#include <objbase.h>
#include <initguid.h>

DEFINE_GUID(GUID_NULL,          0x00000000, 0x0000, 0x0000, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
DEFINE_GUID(IID_IUnknown,       0x00000000, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IStream,        0x0000000C, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_ISequentialStream, 0x0C733A30, 0x2A1C, 0x11CE, 0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D);
DEFINE_GUID(IID_IClassFactory,  0x00000001, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IXMLNodeSource, 0xd242361d, 0x51a0, 0x11d2, 0x9c, 0xaf, 0x00, 0x60, 0xb0, 0xec, 0x3d, 0x39);
DEFINE_GUID(IID_IXMLParser,     0xd242361e, 0x51a0, 0x11d2, 0x9c, 0xaf, 0x00, 0x60, 0xb0, 0xec, 0x3d, 0x39);
DEFINE_GUID(IID_IXMLNodeFactory,0xd242361f, 0x51a0, 0x11d2, 0x9c, 0xaf, 0x00, 0x60, 0xb0, 0xec, 0x3d, 0x39);

BOOL WINAPI SxsDllMain(HINSTANCE hInst, DWORD dwReason, PVOID pvReserved);

BOOL
WINAPI
DllMain(
	HINSTANCE hInst,
	DWORD dwReason,
	LPVOID lpReserved
	)
{
	return SxsDllMain(hInst, dwReason, lpReserved);
}

/* Delay-load stubs for crypt32 / setupapi / imagehlp / eventlog (WFP & install paths) */
BOOL WINAPI CryptCreateHash(ULONG_PTR hProv, DWORD Algid, ULONG_PTR hKey, DWORD dwFlags, ULONG_PTR *phHash)
{
	(void)hProv; (void)Algid; (void)hKey; (void)dwFlags;
	if (phHash) *phHash = 0;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL WINAPI CryptHashData(ULONG_PTR hHash, const BYTE *pbData, DWORD dwDataLen, DWORD dwFlags)
{
	(void)hHash; (void)pbData; (void)dwDataLen; (void)dwFlags;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL WINAPI CryptGetHashParam(ULONG_PTR hHash, DWORD dwParam, BYTE *pbData, DWORD *pdwDataLen, DWORD dwFlags)
{
	(void)hHash; (void)dwParam; (void)pbData; (void)pdwDataLen; (void)dwFlags;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL WINAPI CryptDestroyHash(ULONG_PTR hHash)
{
	(void)hHash;
	return TRUE;
}

BOOL WINAPI CryptImportPublicKeyInfoEx(ULONG_PTR hCryptProv, DWORD dwCertEncodingType, void *pInfo, DWORD aiKeyAlg, DWORD dwFlags, void *pvAuxInfo, ULONG_PTR *phKey)
{
	(void)hCryptProv; (void)dwCertEncodingType; (void)pInfo; (void)aiKeyAlg; (void)dwFlags; (void)pvAuxInfo;
	if (phKey) *phKey = 0;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL WINAPI CryptExportKey(ULONG_PTR hKey, ULONG_PTR hExpKey, DWORD dwBlobType, DWORD dwFlags, BYTE *pbData, DWORD *pdwDataLen)
{
	(void)hKey; (void)hExpKey; (void)dwBlobType; (void)dwFlags; (void)pbData; (void)pdwDataLen;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL WINAPI CryptDestroyKey(ULONG_PTR hKey)
{
	(void)hKey;
	return TRUE;
}

BOOL WINAPI CryptVerifyMessageSignature(void *pVerifyPara, DWORD dwSignerIndex, const BYTE *pbSignedBlob, DWORD cbSignedBlob, BYTE *pbDecoded, DWORD *pcbDecoded, void **ppSignerCert)
{
	(void)pVerifyPara; (void)dwSignerIndex; (void)pbSignedBlob; (void)cbSignedBlob; (void)pbDecoded; (void)pcbDecoded;
	if (ppSignerCert) *ppSignerCert = NULL;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL WINAPI CryptMsgGetAndVerifySigner(void *hCryptMsg, DWORD cSignerStore, void **rghSignerStore, DWORD dwFlags, void **ppSigner, DWORD *pdwSignerIndex)
{
	(void)hCryptMsg; (void)cSignerStore; (void)rghSignerStore; (void)dwFlags; (void)pdwSignerIndex;
	if (ppSigner) *ppSigner = NULL;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL WINAPI CertFreeCTLContext(const void *pCtlContext)
{
	(void)pCtlContext;
	return TRUE;
}

BOOL WINAPI CertFreeCertificateContext(const void *pCertContext)
{
	(void)pCertContext;
	return TRUE;
}

const void *WINAPI CertCreateCTLContext(DWORD dwMsgAndCertEncodingType, const BYTE *pbCtlEncoded, DWORD cbCtlEncoded)
{
	(void)dwMsgAndCertEncodingType; (void)pbCtlEncoded; (void)cbCtlEncoded;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return NULL;
}

void *WINAPI CertFindSubjectInCTL(DWORD dwEncodingType, DWORD dwSubjectType, void *pvSubject, const void *pCtlContext, DWORD dwFlags)
{
	(void)dwEncodingType; (void)dwSubjectType; (void)pvSubject; (void)pCtlContext; (void)dwFlags;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return NULL;
}

void *WINAPI CertOpenStore(LPCSTR lpszStoreProvider, DWORD dwEncodingType, ULONG_PTR hCryptProv, DWORD dwFlags, const void *pvPara)
{
	(void)lpszStoreProvider; (void)dwEncodingType; (void)hCryptProv; (void)dwFlags; (void)pvPara;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return NULL;
}

const void *WINAPI CertFindCertificateInStore(void *hCertStore, DWORD dwCertEncodingType, DWORD dwFindFlags, DWORD dwFindType, const void *pvFindPara, const void *pPrevCertContext)
{
	(void)hCertStore; (void)dwCertEncodingType; (void)dwFindFlags; (void)dwFindType; (void)pvFindPara; (void)pPrevCertContext;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return NULL;
}

BOOL WINAPI CertCloseStore(void *hCertStore, DWORD dwFlags)
{
	(void)hCertStore; (void)dwFlags;
	return TRUE;
}

DWORD WINAPI CertGetPublicKeyLength(DWORD dwCertEncodingType, void *pPublicKey)
{
	(void)dwCertEncodingType; (void)pPublicKey;
	return 0;
}

DWORD WINAPI CertGetNameStringW(const void *pCertContext, DWORD dwType, DWORD dwFlags, void *pvTypePara, LPWSTR pszNameString, DWORD cchNameString)
{
	(void)pCertContext; (void)dwType; (void)dwFlags; (void)pvTypePara;
	if (pszNameString && cchNameString > 0) pszNameString[0] = 0;
	return 1;
}

DWORD WINAPI SetupGetFileCompressionInfoW(LPCWSTR SourceFileName, LPWSTR *ActualSourceFileName, PDWORD SourceFileSize, PDWORD TargetFileSize, PUINT CompressionType)
{
	(void)SourceFileName; (void)ActualSourceFileName; (void)SourceFileSize; (void)TargetFileSize; (void)CompressionType;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

BOOL WINAPI SetupQueueCopyW(void *QueueHandle, LPCWSTR SourceRootPath, LPCWSTR SourcePath, LPCWSTR SourceFilename, LPCWSTR SourceDescription, LPCWSTR SourceTagfile, LPCWSTR TargetDirectory, LPCWSTR TargetFilename, DWORD CopyStyle)
{
	(void)QueueHandle; (void)SourceRootPath; (void)SourcePath; (void)SourceFilename;
	(void)SourceDescription; (void)SourceTagfile; (void)TargetDirectory; (void)TargetFilename; (void)CopyStyle;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

DWORD WINAPI SetupDecompressOrCopyFileW(LPCWSTR SourceFileName, LPCWSTR TargetFileName, PUINT CompressionType)
{
	(void)SourceFileName; (void)TargetFileName; (void)CompressionType;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

BOOL WINAPI ImageGetDigestStream(HANDLE FileHandle, DWORD DigestLevel, void *DigestFunction, void *DigestHandle)
{
	(void)FileHandle; (void)DigestLevel; (void)DigestFunction; (void)DigestHandle;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

LONG WINAPI RegSaveKeyExW(HKEY hKey, LPCWSTR lpFile, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD Flags)
{
	(void)hKey; (void)lpFile; (void)lpSecurityAttributes; (void)Flags;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

LONG WINAPI ElfRegisterEventSourceW(void *UNCServerName, void *ModuleName, PHANDLE LogHandle)
{
	(void)UNCServerName; (void)ModuleName;
	if (LogHandle) *LogHandle = NULL;
	return 0;
}

LONG WINAPI ElfDeregisterEventSource(HANDLE LogHandle)
{
	(void)LogHandle;
	return 0;
}

LONG WINAPI ElfReportEventW(HANDLE LogHandle, WORD EventType, WORD EventCategory, DWORD EventID, PSID UserSid, WORD NumStrings, DWORD DataSize, void **Strings, PVOID Data, WORD Flags, PDWORD RecordNumber, PDWORD TimeWritten)
{
	(void)LogHandle; (void)EventType; (void)EventCategory; (void)EventID; (void)UserSid;
	(void)NumStrings; (void)DataSize; (void)Strings; (void)Data; (void)Flags; (void)RecordNumber; (void)TimeWritten;
	return 0;
}

/* Delay-load stubs for rpcrt4 / user32 so sxs.dll never pulls user32.dll into csrss.exe */
LONG WINAPI UuidCreate(GUID *Uuid)
{
	if (Uuid) {
		ZeroMemory(Uuid, sizeof(*Uuid));
		Uuid->Data1 = GetTickCount();
		Uuid->Data2 = (WORD)GetCurrentProcessId();
		Uuid->Data3 = (WORD)GetCurrentThreadId();
	}
	return 0;
}

INT_PTR WINAPI DialogBoxParamW(HINSTANCE hInst, LPCWSTR lpTemplate, HWND hParent, DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
	(void)hInst; (void)lpTemplate; (void)hParent; (void)lpDialogFunc; (void)dwInitParam;
	return -1;
}
BOOL WINAPI EndDialog(HWND hDlg, INT_PTR nResult) { (void)hDlg; (void)nResult; return FALSE; }
BOOL WINAPI FlashWindowEx(PFLASHWINFO pfwi) { (void)pfwi; return FALSE; }
UINT WINAPI GetDlgItemTextW(HWND hDlg, int nID, LPWSTR lpStr, int cchMax) { (void)hDlg; (void)nID; if (lpStr && cchMax > 0) lpStr[0] = 0; return 0; }
int WINAPI GetSystemMetrics(int nIndex) { (void)nIndex; return 0; }
BOOL WINAPI GetWindowRect(HWND hWnd, LPRECT lpRect) { (void)hWnd; if (lpRect) ZeroMemory(lpRect, sizeof(*lpRect)); return FALSE; }
int WINAPI LoadStringW(HINSTANCE hInst, UINT uID, LPWSTR lpBuf, int cchMax) { (void)hInst; (void)uID; if (lpBuf && cchMax > 0) lpBuf[0] = 0; return 0; }
int WINAPI MessageBoxW(HWND hWnd, LPCWSTR lpText, LPCWSTR lpCaption, UINT uType) { (void)hWnd; (void)lpText; (void)lpCaption; (void)uType; return 0; }
BOOL WINAPI MoveWindow(HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL bRepaint) { (void)hWnd; (void)X; (void)Y; (void)nWidth; (void)nHeight; (void)bRepaint; return FALSE; }
HDESK WINAPI OpenInputDesktop(DWORD dwFlags, BOOL fInherit, DWORD dwDesiredAccess) { (void)dwFlags; (void)fInherit; (void)dwDesiredAccess; return NULL; }
BOOL WINAPI PostMessageA(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) { (void)hWnd; (void)Msg; (void)wParam; (void)lParam; return FALSE; }
void *WINAPI RegisterDeviceNotificationA(HANDLE hRecip, LPVOID NotificationFilter, DWORD Flags) { (void)hRecip; (void)NotificationFilter; (void)Flags; return NULL; }
UINT WINAPI RegisterWindowMessageW(LPCWSTR lpString) { (void)lpString; return 0; }
BOOL WINAPI SetDlgItemTextW(HWND hDlg, int nID, LPCWSTR lpString) { (void)hDlg; (void)nID; (void)lpString; return FALSE; }
BOOL WINAPI SetForegroundWindow(HWND hWnd) { (void)hWnd; return FALSE; }
BOOL WINAPI SetThreadDesktop(HDESK hDesktop) { (void)hDesktop; return FALSE; }
BOOL WINAPI UnregisterDeviceNotification(void *Handle) { (void)Handle; return FALSE; }
