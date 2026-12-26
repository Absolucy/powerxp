/*
 * Static helper definitions (stock / GUID / RTL mirroring / delay-load stubs /
 * DllMain bridge) for Windows XP SP1 PowerPC comctl32.dll v6.0.
 */

#define _WIN32_WINNT 0x0501
#define _WIN32_IE 0x0600
#include <windows.h>
#include <objbase.h>
#include <shlwapi.h>
#include <initguid.h>

DEFINE_GUID(GUID_NULL,           0x00000000, 0x0000, 0x0000, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
DEFINE_GUID(IID_IUnknown,        0x00000000, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IDispatch,       0x00020400, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IOleWindow,      0x00000114, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IAccessible,     0x618736E0, 0x3C3D, 0x11CF, 0x81, 0x0C, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71);
DEFINE_GUID(IID_IPersist,        0x0000010c, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IPersistStream,  0x00000109, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IDropTarget,     0x00000122, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IImageList,      0x46EB5926, 0x582E, 0x4017, 0x9F, 0xDF, 0xE8, 0x99, 0x8D, 0xAA, 0x09, 0x50);
DEFINE_GUID(CLSID_ImageList,     0x7C476BA2, 0x02B1, 0x48F4, 0x80, 0x48, 0xB2, 0x46, 0x19, 0xDD, 0xC0, 0x58);
DEFINE_GUID(IID_IImageListPriv,  0xE94CC23B, 0x0916, 0x4BA6, 0x93, 0xF4, 0xAA, 0x52, 0xB5, 0x35, 0x5E, 0xE8);
DEFINE_GUID(IID_IImageListPersistStream, 0x4D4BE85C, 0x9BF6, 0x4218, 0x99, 0x9A, 0x8E, 0xA4, 0x89, 0xF0, 0x8E, 0xF7);
DEFINE_GUID(IID_IImgCtx,         0x3050F3D7, 0x98B5, 0x11CF, 0xBB, 0x82, 0x00, 0xAA, 0x00, 0xBD, 0xCE, 0x0B);
DEFINE_GUID(CLSID_IImgCtx,       0x3050F3D6, 0x98B5, 0x11CF, 0xBB, 0x82, 0x00, 0xAA, 0x00, 0xBD, 0xCE, 0x0B);
DEFINE_GUID(IID_ILVRange,        0x96A23E16, 0xA1BC, 0x11D1, 0xB0, 0x84, 0x00, 0xC0, 0x4F, 0xC3, 0x3A, 0xA5);
DEFINE_GUID(IID_IImageListSparseCallback, 0x8126E097, 0x26C0, 0x430E, 0x8D, 0x73, 0x11, 0x30, 0x9F, 0x84, 0xEA, 0x3A);
DEFINE_GUID(IID_IControlMarkup,  0xD6D2FBAE, 0xF116, 0x462C, 0x9D, 0x5A, 0x83, 0xBA, 0x34, 0x2C, 0xB6, 0x07);
DEFINE_GUID(IID_IMarkupCallback, 0x4E8D9B51, 0xF57B, 0x493B, 0xB9, 0x24, 0x1A, 0xB5, 0x89, 0x1B, 0x41, 0x83);

/* Bridge CRT _DllMainCRTStartup -> comctl32 LibMain */
BOOL WINAPI LibMain(HANDLE hDll, DWORD dwReason, LPVOID pv);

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

BOOL
IsValidHDPA(
	LPVOID hdpa
	)
{
	return hdpa != NULL && !IsBadWritePtr(hdpa, 5 * sizeof(DWORD));
}

/* RTL mirroring helpers */
#ifndef WS_EX_LAYOUTRTL
#define WS_EX_LAYOUTRTL 0x00400000L
#endif
#ifndef WS_EX_NOINHERITLAYOUT
#define WS_EX_NOINHERITLAYOUT 0x00100000L
#endif
#ifndef LAYOUT_RTL
#define LAYOUT_RTL 0x00000001
#endif
DWORD WINAPI GetLayout(HDC hdc);
DWORD WINAPI SetLayout(HDC hdc, DWORD dwLayout);
BOOL WINAPI GetProcessDefaultLayout(DWORD *pdwDefaultLayout);

DWORD dwExStyleRTLMirrorWnd = WS_EX_LAYOUTRTL;
DWORD dwExStyleNoInheritLayout = WS_EX_NOINHERITLAYOUT;

BOOL Mirror_IsEnabledOS(VOID) { return TRUE; }
BOOL Mirror_IsWindowMirroredRTL(HWND hWnd) { return (GetWindowLongW(hWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0; }
BOOL Mirror_IsDCMirroredRTL(HDC hdc) { return (GetLayout(hdc) & LAYOUT_RTL) != 0; }
BOOL Mirror_IsProcessRTL(VOID) {
	DWORD dwLayout = 0;
	return GetProcessDefaultLayout(&dwLayout) && (dwLayout & LAYOUT_RTL) != 0;
}
DWORD Mirror_MirrorDC(HDC hdc) { return SetLayout(hdc, LAYOUT_RTL); }
DWORD Mirror_SetLayout(HDC hdc, DWORD dwLayout) { return SetLayout(hdc, dwLayout); }

BOOL EditBiDiDLGTemplate(LPVOID pTemplate, DWORD dwFlags, LPWSTR lpszFont, WORD wFontSize)
{
	(void)pTemplate; (void)dwFlags; (void)lpszFont; (void)wFontSize;
	return FALSE;
}

/* Optional delay-load stubs (winmm / oleacc) */
BOOL WINAPI PlaySoundW(LPCWSTR pszSound, HMODULE hmod, DWORD fdwSound)
{
	(void)pszSound; (void)hmod; (void)fdwSound;
	return FALSE;
}

LRESULT WINAPI LresultFromObject(REFIID riid, WPARAM wParam, LPUNKNOWN pAcc)
{
	(void)riid; (void)wParam; (void)pAcc;
	return E_NOTIMPL;
}

HRESULT WINAPI AccessibleObjectFromWindow(HWND hwnd, DWORD dwId, REFIID riid, void **ppvObject)
{
	(void)hwnd; (void)dwId; (void)riid;
	if (ppvObject) {
		*ppvObject = NULL;
	}
	return E_NOTIMPL;
}

BOOL IsBiDiLocalizedSystem(VOID)
{
	return FALSE;
}

/* Wx86 on-the-fly stubs (not running x86 thunks in XP PPC) */
BOOL Wx86IsCallThunked(VOID)
{
	return FALSE;
}

PVOID Wx86ThunkProc(PVOID pvAddress, PVOID pvCBDispatch, BOOL fNativeToX86)
{
	(void)pvCBDispatch; (void)fNativeToX86;
	return pvAddress;
}

UINT Wx86Callback(PROC pfnCallBack, HWND hwnd, UINT uMsg, LPARAM lParam)
{
	typedef UINT (WINAPI *PFN_CB)(HWND, UINT, LPARAM);
	return pfnCallBack ? ((PFN_CB)pfnCallBack)(hwnd, uMsg, lParam) : 0;
}
