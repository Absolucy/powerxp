/*
 * Static helper definitions (stock4 / GUID / RTL mirroring / DllMain bridge)
 * for Windows XP SP1 PowerPC comctl32.dll (v5.82).
 */

#include <windows.h>
#include <objbase.h>
#include <shlwapi.h>
#include <initguid.h>

DEFINE_GUID(IID_IUnknown,        0x00000000, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IPersist,        0x0000010c, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IPersistStream,  0x00000109, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IDropTarget,     0x00000122, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46);
DEFINE_GUID(IID_IImageList,      0x46EB5926, 0x582E, 0x4017, 0x9F, 0xDF, 0xE8, 0x99, 0x8D, 0xAA, 0x09, 0x50);
DEFINE_GUID(CLSID_ImageList,     0x7C476BA2, 0x02B1, 0x48F4, 0x80, 0x48, 0xB2, 0x46, 0x19, 0xDD, 0xC0, 0x58);
DEFINE_GUID(IID_IImageListPriv,  0xE94CC23B, 0x0916, 0x4BA6, 0x93, 0xF4, 0xAA, 0x52, 0xB5, 0x35, 0x5E, 0xE8);
DEFINE_GUID(IID_IImgCtx,         0x3050F3D7, 0x98B5, 0x11CF, 0xBB, 0x82, 0x00, 0xAA, 0x00, 0xBD, 0xCE, 0x0B);
DEFINE_GUID(CLSID_IImgCtx,       0x3050F3D6, 0x98B5, 0x11CF, 0xBB, 0x82, 0x00, 0xAA, 0x00, 0xBD, 0xCE, 0x0B);
DEFINE_GUID(IID_ILVRange,        0x96A23E16, 0xA1BC, 0x11D1, 0xB0, 0x84, 0x00, 0xC0, 0x4F, 0xC3, 0x3A, 0xA5);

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

/* RTL mirroring constants and helpers (Windows NT 5.x native layout support) */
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

BOOL Mirror_IsProcessRTL(VOID)
{
	DWORD dwLayout = 0;
	return GetProcessDefaultLayout(&dwLayout) && (dwLayout & LAYOUT_RTL) != 0;
}

DWORD Mirror_MirrorDC(HDC hdc)
{
	return SetLayout(hdc, LAYOUT_RTL);
}

DWORD Mirror_SetLayout(HDC hdc, DWORD dwLayout)
{
	return SetLayout(hdc, dwLayout);
}

BOOL EditBiDiDLGTemplate(LPVOID pTemplate, DWORD dwFlags, LPWSTR lpszFont, WORD wFontSize)
{
	(void)pTemplate;
	(void)dwFlags;
	(void)lpszFont;
	(void)wFontSize;
	return FALSE;
}
