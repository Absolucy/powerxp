// ATI Rage 128 / Rage 128 Pro XP SP1 accelerated 2D + 3D-composite display driver definitions.
#pragma once

#include <stddef.h>
#include <stdarg.h>
#include <string.h>
#include <windef.h>
#include <winerror.h>
#include <wingdi.h>
#include <d3d8types.h>
#include <d3d8caps.h>
#include <winddi.h>
#include <devioctl.h>
#include <ntddvdeo.h>
#include <ddrawint.h>
#include <dmemmgr.h>
#include <d3dnthal.h>
#include "r128_xp_regs.h"

#define R128_ALLOC_TAG          '821R'
#define R128_DLL_NAME           L"r128disp"
#define R128_SCRATCH_BYTES      (256u * 1024u)
#define R128_VRAM_ALIGN         256u

#define R128_HOOKS ( \
	HOOK_BITBLT | \
	HOOK_COPYBITS | \
	HOOK_TEXTOUT | \
	HOOK_STROKEPATH | \
	HOOK_FILLPATH | \
	HOOK_STROKEANDFILLPATH | \
	HOOK_PAINT | \
	HOOK_LINETO | \
	HOOK_STRETCHBLT | \
	HOOK_STRETCHBLTROP | \
	HOOK_PLGBLT | \
	HOOK_SYNCHRONIZE | \
	HOOK_TRANSPARENTBLT | \
	HOOK_ALPHABLEND | \
	HOOK_GRADIENTFILL \
	)

// Device-managed bitmaps get the same drawing hooks minus HOOK_SYNCHRONIZE (primary handles sync).
#define R128_DFB_HOOKS (R128_HOOKS & ~HOOK_SYNCHRONIZE)

typedef struct _R128_PDEV R128_PDEV, *PR128_PDEV;

typedef struct _R128_RBRUSH {
	ULONG ulForeColor;
	ULONG ulBackColor;
	BYTE  ajPattern[8]; // 8x8 1bpp pattern, MSB-first (bit 7 = x=0)
} R128_RBRUSH, *PR128_RBRUSH;

// Free-list node for the 1D offscreen VRAM heap.
typedef struct _R128_VRAM_NODE {
	ULONG ulOffset;
	ULONG ulSize;
	struct _R128_VRAM_NODE *pNext;
} R128_VRAM_NODE, *PR128_VRAM_NODE;

// Represents either the primary framebuffer or an offscreen device bitmap (DFB).
typedef struct _R128_SURF {
	PR128_PDEV ppdev;
	HSURF      hsurf;
	BOOL       bPrimary;
	BOOL       bInVram;
	BOOL       bDdHeapAlloc;  // TRUE if allocated from dxg.sys VIDMEM heap
	ULONG      ulVramOffset;  // 32-byte aligned VRAM byte offset (0 for primary)
	ULONG      ulVramSize;    // allocated heap block size (0 for primary)
	ULONG      ulPitchPixels; // multiple of 8 pixels
	LONG       lDelta;        // ulPitchPixels * ulBypp
	ULONG      ulPitchOffset; // R128_PACK_PITCH_OFFSET(ulVramOffset, ulPitchPixels)
	ULONG      cx;
	ULONG      cy;

	// Only populated if a DFB is evicted to system RAM on DrvAssertMode(FALSE).
	HBITMAP    hbmDib;
	SURFOBJ   *psoDib;
	PBYTE      pvDib;

	struct _R128_SURF *pPrev;
	struct _R128_SURF *pNext;
} R128_SURF, *PR128_SURF;

// Temporary banded RAM view of a VRAM surface for unaccelerated GDI punts.
typedef struct _R128_PUNT {
	PR128_SURF pSurf;
	RECTL      rc;
	PBYTE      pvBand;
	BOOL       bOwnMem;
	HSURF      hsurfTmp;
	SURFOBJ   *psoTmp;
	BOOL       bModified;
} R128_PUNT, *PR128_PUNT;

// Active Uni-North user-mode staging lock for DirectDraw DdLock/DdUnlock.
#define R128_MAX_DD_LOCKS 16u

typedef struct _R128_DD_LOCK {
	BOOL              bInUse;
	PDD_SURFACE_LOCAL lpSurf;
	FLATPTR           fpProcess;
	ULONG             ulVramOffset;
	ULONG             ulPitchPixels;
	ULONG             ulBypp;
	LONG              lDelta;
	ULONG             cx;
	ULONG             cy;
	RECTL             rcLocked;
	BOOL              bReadOnly;
} R128_DD_LOCK, *PR128_DD_LOCK;

typedef struct _R128_D3D_SURF_TABLE R128_D3D_SURF_TABLE, *PR128_D3D_SURF_TABLE;

struct _R128_PDEV {
	HANDLE    hDriver;
	HDEV      hdevEng;
	HSURF     hsurfEng;
	R128_SURF surfPrimary;

	PBYTE     pvVram;
	ULONG     cbVram;
	PUCHAR    pvMmio;

	ULONG     ulMode;
	ULONG     cxScreen;
	ULONG     cyScreen;
	ULONG     ulBitCount;
	ULONG     ulBypp;
	ULONG     ulBitmapFormat;
	ULONG     GammaTenths;
	LONG      lDelta;
	FLONG     flRed;
	FLONG     flGreen;
	FLONG     flBlue;
	HPALETTE  hpalDefault;

	ULONG     ulDeviceId;
	BOOL      bBusLittleEndian;
	BOOL      bAccelBasic;   // R128_CAP_2D_BASIC (PATCOPY/BLACK/WHITE, SRCCOPY, offscreen)
	BOOL      bAccelFull;    // R128_CAP_2D_FULL (all ROP3s, mono pattern, MONO_FG_LA text, colorkey, Bresenham)
	BOOL      bCce3d;        // R128_CAP_CCE_3D (verified PIO CCE + 3D engine)
	BOOL      bVramWc;       // R128_CAP_VRAM_WC
	BOOL      bEnabled;
	BOOL      bHwBusy;
	BOOL      bCceOdd;
	BOOL      b3dSetupDone;
	BOOL      bTexCacheDirty;
	ULONG     ul3dStateGen;  // incremented whenever 2D/GDI/CCE2D alters GPU state
	ULONG     ulFifoSlots;
	ULONG     ulDstDataType; // R128_GMC_DST_32BPP, _16BPP, or _8BPP_CI
	ULONG     ulColorMask;   // 0x00FFFFFF / 0x0000FFFF / 0x000000FF

	// Offscreen VRAM heap & live DFB list.
	ULONG           ulHeapStart;
	ULONG           ulHeapEnd;
	ULONG           ulDdHeapEnd;  // 64 KB aligned ceiling exposed to DirectDraw MapMemory/heap
	VIDEOMEMORY    *pvmList;      // non-NULL while dxg.sys manages the unified VRAM heap
	PR128_VRAM_NODE pFreeList;
	PR128_SURF      pDfbHead;

	// DirectDraw hardware flip, vblank, and Uni-North lock staging state.
	ULONG           ulFlipOffset;
	LONGLONG        liFlipTime;
	LONGLONG        liFlipDuration;
	BOOL            bFlipPending;
	BOOL            bVBlankWorks;
	R128_DD_LOCK    aDdLocks[R128_MAX_DD_LOCKS];

	// Direct3D 8.1 HAL state.
	PFND3DNTPARSEUNKNOWNCOMMAND pfnParseUnknownCommand;
	PR128_D3D_SURF_TABLE        pD3dSurfTables;
	DWORD                       dwDxVersion;

	// Dedicated power-of-two VRAM texture scratch buffer for 3D AlphaBlend / StretchBlt.
	ULONG     ulTexScratchOffset;
	ULONG     ulTexScratchDim;  // 512 or 256 (0 if unavailable)
	ULONG     ulTexScratchLog2; // 9 or 8

	// Reusable system-RAM scratch buffers and clip object for banded GDI punts.
	PBYTE     pvScratchDst;
	PBYTE     pvScratchSrc;
	CLIPOBJ  *pcoPunt;

	// 64x64 monochrome hardware cursor state.
	ULONG     ulCursorOffset;
	BOOL      bCursorEnabled;
	BOOL      bCursorVisible;
	LONG      xCursorHot;
	LONG      yCursorHot;
};

// Surface & mode helpers (enable.c).
DWORD R128GetAvailableModes(HANDLE hDriver, PVIDEO_MODE_INFORMATION *ModeTable, DWORD *ModeSize);
BOOL APIENTRY DrvSetPalette(
	DHPDEV dhpdev, PALOBJ *ppalo, FLONG fl, ULONG iStart, ULONG cColors);
ULONG APIENTRY DrvDitherColor(
	DHPDEV dhpdev, ULONG iMode, ULONG rgb, ULONG *pul);
VOID APIENTRY DrvSynchronize(DHPDEV dhpdev, RECTL *prcl);
VOID APIENTRY DrvSynchronizeSurface(SURFOBJ *pso, RECTL *prcl, FLONG fl);

// Offscreen VRAM heap, DFBs, and banded GDI punt helpers (heap.c).
VOID R128HeapInit(PR128_PDEV ppdev, ULONG startOffset, ULONG endOffset);
VOID R128HeapDestroy(PR128_PDEV ppdev);
BOOL R128HeapAlloc(PR128_PDEV ppdev, ULONG size, ULONG *pOffsetOut, BOOL *pbDdHeapOut);
VOID R128HeapFree(PR128_PDEV ppdev, ULONG offset, ULONG size, BOOL bDdHeap);
VOID R128EvictAllDfbsToDib(PR128_PDEV ppdev);
HBITMAP APIENTRY DrvCreateDeviceBitmap(DHPDEV dhpdev, SIZEL sizl, ULONG iFormat);
VOID APIENTRY DrvDeleteDeviceBitmap(DHSURF dhsurf);

PR128_SURF R128GetVramSurf(SURFOBJ *pso);
SURFOBJ *R128ResolveSurf(SURFOBJ *pso, PR128_SURF *ppVramOut);
BOOL R128ClampToSurf(PR128_SURF pSurf, const RECTL *in, RECTL *out);
BOOL R128IntersectRect(const RECTL *a, const RECTL *b, RECTL *out);
BOOL R128PuntBegin(
	PR128_SURF pSurf, const RECTL *prclBounds, BOOL bNeedReadback,
	BOOL bUseSrcScratch, R128_PUNT *pPunt);
VOID R128PuntEnd(R128_PUNT *pPunt, CLIPOBJ *pco);
CLIPOBJ *R128SetupPuntClip(PR128_PDEV ppdev, const RECTL *prcl);

// Hardware cursor (pointer.c).
VOID R128InitPointer(PR128_PDEV ppdev);
VOID R128HidePointer(PR128_PDEV ppdev);
VOID APIENTRY DrvMovePointer(SURFOBJ *pso, LONG x, LONG y, RECTL *prcl);
ULONG APIENTRY DrvSetPointerShape(
	SURFOBJ *pso, SURFOBJ *psoMask, SURFOBJ *psoColor, XLATEOBJ *pxlo,
	LONG xHot, LONG yHot, LONG x, LONG y, RECTL *prcl, FLONG fl);

// MMIO, CCE PIO, 2D hardware acceleration, and VRAM upload/readback (accel.c).
ULONG R128MmioRead32(PR128_PDEV ppdev, ULONG Offset);
VOID R128MmioWrite32(PR128_PDEV ppdev, ULONG Offset, ULONG Value);
VOID R128WaitFifo(PR128_PDEV ppdev, ULONG Entries);
VOID R128RegWrite(PR128_PDEV ppdev, ULONG Offset, ULONG Value);
VOID R128CceWait(PR128_PDEV ppdev, ULONG Words);
VOID R128CceEmit(PR128_PDEV ppdev, ULONG Word);
VOID R128CceEmitReg(PR128_PDEV ppdev, ULONG Reg, ULONG Value);
VOID R128CcePadEven(PR128_PDEV ppdev);
VOID R128WaitIdle(PR128_PDEV ppdev);
VOID R128FlushPixelCache(PR128_PDEV ppdev);
VOID R128FlushVramWrites(PR128_PDEV ppdev);
VOID R128HwInit(PR128_PDEV ppdev);

VOID R128UploadBytesRaw(
	PR128_PDEV ppdev, ULONG vramOffset, LONG vramStride, ULONG bypp,
	ULONG surfW, ULONG surfH, const RECTL *rc,
	const BYTE *srcBase, LONG srcStride, LONG srcOriginX, LONG srcOriginY);
VOID R128ReadbackBytesRaw(
	PR128_PDEV ppdev, ULONG vramOffset, LONG vramStride, ULONG bypp,
	ULONG surfW, ULONG surfH, const RECTL *rc,
	BYTE *dstBase, LONG dstStride, LONG dstOriginX, LONG dstOriginY);
VOID R128UploadRectRaw(
	PR128_SURF pSurf, const RECTL *rc, const BYTE *srcBase, LONG srcStride,
	LONG srcOriginX, LONG srcOriginY);
VOID R128UploadRectClipped(
	PR128_SURF pSurf, CLIPOBJ *pco, const RECTL *prcl,
	const BYTE *srcBase, LONG srcStride, LONG srcOriginX, LONG srcOriginY);
VOID R128ReadbackRectRaw(
	PR128_SURF pSurf, const RECTL *rc, BYTE *dstBase, LONG dstStride,
	LONG dstOriginX, LONG dstOriginY);

VOID R128HwSolidFillFormat(
	PR128_PDEV ppdev, ULONG vramOffset, ULONG pitchPixels, ULONG dstDataType,
	const RECTL *prcl, ULONG fillValue, ULONG writeMask);
VOID R128HwSolidFillRopClipped(
	PR128_SURF pDst, CLIPOBJ *pco, const RECTL *prcl, ULONG color, ULONG rop3);
VOID R128HwSolidFillRect(PR128_SURF pDst, const RECTL *prcl, ULONG color);
VOID R128HwMonoPatternFillClipped(
	PR128_SURF pDst, CLIPOBJ *pco, const RECTL *prcl,
	const R128_RBRUSH *prb, const POINTL *pptlBrush, ULONG rop3);
VOID R128HwVramBlitRopClipped(
	PR128_SURF pDst, PR128_SURF pSrc, CLIPOBJ *pco,
	const RECTL *prclDst, const POINTL *pptlSrc,
	ULONG rop3, ULONG solidColor, BOOL useSolidBrush);
BOOL R128HwTransparentBlitClipped(
	PR128_SURF pDst, PR128_SURF pSrc, CLIPOBJ *pco,
	const RECTL *prclDst, const POINTL *pptlSrc, ULONG transColor);
BOOL R128HwLineClipped(
	PR128_SURF pDst, CLIPOBJ *pco, LONG x1, LONG y1, LONG x2, LONG y2,
	ULONG color, ULONG rop3);
BOOL R128HwTextOut(
	PR128_SURF pDst, STROBJ *pstro, CLIPOBJ *pco,
	const RECTL *prclOpaque, const RECTL *prclExtra,
	ULONG foreColor, ULONG opaqueColor);

// 3D-engine-accelerated XP 2D effects over PIO CCE (accel3d.c).
BOOL R128Hw3dGradientFill(
	PR128_SURF pDst, CLIPOBJ *pco, TRIVERTEX *pVertex, ULONG nVertex,
	PVOID pMesh, ULONG nMesh, RECTL *prclExtents, ULONG ulMode);
BOOL R128Hw3dStretchBlt(
	PR128_SURF pDst, SURFOBJ *psoSrc, PR128_SURF pSrcVram, CLIPOBJ *pco,
	const RECTL *prclDst, const RECTL *prclSrc, BOOL bBilinear);
BOOL R128Hw3dAlphaBlend(
	PR128_SURF pDst, SURFOBJ *psoSrc, PR128_SURF pSrcVram, CLIPOBJ *pco,
	const RECTL *prclDst, const RECTL *prclSrc, BLENDFUNCTION bf);

// DirectDraw HAL (ddraw.c).
VOID R128DdResetDisplayOffset(PR128_PDEV ppdev);
BOOL APIENTRY DrvGetDirectDrawInfo(
	DHPDEV dhpdev, DD_HALINFO *pHalInfo, DWORD *pdwNumHeaps,
	VIDEOMEMORY *pvmList, DWORD *pdwNumFourCC, DWORD *pdwFourCC);
BOOL APIENTRY DrvEnableDirectDraw(
	DHPDEV dhpdev, DD_CALLBACKS *pCallBacks,
	DD_SURFACECALLBACKS *pSurfaceCallBacks, DD_PALETTECALLBACKS *pPaletteCallBacks);
VOID APIENTRY DrvDisableDirectDraw(DHPDEV dhpdev);

// Direct3D 8.1 HAL (d3d.c).
VOID R128D3dFillHalInfo(PR128_PDEV ppdev, DD_HALINFO *pHalInfo);
BOOL R128D3dGetDriverInfo(PR128_PDEV ppdev, PDD_GETDRIVERINFODATA lpInfo);
VOID R128D3dDisable(PR128_PDEV ppdev);
DWORD APIENTRY R128DdCreateSurfaceEx(PDD_CREATESURFACEEXDATA lpCreateEx);
DWORD APIENTRY R128DdDestroyDDLocal(PDD_DESTROYDDLOCALDATA lpDestroyDD);

// GDI drawing hooks (draw.c).
BOOL APIENTRY DrvRealizeBrush(
	BRUSHOBJ *pbo, SURFOBJ *psoTarget, SURFOBJ *psoPattern,
	SURFOBJ *psoMask, XLATEOBJ *pxlo, ULONG iHatch);
BOOL APIENTRY DrvCopyBits(
	SURFOBJ *psoDst, SURFOBJ *psoSrc, CLIPOBJ *pco, XLATEOBJ *pxlo,
	RECTL *prclDst, POINTL *pptlSrc);
BOOL APIENTRY DrvBitBlt(
	SURFOBJ *psoDst, SURFOBJ *psoSrc, SURFOBJ *psoMask, CLIPOBJ *pco,
	XLATEOBJ *pxlo, RECTL *prclDst, POINTL *pptlSrc, POINTL *pptlMask,
	BRUSHOBJ *pbo, POINTL *pptlBrush, ROP4 rop4);
BOOL APIENTRY DrvTextOut(
	SURFOBJ *pso, STROBJ *pstro, FONTOBJ *pfo, CLIPOBJ *pco,
	RECTL *prclExtra, RECTL *prclOpaque, BRUSHOBJ *pboFore,
	BRUSHOBJ *pboOpaque, POINTL *pptlOrg, MIX mix);
BOOL APIENTRY DrvStrokePath(
	SURFOBJ *pso, PATHOBJ *ppo, CLIPOBJ *pco, XFORMOBJ *pxo,
	BRUSHOBJ *pbo, POINTL *pptlBrushOrg, LINEATTRS *plineattrs, MIX mix);
BOOL APIENTRY DrvFillPath(
	SURFOBJ *pso, PATHOBJ *ppo, CLIPOBJ *pco, BRUSHOBJ *pbo,
	POINTL *pptlBrushOrg, MIX mix, FLONG flOptions);
BOOL APIENTRY DrvStrokeAndFillPath(
	SURFOBJ *pso, PATHOBJ *ppo, CLIPOBJ *pco, XFORMOBJ *pxo,
	BRUSHOBJ *pboStroke, LINEATTRS *plineattrs, BRUSHOBJ *pboFill,
	POINTL *pptlBrushOrg, MIX mixFill, FLONG flOptions);
BOOL APIENTRY DrvPaint(
	SURFOBJ *pso, CLIPOBJ *pco, BRUSHOBJ *pbo, POINTL *pptlBrushOrg, MIX mix);
BOOL APIENTRY DrvLineTo(
	SURFOBJ *pso, CLIPOBJ *pco, BRUSHOBJ *pbo, LONG x1, LONG y1,
	LONG x2, LONG y2, RECTL *prclBounds, MIX mix);
BOOL APIENTRY DrvStretchBlt(
	SURFOBJ *psoDst, SURFOBJ *psoSrc, SURFOBJ *psoMask, CLIPOBJ *pco,
	XLATEOBJ *pxlo, COLORADJUSTMENT *pca, POINTL *pptlHTOrg,
	RECTL *prclDst, RECTL *prclSrc, POINTL *pptlMask, ULONG iMode);
BOOL APIENTRY DrvStretchBltROP(
	SURFOBJ *psoDst, SURFOBJ *psoSrc, SURFOBJ *psoMask, CLIPOBJ *pco,
	XLATEOBJ *pxlo, COLORADJUSTMENT *pca, POINTL *pptlHTOrg,
	RECTL *prclDst, RECTL *prclSrc, POINTL *pptlMask, ULONG iMode,
	BRUSHOBJ *pbo, DWORD rop4);
BOOL APIENTRY DrvPlgBlt(
	SURFOBJ *psoTrg, SURFOBJ *psoSrc, SURFOBJ *psoMsk, CLIPOBJ *pco,
	XLATEOBJ *pxlo, COLORADJUSTMENT *pca, POINTL *pptlBrushOrg,
	POINTFIX *pptfx, RECTL *prcl, POINTL *pptl, ULONG iMode);
BOOL APIENTRY DrvGradientFill(
	SURFOBJ *psoDst, CLIPOBJ *pco, XLATEOBJ *pxlo, TRIVERTEX *pVertex,
	ULONG nVertex, PVOID pMesh, ULONG nMesh, RECTL *prclExtents,
	POINTL *pptlDitherOrg, ULONG ulMode);
BOOL APIENTRY DrvAlphaBlend(
	SURFOBJ *psoDst, SURFOBJ *psoSrc, CLIPOBJ *pco, XLATEOBJ *pxlo,
	RECTL *prclDst, RECTL *prclSrc, BLENDOBJ *pBlendObj);
BOOL APIENTRY DrvTransparentBlt(
	SURFOBJ *psoDst, SURFOBJ *psoSrc, CLIPOBJ *pco, XLATEOBJ *pxlo,
	RECTL *prclDst, RECTL *prclSrc, ULONG iTransColor, ULONG ulReserved);
