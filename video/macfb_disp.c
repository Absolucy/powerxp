/*
 * Shadow-buffered 32bpp GDI display driver (framebuf.dll) for Mac99 PowerPC XP SP1.
 *
 * Uni-North / Mac99 maps PCI VRAM on a big-endian 64-bit bus while Windows runs
 * PowerPC in MSR_LE=1 (address-munged little-endian). A direct 32-bit stw to VRAM
 * emits big-endian XRGB8888 bytes but lands at (addr ^ 4), swapping every adjacent
 * pixel pair (x <-> x^1). Rendering into a cached native-LE shadow bitmap and
 * flushing dirty rects to VRAM with pre-XORed (addr ^ 4) stores gives pixel-exact
 * output on QEMU Mac99, iMac G3, and PowerMac G4 Sawtooth.
 */

#include <stddef.h>
#include <stdarg.h>
#include <string.h>
#include <windef.h>
#include <wingdi.h>
#include <winddi.h>
#include <devioctl.h>
#include <ntddvdeo.h>

#define MACFB_ALLOC_TAG 'bfCM'
#define MACFB_DLL_NAME  L"framebuf"

#define MACFB_HOOKS ( \
	HOOK_BITBLT | \
	HOOK_STRETCHBLT | \
	HOOK_PLGBLT | \
	HOOK_TEXTOUT | \
	HOOK_PAINT | \
	HOOK_STROKEPATH | \
	HOOK_FILLPATH | \
	HOOK_STROKEANDFILLPATH | \
	HOOK_LINETO | \
	HOOK_COPYBITS | \
	HOOK_SYNCHRONIZE | \
	HOOK_STRETCHBLTROP | \
	HOOK_TRANSPARENTBLT | \
	HOOK_ALPHABLEND | \
	HOOK_GRADIENTFILL \
	)

typedef struct _MACFB_PDEV {
	HANDLE   hDriver;
	HDEV     hdevEng;
	HSURF    hsurfEng;
	HSURF    hsurfShadow;
	SURFOBJ *psoShadow;
	PBYTE    pvShadow;
	PBYTE    pvVram;
	ULONG    cbVram;
	HPALETTE hpalDefault;

	ULONG    ulMode;
	ULONG    cxScreen;
	ULONG    cyScreen;
	LONG     lDelta;
	FLONG    flRed;
	FLONG    flGreen;
	FLONG    flBlue;
	BOOL     bBusLittleEndian;
} MACFB_PDEV, *PMACFB_PDEV;

typedef struct _CLIP_ENUM_RECTS {
	ULONG c;
	RECTL arcl[16];
} CLIP_ENUM_RECTS;

static BOOL
MacfbBusIsLittleEndian(VOID)
{
	ULONG ibat3l = 0;
	__asm__ __volatile__("mfspr %0, 535" : "=r"(ibat3l));
	return (ibat3l & 1u) == 0;
}

static BOOL
MacfbClampRect(
	PMACFB_PDEV ppdev,
	const RECTL *in,
	RECTL *out
	)
{
	LONG l, t, r, b;

	if (in == NULL) {
		return FALSE;
	}
	l = in->left;
	t = in->top;
	r = in->right;
	b = in->bottom;
	if (l > r) { LONG tmp = l; l = r; r = tmp; }
	if (t > b) { LONG tmp = t; t = b; b = tmp; }
	if (l < 0) l = 0;
	if (t < 0) t = 0;
	if (r > (LONG)ppdev->cxScreen) r = (LONG)ppdev->cxScreen;
	if (b > (LONG)ppdev->cyScreen) b = (LONG)ppdev->cyScreen;
	out->left = l;
	out->top = t;
	out->right = r;
	out->bottom = b;
	return (l < r && t < b);
}

static BOOL
MacfbIntersectRect(
	const RECTL *a,
	const RECTL *b,
	RECTL *out
	)
{
	out->left = (a->left > b->left) ? a->left : b->left;
	out->top = (a->top > b->top) ? a->top : b->top;
	out->right = (a->right < b->right) ? a->right : b->right;
	out->bottom = (a->bottom < b->bottom) ? a->bottom : b->bottom;
	return (out->left < out->right && out->top < out->bottom);
}

static VOID
MacfbFlushRect(
	PMACFB_PDEV ppdev,
	const RECTL *prcl
	)
{
	RECTL rc;
	LONG y, w, h;
	ULONG stride;
	ULONG rowOff;

	if (ppdev == NULL || ppdev->pvShadow == NULL || ppdev->pvVram == NULL) {
		return;
	}
	if (!MacfbClampRect(ppdev, prcl, &rc)) {
		return;
	}

	w = rc.right - rc.left;
	h = rc.bottom - rc.top;
	stride = (ULONG)ppdev->lDelta;
	rowOff = (ULONG)rc.top * stride + (ULONG)rc.left * 4u;

	if (ppdev->bBusLittleEndian) {
		for (y = 0; y < h; y++) {
			const ULONG *src = (const ULONG *)(ppdev->pvShadow + rowOff);
			volatile ULONG *dst = (volatile ULONG *)(ppdev->pvVram + rowOff);
			LONG x;
			for (x = 0; x < w; x++) {
				dst[x] = src[x];
			}
			rowOff += stride;
		}
	} else {
		for (y = 0; y < h; y++) {
			const ULONG *src = (const ULONG *)(ppdev->pvShadow + rowOff);
			ULONG dstBase = (ULONG)(ULONG_PTR)ppdev->pvVram + rowOff;
			LONG x = 0;
			for (; x + 3 < w; x += 4) {
				ULONG p0 = src[x];
				ULONG p1 = src[x + 1];
				ULONG p2 = src[x + 2];
				ULONG p3 = src[x + 3];
				ULONG base = dstBase + (ULONG)x * 4u;
				__asm__ __volatile__(
					"stw %0, 0(%1)\n\t"
					"stw %2, 0(%3)"
					:
					: "r"(p0), "b"(base ^ 4u),
					  "r"(p1), "b"((base + 4u) ^ 4u)
					: "memory"
				);
				__asm__ __volatile__(
					"stw %0, 0(%1)\n\t"
					"stw %2, 0(%3)"
					:
					: "r"(p2), "b"((base + 8u) ^ 4u),
					  "r"(p3), "b"((base + 12u) ^ 4u)
					: "memory"
				);
			}
			for (; x < w; x++) {
				ULONG p0 = src[x];
				ULONG a0 = (dstBase + (ULONG)x * 4u) ^ 4u;
				__asm__ __volatile__(
					"stw %0, 0(%1)"
					:
					: "r"(p0), "b"(a0)
					: "memory"
				);
			}
			rowOff += stride;
		}
	}
	__asm__ __volatile__("eieio" : : : "memory");
}

static VOID
MacfbFlushClipped(
	PMACFB_PDEV ppdev,
	CLIPOBJ *pco,
	const RECTL *prcl
	)
{
	RECTL base;

	if (ppdev == NULL || !MacfbClampRect(ppdev, prcl, &base)) {
		return;
	}
	if (pco == NULL || pco->iDComplexity == DC_TRIVIAL) {
		MacfbFlushRect(ppdev, &base);
		return;
	}
	if (pco->iDComplexity == DC_RECT) {
		RECTL clipped;
		if (MacfbIntersectRect(&base, &pco->rclBounds, &clipped)) {
			MacfbFlushRect(ppdev, &clipped);
		}
		return;
	}
	{
		CLIP_ENUM_RECTS en;
		BOOL more;
		CLIPOBJ_cEnumStart(pco, FALSE, CT_RECTANGLES, CD_ANY, 0);
		do {
			ULONG i;
			more = CLIPOBJ_bEnum(pco, sizeof(en), (ULONG *)&en);
			for (i = 0; i < en.c; i++) {
				RECTL clipped;
				if (MacfbIntersectRect(&base, &en.arcl[i], &clipped)) {
					MacfbFlushRect(ppdev, &clipped);
				}
			}
		} while (more);
	}
}

static SURFOBJ *
MacfbShadowOf(
	SURFOBJ *pso,
	PMACFB_PDEV *ppdevOut
	)
{
	if (pso != NULL && pso->iType == STYPE_DEVICE && pso->dhsurf != NULL) {
		PMACFB_PDEV ppdev = (PMACFB_PDEV)pso->dhsurf;
		if (ppdevOut != NULL) {
			*ppdevOut = ppdev;
		}
		return ppdev->psoShadow;
	}
	return pso;
}

static VOID
MacfbPathDirtyRect(
	PATHOBJ *ppo,
	CLIPOBJ *pco,
	LINEATTRS *pla,
	RECTL *out
	)
{
	RECTFX rcfx;
	LONG pad = 4;

	if (pla != NULL) {
		if ((pla->fl & LA_GEOMETRIC) != 0) {
			if (pco != NULL) {
				*out = pco->rclBounds;
				return;
			}
			pad = 64;
		} else if (pla->elWidth.l > 1) {
			pad += (pla->elWidth.l / 2) + 2;
		}
	}

	PATHOBJ_vGetBounds(ppo, &rcfx);
	out->left = (rcfx.xLeft >> 4) - pad;
	out->top = (rcfx.yTop >> 4) - pad;
	out->right = ((rcfx.xRight + 15) >> 4) + pad;
	out->bottom = ((rcfx.yBottom + 15) >> 4) + pad;

	if (pco != NULL) {
		if (out->left < pco->rclBounds.left) out->left = pco->rclBounds.left;
		if (out->top < pco->rclBounds.top) out->top = pco->rclBounds.top;
		if (out->right > pco->rclBounds.right) out->right = pco->rclBounds.right;
		if (out->bottom > pco->rclBounds.bottom) out->bottom = pco->rclBounds.bottom;
	}
}

static BOOL
MacfbQueryMode(
	HANDLE hDriver,
	PVIDEO_MODE_INFORMATION outMode
	)
{
	ULONG returned = 0;
	if (EngDeviceIoControl(
			hDriver,
			IOCTL_VIDEO_QUERY_CURRENT_MODE,
			NULL,
			0,
			outMode,
			sizeof(*outMode),
			&returned)) {
		return FALSE;
	}
	return (outMode->VisScreenWidth != 0 && outMode->VisScreenHeight != 0);
}

static const DEVINFO s_BaseDevInfo = {
	(GCAPS_OPAQUERECT | GCAPS_MONO_DITHER),
	{ 16, 7, 0, 0, 700, 0, 0, 0, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, VARIABLE_PITCH | FF_DONTCARE, L"System" },
	{ 12, 9, 0, 0, 400, 0, 0, 0, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_STROKE_PRECIS, PROOF_QUALITY, VARIABLE_PITCH | FF_DONTCARE, L"MS Sans Serif" },
	{ 12, 9, 0, 0, 400, 0, 0, 0, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_STROKE_PRECIS, PROOF_QUALITY, FIXED_PITCH | FF_DONTCARE, L"Courier" },
	0,
	BMF_32BPP,
	8,
	8,
	0
};

DHPDEV APIENTRY
DrvEnablePDEV(
	DEVMODEW *pDevMode,
	PWSTR     pwszLogAddress,
	ULONG     cPatterns,
	HSURF    *ahsurfPatterns,
	ULONG     cjGdiInfo,
	ULONG    *pGdiInfo,
	ULONG     cjDevInfo,
	DEVINFO  *pDevInfo,
	HDEV      hdev,
	PWSTR     pwszDeviceName,
	HANDLE    hDriver
	)
{
	PMACFB_PDEV ppdev;
	VIDEO_MODE_INFORMATION mode;
	GDIINFO gdiInfo;
	DEVINFO devInfo;

	UNREFERENCED_PARAMETER(pwszLogAddress);
	UNREFERENCED_PARAMETER(cPatterns);
	UNREFERENCED_PARAMETER(ahsurfPatterns);
	UNREFERENCED_PARAMETER(hdev);
	UNREFERENCED_PARAMETER(pwszDeviceName);

	ppdev = (PMACFB_PDEV)EngAllocMem(FL_ZERO_MEMORY, sizeof(MACFB_PDEV), MACFB_ALLOC_TAG);
	if (ppdev == NULL) {
		return (DHPDEV)0;
	}
	ppdev->hDriver = hDriver;

	memset(&mode, 0, sizeof(mode));
	if (!MacfbQueryMode(hDriver, &mode)) {
		EngFreeMem(ppdev);
		return (DHPDEV)0;
	}

	ppdev->ulMode = mode.ModeIndex;
	ppdev->cxScreen = mode.VisScreenWidth;
	ppdev->cyScreen = mode.VisScreenHeight;
	ppdev->lDelta = (LONG)mode.ScreenStride;
	ppdev->flRed = mode.RedMask ? mode.RedMask : 0x00FF0000u;
	ppdev->flGreen = mode.GreenMask ? mode.GreenMask : 0x0000FF00u;
	ppdev->flBlue = mode.BlueMask ? mode.BlueMask : 0x000000FFu;
	ppdev->bBusLittleEndian = MacfbBusIsLittleEndian();

	memset(&gdiInfo, 0, sizeof(gdiInfo));
	gdiInfo.ulVersion = GDI_DRIVER_VERSION;
	gdiInfo.ulTechnology = DT_RASDISPLAY;
	gdiInfo.ulHorzSize = mode.XMillimeter ? mode.XMillimeter : 320;
	gdiInfo.ulVertSize = mode.YMillimeter ? mode.YMillimeter : 240;
	gdiInfo.ulHorzRes = ppdev->cxScreen;
	gdiInfo.ulVertRes = ppdev->cyScreen;
	gdiInfo.ulPanningHorzRes = ppdev->cxScreen;
	gdiInfo.ulPanningVertRes = ppdev->cyScreen;
	gdiInfo.cBitsPixel = 32;
	gdiInfo.cPlanes = 1;
	gdiInfo.ulVRefresh = mode.Frequency ? mode.Frequency : 60;
	gdiInfo.ulBltAlignment = 1;
	gdiInfo.ulLogPixelsX = (pDevMode != NULL && pDevMode->dmLogPixels != 0) ? pDevMode->dmLogPixels : 96;
	gdiInfo.ulLogPixelsY = (pDevMode != NULL && pDevMode->dmLogPixels != 0) ? pDevMode->dmLogPixels : 96;
	gdiInfo.flTextCaps = TC_RA_ABLE;
	gdiInfo.ulDACRed = 8;
	gdiInfo.ulDACGreen = 8;
	gdiInfo.ulDACBlue = 8;
	gdiInfo.ulAspectX = 0x24;
	gdiInfo.ulAspectY = 0x24;
	gdiInfo.ulAspectXY = 0x33;
	gdiInfo.xStyleStep = 1;
	gdiInfo.yStyleStep = 1;
	gdiInfo.denStyleStep = 3;
	gdiInfo.ciDevice.Red.x = 6700;
	gdiInfo.ciDevice.Red.y = 3300;
	gdiInfo.ciDevice.Green.x = 2100;
	gdiInfo.ciDevice.Green.y = 7100;
	gdiInfo.ciDevice.Blue.x = 1400;
	gdiInfo.ciDevice.Blue.y = 800;
	gdiInfo.ciDevice.AlignmentWhite.x = 3127;
	gdiInfo.ciDevice.AlignmentWhite.y = 3290;
	gdiInfo.ciDevice.RedGamma = 20000;
	gdiInfo.ciDevice.GreenGamma = 20000;
	gdiInfo.ciDevice.BlueGamma = 20000;
	gdiInfo.ulPrimaryOrder = PRIMARY_ORDER_CBA;
	gdiInfo.ulHTPatternSize = HT_PATSIZE_4x4_M;
	gdiInfo.flHTFlags = HT_FLAG_ADDITIVE_PRIMS;
	gdiInfo.ulNumColors = (ULONG)(-1);
	gdiInfo.ulNumPalReg = 0;
	gdiInfo.ulHTOutputFormat = HT_FORMAT_32BPP;

	devInfo = s_BaseDevInfo;
	ppdev->hpalDefault = EngCreatePalette(
		PAL_BITFIELDS,
		0,
		NULL,
		ppdev->flRed,
		ppdev->flGreen,
		ppdev->flBlue
	);
	if (ppdev->hpalDefault == NULL) {
		EngFreeMem(ppdev);
		return (DHPDEV)0;
	}
	devInfo.hpalDefault = ppdev->hpalDefault;

	memcpy(pGdiInfo, &gdiInfo, (cjGdiInfo < sizeof(GDIINFO)) ? cjGdiInfo : sizeof(GDIINFO));
	memcpy(pDevInfo, &devInfo, (cjDevInfo < sizeof(DEVINFO)) ? cjDevInfo : sizeof(DEVINFO));

	return (DHPDEV)ppdev;
}

VOID APIENTRY
DrvCompletePDEV(
	DHPDEV dhpdev,
	HDEV   hdev
	)
{
	((PMACFB_PDEV)dhpdev)->hdevEng = hdev;
}

VOID APIENTRY
DrvDisablePDEV(
	DHPDEV dhpdev
	)
{
	PMACFB_PDEV ppdev = (PMACFB_PDEV)dhpdev;
	if (ppdev == NULL) {
		return;
	}
	if (ppdev->hpalDefault != NULL) {
		EngDeletePalette(ppdev->hpalDefault);
		ppdev->hpalDefault = NULL;
	}
	EngFreeMem(ppdev);
}

HSURF APIENTRY
DrvEnableSurface(
	DHPDEV dhpdev
	)
{
	PMACFB_PDEV ppdev = (PMACFB_PDEV)dhpdev;
	VIDEO_MEMORY vm;
	VIDEO_MEMORY_INFORMATION vmi;
	ULONG remap = 0;
	ULONG returned = 0;
	SIZEL sizl;
	ULONG fbBytes;
	RECTL full;

	if (EngDeviceIoControl(
			ppdev->hDriver,
			IOCTL_VIDEO_SET_CURRENT_MODE,
			&ppdev->ulMode,
			sizeof(ULONG),
			&remap,
			sizeof(ULONG),
			&returned)) {
		return NULL;
	}

	memset(&vm, 0, sizeof(vm));
	memset(&vmi, 0, sizeof(vmi));
	if (EngDeviceIoControl(
			ppdev->hDriver,
			IOCTL_VIDEO_MAP_VIDEO_MEMORY,
			&vm,
			sizeof(vm),
			&vmi,
			sizeof(vmi),
			&returned)) {
		return NULL;
	}

	ppdev->pvVram = (PBYTE)vmi.FrameBufferBase;
	ppdev->cbVram = vmi.FrameBufferLength;
	if (ppdev->pvVram == NULL) {
		return NULL;
	}

	sizl.cx = (LONG)ppdev->cxScreen;
	sizl.cy = (LONG)ppdev->cyScreen;
	fbBytes = (ULONG)ppdev->lDelta * ppdev->cyScreen;

	ppdev->pvShadow = (PBYTE)EngAllocMem(FL_ZERO_MEMORY, fbBytes, MACFB_ALLOC_TAG);
	if (ppdev->pvShadow == NULL) {
		goto fail;
	}

	ppdev->hsurfShadow = (HSURF)EngCreateBitmap(
		sizl,
		ppdev->lDelta,
		BMF_32BPP,
		BMF_TOPDOWN,
		ppdev->pvShadow
	);
	if (ppdev->hsurfShadow == NULL) {
		goto fail;
	}

	ppdev->psoShadow = EngLockSurface(ppdev->hsurfShadow);
	if (ppdev->psoShadow == NULL) {
		goto fail;
	}

	if (!EngAssociateSurface(ppdev->hsurfShadow, ppdev->hdevEng, 0)) {
		goto fail;
	}

	ppdev->hsurfEng = EngCreateDeviceSurface((DHSURF)ppdev, sizl, BMF_32BPP);
	if (ppdev->hsurfEng == NULL) {
		goto fail;
	}

	if (!EngAssociateSurface(ppdev->hsurfEng, ppdev->hdevEng, MACFB_HOOKS)) {
		goto fail;
	}

	full.left = 0;
	full.top = 0;
	full.right = (LONG)ppdev->cxScreen;
	full.bottom = (LONG)ppdev->cyScreen;
	MacfbFlushRect(ppdev, &full);
	return ppdev->hsurfEng;

fail:
	if (ppdev->hsurfEng != NULL) {
		EngDeleteSurface(ppdev->hsurfEng);
		ppdev->hsurfEng = NULL;
	}
	if (ppdev->psoShadow != NULL) {
		EngUnlockSurface(ppdev->psoShadow);
		ppdev->psoShadow = NULL;
	}
	if (ppdev->hsurfShadow != NULL) {
		EngDeleteSurface(ppdev->hsurfShadow);
		ppdev->hsurfShadow = NULL;
	}
	if (ppdev->pvShadow != NULL) {
		EngFreeMem(ppdev->pvShadow);
		ppdev->pvShadow = NULL;
	}
	return NULL;
}

VOID APIENTRY
DrvDisableSurface(
	DHPDEV dhpdev
	)
{
	PMACFB_PDEV ppdev = (PMACFB_PDEV)dhpdev;
	VIDEO_MEMORY vm;
	ULONG returned = 0;

	if (ppdev == NULL) {
		return;
	}
	if (ppdev->hsurfEng != NULL) {
		EngDeleteSurface(ppdev->hsurfEng);
		ppdev->hsurfEng = NULL;
	}
	if (ppdev->psoShadow != NULL) {
		EngUnlockSurface(ppdev->psoShadow);
		ppdev->psoShadow = NULL;
	}
	if (ppdev->hsurfShadow != NULL) {
		EngDeleteSurface(ppdev->hsurfShadow);
		ppdev->hsurfShadow = NULL;
	}
	if (ppdev->pvShadow != NULL) {
		EngFreeMem(ppdev->pvShadow);
		ppdev->pvShadow = NULL;
	}
	vm.RequestedVirtualAddress = ppdev->pvVram;
	EngDeviceIoControl(
		ppdev->hDriver,
		IOCTL_VIDEO_UNMAP_VIDEO_MEMORY,
		&vm,
		sizeof(vm),
		NULL,
		0,
		&returned
	);
	ppdev->pvVram = NULL;
}

BOOL APIENTRY
DrvAssertMode(
	DHPDEV dhpdev,
	BOOL   bEnable
	)
{
	PMACFB_PDEV ppdev = (PMACFB_PDEV)dhpdev;
	ULONG returned = 0;

	if (bEnable) {
		ULONG remap = 0;
		RECTL full;
		if (EngDeviceIoControl(
				ppdev->hDriver,
				IOCTL_VIDEO_SET_CURRENT_MODE,
				&ppdev->ulMode,
				sizeof(ULONG),
				&remap,
				sizeof(ULONG),
				&returned)) {
			return FALSE;
		}
		full.left = 0;
		full.top = 0;
		full.right = (LONG)ppdev->cxScreen;
		full.bottom = (LONG)ppdev->cyScreen;
		MacfbFlushRect(ppdev, &full);
		return TRUE;
	}

	return EngDeviceIoControl(
		ppdev->hDriver,
		IOCTL_VIDEO_RESET_DEVICE,
		NULL,
		0,
		NULL,
		0,
		&returned
	) == 0;
}

ULONG APIENTRY
DrvGetModes(
	HANDLE    hDriver,
	ULONG     cjSize,
	DEVMODEW *pdm
	)
{
	VIDEO_MODE_INFORMATION mode;

	memset(&mode, 0, sizeof(mode));
	if (!MacfbQueryMode(hDriver, &mode)) {
		return 0;
	}
	if (pdm == NULL) {
		return sizeof(DEVMODEW);
	}
	if (cjSize < sizeof(DEVMODEW)) {
		return 0;
	}

	memset(pdm, 0, sizeof(DEVMODEW));
	memcpy(pdm->dmDeviceName, MACFB_DLL_NAME, sizeof(MACFB_DLL_NAME));
	pdm->dmSpecVersion = DM_SPECVERSION;
	pdm->dmDriverVersion = DM_SPECVERSION;
	pdm->dmSize = sizeof(DEVMODEW);
	pdm->dmDriverExtra = 0;
	pdm->dmBitsPerPel = 32;
	pdm->dmPelsWidth = mode.VisScreenWidth;
	pdm->dmPelsHeight = mode.VisScreenHeight;
	pdm->dmDisplayFrequency = mode.Frequency ? mode.Frequency : 60;
	pdm->dmDisplayFlags = 0;
	pdm->dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT | DM_DISPLAYFREQUENCY | DM_DISPLAYFLAGS;
	return sizeof(DEVMODEW);
}

VOID APIENTRY
DrvSynchronize(
	DHPDEV dhpdev,
	RECTL *prcl
	)
{
	UNREFERENCED_PARAMETER(dhpdev);
	UNREFERENCED_PARAMETER(prcl);
}

BOOL APIENTRY
DrvCopyBits(
	SURFOBJ  *psoDst,
	SURFOBJ  *psoSrc,
	CLIPOBJ  *pco,
	XLATEOBJ *pxlo,
	RECTL    *prclDst,
	POINTL   *pptlSrc
	)
{
	PMACFB_PDEV ppdevDst = NULL;
	SURFOBJ *dst = MacfbShadowOf(psoDst, &ppdevDst);
	SURFOBJ *src = MacfbShadowOf(psoSrc, NULL);
	BOOL ok = EngCopyBits(dst, src, pco, pxlo, prclDst, pptlSrc);

	if (ok && ppdevDst != NULL) {
		MacfbFlushClipped(ppdevDst, pco, prclDst);
	}
	return ok;
}

BOOL APIENTRY
DrvBitBlt(
	SURFOBJ  *psoDst,
	SURFOBJ  *psoSrc,
	SURFOBJ  *psoMask,
	CLIPOBJ  *pco,
	XLATEOBJ *pxlo,
	RECTL    *prclDst,
	POINTL   *pptlSrc,
	POINTL   *pptlMask,
	BRUSHOBJ *pbo,
	POINTL   *pptlBrush,
	ROP4      rop4
	)
{
	PMACFB_PDEV ppdevDst = NULL;
	SURFOBJ *dst = MacfbShadowOf(psoDst, &ppdevDst);
	SURFOBJ *src = MacfbShadowOf(psoSrc, NULL);
	BOOL ok = EngBitBlt(dst, src, psoMask, pco, pxlo, prclDst, pptlSrc, pptlMask, pbo, pptlBrush, rop4);

	if (ok && ppdevDst != NULL) {
		MacfbFlushClipped(ppdevDst, pco, prclDst);
	}
	return ok;
}

BOOL APIENTRY
DrvPaint(
	SURFOBJ  *pso,
	CLIPOBJ  *pco,
	BRUSHOBJ *pbo,
	POINTL   *pptlBrushOrg,
	MIX       mix
	)
{
	PMACFB_PDEV ppdev = NULL;
	SURFOBJ *dst = MacfbShadowOf(pso, &ppdev);
	BOOL ok = EngPaint(dst, pco, pbo, pptlBrushOrg, mix);

	if (ok && ppdev != NULL && pco != NULL) {
		MacfbFlushClipped(ppdev, pco, &pco->rclBounds);
	}
	return ok;
}

BOOL APIENTRY
DrvTextOut(
	SURFOBJ  *pso,
	STROBJ   *pstro,
	FONTOBJ  *pfo,
	CLIPOBJ  *pco,
	RECTL    *prclExtra,
	RECTL    *prclOpaque,
	BRUSHOBJ *pboFore,
	BRUSHOBJ *pboOpaque,
	POINTL   *pptlOrg,
	MIX       mix
	)
{
	PMACFB_PDEV ppdev = NULL;
	SURFOBJ *dst = MacfbShadowOf(pso, &ppdev);
	BOOL ok = EngTextOut(dst, pstro, pfo, pco, prclExtra, prclOpaque, pboFore, pboOpaque, pptlOrg, mix);

	if (!ok || ppdev == NULL) {
		return ok;
	}
	if (prclOpaque != NULL) {
		MacfbFlushClipped(ppdev, pco, prclOpaque);
	}
	if (pstro != NULL) {
		const RECTL *tb = &pstro->rclBkGround;
		if (prclOpaque == NULL ||
			tb->left < prclOpaque->left || tb->top < prclOpaque->top ||
			tb->right > prclOpaque->right || tb->bottom > prclOpaque->bottom) {
			MacfbFlushClipped(ppdev, pco, tb);
		}
	}
	if (prclExtra != NULL) {
		RECTL *rc = prclExtra;
		while (rc->left != rc->right || rc->top != rc->bottom) {
			MacfbFlushClipped(ppdev, pco, rc);
			rc++;
		}
	}
	return TRUE;
}

BOOL APIENTRY
DrvStrokePath(
	SURFOBJ   *pso,
	PATHOBJ   *ppo,
	CLIPOBJ   *pco,
	XFORMOBJ  *pxo,
	BRUSHOBJ  *pbo,
	POINTL    *pptlBrushOrg,
	LINEATTRS *plineattrs,
	MIX        mix
	)
{
	PMACFB_PDEV ppdev = NULL;
	SURFOBJ *dst = MacfbShadowOf(pso, &ppdev);
	RECTL dirty;
	BOOL ok;

	if (ppdev != NULL) {
		MacfbPathDirtyRect(ppo, pco, plineattrs, &dirty);
	}
	ok = EngStrokePath(dst, ppo, pco, pxo, pbo, pptlBrushOrg, plineattrs, mix);
	if (ok && ppdev != NULL) {
		MacfbFlushClipped(ppdev, pco, &dirty);
	}
	return ok;
}

BOOL APIENTRY
DrvFillPath(
	SURFOBJ  *pso,
	PATHOBJ  *ppo,
	CLIPOBJ  *pco,
	BRUSHOBJ *pbo,
	POINTL   *pptlBrushOrg,
	MIX       mix,
	FLONG     flOptions
	)
{
	PMACFB_PDEV ppdev = NULL;
	SURFOBJ *dst = MacfbShadowOf(pso, &ppdev);
	RECTL dirty;
	BOOL ok;

	if (ppdev != NULL) {
		MacfbPathDirtyRect(ppo, pco, NULL, &dirty);
	}
	ok = EngFillPath(dst, ppo, pco, pbo, pptlBrushOrg, mix, flOptions);
	if (ok && ppdev != NULL) {
		MacfbFlushClipped(ppdev, pco, &dirty);
	}
	return ok;
}

BOOL APIENTRY
DrvStrokeAndFillPath(
	SURFOBJ   *pso,
	PATHOBJ   *ppo,
	CLIPOBJ   *pco,
	XFORMOBJ  *pxo,
	BRUSHOBJ  *pboStroke,
	LINEATTRS *plineattrs,
	BRUSHOBJ  *pboFill,
	POINTL    *pptlBrushOrg,
	MIX        mixFill,
	FLONG      flOptions
	)
{
	PMACFB_PDEV ppdev = NULL;
	SURFOBJ *dst = MacfbShadowOf(pso, &ppdev);
	RECTL dirty;
	BOOL ok;

	if (ppdev != NULL) {
		MacfbPathDirtyRect(ppo, pco, plineattrs, &dirty);
	}
	ok = EngStrokeAndFillPath(
		dst, ppo, pco, pxo, pboStroke, plineattrs, pboFill, pptlBrushOrg, mixFill, flOptions);
	if (ok && ppdev != NULL) {
		MacfbFlushClipped(ppdev, pco, &dirty);
	}
	return ok;
}

BOOL APIENTRY
DrvLineTo(
	SURFOBJ  *pso,
	CLIPOBJ  *pco,
	BRUSHOBJ *pbo,
	LONG      x1,
	LONG      y1,
	LONG      x2,
	LONG      y2,
	RECTL    *prclBounds,
	MIX       mix
	)
{
	PMACFB_PDEV ppdev = NULL;
	SURFOBJ *dst = MacfbShadowOf(pso, &ppdev);
	BOOL ok = EngLineTo(dst, pco, pbo, x1, y1, x2, y2, prclBounds, mix);

	if (ok && ppdev != NULL) {
		if (prclBounds != NULL) {
			MacfbFlushClipped(ppdev, pco, prclBounds);
		} else {
			RECTL rc;
			rc.left = (x1 < x2) ? x1 : x2;
			rc.right = ((x1 > x2) ? x1 : x2) + 1;
			rc.top = (y1 < y2) ? y1 : y2;
			rc.bottom = ((y1 > y2) ? y1 : y2) + 1;
			MacfbFlushClipped(ppdev, pco, &rc);
		}
	}
	return ok;
}

BOOL APIENTRY
DrvStretchBlt(
	SURFOBJ         *psoDst,
	SURFOBJ         *psoSrc,
	SURFOBJ         *psoMask,
	CLIPOBJ         *pco,
	XLATEOBJ        *pxlo,
	COLORADJUSTMENT *pca,
	POINTL          *pptlHTOrg,
	RECTL           *prclDst,
	RECTL           *prclSrc,
	POINTL          *pptlMask,
	ULONG            iMode
	)
{
	PMACFB_PDEV ppdevDst = NULL;
	SURFOBJ *dst = MacfbShadowOf(psoDst, &ppdevDst);
	SURFOBJ *src = MacfbShadowOf(psoSrc, NULL);
	BOOL ok = EngStretchBlt(dst, src, psoMask, pco, pxlo, pca, pptlHTOrg, prclDst, prclSrc, pptlMask, iMode);

	if (ok && ppdevDst != NULL) {
		MacfbFlushClipped(ppdevDst, pco, prclDst);
	}
	return ok;
}

BOOL APIENTRY
DrvStretchBltROP(
	SURFOBJ         *psoDst,
	SURFOBJ         *psoSrc,
	SURFOBJ         *psoMask,
	CLIPOBJ         *pco,
	XLATEOBJ        *pxlo,
	COLORADJUSTMENT *pca,
	POINTL          *pptlHTOrg,
	RECTL           *prclDst,
	RECTL           *prclSrc,
	POINTL          *pptlMask,
	ULONG            iMode,
	BRUSHOBJ        *pbo,
	DWORD            rop4
	)
{
	PMACFB_PDEV ppdevDst = NULL;
	SURFOBJ *dst = MacfbShadowOf(psoDst, &ppdevDst);
	SURFOBJ *src = MacfbShadowOf(psoSrc, NULL);
	BOOL ok = EngStretchBltROP(dst, src, psoMask, pco, pxlo, pca, pptlHTOrg, prclDst, prclSrc, pptlMask, iMode, pbo, rop4);

	if (ok && ppdevDst != NULL) {
		MacfbFlushClipped(ppdevDst, pco, prclDst);
	}
	return ok;
}

BOOL APIENTRY
DrvPlgBlt(
	SURFOBJ         *psoTrg,
	SURFOBJ         *psoSrc,
	SURFOBJ         *psoMsk,
	CLIPOBJ         *pco,
	XLATEOBJ        *pxlo,
	COLORADJUSTMENT *pca,
	POINTL          *pptlBrushOrg,
	POINTFIX        *pptfx,
	RECTL           *prcl,
	POINTL          *pptl,
	ULONG            iMode
	)
{
	PMACFB_PDEV ppdevDst = NULL;
	SURFOBJ *dst = MacfbShadowOf(psoTrg, &ppdevDst);
	SURFOBJ *src = MacfbShadowOf(psoSrc, NULL);
	BOOL ok = EngPlgBlt(dst, src, psoMsk, pco, pxlo, pca, pptlBrushOrg, pptfx, prcl, pptl, iMode);

	if (ok && ppdevDst != NULL && pptfx != NULL) {
		FIX x3 = pptfx[1].x + pptfx[2].x - pptfx[0].x;
		FIX y3 = pptfx[1].y + pptfx[2].y - pptfx[0].y;
		FIX minX = pptfx[0].x, maxX = pptfx[0].x;
		FIX minY = pptfx[0].y, maxY = pptfx[0].y;
		RECTL rc;
		int i;
		for (i = 1; i < 3; i++) {
			if (pptfx[i].x < minX) minX = pptfx[i].x;
			if (pptfx[i].x > maxX) maxX = pptfx[i].x;
			if (pptfx[i].y < minY) minY = pptfx[i].y;
			if (pptfx[i].y > maxY) maxY = pptfx[i].y;
		}
		if (x3 < minX) minX = x3;
		if (x3 > maxX) maxX = x3;
		if (y3 < minY) minY = y3;
		if (y3 > maxY) maxY = y3;
		rc.left = (minX >> 4) - 1;
		rc.top = (minY >> 4) - 1;
		rc.right = ((maxX + 15) >> 4) + 1;
		rc.bottom = ((maxY + 15) >> 4) + 1;
		MacfbFlushClipped(ppdevDst, pco, &rc);
	}
	return ok;
}

BOOL APIENTRY
DrvGradientFill(
	SURFOBJ   *psoDst,
	CLIPOBJ   *pco,
	XLATEOBJ  *pxlo,
	TRIVERTEX *pVertex,
	ULONG      nVertex,
	PVOID      pMesh,
	ULONG      nMesh,
	RECTL     *prclExtents,
	POINTL    *pptlDitherOrg,
	ULONG      ulMode
	)
{
	PMACFB_PDEV ppdevDst = NULL;
	SURFOBJ *dst = MacfbShadowOf(psoDst, &ppdevDst);
	BOOL ok = EngGradientFill(dst, pco, pxlo, pVertex, nVertex, pMesh, nMesh, prclExtents, pptlDitherOrg, ulMode);

	if (ok && ppdevDst != NULL) {
		MacfbFlushClipped(ppdevDst, pco, prclExtents);
	}
	return ok;
}

BOOL APIENTRY
DrvAlphaBlend(
	SURFOBJ  *psoDst,
	SURFOBJ  *psoSrc,
	CLIPOBJ  *pco,
	XLATEOBJ *pxlo,
	RECTL    *prclDst,
	RECTL    *prclSrc,
	BLENDOBJ *pBlendObj
	)
{
	PMACFB_PDEV ppdevDst = NULL;
	SURFOBJ *dst = MacfbShadowOf(psoDst, &ppdevDst);
	SURFOBJ *src = MacfbShadowOf(psoSrc, NULL);
	BOOL ok = EngAlphaBlend(dst, src, pco, pxlo, prclDst, prclSrc, pBlendObj);

	if (ok && ppdevDst != NULL) {
		MacfbFlushClipped(ppdevDst, pco, prclDst);
	}
	return ok;
}

BOOL APIENTRY
DrvTransparentBlt(
	SURFOBJ  *psoDst,
	SURFOBJ  *psoSrc,
	CLIPOBJ  *pco,
	XLATEOBJ *pxlo,
	RECTL    *prclDst,
	RECTL    *prclSrc,
	ULONG     iTransColor,
	ULONG     ulReserved
	)
{
	PMACFB_PDEV ppdevDst = NULL;
	SURFOBJ *dst = MacfbShadowOf(psoDst, &ppdevDst);
	SURFOBJ *src = MacfbShadowOf(psoSrc, NULL);
	BOOL ok = EngTransparentBlt(dst, src, pco, pxlo, prclDst, prclSrc, iTransColor, ulReserved);

	if (ok && ppdevDst != NULL) {
		MacfbFlushClipped(ppdevDst, pco, prclDst);
	}
	return ok;
}

static DRVFN s_DrvFn[] = {
	{ INDEX_DrvEnablePDEV,        (PFN)DrvEnablePDEV        },
	{ INDEX_DrvCompletePDEV,      (PFN)DrvCompletePDEV      },
	{ INDEX_DrvDisablePDEV,       (PFN)DrvDisablePDEV       },
	{ INDEX_DrvEnableSurface,     (PFN)DrvEnableSurface     },
	{ INDEX_DrvDisableSurface,    (PFN)DrvDisableSurface    },
	{ INDEX_DrvAssertMode,        (PFN)DrvAssertMode        },
	{ INDEX_DrvGetModes,          (PFN)DrvGetModes          },
	{ INDEX_DrvSynchronize,       (PFN)DrvSynchronize       },
	{ INDEX_DrvCopyBits,          (PFN)DrvCopyBits          },
	{ INDEX_DrvBitBlt,            (PFN)DrvBitBlt            },
	{ INDEX_DrvPaint,             (PFN)DrvPaint             },
	{ INDEX_DrvTextOut,           (PFN)DrvTextOut           },
	{ INDEX_DrvStrokePath,        (PFN)DrvStrokePath        },
	{ INDEX_DrvFillPath,          (PFN)DrvFillPath          },
	{ INDEX_DrvStrokeAndFillPath, (PFN)DrvStrokeAndFillPath },
	{ INDEX_DrvLineTo,            (PFN)DrvLineTo            },
	{ INDEX_DrvStretchBlt,        (PFN)DrvStretchBlt        },
	{ INDEX_DrvStretchBltROP,     (PFN)DrvStretchBltROP     },
	{ INDEX_DrvPlgBlt,            (PFN)DrvPlgBlt            },
	{ INDEX_DrvGradientFill,      (PFN)DrvGradientFill      },
	{ INDEX_DrvAlphaBlend,        (PFN)DrvAlphaBlend        },
	{ INDEX_DrvTransparentBlt,    (PFN)DrvTransparentBlt    },
};

BOOL APIENTRY
DrvEnableDriver(
	ULONG          iEngineVersion,
	ULONG          cj,
	PDRVENABLEDATA pded
	)
{
	UNREFERENCED_PARAMETER(iEngineVersion);

	if (cj >= sizeof(DRVENABLEDATA)) {
		pded->pdrvfn = s_DrvFn;
	}
	if (cj >= sizeof(ULONG) * 2) {
		pded->c = sizeof(s_DrvFn) / sizeof(s_DrvFn[0]);
	}
	if (cj >= sizeof(ULONG)) {
		pded->iDriverVersion = DDI_DRIVER_VERSION_NT5;
	}
	return TRUE;
}
