/*
 * Satisfies user32's __declspec(dllimport) AlphaBlend (normally delayloaded
 * from msimg32.dll) by forwarding directly to gdi32's private GdiAlphaBlend.
 */

#include <windows.h>

WINGDIAPI BOOL WINAPI GdiAlphaBlend(
	HDC hdcDest,
	int DstX,
	int DstY,
	int DstCx,
	int DstCy,
	HDC hdcSrc,
	int SrcX,
	int SrcY,
	int SrcCx,
	int SrcCy,
	BLENDFUNCTION BlendFunction
	);

static BOOL
WINAPI
LocalAlphaBlend(
	HDC hdcDest,
	int DstX,
	int DstY,
	int DstCx,
	int DstCy,
	HDC hdcSrc,
	int SrcX,
	int SrcY,
	int SrcCx,
	int SrcCy,
	BLENDFUNCTION BlendFunction
	)
{
	return GdiAlphaBlend(
		hdcDest, DstX, DstY, DstCx, DstCy,
		hdcSrc, SrcX, SrcY, SrcCx, SrcCy,
		BlendFunction
	);
}

void *__imp_AlphaBlend = (void *)&LocalAlphaBlend;
