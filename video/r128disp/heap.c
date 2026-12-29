// Offscreen VRAM heap allocator, DrvCreateDeviceBitmap, and banded VRAM punt helpers.
#include "r128disp.h"

VOID
R128HeapInit(
	PR128_PDEV ppdev,
	ULONG      startOffset,
	ULONG      endOffset
	)
{
	PR128_VRAM_NODE node;

	R128HeapDestroy(ppdev);

	startOffset = (startOffset + R128_VRAM_ALIGN - 1u) & ~(R128_VRAM_ALIGN - 1u);
	endOffset &= ~(R128_VRAM_ALIGN - 1u);
	if (endOffset <= startOffset) {
		ppdev->ulHeapStart = 0;
		ppdev->ulHeapEnd = 0;
		return;
	}

	node = (PR128_VRAM_NODE)EngAllocMem(FL_ZERO_MEMORY, sizeof(R128_VRAM_NODE), R128_ALLOC_TAG);
	if (node == NULL) {
		return;
	}
	node->ulOffset = startOffset;
	node->ulSize = endOffset - startOffset;
	node->pNext = NULL;

	ppdev->ulHeapStart = startOffset;
	ppdev->ulHeapEnd = endOffset;
	ppdev->pFreeList = node;
}

VOID
R128HeapDestroy(
	PR128_PDEV ppdev
	)
{
	PR128_VRAM_NODE cur = ppdev->pFreeList;
	while (cur != NULL) {
		PR128_VRAM_NODE next = cur->pNext;
		EngFreeMem(cur);
		cur = next;
	}
	ppdev->pFreeList = NULL;
	ppdev->ulHeapStart = 0;
	ppdev->ulHeapEnd = 0;
}

BOOL
R128HeapAlloc(
	PR128_PDEV ppdev,
	ULONG      size,
	ULONG     *pOffsetOut,
	BOOL      *pbDdHeapOut
	)
{
	PR128_VRAM_NODE *pp = &ppdev->pFreeList;
	ULONG aligned;

	if (size == 0 || pOffsetOut == NULL) {
		return FALSE;
	}
	aligned = (size + R128_VRAM_ALIGN - 1u) & ~(R128_VRAM_ALIGN - 1u);
	if (aligned < size) {
		return FALSE;
	}

	// Share the unified linear VRAM heap with dxg.sys once DirectDraw is initialized.
	if (ppdev->pvmList != NULL && ppdev->pvmList->lpHeap != NULL) {
		SURFACEALIGNMENT align;
		LONG newPitch = 0;
		FLATPTR ptr;

		memset(&align, 0, sizeof(align));
		align.Linear.dwStartAlignment = R128_VRAM_ALIGN;
		align.Linear.dwPitchAlignment = 32u;
		ptr = HeapVidMemAllocAligned(ppdev->pvmList, aligned, 1u, &align, &newPitch);
		if (ptr == 0) {
			return FALSE;
		}
		*pOffsetOut = (ULONG)ptr;
		if (pbDdHeapOut != NULL) {
			*pbDdHeapOut = TRUE;
		}
		return TRUE;
	}

	while (*pp != NULL) {
		PR128_VRAM_NODE cur = *pp;
		if (cur->ulSize >= aligned) {
			*pOffsetOut = cur->ulOffset;
			if (pbDdHeapOut != NULL) {
				*pbDdHeapOut = FALSE;
			}
			if (cur->ulSize == aligned) {
				*pp = cur->pNext;
				EngFreeMem(cur);
			} else {
				cur->ulOffset += aligned;
				cur->ulSize -= aligned;
			}
			return TRUE;
		}
		pp = &cur->pNext;
	}
	return FALSE;
}

VOID
R128HeapFree(
	PR128_PDEV ppdev,
	ULONG      offset,
	ULONG      size,
	BOOL       bDdHeap
	)
{
	PR128_VRAM_NODE prev = NULL, cur = ppdev->pFreeList, node;
	ULONG aligned;

	if (size == 0) {
		return;
	}
	if (bDdHeap) {
		if (ppdev->pvmList != NULL && ppdev->pvmList->lpHeap != NULL) {
			VidMemFree(ppdev->pvmList->lpHeap, (FLATPTR)offset);
		}
		return;
	}
	aligned = (size + R128_VRAM_ALIGN - 1u) & ~(R128_VRAM_ALIGN - 1u);

	while (cur != NULL && cur->ulOffset < offset) {
		prev = cur;
		cur = cur->pNext;
	}

	// Coalesce with preceding free block if adjacent.
	if (prev != NULL && prev->ulOffset + prev->ulSize == offset) {
		prev->ulSize += aligned;
		if (cur != NULL && prev->ulOffset + prev->ulSize == cur->ulOffset) {
			prev->ulSize += cur->ulSize;
			prev->pNext = cur->pNext;
			EngFreeMem(cur);
		}
		return;
	}

	// Coalesce with following free block if adjacent.
	if (cur != NULL && offset + aligned == cur->ulOffset) {
		cur->ulOffset = offset;
		cur->ulSize += aligned;
		return;
	}

	node = (PR128_VRAM_NODE)EngAllocMem(FL_ZERO_MEMORY, sizeof(R128_VRAM_NODE), R128_ALLOC_TAG);
	if (node == NULL) {
		return;
	}
	node->ulOffset = offset;
	node->ulSize = aligned;
	node->pNext = cur;
	if (prev != NULL) {
		prev->pNext = node;
	} else {
		ppdev->pFreeList = node;
	}
}

static BOOL
R128EvictDfbToDib(
	PR128_SURF pSurf
	)
{
	PR128_PDEV ppdev = pSurf->ppdev;
	SIZEL sizl;
	ULONG bytes;
	PBYTE buf;
	HBITMAP hbm;
	SURFOBJ *pso;
	RECTL rc;

	if (pSurf->bPrimary || !pSurf->bInVram) {
		return TRUE;
	}

	bytes = (ULONG)pSurf->lDelta * pSurf->cy;
	buf = (PBYTE)EngAllocMem(0, bytes, R128_ALLOC_TAG);
	if (buf == NULL) {
		return FALSE;
	}

	sizl.cx = (LONG)pSurf->cx;
	sizl.cy = (LONG)pSurf->cy;
	hbm = EngCreateBitmap(sizl, pSurf->lDelta, ppdev->ulBitmapFormat, BMF_TOPDOWN, buf);
	if (hbm == NULL) {
		EngFreeMem(buf);
		return FALSE;
	}
	if (!EngAssociateSurface((HSURF)hbm, ppdev->hdevEng, 0)) {
		EngDeleteSurface((HSURF)hbm);
		EngFreeMem(buf);
		return FALSE;
	}
	pso = EngLockSurface((HSURF)hbm);
	if (pso == NULL) {
		EngDeleteSurface((HSURF)hbm);
		EngFreeMem(buf);
		return FALSE;
	}

	rc.left = 0;
	rc.top = 0;
	rc.right = (LONG)pSurf->cx;
	rc.bottom = (LONG)pSurf->cy;
	R128ReadbackRectRaw(pSurf, &rc, buf, pSurf->lDelta, 0, 0);

	R128HeapFree(ppdev, pSurf->ulVramOffset, pSurf->ulVramSize, pSurf->bDdHeapAlloc);
	pSurf->bInVram = FALSE;
	pSurf->bDdHeapAlloc = FALSE;
	pSurf->ulVramOffset = 0;
	pSurf->ulVramSize = 0;
	pSurf->ulPitchOffset = 0;
	pSurf->hbmDib = hbm;
	pSurf->psoDib = pso;
	pSurf->pvDib = buf;
	return TRUE;
}

VOID
R128EvictAllDfbsToDib(
	PR128_PDEV ppdev
	)
{
	PR128_SURF cur;

	if (ppdev->pDfbHead == NULL) {
		return;
	}
	R128WaitIdle(ppdev);
	for (cur = ppdev->pDfbHead; cur != NULL; cur = cur->pNext) {
		R128EvictDfbToDib(cur);
	}
}

HBITMAP APIENTRY
DrvCreateDeviceBitmap(
	DHPDEV dhpdev,
	SIZEL  sizl,
	ULONG  iFormat
	)
{
	PR128_PDEV ppdev = (PR128_PDEV)dhpdev;
	ULONG pitchPixels, stride, bytes, vramOffset;
	BOOL bDdHeap = FALSE;
	PR128_SURF pSurf;
	HBITMAP hbm;

	if (ppdev == NULL || !ppdev->bEnabled || !ppdev->bAccelBasic || ppdev->pvVram == NULL) {
		return NULL;
	}
	if (iFormat != ppdev->ulBitmapFormat) {
		return NULL;
	}
	// Tiny bitmaps (<= 8x8) are usually brush patterns; keep them as fast GDI DIBs.
	if (sizl.cx <= 0 || sizl.cy <= 0 || (sizl.cx <= 8 && sizl.cy <= 8)) {
		return NULL;
	}
	// Stay comfortably within Rage 128 2D pitch (8184 px) and scissor (8191) limits.
	if (sizl.cx > 2048 || sizl.cy > 2048) {
		return NULL;
	}

	// Pitch must be a multiple of 8 pixels and stride a multiple of 32 bytes.
	pitchPixels = ((ULONG)sizl.cx + 7u) & ~7u;
	stride = pitchPixels * ppdev->ulBypp;
	while ((stride & 31u) != 0) {
		pitchPixels += 8u;
		stride = pitchPixels * ppdev->ulBypp;
	}
	bytes = stride * (ULONG)sizl.cy;

	// Avoid letting a single huge offscreen bitmap starve the rest of the desktop.
	if (bytes > (ppdev->ulHeapEnd - ppdev->ulHeapStart) / 2u) {
		return NULL;
	}
	if (!R128HeapAlloc(ppdev, bytes, &vramOffset, &bDdHeap)) {
		return NULL;
	}

	pSurf = (PR128_SURF)EngAllocMem(FL_ZERO_MEMORY, sizeof(R128_SURF), R128_ALLOC_TAG);
	if (pSurf == NULL) {
		R128HeapFree(ppdev, vramOffset, bytes, bDdHeap);
		return NULL;
	}

	pSurf->ppdev = ppdev;
	pSurf->bPrimary = FALSE;
	pSurf->bInVram = TRUE;
	pSurf->bDdHeapAlloc = bDdHeap;
	pSurf->ulVramOffset = vramOffset;
	pSurf->ulVramSize = bytes;
	pSurf->ulPitchPixels = pitchPixels;
	pSurf->lDelta = (LONG)stride;
	pSurf->ulPitchOffset = R128_PACK_PITCH_OFFSET(vramOffset, pitchPixels);
	pSurf->cx = (ULONG)sizl.cx;
	pSurf->cy = (ULONG)sizl.cy;

	hbm = EngCreateDeviceBitmap((DHSURF)pSurf, sizl, iFormat);
	if (hbm == NULL) {
		EngFreeMem(pSurf);
		R128HeapFree(ppdev, vramOffset, bytes, bDdHeap);
		return NULL;
	}
	if (!EngAssociateSurface((HSURF)hbm, ppdev->hdevEng, R128_DFB_HOOKS)) {
		EngDeleteSurface((HSURF)hbm);
		EngFreeMem(pSurf);
		R128HeapFree(ppdev, vramOffset, bytes, bDdHeap);
		return NULL;
	}

	pSurf->hsurf = (HSURF)hbm;
	pSurf->pNext = ppdev->pDfbHead;
	if (ppdev->pDfbHead != NULL) {
		ppdev->pDfbHead->pPrev = pSurf;
	}
	ppdev->pDfbHead = pSurf;
	return hbm;
}

VOID APIENTRY
DrvDeleteDeviceBitmap(
	DHSURF dhsurf
	)
{
	PR128_SURF pSurf = (PR128_SURF)dhsurf;
	PR128_PDEV ppdev;

	if (pSurf == NULL || pSurf->bPrimary) {
		return;
	}
	ppdev = pSurf->ppdev;

	if (pSurf->pPrev != NULL) {
		pSurf->pPrev->pNext = pSurf->pNext;
	} else if (ppdev != NULL && ppdev->pDfbHead == pSurf) {
		ppdev->pDfbHead = pSurf->pNext;
	}
	if (pSurf->pNext != NULL) {
		pSurf->pNext->pPrev = pSurf->pPrev;
	}

	if (pSurf->bInVram && ppdev != NULL) {
		// Ensure no in-flight 2D/3D command still references this VRAM range before reuse.
		if (ppdev->bHwBusy) {
			R128WaitIdle(ppdev);
		}
		R128HeapFree(ppdev, pSurf->ulVramOffset, pSurf->ulVramSize, pSurf->bDdHeapAlloc);
	}
	if (pSurf->psoDib != NULL) {
		EngUnlockSurface(pSurf->psoDib);
		pSurf->psoDib = NULL;
	}
	if (pSurf->hbmDib != NULL) {
		EngDeleteSurface((HSURF)pSurf->hbmDib);
		pSurf->hbmDib = NULL;
	}
	if (pSurf->pvDib != NULL) {
		EngFreeMem(pSurf->pvDib);
		pSurf->pvDib = NULL;
	}
	EngFreeMem(pSurf);
}

PR128_SURF
R128GetVramSurf(
	SURFOBJ *pso
	)
{
	PR128_SURF pSurf;
	if (pso == NULL || pso->dhsurf == NULL) {
		return NULL;
	}
	if (pso->iType != STYPE_DEVICE && pso->iType != STYPE_DEVBITMAP) {
		return NULL;
	}
	pSurf = (PR128_SURF)pso->dhsurf;
	return pSurf->bInVram ? pSurf : NULL;
}

SURFOBJ *
R128ResolveSurf(
	SURFOBJ    *pso,
	PR128_SURF *ppVramOut
	)
{
	if (ppVramOut != NULL) {
		*ppVramOut = NULL;
	}
	if (pso != NULL && pso->dhsurf != NULL &&
	    (pso->iType == STYPE_DEVICE || pso->iType == STYPE_DEVBITMAP)) {
		PR128_SURF pSurf = (PR128_SURF)pso->dhsurf;
		if (pSurf->bInVram) {
			if (ppVramOut != NULL) {
				*ppVramOut = pSurf;
			}
			return pso;
		}
		if (pSurf->psoDib != NULL) {
			return pSurf->psoDib;
		}
	}
	return pso;
}

BOOL
R128ClampToSurf(
	PR128_SURF   pSurf,
	const RECTL *in,
	RECTL       *out
	)
{
	LONG l, t, r, b;
	if (pSurf == NULL || in == NULL || out == NULL) {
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
	if (r > (LONG)pSurf->cx) r = (LONG)pSurf->cx;
	if (b > (LONG)pSurf->cy) b = (LONG)pSurf->cy;
	if (l >= r || t >= b) {
		return FALSE;
	}
	out->left = l;
	out->top = t;
	out->right = r;
	out->bottom = b;
	return TRUE;
}

BOOL
R128IntersectRect(
	const RECTL *a,
	const RECTL *b,
	RECTL       *out
	)
{
	out->left = (a->left > b->left) ? a->left : b->left;
	out->top = (a->top > b->top) ? a->top : b->top;
	out->right = (a->right < b->right) ? a->right : b->right;
	out->bottom = (a->bottom < b->bottom) ? a->bottom : b->bottom;
	return (out->left < out->right && out->top < out->bottom);
}

CLIPOBJ *
R128SetupPuntClip(
	PR128_PDEV   ppdev,
	const RECTL *prcl
	)
{
	CLIPOBJ *pco = ppdev->pcoPunt;
	if (pco == NULL) {
		return NULL;
	}
	pco->iDComplexity = DC_RECT;
	pco->iFComplexity = FC_RECT;
	pco->iMode = TC_RECTANGLES;
	pco->fjOptions = OC_BANK_CLIP;
	pco->rclBounds = *prcl;
	return pco;
}

// Create a temporary native-coordinate RAM band covering only rows [rc.top..rc.bottom).
// Because EngCreateBitmap stores pvBits without touching it, shifting pvScan0 by -rc.top * lDelta
// lets Eng* run in surface coordinates while only reading/writing inside pvBand.
BOOL
R128PuntBegin(
	PR128_SURF   pSurf,
	const RECTL *prclBounds,
	BOOL         bNeedReadback,
	BOOL         bUseSrcScratch,
	R128_PUNT   *pPunt
	)
{
	PR128_PDEV ppdev;
	RECTL rc;
	ULONG bandH, bandBytes;
	PBYTE bandBuf, scratch;
	SIZEL sizl;

	memset(pPunt, 0, sizeof(*pPunt));
	if (pSurf == NULL || !pSurf->bInVram || !R128ClampToSurf(pSurf, prclBounds, &rc)) {
		return FALSE;
	}
	ppdev = pSurf->ppdev;
	bandH = (ULONG)(rc.bottom - rc.top);
	bandBytes = bandH * (ULONG)pSurf->lDelta;

	scratch = bUseSrcScratch ? ppdev->pvScratchSrc : ppdev->pvScratchDst;
	if (scratch != NULL && bandBytes <= R128_SCRATCH_BYTES) {
		bandBuf = scratch;
		pPunt->bOwnMem = FALSE;
	} else {
		bandBuf = (PBYTE)EngAllocMem(0, bandBytes, R128_ALLOC_TAG);
		if (bandBuf == NULL) {
			return FALSE;
		}
		pPunt->bOwnMem = TRUE;
	}

	if (bNeedReadback) {
		R128ReadbackRectRaw(pSurf, &rc, bandBuf, pSurf->lDelta, 0, rc.top);
	}

	sizl.cx = (LONG)pSurf->ulPitchPixels;
	sizl.cy = (LONG)pSurf->cy;
	pPunt->hsurfTmp = (HSURF)EngCreateBitmap(
		sizl,
		pSurf->lDelta,
		ppdev->ulBitmapFormat,
		BMF_TOPDOWN,
		bandBuf - (ULONG_PTR)rc.top * (ULONG_PTR)pSurf->lDelta
	);
	if (pPunt->hsurfTmp == NULL) {
		if (pPunt->bOwnMem) {
			EngFreeMem(bandBuf);
		}
		return FALSE;
	}

	if (!EngAssociateSurface(pPunt->hsurfTmp, ppdev->hdevEng, 0)) {
		EngDeleteSurface(pPunt->hsurfTmp);
		if (pPunt->bOwnMem) {
			EngFreeMem(bandBuf);
		}
		pPunt->hsurfTmp = NULL;
		return FALSE;
	}

	pPunt->psoTmp = EngLockSurface(pPunt->hsurfTmp);
	if (pPunt->psoTmp == NULL) {
		EngDeleteSurface(pPunt->hsurfTmp);
		if (pPunt->bOwnMem) {
			EngFreeMem(bandBuf);
		}
		pPunt->hsurfTmp = NULL;
		return FALSE;
	}

	pPunt->pSurf = pSurf;
	pPunt->rc = rc;
	pPunt->pvBand = bandBuf;
	pPunt->bModified = FALSE;
	return TRUE;
}

VOID
R128PuntEnd(
	R128_PUNT *pPunt,
	CLIPOBJ   *pco
	)
{
	if (pPunt->bModified && pPunt->pSurf != NULL && pPunt->pvBand != NULL) {
		R128UploadRectClipped(
			pPunt->pSurf, pco, &pPunt->rc,
			pPunt->pvBand, pPunt->pSurf->lDelta, 0, pPunt->rc.top);
	}
	if (pPunt->psoTmp != NULL) {
		EngUnlockSurface(pPunt->psoTmp);
		pPunt->psoTmp = NULL;
	}
	if (pPunt->hsurfTmp != NULL) {
		EngDeleteSurface(pPunt->hsurfTmp);
		pPunt->hsurfTmp = NULL;
	}
	if (pPunt->bOwnMem && pPunt->pvBand != NULL) {
		EngFreeMem(pPunt->pvBand);
	}
	pPunt->pvBand = NULL;
	pPunt->bOwnMem = FALSE;
}
