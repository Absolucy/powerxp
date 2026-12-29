// ATI Rage 128 XP SP1 GDI drawing hooks: hardware-first pure-VRAM primary + offscreen DFBs,
// with zero full-screen shadow buffer and compact banded RAM punts only for unsupported ops.
#include "r128disp.h"

static const BYTE s_MixToRop3[16] = {
	0x00u, // R2_BLACK
	0x05u, // R2_NOTMERGEPEN
	0x0Au, // R2_MASKNOTPEN
	0x0Fu, // R2_NOTCOPYPEN
	0x50u, // R2_MASKPENNOT
	0x55u, // R2_NOT
	0x5Au, // R2_XORPEN
	0x5Fu, // R2_NOTMASKPEN
	0xA0u, // R2_MASKPEN
	0xA5u, // R2_NOTXORPEN
	0xAAu, // R2_NOP
	0xAFu, // R2_MERGENOTPEN
	0xF0u, // R2_COPYPEN
	0xF5u, // R2_MERGEPENNOT
	0xFAu, // R2_MERGEPEN
	0xFFu  // R2_WHITE
};

static ULONG
R128MixToRop3(
	MIX mix
	)
{
	ULONG fg = (mix & 0xFFu);
	if (fg < 1u || fg > 16u) {
		return 0xF0u;
	}
	return (ULONG)s_MixToRop3[fg - 1u];
}

static BOOL
R128CanHwFillRop(
	PR128_PDEV ppdev,
	ULONG      rop3
	)
{
	if (!ppdev->bAccelBasic) {
		return FALSE;
	}
	if (ppdev->bAccelFull) {
		return TRUE;
	}
	return (rop3 == 0xF0u || rop3 == 0x00u || rop3 == 0xFFu);
}

static BOOL
R128CanHwBlitRop(
	PR128_PDEV ppdev,
	ULONG      rop3,
	BOOL       useSolidBrush
	)
{
	if (!ppdev->bAccelBasic) {
		return FALSE;
	}
	if (ppdev->bAccelFull) {
		return TRUE;
	}
	return (!useSolidBrush && rop3 == 0xCCu);
}

static PR128_RBRUSH
R128GetRealizedBrush(
	BRUSHOBJ *pbo
	)
{
	if (pbo == NULL || pbo->iSolidColor != 0xFFFFFFFFu) {
		return NULL;
	}
	if (pbo->pvRbrush != NULL) {
		return (PR128_RBRUSH)pbo->pvRbrush;
	}
	return (PR128_RBRUSH)BRUSHOBJ_pvGetRbrush(pbo);
}

static BOOL
R128ComputePuntBounds(
	PR128_SURF   pSurf,
	CLIPOBJ     *pco,
	const RECTL *prclOp,
	RECTL       *pOut
	)
{
	RECTL rc;
	if (prclOp != NULL) {
		if (!R128ClampToSurf(pSurf, prclOp, &rc)) {
			return FALSE;
		}
	} else {
		rc.left = 0;
		rc.top = 0;
		rc.right = (LONG)pSurf->cx;
		rc.bottom = (LONG)pSurf->cy;
	}
	if (pco != NULL && pco->iDComplexity != DC_TRIVIAL) {
		if (!R128IntersectRect(&rc, &pco->rclBounds, &rc)) {
			return FALSE;
		}
	}
	*pOut = rc;
	return TRUE;
}

static BOOL
R128RopNeedsDst(
	ULONG rop4
	)
{
	ULONG fg = rop4 & 0xFFu;
	ULONG bg = (rop4 >> 8) & 0xFFu;
	BOOL fgReadsDst = (((fg >> 1) & 0x55u) != (fg & 0x55u));
	BOOL bgReadsDst = (((bg >> 1) & 0x55u) != (bg & 0x55u));
	return (fgReadsDst || bgReadsDst);
}

// Banded RAM <-> VRAM copy with format conversion / XLATEOBJ (avoids allocating full-rect buffers).
static BOOL
R128CopyRamToVramTranslated(
	PR128_SURF pDst,
	SURFOBJ   *psoSrc,
	CLIPOBJ   *pco,
	XLATEOBJ  *pxlo,
	RECTL     *prclDst,
	POINTL    *pptlSrc
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	RECTL bounds;
	LONG maxRows, y;

	if (!R128ComputePuntBounds(pDst, pco, prclDst, &bounds)) {
		return TRUE;
	}

	maxRows = (LONG)(R128_SCRATCH_BYTES / (ULONG)pDst->lDelta);
	if (maxRows < 1) {
		maxRows = 1;
	}

	for (y = bounds.top; y < bounds.bottom; y += maxRows) {
		RECTL band = bounds;
		RECTL subDst;
		POINTL subSrc;
		R128_PUNT puntDst;
		CLIPOBJ *pcoEng;
		BOOL ok;

		band.top = y;
		if (band.top + maxRows < bounds.bottom) {
			band.bottom = band.top + maxRows;
		}

		subDst = band;
		subSrc.x = pptlSrc->x + (band.left - prclDst->left);
		subSrc.y = pptlSrc->y + (band.top - prclDst->top);

		if (!R128PuntBegin(pDst, &band, FALSE, FALSE, &puntDst)) {
			return FALSE;
		}
		pcoEng = R128SetupPuntClip(ppdev, &puntDst.rc);
		ok = EngCopyBits(puntDst.psoTmp, psoSrc, pcoEng, pxlo, &subDst, &subSrc);
		puntDst.bModified = ok;
		R128PuntEnd(&puntDst, pco);
		if (!ok) {
			return FALSE;
		}
	}
	return TRUE;
}

static BOOL
R128CopyVramToRamTranslated(
	SURFOBJ   *psoDst,
	PR128_SURF pSrc,
	CLIPOBJ   *pco,
	XLATEOBJ  *pxlo,
	RECTL     *prclDst,
	POINTL    *pptlSrc
	)
{
	PR128_PDEV ppdev = pSrc->ppdev;
	RECTL dstClip = *prclDst;
	LONG maxRows, y;

	if (pco != NULL && pco->iDComplexity != DC_TRIVIAL) {
		if (!R128IntersectRect(&dstClip, &pco->rclBounds, &dstClip)) {
			return TRUE;
		}
	}
	if (dstClip.left >= dstClip.right || dstClip.top >= dstClip.bottom) {
		return TRUE;
	}

	maxRows = (LONG)(R128_SCRATCH_BYTES / (ULONG)pSrc->lDelta);
	if (maxRows < 1) {
		maxRows = 1;
	}

	for (y = dstClip.top; y < dstClip.bottom; y += maxRows) {
		RECTL subDst = dstClip;
		POINTL subSrc;
		RECTL srcBand;
		R128_PUNT puntSrc;
		BOOL ok;

		subDst.top = y;
		if (subDst.top + maxRows < dstClip.bottom) {
			subDst.bottom = subDst.top + maxRows;
		}
		subSrc.x = pptlSrc->x + (subDst.left - prclDst->left);
		subSrc.y = pptlSrc->y + (subDst.top - prclDst->top);

		srcBand.left = subSrc.x;
		srcBand.top = subSrc.y;
		srcBand.right = subSrc.x + (subDst.right - subDst.left);
		srcBand.bottom = subSrc.y + (subDst.bottom - subDst.top);

		if (!R128PuntBegin(pSrc, &srcBand, TRUE, TRUE, &puntSrc)) {
			return FALSE;
		}
		ok = EngCopyBits(psoDst, puntSrc.psoTmp, pco, pxlo, &subDst, &subSrc);
		R128PuntEnd(&puntSrc, NULL);
		if (!ok) {
			return FALSE;
		}
	}
	return TRUE;
}

BOOL APIENTRY
DrvRealizeBrush(
	BRUSHOBJ *pbo,
	SURFOBJ  *psoTarget,
	SURFOBJ  *psoPattern,
	SURFOBJ  *psoMask,
	XLATEOBJ *pxlo,
	ULONG     iHatch
	)
{
	PR128_RBRUSH prb;
	BYTE pat[8];
	ULONG foreColor = 0, backColor = 0;
	const BYTE *src;
	LONG delta, row;

	(VOID)psoTarget;
	(VOID)psoMask;
	(VOID)iHatch;

	if (pbo == NULL || psoPattern == NULL ||
	    psoPattern->sizlBitmap.cx != 8 || psoPattern->sizlBitmap.cy != 8 ||
	    psoPattern->pvScan0 == NULL) {
		return FALSE;
	}

	src = (const BYTE *)psoPattern->pvScan0;
	delta = psoPattern->lDelta;

	if (psoPattern->iBitmapFormat == BMF_1BPP) {
		if (pxlo != NULL) {
			backColor = XLATEOBJ_iXlate(pxlo, 0u);
			foreColor = XLATEOBJ_iXlate(pxlo, 1u);
		} else {
			backColor = 0x00000000u;
			foreColor = 0xFFFFFFFFu;
		}
		for (row = 0; row < 8; row++) {
			pat[row] = *src;
			src += delta;
		}
	} else if (psoPattern->iBitmapFormat == BMF_8BPP ||
	           psoPattern->iBitmapFormat == BMF_16BPP ||
	           psoPattern->iBitmapFormat == BMF_32BPP) {
		BOOL haveC0 = FALSE, haveC1 = FALSE;
		BOOL needXlate = (pxlo != NULL && (pxlo->flXlate & XO_TRIVIAL) == 0);
		ULONG c0 = 0, c1 = 0;

		for (row = 0; row < 8; row++) {
			BYTE bits = 0;
			LONG col;
			for (col = 0; col < 8; col++) {
				ULONG pix;
				if (psoPattern->iBitmapFormat == BMF_32BPP) {
					pix = ((const ULONG *)src)[col];
				} else if (psoPattern->iBitmapFormat == BMF_16BPP) {
					pix = ((const USHORT *)src)[col];
				} else {
					pix = src[col];
				}
				if (needXlate) {
					pix = XLATEOBJ_iXlate(pxlo, pix);
				}
				if (!haveC0) {
					c0 = pix;
					haveC0 = TRUE;
				} else if (pix != c0) {
					if (!haveC1) {
						c1 = pix;
						haveC1 = TRUE;
					} else if (pix != c1) {
						return FALSE;
					}
					bits |= (BYTE)(0x80u >> col);
				}
			}
			pat[row] = bits;
			src += delta;
		}
		backColor = c0;
		foreColor = haveC1 ? c1 : c0;
	} else {
		return FALSE;
	}

	prb = (PR128_RBRUSH)BRUSHOBJ_pvAllocRbrush(pbo, sizeof(R128_RBRUSH));
	if (prb == NULL) {
		return FALSE;
	}

	prb->ulForeColor = foreColor;
	prb->ulBackColor = backColor;
	memcpy(prb->ajPattern, pat, 8);
	return TRUE;
}

static VOID
R128PathDirtyRect(
	PR128_SURF pSurf,
	PATHOBJ   *ppo,
	CLIPOBJ   *pco,
	LINEATTRS *pla,
	RECTL     *out
	)
{
	RECTFX rcfx;
	LONG pad = 4;

	if (pla != NULL) {
		if ((pla->fl & LA_GEOMETRIC) != 0) {
			if (pco != NULL && pco->iDComplexity != DC_TRIVIAL) {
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

	if (pco != NULL && pco->iDComplexity != DC_TRIVIAL) {
		if (out->left < pco->rclBounds.left) out->left = pco->rclBounds.left;
		if (out->top < pco->rclBounds.top) out->top = pco->rclBounds.top;
		if (out->right > pco->rclBounds.right) out->right = pco->rclBounds.right;
		if (out->bottom > pco->rclBounds.bottom) out->bottom = pco->rclBounds.bottom;
	}
	(VOID)pSurf;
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
	PR128_SURF pDst = NULL, pSrc = NULL;
	SURFOBJ *dst = R128ResolveSurf(psoDst, &pDst);
	SURFOBJ *src = R128ResolveSurf(psoSrc, &pSrc);
	BOOL trivialXlate = (pxlo == NULL || (pxlo->flXlate & XO_TRIVIAL) != 0);

	if (pDst == NULL && pSrc == NULL) {
		return EngCopyBits(dst, src, pco, pxlo, prclDst, pptlSrc);
	}

	if (prclDst == NULL || pptlSrc == NULL) {
		return FALSE;
	}

	// VRAM -> VRAM (Screen<->Screen, DFB->Screen, Screen->DFB, DFB->DFB): pure hardware!
	if (pDst != NULL && pSrc != NULL) {
		PR128_PDEV ppdev = pDst->ppdev;
		if (trivialXlate && R128CanHwBlitRop(ppdev, 0xCCu, FALSE)) {
			RECTL rc;
			if (!R128ClampToSurf(pDst, prclDst, &rc)) {
				return TRUE;
			}
			{
				LONG offX = pptlSrc->x - prclDst->left;
				LONG offY = pptlSrc->y - prclDst->top;
				if (rc.left + offX >= 0 && rc.top + offY >= 0 &&
				    rc.right + offX <= (LONG)pSrc->cx && rc.bottom + offY <= (LONG)pSrc->cy) {
					R128HwVramBlitRopClipped(pDst, pSrc, pco, prclDst, pptlSrc, 0xCCu, 0u, FALSE);
					return TRUE;
				}
			}
		}
		// Fallback VRAM -> VRAM (e.g. non-trivial palette xlate or accel disabled).
		{
			RECTL dstBounds, srcBounds;
			R128_PUNT puntSrc, puntDst;
			CLIPOBJ *pcoEng;
			BOOL ok;
			if (!R128ComputePuntBounds(pDst, pco, prclDst, &dstBounds)) {
				return TRUE;
			}
			srcBounds.left = pptlSrc->x + (dstBounds.left - prclDst->left);
			srcBounds.top = pptlSrc->y + (dstBounds.top - prclDst->top);
			srcBounds.right = srcBounds.left + (dstBounds.right - dstBounds.left);
			srcBounds.bottom = srcBounds.top + (dstBounds.bottom - dstBounds.top);
			if (!R128PuntBegin(pSrc, &srcBounds, TRUE, TRUE, &puntSrc)) {
				return FALSE;
			}
			if (!R128PuntBegin(pDst, &dstBounds, FALSE, FALSE, &puntDst)) {
				R128PuntEnd(&puntSrc, NULL);
				return FALSE;
			}
			pcoEng = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
			ok = EngCopyBits(puntDst.psoTmp, puntSrc.psoTmp, pcoEng, pxlo, prclDst, pptlSrc);
			puntDst.bModified = ok;
			R128PuntEnd(&puntDst, pco);
			R128PuntEnd(&puntSrc, NULL);
			return ok;
		}
	}

	// RAM -> VRAM: direct write-combined upload if format matches & xlate is trivial.
	if (pDst != NULL) {
		PR128_PDEV ppdev = pDst->ppdev;
		if (trivialXlate && src->iBitmapFormat == ppdev->ulBitmapFormat && src->pvScan0 != NULL) {
			LONG originX = prclDst->left - pptlSrc->x;
			LONG originY = prclDst->top - pptlSrc->y;
			R128UploadRectClipped(pDst, pco, prclDst, (const BYTE *)src->pvScan0, src->lDelta, originX, originY);
			return TRUE;
		}
		return R128CopyRamToVramTranslated(pDst, src, pco, pxlo, prclDst, pptlSrc);
	}

	// VRAM -> RAM: direct un-munged readback if format matches, trivial xlate, and simple clip.
	{
		PR128_PDEV ppdev = pSrc->ppdev;
		if (trivialXlate && dst->iBitmapFormat == ppdev->ulBitmapFormat && dst->pvScan0 != NULL &&
		    (pco == NULL || pco->iDComplexity == DC_TRIVIAL || pco->iDComplexity == DC_RECT)) {
			RECTL dstRc = *prclDst;
			RECTL srcRc;
			if (pco != NULL && pco->iDComplexity == DC_RECT) {
				if (!R128IntersectRect(&dstRc, &pco->rclBounds, &dstRc)) {
					return TRUE;
				}
			}
			if (dstRc.left < 0) dstRc.left = 0;
			if (dstRc.top < 0) dstRc.top = 0;
			if (dstRc.right > dst->sizlBitmap.cx) dstRc.right = dst->sizlBitmap.cx;
			if (dstRc.bottom > dst->sizlBitmap.cy) dstRc.bottom = dst->sizlBitmap.cy;
			if (dstRc.left >= dstRc.right || dstRc.top >= dstRc.bottom) {
				return TRUE;
			}
			srcRc.left = pptlSrc->x + (dstRc.left - prclDst->left);
			srcRc.top = pptlSrc->y + (dstRc.top - prclDst->top);
			srcRc.right = srcRc.left + (dstRc.right - dstRc.left);
			srcRc.bottom = srcRc.top + (dstRc.bottom - dstRc.top);
			R128ReadbackRectRaw(
				pSrc, &srcRc, (BYTE *)dst->pvScan0, dst->lDelta,
				pptlSrc->x - prclDst->left, pptlSrc->y - prclDst->top);
			return TRUE;
		}
		return R128CopyVramToRamTranslated(dst, pSrc, pco, pxlo, prclDst, pptlSrc);
	}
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
	PR128_SURF pDst = NULL, pSrc = NULL;
	SURFOBJ *dst = R128ResolveSurf(psoDst, &pDst);
	SURFOBJ *src = R128ResolveSurf(psoSrc, &pSrc);
	BOOL trivialXlate = (pxlo == NULL || (pxlo->flXlate & XO_TRIVIAL) != 0);

	if (pDst == NULL && pSrc == NULL) {
		return EngBitBlt(dst, src, psoMask, pco, pxlo, prclDst, pptlSrc, pptlMask, pbo, pptlBrush, rop4);
	}

	// Fast hardware paths when destination is in VRAM and there is no mask.
	if (pDst != NULL && psoMask == NULL && (rop4 & 0xFFu) == ((rop4 >> 8) & 0xFFu)) {
		PR128_PDEV ppdev = pDst->ppdev;
		ULONG rop3 = rop4 & 0xFFu;
		BOOL usesSrc = (((rop3 >> 2) & 0x33u) != (rop3 & 0x33u));
		BOOL usesPat = (((rop3 >> 4) & 0x0Fu) != (rop3 & 0x0Fu));

		if (rop3 == 0xAAu) {
			return TRUE;
		}

		if (!usesSrc) {
			if (!usesPat && R128CanHwFillRop(ppdev, rop3)) {
				R128HwSolidFillRopClipped(pDst, pco, prclDst, 0u, rop3);
				return TRUE;
			}
			if (pbo != NULL && pbo->iSolidColor != 0xFFFFFFFFu && R128CanHwFillRop(ppdev, rop3)) {
				R128HwSolidFillRopClipped(pDst, pco, prclDst, pbo->iSolidColor, rop3);
				return TRUE;
			}
			if (pbo != NULL && ppdev->bAccelFull) {
				PR128_RBRUSH prb = R128GetRealizedBrush(pbo);
				if (prb != NULL) {
					R128HwMonoPatternFillClipped(pDst, pco, prclDst, prb, pptlBrush, rop3);
					return TRUE;
				}
			}
		} else if (rop3 == 0xCCu && pptlSrc != NULL && src != NULL) {
			// Plain SRCCOPY delegates to DrvCopyBits (HW VRAM->VRAM or fast WC upload).
			return DrvCopyBits(psoDst, psoSrc, pco, pxlo, prclDst, pptlSrc);
		} else if (pSrc != NULL && pptlSrc != NULL && trivialXlate) {
			RECTL rc;
			if (!R128ClampToSurf(pDst, prclDst, &rc)) {
				return TRUE;
			}
			{
				LONG offX = pptlSrc->x - prclDst->left;
				LONG offY = pptlSrc->y - prclDst->top;
				if (rc.left + offX >= 0 && rc.top + offY >= 0 &&
				    rc.right + offX <= (LONG)pSrc->cx && rc.bottom + offY <= (LONG)pSrc->cy) {
					if (!usesPat && R128CanHwBlitRop(ppdev, rop3, FALSE)) {
						R128HwVramBlitRopClipped(pDst, pSrc, pco, prclDst, pptlSrc, rop3, 0u, FALSE);
						return TRUE;
					}
					if (pbo != NULL && pbo->iSolidColor != 0xFFFFFFFFu && R128CanHwBlitRop(ppdev, rop3, TRUE)) {
						R128HwVramBlitRopClipped(pDst, pSrc, pco, prclDst, pptlSrc, rop3, pbo->iSolidColor, TRUE);
						return TRUE;
					}
				}
			}
		}
	}

	// Plain SRCCOPY from VRAM -> RAM delegates to fast readback path.
	if (pDst == NULL && pSrc != NULL && psoMask == NULL && rop4 == 0xCCCCu && pptlSrc != NULL) {
		return DrvCopyBits(psoDst, psoSrc, pco, pxlo, prclDst, pptlSrc);
	}

	// General banded punt for masks, complex ROPs, or non-hardware patterns.
	{
		R128_PUNT puntDst, puntSrc;
		SURFOBJ *engDst = dst;
		SURFOBJ *engSrc = src;
		CLIPOBJ *engPco = pco;
		RECTL dstBounds;
		BOOL hasPuntDst = FALSE, hasPuntSrc = FALSE, ok;

		if (pDst != NULL) {
			if (!R128ComputePuntBounds(pDst, pco, prclDst, &dstBounds)) {
				return TRUE;
			}
		} else {
			dstBounds = *prclDst;
			if (pco != NULL && pco->iDComplexity != DC_TRIVIAL) {
				if (!R128IntersectRect(&dstBounds, &pco->rclBounds, &dstBounds)) {
					return TRUE;
				}
			}
		}

		// Read back source first if source is in VRAM (safe even when pSrc == pDst).
		if (pSrc != NULL && pptlSrc != NULL) {
			RECTL srcBounds;
			srcBounds.left = pptlSrc->x + (dstBounds.left - prclDst->left);
			srcBounds.top = pptlSrc->y + (dstBounds.top - prclDst->top);
			srcBounds.right = srcBounds.left + (dstBounds.right - dstBounds.left);
			srcBounds.bottom = srcBounds.top + (dstBounds.bottom - dstBounds.top);
			if (!R128PuntBegin(pSrc, &srcBounds, TRUE, TRUE, &puntSrc)) {
				return FALSE;
			}
			engSrc = puntSrc.psoTmp;
			hasPuntSrc = TRUE;
		}

		if (pDst != NULL) {
			BOOL needDst = (psoMask != NULL || R128RopNeedsDst(rop4));
			if (!R128PuntBegin(pDst, &dstBounds, needDst, FALSE, &puntDst)) {
				if (hasPuntSrc) R128PuntEnd(&puntSrc, NULL);
				return FALSE;
			}
			engDst = puntDst.psoTmp;
			engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
			hasPuntDst = TRUE;
		}

		ok = EngBitBlt(engDst, engSrc, psoMask, engPco, pxlo, prclDst, pptlSrc, pptlMask, pbo, pptlBrush, rop4);
		if (hasPuntDst) {
			puntDst.bModified = ok;
			R128PuntEnd(&puntDst, pco);
		}
		if (hasPuntSrc) {
			R128PuntEnd(&puntSrc, NULL);
		}
		return ok;
	}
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
	PR128_SURF pDst = NULL;
	SURFOBJ *dst = R128ResolveSurf(pso, &pDst);

	if (pDst == NULL) {
		return EngPaint(dst, pco, pbo, pptlBrushOrg, mix);
	}
	if (pco == NULL) {
		return TRUE;
	}

	if ((mix & 0xFFu) == ((mix >> 8) & 0xFFu)) {
		PR128_PDEV ppdev = pDst->ppdev;
		ULONG rop3 = R128MixToRop3(mix);
		BOOL usesPat = (((rop3 >> 4) & 0x0Fu) != (rop3 & 0x0Fu));

		if (rop3 == 0xAAu) {
			return TRUE;
		}
		if (!usesPat && R128CanHwFillRop(ppdev, rop3)) {
			R128HwSolidFillRopClipped(pDst, pco, &pco->rclBounds, 0u, rop3);
			return TRUE;
		}
		if (pbo != NULL && pbo->iSolidColor != 0xFFFFFFFFu && R128CanHwFillRop(ppdev, rop3)) {
			R128HwSolidFillRopClipped(pDst, pco, &pco->rclBounds, pbo->iSolidColor, rop3);
			return TRUE;
		}
		if (pbo != NULL && ppdev->bAccelFull) {
			PR128_RBRUSH prb = R128GetRealizedBrush(pbo);
			if (prb != NULL) {
				R128HwMonoPatternFillClipped(pDst, pco, &pco->rclBounds, prb, pptlBrushOrg, rop3);
				return TRUE;
			}
		}
	}

	{
		RECTL bounds;
		R128_PUNT puntDst;
		CLIPOBJ *engPco;
		BOOL ok;
		ULONG fgRop = R128MixToRop3(mix);
		BOOL needDst = (((fgRop >> 1) & 0x55u) != (fgRop & 0x55u)) ||
		               ((mix & 0xFFu) != ((mix >> 8) & 0xFFu));

		if (!R128ComputePuntBounds(pDst, pco, &pco->rclBounds, &bounds)) {
			return TRUE;
		}
		if (!R128PuntBegin(pDst, &bounds, needDst, FALSE, &puntDst)) {
			return FALSE;
		}
		engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
		ok = EngPaint(puntDst.psoTmp, engPco, pbo, pptlBrushOrg, mix);
		puntDst.bModified = ok;
		R128PuntEnd(&puntDst, pco);
		return ok;
	}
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
	PR128_SURF pDst = NULL;
	SURFOBJ *dst = R128ResolveSurf(pso, &pDst);
	BOOL isMonoFont;

	if (pDst == NULL) {
		return EngTextOut(dst, pstro, pfo, pco, prclExtra, prclOpaque, pboFore, pboOpaque, pptlOrg, mix);
	}

	// Hardware HOST_DATA monochrome glyph expansion on real silicon (zero CPU shadow draw).
	isMonoFont = (pfo == NULL ||
	              (pfo->flFontType & (FO_GRAY16 | FO_CLEARTYPE_X | FO_CLEARTYPE_Y | FO_CLEARTYPENATURAL_X)) == 0);
	if (pDst->ppdev->bAccelFull && isMonoFont &&
	    (mix & 0xFFFFu) == ((R2_COPYPEN << 8) | R2_COPYPEN) &&
	    pboFore != NULL && pboFore->iSolidColor != 0xFFFFFFFFu &&
	    (prclOpaque == NULL || (pboOpaque != NULL && pboOpaque->iSolidColor != 0xFFFFFFFFu))) {
		ULONG opaqueColor = (prclOpaque != NULL) ? pboOpaque->iSolidColor : 0u;
		if (R128HwTextOut(pDst, pstro, pco, prclOpaque, prclExtra, pboFore->iSolidColor, opaqueColor)) {
			return TRUE;
		}
	}

	// Banded punt for grayscale/ClearType text, complex clip, or QEMU.
	{
		RECTL dirty = { 0, 0, 0, 0 };
		BOOL haveDirty = FALSE;
		RECTL bounds;
		R128_PUNT puntDst;
		CLIPOBJ *engPco;
		BOOL ok;

		if (prclOpaque != NULL) {
			dirty = *prclOpaque;
			haveDirty = TRUE;
		}
		if (pstro != NULL && pstro->rclBkGround.left < pstro->rclBkGround.right &&
		    pstro->rclBkGround.top < pstro->rclBkGround.bottom) {
			if (!haveDirty) {
				dirty = pstro->rclBkGround;
				haveDirty = TRUE;
			} else {
				if (pstro->rclBkGround.left < dirty.left) dirty.left = pstro->rclBkGround.left;
				if (pstro->rclBkGround.top < dirty.top) dirty.top = pstro->rclBkGround.top;
				if (pstro->rclBkGround.right > dirty.right) dirty.right = pstro->rclBkGround.right;
				if (pstro->rclBkGround.bottom > dirty.bottom) dirty.bottom = pstro->rclBkGround.bottom;
			}
		}
		if (prclExtra != NULL) {
			const RECTL *rc = prclExtra;
			while (rc->left != rc->right || rc->top != rc->bottom) {
				if (!haveDirty) {
					dirty = *rc;
					haveDirty = TRUE;
				} else {
					if (rc->left < dirty.left) dirty.left = rc->left;
					if (rc->top < dirty.top) dirty.top = rc->top;
					if (rc->right > dirty.right) dirty.right = rc->right;
					if (rc->bottom > dirty.bottom) dirty.bottom = rc->bottom;
				}
				rc++;
			}
		}
		if (!haveDirty) {
			return TRUE;
		}
		// Pad slightly for overhanging italic/ClearType glyphs.
		dirty.left -= 4;
		dirty.top -= 2;
		dirty.right += 4;
		dirty.bottom += 2;

		if (!R128ComputePuntBounds(pDst, pco, &dirty, &bounds)) {
			return TRUE;
		}
		{
			// Skip readback when prclOpaque fully covers the text band with a solid opaque background.
			BOOL needReadback = TRUE;
			if (prclOpaque != NULL && pboOpaque != NULL && pboOpaque->iSolidColor != 0xFFFFFFFFu &&
			    prclOpaque->left <= bounds.left && prclOpaque->top <= bounds.top &&
			    prclOpaque->right >= bounds.right && prclOpaque->bottom >= bounds.bottom &&
			    (mix & 0xFFFFu) == ((R2_COPYPEN << 8) | R2_COPYPEN)) {
				needReadback = FALSE;
			}
			if (!R128PuntBegin(pDst, &bounds, needReadback, FALSE, &puntDst)) {
				return FALSE;
			}
		}
		engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
		ok = EngTextOut(puntDst.psoTmp, pstro, pfo, engPco, prclExtra, prclOpaque, pboFore, pboOpaque, pptlOrg, mix);
		puntDst.bModified = ok;
		R128PuntEnd(&puntDst, pco);
		return ok;
	}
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
	PR128_SURF pDst = NULL;
	SURFOBJ *dst = R128ResolveSurf(pso, &pDst);
	RECTL dirty, bounds;
	R128_PUNT puntDst;
	CLIPOBJ *engPco;
	BOOL ok;

	if (pDst == NULL) {
		return EngStrokePath(dst, ppo, pco, pxo, pbo, pptlBrushOrg, plineattrs, mix);
	}

	R128PathDirtyRect(pDst, ppo, pco, plineattrs, &dirty);
	if (!R128ComputePuntBounds(pDst, pco, &dirty, &bounds)) {
		return TRUE;
	}
	if (!R128PuntBegin(pDst, &bounds, TRUE, FALSE, &puntDst)) {
		return FALSE;
	}
	engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
	ok = EngStrokePath(puntDst.psoTmp, ppo, engPco, pxo, pbo, pptlBrushOrg, plineattrs, mix);
	puntDst.bModified = ok;
	R128PuntEnd(&puntDst, pco);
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
	PR128_SURF pDst = NULL;
	SURFOBJ *dst = R128ResolveSurf(pso, &pDst);
	RECTL dirty, bounds;
	R128_PUNT puntDst;
	CLIPOBJ *engPco;
	BOOL ok;

	if (pDst == NULL) {
		return EngFillPath(dst, ppo, pco, pbo, pptlBrushOrg, mix, flOptions);
	}

	R128PathDirtyRect(pDst, ppo, pco, NULL, &dirty);
	if (!R128ComputePuntBounds(pDst, pco, &dirty, &bounds)) {
		return TRUE;
	}
	if (!R128PuntBegin(pDst, &bounds, TRUE, FALSE, &puntDst)) {
		return FALSE;
	}
	engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
	ok = EngFillPath(puntDst.psoTmp, ppo, engPco, pbo, pptlBrushOrg, mix, flOptions);
	puntDst.bModified = ok;
	R128PuntEnd(&puntDst, pco);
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
	PR128_SURF pDst = NULL;
	SURFOBJ *dst = R128ResolveSurf(pso, &pDst);
	RECTL dirty, bounds;
	R128_PUNT puntDst;
	CLIPOBJ *engPco;
	BOOL ok;

	if (pDst == NULL) {
		return EngStrokeAndFillPath(
			dst, ppo, pco, pxo, pboStroke, plineattrs, pboFill, pptlBrushOrg, mixFill, flOptions);
	}

	R128PathDirtyRect(pDst, ppo, pco, plineattrs, &dirty);
	if (!R128ComputePuntBounds(pDst, pco, &dirty, &bounds)) {
		return TRUE;
	}
	if (!R128PuntBegin(pDst, &bounds, TRUE, FALSE, &puntDst)) {
		return FALSE;
	}
	engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
	ok = EngStrokeAndFillPath(
		puntDst.psoTmp, ppo, engPco, pxo, pboStroke, plineattrs, pboFill, pptlBrushOrg, mixFill, flOptions);
	puntDst.bModified = ok;
	R128PuntEnd(&puntDst, pco);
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
	PR128_SURF pDst = NULL;
	SURFOBJ *dst = R128ResolveSurf(pso, &pDst);

	if (pDst == NULL) {
		return EngLineTo(dst, pco, pbo, x1, y1, x2, y2, prclBounds, mix);
	}

	if ((mix & 0xFFu) == ((mix >> 8) & 0xFFu)) {
		PR128_PDEV ppdev = pDst->ppdev;
		ULONG rop3 = R128MixToRop3(mix);
		BOOL usesPat = (((rop3 >> 4) & 0x0Fu) != (rop3 & 0x0Fu));
		if (rop3 == 0xAAu) {
			return TRUE;
		}
		if (!usesPat || (pbo != NULL && pbo->iSolidColor != 0xFFFFFFFFu)) {
			ULONG color = usesPat ? pbo->iSolidColor : 0u;
			if ((x1 == x2 || y1 == y2) && R128CanHwFillRop(ppdev, rop3)) {
				RECTL lineRc;
				if (y1 == y2) {
					if (x1 < x2) { lineRc.left = x1; lineRc.right = x2; }
					else         { lineRc.left = x2 + 1; lineRc.right = x1 + 1; }
					lineRc.top = y1;
					lineRc.bottom = y1 + 1;
				} else {
					if (y1 < y2) { lineRc.top = y1; lineRc.bottom = y2; }
					else         { lineRc.top = y2 + 1; lineRc.bottom = y1 + 1; }
					lineRc.left = x1;
					lineRc.right = x1 + 1;
				}
				if (lineRc.left < lineRc.right && lineRc.top < lineRc.bottom) {
					R128HwSolidFillRopClipped(pDst, pco, &lineRc, color, rop3);
				}
				return TRUE;
			}
			if (x1 != x2 && y1 != y2 && R128HwLineClipped(pDst, pco, x1, y1, x2, y2, color, rop3)) {
				return TRUE;
			}
		}
	}

	{
		RECTL rc, bounds;
		R128_PUNT puntDst;
		CLIPOBJ *engPco;
		BOOL ok;

		if (prclBounds != NULL) {
			rc = *prclBounds;
		} else {
			rc.left = (x1 < x2 ? x1 : x2);
			rc.right = (x1 > x2 ? x1 : x2) + 1;
			rc.top = (y1 < y2 ? y1 : y2);
			rc.bottom = (y1 > y2 ? y1 : y2) + 1;
		}
		if (!R128ComputePuntBounds(pDst, pco, &rc, &bounds)) {
			return TRUE;
		}
		if (!R128PuntBegin(pDst, &bounds, TRUE, FALSE, &puntDst)) {
			return FALSE;
		}
		engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
		ok = EngLineTo(puntDst.psoTmp, engPco, pbo, x1, y1, x2, y2, prclBounds, mix);
		puntDst.bModified = ok;
		R128PuntEnd(&puntDst, pco);
		return ok;
	}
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
	PR128_SURF pDst = NULL, pSrc = NULL;
	SURFOBJ *dst = R128ResolveSurf(psoDst, &pDst);
	SURFOBJ *src = R128ResolveSurf(psoSrc, &pSrc);
	BOOL trivialXlate = (pxlo == NULL || (pxlo->flXlate & XO_TRIVIAL) != 0);

	if (pDst == NULL && pSrc == NULL) {
		return EngStretchBlt(dst, src, psoMask, pco, pxlo, pca, pptlHTOrg, prclDst, prclSrc, pptlMask, iMode);
	}

	if (pDst != NULL && psoMask == NULL && trivialXlate && prclDst != NULL && prclSrc != NULL) {
		// 1:1 non-flipped stretch is just a plain CopyBits!
		if ((prclDst->right - prclDst->left) == (prclSrc->right - prclSrc->left) &&
		    (prclDst->bottom - prclDst->top) == (prclSrc->bottom - prclSrc->top) &&
		    prclDst->left < prclDst->right && prclDst->top < prclDst->bottom) {
			POINTL ptSrc = { prclSrc->left, prclSrc->top };
			return DrvCopyBits(psoDst, psoSrc, pco, pxlo, prclDst, &ptSrc);
		}
		if (pDst->ppdev->bCce3d &&
		    R128Hw3dStretchBlt(pDst, src, pSrc, pco, prclDst, prclSrc, (iMode == HALFTONE))) {
			return TRUE;
		}
	}

	{
		R128_PUNT puntDst, puntSrc;
		SURFOBJ *engDst = dst, *engSrc = src;
		CLIPOBJ *engPco = pco;
		RECTL dstBounds;
		BOOL hasPuntDst = FALSE, hasPuntSrc = FALSE, ok;

		if (pDst != NULL) {
			if (!R128ComputePuntBounds(pDst, pco, prclDst, &dstBounds)) {
				return TRUE;
			}
		}
		if (pSrc != NULL && prclSrc != NULL) {
			if (!R128PuntBegin(pSrc, prclSrc, TRUE, TRUE, &puntSrc)) {
				return FALSE;
			}
			engSrc = puntSrc.psoTmp;
			hasPuntSrc = TRUE;
		}
		if (pDst != NULL) {
			if (!R128PuntBegin(pDst, &dstBounds, (psoMask != NULL), FALSE, &puntDst)) {
				if (hasPuntSrc) R128PuntEnd(&puntSrc, NULL);
				return FALSE;
			}
			engDst = puntDst.psoTmp;
			engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
			hasPuntDst = TRUE;
		}
		ok = EngStretchBlt(engDst, engSrc, psoMask, engPco, pxlo, pca, pptlHTOrg, prclDst, prclSrc, pptlMask, iMode);
		if (hasPuntDst) {
			puntDst.bModified = ok;
			R128PuntEnd(&puntDst, pco);
		}
		if (hasPuntSrc) {
			R128PuntEnd(&puntSrc, NULL);
		}
		return ok;
	}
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
	PR128_SURF pDst = NULL, pSrc = NULL;
	SURFOBJ *dst = R128ResolveSurf(psoDst, &pDst);
	SURFOBJ *src = R128ResolveSurf(psoSrc, &pSrc);

	if (pDst == NULL && pSrc == NULL) {
		return EngStretchBltROP(dst, src, psoMask, pco, pxlo, pca, pptlHTOrg, prclDst, prclSrc, pptlMask, iMode, pbo, rop4);
	}
	if (psoMask == NULL && rop4 == 0xCCCCu) {
		return DrvStretchBlt(psoDst, psoSrc, NULL, pco, pxlo, pca, pptlHTOrg, prclDst, prclSrc, NULL, iMode);
	}

	{
		R128_PUNT puntDst, puntSrc;
		SURFOBJ *engDst = dst, *engSrc = src;
		CLIPOBJ *engPco = pco;
		RECTL dstBounds;
		BOOL hasPuntDst = FALSE, hasPuntSrc = FALSE, ok;

		if (pDst != NULL) {
			if (!R128ComputePuntBounds(pDst, pco, prclDst, &dstBounds)) {
				return TRUE;
			}
		}
		if (pSrc != NULL && prclSrc != NULL) {
			if (!R128PuntBegin(pSrc, prclSrc, TRUE, TRUE, &puntSrc)) {
				return FALSE;
			}
			engSrc = puntSrc.psoTmp;
			hasPuntSrc = TRUE;
		}
		if (pDst != NULL) {
			BOOL needDst = (psoMask != NULL || R128RopNeedsDst(rop4));
			if (!R128PuntBegin(pDst, &dstBounds, needDst, FALSE, &puntDst)) {
				if (hasPuntSrc) R128PuntEnd(&puntSrc, NULL);
				return FALSE;
			}
			engDst = puntDst.psoTmp;
			engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
			hasPuntDst = TRUE;
		}
		ok = EngStretchBltROP(engDst, engSrc, psoMask, engPco, pxlo, pca, pptlHTOrg, prclDst, prclSrc, pptlMask, iMode, pbo, rop4);
		if (hasPuntDst) {
			puntDst.bModified = ok;
			R128PuntEnd(&puntDst, pco);
		}
		if (hasPuntSrc) {
			R128PuntEnd(&puntSrc, NULL);
		}
		return ok;
	}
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
	PR128_SURF pDst = NULL, pSrc = NULL;
	SURFOBJ *dst = R128ResolveSurf(psoTrg, &pDst);
	SURFOBJ *src = R128ResolveSurf(psoSrc, &pSrc);
	R128_PUNT puntDst, puntSrc;
	SURFOBJ *engDst = dst, *engSrc = src;
	CLIPOBJ *engPco = pco;
	BOOL hasPuntDst = FALSE, hasPuntSrc = FALSE, ok;

	if (pDst == NULL && pSrc == NULL) {
		return EngPlgBlt(dst, src, psoMsk, pco, pxlo, pca, pptlBrushOrg, pptfx, prcl, pptl, iMode);
	}

	if (pSrc != NULL && prcl != NULL) {
		if (!R128PuntBegin(pSrc, prcl, TRUE, TRUE, &puntSrc)) {
			return FALSE;
		}
		engSrc = puntSrc.psoTmp;
		hasPuntSrc = TRUE;
	}
	if (pDst != NULL && pptfx != NULL) {
		FIX x3 = pptfx[1].x + pptfx[2].x - pptfx[0].x;
		FIX y3 = pptfx[1].y + pptfx[2].y - pptfx[0].y;
		FIX minX = pptfx[0].x, maxX = pptfx[0].x;
		FIX minY = pptfx[0].y, maxY = pptfx[0].y;
		RECTL rc, bounds;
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
		if (!R128ComputePuntBounds(pDst, pco, &rc, &bounds)) {
			if (hasPuntSrc) R128PuntEnd(&puntSrc, NULL);
			return TRUE;
		}
		if (!R128PuntBegin(pDst, &bounds, TRUE, FALSE, &puntDst)) {
			if (hasPuntSrc) R128PuntEnd(&puntSrc, NULL);
			return FALSE;
		}
		engDst = puntDst.psoTmp;
		engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
		hasPuntDst = TRUE;
	}

	ok = EngPlgBlt(engDst, engSrc, psoMsk, engPco, pxlo, pca, pptlBrushOrg, pptfx, prcl, pptl, iMode);
	if (hasPuntDst) {
		puntDst.bModified = ok;
		R128PuntEnd(&puntDst, pco);
	}
	if (hasPuntSrc) {
		R128PuntEnd(&puntSrc, NULL);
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
	PR128_SURF pDst = NULL;
	SURFOBJ *dst = R128ResolveSurf(psoDst, &pDst);

	if (pDst == NULL) {
		return EngGradientFill(dst, pco, pxlo, pVertex, nVertex, pMesh, nMesh, prclExtents, pptlDitherOrg, ulMode);
	}

	if (pDst->ppdev->bCce3d &&
	    R128Hw3dGradientFill(pDst, pco, pVertex, nVertex, pMesh, nMesh, prclExtents, ulMode)) {
		return TRUE;
	}

	{
		RECTL bounds;
		R128_PUNT puntDst;
		CLIPOBJ *engPco;
		BOOL ok;
		BOOL needReadback = (ulMode == GRADIENT_FILL_TRIANGLE);

		if (!R128ComputePuntBounds(pDst, pco, prclExtents, &bounds)) {
			return TRUE;
		}
		if (!R128PuntBegin(pDst, &bounds, needReadback, FALSE, &puntDst)) {
			return FALSE;
		}
		engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
		ok = EngGradientFill(puntDst.psoTmp, engPco, pxlo, pVertex, nVertex, pMesh, nMesh, prclExtents, pptlDitherOrg, ulMode);
		puntDst.bModified = ok;
		R128PuntEnd(&puntDst, pco);
		return ok;
	}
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
	PR128_SURF pDst = NULL, pSrc = NULL;
	SURFOBJ *dst = R128ResolveSurf(psoDst, &pDst);
	SURFOBJ *src = R128ResolveSurf(psoSrc, &pSrc);
	BOOL trivialXlate = (pxlo == NULL || (pxlo->flXlate & XO_TRIVIAL) != 0);

	if (pDst == NULL && pSrc == NULL) {
		return EngAlphaBlend(dst, src, pco, pxlo, prclDst, prclSrc, pBlendObj);
	}

	if (pDst != NULL && pBlendObj != NULL && trivialXlate && prclDst != NULL && prclSrc != NULL) {
		BLENDFUNCTION bf = pBlendObj->BlendFunction;
		// Opaque constant-alpha without per-pixel alpha is just a StretchBlt / CopyBits!
		if (bf.BlendOp == AC_SRC_OVER && bf.BlendFlags == 0 &&
		    (bf.AlphaFormat & AC_SRC_ALPHA) == 0 && bf.SourceConstantAlpha == 255) {
			return DrvStretchBlt(psoDst, psoSrc, NULL, pco, pxlo, NULL, NULL, prclDst, prclSrc, NULL, COLORONCOLOR);
		}
		if (pDst->ppdev->bCce3d &&
		    R128Hw3dAlphaBlend(pDst, src, pSrc, pco, prclDst, prclSrc, bf)) {
			return TRUE;
		}
	}

	{
		R128_PUNT puntDst, puntSrc;
		SURFOBJ *engDst = dst, *engSrc = src;
		CLIPOBJ *engPco = pco;
		RECTL dstBounds;
		BOOL hasPuntDst = FALSE, hasPuntSrc = FALSE, ok;

		if (pDst != NULL) {
			if (!R128ComputePuntBounds(pDst, pco, prclDst, &dstBounds)) {
				return TRUE;
			}
		}
		if (pSrc != NULL && prclSrc != NULL) {
			if (!R128PuntBegin(pSrc, prclSrc, TRUE, TRUE, &puntSrc)) {
				return FALSE;
			}
			engSrc = puntSrc.psoTmp;
			hasPuntSrc = TRUE;
		}
		if (pDst != NULL) {
			if (!R128PuntBegin(pDst, &dstBounds, TRUE, FALSE, &puntDst)) {
				if (hasPuntSrc) R128PuntEnd(&puntSrc, NULL);
				return FALSE;
			}
			engDst = puntDst.psoTmp;
			engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
			hasPuntDst = TRUE;
		}
		ok = EngAlphaBlend(engDst, engSrc, engPco, pxlo, prclDst, prclSrc, pBlendObj);
		if (hasPuntDst) {
			puntDst.bModified = ok;
			R128PuntEnd(&puntDst, pco);
		}
		if (hasPuntSrc) {
			R128PuntEnd(&puntSrc, NULL);
		}
		return ok;
	}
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
	PR128_SURF pDst = NULL, pSrc = NULL;
	SURFOBJ *dst = R128ResolveSurf(psoDst, &pDst);
	SURFOBJ *src = R128ResolveSurf(psoSrc, &pSrc);
	BOOL trivialXlate = (pxlo == NULL || (pxlo->flXlate & XO_TRIVIAL) != 0);

	if (pDst == NULL && pSrc == NULL) {
		return EngTransparentBlt(dst, src, pco, pxlo, prclDst, prclSrc, iTransColor, ulReserved);
	}

	// Hardware 2D source colorkey for 1:1 VRAM -> VRAM blits (real silicon / full R128).
	if (pDst != NULL && pSrc != NULL && pDst->ppdev->bAccelFull &&
	    trivialXlate && prclDst != NULL && prclSrc != NULL &&
	    (prclDst->right - prclDst->left) == (prclSrc->right - prclSrc->left) &&
	    (prclDst->bottom - prclDst->top) == (prclSrc->bottom - prclSrc->top)) {
		POINTL ptSrc = { prclSrc->left, prclSrc->top };
		if (R128HwTransparentBlitClipped(pDst, pSrc, pco, prclDst, &ptSrc, iTransColor)) {
			return TRUE;
		}
	}

	{
		R128_PUNT puntDst, puntSrc;
		SURFOBJ *engDst = dst, *engSrc = src;
		CLIPOBJ *engPco = pco;
		RECTL dstBounds;
		BOOL hasPuntDst = FALSE, hasPuntSrc = FALSE, ok;

		if (pDst != NULL) {
			if (!R128ComputePuntBounds(pDst, pco, prclDst, &dstBounds)) {
				return TRUE;
			}
		}
		if (pSrc != NULL && prclSrc != NULL) {
			if (!R128PuntBegin(pSrc, prclSrc, TRUE, TRUE, &puntSrc)) {
				return FALSE;
			}
			engSrc = puntSrc.psoTmp;
			hasPuntSrc = TRUE;
		}
		if (pDst != NULL) {
			if (!R128PuntBegin(pDst, &dstBounds, TRUE, FALSE, &puntDst)) {
				if (hasPuntSrc) R128PuntEnd(&puntSrc, NULL);
				return FALSE;
			}
			engDst = puntDst.psoTmp;
			engPco = R128SetupPuntClip(pDst->ppdev, &puntDst.rc);
			hasPuntDst = TRUE;
		}
		ok = EngTransparentBlt(engDst, engSrc, engPco, pxlo, prclDst, prclSrc, iTransColor, ulReserved);
		if (hasPuntDst) {
			puntDst.bModified = ok;
			R128PuntEnd(&puntDst, pco);
		}
		if (hasPuntSrc) {
			R128PuntEnd(&puntSrc, NULL);
		}
		return ok;
	}
}
