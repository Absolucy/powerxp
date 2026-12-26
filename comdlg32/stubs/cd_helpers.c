/*
 * Self-contained string/path/resource/stock helpers and delay-load fallbacks
 * (winspool, mpr, imm32, shell32) for Windows XP SP1 PowerPC comdlg32.dll.
 */

#include <windows.h>
#include <objbase.h>
#include <commdlg.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <winspool.h>
#include <winnetwk.h>
#include <imm.h>
#include <stdarg.h>
#include <stdio.h>

BOOL LibMain(HANDLE hModule, DWORD dwReason, LPVOID lpRes);

BOOL
WINAPI
DllMain(
	HINSTANCE hInst,
	DWORD dwReason,
	LPVOID lpReserved
	)
{
	return LibMain(hInst, dwReason, lpReserved);
}

/* ---- shlwapi string/path helpers ---- */

int
STDAPICALLTYPE
SHAnsiToUnicode(
	LPCSTR pszSrc,
	LPWSTR pwszDst,
	int cwchBuf
	)
{
	if (pwszDst == NULL || cwchBuf <= 0) {
		return 0;
	}
	if (pszSrc == NULL) {
		pwszDst[0] = L'\0';
		return 1;
	}
	{
		int n = MultiByteToWideChar(CP_ACP, 0, pszSrc, -1, pwszDst, cwchBuf);
		if (n == 0) {
			pwszDst[cwchBuf - 1] = L'\0';
			return cwchBuf;
		}
		return n;
	}
}

int
STDAPICALLTYPE
SHUnicodeToAnsi(
	LPCWSTR pwszSrc,
	LPSTR pszDst,
	int cchBuf
	)
{
	if (pszDst == NULL || cchBuf <= 0) {
		return 0;
	}
	if (pwszSrc == NULL) {
		pszDst[0] = '\0';
		return 1;
	}
	{
		int n = WideCharToMultiByte(CP_ACP, 0, pwszSrc, -1, pszDst, cchBuf, NULL, NULL);
		if (n == 0) {
			pszDst[cchBuf - 1] = '\0';
			return cchBuf;
		}
		return n;
	}
}

LPWSTR
STDAPICALLTYPE
StrCpyNW(
	LPWSTR pszDst,
	LPCWSTR pszSrc,
	int cchMax
	)
{
	LPWSTR p = pszDst;
	if (pszDst == NULL || cchMax <= 0) {
		return pszDst;
	}
	if (pszSrc == NULL) {
		*pszDst = L'\0';
		return pszDst;
	}
	while (--cchMax > 0 && *pszSrc != L'\0') {
		*p++ = *pszSrc++;
	}
	*p = L'\0';
	return pszDst;
}

LPWSTR
STDAPICALLTYPE
StrCatBuffW(
	LPWSTR pszDest,
	LPCWSTR pszSrc,
	int cchDestBuffSize
	)
{
	int curLen;
	if (pszDest == NULL || pszSrc == NULL || cchDestBuffSize <= 0) {
		return pszDest;
	}
	curLen = lstrlenW(pszDest);
	if (curLen >= cchDestBuffSize - 1) {
		return pszDest;
	}
	StrCpyNW(pszDest + curLen, pszSrc, cchDestBuffSize - curLen);
	return pszDest;
}

int
STDAPICALLTYPE
wvnsprintfW(
	LPWSTR lpOut,
	int cchLimitIn,
	LPCWSTR lpFmt,
	va_list arglist
	)
{
	int n;
	if (lpOut == NULL || cchLimitIn <= 0) {
		return 0;
	}
	n = _vsnwprintf(lpOut, (size_t)(cchLimitIn - 1), lpFmt, arglist);
	if (n < 0 || n >= cchLimitIn) {
		lpOut[cchLimitIn - 1] = L'\0';
		return cchLimitIn - 1;
	}
	lpOut[n] = L'\0';
	return n;
}

int
__cdecl
wnsprintfW(
	LPWSTR lpOut,
	int cchLimitIn,
	LPCWSTR lpFmt,
	...
	)
{
	va_list ap;
	int n;
	va_start(ap, lpFmt);
	n = wvnsprintfW(lpOut, cchLimitIn, lpFmt, ap);
	va_end(ap);
	return n;
}

LPWSTR
STDAPICALLTYPE
PathAddBackslashW(
	LPWSTR lpszPath
	)
{
	int len;
	if (lpszPath == NULL) {
		return NULL;
	}
	len = lstrlenW(lpszPath);
	if (len == 0) {
		return lpszPath;
	}
	if (lpszPath[len - 1] != L'\\') {
		lpszPath[len] = L'\\';
		lpszPath[len + 1] = L'\0';
		return lpszPath + len + 1;
	}
	return lpszPath + len;
}

LPWSTR
STDAPICALLTYPE
PathSkipRootW(
	LPCWSTR pszPath
	)
{
	if (pszPath == NULL || *pszPath == L'\0') {
		return NULL;
	}
	/* Drive root: "C:\" or "C:" */
	if (((pszPath[0] >= L'A' && pszPath[0] <= L'Z') ||
		(pszPath[0] >= L'a' && pszPath[0] <= L'z')) &&
		pszPath[1] == L':') {
		if (pszPath[2] == L'\\') {
			return (LPWSTR)(pszPath + 3);
		}
		return (LPWSTR)(pszPath + 2);
	}
	/* UNC root: \\server\share\ */
	if (pszPath[0] == L'\\' && pszPath[1] == L'\\') {
		LPCWSTR p = pszPath + 2;
		while (*p && *p != L'\\') p++;
		if (*p == L'\\') {
			p++;
			while (*p && *p != L'\\') p++;
			if (*p == L'\\') p++;
			return (LPWSTR)p;
		}
	}
	if (pszPath[0] == L'\\') {
		return (LPWSTR)(pszPath + 1);
	}
	return NULL;
}

BOOL
STDAPICALLTYPE
PathIsRootW(
	LPCWSTR pPath
	)
{
	if (pPath == NULL || *pPath == L'\0') {
		return FALSE;
	}
	if (pPath[0] == L'\\' && pPath[1] == L'\0') {
		return TRUE;
	}
	if (((pPath[0] >= L'A' && pPath[0] <= L'Z') ||
		(pPath[0] >= L'a' && pPath[0] <= L'z')) &&
		pPath[1] == L':' && pPath[2] == L'\\' && pPath[3] == L'\0') {
		return TRUE;
	}
	return FALSE;
}

VOID
STDAPICALLTYPE
PathRemoveBlanksW(
	LPWSTR lpszString
	)
{
	LPWSTR p;
	int len;
	if (lpszString == NULL) {
		return;
	}
	p = lpszString;
	while (*p == L' ' || *p == L'\t') {
		p++;
	}
	if (p != lpszString) {
		MoveMemory(lpszString, p, (lstrlenW(p) + 1) * sizeof(WCHAR));
	}
	len = lstrlenW(lpszString);
	while (len > 0 && (lpszString[len - 1] == L' ' || lpszString[len - 1] == L'\t')) {
		lpszString[--len] = L'\0';
	}
}

BOOL
PathIsTemporaryW(
	LPCWSTR pszPath
	)
{
	(void)pszPath;
	return FALSE;
}

/* ---- stock / mirror / resource / misc helpers ---- */

BOOL
STDAPICALLTYPE
staticIsOS(
	DWORD dwOS
	)
{
	switch (dwOS) {
	case OS_NT:
	case OS_NT4ORGREATER:
	case OS_WIN2000ORGREATER:
	case OS_WHISTLERORGREATER:
		return TRUE;
	default:
		return FALSE;
	}
}

DWORD dwExStyleRTLMirrorWnd = WS_EX_LAYOUTRTL;

BOOL Mirror_IsEnabledOS(VOID)
{
	return TRUE;
}

BOOL Mirror_IsWindowMirroredRTL(HWND hWnd)
{
	return (GetWindowLongW(hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
}

BOOL Mirror_IsDCMirroredRTL(HDC hdc)
{
	return (GetLayout(hdc) & LAYOUT_RTL) != 0;
}

BOOL IsBiDiLocalizedSystemEx(LANGID *pLangID)
{
	if (pLangID != NULL) {
		*pLangID = GetUserDefaultUILanguage();
	}
	return FALSE;
}

HRSRC
FindResourceExFallback(
	HMODULE hModule,
	LPCWSTR lpType,
	LPCWSTR lpName,
	WORD wLanguage
	)
{
	HRSRC hr = FindResourceExW(hModule, lpType, lpName, wLanguage);
	if (hr == NULL) {
		hr = FindResourceExW(hModule, lpType, lpName, MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL));
	}
	if (hr == NULL) {
		hr = FindResourceW(hModule, lpName, lpType);
	}
	return hr;
}

DWORD CDGetAppCompatFlags(VOID)
{
	return 0;
}

VOID SetModeBias(DWORD dwMode)
{
	(void)dwMode;
}

BOOL
WINAPI
SheChangeDirExW(
	LPWSTR szNewDir
	)
{
	return (szNewDir != NULL && SetCurrentDirectoryW(szNewDir)) ? 0 : 1;
}

/* ---- shell32 fallback stubs (until shell32.dll is built) ---- */

DWORD_PTR
WINAPI
SHGetFileInfoW(
	LPCWSTR pszPath,
	DWORD dwFileAttributes,
	SHFILEINFOW *psfi,
	UINT cbFileInfo,
	UINT uFlags
	)
{
	(void)dwFileAttributes;
	if (psfi != NULL && cbFileInfo >= sizeof(SHFILEINFOW)) {
		ZeroMemory(psfi, sizeof(SHFILEINFOW));
		if ((uFlags & SHGFI_DISPLAYNAME) && pszPath != NULL) {
			LPCWSTR base = pszPath;
			LPCWSTR p = pszPath;
			while (*p) {
				if (*p == L'\\' || *p == L'/') {
					base = p + 1;
				}
				p++;
			}
			StrCpyNW(psfi->szDisplayName, (*base != L'\0') ? base : pszPath, MAX_PATH);
			return 1;
		}
	}
	return 0;
}

BOOL
WINAPI
SHGetSpecialFolderPathW(
	HWND hwndOwner,
	LPWSTR lpszPath,
	int nFolder,
	BOOL fCreate
	)
{
	(void)hwndOwner;
	(void)nFolder;
	(void)fCreate;
	if (lpszPath != NULL) {
		lpszPath[0] = L'\0';
	}
	return FALSE;
}

HRESULT
WINAPI
SHGetSpecialFolderLocation(
	HWND hwndOwner,
	int nFolder,
	LPITEMIDLIST *ppidl
	)
{
	(void)hwndOwner;
	(void)nFolder;
	if (ppidl != NULL) {
		*ppidl = NULL;
	}
	return E_FAIL;
}

/* ---- DEVNAMES ANSI<->Unicode thunks ---- */

HGLOBAL ThunkDevNamesA2W(HGLOBAL hDNA)
{
	const DEVNAMES *pA;
	DEVNAMES *pW;
	HGLOBAL hDNW;
	LPCSTR sDrv, sDev, sOut;
	int cDrv, cDev, cOut;
	WORD offDrv, offDev, offOut;

	if (hDNA == NULL) {
		return NULL;
	}
	pA = (const DEVNAMES *)GlobalLock(hDNA);
	if (pA == NULL) {
		return NULL;
	}
	sDrv = (LPCSTR)pA + pA->wDriverOffset;
	sDev = (LPCSTR)pA + pA->wDeviceOffset;
	sOut = (LPCSTR)pA + pA->wOutputOffset;
	cDrv = MultiByteToWideChar(CP_ACP, 0, sDrv, -1, NULL, 0);
	cDev = MultiByteToWideChar(CP_ACP, 0, sDev, -1, NULL, 0);
	cOut = MultiByteToWideChar(CP_ACP, 0, sOut, -1, NULL, 0);
	offDrv = (WORD)(sizeof(DEVNAMES) / sizeof(WCHAR));
	offDev = (WORD)(offDrv + cDrv);
	offOut = (WORD)(offDev + cDev);
	hDNW = GlobalAlloc(GHND, (SIZE_T)(offOut + cOut) * sizeof(WCHAR));
	if (hDNW != NULL) {
		pW = (DEVNAMES *)GlobalLock(hDNW);
		if (pW != NULL) {
			pW->wDriverOffset = offDrv;
			pW->wDeviceOffset = offDev;
			pW->wOutputOffset = offOut;
			pW->wDefault = pA->wDefault;
			MultiByteToWideChar(CP_ACP, 0, sDrv, -1, (LPWSTR)pW + offDrv, cDrv);
			MultiByteToWideChar(CP_ACP, 0, sDev, -1, (LPWSTR)pW + offDev, cDev);
			MultiByteToWideChar(CP_ACP, 0, sOut, -1, (LPWSTR)pW + offOut, cOut);
			GlobalUnlock(hDNW);
		}
	}
	GlobalUnlock(hDNA);
	return hDNW;
}

HGLOBAL ThunkDevNamesW2A(HGLOBAL hDNW)
{
	const DEVNAMES *pW;
	DEVNAMES *pA;
	HGLOBAL hDNA;
	LPCWSTR sDrv, sDev, sOut;
	int cDrv, cDev, cOut;
	WORD offDrv, offDev, offOut;

	if (hDNW == NULL) {
		return NULL;
	}
	pW = (const DEVNAMES *)GlobalLock(hDNW);
	if (pW == NULL) {
		return NULL;
	}
	sDrv = (LPCWSTR)pW + pW->wDriverOffset;
	sDev = (LPCWSTR)pW + pW->wDeviceOffset;
	sOut = (LPCWSTR)pW + pW->wOutputOffset;
	cDrv = WideCharToMultiByte(CP_ACP, 0, sDrv, -1, NULL, 0, NULL, NULL);
	cDev = WideCharToMultiByte(CP_ACP, 0, sDev, -1, NULL, 0, NULL, NULL);
	cOut = WideCharToMultiByte(CP_ACP, 0, sOut, -1, NULL, 0, NULL, NULL);
	offDrv = (WORD)sizeof(DEVNAMES);
	offDev = (WORD)(offDrv + cDrv);
	offOut = (WORD)(offDev + cDev);
	hDNA = GlobalAlloc(GHND, (SIZE_T)(offOut + cOut));
	if (hDNA != NULL) {
		pA = (DEVNAMES *)GlobalLock(hDNA);
		if (pA != NULL) {
			pA->wDriverOffset = offDrv;
			pA->wDeviceOffset = offDev;
			pA->wOutputOffset = offOut;
			pA->wDefault = pW->wDefault;
			WideCharToMultiByte(CP_ACP, 0, sDrv, -1, (LPSTR)pA + offDrv, cDrv, NULL, NULL);
			WideCharToMultiByte(CP_ACP, 0, sDev, -1, (LPSTR)pA + offDev, cDev, NULL, NULL);
			WideCharToMultiByte(CP_ACP, 0, sOut, -1, (LPSTR)pA + offOut, cOut, NULL, NULL);
			GlobalUnlock(hDNA);
		}
	}
	GlobalUnlock(hDNW);
	return hDNA;
}

/* ---- Delay-load fallbacks: winspool / printnew / mpr / imm32 ---- */

HRESULT WINAPI PrintDlgExA(LPPRINTDLGEXA pPD) { (void)pPD; return E_NOTIMPL; }
HRESULT WINAPI PrintDlgExW(LPPRINTDLGEXW pPD) { (void)pPD; return E_NOTIMPL; }
BOOL Print_NewPrintDlg(LPVOID pPI) { (void)pPI; return FALSE; }
VOID Print_UnloadLibraries(VOID) {}

BOOL WINAPI OpenPrinterW(LPWSTR pName, LPHANDLE phPrinter, LPPRINTER_DEFAULTSW pDef)
{
	(void)pName; (void)pDef;
	if (phPrinter) *phPrinter = NULL;
	SetLastError(ERROR_INVALID_PRINTER_NAME);
	return FALSE;
}

BOOL WINAPI ClosePrinter(HANDLE hPrinter) { (void)hPrinter; return TRUE; }

LONG WINAPI DocumentPropertiesW(HWND hWnd, HANDLE hPrinter, LPWSTR pDevName, PDEVMODEW pOut, PDEVMODEW pIn, DWORD fMode)
{
	(void)hWnd; (void)hPrinter; (void)pDevName; (void)pOut; (void)pIn; (void)fMode;
	return -1;
}

BOOL WINAPI EnumPrintersW(DWORD Flags, LPWSTR Name, DWORD Level, LPBYTE pBuf, DWORD cbBuf, LPDWORD pcbNeeded, LPDWORD pcReturned)
{
	(void)Flags; (void)Name; (void)Level; (void)pBuf; (void)cbBuf;
	if (pcbNeeded) *pcbNeeded = 0;
	if (pcReturned) *pcReturned = 0;
	return TRUE;
}

BOOL WINAPI GetPrinterW(HANDLE hPrinter, DWORD Level, LPBYTE pBuf, DWORD cbBuf, LPDWORD pcbNeeded)
{
	(void)hPrinter; (void)Level; (void)pBuf; (void)cbBuf;
	if (pcbNeeded) *pcbNeeded = 0;
	return FALSE;
}

LONG WINAPI AdvancedDocumentPropertiesW(HWND hWnd, HANDLE hPrinter, LPWSTR pDevName, PDEVMODEW pOut, PDEVMODEW pIn)
{
	(void)hWnd; (void)hPrinter; (void)pDevName; (void)pOut; (void)pIn;
	return -1;
}

int WINAPI DeviceCapabilitiesW(LPCWSTR pDev, LPCWSTR pPort, WORD fwCap, LPWSTR pOut, const DEVMODEW *pDM)
{
	(void)pDev; (void)pPort; (void)fwCap; (void)pOut; (void)pDM;
	return -1;
}

LONG WINAPI ExtDeviceMode(HWND hWnd, HANDLE hInst, LPDEVMODEA pOut, LPSTR pDev, LPSTR pPort, LPDEVMODEA pIn, LPSTR pProf, DWORD fMode)
{
	(void)hWnd; (void)hInst; (void)pOut; (void)pDev; (void)pPort; (void)pIn; (void)pProf; (void)fMode;
	return -1;
}

BOOL InvokeAddPrinterWizardModal(HWND hWnd, LPVOID p1, LPVOID p2)
{
	(void)hWnd; (void)p1; (void)p2;
	return FALSE;
}

HANDLE WINAPI ConnectToPrinterDlg(HWND hWnd, DWORD Flags)
{
	(void)hWnd; (void)Flags;
	return NULL;
}

DWORD WINAPI WNetRestoreConnectionW(HWND hWnd, LPCWSTR lpDevice)
{
	(void)hWnd; (void)lpDevice;
	return ERROR_NO_NETWORK;
}

DWORD WINAPI WNetConnectionDialog(HWND hWnd, DWORD dwType)
{
	(void)hWnd; (void)dwType;
	return ERROR_NO_NETWORK;
}

DWORD WINAPI WNetFormatNetworkNameW(LPCWSTR lpProvider, LPCWSTR lpRemoteName, LPWSTR lpFormattedName, LPDWORD lpnLength, DWORD dwFlags, DWORD dwAveCharPerLine)
{
	(void)lpProvider; (void)lpRemoteName; (void)lpFormattedName; (void)lpnLength; (void)dwFlags; (void)dwAveCharPerLine;
	return ERROR_NO_NETWORK;
}

DWORD WINAPI WNetOpenEnumW(DWORD dwScope, DWORD dwType, DWORD dwUsage, LPNETRESOURCEW lpNetResource, LPHANDLE lphEnum)
{
	(void)dwScope; (void)dwType; (void)dwUsage; (void)lpNetResource;
	if (lphEnum) *lphEnum = NULL;
	return ERROR_NO_NETWORK;
}

DWORD WINAPI WNetEnumResourceW(HANDLE hEnum, LPDWORD lpcCount, LPVOID lpBuffer, LPDWORD lpBufferSize)
{
	(void)hEnum; (void)lpcCount; (void)lpBuffer; (void)lpBufferSize;
	return ERROR_NO_MORE_ITEMS;
}

DWORD WINAPI WNetCloseEnum(HANDLE hEnum)
{
	(void)hEnum;
	return NO_ERROR;
}

HIMC WINAPI ImmGetContext(HWND hWnd) { (void)hWnd; return NULL; }
LONG WINAPI ImmGetCompositionStringW(HIMC hIMC, DWORD dwIndex, LPVOID lpBuf, DWORD dwBufLen)
{
	(void)hIMC; (void)dwIndex; (void)lpBuf; (void)dwBufLen;
	return 0;
}
BOOL WINAPI ImmReleaseContext(HWND hWnd, HIMC hIMC) { (void)hWnd; (void)hIMC; return FALSE; }
