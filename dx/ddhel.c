// Windows XP SP1 PowerPC DirectDraw Hardware Emulation Layer (HEL).
// Handles system-memory surfaces, software blits/fills/colorkeys/stretches/mirrors,
// palette emulation, and GDI fallback when running without a DirectDraw HAL.

#include "ddrawpr.h"
#include "ddrawgdi.h"
#include <string.h>

// Standard COM GUIDs referenced by ddraw/main (no separate uuid.lib in harness).
const GUID GUID_NULL = { 0x00000000, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } };
const IID IID_IUnknown = { 0x00000000, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
const IID IID_IClassFactory = { 0x00000001, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };

#define HEL_BMI_SIZE (sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD))

static LPDDPIXELFORMAT
HelGetSurfacePF(LPDDRAWI_DDRAWSURFACE_LCL surf_lcl)
{
	if (surf_lcl->dwFlags & DDRAWISURF_HASPIXELFORMAT) {
		return &surf_lcl->lpGbl->ddpfSurface;
	}
	return &surf_lcl->lpSurfMore->lpDD_lcl->lpGbl->vmiData.ddpfDisplay;
}

static LPBYTE
HelGetSurfacePtr(LPDDRAWI_DDRAWSURFACE_LCL surf_lcl)
{
	LPDDRAWI_DDRAWSURFACE_GBL gbl = surf_lcl->lpGbl;
	if (surf_lcl->ddsCaps.dwCaps & DDSCAPS_SYSTEMMEMORY) {
		return (LPBYTE)gbl->fpVidMem;
	}
	// On NT, ddsblt.c locks VRAM surfaces via InternalLock and stores the
	// user-mode mapping in fpNTAlias before calling HELDDSurface.Blt.
	if (GET_LPDDRAWSURFACE_GBL_MORE(gbl)->fpNTAlias != 0) {
		return (LPBYTE)GET_LPDDRAWSURFACE_GBL_MORE(gbl)->fpNTAlias;
	}
	return (LPBYTE)gbl->fpVidMem;
}

static DWORD
HelGetBytesPerPixel(const DDPIXELFORMAT *pf)
{
	if (pf == NULL) {
		return 4;
	}
	if (pf->dwFlags & DDPF_FOURCC) {
		if (pf->dwFourCC == MAKEFOURCC('Y', 'U', 'Y', '2') ||
		    pf->dwFourCC == MAKEFOURCC('U', 'Y', 'V', 'Y')) {
			return 2;
		}
		return 0;
	}
	if (pf->dwFlags & DDPF_ZBUFFER) {
		return (pf->dwZBufferBitDepth + 7u) / 8u;
	}
	if (pf->dwRGBBitCount == 0) {
		return 0;
	}
	return (pf->dwRGBBitCount + 7u) / 8u;
}

static void
HelSetRopBit(DWORD *ropTable, DWORD rop3)
{
	DWORD idx = (rop3 >> 16) & 0xFFu;
	ropTable[idx >> 5] |= (1u << (idx & 31u));
}

// Public helpers expected by ddraw/main.

DWORD
GetDxtBlkSize(DWORD dwFourCC)
{
	switch (dwFourCC) {
	case MAKEFOURCC('D', 'X', 'T', '1'):
		return 8;
	case MAKEFOURCC('D', 'X', 'T', '2'):
	case MAKEFOURCC('D', 'X', 'T', '3'):
	case MAKEFOURCC('D', 'X', 'T', '4'):
	case MAKEFOURCC('D', 'X', 'T', '5'):
		return 16;
	default:
		return 0;
	}
}

void
FreeRleData(LPDDRAWI_DDRAWSURFACE_LCL psurf)
{
	(void)psurf;
}

HRESULT WINAPI
RegisterSpecialCase(DWORD dwParam1, DWORD dwParam2, DWORD dwParam3, DWORD dwParam4)
{
	(void)dwParam1;
	(void)dwParam2;
	(void)dwParam3;
	(void)dwParam4;
	return DDERR_UNSUPPORTED;
}

BOOL
doPixelFormatsMatch(LPDDPIXELFORMAT pf1, LPDDPIXELFORMAT pf2)
{
	if (pf1 == pf2) {
		return TRUE;
	}
	if (pf1 == NULL || pf2 == NULL) {
		return FALSE;
	}
	if (pf1->dwFlags != pf2->dwFlags) {
		return FALSE;
	}
	if (pf1->dwFlags & DDPF_FOURCC) {
		return pf1->dwFourCC == pf2->dwFourCC;
	}
	if (pf1->dwFlags & DDPF_ZBUFFER) {
		return pf1->dwZBufferBitDepth == pf2->dwZBufferBitDepth &&
		       pf1->dwZBitMask == pf2->dwZBitMask &&
		       pf1->dwStencilBitDepth == pf2->dwStencilBitDepth &&
		       pf1->dwStencilBitMask == pf2->dwStencilBitMask;
	}
	if (pf1->dwRGBBitCount != pf2->dwRGBBitCount) {
		return FALSE;
	}
	if (pf1->dwFlags & DDPF_RGB) {
		if (pf1->dwRGBBitCount > 8) {
			if (pf1->dwRBitMask != pf2->dwRBitMask ||
			    pf1->dwGBitMask != pf2->dwGBitMask ||
			    pf1->dwBBitMask != pf2->dwBBitMask) {
				return FALSE;
			}
		}
		if ((pf1->dwFlags & DDPF_ALPHAPIXELS) &&
		    pf1->dwRGBAlphaBitMask != pf2->dwRGBAlphaBitMask) {
			return FALSE;
		}
	}
	return TRUE;
}

SCODE
InitDIB(HDC hdc, LPBITMAPINFO lpbmi)
{
	HDC hUseDc = hdc;
	BOOL ownDc = FALSE;
	int bpp, w, h;
	DWORD *masks;

	if (lpbmi == NULL) {
		return E_INVALIDARG;
	}
	if (hUseDc == NULL) {
		hUseDc = GetDC(NULL);
		ownDc = TRUE;
	}
	if (hUseDc == NULL) {
		return E_FAIL;
	}

	ZeroMemory(lpbmi, HEL_BMI_SIZE);
	bpp = GetDeviceCaps(hUseDc, BITSPIXEL) * GetDeviceCaps(hUseDc, PLANES);
	w = GetDeviceCaps(hUseDc, HORZRES);
	h = GetDeviceCaps(hUseDc, VERTRES);
	if (bpp <= 0) bpp = 32;
	if (w <= 0) w = 640;
	if (h <= 0) h = 480;

	lpbmi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	lpbmi->bmiHeader.biWidth = w;
	lpbmi->bmiHeader.biHeight = -h;
	lpbmi->bmiHeader.biPlanes = 1;
	lpbmi->bmiHeader.biBitCount = (WORD)bpp;

	if (bpp == 16) {
		HBITMAP hbm = CreateCompatibleBitmap(hUseDc, 1, 1);
		lpbmi->bmiHeader.biCompression = BI_BITFIELDS;
		masks = (DWORD *)lpbmi->bmiColors;
		masks[0] = 0xF800u;
		masks[1] = 0x07E0u;
		masks[2] = 0x001Fu;
		if (hbm != NULL) {
			BYTE tmpBuf[sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD)];
			BITMAPINFO *tmp = (BITMAPINFO *)tmpBuf;
			ZeroMemory(tmpBuf, sizeof(tmpBuf));
			tmp->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
			if (GetDIBits(hUseDc, hbm, 0, 1, NULL, tmp, DIB_RGB_COLORS) &&
			    GetDIBits(hUseDc, hbm, 0, 1, NULL, tmp, DIB_RGB_COLORS)) {
				if (tmp->bmiHeader.biCompression == BI_BITFIELDS) {
					DWORD *m = (DWORD *)tmp->bmiColors;
					if (m[0] && m[1] && m[2]) {
						masks[0] = m[0];
						masks[1] = m[1];
						masks[2] = m[2];
					}
				}
			}
			DeleteObject(hbm);
		}
	} else if (bpp == 32) {
		lpbmi->bmiHeader.biCompression = BI_BITFIELDS;
		masks = (DWORD *)lpbmi->bmiColors;
		masks[0] = 0x00FF0000u;
		masks[1] = 0x0000FF00u;
		masks[2] = 0x000000FFu;
	} else {
		lpbmi->bmiHeader.biCompression = BI_RGB;
		if (bpp == 8) {
			PALETTEENTRY pe[256];
			UINT n = GetSystemPaletteEntries(hUseDc, 0, 256, pe);
			UINT i;
			for (i = 0; i < n; i++) {
				lpbmi->bmiColors[i].rgbRed = pe[i].peRed;
				lpbmi->bmiColors[i].rgbGreen = pe[i].peGreen;
				lpbmi->bmiColors[i].rgbBlue = pe[i].peBlue;
				lpbmi->bmiColors[i].rgbReserved = 0;
			}
		}
	}

	if (ownDc) {
		ReleaseDC(NULL, hUseDc);
	}
	return S_OK;
}

void
ResetBITMAPINFO(LPDDRAWI_DIRECTDRAW_GBL thisg)
{
	HDC hdc;
	if (thisg == NULL) {
		return;
	}
	hdc = DD_CreateDC(thisg->cDriverName);
	if (thisg->gpbmiSrc != NULL) {
		InitDIB(hdc, (LPBITMAPINFO)thisg->gpbmiSrc);
	}
	if (thisg->gpbmiDest != NULL) {
		InitDIB(hdc, (LPBITMAPINFO)thisg->gpbmiDest);
	}
	if (hdc != NULL) {
		DD_DoneDC(hdc);
	}
}

void
UpdateDirectDrawMode(LPDDRAWI_DIRECTDRAW_GBL thisg)
{
	HDC hdc;
	int bpp, w, h;
	BYTE bmiBuf[HEL_BMI_SIZE];
	BITMAPINFO *bmi = (BITMAPINFO *)bmiBuf;

	if (thisg == NULL) {
		return;
	}
	hdc = DD_CreateDC(thisg->cDriverName);
	if (hdc == NULL) {
		hdc = GetDC(NULL);
		if (hdc == NULL) {
			return;
		}
		InitDIB(hdc, bmi);
		bpp = GetDeviceCaps(hdc, BITSPIXEL) * GetDeviceCaps(hdc, PLANES);
		w = GetDeviceCaps(hdc, HORZRES);
		h = GetDeviceCaps(hdc, VERTRES);
		ReleaseDC(NULL, hdc);
	} else {
		InitDIB(hdc, bmi);
		bpp = GetDeviceCaps(hdc, BITSPIXEL) * GetDeviceCaps(hdc, PLANES);
		w = GetDeviceCaps(hdc, HORZRES);
		h = GetDeviceCaps(hdc, VERTRES);
		DD_DoneDC(hdc);
	}

	if (bpp <= 0) bpp = 32;
	if (w <= 0) w = 640;
	if (h <= 0) h = 480;

	thisg->vmiData.dwDisplayWidth = (DWORD)w;
	thisg->vmiData.dwDisplayHeight = (DWORD)h;
	thisg->vmiData.lDisplayPitch = ((w * ((bpp + 7) / 8)) + 3) & ~3;
	ZeroMemory(&thisg->vmiData.ddpfDisplay, sizeof(DDPIXELFORMAT));
	thisg->vmiData.ddpfDisplay.dwSize = sizeof(DDPIXELFORMAT);
	thisg->vmiData.ddpfDisplay.dwFlags = DDPF_RGB;
	thisg->vmiData.ddpfDisplay.dwRGBBitCount = (DWORD)bpp;
	if (bpp == 8) {
		thisg->vmiData.ddpfDisplay.dwFlags |= DDPF_PALETTEINDEXED8;
	} else if (bpp == 16 || bpp == 32) {
		DWORD *m = (DWORD *)bmi->bmiColors;
		thisg->vmiData.ddpfDisplay.dwRBitMask = m[0];
		thisg->vmiData.ddpfDisplay.dwGBitMask = m[1];
		thisg->vmiData.ddpfDisplay.dwBBitMask = m[2];
	} else if (bpp == 24) {
		thisg->vmiData.ddpfDisplay.dwRBitMask = 0x00FF0000u;
		thisg->vmiData.ddpfDisplay.dwGBitMask = 0x0000FF00u;
		thisg->vmiData.ddpfDisplay.dwBBitMask = 0x000000FFu;
	}

	if (thisg->gpbmiSrc != NULL) {
		CopyMemory(thisg->gpbmiSrc, bmi, HEL_BMI_SIZE);
	}
	if (thisg->gpbmiDest != NULL) {
		CopyMemory(thisg->gpbmiDest, bmi, HEL_BMI_SIZE);
	}
}

LPVOID
HELAllocateSurfaceSysMem(
	LPDDRAWI_DDRAWSURFACE_LCL lpsurf_lcl,
	DWORD nWidth,
	DWORD nHeight,
	LPDWORD lpdwSurfaceSize,
	LPLONG lpSurfPitch)
{
	LPDDPIXELFORMAT pf = HelGetSurfacePF(lpsurf_lcl);
	DWORD pitch = 0;
	DWORD totalBytes = 0;
	LPVOID mem;

	if (pf != NULL && (pf->dwFlags & DDPF_FOURCC)) {
		DWORD blk = GetDxtBlkSize(pf->dwFourCC);
		if (blk != 0) {
			DWORD bx = (nWidth + 3u) / 4u;
			DWORD by = (nHeight + 3u) / 4u;
			if (bx == 0) bx = 1;
			if (by == 0) by = 1;
			totalBytes = bx * by * blk;
			pitch = totalBytes;
		} else {
			DWORD bypp = HelGetBytesPerPixel(pf);
			if (bypp == 0) bypp = 2;
			pitch = ((nWidth * bypp) + 7u) & ~7u;
			totalBytes = pitch * nHeight;
		}
	} else {
		DWORD bpp = (pf != NULL && (pf->dwFlags & DDPF_ZBUFFER))
			? pf->dwZBufferBitDepth
			: (pf != NULL ? pf->dwRGBBitCount : 32u);
		if (bpp == 0) bpp = 32u;
		if (bpp < 8u) {
			pitch = (((nWidth * bpp + 7u) / 8u) + 7u) & ~7u;
		} else {
			pitch = ((nWidth * ((bpp + 7u) / 8u)) + 7u) & ~7u;
		}
		if (pitch == 0) pitch = 8u;
		totalBytes = pitch * (nHeight ? nHeight : 1u);
	}

	if (totalBytes == 0) {
		totalBytes = 8u;
	}
	// Allocate 8-byte-aligned zeroed system memory via DirectDraw's allocator.
	mem = MemAlloc(totalBytes);
	if (mem == NULL) {
		return NULL;
	}
	if (lpdwSurfaceSize != NULL) {
		*lpdwSurfaceSize = totalBytes;
	}
	if (lpSurfPitch != NULL) {
		*lpSurfPitch = (LONG)pitch;
	}
	return mem;
}

void
HELFreeSurfaceSysMem(LPDDRAWI_DDRAWSURFACE_LCL lpsurf_lcl)
{
	LPDDRAWI_DDRAWSURFACE_GBL gbl;
	if (lpsurf_lcl == NULL || lpsurf_lcl->lpGbl == NULL) {
		return;
	}
	gbl = lpsurf_lcl->lpGbl;
	if (gbl->fpVidMem != 0 &&
	    !(gbl->dwGlobalFlags & (DDRAWISURFGBL_MEMFREE | DDRAWISURFGBL_ISCLIENTMEM | DDRAWISURFGBL_DDHELDONTFREE))) {
		MemFree((LPVOID)gbl->fpVidMem);
	}
	gbl->fpVidMem = 0;
	gbl->dwGlobalFlags |= DDRAWISURFGBL_MEMFREE;
}

// Software blitting primitives (8 / 16 / 24 / 32 bpp).

static void
HelFillRect(LPBYTE dstBase, LONG dstPitch, DWORD bypp, const RECTL *rc, DWORD color)
{
	LONG y, x;
	LONG w = rc->right - rc->left;
	LONG h = rc->bottom - rc->top;
	if (w <= 0 || h <= 0) {
		return;
	}
	for (y = rc->top; y < rc->bottom; y++) {
		LPBYTE row = dstBase + y * dstPitch + rc->left * (LONG)bypp;
		switch (bypp) {
		case 1:
			memset(row, (BYTE)color, (size_t)w);
			break;
		case 2: {
			WORD *p = (WORD *)row;
			WORD c16 = (WORD)color;
			for (x = 0; x < w; x++) p[x] = c16;
			break;
		}
		case 3: {
			BYTE b0 = (BYTE)(color & 0xFFu);
			BYTE b1 = (BYTE)((color >> 8) & 0xFFu);
			BYTE b2 = (BYTE)((color >> 16) & 0xFFu);
			for (x = 0; x < w; x++) {
				row[0] = b0;
				row[1] = b1;
				row[2] = b2;
				row += 3;
			}
			break;
		}
		case 4: {
			DWORD *p = (DWORD *)row;
			for (x = 0; x < w; x++) p[x] = color;
			break;
		}
		default:
			break;
		}
	}
}

static __inline DWORD
HelReadPixel(const BYTE *p, DWORD bypp)
{
	switch (bypp) {
	case 1: return p[0];
	case 2: return *(const WORD *)p;
	case 3: return (DWORD)p[0] | ((DWORD)p[1] << 8) | ((DWORD)p[2] << 16);
	default: return *(const DWORD *)p;
	}
}

static __inline void
HelWritePixel(BYTE *p, DWORD bypp, DWORD px)
{
	switch (bypp) {
	case 1: p[0] = (BYTE)px; break;
	case 2: *(WORD *)p = (WORD)px; break;
	case 3:
		p[0] = (BYTE)(px & 0xFFu);
		p[1] = (BYTE)((px >> 8) & 0xFFu);
		p[2] = (BYTE)((px >> 16) & 0xFFu);
		break;
	default: *(DWORD *)p = px; break;
	}
}

static void
HelCopyBltSameBpp(
	LPBYTE dstBase, LONG dstPitch, const RECTL *rDst,
	const BYTE *srcBase, LONG srcPitch, const RECTL *rSrc,
	DWORD bypp,
	BOOL srcKey, DWORD srcKeyLow, DWORD srcKeyHigh,
	BOOL dstKey, DWORD dstKeyLow, DWORD dstKeyHigh,
	BOOL mirrorX, BOOL mirrorY)
{
	LONG dstW = rDst->right - rDst->left;
	LONG dstH = rDst->bottom - rDst->top;
	LONG srcW = rSrc->right - rSrc->left;
	LONG srcH = rSrc->bottom - rSrc->top;
	BOOL stretch = (dstW != srcW || dstH != srcH);
	BOOL sameSurf = (dstBase == srcBase);
	LONG dy, dx;

	if (dstW <= 0 || dstH <= 0 || srcW <= 0 || srcH <= 0) {
		return;
	}

	// Fast unstretched, unmirrored, unkeyed copy.
	if (!stretch && !srcKey && !dstKey && !mirrorX && !mirrorY) {
		size_t rowBytes = (size_t)dstW * (size_t)bypp;
		if (sameSurf && rDst->top > rSrc->top) {
			for (dy = dstH - 1; dy >= 0; dy--) {
				LPBYTE d = dstBase + (rDst->top + dy) * dstPitch + rDst->left * (LONG)bypp;
				const BYTE *s = srcBase + (rSrc->top + dy) * srcPitch + rSrc->left * (LONG)bypp;
				memmove(d, s, rowBytes);
			}
		} else {
			for (dy = 0; dy < dstH; dy++) {
				LPBYTE d = dstBase + (rDst->top + dy) * dstPitch + rDst->left * (LONG)bypp;
				const BYTE *s = srcBase + (rSrc->top + dy) * srcPitch + rSrc->left * (LONG)bypp;
				if (sameSurf) {
					memmove(d, s, rowBytes);
				} else {
					memcpy(d, s, rowBytes);
				}
			}
		}
		return;
	}

	// General path: stretch, mirror, colorkey (safe against self-overlap by direction or temp copy).
	{
		LPBYTE tmpBuf = NULL;
		const BYTE *effSrcBase = srcBase;
		LONG effSrcPitch = srcPitch;
		RECTL effRSrc = *rSrc;

		if (sameSurf) {
			LONG rowB = srcW * (LONG)bypp;
			tmpBuf = (LPBYTE)MemAlloc((size_t)rowB * (size_t)srcH);
			if (tmpBuf != NULL) {
				LONG y;
				for (y = 0; y < srcH; y++) {
					memcpy(tmpBuf + y * rowB,
					       srcBase + (rSrc->top + y) * srcPitch + rSrc->left * (LONG)bypp,
					       (size_t)rowB);
				}
				effSrcBase = tmpBuf;
				effSrcPitch = rowB;
				effRSrc.left = 0;
				effRSrc.top = 0;
				effRSrc.right = srcW;
				effRSrc.bottom = srcH;
			}
		}

		for (dy = 0; dy < dstH; dy++) {
			LONG syOff = stretch ? (LONG)(((LONGLONG)dy * srcH) / dstH) : dy;
			LONG sy = mirrorY ? (effRSrc.bottom - 1 - syOff) : (effRSrc.top + syOff);
			LPBYTE dRow = dstBase + (rDst->top + dy) * dstPitch + rDst->left * (LONG)bypp;
			const BYTE *sRow = effSrcBase + sy * effSrcPitch;

			for (dx = 0; dx < dstW; dx++) {
				LONG sxOff = stretch ? (LONG)(((LONGLONG)dx * srcW) / dstW) : dx;
				LONG sx = mirrorX ? (effRSrc.right - 1 - sxOff) : (effRSrc.left + sxOff);
				DWORD spx = HelReadPixel(sRow + sx * (LONG)bypp, bypp);
				LPBYTE dPx = dRow + dx * (LONG)bypp;

				if (srcKey && spx >= srcKeyLow && spx <= srcKeyHigh) {
					continue;
				}
				if (dstKey) {
					DWORD dCur = HelReadPixel(dPx, bypp);
					if (dCur < dstKeyLow || dCur > dstKeyHigh) {
						continue;
					}
				}
				HelWritePixel(dPx, bypp, spx);
			}
		}

		if (tmpBuf != NULL) {
			MemFree(tmpBuf);
		}
	}
}

static void
HelFillBmiForSurface(BITMAPINFO *bmi, LPDDRAWI_DDRAWSURFACE_LCL surf_lcl)
{
	LPDDPIXELFORMAT pf = HelGetSurfacePF(surf_lcl);
	LPDDRAWI_DDRAWSURFACE_GBL gbl = surf_lcl->lpGbl;
	DWORD bypp = HelGetBytesPerPixel(pf);
	DWORD widthPixels = (bypp > 0) ? ((DWORD)gbl->lPitch / bypp) : (DWORD)gbl->wWidth;

	ZeroMemory(bmi, HEL_BMI_SIZE);
	bmi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmi->bmiHeader.biWidth = (LONG)widthPixels;
	bmi->bmiHeader.biHeight = -(LONG)gbl->wHeight;
	bmi->bmiHeader.biPlanes = 1;
	bmi->bmiHeader.biBitCount = (WORD)(pf ? pf->dwRGBBitCount : 32);
	if (bmi->bmiHeader.biBitCount == 16 || bmi->bmiHeader.biBitCount == 32) {
		DWORD *m = (DWORD *)bmi->bmiColors;
		bmi->bmiHeader.biCompression = BI_BITFIELDS;
		m[0] = pf->dwRBitMask;
		m[1] = pf->dwGBitMask;
		m[2] = pf->dwBBitMask;
	} else {
		bmi->bmiHeader.biCompression = BI_RGB;
		if (bmi->bmiHeader.biBitCount == 8 && surf_lcl->lpDDPalette != NULL &&
		    surf_lcl->lpDDPalette->lpLcl != NULL &&
		    surf_lcl->lpDDPalette->lpLcl->lpGbl != NULL &&
		    surf_lcl->lpDDPalette->lpLcl->lpGbl->lpColorTable != NULL) {
			LPPALETTEENTRY ct = surf_lcl->lpDDPalette->lpLcl->lpGbl->lpColorTable;
			int i;
			for (i = 0; i < 256; i++) {
				bmi->bmiColors[i].rgbRed = ct[i].peRed;
				bmi->bmiColors[i].rgbGreen = ct[i].peGreen;
				bmi->bmiColors[i].rgbBlue = ct[i].peBlue;
			}
		}
	}
}

// HEL DirectDraw / Surface / Palette / ExecuteBuffer callbacks.

static DWORD DDAPI
HelDestroyDriver(LPDDHAL_DESTROYDRIVERDATA pddd)
{
	LPDDRAWI_DIRECTDRAW_GBL pdrv = pddd->lpDD;
	if (pdrv != NULL) {
		if (pdrv->gpbmiSrc != NULL) {
			MemFree(pdrv->gpbmiSrc);
			pdrv->gpbmiSrc = NULL;
		}
		if (pdrv->gpbmiDest != NULL) {
			MemFree(pdrv->gpbmiDest);
			pdrv->gpbmiDest = NULL;
		}
	}
	pddd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelCanCreateSurface(LPDDHAL_CANCREATESURFACEDATA pccsd)
{
	pccsd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelCreateSurface(LPDDHAL_CREATESURFACEDATA pcsd)
{
	DWORD i;
	for (i = 0; i < pcsd->dwSCnt; i++) {
		LPDDRAWI_DDRAWSURFACE_LCL lcl = pcsd->lplpSList[i];
		LPDDRAWI_DDRAWSURFACE_GBL gbl = lcl->lpGbl;

		// Primary surface in HEL-only mode (no HAL): represents the GDI screen.
		if ((lcl->ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) &&
		    !(lcl->ddsCaps.dwCaps & DDSCAPS_SYSTEMMEMORY)) {
			gbl->fpVidMem = 0;
			gbl->lPitch = pcsd->lpDD->vmiData.lDisplayPitch;
			continue;
		}

		// Client-supplied memory or already allocated.
		if ((gbl->dwGlobalFlags & (DDRAWISURFGBL_ISCLIENTMEM | DDRAWISURFGBL_DDHELDONTFREE)) ||
		    gbl->fpVidMem != 0) {
			continue;
		}

		{
			DWORD surfSize = 0;
			LONG pitch = 0;
			LPVOID mem = HELAllocateSurfaceSysMem(lcl, gbl->wWidth, gbl->wHeight, &surfSize, &pitch);
			if (mem == NULL) {
				DWORD j;
				for (j = 0; j < i; j++) {
					HELFreeSurfaceSysMem(pcsd->lplpSList[j]);
				}
				pcsd->ddRVal = DDERR_OUTOFMEMORY;
				return DDHAL_DRIVER_HANDLED;
			}
			gbl->fpVidMem = (FLATPTR)mem;
			gbl->lPitch = pitch;
			gbl->dwGlobalFlags &= ~DDRAWISURFGBL_MEMFREE;
		}
	}

	pcsd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelDestroySurface(LPDDHAL_DESTROYSURFACEDATA pdsd)
{
	LPDDRAWI_DDRAWSURFACE_LCL lcl = pdsd->lpDDSurface;
	if (lcl != NULL && lcl->lpGbl != NULL && (lcl->ddsCaps.dwCaps & DDSCAPS_SYSTEMMEMORY)) {
		HELFreeSurfaceSysMem(lcl);
	}
	pdsd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelLock(LPDDHAL_LOCKDATA pld)
{
	LPDDRAWI_DDRAWSURFACE_LCL lcl = pld->lpDDSurface;
	LPDDRAWI_DDRAWSURFACE_GBL gbl = lcl->lpGbl;
	LPBYTE base = (LPBYTE)gbl->fpVidMem;
	DWORD bypp = HelGetBytesPerPixel(HelGetSurfacePF(lcl));

	if (base == NULL) {
		pld->ddRVal = DDERR_SURFACELOST;
		return DDHAL_DRIVER_HANDLED;
	}
	if (pld->bHasRect && bypp != 0) {
		base += pld->rArea.top * gbl->lPitch + pld->rArea.left * (LONG)bypp;
	}
	pld->lpSurfData = base;
	pld->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelUnlock(LPDDHAL_UNLOCKDATA pud)
{
	pud->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelBlt(LPDDHAL_BLTDATA pbd)
{
	LPDDRAWI_DDRAWSURFACE_LCL dstLcl = pbd->lpDDDestSurface;
	LPDDRAWI_DDRAWSURFACE_LCL srcLcl = pbd->lpDDSrcSurface;
	LPDDPIXELFORMAT dstPf = HelGetSurfacePF(dstLcl);
	DWORD dstBypp = HelGetBytesPerPixel(dstPf);
	LPBYTE dstPtr = HelGetSurfacePtr(dstLcl);
	DWORD flags = pbd->dwFlags;

	// Emulated GDI primary fallback (when running on framebuf without a DirectDraw HAL).
	if (dstPtr == NULL && (dstLcl->ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE)) {
		HDC hdc = GetDC(NULL);
		if (hdc == NULL) {
			pbd->ddRVal = DDERR_GENERIC;
			return DDHAL_DRIVER_HANDLED;
		}
		if (flags & DDBLT_COLORFILL) {
			RECT rc = { pbd->rDest.left, pbd->rDest.top, pbd->rDest.right, pbd->rDest.bottom };
			DWORD c = pbd->bltFX.dwFillColor;
			COLORREF cr = RGB((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF);
			HBRUSH hbr = CreateSolidBrush(cr);
			FillRect(hdc, &rc, hbr);
			DeleteObject(hbr);
			ReleaseDC(NULL, hdc);
			pbd->ddRVal = DD_OK;
			return DDHAL_DRIVER_HANDLED;
		}
		if (srcLcl != NULL) {
			LPBYTE srcPtr = HelGetSurfacePtr(srcLcl);
			if (srcPtr != NULL) {
				BYTE bmiBuf[HEL_BMI_SIZE];
				BITMAPINFO *bmi = (BITMAPINFO *)bmiBuf;
				HelFillBmiForSurface(bmi, srcLcl);
				StretchDIBits(
					hdc,
					pbd->rDest.left, pbd->rDest.top,
					pbd->rDest.right - pbd->rDest.left,
					pbd->rDest.bottom - pbd->rDest.top,
					pbd->rSrc.left,
					(int)srcLcl->lpGbl->wHeight - pbd->rSrc.bottom,
					pbd->rSrc.right - pbd->rSrc.left,
					pbd->rSrc.bottom - pbd->rSrc.top,
					srcPtr, bmi, DIB_RGB_COLORS, SRCCOPY);
				ReleaseDC(NULL, hdc);
				pbd->ddRVal = DD_OK;
				return DDHAL_DRIVER_HANDLED;
			}
		}
		ReleaseDC(NULL, hdc);
		pbd->ddRVal = DDERR_UNSUPPORTED;
		return DDHAL_DRIVER_HANDLED;
	}

	if (dstPtr == NULL || dstBypp == 0) {
		pbd->ddRVal = DDERR_UNSUPPORTED;
		return DDHAL_DRIVER_HANDLED;
	}

	if (flags & DDBLT_COLORFILL) {
		HelFillRect(dstPtr, dstLcl->lpGbl->lPitch, dstBypp, &pbd->rDest, pbd->bltFX.dwFillColor);
		pbd->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	if (flags & DDBLT_ROP) {
		DWORD rop = pbd->bltFX.dwROP & 0x00FF0000u;
		if (rop == (BLACKNESS & 0x00FF0000u)) {
			HelFillRect(dstPtr, dstLcl->lpGbl->lPitch, dstBypp, &pbd->rDest, 0);
			pbd->ddRVal = DD_OK;
			return DDHAL_DRIVER_HANDLED;
		}
		if (rop == (WHITENESS & 0x00FF0000u)) {
			HelFillRect(dstPtr, dstLcl->lpGbl->lPitch, dstBypp, &pbd->rDest, 0xFFFFFFFFu);
			pbd->ddRVal = DD_OK;
			return DDHAL_DRIVER_HANDLED;
		}
		if (rop != (SRCCOPY & 0x00FF0000u)) {
			pbd->ddRVal = DDERR_NORASTEROPHW;
			return DDHAL_DRIVER_HANDLED;
		}
	}

	if (srcLcl != NULL) {
		LPBYTE srcPtr = HelGetSurfacePtr(srcLcl);
		LPDDPIXELFORMAT srcPf = HelGetSurfacePF(srcLcl);
		DWORD srcBypp = HelGetBytesPerPixel(srcPf);
		BOOL srcKey = FALSE;
		DWORD srcKeyLow = 0, srcKeyHigh = 0;
		BOOL dstKey = FALSE;
		DWORD dstKeyLow = 0, dstKeyHigh = 0;
		BOOL mirrorX = FALSE, mirrorY = FALSE;

		if (srcPtr == NULL || srcBypp == 0) {
			pbd->ddRVal = DDERR_UNSUPPORTED;
			return DDHAL_DRIVER_HANDLED;
		}
		if (flags & DDBLT_KEYSRCOVERRIDE) {
			srcKey = TRUE;
			srcKeyLow = pbd->bltFX.ddckSrcColorkey.dwColorSpaceLowValue;
			srcKeyHigh = pbd->bltFX.ddckSrcColorkey.dwColorSpaceHighValue;
		} else if ((flags & DDBLT_KEYSRC) && (srcLcl->dwFlags & DDRAWISURF_HASCKEYSRCBLT)) {
			srcKey = TRUE;
			srcKeyLow = srcLcl->ddckCKSrcBlt.dwColorSpaceLowValue;
			srcKeyHigh = srcLcl->ddckCKSrcBlt.dwColorSpaceHighValue;
		}
		if (flags & DDBLT_KEYDESTOVERRIDE) {
			dstKey = TRUE;
			dstKeyLow = pbd->bltFX.ddckDestColorkey.dwColorSpaceLowValue;
			dstKeyHigh = pbd->bltFX.ddckDestColorkey.dwColorSpaceHighValue;
		} else if ((flags & DDBLT_KEYDEST) && (dstLcl->dwFlags & DDRAWISURF_HASCKEYDESTBLT)) {
			dstKey = TRUE;
			dstKeyLow = dstLcl->ddckCKDestBlt.dwColorSpaceLowValue;
			dstKeyHigh = dstLcl->ddckCKDestBlt.dwColorSpaceHighValue;
		}
		if (flags & DDBLT_DDFX) {
			mirrorX = (pbd->bltFX.dwDDFX & DDBLTFX_MIRRORLEFTRIGHT) != 0;
			mirrorY = (pbd->bltFX.dwDDFX & DDBLTFX_MIRRORUPDOWN) != 0;
		}

		if (srcBypp == dstBypp && doPixelFormatsMatch(srcPf, dstPf)) {
			HelCopyBltSameBpp(
				dstPtr, dstLcl->lpGbl->lPitch, &pbd->rDest,
				srcPtr, srcLcl->lpGbl->lPitch, &pbd->rSrc,
				dstBypp,
				srcKey, srcKeyLow, srcKeyHigh,
				dstKey, dstKeyLow, dstKeyHigh,
				mirrorX, mirrorY);
			pbd->ddRVal = DD_OK;
			return DDHAL_DRIVER_HANDLED;
		}
	}

	pbd->ddRVal = DDERR_UNSUPPORTED;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelFlip(LPDDHAL_FLIPDATA pfd)
{
	// Software flip: copy backbuffer to frontbuffer.
	DDHAL_BLTDATA bd;
	ZeroMemory(&bd, sizeof(bd));
	bd.lpDD = pfd->lpDD;
	bd.lpDDDestSurface = pfd->lpSurfCurr;
	bd.lpDDSrcSurface = pfd->lpSurfTarg;
	bd.rDest.left = 0;
	bd.rDest.top = 0;
	bd.rDest.right = pfd->lpSurfCurr->lpGbl->wWidth;
	bd.rDest.bottom = pfd->lpSurfCurr->lpGbl->wHeight;
	bd.rSrc = bd.rDest;
	bd.dwFlags = DDBLT_WAIT;
	HelBlt(&bd);
	pfd->ddRVal = bd.ddRVal;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelSetColorKey(LPDDHAL_SETCOLORKEYDATA psckd)
{
	psckd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelAddAttachedSurface(LPDDHAL_ADDATTACHEDSURFACEDATA paasd)
{
	paasd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelGetBltStatus(LPDDHAL_GETBLTSTATUSDATA pgbsd)
{
	pgbsd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelGetFlipStatus(LPDDHAL_GETFLIPSTATUSDATA pgfsd)
{
	pgfsd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelSetPalette(LPDDHAL_SETPALETTEDATA pspd)
{
	pspd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelCreatePalette(LPDDHAL_CREATEPALETTEDATA pcpd)
{
	pcpd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelDestroyPalette(LPDDHAL_DESTROYPALETTEDATA pdpd)
{
	pdpd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelSetEntries(LPDDHAL_SETENTRIESDATA psed)
{
	psed->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelWaitForVerticalBlank(LPDDHAL_WAITFORVERTICALBLANKDATA pwfvbd)
{
	if (pwfvbd->dwFlags == DDWAITVB_I_TESTVB) {
		pwfvbd->bIsInVB = FALSE;
	}
	pwfvbd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelGetScanLine(LPDDHAL_GETSCANLINEDATA pgsld)
{
	pgsld->dwScanLine = 0;
	pgsld->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelSetMode(LPDDHAL_SETMODEDATA psmd)
{
	psmd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelCanCreateExecuteBuffer(LPDDHAL_CANCREATESURFACEDATA pccsd)
{
	pccsd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelCreateExecuteBuffer(LPDDHAL_CREATESURFACEDATA pcsd)
{
	DWORD i;
	for (i = 0; i < pcsd->dwSCnt; i++) {
		LPDDRAWI_DDRAWSURFACE_LCL lcl = pcsd->lplpSList[i];
		LPDDRAWI_DDRAWSURFACE_GBL gbl = lcl->lpGbl;
		DWORD sz = gbl->dwLinearSize ? gbl->dwLinearSize : 4096u;
		LPVOID mem = MemAlloc(sz);
		if (mem == NULL) {
			pcsd->ddRVal = DDERR_OUTOFMEMORY;
			return DDHAL_DRIVER_HANDLED;
		}
		gbl->fpVidMem = (FLATPTR)mem;
		gbl->dwGlobalFlags &= ~DDRAWISURFGBL_MEMFREE;
	}
	pcsd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelDestroyExecuteBuffer(LPDDHAL_DESTROYSURFACEDATA pdsd)
{
	LPDDRAWI_DDRAWSURFACE_LCL lcl = pdsd->lpDDSurface;
	if (lcl != NULL && lcl->lpGbl != NULL && lcl->lpGbl->fpVidMem != 0) {
		MemFree((LPVOID)lcl->lpGbl->fpVidMem);
		lcl->lpGbl->fpVidMem = 0;
		lcl->lpGbl->dwGlobalFlags |= DDRAWISURFGBL_MEMFREE;
	}
	pdsd->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelLockExecuteBuffer(LPDDHAL_LOCKDATA pld)
{
	pld->lpSurfData = (LPVOID)pld->lpDDSurface->lpGbl->fpVidMem;
	pld->ddRVal = pld->lpSurfData ? DD_OK : DDERR_SURFACELOST;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD DDAPI
HelUnlockExecuteBuffer(LPDDHAL_UNLOCKDATA pud)
{
	pud->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

BOOL
HELInit(LPDDRAWI_DIRECTDRAW_GBL pdrv, BOOL helonly)
{
	DWORD bltCaps = DDCAPS_BLT | DDCAPS_BLTCOLORFILL | DDCAPS_BLTSTRETCH | DDCAPS_COLORKEY;
	DWORD ckeyCaps = DDCKEYCAPS_SRCBLT | DDCKEYCAPS_SRCBLTCLRSPACE |
	                 DDCKEYCAPS_DESTBLT | DDCKEYCAPS_DESTBLTCLRSPACE;
	DWORD fxCaps = DDFXCAPS_BLTSTRETCHX | DDFXCAPS_BLTSTRETCHY |
	               DDFXCAPS_BLTSHRINKX | DDFXCAPS_BLTSHRINKY |
	               DDFXCAPS_BLTMIRRORLEFTRIGHT | DDFXCAPS_BLTMIRRORUPDOWN;

	(void)helonly;

	if (pdrv == NULL || pdrv->lpDDCBtmp == NULL) {
		return FALSE;
	}

	if (pdrv->gpbmiSrc == NULL) {
		pdrv->gpbmiSrc = MemAlloc(HEL_BMI_SIZE);
	}
	if (pdrv->gpbmiDest == NULL) {
		pdrv->gpbmiDest = MemAlloc(HEL_BMI_SIZE);
	}
	ResetBITMAPINFO(pdrv);

	// Populate HEL caps.
	ZeroMemory(&pdrv->ddHELCaps, sizeof(pdrv->ddHELCaps));
	pdrv->ddHELCaps.dwSize = sizeof(pdrv->ddHELCaps);
	pdrv->ddHELCaps.dwCaps = bltCaps | DDCAPS_PALETTE | DDCAPS_GDI;
	pdrv->ddHELCaps.dwCaps2 = 0;
	pdrv->ddHELCaps.dwCKeyCaps = ckeyCaps;
	pdrv->ddHELCaps.dwFXCaps = fxCaps;
	pdrv->ddHELCaps.dwSVBCaps = bltCaps;
	pdrv->ddHELCaps.dwSVBCKeyCaps = ckeyCaps;
	pdrv->ddHELCaps.dwSVBFXCaps = fxCaps;
	pdrv->ddHELCaps.dwVSBCaps = bltCaps;
	pdrv->ddHELCaps.dwVSBCKeyCaps = ckeyCaps;
	pdrv->ddHELCaps.dwVSBFXCaps = fxCaps;
	pdrv->ddHELCaps.dwSSBCaps = bltCaps;
	pdrv->ddHELCaps.dwSSBCKeyCaps = ckeyCaps;
	pdrv->ddHELCaps.dwSSBFXCaps = fxCaps;

	HelSetRopBit(pdrv->ddHELCaps.dwRops, SRCCOPY);
	HelSetRopBit(pdrv->ddHELCaps.dwRops, BLACKNESS);
	HelSetRopBit(pdrv->ddHELCaps.dwRops, WHITENESS);
	CopyMemory(pdrv->ddHELCaps.dwSVBRops, pdrv->ddHELCaps.dwRops, sizeof(pdrv->ddHELCaps.dwRops));
	CopyMemory(pdrv->ddHELCaps.dwVSBRops, pdrv->ddHELCaps.dwRops, sizeof(pdrv->ddHELCaps.dwRops));
	CopyMemory(pdrv->ddHELCaps.dwSSBRops, pdrv->ddHELCaps.dwRops, sizeof(pdrv->ddHELCaps.dwRops));

	pdrv->ddHELCaps.ddsCaps.dwCaps =
		DDSCAPS_OFFSCREENPLAIN |
		DDSCAPS_PRIMARYSURFACE |
		DDSCAPS_SYSTEMMEMORY |
		DDSCAPS_FLIP |
		DDSCAPS_COMPLEX |
		DDSCAPS_BACKBUFFER |
		DDSCAPS_PALETTE |
		DDSCAPS_TEXTURE |
		DDSCAPS_ZBUFFER |
		DDSCAPS_3DDEVICE;

	if (pdrv->lpddHELMoreCaps != NULL) {
		ZeroMemory(pdrv->lpddHELMoreCaps, sizeof(*pdrv->lpddHELMoreCaps));
		pdrv->lpddHELMoreCaps->dwSize = sizeof(*pdrv->lpddHELMoreCaps);
	}
	if (pdrv->lpddNLVHELCaps != NULL) {
		ZeroMemory(pdrv->lpddNLVHELCaps, sizeof(*pdrv->lpddNLVHELCaps));
		pdrv->lpddNLVHELCaps->dwSize = sizeof(*pdrv->lpddNLVHELCaps);
	}

	// HEL DirectDraw callbacks.
	ZeroMemory(&pdrv->lpDDCBtmp->HELDD, sizeof(pdrv->lpDDCBtmp->HELDD));
	pdrv->lpDDCBtmp->HELDD.dwSize = sizeof(DDHAL_DDCALLBACKS);
	pdrv->lpDDCBtmp->HELDD.dwFlags =
		DDHAL_CB32_DESTROYDRIVER |
		DDHAL_CB32_CREATESURFACE |
		DDHAL_CB32_CANCREATESURFACE |
		DDHAL_CB32_CREATEPALETTE |
		DDHAL_CB32_WAITFORVERTICALBLANK |
		DDHAL_CB32_GETSCANLINE |
		DDHAL_CB32_SETMODE;
	pdrv->lpDDCBtmp->HELDD.DestroyDriver = HelDestroyDriver;
	pdrv->lpDDCBtmp->HELDD.CreateSurface = HelCreateSurface;
	pdrv->lpDDCBtmp->HELDD.CanCreateSurface = HelCanCreateSurface;
	pdrv->lpDDCBtmp->HELDD.CreatePalette = HelCreatePalette;
	pdrv->lpDDCBtmp->HELDD.WaitForVerticalBlank = HelWaitForVerticalBlank;
	pdrv->lpDDCBtmp->HELDD.GetScanLine = HelGetScanLine;
	pdrv->lpDDCBtmp->HELDD.SetMode = HelSetMode;

	// HEL Surface callbacks.
	ZeroMemory(&pdrv->lpDDCBtmp->HELDDSurface, sizeof(pdrv->lpDDCBtmp->HELDDSurface));
	pdrv->lpDDCBtmp->HELDDSurface.dwSize = sizeof(DDHAL_DDSURFACECALLBACKS);
	pdrv->lpDDCBtmp->HELDDSurface.dwFlags =
		DDHAL_SURFCB32_DESTROYSURFACE |
		DDHAL_SURFCB32_FLIP |
		DDHAL_SURFCB32_LOCK |
		DDHAL_SURFCB32_UNLOCK |
		DDHAL_SURFCB32_BLT |
		DDHAL_SURFCB32_SETCOLORKEY |
		DDHAL_SURFCB32_ADDATTACHEDSURFACE |
		DDHAL_SURFCB32_GETBLTSTATUS |
		DDHAL_SURFCB32_GETFLIPSTATUS |
		DDHAL_SURFCB32_SETPALETTE;
	pdrv->lpDDCBtmp->HELDDSurface.DestroySurface = HelDestroySurface;
	pdrv->lpDDCBtmp->HELDDSurface.Flip = HelFlip;
	pdrv->lpDDCBtmp->HELDDSurface.Lock = HelLock;
	pdrv->lpDDCBtmp->HELDDSurface.Unlock = HelUnlock;
	pdrv->lpDDCBtmp->HELDDSurface.Blt = HelBlt;
	pdrv->lpDDCBtmp->HELDDSurface.SetColorKey = HelSetColorKey;
	pdrv->lpDDCBtmp->HELDDSurface.AddAttachedSurface = HelAddAttachedSurface;
	pdrv->lpDDCBtmp->HELDDSurface.GetBltStatus = HelGetBltStatus;
	pdrv->lpDDCBtmp->HELDDSurface.GetFlipStatus = HelGetFlipStatus;
	pdrv->lpDDCBtmp->HELDDSurface.SetPalette = HelSetPalette;

	// HEL Palette callbacks.
	ZeroMemory(&pdrv->lpDDCBtmp->HELDDPalette, sizeof(pdrv->lpDDCBtmp->HELDDPalette));
	pdrv->lpDDCBtmp->HELDDPalette.dwSize = sizeof(DDHAL_DDPALETTECALLBACKS);
	pdrv->lpDDCBtmp->HELDDPalette.dwFlags =
		DDHAL_PALCB32_DESTROYPALETTE |
		DDHAL_PALCB32_SETENTRIES;
	pdrv->lpDDCBtmp->HELDDPalette.DestroyPalette = HelDestroyPalette;
	pdrv->lpDDCBtmp->HELDDPalette.SetEntries = HelSetEntries;

	// HEL ExecuteBuffer callbacks.
	ZeroMemory(&pdrv->lpDDCBtmp->HELDDExeBuf, sizeof(pdrv->lpDDCBtmp->HELDDExeBuf));
	pdrv->lpDDCBtmp->HELDDExeBuf.dwSize = sizeof(DDHAL_DDEXEBUFCALLBACKS);
	pdrv->lpDDCBtmp->HELDDExeBuf.dwFlags =
		DDHAL_EXEBUFCB32_CANCREATEEXEBUF |
		DDHAL_EXEBUFCB32_CREATEEXEBUF |
		DDHAL_EXEBUFCB32_DESTROYEXEBUF |
		DDHAL_EXEBUFCB32_LOCKEXEBUF |
		DDHAL_EXEBUFCB32_UNLOCKEXEBUF;
	pdrv->lpDDCBtmp->HELDDExeBuf.CanCreateExecuteBuffer = HelCanCreateExecuteBuffer;
	pdrv->lpDDCBtmp->HELDDExeBuf.CreateExecuteBuffer = HelCreateExecuteBuffer;
	pdrv->lpDDCBtmp->HELDDExeBuf.DestroyExecuteBuffer = HelDestroyExecuteBuffer;
	pdrv->lpDDCBtmp->HELDDExeBuf.LockExecuteBuffer = HelLockExecuteBuffer;
	pdrv->lpDDCBtmp->HELDDExeBuf.UnlockExecuteBuffer = HelUnlockExecuteBuffer;

	return TRUE;
}
