#include <windows.h>

BOOL WINAPI GdiTransparentBlt(
	HDC hdcDest, int xoriginDest, int yoriginDest, int wDest, int hDest,
	HDC hdcSrc, int xoriginSrc, int yoriginSrc, int wSrc, int hSrc,
	UINT crTransparent);
BOOL WINAPI GdiGradientFill(
	HDC hdc, PTRIVERTEX pVertex, ULONG nVertex,
	PVOID pMesh, ULONG nMesh, ULONG ulMode);
BOOL WINAPI GdiAlphaBlend(
	HDC hdcDest, int xoriginDest, int yoriginDest, int wDest, int hDest,
	HDC hdcSrc, int xoriginSrc, int yoriginSrc, int wSrc, int hSrc,
	BLENDFUNCTION ftn);

BOOLEAN WINAPI DllInitialize(PVOID hinst, ULONG reason, PVOID ctx)
{
	(void)ctx;
	if (reason == DLL_PROCESS_ATTACH)
		DisableThreadLibraryCalls((HMODULE)hinst);
	return TRUE;
}

BOOL WINAPI TransparentBlt(
	HDC hdcDest, int xoriginDest, int yoriginDest, int wDest, int hDest,
	HDC hdcSrc, int xoriginSrc, int yoriginSrc, int wSrc, int hSrc,
	UINT crTransparent)
{
	return GdiTransparentBlt(hdcDest, xoriginDest, yoriginDest, wDest, hDest,
		hdcSrc, xoriginSrc, yoriginSrc, wSrc, hSrc, crTransparent);
}

BOOL WINAPI GradientFill(
	HDC hdc, PTRIVERTEX pVertex, ULONG nVertex,
	PVOID pMesh, ULONG nMesh, ULONG ulMode)
{
	return GdiGradientFill(hdc, pVertex, nVertex, pMesh, nMesh, ulMode);
}

BOOL WINAPI AlphaBlend(
	HDC hdcDest, int xoriginDest, int yoriginDest, int wDest, int hDest,
	HDC hdcSrc, int xoriginSrc, int yoriginSrc, int wSrc, int hSrc,
	BLENDFUNCTION ftn)
{
	return GdiAlphaBlend(hdcDest, xoriginDest, yoriginDest, wDest, hDest,
		hdcSrc, xoriginSrc, yoriginSrc, wSrc, hSrc, ftn);
}

void WINAPI vSetDdrawflag(void)
{
}
