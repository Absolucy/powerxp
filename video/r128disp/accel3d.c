// Rage 128 3D-engine-accelerated XP 2D effects over PIO CCE:
// DrvGradientFill, DrvStretchBlt (nearest/bilinear), and DrvAlphaBlend (constant & per-pixel premultiplied).
#include "r128disp.h"

typedef union _R128_F2U {
	float f;
	ULONG u;
} R128_F2U;

static ULONG
R128FloatBits(
	float v
	)
{
	R128_F2U x;
	x.f = v;
	return x.u;
}

static BOOL
R128IsPow2(
	ULONG v
	)
{
	return (v != 0 && (v & (v - 1u)) == 0);
}

static ULONG
R128CeilLog2(
	ULONG v
	)
{
	ULONG l = 0, p = 1u;
	while (p < v && l < 10u) {
		p <<= 1;
		l++;
	}
	return l;
}

static VOID
R128Ensure3dSetup(
	PR128_PDEV ppdev
	)
{
	if (ppdev->b3dSetupDone) {
		return;
	}
	R128CceWait(ppdev, 16u);
	R128CceEmitReg(ppdev, R128_SCALE_3D_CNTL,
		R128_SCALE_DITHER_TABLE |
		R128_TEX_CACHE_SIZE_FULL |
		R128_DITHER_INIT_RESET |
		R128_SCALE_3D_TEXMAP_SHADE |
		R128_SCALE_PIX_REPLICATE |
		R128_TEX_MAP_ALPHA_IN_TEXTURE |
		R128_TEX_CACHE_LINE_SIZE_4QW);
	R128CceEmitReg(ppdev, R128_SETUP_CNTL,
		R128_COLOR_GOURAUD |
		R128_PRIM_TYPE_TRI |
		R128_TEXTURE_ST_MULT_W |
		R128_STARTING_VERTEX_1 |
		R128_ENDING_VERTEX_3 |
		R128_SUB_PIX_4BITS);
	R128CceEmitReg(ppdev, R128_PM4_VC_FPU_SETUP,
		R128_FRONT_DIR_CCW |
		R128_BACKFACE_SOLID |
		R128_FRONTFACE_SOLID |
		R128_FPU_COLOR_GOURAUD |
		R128_FPU_SUB_PIX_4BITS |
		R128_FPU_MODE_3D |
		R128_TRAP_BITS_DISABLE |
		R128_XFACTOR_2 |
		R128_YFACTOR_2 |
		R128_FLAT_SHADE_VERTEX_OGL |
		R128_FPU_ROUND_TRUNCATE |
		R128_WM_SEL_8DW);
	R128CceEmitReg(ppdev, R128_WINDOW_XY_OFFSET, 0u);
	R128CceEmitReg(ppdev, R128_Z_STEN_CNTL_C, 0u);
	R128CceEmitReg(ppdev, R128_TEX_CNTL_C, 0u);
	R128CceEmitReg(ppdev, R128_PLANE_3D_MASK_C, 0xFFFFFFFFu);
	R128CceEmitReg(ppdev, R128_CONSTANT_COLOR_C, 0xFF000000u);
	ppdev->b3dSetupDone = TRUE;
}

static VOID
R128Set3dDst(
	PR128_SURF   pDst,
	const RECTL *sc
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	ULONG gmc = R128_GMC_DST_PITCH_OFFSET_CNTL |
	            R128_GMC_DST_CLIPPING |
	            R128_GMC_BRUSH_SOLID_COLOR |
	            ppdev->ulDstDataType |
	            R128_GMC_SRC_DATATYPE_COLOR |
	            R128_GMC_ROP3_SRCCOPY |
	            R128_GMC_DP_SRC_RECT |
	            R128_GMC_3D_FCN_EN |
	            R128_GMC_CLR_CMP_CNTL_DIS |
	            R128_GMC_AUX_CLIP_DIS |
	            R128_GMC_WR_MSK_DIS;

	R128CceWait(ppdev, 10u);
	R128CceEmitReg(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
	R128CceEmitReg(ppdev, R128_DST_PITCH_OFFSET, pDst->ulPitchOffset);
	R128CceEmitReg(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
	R128CceEmitReg(ppdev, R128_SC_TOP_LEFT, ((ULONG)sc->top << 16) | ((ULONG)sc->left & 0x3FFFu));
	R128CceEmitReg(ppdev, R128_SC_BOTTOM_RIGHT,
		((ULONG)(sc->bottom - 1) << 16) | ((ULONG)(sc->right - 1) & 0x3FFFu));
}

static VOID
R128Finish3dOp(
	PR128_SURF pDst
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	R128CceWait(ppdev, 6u);
	R128CceEmitReg(ppdev, R128_SC_TOP_LEFT, 0x00000000u);
	R128CceEmitReg(ppdev, R128_SC_BOTTOM_RIGHT, 0x1FFF1FFFu);
	if (pDst->bPrimary) {
		R128CceEmitReg(ppdev, R128_PC_GUI_CTLSTAT, R128_PC_FLUSH_ALL);
	}
	R128CcePadEven(ppdev);
	ppdev->bHwBusy = TRUE;
	ppdev->ul3dStateGen++;
}

static VOID
R128EmitGouraudTri(
	PR128_PDEV ppdev,
	float      x0, float y0, ULONG c0,
	float      x1, float y1, ULONG c1,
	float      x2, float y2, ULONG c2
	)
{
	// 3 vertices * 5 dwords (x, y, z, rhw, argb) + 2 header words = 17 words -> cnt_m1 = 16.
	R128CceWait(ppdev, 18u);
	R128CceEmit(ppdev, R128_CCE_PACKET3(R128_CCE_PACKET3_3D_RNDR_GEN_PRIM, 16u));
	R128CceEmit(ppdev, R128_CCE_VC_FRMT_RHW | R128_CCE_VC_FRMT_DIFFUSE_ARGB);
	R128CceEmit(ppdev, R128_CCE_VC_CNTL_PRIM_TYPE_TRI_LIST |
		R128_CCE_VC_CNTL_PRIM_WALK_RING | (3u << R128_CCE_VC_CNTL_NUM_SHIFT));

	R128CceEmit(ppdev, R128FloatBits(x0));
	R128CceEmit(ppdev, R128FloatBits(y0));
	R128CceEmit(ppdev, R128FloatBits(0.0f));
	R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, c0);

	R128CceEmit(ppdev, R128FloatBits(x1));
	R128CceEmit(ppdev, R128FloatBits(y1));
	R128CceEmit(ppdev, R128FloatBits(0.0f));
	R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, c1);

	R128CceEmit(ppdev, R128FloatBits(x2));
	R128CceEmit(ppdev, R128FloatBits(y2));
	R128CceEmit(ppdev, R128FloatBits(0.0f));
	R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, c2);
	ppdev->bHwBusy = TRUE;
}

static VOID
R128EmitGouraudQuad(
	PR128_PDEV ppdev,
	float x0, float y0, float x1, float y1,
	ULONG cTL, ULONG cTR, ULONG cBR, ULONG cBL
	)
{
	// 4-vertex TRI_FAN * 5 dwords + 2 header words = 22 words -> cnt_m1 = 21.
	R128CceWait(ppdev, 23u);
	R128CceEmit(ppdev, R128_CCE_PACKET3(R128_CCE_PACKET3_3D_RNDR_GEN_PRIM, 21u));
	R128CceEmit(ppdev, R128_CCE_VC_FRMT_RHW | R128_CCE_VC_FRMT_DIFFUSE_ARGB);
	R128CceEmit(ppdev, R128_CCE_VC_CNTL_PRIM_TYPE_TRI_FAN |
		R128_CCE_VC_CNTL_PRIM_WALK_RING | (4u << R128_CCE_VC_CNTL_NUM_SHIFT));

	R128CceEmit(ppdev, R128FloatBits(x0)); R128CceEmit(ppdev, R128FloatBits(y0));
	R128CceEmit(ppdev, R128FloatBits(0.0f)); R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, cTL);

	R128CceEmit(ppdev, R128FloatBits(x0)); R128CceEmit(ppdev, R128FloatBits(y1));
	R128CceEmit(ppdev, R128FloatBits(0.0f)); R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, cBL);

	R128CceEmit(ppdev, R128FloatBits(x1)); R128CceEmit(ppdev, R128FloatBits(y1));
	R128CceEmit(ppdev, R128FloatBits(0.0f)); R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, cBR);

	R128CceEmit(ppdev, R128FloatBits(x1)); R128CceEmit(ppdev, R128FloatBits(y0));
	R128CceEmit(ppdev, R128FloatBits(0.0f)); R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, cTR);
	ppdev->bHwBusy = TRUE;
}

static VOID
R128EmitTexQuad(
	PR128_PDEV ppdev,
	float dx0, float dy0, float dx1, float dy1,
	float u0, float v0, float u1, float v1
	)
{
	// 4-vertex TRI_FAN * 6 dwords (x, y, z, rhw, s, t) + 2 header words = 26 words -> cnt_m1 = 25.
	R128CceWait(ppdev, 27u);
	R128CceEmit(ppdev, R128_CCE_PACKET3(R128_CCE_PACKET3_3D_RNDR_GEN_PRIM, 25u));
	R128CceEmit(ppdev, R128_CCE_VC_FRMT_RHW | R128_CCE_VC_FRMT_S_T);
	R128CceEmit(ppdev, R128_CCE_VC_CNTL_PRIM_TYPE_TRI_FAN |
		R128_CCE_VC_CNTL_PRIM_WALK_RING | (4u << R128_CCE_VC_CNTL_NUM_SHIFT));

	R128CceEmit(ppdev, R128FloatBits(dx0)); R128CceEmit(ppdev, R128FloatBits(dy0));
	R128CceEmit(ppdev, R128FloatBits(0.0f)); R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, R128FloatBits(u0)); R128CceEmit(ppdev, R128FloatBits(v0));

	R128CceEmit(ppdev, R128FloatBits(dx0)); R128CceEmit(ppdev, R128FloatBits(dy1));
	R128CceEmit(ppdev, R128FloatBits(0.0f)); R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, R128FloatBits(u0)); R128CceEmit(ppdev, R128FloatBits(v1));

	R128CceEmit(ppdev, R128FloatBits(dx1)); R128CceEmit(ppdev, R128FloatBits(dy1));
	R128CceEmit(ppdev, R128FloatBits(0.0f)); R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, R128FloatBits(u1)); R128CceEmit(ppdev, R128FloatBits(v1));

	R128CceEmit(ppdev, R128FloatBits(dx1)); R128CceEmit(ppdev, R128FloatBits(dy0));
	R128CceEmit(ppdev, R128FloatBits(0.0f)); R128CceEmit(ppdev, R128FloatBits(1.0f));
	R128CceEmit(ppdev, R128FloatBits(u1)); R128CceEmit(ppdev, R128FloatBits(v0));
	ppdev->bHwBusy = TRUE;
}

static ULONG
R128TriVertexArgb(
	const TRIVERTEX *v
	)
{
	return 0xFF000000u |
	       (((ULONG)(v->Red >> 8) & 0xFFu) << 16) |
	       (((ULONG)(v->Green >> 8) & 0xFFu) << 8) |
	       ((ULONG)(v->Blue >> 8) & 0xFFu);
}

typedef struct _R128_CLIP_ENUM3D {
	ULONG c;
	RECTL arcl[16];
} R128_CLIP_ENUM3D;

static VOID
R128EmitGradientMesh(
	PR128_PDEV ppdev,
	TRIVERTEX *pVertex,
	ULONG      nVertex,
	PVOID      pMesh,
	ULONG      nMesh,
	ULONG      ulMode
	)
{
	ULONG i;
	if (ulMode == GRADIENT_FILL_RECT_H || ulMode == GRADIENT_FILL_RECT_V) {
		const GRADIENT_RECT *gr = (const GRADIENT_RECT *)pMesh;
		for (i = 0; i < nMesh; i++) {
			ULONG i0 = gr[i].UpperLeft, i1 = gr[i].LowerRight;
			LONG x0, y0, x1, y1;
			ULONG c0, c1;
			if (i0 >= nVertex || i1 >= nVertex) {
				continue;
			}
			x0 = pVertex[i0].x; y0 = pVertex[i0].y;
			x1 = pVertex[i1].x; y1 = pVertex[i1].y;
			c0 = R128TriVertexArgb(&pVertex[i0]);
			c1 = R128TriVertexArgb(&pVertex[i1]);
			if (x0 == x1 || y0 == y1) {
				continue;
			}
			if (x0 > x1) {
				LONG t = x0; x0 = x1; x1 = t;
				if (ulMode == GRADIENT_FILL_RECT_H) { ULONG tc = c0; c0 = c1; c1 = tc; }
			}
			if (y0 > y1) {
				LONG t = y0; y0 = y1; y1 = t;
				if (ulMode == GRADIENT_FILL_RECT_V) { ULONG tc = c0; c0 = c1; c1 = tc; }
			}
			if (ulMode == GRADIENT_FILL_RECT_H) {
				R128EmitGouraudQuad(ppdev, (float)x0, (float)y0, (float)x1, (float)y1, c0, c1, c1, c0);
			} else {
				R128EmitGouraudQuad(ppdev, (float)x0, (float)y0, (float)x1, (float)y1, c0, c0, c1, c1);
			}
		}
	} else if (ulMode == GRADIENT_FILL_TRIANGLE) {
		const GRADIENT_TRIANGLE *gt = (const GRADIENT_TRIANGLE *)pMesh;
		for (i = 0; i < nMesh; i++) {
			ULONG i0 = gt[i].Vertex1, i1 = gt[i].Vertex2, i2 = gt[i].Vertex3;
			if (i0 >= nVertex || i1 >= nVertex || i2 >= nVertex) {
				continue;
			}
			// Offset by +0.5 so Rage 128 pixel-center (x+0.5, y+0.5) matches GDI integer (x, y) coverage.
			R128EmitGouraudTri(ppdev,
				(float)pVertex[i0].x + 0.5f, (float)pVertex[i0].y + 0.5f, R128TriVertexArgb(&pVertex[i0]),
				(float)pVertex[i1].x + 0.5f, (float)pVertex[i1].y + 0.5f, R128TriVertexArgb(&pVertex[i1]),
				(float)pVertex[i2].x + 0.5f, (float)pVertex[i2].y + 0.5f, R128TriVertexArgb(&pVertex[i2]));
		}
	}
}

BOOL
R128Hw3dGradientFill(
	PR128_SURF pDst,
	CLIPOBJ   *pco,
	TRIVERTEX *pVertex,
	ULONG      nVertex,
	PVOID      pMesh,
	ULONG      nMesh,
	RECTL     *prclExtents,
	ULONG      ulMode
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	RECTL extRc;

	if (!ppdev->bCce3d || ppdev->ulBitCount == 8u || pVertex == NULL || pMesh == NULL || nMesh == 0) {
		return FALSE;
	}
	if (ulMode != GRADIENT_FILL_RECT_H && ulMode != GRADIENT_FILL_RECT_V &&
	    ulMode != GRADIENT_FILL_TRIANGLE) {
		return FALSE;
	}
	if (prclExtents != NULL) {
		if (!R128ClampToSurf(pDst, prclExtents, &extRc)) {
			return TRUE;
		}
	} else {
		extRc.left = 0;
		extRc.top = 0;
		extRc.right = (LONG)pDst->cx;
		extRc.bottom = (LONG)pDst->cy;
	}

	R128Ensure3dSetup(ppdev);

	R128CceWait(ppdev, 4u);
	R128CceEmitReg(ppdev, R128_MISC_3D_STATE_CNTL_REG,
		R128_MISC_SCALE_3D_TEXMAP_SHADE | R128_MISC_SCALE_PIX_REPLICATE);
	R128CceEmitReg(ppdev, R128_TEX_CNTL_C, 0u);

	if (pco == NULL || pco->iDComplexity == DC_TRIVIAL) {
		R128Set3dDst(pDst, &extRc);
		R128EmitGradientMesh(ppdev, pVertex, nVertex, pMesh, nMesh, ulMode);
	} else if (pco->iDComplexity == DC_RECT) {
		RECTL sc;
		if (R128IntersectRect(&extRc, &pco->rclBounds, &sc)) {
			R128Set3dDst(pDst, &sc);
			R128EmitGradientMesh(ppdev, pVertex, nVertex, pMesh, nMesh, ulMode);
		}
	} else {
		R128_CLIP_ENUM3D ce;
		BOOL more;
		CLIPOBJ_cEnumStart(pco, FALSE, CT_RECTANGLES, CD_ANY, 0);
		do {
			ULONG i;
			more = CLIPOBJ_bEnum(pco, sizeof(ce), (ULONG *)&ce);
			for (i = 0; i < ce.c; i++) {
				RECTL sc;
				if (R128IntersectRect(&extRc, &ce.arcl[i], &sc)) {
					R128Set3dDst(pDst, &sc);
					R128EmitGradientMesh(ppdev, pVertex, nVertex, pMesh, nMesh, ulMode);
				}
			}
		} while (more);
	}

	R128Finish3dOp(pDst);
	return TRUE;
}

typedef struct _R128_TEX_BIND {
	ULONG ulOffset;
	ULONG ulTexW;
	ULONG ulTexH;
	ULONG ulLog2W;
	ULONG ulLog2H;
	ULONG ulDatatype;
	float u0, v0, u1, v1;
} R128_TEX_BIND;

// Bind either a POT VRAM surface directly, or stage the source rect into the POT VRAM scratch slot.
static BOOL
R128Prepare3dTexture(
	PR128_PDEV     ppdev,
	PR128_SURF     pDst,
	SURFOBJ       *psoSrc,
	PR128_SURF     pSrcVram,
	const RECTL   *prclSrc,
	BOOL           bRequire32bppAlpha,
	BOOL           bBilinear,
	R128_TEX_BIND *out
	)
{
	LONG sx0, sy0, sx1, sy1, sw, sh;
	ULONG texW, texH, l2w, l2h, texFmt;

	if ((psoSrc == NULL && pSrcVram == NULL) || prclSrc == NULL) {
		return FALSE;
	}
	sx0 = prclSrc->left;
	sy0 = prclSrc->top;
	sx1 = prclSrc->right;
	sy1 = prclSrc->bottom;
	if (sx0 >= sx1 || sy0 >= sy1 || sx0 < 0 || sy0 < 0) {
		return FALSE;
	}
	sw = sx1 - sx0;
	sh = sy1 - sy0;

	if (pSrcVram != NULL) {
		if (sx1 > (LONG)pSrcVram->cx || sy1 > (LONG)pSrcVram->cy) {
			return FALSE;
		}
		if (bRequire32bppAlpha && ppdev->ulBitCount != 32u) {
			return FALSE;
		}
		texFmt = (ppdev->ulBitCount == 32u) ? R128_DATATYPE_ARGB8888 : R128_DATATYPE_RGB565;

		// Direct in-place sampling when source is already a distinct POT VRAM surface
		// (for bilinear, require full-surface sampling so neighboring sub-rect pixels never bleed).
		if (pSrcVram != pDst && pSrcVram->ulVramOffset != pDst->ulVramOffset &&
		    R128IsPow2(pSrcVram->ulPitchPixels) && pSrcVram->ulPitchPixels <= 1024u &&
		    R128IsPow2(pSrcVram->cy) && pSrcVram->cy <= 1024u &&
		    (pSrcVram->ulVramOffset & 31u) == 0 &&
		    (!bBilinear || (sx0 == 0 && sy0 == 0 &&
		                    sx1 == (LONG)pSrcVram->ulPitchPixels && sy1 == (LONG)pSrcVram->cy))) {
			out->ulOffset = pSrcVram->ulVramOffset;
			out->ulTexW = pSrcVram->ulPitchPixels;
			out->ulTexH = pSrcVram->cy;
			out->ulLog2W = R128CeilLog2(out->ulTexW);
			out->ulLog2H = R128CeilLog2(out->ulTexH);
			out->ulDatatype = texFmt;
			out->u0 = (float)sx0 / (float)out->ulTexW;
			out->v0 = (float)sy0 / (float)out->ulTexH;
			out->u1 = (float)sx1 / (float)out->ulTexW;
			out->v1 = (float)sy1 / (float)out->ulTexH;
			return TRUE;
		}

		// Otherwise copy into the POT VRAM texture scratch slot via fast 2D VRAM->VRAM blit.
		if (ppdev->ulTexScratchDim == 0 ||
		    sw > (LONG)ppdev->ulTexScratchDim || sh > (LONG)ppdev->ulTexScratchDim) {
			return FALSE;
		}
		l2w = R128CeilLog2((ULONG)sw);
		if (l2w < 3u) l2w = 3u; // minimum 8-pixel pitch for 2D blit
		l2h = R128CeilLog2((ULONG)sh);
		texW = 1u << l2w;
		texH = 1u << l2h;
		{
			R128_SURF scratchSurf;
			RECTL dstRc = { 0, 0, sw, sh };
			POINTL srcPt = { sx0, sy0 };
			memset(&scratchSurf, 0, sizeof(scratchSurf));
			scratchSurf.ppdev = ppdev;
			scratchSurf.bInVram = TRUE;
			scratchSurf.ulVramOffset = ppdev->ulTexScratchOffset;
			scratchSurf.ulPitchPixels = texW;
			scratchSurf.lDelta = (LONG)(texW * ppdev->ulBypp);
			scratchSurf.ulPitchOffset = R128_PACK_PITCH_OFFSET(ppdev->ulTexScratchOffset, texW);
			scratchSurf.cx = texW;
			scratchSurf.cy = texH;
			R128HwVramBlitRopClipped(&scratchSurf, pSrcVram, NULL, &dstRc, &srcPt, 0xCCu, 0u, FALSE);
			// Replicate 1px right/bottom border for non-POT bilinear edge clamping.
			if (bBilinear && sw < (LONG)texW) {
				RECTL colDst = { sw, 0, sw + 1, sh };
				POINTL colSrc = { sx1 - 1, sy0 };
				R128HwVramBlitRopClipped(&scratchSurf, pSrcVram, NULL, &colDst, &colSrc, 0xCCu, 0u, FALSE);
			}
			if (bBilinear && sh < (LONG)texH) {
				RECTL rowDst = { 0, sh, (sw < (LONG)texW) ? (sw + 1) : sw, sh + 1 };
				POINTL rowSrc = { 0, sh - 1 };
				R128HwVramBlitRopClipped(&scratchSurf, &scratchSurf, NULL, &rowDst, &rowSrc, 0xCCu, 0u, FALSE);
			}
			R128CceWait(ppdev, 2u);
			R128CceEmitReg(ppdev, R128_PC_GUI_CTLSTAT, R128_PC_FLUSH_ALL);
		}

		out->ulOffset = ppdev->ulTexScratchOffset;
		out->ulTexW = texW;
		out->ulTexH = texH;
		out->ulLog2W = l2w;
		out->ulLog2H = l2h;
		out->ulDatatype = texFmt;
		out->u0 = 0.0f;
		out->v0 = 0.0f;
		out->u1 = (float)sw / (float)texW;
		out->v1 = (float)sh / (float)texH;
		return TRUE;
	}

	// System-memory source bitmap: upload directly into the POT VRAM scratch slot.
	if (psoSrc->pvScan0 == NULL || ppdev->ulTexScratchDim == 0 ||
	    sw > (LONG)ppdev->ulTexScratchDim || sh > (LONG)ppdev->ulTexScratchDim ||
	    sx1 > psoSrc->sizlBitmap.cx || sy1 > psoSrc->sizlBitmap.cy) {
		return FALSE;
	}
	if (psoSrc->iBitmapFormat != ppdev->ulBitmapFormat) {
		return FALSE;
	}
	if (bRequire32bppAlpha && psoSrc->iBitmapFormat != BMF_32BPP) {
		return FALSE;
	}
	texFmt = (psoSrc->iBitmapFormat == BMF_32BPP) ? R128_DATATYPE_ARGB8888 : R128_DATATYPE_RGB565;

	l2w = R128CeilLog2((ULONG)sw);
	if (l2w < 3u) l2w = 3u;
	l2h = R128CeilLog2((ULONG)sh);
	texW = 1u << l2w;
	texH = 1u << l2h;
	{
		R128_SURF scratchSurf;
		RECTL dstRc = { 0, 0, sw, sh };
		memset(&scratchSurf, 0, sizeof(scratchSurf));
		scratchSurf.ppdev = ppdev;
		scratchSurf.bInVram = TRUE;
		scratchSurf.ulVramOffset = ppdev->ulTexScratchOffset;
		scratchSurf.ulPitchPixels = texW;
		scratchSurf.lDelta = (LONG)(texW * ppdev->ulBypp);
		scratchSurf.ulPitchOffset = R128_PACK_PITCH_OFFSET(ppdev->ulTexScratchOffset, texW);
		scratchSurf.cx = texW;
		scratchSurf.cy = texH;
		R128UploadRectRaw(&scratchSurf, &dstRc, (const BYTE *)psoSrc->pvScan0, psoSrc->lDelta, -sx0, -sy0);
		if (bBilinear && sw < (LONG)texW) {
			RECTL colDst = { sw, 0, sw + 1, sh };
			R128UploadRectRaw(&scratchSurf, &colDst, (const BYTE *)psoSrc->pvScan0, psoSrc->lDelta, sw - (sx1 - 1), -sy0);
		}
		if (bBilinear && sh < (LONG)texH) {
			RECTL rowDst = { 0, sh, (sw < (LONG)texW) ? (sw + 1) : sw, sh + 1 };
			POINTL rowSrc = { 0, sh - 1 };
			R128HwVramBlitRopClipped(&scratchSurf, &scratchSurf, NULL, &rowDst, &rowSrc, 0xCCu, 0u, FALSE);
			R128CceWait(ppdev, 2u);
			R128CceEmitReg(ppdev, R128_PC_GUI_CTLSTAT, R128_PC_FLUSH_ALL);
		}
	}

	out->ulOffset = ppdev->ulTexScratchOffset;
	out->ulTexW = texW;
	out->ulTexH = texH;
	out->ulLog2W = l2w;
	out->ulLog2H = l2h;
	out->ulDatatype = texFmt;
	out->u0 = 0.0f;
	out->v0 = 0.0f;
	out->u1 = (float)sw / (float)texW;
	out->v1 = (float)sh / (float)texH;
	return TRUE;
}

static VOID
R128BindPrimaryTex(
	PR128_PDEV           ppdev,
	const R128_TEX_BIND *tb,
	BOOL                 bBilinear,
	ULONG                combineCntl
	)
{
	ULONG primCntl, maxL2, txSize, i;

	primCntl = tb->ulDatatype |
	           R128_MIP_MAP_DISABLE |
	           R128_TEX_CLAMP_S_CLAMP |
	           R128_TEX_CLAMP_T_CLAMP |
	           (bBilinear ? (R128_MIN_BLEND_LINEAR | R128_MAG_BLEND_LINEAR)
	                      : (R128_MIN_BLEND_NEAREST | R128_MAG_BLEND_NEAREST));
	maxL2 = (tb->ulLog2W > tb->ulLog2H) ? tb->ulLog2W : tb->ulLog2H;
	txSize = (tb->ulLog2W << R128_TEX_PITCH_SHIFT) |
	         (maxL2 << R128_TEX_SIZE_SHIFT) |
	         (tb->ulLog2H << R128_TEX_HEIGHT_SHIFT) |
	         (maxL2 << R128_TEX_MIN_SIZE_SHIFT);

	// Burst-write PRIM_TEX_CNTL_C .. PRIM_TEX_10_OFFSET_C (14 consecutive registers = 15 words).
	R128CceWait(ppdev, 16u);
	R128CceEmit(ppdev, R128_CCE_PACKET0(R128_PRIM_TEX_CNTL_C, 13u));
	R128CceEmit(ppdev, primCntl);
	R128CceEmit(ppdev, combineCntl);
	R128CceEmit(ppdev, txSize);
	for (i = 0; i <= 10u; i++) {
		R128CceEmit(ppdev, tb->ulOffset);
	}
}

static VOID
R128DrawClippedTexQuad(
	PR128_SURF           pDst,
	CLIPOBJ             *pco,
	const RECTL         *prclDst,
	const R128_TEX_BIND *tb
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	RECTL clamped;
	float dx0 = (float)prclDst->left;
	float dy0 = (float)prclDst->top;
	float dx1 = (float)prclDst->right;
	float dy1 = (float)prclDst->bottom;

	if (!R128ClampToSurf(pDst, prclDst, &clamped)) {
		return;
	}

	if (pco == NULL || pco->iDComplexity == DC_TRIVIAL) {
		R128Set3dDst(pDst, &clamped);
		R128EmitTexQuad(ppdev, dx0, dy0, dx1, dy1, tb->u0, tb->v0, tb->u1, tb->v1);
	} else if (pco->iDComplexity == DC_RECT) {
		RECTL sc;
		if (R128IntersectRect(&clamped, &pco->rclBounds, &sc)) {
			R128Set3dDst(pDst, &sc);
			R128EmitTexQuad(ppdev, dx0, dy0, dx1, dy1, tb->u0, tb->v0, tb->u1, tb->v1);
		}
	} else {
		R128_CLIP_ENUM3D ce;
		BOOL more;
		CLIPOBJ_cEnumStart(pco, FALSE, CT_RECTANGLES, CD_ANY, 0);
		do {
			ULONG i;
			more = CLIPOBJ_bEnum(pco, sizeof(ce), (ULONG *)&ce);
			for (i = 0; i < ce.c; i++) {
				RECTL sc;
				if (R128IntersectRect(&clamped, &ce.arcl[i], &sc)) {
					R128Set3dDst(pDst, &sc);
					R128EmitTexQuad(ppdev, dx0, dy0, dx1, dy1, tb->u0, tb->v0, tb->u1, tb->v1);
				}
			}
		} while (more);
	}
}

BOOL
R128Hw3dStretchBlt(
	PR128_SURF   pDst,
	SURFOBJ     *psoSrc,
	PR128_SURF   pSrcVram,
	CLIPOBJ     *pco,
	const RECTL *prclDst,
	const RECTL *prclSrc,
	BOOL         bBilinear
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	R128_TEX_BIND tb;

	if (!ppdev->bCce3d || ppdev->ulBitCount == 8u || prclDst == NULL || prclSrc == NULL) {
		return FALSE;
	}
	if (prclDst->left >= prclDst->right || prclDst->top >= prclDst->bottom) {
		return FALSE;
	}
	if (!R128Prepare3dTexture(ppdev, pDst, psoSrc, pSrcVram, prclSrc, FALSE, bBilinear, &tb)) {
		return FALSE;
	}

	// For nearest-neighbor COLORONCOLOR, nudge UVs by a tiny positive epsilon so exact integer
	// source boundaries (e.g. 17.5*96/140 == 12.0 or 0.5*96/48 == 1.0) do not truncate down.
	if (!bBilinear) {
		float sw = (float)(prclSrc->right - prclSrc->left);
		float sh = (float)(prclSrc->bottom - prclSrc->top);
		float dw = (float)(prclDst->right - prclDst->left);
		float dh = (float)(prclDst->bottom - prclDst->top);
		float maxBiasX = 0.25f * sw / dw;
		float maxBiasY = 0.25f * sh / dh;
		float biasX = (maxBiasX < (1.0f / 256.0f)) ? maxBiasX : (1.0f / 256.0f);
		float biasY = (maxBiasY < (1.0f / 256.0f)) ? maxBiasY : (1.0f / 256.0f);
		tb.u0 += biasX / (float)tb.ulTexW;
		tb.u1 += biasX / (float)tb.ulTexW;
		tb.v0 += biasY / (float)tb.ulTexH;
		tb.v1 += biasY / (float)tb.ulTexH;
	}

	R128Ensure3dSetup(ppdev);

	R128CceWait(ppdev, 8u);
	R128CceEmitReg(ppdev, R128_MISC_3D_STATE_CNTL_REG,
		R128_MISC_SCALE_3D_TEXMAP_SHADE | R128_MISC_SCALE_PIX_REPLICATE);
	R128CceEmitReg(ppdev, R128_PC_GUI_CTLSTAT, R128_PC_RI_GUI | R128_PC_FLUSH_GUI);
	R128CceEmitReg(ppdev, R128_TEX_CNTL_C, R128_TEXMAP_ENABLE);
	R128CceEmitReg(ppdev, R128_TEX_CNTL_C,
		R128_TEXMAP_ENABLE | R128_TEX_CACHE_FLUSH);

	R128BindPrimaryTex(ppdev, &tb, bBilinear,
		R128_COMB_COPY | R128_COLOR_FACTOR_TEX | R128_COMB_ALPHA_DIS);

	R128DrawClippedTexQuad(pDst, pco, prclDst, &tb);
	R128Finish3dOp(pDst);
	return TRUE;
}

BOOL
R128Hw3dAlphaBlend(
	PR128_SURF    pDst,
	SURFOBJ      *psoSrc,
	PR128_SURF    pSrcVram,
	CLIPOBJ      *pco,
	const RECTL  *prclDst,
	const RECTL  *prclSrc,
	BLENDFUNCTION bf
	)
{
	PR128_PDEV ppdev = pDst->ppdev;
	R128_TEX_BIND tb;
	BOOL hasSrcAlpha = ((bf.AlphaFormat & AC_SRC_ALPHA) != 0);
	ULONG sca = bf.SourceConstantAlpha;
	ULONG sblend, dblend, combineCntl;
	BOOL bBilinear;

	if (!ppdev->bCce3d || ppdev->ulBitCount == 8u || prclDst == NULL || prclSrc == NULL) {
		return FALSE;
	}
	if (bf.BlendOp != AC_SRC_OVER || bf.BlendFlags != 0) {
		return FALSE;
	}
	if (prclDst->left >= prclDst->right || prclDst->top >= prclDst->bottom) {
		return FALSE;
	}
	if (sca == 0) {
		return TRUE;
	}
	bBilinear = ((prclDst->right - prclDst->left) != (prclSrc->right - prclSrc->left) ||
	             (prclDst->bottom - prclDst->top) != (prclSrc->bottom - prclSrc->top));
	if (!R128Prepare3dTexture(ppdev, pDst, psoSrc, pSrcVram, prclSrc, hasSrcAlpha, bBilinear, &tb)) {
		return FALSE;
	}

	if (hasSrcAlpha) {
		// GDI AC_SRC_ALPHA sources are premultiplied; scale both RGB and A by SCA if SCA < 255.
		sblend = R128_ALPHA_BLEND_ONE;
		dblend = R128_ALPHA_BLEND_INVSRCALPHA;
		if (sca == 255u) {
			combineCntl = R128_COMB_COPY | R128_COLOR_FACTOR_TEX | R128_COMB_ALPHA_DIS;
		} else {
			combineCntl = R128_COMB_MODULATE |
			              R128_COLOR_FACTOR_TEX |
			              R128_INPUT_FACTOR_CONST_ALPHA |
			              R128_COMB_ALPHA_MODULATE |
			              R128_ALPHA_FACTOR_TEX_ALPHA |
			              R128_INP_FACTOR_A_CONST_ALPHA;
		}
	} else {
		// Constant-alpha blend: Dst = Src * SCA + Dst * (1 - SCA).
		sblend = R128_ALPHA_BLEND_SRCALPHA;
		dblend = R128_ALPHA_BLEND_INVSRCALPHA;
		combineCntl = R128_COMB_COPY |
		              R128_COLOR_FACTOR_TEX |
		              R128_COMB_ALPHA_COPY_INP |
		              R128_INP_FACTOR_A_CONST_ALPHA;
	}

	R128Ensure3dSetup(ppdev);

	R128CceWait(ppdev, 10u);
	R128CceEmitReg(ppdev, R128_CONSTANT_COLOR_C, (sca << 24) | 0x00FFFFFFu);
	R128CceEmitReg(ppdev, R128_MISC_3D_STATE_CNTL_REG,
		R128_MISC_SCALE_3D_TEXMAP_SHADE |
		R128_MISC_SCALE_PIX_REPLICATE |
		R128_ALPHA_COMB_ADD_CLAMP |
		(sblend << R128_ALPHA_BLEND_SRC_SHIFT) |
		(dblend << R128_ALPHA_BLEND_DST_SHIFT));
	R128CceEmitReg(ppdev, R128_PC_GUI_CTLSTAT, R128_PC_RI_GUI | R128_PC_FLUSH_GUI);
	R128CceEmitReg(ppdev, R128_TEX_CNTL_C,
		R128_TEXMAP_ENABLE | R128_ALPHA_ENABLE);
	R128CceEmitReg(ppdev, R128_TEX_CNTL_C,
		R128_TEXMAP_ENABLE | R128_ALPHA_ENABLE | R128_TEX_CACHE_FLUSH);

	R128BindPrimaryTex(ppdev, &tb, bBilinear, combineCntl);

	R128DrawClippedTexQuad(pDst, pco, prclDst, &tb);
	R128Finish3dOp(pDst);
	return TRUE;
}
