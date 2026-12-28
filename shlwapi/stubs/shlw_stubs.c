/*
 * Helper and delay-load fallback implementations for Windows XP SP1 PowerPC
 * shlwapi.dll (covering not-yet-built delayload targets: shell32, ole32,
 * oleaut32, winmm, mpr, version, mlang, msi, setupapi, userenv, apphelp,
 * htmlhelp).
 */

#define _WIN32_IE 0x0600
#include <windows.h>
#include <objbase.h>
#include <oleauto.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shellapi.h>
#include <winnetwk.h>
#include <mmsystem.h>
#include <setupapi.h>
#include <delayimp.h>

/* ---- DllGetVersion (from shell/lib/dllver.cpp) ---- */

extern const DLLVERSIONINFO2 c_dllver;

HRESULT
STDAPICALLTYPE
CCDllGetVersion(
	DLLVERSIONINFO *pinfo
	)
{
	if (pinfo == NULL || IsBadWritePtr(pinfo, sizeof(*pinfo))) {
		return E_INVALIDARG;
	}
	if (pinfo->cbSize != sizeof(DLLVERSIONINFO) &&
		pinfo->cbSize != sizeof(DLLVERSIONINFO2)) {
		return E_INVALIDARG;
	}
	CopyMemory(
		(LPBYTE)pinfo + sizeof(pinfo->cbSize),
		(LPBYTE)&c_dllver + sizeof(pinfo->cbSize),
		pinfo->cbSize - sizeof(pinfo->cbSize)
	);
	return S_OK;
}

/* ---- RTL mirroring helpers ---- */

#ifndef WS_EX_LAYOUTRTL
#define WS_EX_LAYOUTRTL 0x00400000L
#endif
#ifndef LAYOUT_RTL
#define LAYOUT_RTL 0x00000001
#endif

DWORD WINAPI GetLayout(HDC hdc);
DWORD WINAPI SetLayout(HDC hdc, DWORD dwLayout);

DWORD dwExStyleRTLMirrorWnd = WS_EX_LAYOUTRTL;

BOOL Mirror_IsEnabledOS(VOID)
{
	return TRUE;
}

DWORD Mirror_MirrorDC(HDC hdc)
{
	return SetLayout(hdc, LAYOUT_RTL);
}

BOOL IsBiDiLocalizedSystem(VOID)
{
	return FALSE;
}

/* ---- UnicodeFromAnsi (shell/lib/util.cpp) ---- */

BOOL UnicodeFromAnsi(LPWSTR *ppwszOut, LPCSTR pszIn, LPWSTR pwszBuf, int cchBuf)
{
	int cch;
	if (pszIn == NULL) {
		*ppwszOut = NULL;
		return TRUE;
	}
	cch = MultiByteToWideChar(CP_ACP, 0, pszIn, -1, pwszBuf, cchBuf);
	if (cch > 0) {
		*ppwszOut = pwszBuf;
		return TRUE;
	}
	cch = MultiByteToWideChar(CP_ACP, 0, pszIn, -1, NULL, 0);
	if (cch <= 0) {
		*ppwszOut = NULL;
		return FALSE;
	}
	*ppwszOut = (LPWSTR)LocalAlloc(LPTR, (SIZE_T)cch * sizeof(WCHAR));
	if (*ppwszOut == NULL) {
		return FALSE;
	}
	MultiByteToWideChar(CP_ACP, 0, pszIn, -1, *ppwszOut, cch);
	return TRUE;
}

/* ---- Downlevel delay-load failure hook ---- */

FARPROC
WINAPI
Downlevel_DelayLoadFailureHook(
	UINT unReason,
	PDelayLoadInfo pDelayInfo
	)
{
	UNREFERENCED_PARAMETER(unReason);
	UNREFERENCED_PARAMETER(pDelayInfo);
	return NULL;
}

/* ---- Dynamic delay-load module loaders for ole32 / oleaut32 / shell32 ---- */

static HMODULE s_hOle32 = NULL;
static HMODULE s_hOleAut32 = NULL;
static HMODULE s_hShell32 = NULL;
static HMODULE s_hVersion = NULL;
static HMODULE s_hMlang = NULL;

static HMODULE _LoadDelayMod(HMODULE *phMod, LPCWSTR pszDll)
{
	HMODULE h = *phMod;
	if (h == NULL) {
		h = GetModuleHandleW(pszDll);
		if (h == NULL) {
			h = LoadLibraryW(pszDll);
		}
		if (h != NULL) {
			*phMod = h;
		}
	}
	return h;
}

static FARPROC _GetOle32Proc(LPCSTR pszName)
{
	HMODULE h = _LoadDelayMod(&s_hOle32, L"ole32.dll");
	return h ? GetProcAddress(h, pszName) : NULL;
}

static FARPROC _GetOleAut32Proc(LPCSTR pszName)
{
	HMODULE h = _LoadDelayMod(&s_hOleAut32, L"oleaut32.dll");
	return h ? GetProcAddress(h, pszName) : NULL;
}

static FARPROC _GetShell32Proc(LPCSTR pszName)
{
	HMODULE h = _LoadDelayMod(&s_hShell32, L"shell32.dll");
	return h ? GetProcAddress(h, pszName) : NULL;
}

/* ---- ole32 dynamic forwarders (with safe in-memory fallback if ole32 unavailable) ---- */

LPVOID STDAPICALLTYPE CoTaskMemAlloc(SIZE_T cb)
{
	typedef LPVOID (STDAPICALLTYPE *PFN)(SIZE_T);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CoTaskMemAlloc");
	if (s_pfn != NULL) return s_pfn(cb);
	return HeapAlloc(GetProcessHeap(), 0, cb ? cb : 1);
}

void STDAPICALLTYPE CoTaskMemFree(LPVOID pv)
{
	typedef void (STDAPICALLTYPE *PFN)(LPVOID);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CoTaskMemFree");
	if (s_pfn != NULL) { s_pfn(pv); return; }
	if (pv != NULL) {
		HeapFree(GetProcessHeap(), 0, pv);
	}
}

HRESULT STDAPICALLTYPE CoInitialize(LPVOID pvReserved)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(LPVOID);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CoInitialize");
	if (s_pfn != NULL) return s_pfn(pvReserved);
	return S_OK;
}

HRESULT STDAPICALLTYPE CoInitializeEx(LPVOID pvReserved, DWORD dwCoInit)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(LPVOID, DWORD);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CoInitializeEx");
	if (s_pfn != NULL) return s_pfn(pvReserved, dwCoInit);
	return S_OK;
}

void STDAPICALLTYPE CoUninitialize(void)
{
	typedef void (STDAPICALLTYPE *PFN)(void);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CoUninitialize");
	if (s_pfn != NULL) s_pfn();
}

HRESULT STDAPICALLTYPE CoCreateInstance(
	REFCLSID rclsid,
	LPUNKNOWN pUnkOuter,
	DWORD dwClsContext,
	REFIID riid,
	LPVOID *ppv
	)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CoCreateInstance");
	if (s_pfn != NULL) return s_pfn(rclsid, pUnkOuter, dwClsContext, riid, ppv);
	if (ppv != NULL) *ppv = NULL;
	return REGDB_E_CLASSNOTREG;
}

HRESULT STDAPICALLTYPE CoGetClassObject(
	REFCLSID rclsid,
	DWORD dwClsContext,
	LPVOID pvReserved,
	REFIID riid,
	LPVOID *ppv
	)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(REFCLSID, DWORD, LPVOID, REFIID, LPVOID *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CoGetClassObject");
	if (s_pfn != NULL) return s_pfn(rclsid, dwClsContext, pvReserved, riid, ppv);
	if (ppv != NULL) *ppv = NULL;
	return REGDB_E_CLASSNOTREG;
}

HRESULT STDAPICALLTYPE CoWaitForMultipleHandles(
	DWORD dwFlags,
	DWORD dwTimeout,
	ULONG cHandles,
	LPHANDLE pHandles,
	LPDWORD lpdwindex
	)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(DWORD, DWORD, ULONG, LPHANDLE, LPDWORD);
	static PFN s_pfn = NULL;
	DWORD r;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CoWaitForMultipleHandles");
	if (s_pfn != NULL) return s_pfn(dwFlags, dwTimeout, cHandles, pHandles, lpdwindex);
	r = WaitForMultipleObjects(cHandles, pHandles, FALSE, dwTimeout);
	if (r >= WAIT_OBJECT_0 && r < WAIT_OBJECT_0 + cHandles) {
		if (lpdwindex != NULL) *lpdwindex = r - WAIT_OBJECT_0;
		return S_OK;
	}
	return (r == WAIT_TIMEOUT) ? RPC_S_CALLPENDING : E_FAIL;
}

HRESULT STDAPICALLTYPE CreateBindCtx(DWORD reserved, LPBC *ppbc)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(DWORD, LPBC *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CreateBindCtx");
	if (s_pfn != NULL) return s_pfn(reserved, ppbc);
	if (ppbc != NULL) *ppbc = NULL;
	return E_NOTIMPL;
}

HRESULT STDAPICALLTYPE CLSIDFromProgID(LPCOLESTR lpszProgID, LPCLSID lpclsid)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(LPCOLESTR, LPCLSID);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOle32Proc("CLSIDFromProgID");
	if (s_pfn != NULL) return s_pfn(lpszProgID, lpclsid);
	if (lpclsid != NULL) ZeroMemory(lpclsid, sizeof(*lpclsid));
	return CO_E_CLASSSTRING;
}

/* ---- oleaut32 dynamic forwarders ---- */

BSTR STDAPICALLTYPE SysAllocStringByteLen(LPCSTR psz, UINT len)
{
	typedef BSTR (STDAPICALLTYPE *PFN)(LPCSTR, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("SysAllocStringByteLen");
	if (s_pfn != NULL) return s_pfn(psz, len);
	return NULL;
}

BSTR STDAPICALLTYPE SysAllocString(const OLECHAR *psz)
{
	typedef BSTR (STDAPICALLTYPE *PFN)(const OLECHAR *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("SysAllocString");
	if (s_pfn != NULL) return s_pfn(psz);
	return NULL;
}

void STDAPICALLTYPE SysFreeString(BSTR bstr)
{
	typedef void (STDAPICALLTYPE *PFN)(BSTR);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("SysFreeString");
	if (s_pfn != NULL) s_pfn(bstr);
}

void STDAPICALLTYPE VariantInit(VARIANTARG *pvarg)
{
	typedef void (STDAPICALLTYPE *PFN)(VARIANTARG *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("VariantInit");
	if (s_pfn != NULL) { s_pfn(pvarg); return; }
	if (pvarg != NULL) ZeroMemory(pvarg, sizeof(*pvarg));
}

HRESULT STDAPICALLTYPE VariantClear(VARIANTARG *pvarg)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(VARIANTARG *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("VariantClear");
	if (s_pfn != NULL) return s_pfn(pvarg);
	return E_NOTIMPL;
}

HRESULT STDAPICALLTYPE VariantCopy(VARIANTARG *pvargDest, VARIANTARG *pvargSrc)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(VARIANTARG *, VARIANTARG *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("VariantCopy");
	if (s_pfn != NULL) return s_pfn(pvargDest, pvargSrc);
	return E_NOTIMPL;
}

HRESULT STDAPICALLTYPE VariantChangeType(
	VARIANTARG *pvargDest,
	VARIANTARG *pvarSrc,
	USHORT wFlags,
	VARTYPE vt
	)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(VARIANTARG *, VARIANTARG *, USHORT, VARTYPE);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("VariantChangeType");
	if (s_pfn != NULL) return s_pfn(pvargDest, pvarSrc, wFlags, vt);
	return DISP_E_TYPEMISMATCH;
}

SAFEARRAY *STDAPICALLTYPE SafeArrayCreateVector(VARTYPE vt, LONG lLbound, ULONG cElements)
{
	typedef SAFEARRAY *(STDAPICALLTYPE *PFN)(VARTYPE, LONG, ULONG);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("SafeArrayCreateVector");
	if (s_pfn != NULL) return s_pfn(vt, lLbound, cElements);
	return NULL;
}

INT STDAPICALLTYPE SystemTimeToVariantTime(LPSYSTEMTIME lpSystemTime, double *pvtime)
{
	typedef INT (STDAPICALLTYPE *PFN)(LPSYSTEMTIME, double *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("SystemTimeToVariantTime");
	if (s_pfn != NULL) return s_pfn(lpSystemTime, pvtime);
	if (pvtime != NULL) *pvtime = 0.0;
	return 0;
}

INT STDAPICALLTYPE VariantTimeToDosDateTime(double vtime, USHORT *pwDosDate, USHORT *pwDosTime)
{
	typedef INT (STDAPICALLTYPE *PFN)(double, USHORT *, USHORT *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("VariantTimeToDosDateTime");
	if (s_pfn != NULL) return s_pfn(vtime, pwDosDate, pwDosTime);
	if (pwDosDate != NULL) *pwDosDate = 0;
	if (pwDosTime != NULL) *pwDosTime = 0;
	return 0;
}

INT STDAPICALLTYPE VariantTimeToSystemTime(double vtime, LPSYSTEMTIME lpSystemTime)
{
	typedef INT (STDAPICALLTYPE *PFN)(double, LPSYSTEMTIME);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetOleAut32Proc("VariantTimeToSystemTime");
	if (s_pfn != NULL) return s_pfn(vtime, lpSystemTime);
	if (lpSystemTime != NULL) ZeroMemory(lpSystemTime, sizeof(*lpSystemTime));
	return 0;
}

void *__imp_SafeArrayCreateVector = (void *)SafeArrayCreateVector;
void *__imp_SystemTimeToVariantTime = (void *)SystemTimeToVariantTime;
void *__imp_VariantTimeToDosDateTime = (void *)VariantTimeToDosDateTime;
void *__imp_VariantTimeToSystemTime = (void *)VariantTimeToSystemTime;

/* ---- shell32 dynamic forwarders (both direct and __imp_ aliases) ---- */

int WINAPI DriveType(int iDrive)
{
	typedef int (WINAPI *PFN)(int);
	static PFN s_pfn = NULL;
	WCHAR root[4];
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("DriveType");
	if (s_pfn != NULL) return s_pfn(iDrive);
	if (iDrive < 0 || iDrive > 25) return DRIVE_NO_ROOT_DIR;
	root[0] = (WCHAR)(L'A' + iDrive);
	root[1] = L':';
	root[2] = L'\\';
	root[3] = L'\0';
	return (int)GetDriveTypeW(root);
}

int WINAPI RealDriveType(int iDrive, BOOL fOKToHitNet)
{
	typedef int (WINAPI *PFN)(int, BOOL);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("RealDriveType");
	if (s_pfn != NULL) return s_pfn(iDrive, fOKToHitNet);
	return DriveType(iDrive);
}

int WINAPI IsNetDrive(int iDrive)
{
	typedef int (WINAPI *PFN)(int);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("IsNetDrive");
	if (s_pfn != NULL) return s_pfn(iDrive);
	return DriveType(iDrive) == DRIVE_REMOTE ? 1 : 0;
}

UINT WINAPI ILGetSize(LPCITEMIDLIST pidl)
{
	UINT cb = 0;
	if (pidl == NULL) return 0;
	while (pidl->mkid.cb != 0) {
		cb += pidl->mkid.cb;
		pidl = (LPCITEMIDLIST)((const BYTE *)pidl + pidl->mkid.cb);
	}
	return cb + sizeof(USHORT);
}

LPITEMIDLIST WINAPI ILClone(LPCITEMIDLIST pidl)
{
	UINT cb = ILGetSize(pidl);
	LPITEMIDLIST copy;
	if (cb == 0) return NULL;
	copy = (LPITEMIDLIST)CoTaskMemAlloc(cb);
	if (copy != NULL) CopyMemory(copy, pidl, cb);
	return copy;
}

void WINAPI ILFree(LPITEMIDLIST pidl)
{
	CoTaskMemFree(pidl);
}

BOOL WINAPI ILIsEqual(LPCITEMIDLIST pidl1, LPCITEMIDLIST pidl2)
{
	typedef BOOL (WINAPI *PFN)(LPCITEMIDLIST, LPCITEMIDLIST);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("ILIsEqual");
	if (s_pfn != NULL) return s_pfn(pidl1, pidl2);
	{
		UINT cb1 = ILGetSize(pidl1);
		UINT cb2 = ILGetSize(pidl2);
		if (cb1 != cb2) return FALSE;
		if (cb1 == 0) return TRUE;
		return memcmp(pidl1, pidl2, cb1) == 0;
	}
}

void WINAPI SHFree(void *pv)
{
	CoTaskMemFree(pv);
}

HRESULT STDAPICALLTYPE SHBindToParent(LPCITEMIDLIST pidl, REFIID riid, void **ppv, LPCITEMIDLIST *ppidlLast)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(LPCITEMIDLIST, REFIID, void **, LPCITEMIDLIST *);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHBindToParent");
	if (s_pfn != NULL) return s_pfn(pidl, riid, ppv, ppidlLast);
	if (ppv != NULL) *ppv = NULL;
	if (ppidlLast != NULL) *ppidlLast = NULL;
	return E_NOTIMPL;
}

void WINAPI SHChangeNotify(LONG wEventId, UINT uFlags, LPCVOID dwItem1, LPCVOID dwItem2)
{
	typedef void (WINAPI *PFN)(LONG, UINT, LPCVOID, LPCVOID);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHChangeNotify");
	if (s_pfn != NULL) s_pfn(wEventId, uFlags, dwItem1, dwItem2);
}

HRESULT STDAPICALLTYPE SHCoCreateInstance(LPCWSTR pszCLSID, const CLSID *pclsid, IUnknown *pUnkOuter, REFIID riid, void **ppv)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(LPCWSTR, const CLSID *, IUnknown *, REFIID, void **);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHCoCreateInstance");
	if (s_pfn != NULL) return s_pfn(pszCLSID, pclsid, pUnkOuter, riid, ppv);
	if (ppv != NULL) *ppv = NULL;
	return REGDB_E_CLASSNOTREG;
}

BOOL WINAPI ShellExecuteExW(LPSHELLEXECUTEINFOW lpExecInfo)
{
	typedef BOOL (WINAPI *PFN)(LPSHELLEXECUTEINFOW);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("ShellExecuteExW");
	if (s_pfn != NULL) return s_pfn(lpExecInfo);
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

int WINAPI Shell_GetCachedImageIndex(LPCWSTR pszIconPath, int iIconIndex, UINT uIconFlags)
{
	typedef int (WINAPI *PFN)(LPCWSTR, int, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("Shell_GetCachedImageIndex");
	if (s_pfn != NULL) return s_pfn(pszIconPath, iIconIndex, uIconFlags);
	return -1;
}

DWORD WINAPI SHFormatDrive(HWND hwnd, UINT drive, UINT fmtID, UINT options)
{
	typedef DWORD (WINAPI *PFN)(HWND, UINT, UINT, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHFormatDrive");
	if (s_pfn != NULL) return s_pfn(hwnd, drive, fmtID, options);
	return (DWORD)-1;
}

HRESULT STDAPICALLTYPE SHGetDataFromIDListW(IShellFolder *psf, LPCITEMIDLIST pidl, int nFormat, void *pv, int cb)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(IShellFolder *, LPCITEMIDLIST, int, void *, int);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHGetDataFromIDListW");
	if (s_pfn != NULL) return s_pfn(psf, pidl, nFormat, pv, cb);
	return E_NOTIMPL;
}

HRESULT STDAPICALLTYPE SHGetDesktopFolder(IShellFolder **ppshf)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(IShellFolder **);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHGetDesktopFolder");
	if (s_pfn != NULL) return s_pfn(ppshf);
	if (ppshf != NULL) *ppshf = NULL;
	return E_NOTIMPL;
}

HRESULT STDAPICALLTYPE SHGetInstanceExplorer(IUnknown **ppunk)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(IUnknown **);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHGetInstanceExplorer");
	if (s_pfn != NULL) return s_pfn(ppunk);
	if (ppunk != NULL) *ppunk = NULL;
	return E_FAIL;
}

BOOL WINAPI SHGetNewLinkInfoA(LPCSTR pszLinkTo, LPCSTR pszDir, LPSTR pszName, BOOL *pfMustCopy, UINT uFlags)
{
	typedef BOOL (WINAPI *PFN)(LPCSTR, LPCSTR, LPSTR, BOOL *, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHGetNewLinkInfoA");
	if (s_pfn != NULL) return s_pfn(pszLinkTo, pszDir, pszName, pfMustCopy, uFlags);
	return FALSE;
}

BOOL WINAPI SHGetNewLinkInfoW(LPCWSTR pszLinkTo, LPCWSTR pszDir, LPWSTR pszName, BOOL *pfMustCopy, UINT uFlags)
{
	typedef BOOL (WINAPI *PFN)(LPCWSTR, LPCWSTR, LPWSTR, BOOL *, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHGetNewLinkInfoW");
	if (s_pfn != NULL) return s_pfn(pszLinkTo, pszDir, pszName, pfMustCopy, uFlags);
	return FALSE;
}

UINT WINAPI DragQueryFileW(HDROP hDrop, UINT iFile, LPWSTR lpszFile, UINT cch)
{
	typedef UINT (WINAPI *PFN)(HDROP, UINT, LPWSTR, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("DragQueryFileW");
	if (s_pfn != NULL) return s_pfn(hDrop, iFile, lpszFile, cch);
	return 0;
}

LPITEMIDLIST WINAPI SHBrowseForFolderW(LPBROWSEINFOW lpbi)
{
	typedef LPITEMIDLIST (WINAPI *PFN)(LPBROWSEINFOW);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHBrowseForFolderW");
	if (s_pfn != NULL) return s_pfn(lpbi);
	return NULL;
}

BOOL WINAPI SHGetPathFromIDListW(LPCITEMIDLIST pidl, LPWSTR pszPath)
{
	typedef BOOL (WINAPI *PFN)(LPCITEMIDLIST, LPWSTR);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHGetPathFromIDListW");
	if (s_pfn != NULL) return s_pfn(pidl, pszPath);
	if (pszPath != NULL) pszPath[0] = L'\0';
	return FALSE;
}

int WINAPI SHFileOperationW(LPSHFILEOPSTRUCTW lpFileOp)
{
	typedef int (WINAPI *PFN)(LPSHFILEOPSTRUCTW);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHFileOperationW");
	if (s_pfn != NULL) return s_pfn(lpFileOp);
	return ERROR_CALL_NOT_IMPLEMENTED;
}

UINT WINAPI ExtractIconExW(LPCWSTR lpszFile, int nIconIndex, HICON *phiconLarge, HICON *phiconSmall, UINT nIcons)
{
	typedef UINT (WINAPI *PFN)(LPCWSTR, int, HICON *, HICON *, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("ExtractIconExW");
	if (s_pfn != NULL) return s_pfn(lpszFile, nIconIndex, phiconLarge, phiconSmall, nIcons);
	return 0;
}

HICON WINAPI ExtractIconW(HINSTANCE hInst, LPCWSTR lpszExeFileName, UINT nIconIndex)
{
	typedef HICON (WINAPI *PFN)(HINSTANCE, LPCWSTR, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("ExtractIconW");
	if (s_pfn != NULL) return s_pfn(hInst, lpszExeFileName, nIconIndex);
	return NULL;
}

HRESULT STDAPICALLTYPE SHDefExtractIconW(LPCWSTR pszIconFile, int iIndex, UINT uFlags, HICON *phiconLarge, HICON *phiconSmall, UINT nIconSize)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(LPCWSTR, int, UINT, HICON *, HICON *, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHDefExtractIconW");
	if (s_pfn != NULL) return s_pfn(pszIconFile, iIndex, uFlags, phiconLarge, phiconSmall, nIconSize);
	if (phiconLarge != NULL) *phiconLarge = NULL;
	if (phiconSmall != NULL) *phiconSmall = NULL;
	return S_FALSE;
}

void WINAPI SHFlushSFCache(void)
{
	typedef void (WINAPI *PFN)(void);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHFlushSFCache");
	if (s_pfn != NULL) s_pfn();
}

DWORD_PTR WINAPI SHGetFileInfoW(LPCWSTR pszPath, DWORD dwFileAttributes, SHFILEINFOW *psfi, UINT cbFileInfo, UINT uFlags)
{
	typedef DWORD_PTR (WINAPI *PFN)(LPCWSTR, DWORD, SHFILEINFOW *, UINT, UINT);
	static PFN s_pfn = NULL;
	if (s_pfn == NULL) s_pfn = (PFN)_GetShell32Proc("SHGetFileInfoW");
	if (s_pfn != NULL) return s_pfn(pszPath, dwFileAttributes, psfi, cbFileInfo, uFlags);
	return 0;
}

/* __imp_ pointers for dllimport references to shell32/apphelp functions */
void *__imp_DriveType = (void *)DriveType;
void *__imp_RealDriveType = (void *)RealDriveType;
void *__imp_IsNetDrive = (void *)IsNetDrive;
void *__imp_ILClone = (void *)ILClone;
void *__imp_ILFree = (void *)ILFree;
void *__imp_ILGetSize = (void *)ILGetSize;
void *__imp_ILIsEqual = (void *)ILIsEqual;
void *__imp_SHBindToParent = (void *)SHBindToParent;
void *__imp_SHChangeNotify = (void *)SHChangeNotify;
void *__imp_SHCoCreateInstance = (void *)SHCoCreateInstance;
void *__imp_ShellExecuteExW = (void *)ShellExecuteExW;
void *__imp_Shell_GetCachedImageIndex = (void *)Shell_GetCachedImageIndex;
void *__imp_SHFormatDrive = (void *)SHFormatDrive;
void *__imp_SHFree = (void *)SHFree;
void *__imp_SHGetDataFromIDListW = (void *)SHGetDataFromIDListW;
void *__imp_SHGetDesktopFolder = (void *)SHGetDesktopFolder;
void *__imp_SHGetInstanceExplorer = (void *)SHGetInstanceExplorer;
void *__imp_SHGetNewLinkInfoA = (void *)SHGetNewLinkInfoA;
void *__imp_SHGetNewLinkInfoW = (void *)SHGetNewLinkInfoW;

/* ---- winmm / mpr / version / mlang / msi / setupapi / userenv / apphelp / htmlhelp ---- */

BOOL WINAPI PlaySoundW(LPCWSTR pszSound, HMODULE hmod, DWORD fdwSound)
{
	typedef BOOL (WINAPI *PFN_PLAYSOUNDW)(LPCWSTR, HMODULE, DWORD);
	static PFN_PLAYSOUNDW s_pfn = NULL;
	static BOOL s_tried = FALSE;
	if (!s_tried) {
		HMODULE h = LoadLibraryW(L"winmm.dll");
		if (h != NULL) {
			s_pfn = (PFN_PLAYSOUNDW)GetProcAddress(h, "PlaySoundW");
		}
		s_tried = TRUE;
	}
	return s_pfn ? s_pfn(pszSound, hmod, fdwSound) : FALSE;
}

DWORD WINAPI WNetRestoreConnectionW(HWND hwndParent, LPCWSTR lpDevice)
{
	UNREFERENCED_PARAMETER(hwndParent);
	UNREFERENCED_PARAMETER(lpDevice);
	return ERROR_NO_NETWORK;
}

DWORD WINAPI WNetGetLastErrorW(LPDWORD lpError, LPWSTR lpErrorBuf, DWORD nErrorBufSize, LPWSTR lpNameBuf, DWORD nNameBufSize)
{
	if (lpError != NULL) *lpError = 0;
	if (lpErrorBuf != NULL && nErrorBufSize > 0) lpErrorBuf[0] = L'\0';
	if (lpNameBuf != NULL && nNameBufSize > 0) lpNameBuf[0] = L'\0';
	return NO_ERROR;
}

DWORD WINAPI WNetGetResourceInformationA(LPNETRESOURCEA lpNetResource, LPVOID lpBuffer, LPDWORD lpcbBuffer, LPSTR *lplpSystem)
{
	UNREFERENCED_PARAMETER(lpNetResource);
	UNREFERENCED_PARAMETER(lpBuffer);
	UNREFERENCED_PARAMETER(lpcbBuffer);
	UNREFERENCED_PARAMETER(lplpSystem);
	return ERROR_NO_NETWORK;
}

DWORD WINAPI WNetGetResourceInformationW(LPNETRESOURCEW lpNetResource, LPVOID lpBuffer, LPDWORD lpcbBuffer, LPWSTR *lplpSystem)
{
	UNREFERENCED_PARAMETER(lpNetResource);
	UNREFERENCED_PARAMETER(lpBuffer);
	UNREFERENCED_PARAMETER(lpcbBuffer);
	UNREFERENCED_PARAMETER(lplpSystem);
	return ERROR_NO_NETWORK;
}

static FARPROC _GetVersionProc(LPCSTR pszName)
{
	HMODULE h = _LoadDelayMod(&s_hVersion, L"version.dll");
	return h ? GetProcAddress(h, pszName) : NULL;
}

static FARPROC _GetMlangProc(LPCSTR pszName)
{
	HMODULE h = _LoadDelayMod(&s_hMlang, L"mlang.dll");
	return h ? GetProcAddress(h, pszName) : NULL;
}

DWORD WINAPI GetFileVersionInfoSizeA(LPSTR lptstrFilename, LPDWORD lpdwHandle)
{
	typedef DWORD (WINAPI *PFN)(LPSTR, LPDWORD);
	static PFN s_pfn = NULL;
	if (!s_pfn) s_pfn = (PFN)_GetVersionProc("GetFileVersionInfoSizeA");
	if (s_pfn) return s_pfn(lptstrFilename, lpdwHandle);
	if (lpdwHandle != NULL) *lpdwHandle = 0;
	return 0;
}

DWORD WINAPI GetFileVersionInfoSizeW(LPWSTR lptstrFilename, LPDWORD lpdwHandle)
{
	typedef DWORD (WINAPI *PFN)(LPWSTR, LPDWORD);
	static PFN s_pfn = NULL;
	if (!s_pfn) s_pfn = (PFN)_GetVersionProc("GetFileVersionInfoSizeW");
	if (s_pfn) return s_pfn(lptstrFilename, lpdwHandle);
	if (lpdwHandle != NULL) *lpdwHandle = 0;
	return 0;
}

BOOL WINAPI GetFileVersionInfoA(LPSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData)
{
	typedef BOOL (WINAPI *PFN)(LPSTR, DWORD, DWORD, LPVOID);
	static PFN s_pfn = NULL;
	if (!s_pfn) s_pfn = (PFN)_GetVersionProc("GetFileVersionInfoA");
	if (s_pfn) return s_pfn(lptstrFilename, dwHandle, dwLen, lpData);
	return FALSE;
}

BOOL WINAPI GetFileVersionInfoW(LPWSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData)
{
	typedef BOOL (WINAPI *PFN)(LPWSTR, DWORD, DWORD, LPVOID);
	static PFN s_pfn = NULL;
	if (!s_pfn) s_pfn = (PFN)_GetVersionProc("GetFileVersionInfoW");
	if (s_pfn) return s_pfn(lptstrFilename, dwHandle, dwLen, lpData);
	return FALSE;
}

BOOL WINAPI VerQueryValueA(const LPVOID pBlock, LPSTR lpSubBlock, LPVOID *lplpBuffer, PUINT puLen)
{
	typedef BOOL (WINAPI *PFN)(const LPVOID, LPSTR, LPVOID *, PUINT);
	static PFN s_pfn = NULL;
	if (!s_pfn) s_pfn = (PFN)_GetVersionProc("VerQueryValueA");
	if (s_pfn) return s_pfn(pBlock, lpSubBlock, lplpBuffer, puLen);
	if (lplpBuffer != NULL) *lplpBuffer = NULL;
	if (puLen != NULL) *puLen = 0;
	return FALSE;
}

BOOL WINAPI VerQueryValueW(const LPVOID pBlock, LPWSTR lpSubBlock, LPVOID *lplpBuffer, PUINT puLen)
{
	typedef BOOL (WINAPI *PFN)(const LPVOID, LPWSTR, LPVOID *, PUINT);
	static PFN s_pfn = NULL;
	if (!s_pfn) s_pfn = (PFN)_GetVersionProc("VerQueryValueW");
	if (s_pfn) return s_pfn(pBlock, lpSubBlock, lplpBuffer, puLen);
	if (lplpBuffer != NULL) *lplpBuffer = NULL;
	if (puLen != NULL) *puLen = 0;
	return FALSE;
}

HRESULT STDAPICALLTYPE ConvertINetMultiByteToUnicode(LPDWORD lpdwMode, DWORD dwEncoding, LPCSTR lpSrcStr, LPINT lpnMultiCharCount, LPWSTR lpDstStr, LPINT lpnWideCharCount)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(LPDWORD, DWORD, LPCSTR, LPINT, LPWSTR, LPINT);
	static PFN s_pfn = NULL;
	if (!s_pfn) s_pfn = (PFN)_GetMlangProc("ConvertINetMultiByteToUnicode");
	if (s_pfn) return s_pfn(lpdwMode, dwEncoding, lpSrcStr, lpnMultiCharCount, lpDstStr, lpnWideCharCount);
	return E_NOTIMPL;
}

HRESULT STDAPICALLTYPE ConvertINetUnicodeToMultiByte(LPDWORD lpdwMode, DWORD dwEncoding, LPCWSTR lpSrcStr, LPINT lpnWideCharCount, LPSTR lpDstStr, LPINT lpnMultiCharCount)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(LPDWORD, DWORD, LPCWSTR, LPINT, LPSTR, LPINT);
	static PFN s_pfn = NULL;
	if (!s_pfn) s_pfn = (PFN)_GetMlangProc("ConvertINetUnicodeToMultiByte");
	if (s_pfn) return s_pfn(lpdwMode, dwEncoding, lpSrcStr, lpnWideCharCount, lpDstStr, lpnMultiCharCount);
	return E_NOTIMPL;
}

HRESULT STDAPICALLTYPE LcidToRfc1766A(LCID Locale, LPSTR pszRfc1766, int iMaxLength)
{
	typedef HRESULT (STDAPICALLTYPE *PFN)(LCID, LPSTR, int);
	static PFN s_pfn = NULL;
	if (!s_pfn) s_pfn = (PFN)_GetMlangProc("LcidToRfc1766A");
	if (s_pfn) return s_pfn(Locale, pszRfc1766, iMaxLength);
	if (pszRfc1766 != NULL && iMaxLength > 0) {
		lstrcpynA(pszRfc1766, "en-us", iMaxLength);
		return S_OK;
	}
	return E_INVALIDARG;
}

UINT WINAPI MsiGetProductInfoW(LPCWSTR szProduct, LPCWSTR szProperty, LPWSTR lpValueBuf, LPDWORD pcchValueBuf)
{
	UNREFERENCED_PARAMETER(szProduct);
	UNREFERENCED_PARAMETER(szProperty);
	UNREFERENCED_PARAMETER(lpValueBuf);
	UNREFERENCED_PARAMETER(pcchValueBuf);
	return ERROR_UNKNOWN_PRODUCT;
}

HDEVINFO WINAPI SetupDiGetClassDevsA(const GUID *ClassGuid, PCSTR Enumerator, HWND hwndParent, DWORD Flags)
{
	UNREFERENCED_PARAMETER(ClassGuid);
	UNREFERENCED_PARAMETER(Enumerator);
	UNREFERENCED_PARAMETER(hwndParent);
	UNREFERENCED_PARAMETER(Flags);
	return INVALID_HANDLE_VALUE;
}

BOOL WINAPI SetupDiEnumDeviceInterfaces(HDEVINFO DeviceInfoSet, PSP_DEVINFO_DATA DeviceInfoData, const GUID *InterfaceClassGuid, DWORD MemberIndex, PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData)
{
	UNREFERENCED_PARAMETER(DeviceInfoSet);
	UNREFERENCED_PARAMETER(DeviceInfoData);
	UNREFERENCED_PARAMETER(InterfaceClassGuid);
	UNREFERENCED_PARAMETER(MemberIndex);
	UNREFERENCED_PARAMETER(DeviceInterfaceData);
	return FALSE;
}

BOOL WINAPI SetupDiGetDeviceInterfaceDetailA(HDEVINFO DeviceInfoSet, PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, PSP_DEVICE_INTERFACE_DETAIL_DATA_A DeviceInterfaceDetailData, DWORD DeviceInterfaceDetailDataSize, PDWORD RequiredSize, PSP_DEVINFO_DATA DeviceInfoData)
{
	UNREFERENCED_PARAMETER(DeviceInfoSet);
	UNREFERENCED_PARAMETER(DeviceInterfaceData);
	UNREFERENCED_PARAMETER(DeviceInterfaceDetailData);
	UNREFERENCED_PARAMETER(DeviceInterfaceDetailDataSize);
	UNREFERENCED_PARAMETER(RequiredSize);
	UNREFERENCED_PARAMETER(DeviceInfoData);
	return FALSE;
}

BOOL WINAPI SetupDiDestroyDeviceInfoList(HDEVINFO DeviceInfoSet)
{
	UNREFERENCED_PARAMETER(DeviceInfoSet);
	return TRUE;
}

BOOL WINAPI ExpandEnvironmentStringsForUserW(HANDLE hToken, LPCWSTR lpSrc, LPWSTR lpDest, DWORD dwSize)
{
	UNREFERENCED_PARAMETER(hToken);
	return ExpandEnvironmentStringsW(lpSrc, lpDest, dwSize) != 0;
}

BOOL WINAPI ApphelpCheckShellObject(REFCLSID ObjectCLSID, BOOL bShimIfNecessary, ULONGLONG *pullFlags)
{
	UNREFERENCED_PARAMETER(ObjectCLSID);
	UNREFERENCED_PARAMETER(bShimIfNecessary);
	if (pullFlags != NULL) *pullFlags = 0;
	return TRUE;
}
void *__imp_ApphelpCheckShellObject = (void *)ApphelpCheckShellObject;

HWND WINAPI HtmlHelpA(HWND hwndCaller, LPCSTR pszFile, UINT uCommand, DWORD_PTR dwData)
{
	UNREFERENCED_PARAMETER(hwndCaller);
	UNREFERENCED_PARAMETER(pszFile);
	UNREFERENCED_PARAMETER(uCommand);
	UNREFERENCED_PARAMETER(dwData);
	return NULL;
}

HWND WINAPI HtmlHelpW(HWND hwndCaller, LPCWSTR pszFile, UINT uCommand, DWORD_PTR dwData)
{
	UNREFERENCED_PARAMETER(hwndCaller);
	UNREFERENCED_PARAMETER(pszFile);
	UNREFERENCED_PARAMETER(uCommand);
	UNREFERENCED_PARAMETER(dwData);
	return NULL;
}
