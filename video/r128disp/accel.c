// ATI Rage 128 MMIO/CCE PIO 2D acceleration and write-combined VRAM upload/readback.
#include "r128disp.h"

ULONG
R128MmioRead32(
	PR128_PDEV ppdev,
	ULONG      Offset
	)
{
	ULONG addr = (ULONG)ppdev->pvMmio + Offset;
	ULONG val;
	if (ppdev->bBusLittleEndian) {
		__asm__ __volatile__("lwz %0, 0(%1) ; sync" : "=r"(val) : "b"(addr) : "memory");
		return val;
	}
	addr ^= 4u;
	__asm__ __volatile__("lwbrx %0, 0, %1 ; sync" : "=r"(val) : "r"(addr) : "memory");
	return val;
}

VOID
R128MmioWrite32(
	PR128_PDEV ppdev,
	ULONG      Offset,
	ULONG      Value
	)
{
	ULONG addr = (ULONG)ppdev->pvMmio + Offset;
	if (ppdev->bBusLittleEndian) {
		__asm__ __volatile__("stw %0, 0(%1) ; eieio" : : "r"(Value), "b"(addr) : "memory");
		return;
	}
	addr ^= 4u;
	__asm__ __volatile__("stwbrx %0, 0, %1 ; eieio" : : "r"(Value), "r"(addr) : "memory");
}

VOID
R128WaitFifo(
	PR128_PDEV ppdev,
	ULONG      Entries
	)
{
	ULONG i;
	if (ppdev->pvMmio == NULL) {
		return;
	}
	if (ppdev->bCce3d) {
		// Each MMIO-style register write emits 2 CCE words (PACKET0 header + value).
		R128CceWait(ppdev, Entries * 2u);
		return;
	}
	if (ppdev->ulFifoSlots >= Entries) {
		ppdev->ulFifoSlots -= Entries;
		return;
	}
	for (i = 0; i < 100000u; i++) {
		ULONG avail = R128MmioRead32(ppdev, R128_GUI_STAT) & R128_GUI_FIFOCNT_MASK;
		if (avail >= Entries) {
			ppdev->ulFifoSlots = avail - Entries;
			return;
		}
	}
	ppdev->ulFifoSlots = 0;
}

VOID
R128CceWait(
	PR128_PDEV ppdev,
	ULONG      Words
	)
{
	ULONG i;
	if (ppdev->pvMmio == NULL) {
		return;
	}
	if (Words > 48u) {
		Words = 48u;
	}
	if (ppdev->ulFifoSlots >= Words) {
		ppdev->ulFifoSlots -= Words;
		return;
	}
	for (i = 0; i < 200000u; i++) {
		ULONG avail = R128MmioRead32(ppdev, R128_PM4_STAT) & R128_PM4_FIFOCNT_MASK;
		if (avail >= Words) {
			ppdev->ulFifoSlots = avail - Words;
			return;
		}
	}
	ppdev->ulFifoSlots = 0;
}

VOID
R128CceEmit(
	PR128_PDEV ppdev,
	ULONG      Word
	)
{
	ULONG reg = ppdev->bCceOdd ? R128_PM4_FIFO_DATA_ODD : R128_PM4_FIFO_DATA_EVEN;
	R128MmioWrite32(ppdev, reg, Word);
	ppdev->bCceOdd = !ppdev->bCceOdd;
}

VOID
R128CceEmitReg(
	PR128_PDEV ppdev,
	ULONG      Reg,
	ULONG      Value
	)
{
	R128CceEmit(ppdev, R128_CCE_PACKET0(Reg, 0));
	R128CceEmit(ppdev, Value);
}

VOID
R128CcePadEven(
	PR128_PDEV ppdev
	)
{
	if (!ppdev->bCce3d || !ppdev->bCceOdd) {
		return;
	}
	R128CceWait(ppdev, 1u);
	R128CceEmit(ppdev, R128_CCE_PACKET2);
}

VOID
R128RegWrite(
	PR128_PDEV ppdev,
	ULONG      Offset,
	ULONG      Value
	)
{
	if (ppdev->bCce3d) {
		R128CceEmitReg(ppdev, Offset, Value);
	} else {
		R128MmioWrite32(ppdev, Offset, Value);
	}
}

VOID
R128FlushPixelCache(
	PR128_PDEV ppdev
	)
{
	if (ppdev->pvMmio == NULL) {
		return;
	}
	R128WaitFifo(ppdev, 1u);
	R128RegWrite(ppdev, R128_PC_GUI_CTLSTAT, R128_PC_FLUSH_ALL);
	if (ppdev->bCce3d) {
		R128CcePadEven(ppdev);
	}
}

VOID
R128FlushVramWrites(
	PR128_PDEV ppdev
	)
{
	// On PPC 750/7400, VRAM is mapped MmWriteCombined (WIMG=0100, unguarded): eieio does not
	// drain unguarded store-gathering buffers, so issue sync + a PCI read to flush Uni-North.
	__asm__ __volatile__("sync" ::: "memory");
	if (ppdev != NULL && ppdev->pvMmio != NULL) {
		(VOID)R128MmioRead32(ppdev, R128_GUI_STAT);
	}
}

VOID
R128WaitIdle(
	PR128_PDEV ppdev
	)
{
	ULONG i;
	if (ppdev->pvMmio == NULL || !ppdev->bHwBusy) {
		return;
	}

	ppdev->ulFifoSlots = 0;
	if (ppdev->bCce3d) {
		R128CcePadEven(ppdev);
		for (i = 0; i < 300000u; i++) {
			if ((R128MmioRead32(ppdev, R128_PM4_STAT) &
			     (R128_PM4_BUSY | R128_PM4_GUI_ACTIVE)) == 0) {
				break;
			}
		}
	} else {
		R128WaitFifo(ppdev, 64u);
		for (i = 0; i < 200000u; i++) {
			if ((R128MmioRead32(ppdev, R128_GUI_STAT) & R128_GUI_ACTIVE) == 0) {
				break;
			}
		}
	}

	// Flush 2D pixel cache so CPU VRAM accesses and CRTC see completed GPU writes.
	R128MmioWrite32(ppdev, R128_PC_NGUI_CTLSTAT,
		R128MmioRead32(ppdev, R128_PC_NGUI_CTLSTAT) | R128_PC_FLUSH_ALL);
	for (i = 0; i < 10000u; i++) {
		if ((R128MmioRead32(ppdev, R128_PC_NGUI_CTLSTAT) & R128_PC_BUSY) == 0) {
			break;
		}
	}

	ppdev->bHwBusy = FALSE;
	ppdev->ulFifoSlots = 64u;
}

VOID
R128HwInit(
	PR128_PDEV ppdev
	)
{
	if (ppdev->pvMmio == NULL || !ppdev->bAccelBasic) {
		return;
	}
	ppdev->ulFifoSlots = 0;
	ppdev->bCceOdd = FALSE;
	R128WaitFifo(ppdev, 9u);
	R128RegWrite(ppdev, R128_DEFAULT_OFFSET, 0);
	R128RegWrite(ppdev, R128_DEFAULT_PITCH, ppdev->cxScreen >> 3);
	R128RegWrite(ppdev, R128_AUX_SC_CNTL, 0);
	R128RegWrite(ppdev, R128_DEFAULT_SC_BOTTOM_RIGHT, 0x1FFF1FFFu);
	R128RegWrite(ppdev, R128_SC_TOP_LEFT, 0x00000000u);
	R128RegWrite(ppdev, R128_SC_BOTTOM_RIGHT, 0x1FFF1FFFu);
	R128RegWrite(ppdev, R128_DP_WRITE_MASK, 0xFFFFFFFFu);
	R128RegWrite(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
	R128RegWrite(ppdev, R128_DP_DATATYPE, 0);
	if (ppdev->bCce3d) {
		R128CcePadEven(ppdev);
	}
	ppdev->b3dSetupDone = FALSE;
	ppdev->ul3dStateGen++;
	ppdev->bHwBusy = TRUE;
	R128WaitIdle(ppdev);
}

// Fast CPU -> VRAM upload of a clamped rectangle for any surface byte depth (1, 2, or 4 bypp).
static VOID
R128UploadBytesNoSync(
	PR128_PDEV   ppdev,
	ULONG        vramOffset,
	LONG         dstStride,
	ULONG        bypp,
	const RECTL *rc,
	const BYTE  *srcBase,
	LONG         srcStride,
	LONG         srcOriginX,
	LONG         srcOriginY
	)
{
	LONG y, h, w;
	PBYTE vramBase = ppdev->pvVram + vramOffset;

	w = rc->right - rc->left;
	h = rc->bottom - rc->top;

	if (bypp == 4u) {
		ULONG dstRowOff = (ULONG)rc->top * (ULONG)dstStride + (ULONG)rc->left * 4u;
		const BYTE *srcRow = srcBase + (rc->top - srcOriginY) * srcStride + (rc->left - srcOriginX) * 4;
		if (ppdev->bBusLittleEndian) {
			for (y = 0; y < h; y++) {
				const ULONG *src = (const ULONG *)srcRow;
				volatile ULONG *dst = (volatile ULONG *)(vramBase + dstRowOff);
				LONG x = 0;
				for (; x + 7 < w; x += 8) {
					dst[x + 0] = src[x + 0];
					dst[x + 1] = src[x + 1];
					dst[x + 2] = src[x + 2];
					dst[x + 3] = src[x + 3];
					dst[x + 4] = src[x + 4];
					dst[x + 5] = src[x + 5];
					dst[x + 6] = src[x + 6];
					dst[x + 7] = src[x + 7];
				}
				for (; x < w; x++) {
					dst[x] = src[x];
				}
				dstRowOff += (ULONG)dstStride;
				srcRow += srcStride;
			}
		} else {
			for (y = 0; y < h; y++) {
				const ULONG *src = (const ULONG *)srcRow;
				ULONG dstBase = (ULONG)(vramBase + dstRowOff);
				LONG x = 0;
				for (; x + 7 < w; x += 8) {
					ULONG p0 = src[x + 0], p1 = src[x + 1];
					ULONG p2 = src[x + 2], p3 = src[x + 3];
					ULONG p4 = src[x + 4], p5 = src[x + 5];
					ULONG p6 = src[x + 6], p7 = src[x + 7];
					ULONG b0 = dstBase + (ULONG)x * 4u;
					ULONG b4 = b0 + 16u;
					__asm__ __volatile__(
						"stwbrx %0, 0, %1\n\t"
						"stwbrx %2, 0, %3"
						: : "r"(p0), "r"(b0 ^ 4u), "r"(p1), "r"((b0 + 4u) ^ 4u));
					__asm__ __volatile__(
						"stwbrx %0, 0, %1\n\t"
						"stwbrx %2, 0, %3"
						: : "r"(p2), "r"((b0 + 8u) ^ 4u), "r"(p3), "r"((b0 + 12u) ^ 4u));
					__asm__ __volatile__(
						"stwbrx %0, 0, %1\n\t"
						"stwbrx %2, 0, %3"
						: : "r"(p4), "r"(b4 ^ 4u), "r"(p5), "r"((b4 + 4u) ^ 4u));
					__asm__ __volatile__(
						"stwbrx %0, 0, %1\n\t"
						"stwbrx %2, 0, %3"
						: : "r"(p6), "r"((b4 + 8u) ^ 4u), "r"(p7), "r"((b4 + 12u) ^ 4u));
				}
				for (; x < w; x++) {
					ULONG p0 = src[x];
					ULONG a0 = (dstBase + (ULONG)x * 4u) ^ 4u;
					__asm__ __volatile__("stwbrx %0, 0, %1" : : "r"(p0), "r"(a0));
				}
				dstRowOff += (ULONG)dstStride;
				srcRow += srcStride;
			}
		}
	} else if (bypp == 2u) {
		ULONG dstRowOff = (ULONG)rc->top * (ULONG)dstStride + (ULONG)rc->left * 2u;
		const BYTE *srcRow = srcBase + (rc->top - srcOriginY) * srcStride + (rc->left - srcOriginX) * 2;
		if (ppdev->bBusLittleEndian) {
			for (y = 0; y < h; y++) {
				const USHORT *src = (const USHORT *)srcRow;
				volatile USHORT *dst = (volatile USHORT *)(vramBase + dstRowOff);
				LONG x;
				for (x = 0; x < w; x++) {
					dst[x] = src[x];
				}
				dstRowOff += (ULONG)dstStride;
				srcRow += srcStride;
			}
		} else {
			for (y = 0; y < h; y++) {
				const USHORT *src = (const USHORT *)srcRow;
				ULONG dstBase = (ULONG)(vramBase + dstRowOff);
				LONG x = 0;
				if (x < w && ((dstBase & 2u) != 0)) {
					USHORT p = src[x];
					ULONG a = dstBase ^ 6u;
					__asm__ __volatile__("sthbrx %0, 0, %1" : : "r"(p), "r"(a));
					x++;
				}
				for (; x + 1 < w; x += 2) {
					ULONG pair = (ULONG)src[x] | ((ULONG)src[x + 1] << 16);
					ULONG a = (dstBase + (ULONG)x * 2u) ^ 4u;
					__asm__ __volatile__("stwbrx %0, 0, %1" : : "r"(pair), "r"(a));
				}
				if (x < w) {
					USHORT p = src[x];
					ULONG a = (dstBase + (ULONG)x * 2u) ^ 6u;
					__asm__ __volatile__("sthbrx %0, 0, %1" : : "r"(p), "r"(a));
				}
				dstRowOff += (ULONG)dstStride;
				srcRow += srcStride;
			}
		}
	} else {
		ULONG dstRowOff = (ULONG)rc->top * (ULONG)dstStride + (ULONG)rc->left;
		const BYTE *srcRow = srcBase + (rc->top - srcOriginY) * srcStride + (rc->left - srcOriginX);
		if (ppdev->bBusLittleEndian) {
			for (y = 0; y < h; y++) {
				volatile BYTE *dst = (volatile BYTE *)(vramBase + dstRowOff);
				LONG x;
				for (x = 0; x < w; x++) {
					dst[x] = srcRow[x];
				}
				dstRowOff += (ULONG)dstStride;
				srcRow += srcStride;
			}
		} else {
			for (y = 0; y < h; y++) {
				ULONG dstBase = (ULONG)(vramBase + dstRowOff);
				LONG x = 0;
				while (x < w && (((dstBase + (ULONG)x) & 3u) != 0)) {
					BYTE p = srcRow[x];
					ULONG a = (dstBase + (ULONG)x) ^ 7u;
					__asm__ __volatile__("stb %0, 0(%1)" : : "r"(p), "b"(a));
					x++;
				}
				for (; x + 3 < w; x += 4) {
					ULONG quad = (ULONG)srcRow[x] |
					             ((ULONG)srcRow[x + 1] << 8) |
					             ((ULONG)srcRow[x + 2] << 16) |
					             ((ULONG)srcRow[x + 3] << 24);
					ULONG a = (dstBase + (ULONG)x) ^ 4u;
					__asm__ __volatile__("stwbrx %0, 0, %1" : : "r"(quad), "r"(a));
				}
				for (; x < w; x++) {
					BYTE p = srcRow[x];
					ULONG a = (dstBase + (ULONG)x) ^ 7u;
					__asm__ __volatile__("stb %0, 0(%1)" : : "r"(p), "b"(a));
				}
				dstRowOff += (ULONG)dstStride;
				srcRow += srcStride;
			}
		}
	}
}

static VOID
R128UploadRectNoSync(
	PR128_SURF   pSurf,
	const RECTL *rc,
	const BYTE  *srcBase,
	LONG         srcStride,
	LONG         srcOriginX,
	LONG         srcOriginY
	)
{
	R128UploadBytesNoSync(
		pSurf->ppdev, pSurf->ulVramOffset, pSurf->lDelta, pSurf->ppdev->ulBypp,
		rc, srcBase, srcStride, srcOriginX, srcOriginY);
}

VOID
R128UploadBytesRaw(
	PR128_PDEV   ppdev,
	ULONG        vramOffset,
	LONG         vramStride,
	ULONG        bypp,
	ULONG        surfW,
	ULONG        surfH,
	const RECTL *rc,
	const BYTE  *srcBase,
	LONG         srcStride,
	LONG         srcOriginX,
	LONG         srcOriginY
	)
{
	RECTL clamped;

	if (ppdev == NULL || ppdev->pvVram == NULL || rc == NULL || srcBase == NULL) {
		return;
	}
	clamped = *rc;
	if (clamped.left < 0) clamped.left = 0;
	if (clamped.top < 0) clamped.top = 0;
	if (clamped.right > (LONG)surfW) clamped.right = (LONG)surfW;
	if (clamped.bottom > (LONG)surfH) clamped.bottom = (LONG)surfH;
	if (clamped.left >= clamped.right || clamped.top >= clamped.bottom) {
		return;
	}
	if (ppdev->bHwBusy) {
		R128WaitIdle(ppdev);
	}
	R128UploadBytesNoSync(ppdev, vramOffset, vramStride, bypp, &clamped, srcBase, srcStride, srcOriginX, srcOriginY);
	R128FlushVramWrites(ppdev);
}

VOID
R128UploadRectRaw(
	PR128_SURF   pSurf,
	const RECTL *rc,
	const BYTE  *srcBase,
	LONG         srcStride,
	LONG         srcOriginX,
	LONG         srcOriginY
	)
{
	PR128_PDEV ppdev;
	RECTL clamped;

	if (pSurf == NULL || !pSurf->bInVram || rc == NULL || srcBase == NULL) {
		return;
	}
	ppdev = pSurf->ppdev;
	if (ppdev->pvVram == NULL || !R128ClampToSurf(pSurf, rc, &clamped)) {
		return;
	}
	if (ppdev->bHwBusy) {
		R128WaitIdle(ppdev);
	}
	R128UploadRectNoSync(pSurf, &clamped, srcBase, srcStride, srcOriginX, srcOriginY);
	R128FlushVramWrites(ppdev);
}

typedef struct _R128_CLIP_ENUM {
	ULONG c;
	RECTL arcl[16];
} R128_CLIP_ENUM;

VOID
R128UploadRectClipped(
	PR128_SURF   pSurf,
	CLIPOBJ     *pco,
	const RECTL *prcl,
	const BYTE  *srcBase,
	LONG         srcStride,
	LONG         srcOriginX,
	LONG         srcOriginY
	)
{
	PR128_PDEV ppdev;
	RECTL rc;

	if (pSurf == NULL || !pSurf->bInVram || prcl == NULL || srcBase == NULL) {
		return;
	}
	ppdev = pSurf->ppdev;
	if (ppdev->pvVram == NULL || !R128ClampToSurf(pSurf, prcl, &rc)) {
		return;
	}
	if (ppdev->bHwBusy) {
		R128WaitIdle(ppdev);
	}
	if (pco == NULL || pco->iDComplexity == DC_TRIVIAL) {
		R128UploadRectNoSync(pSurf, &rc, srcBase, srcStride, srcOriginX, srcOriginY);
		R128FlushVramWrites(ppdev);
		return;
	}
	if (pco->iDComplexity == DC_RECT) {
		RECTL clipped;
		if (R128IntersectRect(&rc, &pco->rclBounds, &clipped)) {
			R128UploadRectNoSync(pSurf, &clipped, srcBase, srcStride, srcOriginX, srcOriginY);
			R128FlushVramWrites(ppdev);
		}
		return;
	}
	{
		R128_CLIP_ENUM ce;
		BOOL more;
		CLIPOBJ_cEnumStart(pco, FALSE, CT_RECTANGLES, CD_ANY, 0);
		do {
			ULONG i;
			more = CLIPOBJ_bEnum(pco, sizeof(ce), (ULONG *)&ce);
			for (i = 0; i < ce.c; i++) {
				RECTL clipped;
				if (R128IntersectRect(&rc, &ce.arcl[i], &clipped)) {
					R128UploadRectNoSync(pSurf, &clipped, srcBase, srcStride, srcOriginX, srcOriginY);
				}
			}
		} while (more);
		R128FlushVramWrites(ppdev);
	}
}

// Un-munged VRAM -> CPU readback of a clamped rectangle for any surface byte depth (1, 2, or 4 bypp).
VOID
R128ReadbackBytesRaw(
	PR128_PDEV   ppdev,
	ULONG        vramOffset,
	LONG         srcStride,
	ULONG        bypp,
	ULONG        surfW,
	ULONG        surfH,
	const RECTL *rc,
	BYTE        *dstBase,
	LONG         dstStride,
	LONG         dstOriginX,
	LONG         dstOriginY
	)
{
	RECTL clamped;
	LONG y, h, w;
	PBYTE vramBase;

	if (ppdev == NULL || ppdev->pvVram == NULL || rc == NULL || dstBase == NULL) {
		return;
	}
	clamped = *rc;
	if (clamped.left < 0) clamped.left = 0;
	if (clamped.top < 0) clamped.top = 0;
	if (clamped.right > (LONG)surfW) clamped.right = (LONG)surfW;
	if (clamped.bottom > (LONG)surfH) clamped.bottom = (LONG)surfH;
	if (clamped.left >= clamped.right || clamped.top >= clamped.bottom) {
		return;
	}
	if (ppdev->bHwBusy) {
		R128WaitIdle(ppdev);
	}

	w = clamped.right - clamped.left;
	h = clamped.bottom - clamped.top;
	vramBase = ppdev->pvVram + vramOffset;

	if (bypp == 4u) {
		ULONG srcRowOff = (ULONG)clamped.top * (ULONG)srcStride + (ULONG)clamped.left * 4u;
		BYTE *dstRow = dstBase + (clamped.top - dstOriginY) * dstStride + (clamped.left - dstOriginX) * 4;
		if (ppdev->bBusLittleEndian) {
			for (y = 0; y < h; y++) {
				const volatile ULONG *src = (const volatile ULONG *)(vramBase + srcRowOff);
				ULONG *dst = (ULONG *)dstRow;
				LONG x;
				for (x = 0; x < w; x++) {
					dst[x] = src[x];
				}
				srcRowOff += (ULONG)srcStride;
				dstRow += dstStride;
			}
		} else {
			for (y = 0; y < h; y++) {
				ULONG srcAddr = (ULONG)(vramBase + srcRowOff);
				ULONG *dst = (ULONG *)dstRow;
				LONG x = 0;
				for (; x + 3 < w; x += 4) {
					ULONG p0, p1, p2, p3;
					ULONG b = srcAddr + (ULONG)x * 4u;
					__asm__ __volatile__(
						"lwbrx %0, 0, %4\n\t"
						"lwbrx %1, 0, %5\n\t"
						"lwbrx %2, 0, %6\n\t"
						"lwbrx %3, 0, %7"
						: "=&r"(p0), "=&r"(p1), "=&r"(p2), "=&r"(p3)
						: "r"(b ^ 4u), "r"((b + 4u) ^ 4u),
						  "r"((b + 8u) ^ 4u), "r"((b + 12u) ^ 4u));
					dst[x + 0] = p0;
					dst[x + 1] = p1;
					dst[x + 2] = p2;
					dst[x + 3] = p3;
				}
				for (; x < w; x++) {
					ULONG p0;
					ULONG a = (srcAddr + (ULONG)x * 4u) ^ 4u;
					__asm__ __volatile__("lwbrx %0, 0, %1" : "=r"(p0) : "r"(a));
					dst[x] = p0;
				}
				srcRowOff += (ULONG)srcStride;
				dstRow += dstStride;
			}
		}
	} else if (bypp == 2u) {
		ULONG srcRowOff = (ULONG)clamped.top * (ULONG)srcStride + (ULONG)clamped.left * 2u;
		BYTE *dstRow = dstBase + (clamped.top - dstOriginY) * dstStride + (clamped.left - dstOriginX) * 2;
		if (ppdev->bBusLittleEndian) {
			for (y = 0; y < h; y++) {
				const volatile USHORT *src = (const volatile USHORT *)(vramBase + srcRowOff);
				USHORT *dst = (USHORT *)dstRow;
				LONG x;
				for (x = 0; x < w; x++) {
					dst[x] = src[x];
				}
				srcRowOff += (ULONG)srcStride;
				dstRow += dstStride;
			}
		} else {
			for (y = 0; y < h; y++) {
				ULONG srcAddr = (ULONG)(vramBase + srcRowOff);
				USHORT *dst = (USHORT *)dstRow;
				LONG x = 0;
				if (x < w && ((srcAddr & 2u) != 0)) {
					ULONG p;
					ULONG a = srcAddr ^ 6u;
					__asm__ __volatile__("lhbrx %0, 0, %1" : "=r"(p) : "r"(a));
					dst[x++] = (USHORT)p;
				}
				for (; x + 1 < w; x += 2) {
					ULONG pair;
					ULONG a = (srcAddr + (ULONG)x * 2u) ^ 4u;
					__asm__ __volatile__("lwbrx %0, 0, %1" : "=r"(pair) : "r"(a));
					dst[x] = (USHORT)(pair & 0xFFFFu);
					dst[x + 1] = (USHORT)(pair >> 16);
				}
				if (x < w) {
					ULONG p;
					ULONG a = (srcAddr + (ULONG)x * 2u) ^ 6u;
					__asm__ __volatile__("lhbrx %0, 0, %1" : "=r"(p) : "r"(a));
					dst[x] = (USHORT)p;
				}
				srcRowOff += (ULONG)srcStride;
				dstRow += dstStride;
			}
		}
	} else {
		ULONG srcRowOff = (ULONG)clamped.top * (ULONG)srcStride + (ULONG)clamped.left;
		BYTE *dstRow = dstBase + (clamped.top - dstOriginY) * dstStride + (clamped.left - dstOriginX);
		if (ppdev->bBusLittleEndian) {
			for (y = 0; y < h; y++) {
				const volatile BYTE *src = (const volatile BYTE *)(vramBase + srcRowOff);
				LONG x;
				for (x = 0; x < w; x++) {
					dstRow[x] = src[x];
				}
				srcRowOff += (ULONG)srcStride;
				dstRow += dstStride;
			}
		} else {
			for (y = 0; y < h; y++) {
				ULONG srcAddr = (ULONG)(vramBase + srcRowOff);
				LONG x = 0;
				while (x < w && (((srcAddr + (ULONG)x) & 3u) != 0)) {
					ULONG p;
					ULONG a = (srcAddr + (ULONG)x) ^ 7u;
					__asm__ __volatile__("lbz %0, 0(%1)" : "=r"(p) : "b"(a));
					dstRow[x++] = (BYTE)p;
				}
				for (; x + 3 < w; x += 4) {
					ULONG quad;
					ULONG a = (srcAddr + (ULONG)x) ^ 4u;
					__asm__ __volatile__("lwbrx %0, 0, %1" : "=r"(quad) : "r"(a));
					dstRow[x + 0] = (BYTE)(quad & 0xFFu);
					dstRow[x + 1] = (BYTE)((quad >> 8) & 0xFFu);
					dstRow[x + 2] = (BYTE)((quad >> 16) & 0xFFu);
					dstRow[x + 3] = (BYTE)((quad >> 24) & 0xFFu);
				}
				for (; x < w; x++) {
					ULONG p;
					ULONG a = (srcAddr + (ULONG)x) ^ 7u;
					__asm__ __volatile__("lbz %0, 0(%1)" : "=r"(p) : "b"(a));
					dstRow[x] = (BYTE)p;
				}
				srcRowOff += (ULONG)srcStride;
				dstRow += dstStride;
			}
		}
	}
	__asm__ __volatile__("sync" ::: "memory");
}

VOID
R128ReadbackRectRaw(
	PR128_SURF   pSurf,
	const RECTL *rc,
	BYTE        *dstBase,
	LONG         dstStride,
	LONG         dstOriginX,
	LONG         dstOriginY
	)
{
	if (pSurf == NULL || !pSurf->bInVram) {
		return;
	}
	R128ReadbackBytesRaw(
		pSurf->ppdev, pSurf->ulVramOffset, pSurf->lDelta, pSurf->ppdev->ulBypp,
		pSurf->cx, pSurf->cy, rc, dstBase, dstStride, dstOriginX, dstOriginY);
}

static VOID
R128EmitRect(
	PR128_PDEV   ppdev,
	const RECTL *rc
	)
{
	ULONG w = (ULONG)(rc->right - rc->left);
	ULONG h = (ULONG)(rc->bottom - rc->top);

	R128WaitFifo(ppdev, 2u);
	R128RegWrite(ppdev, R128_DST_Y_X, ((ULONG)rc->top << 16) | ((ULONG)rc->left & 0x3FFFu));
	R128RegWrite(ppdev, R128_DST_HEIGHT_WIDTH, (h << 16) | (w & 0x3FFFu));
	ppdev->bHwBusy = TRUE;
}

static VOID
R128Finish2dOp(
	PR128_SURF pDst
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	ppdev->ul3dStateGen++;
	// Only flush pixel cache immediately for the visible framebuffer so CRTC scanout stays coherent.
	if (pDst->bPrimary) {
		R128FlushPixelCache(ppdev);
	} else if (ppdev->bCce3d) {
		R128CcePadEven(ppdev);
	}
}

// Fast 2D solid fill for arbitrary destination format & write mask (used by D3D8 Clear for color/Z/stencil).
VOID
R128HwSolidFillFormat(
	PR128_PDEV   ppdev,
	ULONG        vramOffset,
	ULONG        pitchPixels,
	ULONG        dstDataType,
	const RECTL *prcl,
	ULONG        fillValue,
	ULONG        writeMask
	)
{
	ULONG w, h, gmc;

	if (ppdev == NULL || prcl == NULL || prcl->left >= prcl->right || prcl->top >= prcl->bottom) {
		return;
	}
	w = (ULONG)(prcl->right - prcl->left);
	h = (ULONG)(prcl->bottom - prcl->top);
	gmc = R128_GMC_DST_PITCH_OFFSET_CNTL |
	      R128_GMC_BRUSH_SOLID_COLOR |
	      dstDataType |
	      R128_GMC_ROP3_PATCOPY |
	      R128_GMC_CLR_CMP_CNTL_DIS |
	      R128_GMC_AUX_CLIP_DIS;
	if (writeMask == 0xFFFFFFFFu) {
		gmc |= R128_GMC_WR_MSK_DIS;
	}

	R128WaitFifo(ppdev, 9u);
	R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
	R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, R128_PACK_PITCH_OFFSET(vramOffset, pitchPixels));
	R128RegWrite(ppdev, R128_DP_WRITE_MASK, writeMask);
	R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, fillValue);
	R128RegWrite(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
	R128RegWrite(ppdev, R128_DST_Y_X, ((ULONG)prcl->top << 16) | ((ULONG)prcl->left & 0x3FFFu));
	R128RegWrite(ppdev, R128_DST_HEIGHT_WIDTH, (h << 16) | (w & 0x3FFFu));
	if (writeMask != 0xFFFFFFFFu) {
		R128RegWrite(ppdev, R128_DP_WRITE_MASK, 0xFFFFFFFFu);
	}
	// Always flush pixel cache after 2D color/Z clears so subsequent 3D reads see the cleared values.
	R128FlushPixelCache(ppdev);
	ppdev->bHwBusy = TRUE;
	ppdev->ul3dStateGen++;
}

VOID
R128HwSolidFillRopClipped(
	PR128_SURF   pDst,
	CLIPOBJ     *pco,
	const RECTL *prcl,
	ULONG        color,
	ULONG        rop3
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	RECTL rc;
	ULONG gmc;

	if (prcl == NULL || !R128ClampToSurf(pDst, prcl, &rc)) {
		return;
	}

	// Normalize BLACKNESS/WHITENESS to PATCOPY so both real silicon and QEMU ati_2d match exact bits.
	if (rop3 == 0x00u) {
		rop3 = 0xF0u;
		color = 0x00000000u;
	} else if (rop3 == 0xFFu) {
		rop3 = 0xF0u;
		color = 0xFFFFFFFFu;
	}

	gmc = R128_GMC_DST_PITCH_OFFSET_CNTL |
	      R128_GMC_BRUSH_SOLID_COLOR |
	      ppdev->ulDstDataType |
	      ((rop3 & 0xFFu) << 16) |
	      R128_GMC_CLR_CMP_CNTL_DIS |
	      R128_GMC_AUX_CLIP_DIS;

	if (pco == NULL || pco->iDComplexity == DC_TRIVIAL) {
		R128WaitFifo(ppdev, 6u);
		R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
		R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
		R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, color);
		R128RegWrite(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
		R128RegWrite(ppdev, R128_DST_Y_X, ((ULONG)rc.top << 16) | ((ULONG)rc.left & 0x3FFFu));
		R128RegWrite(ppdev, R128_DST_HEIGHT_WIDTH,
			((ULONG)(rc.bottom - rc.top) << 16) | ((ULONG)(rc.right - rc.left) & 0x3FFFu));
		ppdev->bHwBusy = TRUE;
		R128Finish2dOp(pDst);
		return;
	}
	if (pco->iDComplexity == DC_RECT) {
		RECTL clipped;
		if (R128IntersectRect(&rc, &pco->rclBounds, &clipped)) {
			R128WaitFifo(ppdev, 6u);
			R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
			R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
			R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, color);
			R128RegWrite(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
			R128RegWrite(ppdev, R128_DST_Y_X, ((ULONG)clipped.top << 16) | ((ULONG)clipped.left & 0x3FFFu));
			R128RegWrite(ppdev, R128_DST_HEIGHT_WIDTH,
				((ULONG)(clipped.bottom - clipped.top) << 16) | ((ULONG)(clipped.right - clipped.left) & 0x3FFFu));
			ppdev->bHwBusy = TRUE;
			R128Finish2dOp(pDst);
		}
		return;
	}
	{
		R128_CLIP_ENUM ce;
		BOOL more, setupDone = FALSE;
		CLIPOBJ_cEnumStart(pco, FALSE, CT_RECTANGLES, CD_ANY, 0);
		do {
			ULONG i;
			more = CLIPOBJ_bEnum(pco, sizeof(ce), (ULONG *)&ce);
			for (i = 0; i < ce.c; i++) {
				RECTL clipped;
				if (R128IntersectRect(&rc, &ce.arcl[i], &clipped)) {
					if (!setupDone) {
						R128WaitFifo(ppdev, 4u);
						R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
						R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
						R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, color);
						R128RegWrite(ppdev, R128_DP_CNTL,
							R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
						setupDone = TRUE;
					}
					R128EmitRect(ppdev, &clipped);
				}
			}
		} while (more);
		if (setupDone) {
			R128Finish2dOp(pDst);
		}
	}
}

VOID
R128HwSolidFillRect(
	PR128_SURF   pDst,
	const RECTL *prcl,
	ULONG        color
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	if (!ppdev->bAccelBasic || ppdev->pvMmio == NULL) {
		RECTL rc;
		if (R128ClampToSurf(pDst, prcl, &rc) && ppdev->pvScratchDst != NULL) {
			LONG y, x, w = rc.right - rc.left;
			ULONG *row = (ULONG *)ppdev->pvScratchDst;
			if (w <= (LONG)(R128_SCRATCH_BYTES / 4u)) {
				for (x = 0; x < w; x++) {
					row[x] = color;
				}
				for (y = rc.top; y < rc.bottom; y++) {
					RECTL line = { rc.left, y, rc.right, y + 1 };
					R128UploadRectRaw(pDst, &line, ppdev->pvScratchDst, w * (LONG)ppdev->ulBypp, rc.left, y);
				}
			}
		}
		return;
	}
	R128HwSolidFillRopClipped(pDst, NULL, prcl, color, 0xF0u);
}

static BYTE
R128RotRight8(
	BYTE  v,
	ULONG shift
	)
{
	shift &= 7u;
	if (shift == 0) {
		return v;
	}
	return (BYTE)((v >> shift) | (v << (8u - shift)));
}

VOID
R128HwMonoPatternFillClipped(
	PR128_SURF         pDst,
	CLIPOBJ           *pco,
	const RECTL       *prcl,
	const R128_RBRUSH *prb,
	const POINTL      *pptlBrush,
	ULONG              rop3
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	RECTL rc;
	ULONG origX, origY, r, pat0, pat1, gmc;
	BYTE rows[8];

	if (prcl == NULL || prb == NULL || !R128ClampToSurf(pDst, prcl, &rc)) {
		return;
	}

	origX = (pptlBrush != NULL) ? ((ULONG)pptlBrush->x & 7u) : 0u;
	origY = (pptlBrush != NULL) ? ((ULONG)pptlBrush->y & 7u) : 0u;
	for (r = 0; r < 8u; r++) {
		rows[r] = R128RotRight8(prb->ajPattern[(r - origY) & 7u], origX);
	}
	pat0 = (ULONG)rows[0] | ((ULONG)rows[1] << 8) | ((ULONG)rows[2] << 16) | ((ULONG)rows[3] << 24);
	pat1 = (ULONG)rows[4] | ((ULONG)rows[5] << 8) | ((ULONG)rows[6] << 16) | ((ULONG)rows[7] << 24);

	gmc = R128_GMC_DST_PITCH_OFFSET_CNTL |
	      R128_GMC_BRUSH_8X8_MONO_FG_BG |
	      ppdev->ulDstDataType |
	      R128_GMC_BYTE_MSB_TO_LSB |
	      ((rop3 & 0xFFu) << 16) |
	      R128_GMC_CLR_CMP_CNTL_DIS |
	      R128_GMC_AUX_CLIP_DIS;

	if (pco == NULL || pco->iDComplexity == DC_TRIVIAL) {
		R128WaitFifo(ppdev, 10u);
		R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
		R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
		R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, prb->ulForeColor);
		R128RegWrite(ppdev, R128_DP_BRUSH_BKGD_CLR, prb->ulBackColor);
		R128RegWrite(ppdev, R128_BRUSH_DATA0, pat0);
		R128RegWrite(ppdev, R128_BRUSH_DATA1, pat1);
		R128RegWrite(ppdev, R128_BRUSH_Y_X, 0);
		R128RegWrite(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
		R128RegWrite(ppdev, R128_DST_Y_X, ((ULONG)rc.top << 16) | ((ULONG)rc.left & 0x3FFFu));
		R128RegWrite(ppdev, R128_DST_HEIGHT_WIDTH,
			((ULONG)(rc.bottom - rc.top) << 16) | ((ULONG)(rc.right - rc.left) & 0x3FFFu));
		ppdev->bHwBusy = TRUE;
		R128Finish2dOp(pDst);
		return;
	}
	if (pco->iDComplexity == DC_RECT) {
		RECTL clipped;
		if (R128IntersectRect(&rc, &pco->rclBounds, &clipped)) {
			R128WaitFifo(ppdev, 10u);
			R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
			R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
			R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, prb->ulForeColor);
			R128RegWrite(ppdev, R128_DP_BRUSH_BKGD_CLR, prb->ulBackColor);
			R128RegWrite(ppdev, R128_BRUSH_DATA0, pat0);
			R128RegWrite(ppdev, R128_BRUSH_DATA1, pat1);
			R128RegWrite(ppdev, R128_BRUSH_Y_X, 0);
			R128RegWrite(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
			R128RegWrite(ppdev, R128_DST_Y_X, ((ULONG)clipped.top << 16) | ((ULONG)clipped.left & 0x3FFFu));
			R128RegWrite(ppdev, R128_DST_HEIGHT_WIDTH,
				((ULONG)(clipped.bottom - clipped.top) << 16) | ((ULONG)(clipped.right - clipped.left) & 0x3FFFu));
			ppdev->bHwBusy = TRUE;
			R128Finish2dOp(pDst);
		}
		return;
	}
	{
		R128_CLIP_ENUM ce;
		BOOL more, setupDone = FALSE;
		CLIPOBJ_cEnumStart(pco, FALSE, CT_RECTANGLES, CD_ANY, 0);
		do {
			ULONG i;
			more = CLIPOBJ_bEnum(pco, sizeof(ce), (ULONG *)&ce);
			for (i = 0; i < ce.c; i++) {
				RECTL clipped;
				if (R128IntersectRect(&rc, &ce.arcl[i], &clipped)) {
					if (!setupDone) {
						R128WaitFifo(ppdev, 8u);
						R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
						R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
						R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, prb->ulForeColor);
						R128RegWrite(ppdev, R128_DP_BRUSH_BKGD_CLR, prb->ulBackColor);
						R128RegWrite(ppdev, R128_BRUSH_DATA0, pat0);
						R128RegWrite(ppdev, R128_BRUSH_DATA1, pat1);
						R128RegWrite(ppdev, R128_BRUSH_Y_X, 0);
						R128RegWrite(ppdev, R128_DP_CNTL,
							R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
						setupDone = TRUE;
					}
					R128EmitRect(ppdev, &clipped);
				}
			}
		} while (more);
		if (setupDone) {
			R128Finish2dOp(pDst);
		}
	}
}

static VOID
R128SetupVramBlit(
	PR128_SURF pDst,
	PR128_SURF pSrc,
	ULONG      gmc,
	ULONG      dpCntl,
	ULONG      solidColor,
	BOOL       useSolidBrush
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	R128WaitFifo(ppdev, useSolidBrush ? 5u : 4u);
	R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
	R128RegWrite(ppdev, R128_SRC_PITCH_OFFSET, pSrc->ulPitchOffset);
	R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
	if (useSolidBrush) {
		R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, solidColor);
	}
	R128RegWrite(ppdev, R128_DP_CNTL, dpCntl);
}

static VOID
R128EmitVramBlitRect(
	PR128_PDEV   ppdev,
	const RECTL *rc,
	LONG         offX,
	LONG         offY,
	ULONG        dpCntl
	)
{
	LONG sx = rc->left + offX;
	LONG sy = rc->top + offY;
	LONG dx = rc->left;
	LONG dy = rc->top;
	ULONG w = (ULONG)(rc->right - rc->left);
	ULONG h = (ULONG)(rc->bottom - rc->top);

	if ((dpCntl & R128_DST_X_LEFT_TO_RIGHT) == 0) {
		sx += (LONG)w - 1;
		dx += (LONG)w - 1;
	}
	if ((dpCntl & R128_DST_Y_TOP_TO_BOTTOM) == 0) {
		sy += (LONG)h - 1;
		dy += (LONG)h - 1;
	}

	R128WaitFifo(ppdev, 3u);
	R128RegWrite(ppdev, R128_SRC_Y_X, ((ULONG)sy << 16) | ((ULONG)sx & 0x3FFFu));
	R128RegWrite(ppdev, R128_DST_Y_X, ((ULONG)dy << 16) | ((ULONG)dx & 0x3FFFu));
	R128RegWrite(ppdev, R128_DST_HEIGHT_WIDTH, (h << 16) | (w & 0x3FFFu));
	ppdev->bHwBusy = TRUE;
}

VOID
R128HwVramBlitRopClipped(
	PR128_SURF    pDst,
	PR128_SURF    pSrc,
	CLIPOBJ      *pco,
	const RECTL  *prclDst,
	const POINTL *pptlSrc,
	ULONG         rop3,
	ULONG         solidColor,
	BOOL          useSolidBrush
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	RECTL rc;
	LONG offX, offY;
	ULONG dpCntl = 0, gmc;

	if (prclDst == NULL || pptlSrc == NULL || !R128ClampToSurf(pDst, prclDst, &rc)) {
		return;
	}

	offX = pptlSrc->x - prclDst->left;
	offY = pptlSrc->y - prclDst->top;

	if (pSrc != pDst && pSrc->ulVramOffset != pDst->ulVramOffset) {
		// Distinct surfaces cannot overlap; always copy forward for best throughput.
		dpCntl = R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM;
	} else {
		if (offX >= 0) {
			dpCntl |= R128_DST_X_LEFT_TO_RIGHT;
		}
		if (offY >= 0) {
			dpCntl |= R128_DST_Y_TOP_TO_BOTTOM;
		}
	}

	gmc = R128_GMC_SRC_PITCH_OFFSET_CNTL |
	      R128_GMC_DST_PITCH_OFFSET_CNTL |
	      (useSolidBrush ? R128_GMC_BRUSH_SOLID_COLOR : R128_GMC_BRUSH_NONE) |
	      ppdev->ulDstDataType |
	      R128_GMC_SRC_DATATYPE_COLOR |
	      ((rop3 & 0xFFu) << 16) |
	      R128_GMC_DP_SRC_RECT |
	      R128_GMC_CLR_CMP_CNTL_DIS |
	      R128_GMC_AUX_CLIP_DIS;

	if (pco == NULL || pco->iDComplexity == DC_TRIVIAL) {
		LONG sx = rc.left + offX;
		LONG sy = rc.top + offY;
		if (sx < 0 || sy < 0 ||
		    sx + (rc.right - rc.left) > (LONG)pSrc->cx ||
		    sy + (rc.bottom - rc.top) > (LONG)pSrc->cy) {
			return;
		}
		R128SetupVramBlit(pDst, pSrc, gmc, dpCntl, solidColor, useSolidBrush);
		R128EmitVramBlitRect(ppdev, &rc, offX, offY, dpCntl);
		R128Finish2dOp(pDst);
		return;
	}
	if (pco->iDComplexity == DC_RECT) {
		RECTL clipped;
		if (R128IntersectRect(&rc, &pco->rclBounds, &clipped)) {
			LONG sx = clipped.left + offX;
			LONG sy = clipped.top + offY;
			if (sx < 0 || sy < 0 ||
			    sx + (clipped.right - clipped.left) > (LONG)pSrc->cx ||
			    sy + (clipped.bottom - clipped.top) > (LONG)pSrc->cy) {
				return;
			}
			R128SetupVramBlit(pDst, pSrc, gmc, dpCntl, solidColor, useSolidBrush);
			R128EmitVramBlitRect(ppdev, &clipped, offX, offY, dpCntl);
			R128Finish2dOp(pDst);
		}
		return;
	}
	{
		R128_CLIP_ENUM ce;
		BOOL more, setupDone = FALSE;
		ULONG dir = (pSrc != pDst && pSrc->ulVramOffset != pDst->ulVramOffset)
			? CD_ANY
			: ((offY < 0)
				? ((offX < 0) ? CD_LEFTUP : CD_RIGHTUP)
				: ((offX < 0) ? CD_LEFTDOWN : CD_RIGHTDOWN));
		CLIPOBJ_cEnumStart(pco, FALSE, CT_RECTANGLES, dir, 0);
		do {
			ULONG i;
			more = CLIPOBJ_bEnum(pco, sizeof(ce), (ULONG *)&ce);
			for (i = 0; i < ce.c; i++) {
				RECTL clipped;
				if (R128IntersectRect(&rc, &ce.arcl[i], &clipped)) {
					LONG sx = clipped.left + offX;
					LONG sy = clipped.top + offY;
					if (sx < 0 || sy < 0 ||
					    sx + (clipped.right - clipped.left) > (LONG)pSrc->cx ||
					    sy + (clipped.bottom - clipped.top) > (LONG)pSrc->cy) {
						continue;
					}
					if (!setupDone) {
						R128SetupVramBlit(pDst, pSrc, gmc, dpCntl, solidColor, useSolidBrush);
						setupDone = TRUE;
					}
					R128EmitVramBlitRect(ppdev, &clipped, offX, offY, dpCntl);
				}
			}
		} while (more);
		if (setupDone) {
			R128Finish2dOp(pDst);
		}
	}
}

// Hardware 1:1 VRAM-to-VRAM source color-key blit using R128_CLR_CMP_CNTL (real silicon / full R128).
BOOL
R128HwTransparentBlitClipped(
	PR128_SURF    pDst,
	PR128_SURF    pSrc,
	CLIPOBJ      *pco,
	const RECTL  *prclDst,
	const POINTL *pptlSrc,
	ULONG         transColor
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	RECTL rc;
	LONG offX, offY;
	ULONG dpCntl = 0, gmc;

	if (!ppdev->bAccelFull || prclDst == NULL || pptlSrc == NULL) {
		return FALSE;
	}
	if (!R128ClampToSurf(pDst, prclDst, &rc)) {
		return TRUE;
	}

	offX = pptlSrc->x - prclDst->left;
	offY = pptlSrc->y - prclDst->top;
	if (rc.left + offX < 0 || rc.top + offY < 0 ||
	    rc.right + offX > (LONG)pSrc->cx || rc.bottom + offY > (LONG)pSrc->cy) {
		return FALSE;
	}

	if (pSrc != pDst && pSrc->ulVramOffset != pDst->ulVramOffset) {
		dpCntl = R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM;
	} else {
		if (offX >= 0) dpCntl |= R128_DST_X_LEFT_TO_RIGHT;
		if (offY >= 0) dpCntl |= R128_DST_Y_TOP_TO_BOTTOM;
	}

	// Note: R128_GMC_CLR_CMP_CNTL_DIS is intentionally omitted so hardware colorkey runs.
	gmc = R128_GMC_SRC_PITCH_OFFSET_CNTL |
	      R128_GMC_DST_PITCH_OFFSET_CNTL |
	      R128_GMC_BRUSH_NONE |
	      ppdev->ulDstDataType |
	      R128_GMC_SRC_DATATYPE_COLOR |
	      R128_GMC_ROP3_SRCCOPY |
	      R128_GMC_DP_SRC_RECT |
	      R128_GMC_AUX_CLIP_DIS;

	if (pco == NULL || pco->iDComplexity == DC_TRIVIAL) {
		R128WaitFifo(ppdev, 8u);
		R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
		R128RegWrite(ppdev, R128_SRC_PITCH_OFFSET, pSrc->ulPitchOffset);
		R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
		R128RegWrite(ppdev, R128_DP_CNTL, dpCntl);
		R128RegWrite(ppdev, R128_CLR_CMP_CLR_SRC, transColor & ppdev->ulColorMask);
		R128RegWrite(ppdev, R128_CLR_CMP_CLR_DST, 0u);
		R128RegWrite(ppdev, R128_CLR_CMP_MASK, ppdev->ulColorMask);
		R128RegWrite(ppdev, R128_CLR_CMP_CNTL, R128_CLR_CMP_FCN_SRC_NE | R128_CLR_CMP_SRC_SOURCE);
		R128EmitVramBlitRect(ppdev, &rc, offX, offY, dpCntl);
		R128WaitFifo(ppdev, 1u);
		R128RegWrite(ppdev, R128_CLR_CMP_CNTL, R128_CLR_CMP_FCN_SRC_FALSE);
		R128Finish2dOp(pDst);
		return TRUE;
	}
	if (pco->iDComplexity == DC_RECT) {
		RECTL clipped;
		if (R128IntersectRect(&rc, &pco->rclBounds, &clipped)) {
			R128WaitFifo(ppdev, 8u);
			R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
			R128RegWrite(ppdev, R128_SRC_PITCH_OFFSET, pSrc->ulPitchOffset);
			R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
			R128RegWrite(ppdev, R128_DP_CNTL, dpCntl);
			R128RegWrite(ppdev, R128_CLR_CMP_CLR_SRC, transColor & ppdev->ulColorMask);
			R128RegWrite(ppdev, R128_CLR_CMP_CLR_DST, 0u);
			R128RegWrite(ppdev, R128_CLR_CMP_MASK, ppdev->ulColorMask);
			R128RegWrite(ppdev, R128_CLR_CMP_CNTL, R128_CLR_CMP_FCN_SRC_NE | R128_CLR_CMP_SRC_SOURCE);
			R128EmitVramBlitRect(ppdev, &clipped, offX, offY, dpCntl);
			R128WaitFifo(ppdev, 1u);
			R128RegWrite(ppdev, R128_CLR_CMP_CNTL, R128_CLR_CMP_FCN_SRC_FALSE);
			R128Finish2dOp(pDst);
		}
		return TRUE;
	}
	{
		R128_CLIP_ENUM ce;
		BOOL more, setupDone = FALSE;
		ULONG dir = (pSrc != pDst && pSrc->ulVramOffset != pDst->ulVramOffset)
			? CD_ANY
			: ((offY < 0)
				? ((offX < 0) ? CD_LEFTUP : CD_RIGHTUP)
				: ((offX < 0) ? CD_LEFTDOWN : CD_RIGHTDOWN));
		CLIPOBJ_cEnumStart(pco, FALSE, CT_RECTANGLES, dir, 0);
		do {
			ULONG i;
			more = CLIPOBJ_bEnum(pco, sizeof(ce), (ULONG *)&ce);
			for (i = 0; i < ce.c; i++) {
				RECTL clipped;
				if (R128IntersectRect(&rc, &ce.arcl[i], &clipped)) {
					if (!setupDone) {
						R128WaitFifo(ppdev, 8u);
						R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
						R128RegWrite(ppdev, R128_SRC_PITCH_OFFSET, pSrc->ulPitchOffset);
						R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
						R128RegWrite(ppdev, R128_DP_CNTL, dpCntl);
						R128RegWrite(ppdev, R128_CLR_CMP_CLR_SRC, transColor & ppdev->ulColorMask);
						R128RegWrite(ppdev, R128_CLR_CMP_CLR_DST, 0u);
						R128RegWrite(ppdev, R128_CLR_CMP_MASK, ppdev->ulColorMask);
						R128RegWrite(ppdev, R128_CLR_CMP_CNTL,
							R128_CLR_CMP_FCN_SRC_NE | R128_CLR_CMP_SRC_SOURCE);
						setupDone = TRUE;
					}
					R128EmitVramBlitRect(ppdev, &clipped, offX, offY, dpCntl);
				}
			}
		} while (more);
		if (setupDone) {
			R128WaitFifo(ppdev, 1u);
			R128RegWrite(ppdev, R128_CLR_CMP_CNTL, R128_CLR_CMP_FCN_SRC_FALSE);
			R128Finish2dOp(pDst);
		}
	}
	return TRUE;
}

// Hardware diagonal/arbitrary Bresenham line via Rage 128 DST_BRES_* (last-pel exclusive).
BOOL
R128HwLineClipped(
	PR128_SURF pDst,
	CLIPOBJ   *pco,
	LONG       x1,
	LONG       y1,
	LONG       x2,
	LONG       y2,
	ULONG      color,
	ULONG      rop3
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	LONG dx, dy, adx, ady, large, small;
	BOOL yMajor, bresSign;
	ULONG dpCntl, gmc, bresErr, bresInc, bresDec;
	RECTL surfRc;

	if (!ppdev->bAccelFull) {
		return FALSE;
	}
	// Keep coordinates inside unsigned 13-bit hardware Bresenham range.
	if (x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0 ||
	    x1 >= (LONG)pDst->cx || y1 >= (LONG)pDst->cy ||
	    x2 > (LONG)pDst->cx || y2 > (LONG)pDst->cy) {
		return FALSE;
	}

	dx = x2 - x1;
	dy = y2 - y1;
	adx = (dx >= 0) ? dx : -dx;
	ady = (dy >= 0) ? dy : -dy;
	large = (adx >= ady) ? adx : ady;
	small = (adx >= ady) ? ady : adx;
	if (large == 0) {
		return TRUE;
	}

	if (rop3 == 0x00u) {
		rop3 = 0xF0u;
		color = 0x00000000u;
	} else if (rop3 == 0xFFu) {
		rop3 = 0xF0u;
		color = 0xFFFFFFFFu;
	}

	yMajor = (adx < ady);
	// Match GDI's diamond rule tie-breaking (upper/left pel on exact half-step):
	// BRES_SIGN=1 treats err==0 as negative (skip minor step), so set it when stepping down or right.
	bresSign = yMajor ? (dx > 0) : (dy > 0);
	dpCntl = ((dx >= 0) ? R128_DST_X_LEFT_TO_RIGHT : 0u) |
	         ((dy >= 0) ? R128_DST_Y_TOP_TO_BOTTOM : 0u) |
	         (yMajor ? R128_DP_CNTL_LINE_YMAJOR : 0u) |
	         (bresSign ? R128_DP_CNTL_BRES_SIGN : 0u);
	bresErr = (ULONG)(-large) & 0xFFFFFu;
	bresInc = (ULONG)(2 * small) & 0xFFFFFu;
	bresDec = (ULONG)(-2 * large) & 0xFFFFFu;

	gmc = R128_GMC_DST_PITCH_OFFSET_CNTL |
	      R128_GMC_DST_CLIPPING |
	      R128_GMC_BRUSH_SOLID_COLOR |
	      ppdev->ulDstDataType |
	      ((rop3 & 0xFFu) << 16) |
	      R128_GMC_CLR_CMP_CNTL_DIS |
	      R128_GMC_AUX_CLIP_DIS;

	surfRc.left = 0;
	surfRc.top = 0;
	surfRc.right = (LONG)pDst->cx;
	surfRc.bottom = (LONG)pDst->cy;

	if (pco == NULL || pco->iDComplexity == DC_TRIVIAL || pco->iDComplexity == DC_RECT) {
		RECTL sc = surfRc;
		if (pco != NULL && pco->iDComplexity == DC_RECT) {
			if (!R128IntersectRect(&surfRc, &pco->rclBounds, &sc)) {
				return TRUE;
			}
		}
		R128WaitFifo(ppdev, 11u);
		R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
		R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
		R128RegWrite(ppdev, R128_SC_TOP_LEFT, ((ULONG)sc.top << 16) | ((ULONG)sc.left & 0x3FFFu));
		R128RegWrite(ppdev, R128_SC_BOTTOM_RIGHT,
			((ULONG)(sc.bottom - 1) << 16) | ((ULONG)(sc.right - 1) & 0x3FFFu));
		R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, color);
		R128RegWrite(ppdev, R128_DP_CNTL, dpCntl);
		R128RegWrite(ppdev, R128_DST_Y_X, ((ULONG)y1 << 16) | ((ULONG)x1 & 0x3FFFu));
		R128RegWrite(ppdev, R128_DST_BRES_ERR, bresErr);
		R128RegWrite(ppdev, R128_DST_BRES_INC, bresInc);
		R128RegWrite(ppdev, R128_DST_BRES_DEC, bresDec);
		R128RegWrite(ppdev, R128_DST_BRES_LNTH, (ULONG)large);
		ppdev->bHwBusy = TRUE;

		R128WaitFifo(ppdev, 3u);
		R128RegWrite(ppdev, R128_SC_TOP_LEFT, 0x00000000u);
		R128RegWrite(ppdev, R128_SC_BOTTOM_RIGHT, 0x1FFF1FFFu);
		R128RegWrite(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
		R128Finish2dOp(pDst);
		return TRUE;
	}

	{
		R128_CLIP_ENUM ce;
		BOOL more, setupDone = FALSE;
		CLIPOBJ_cEnumStart(pco, FALSE, CT_RECTANGLES, CD_ANY, 0);
		do {
			ULONG i;
			more = CLIPOBJ_bEnum(pco, sizeof(ce), (ULONG *)&ce);
			for (i = 0; i < ce.c; i++) {
				RECTL sc;
				if (!R128IntersectRect(&surfRc, &ce.arcl[i], &sc)) {
					continue;
				}
				if (!setupDone) {
					R128WaitFifo(ppdev, 4u);
					R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
					R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
					R128RegWrite(ppdev, R128_DP_BRUSH_FRGD_CLR, color);
					R128RegWrite(ppdev, R128_DP_CNTL, dpCntl);
					setupDone = TRUE;
				}
				R128WaitFifo(ppdev, 7u);
				R128RegWrite(ppdev, R128_SC_TOP_LEFT, ((ULONG)sc.top << 16) | ((ULONG)sc.left & 0x3FFFu));
				R128RegWrite(ppdev, R128_SC_BOTTOM_RIGHT,
					((ULONG)(sc.bottom - 1) << 16) | ((ULONG)(sc.right - 1) & 0x3FFFu));
				R128RegWrite(ppdev, R128_DST_Y_X, ((ULONG)y1 << 16) | ((ULONG)x1 & 0x3FFFu));
				R128RegWrite(ppdev, R128_DST_BRES_ERR, bresErr);
				R128RegWrite(ppdev, R128_DST_BRES_INC, bresInc);
				R128RegWrite(ppdev, R128_DST_BRES_DEC, bresDec);
				R128RegWrite(ppdev, R128_DST_BRES_LNTH, (ULONG)large);
				ppdev->bHwBusy = TRUE;
			}
		} while (more);
		if (setupDone) {
			R128WaitFifo(ppdev, 3u);
			R128RegWrite(ppdev, R128_SC_TOP_LEFT, 0x00000000u);
			R128RegWrite(ppdev, R128_SC_BOTTOM_RIGHT, 0x1FFF1FFFu);
			R128RegWrite(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
			R128Finish2dOp(pDst);
		}
	}
	return TRUE;
}

static VOID
R128SetupHostDataMono(
	PR128_SURF pDst,
	ULONG      foreColor
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	ULONG gmc = R128_GMC_DST_PITCH_OFFSET_CNTL |
	            R128_GMC_DST_CLIPPING |
	            R128_GMC_BRUSH_NONE |
	            ppdev->ulDstDataType |
	            R128_GMC_SRC_DATATYPE_MONO_FG_LA |
	            R128_GMC_BYTE_MSB_TO_LSB |
	            R128_GMC_ROP3_SRCCOPY |
	            R128_GMC_DP_SRC_HOST_DATA |
	            R128_GMC_CLR_CMP_CNTL_DIS |
	            R128_GMC_AUX_CLIP_DIS;

	R128WaitFifo(ppdev, 4u);
	R128RegWrite(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
	R128RegWrite(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
	R128RegWrite(ppdev, R128_DP_SRC_FRGD_CLR, foreColor);
	R128RegWrite(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
}

static VOID
R128BlitGlyphHostData(
	PR128_PDEV   ppdev,
	const BYTE  *bits,
	LONG         gx,
	LONG         gy,
	LONG         gw,
	LONG         gh,
	const RECTL *sc
	)
{
	ULONG rowBytes = (ULONG)((gw + 7) >> 3);
	ULONG dwordsPerRow = (ULONG)((gw + 31) >> 5);
	ULONG paddedW = dwordsPerRow * 32u;
	LONG skipTop = (sc->top > gy) ? (sc->top - gy) : 0;
	LONG visH = sc->bottom - sc->top;
	ULONG totalDwords = (ULONG)visH * dwordsPerRow;
	ULONG sent = 0, bufCount = 0;
	ULONG buf[8];
	LONG row;
	const BYTE *srcRow = bits + skipTop * (LONG)rowBytes;

	(VOID)gh;

	R128WaitFifo(ppdev, 4u);
	R128RegWrite(ppdev, R128_SC_TOP_LEFT,
		((ULONG)sc->top << 16) | ((ULONG)sc->left & 0x3FFFu));
	R128RegWrite(ppdev, R128_SC_BOTTOM_RIGHT,
		((ULONG)(sc->bottom - 1) << 16) | ((ULONG)(sc->right - 1) & 0x3FFFu));
	R128RegWrite(ppdev, R128_DST_Y_X,
		((ULONG)sc->top << 16) | ((ULONG)gx & 0x3FFFu));
	R128RegWrite(ppdev, R128_DST_HEIGHT_WIDTH,
		((ULONG)visH << 16) | (paddedW & 0x3FFFu));

	for (row = 0; row < visH; row++) {
		ULONG d;
		for (d = 0; d < dwordsPerRow; d++) {
			ULONG byteOff = d * 4u;
			ULONG rem = rowBytes - byteOff;
			ULONG word;

			if (rem >= 4u) {
				word = (ULONG)srcRow[byteOff] |
				       ((ULONG)srcRow[byteOff + 1u] << 8) |
				       ((ULONG)srcRow[byteOff + 2u] << 16) |
				       ((ULONG)srcRow[byteOff + 3u] << 24);
			} else {
				word = (ULONG)srcRow[byteOff];
				if (rem > 1u) word |= (ULONG)srcRow[byteOff + 1u] << 8;
				if (rem > 2u) word |= (ULONG)srcRow[byteOff + 2u] << 16;
			}

			buf[bufCount++] = word;
			if (sent + bufCount == totalDwords) {
				ULONG k;
				ULONG reg = R128_HOST_DATA_LAST - (bufCount - 1u) * 4u;
				if (ppdev->bCce3d) {
					R128CceWait(ppdev, 1u + bufCount);
					R128CceEmit(ppdev, R128_CCE_PACKET0(reg, bufCount - 1u));
					for (k = 0; k < bufCount; k++) {
						R128CceEmit(ppdev, buf[k]);
					}
				} else {
					R128WaitFifo(ppdev, bufCount);
					for (k = 0; k < bufCount; k++) {
						R128MmioWrite32(ppdev, reg + k * 4u, buf[k]);
					}
				}
				sent += bufCount;
				bufCount = 0;
			} else if (bufCount == 8u) {
				ULONG k;
				if (ppdev->bCce3d) {
					R128CceWait(ppdev, 9u);
					R128CceEmit(ppdev, R128_CCE_PACKET0(R128_HOST_DATA0, 7u));
					for (k = 0; k < 8u; k++) {
						R128CceEmit(ppdev, buf[k]);
					}
				} else {
					R128WaitFifo(ppdev, 8u);
					for (k = 0; k < 8u; k++) {
						R128MmioWrite32(ppdev, R128_HOST_DATA0 + k * 4u, buf[k]);
					}
				}
				sent += 8u;
				bufCount = 0;
			}
		}
		srcRow += rowBytes;
	}

	ppdev->bHwBusy = TRUE;
}

BOOL
R128HwTextOut(
	PR128_SURF   pDst,
	STROBJ      *pstro,
	CLIPOBJ     *pco,
	const RECTL *prclOpaque,
	const RECTL *prclExtra,
	ULONG        foreColor,
	ULONG        opaqueColor
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	RECTL clipRc;

	if (!ppdev->bAccelFull || ppdev->pvMmio == NULL) {
		return FALSE;
	}
	if (pco != NULL && pco->iDComplexity == DC_COMPLEX) {
		return FALSE;
	}

	clipRc.left = 0;
	clipRc.top = 0;
	clipRc.right = (LONG)pDst->cx;
	clipRc.bottom = (LONG)pDst->cy;
	if (pco != NULL && pco->iDComplexity == DC_RECT) {
		if (!R128IntersectRect(&clipRc, &pco->rclBounds, &clipRc)) {
			return TRUE;
		}
	}

	// Pre-scan for any negative-X or >512px-wide glyphs so we never half-draw before falling back.
	if (pstro != NULL) {
		BOOL more;
		ULONG ulCharInc = pstro->ulCharInc;
		STROBJ_vEnumStart(pstro);
		do {
			ULONG cGlyphs = 0, i;
			GLYPHPOS *pgp = NULL;
			LONG anchorX = 0;
			more = STROBJ_bEnum(pstro, &cGlyphs, &pgp);
			if (cGlyphs == 0 || pgp == NULL) {
				continue;
			}
			anchorX = pgp[0].ptl.x;
			for (i = 0; i < cGlyphs; i++) {
				GLYPHBITS *pgb;
				LONG gx, gw;
				if (i > 0) {
					anchorX = (ulCharInc != 0) ? (anchorX + (LONG)ulCharInc) : pgp[i].ptl.x;
				}
				if (pgp[i].pgdf == NULL || pgp[i].pgdf->pgb == NULL) {
					continue;
				}
				pgb = pgp[i].pgdf->pgb;
				gw = pgb->sizlBitmap.cx;
				gx = anchorX + pgb->ptlOrigin.x;
				if (gw > 0 && pgb->sizlBitmap.cy > 0 && (gx < 0 || gw > 512)) {
					return FALSE;
				}
			}
		} while (more);
	}

	if (prclOpaque != NULL) {
		R128HwSolidFillRopClipped(pDst, pco, prclOpaque, opaqueColor, 0xF0u);
	}

	if (pstro != NULL) {
		BOOL more, setupDone = FALSE, scissorChanged = FALSE;
		ULONG ulCharInc = pstro->ulCharInc;

		STROBJ_vEnumStart(pstro);
		do {
			ULONG cGlyphs = 0, i;
			GLYPHPOS *pgp = NULL;
			LONG anchorX = 0, anchorY = 0;

			more = STROBJ_bEnum(pstro, &cGlyphs, &pgp);
			if (cGlyphs == 0 || pgp == NULL) {
				continue;
			}

			anchorX = pgp[0].ptl.x;
			anchorY = pgp[0].ptl.y;

			for (i = 0; i < cGlyphs; i++) {
				GLYPHBITS *pgb;
				LONG gx, gy, gw, gh;
				RECTL glyphRc, sc;

				if (i > 0) {
					if (ulCharInc != 0) {
						anchorX += (LONG)ulCharInc;
					} else {
						anchorX = pgp[i].ptl.x;
						anchorY = pgp[i].ptl.y;
					}
				}

				if (pgp[i].pgdf == NULL || pgp[i].pgdf->pgb == NULL) {
					continue;
				}
				pgb = pgp[i].pgdf->pgb;
				gw = pgb->sizlBitmap.cx;
				gh = pgb->sizlBitmap.cy;
				if (gw <= 0 || gh <= 0) {
					continue;
				}

				gx = anchorX + pgb->ptlOrigin.x;
				gy = anchorY + pgb->ptlOrigin.y;
				glyphRc.left = gx;
				glyphRc.top = gy;
				glyphRc.right = gx + gw;
				glyphRc.bottom = gy + gh;

				if (!R128IntersectRect(&glyphRc, &clipRc, &sc)) {
					continue;
				}

				if (!setupDone) {
					R128SetupHostDataMono(pDst, foreColor);
					setupDone = TRUE;
				}
				R128BlitGlyphHostData(ppdev, pgb->aj, gx, gy, gw, gh, &sc);
				scissorChanged = TRUE;
			}
		} while (more);

		if (scissorChanged) {
			R128WaitFifo(ppdev, 2u);
			R128RegWrite(ppdev, R128_SC_TOP_LEFT, 0x00000000u);
			R128RegWrite(ppdev, R128_SC_BOTTOM_RIGHT, 0x1FFF1FFFu);
			R128Finish2dOp(pDst);
		}
	}

	if (prclExtra != NULL) {
		const RECTL *rc = prclExtra;
		while (rc->left != rc->right || rc->top != rc->bottom) {
			R128HwSolidFillRopClipped(pDst, pco, rc, foreColor, 0xF0u);
			rc++;
		}
	}

	return TRUE;
}
