// ATI Rage 128 / Rage 128 Pro Direct3D 8.1 HAL for Windows XP SP1 PowerPC.
// Implements the full NT5 DX8 DDI over PIO CCE PACKET3_3D_RNDR_GEN_PRIM:
// batched vertices, dual-TMU texturing + mipmaps + combiners, Z16/D24S8 depth/stencil,
// alpha blend/test, Gouraud/flat shading, specular, vertex fog, culling, fill modes,
// hardware 2D Clear, and TexBlt mipmap upload.

#include "r128disp.h"

#ifndef D3DERR_UNSUPPORTEDCOLOROPERATION
#define D3DERR_UNSUPPORTEDCOLOROPERATION ((HRESULT)0x88760819u)
#endif
#ifndef D3DERR_INVALIDCALL
#define D3DERR_INVALIDCALL               ((HRESULT)0x8876086Cu)
#endif

#define R128_D3D_MAX_RS          256u
#define R128_D3D_MAX_TSS         32u
#define R128_D3D_MAX_STAGES      2u
#define R128_D3D_MAX_MIPS        11u
#define R128_D3D_MAX_VTX_CHUNK   60u  // divisible by 2 and 3; <= 480 dwords per PIO CCE packet

#define R128_DIRTY_DST           (1u << 0)
#define R128_DIRTY_Z             (1u << 1)
#define R128_DIRTY_FPU           (1u << 2)
#define R128_DIRTY_STATE         (1u << 3)
#define R128_DIRTY_TEX0          (1u << 4)
#define R128_DIRTY_TEX1          (1u << 5)
#define R128_DIRTY_ALL           0x3Fu

// Verified NT5 DirectDraw/Direct3D DDI GUIDs (from public/oak/inc/ddrawint.h).
static const GUID s_GuidMisc2Callbacks = {
	0x406B2F00u, 0x3E5Au, 0x11D1u, { 0xB6u, 0x40u, 0x00u, 0xAAu, 0x00u, 0xA1u, 0xF9u, 0x6Au }
};
static const GUID s_GuidD3dCallbacks3 = {
	0xDDF41230u, 0xEC0Au, 0x11D0u, { 0xA9u, 0xB6u, 0x00u, 0xAAu, 0x00u, 0xC0u, 0x99u, 0x3Eu }
};
static const GUID s_GuidD3dParseUnknown = {
	0x2E04FFA0u, 0x98E4u, 0x11D1u, { 0x8Cu, 0xE1u, 0x00u, 0xA0u, 0xC9u, 0x06u, 0x29u, 0xA8u }
};
static const GUID s_GuidZPixelFormats = {
	0x93869880u, 0x36CFu, 0x11D1u, { 0x9Bu, 0x1Bu, 0x00u, 0xAAu, 0x00u, 0xBBu, 0xB8u, 0xAEu }
};
static const GUID s_GuidGetDriverInfo2 = {
	0xF828169Cu, 0xA8E8u, 0x11D2u, { 0xA1u, 0xF2u, 0x00u, 0xA0u, 0xC9u, 0x83u, 0xEAu, 0xF6u }
};
static const GUID s_GuidD3dExtendedCaps = {
	0x7DE41F80u, 0x9D93u, 0x11D0u, { 0x89u, 0xABu, 0x00u, 0xA0u, 0xC9u, 0x05u, 0x41u, 0x29u }
};

typedef struct _R128_D3D_SURF {
	BOOL      bValid;
	BOOL      bSysMem;
	BOOL      bHasAlpha;
	PBYTE     pvSysMem;
	ULONG     ulVramOffset;
	ULONG     cx;
	ULONG     cy;
	LONG      lPitch;
	ULONG     ulPitchPixels;
	ULONG     ulBypp;
	D3DFORMAT fmt;
	ULONG     ulTexDatatype;
	ULONG     ulLog2W;
	ULONG     ulLog2H;
	ULONG     ulMipCount;
	ULONG     ulMipOffsets[R128_D3D_MAX_MIPS];
	PBYTE     pMipSysPtrs[R128_D3D_MAX_MIPS];
	LONG      lMipPitches[R128_D3D_MAX_MIPS];
	ULONG     ulMipW[R128_D3D_MAX_MIPS];
	ULONG     ulMipH[R128_D3D_MAX_MIPS];
} R128_D3D_SURF, *PR128_D3D_SURF;

struct _R128_D3D_SURF_TABLE {
	PDD_DIRECTDRAW_LOCAL lpDDLcl;
	PR128_D3D_SURF       pSurfs;
	ULONG                ulCapacity;
	struct _R128_D3D_SURF_TABLE *pNext;
};

typedef struct _R128_D3D_CTX {
	PR128_PDEV           ppdev;
	PDD_DIRECTDRAW_LOCAL lpDDLcl;
	DWORD                hRenderTarget;
	DWORD                hZBuffer;

	ULONG                ulDirty;
	ULONG                ulStateGen;
	BOOL                 bFlushTexCache;

	DWORD                rs[R128_D3D_MAX_RS];
	DWORD                tss[R128_D3D_MAX_STAGES][R128_D3D_MAX_TSS];
	DWORD                hTex[R128_D3D_MAX_STAGES];

	LONG                 vpX;
	LONG                 vpY;
	LONG                 vpW;
	LONG                 vpH;
	float                fMinZ;
	float                fMaxZ;

	// Current DX8 stream / index / FVF bindings.
	DWORD                dwFvf;
	DWORD                dwStream0Handle;
	DWORD                dwStream0Stride;
	BOOL                 bStream0Um;
	DWORD                dwIndexHandle;
	DWORD                dwIndexStride;

	// Cached active stage enable & UV coordinate selection (updated by R128D3dSyncState).
	BOOL                 bStage0On;
	BOOL                 bStage1On;
	BOOL                 bStage1UsesSecSt;
	ULONG                ulUvIndex0;
	ULONG                ulUvIndex1;
	ULONG                ulDstBypp;
	ULONG                ulDstDataType;
} R128_D3D_CTX, *PR128_D3D_CTX;

typedef struct _R128_FVF_LAYOUT {
	ULONG cbVertex;
	BOOL  bHasDiffuse;
	BOOL  bHasSpecular;
	ULONG offDiffuse;
	ULONG offSpecular;
	ULONG numTex;
	ULONG offTex[8];
} R128_FVF_LAYOUT;

typedef struct _R128_FMT_ENTRY {
	D3DFORMAT fmt;
	DWORD     ops;
} R128_FMT_ENTRY;

static const R128_FMT_ENTRY s_R128Formats[] = {
	{ D3DFMT_X8R8G8B8, D3DFORMAT_OP_DISPLAYMODE | D3DFORMAT_OP_3DACCELERATION |
	                   D3DFORMAT_OP_TEXTURE | D3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
	                   D3DFORMAT_OP_OFFSCREEN_RENDERTARGET },
	{ D3DFMT_A8R8G8B8, D3DFORMAT_OP_TEXTURE | D3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
	                   D3DFORMAT_OP_SAME_FORMAT_UP_TO_ALPHA_RENDERTARGET |
	                   D3DFORMAT_OP_OFFSCREEN_RENDERTARGET },
	{ D3DFMT_R5G6B5,   D3DFORMAT_OP_DISPLAYMODE | D3DFORMAT_OP_3DACCELERATION |
	                   D3DFORMAT_OP_TEXTURE | D3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
	                   D3DFORMAT_OP_OFFSCREEN_RENDERTARGET },
	{ D3DFMT_X1R5G5B5, D3DFORMAT_OP_TEXTURE },
	{ D3DFMT_A1R5G5B5, D3DFORMAT_OP_TEXTURE },
	{ D3DFMT_A4R4G4B4, D3DFORMAT_OP_TEXTURE },
	{ D3DFMT_D16,      D3DFORMAT_OP_ZSTENCIL | D3DFORMAT_OP_ZSTENCIL_WITH_ARBITRARY_COLOR_DEPTH },
	{ D3DFMT_D24S8,    D3DFORMAT_OP_ZSTENCIL | D3DFORMAT_OP_ZSTENCIL_WITH_ARBITRARY_COLOR_DEPTH },
	{ D3DFMT_D24X8,    D3DFORMAT_OP_ZSTENCIL | D3DFORMAT_OP_ZSTENCIL_WITH_ARBITRARY_COLOR_DEPTH },
};

static BOOL
R128D3dGuidsEqual(const GUID *a, const GUID *b)
{
	return memcmp(a, b, sizeof(GUID)) == 0;
}

static ULONG
R128D3dFloatBits(float v)
{
	union { float f; ULONG u; } x;
	x.f = v;
	return x.u;
}

static ULONG
R128D3dLog2(ULONG v)
{
	ULONG l = 0, p = 1u;
	while (p < v && l < 10u) {
		p <<= 1;
		l++;
	}
	return l;
}

static D3DFORMAT
R128DecodePixelFormat(PR128_PDEV ppdev, PDD_SURFACE_LOCAL lcl, ULONG *pBypp, ULONG *pTexDt, BOOL *pbHasAlpha)
{
	D3DFORMAT fmt = (ppdev->ulBitCount == 16u) ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
	ULONG bypp = ppdev->ulBypp;
	ULONG texDt = (ppdev->ulBitCount == 16u) ? R128_DATATYPE_RGB565 : R128_DATATYPE_ARGB8888;
	BOOL hasAlpha = FALSE;

	if (lcl != NULL && lcl->lpGbl != NULL && (lcl->dwFlags & DDRAWISURF_HASPIXELFORMAT)) {
		const DDPIXELFORMAT *pf = &lcl->lpGbl->ddpfSurface;
		if (pf->dwFlags & DDPF_D3DFORMAT) {
			fmt = (D3DFORMAT)pf->dwFourCC;
			switch (fmt) {
			case D3DFMT_A8R8G8B8: bypp = 4u; texDt = R128_DATATYPE_ARGB8888; hasAlpha = TRUE; break;
			case D3DFMT_X8R8G8B8: bypp = 4u; texDt = R128_DATATYPE_ARGB8888; hasAlpha = FALSE; break;
			case D3DFMT_R5G6B5:   bypp = 2u; texDt = R128_DATATYPE_RGB565;   hasAlpha = FALSE; break;
			case D3DFMT_A1R5G5B5: bypp = 2u; texDt = R128_DATATYPE_ARGB1555; hasAlpha = TRUE; break;
			case D3DFMT_X1R5G5B5: bypp = 2u; texDt = R128_DATATYPE_ARGB1555; hasAlpha = FALSE; break;
			case D3DFMT_A4R4G4B4: bypp = 2u; texDt = R128_DATATYPE_ARGB4444; hasAlpha = TRUE; break;
			case D3DFMT_D16:      bypp = 2u; texDt = 0u; hasAlpha = FALSE; break;
			case D3DFMT_D24S8:    bypp = 4u; texDt = 0u; hasAlpha = FALSE; break;
			case D3DFMT_D24X8:    bypp = 4u; texDt = 0u; hasAlpha = FALSE; break;
			default: break;
			}
		} else if ((lcl->ddsCaps.dwCaps & DDSCAPS_ZBUFFER) || (pf->dwFlags & DDPF_ZBUFFER)) {
			if (pf->dwZBufferBitDepth <= 16u) {
				fmt = D3DFMT_D16; bypp = 2u; texDt = 0u;
			} else if (pf->dwStencilBitDepth != 0u || (pf->dwFlags & DDPF_STENCILBUFFER)) {
				fmt = D3DFMT_D24S8; bypp = 4u; texDt = 0u;
			} else {
				fmt = D3DFMT_D24X8; bypp = 4u; texDt = 0u;
			}
		} else if (pf->dwFlags & DDPF_RGB) {
			if (pf->dwRGBBitCount == 32u) {
				bypp = 4u;
				texDt = R128_DATATYPE_ARGB8888;
				hasAlpha = (pf->dwFlags & DDPF_ALPHAPIXELS) != 0;
				fmt = hasAlpha ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8;
			} else if (pf->dwRGBBitCount == 16u) {
				bypp = 2u;
				if (pf->dwRBitMask == 0xF800u) {
					fmt = D3DFMT_R5G6B5; texDt = R128_DATATYPE_RGB565; hasAlpha = FALSE;
				} else if (pf->dwRBitMask == 0x0F00u) {
					fmt = D3DFMT_A4R4G4B4; texDt = R128_DATATYPE_ARGB4444; hasAlpha = TRUE;
				} else {
					hasAlpha = (pf->dwFlags & DDPF_ALPHAPIXELS) != 0;
					fmt = hasAlpha ? D3DFMT_A1R5G5B5 : D3DFMT_X1R5G5B5;
					texDt = R128_DATATYPE_ARGB1555;
				}
			}
		}
	}

	if (pBypp != NULL) *pBypp = bypp;
	if (pTexDt != NULL) *pTexDt = texDt;
	if (pbHasAlpha != NULL) *pbHasAlpha = hasAlpha;
	return fmt;
}

// Per-DDLocal surface handle table management.

static PR128_D3D_SURF_TABLE
R128FindSurfTable(PR128_PDEV ppdev, PDD_DIRECTDRAW_LOCAL lpDDLcl, BOOL bCreate)
{
	PR128_D3D_SURF_TABLE tbl;

	for (tbl = ppdev->pD3dSurfTables; tbl != NULL; tbl = tbl->pNext) {
		if (tbl->lpDDLcl == lpDDLcl) {
			return tbl;
		}
	}
	if (!bCreate) {
		return NULL;
	}
	tbl = (PR128_D3D_SURF_TABLE)EngAllocMem(FL_ZERO_MEMORY, sizeof(R128_D3D_SURF_TABLE), R128_ALLOC_TAG);
	if (tbl == NULL) {
		return NULL;
	}
	tbl->lpDDLcl = lpDDLcl;
	tbl->pNext = ppdev->pD3dSurfTables;
	ppdev->pD3dSurfTables = tbl;
	return tbl;
}

static PR128_D3D_SURF
R128LookupSurf(PR128_PDEV ppdev, PDD_DIRECTDRAW_LOCAL lpDDLcl, DWORD handle)
{
	PR128_D3D_SURF_TABLE tbl;

	if (handle == 0 || lpDDLcl == NULL) {
		return NULL;
	}
	tbl = R128FindSurfTable(ppdev, lpDDLcl, FALSE);
	if (tbl == NULL || handle >= tbl->ulCapacity || !tbl->pSurfs[handle].bValid) {
		return NULL;
	}
	return &tbl->pSurfs[handle];
}

static BOOL
R128EnsureSurfCapacity(PR128_D3D_SURF_TABLE tbl, DWORD handle)
{
	ULONG newCap;
	PR128_D3D_SURF newArr;

	if (handle < tbl->ulCapacity) {
		return TRUE;
	}
	if (handle > 65536u) {
		return FALSE;
	}
	newCap = (tbl->ulCapacity == 0) ? 256u : tbl->ulCapacity;
	while (newCap <= handle) {
		newCap <<= 1;
	}
	newArr = (PR128_D3D_SURF)EngAllocMem(FL_ZERO_MEMORY, newCap * sizeof(R128_D3D_SURF), R128_ALLOC_TAG);
	if (newArr == NULL) {
		return FALSE;
	}
	if (tbl->pSurfs != NULL) {
		memcpy(newArr, tbl->pSurfs, tbl->ulCapacity * sizeof(R128_D3D_SURF));
		EngFreeMem(tbl->pSurfs);
	}
	tbl->pSurfs = newArr;
	tbl->ulCapacity = newCap;
	return TRUE;
}

static VOID
R128RecordSurface(PR128_PDEV ppdev, PR128_D3D_SURF_TABLE tbl, PDD_SURFACE_LOCAL lcl)
{
	DWORD handle;
	PDD_SURFACE_GLOBAL gbl;
	PR128_D3D_SURF s;
	ULONG bypp = 0, texDt = 0;
	BOOL hasAlpha = FALSE;
	D3DFORMAT fmt;

	if (lcl == NULL || lcl->lpGbl == NULL || lcl->lpSurfMore == NULL) {
		return;
	}
	gbl = lcl->lpGbl;
	gbl->dwReserved1 = 0;
	handle = lcl->lpSurfMore->dwSurfaceHandle;
	if (handle == 0) {
		return;
	}

	// dxg.sys calls CreateSurfaceEx with fpVidMem == 0 on non-primary surfaces when freeing them.
	if (gbl->fpVidMem == 0 && !(lcl->ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE)) {
		if (handle < tbl->ulCapacity) {
			tbl->pSurfs[handle].bValid = FALSE;
		}
		return;
	}

	if (!R128EnsureSurfCapacity(tbl, handle)) {
		return;
	}

	fmt = R128DecodePixelFormat(ppdev, lcl, &bypp, &texDt, &hasAlpha);
	s = &tbl->pSurfs[handle];
	memset(s, 0, sizeof(*s));
	s->bValid = TRUE;
	s->bSysMem = (lcl->ddsCaps.dwCaps & DDSCAPS_SYSTEMMEMORY) != 0;
	s->bHasAlpha = hasAlpha;
	if (s->bSysMem) {
		s->pvSysMem = (PBYTE)gbl->fpVidMem;
	} else {
		s->ulVramOffset = (ULONG)gbl->fpVidMem;
	}
	s->cx = (ULONG)gbl->wWidth;
	s->cy = (ULONG)gbl->wHeight;
	s->lPitch = gbl->lPitch;
	s->ulBypp = (bypp != 0) ? bypp : ppdev->ulBypp;
	s->ulPitchPixels = (s->ulBypp != 0) ? ((ULONG)gbl->lPitch / s->ulBypp) : 0u;
	s->fmt = fmt;
	s->ulTexDatatype = texDt;
	s->ulLog2W = R128D3dLog2(s->cx);
	s->ulLog2H = R128D3dLog2(s->cy);

	// Walk attached mipmap chain (if any) so both base and mip sublevels are ready for sampling & TexBlt.
	{
		PDD_SURFACE_LOCAL cur = lcl;
		ULONG lvl = 0;
		while (cur != NULL && cur->lpGbl != NULL && lvl < R128_D3D_MAX_MIPS) {
			PDD_ATTACHLIST att;
			PDD_SURFACE_LOCAL next = NULL;

			s->ulMipOffsets[lvl] = s->bSysMem ? 0u : (ULONG)cur->lpGbl->fpVidMem;
			s->pMipSysPtrs[lvl] = s->bSysMem ? (PBYTE)cur->lpGbl->fpVidMem : NULL;
			s->lMipPitches[lvl] = cur->lpGbl->lPitch;
			s->ulMipW[lvl] = (ULONG)cur->lpGbl->wWidth;
			s->ulMipH[lvl] = (ULONG)cur->lpGbl->wHeight;
			lvl++;

			if (!(cur->ddsCaps.dwCaps & DDSCAPS_MIPMAP)) {
				break;
			}
			for (att = cur->lpAttachList; att != NULL; att = att->lpLink) {
				if (att->lpAttached != NULL &&
				    (att->lpAttached->ddsCaps.dwCaps & DDSCAPS_TEXTURE) &&
				    att->lpAttached != lcl && att->lpAttached != cur) {
					next = att->lpAttached;
					break;
				}
			}
			cur = next;
		}
		s->ulMipCount = lvl;
	}
}

static VOID
R128RecordSurfaceTree(PR128_PDEV ppdev, PR128_D3D_SURF_TABLE tbl, PDD_SURFACE_LOCAL lcl, ULONG depth)
{
	PDD_ATTACHLIST att;

	if (lcl == NULL || depth > 16u) {
		return;
	}
	R128RecordSurface(ppdev, tbl, lcl);
	for (att = lcl->lpAttachList; att != NULL; att = att->lpLink) {
		if (att->lpAttached != NULL && att->lpAttached != lcl) {
			R128RecordSurfaceTree(ppdev, tbl, att->lpAttached, depth + 1u);
		}
	}
}

static DWORD APIENTRY
R128DdGetDriverState(PDD_GETDRIVERSTATEDATA lpGds)
{
	if (lpGds != NULL) {
		lpGds->ddRVal = S_FALSE;
	}
	return DDHAL_DRIVER_NOTHANDLED;
}

DWORD APIENTRY
R128DdCreateSurfaceEx(PDD_CREATESURFACEEXDATA lpCreateEx)
{
	PR128_PDEV ppdev;
	PR128_D3D_SURF_TABLE tbl;

	if (lpCreateEx == NULL || lpCreateEx->lpDDLcl == NULL || lpCreateEx->lpDDSLcl == NULL) {
		return DDHAL_DRIVER_HANDLED;
	}
	ppdev = (PR128_PDEV)lpCreateEx->lpDDLcl->lpGbl->dhpdev;
	if (ppdev == NULL) {
		lpCreateEx->ddRVal = DDERR_GENERIC;
		return DDHAL_DRIVER_HANDLED;
	}

	tbl = R128FindSurfTable(ppdev, lpCreateEx->lpDDLcl, TRUE);
	if (tbl == NULL) {
		lpCreateEx->ddRVal = DDERR_OUTOFMEMORY;
		return DDHAL_DRIVER_HANDLED;
	}

	R128RecordSurfaceTree(ppdev, tbl, lpCreateEx->lpDDSLcl, 0u);

	lpCreateEx->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

DWORD APIENTRY
R128DdDestroyDDLocal(PDD_DESTROYDDLOCALDATA lpDestroyDD)
{
	PR128_PDEV ppdev;
	PR128_D3D_SURF_TABLE *pp;

	if (lpDestroyDD == NULL || lpDestroyDD->pDDLcl == NULL) {
		return DDHAL_DRIVER_HANDLED;
	}
	ppdev = (PR128_PDEV)lpDestroyDD->pDDLcl->lpGbl->dhpdev;
	if (ppdev != NULL) {
		for (pp = &ppdev->pD3dSurfTables; *pp != NULL; pp = &(*pp)->pNext) {
			if ((*pp)->lpDDLcl == lpDestroyDD->pDDLcl) {
				PR128_D3D_SURF_TABLE dead = *pp;
				*pp = dead->pNext;
				if (dead->pSurfs != NULL) {
					EngFreeMem(dead->pSurfs);
				}
				EngFreeMem(dead);
				break;
			}
		}
	}
	lpDestroyDD->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

VOID
R128D3dDisable(PR128_PDEV ppdev)
{
	PR128_D3D_SURF_TABLE tbl, next;
	if (ppdev == NULL) {
		return;
	}
	tbl = ppdev->pD3dSurfTables;
	ppdev->pD3dSurfTables = NULL;
	while (tbl != NULL) {
		next = tbl->pNext;
		if (tbl->pSurfs != NULL) {
			EngFreeMem(tbl->pSurfs);
		}
		EngFreeMem(tbl);
		tbl = next;
	}
}

// D3D8 RenderState / TSS -> Rage 128 hardware state translators.

static ULONG
R128MapCmpFunc(DWORD d3dCmp)
{
	switch (d3dCmp) {
	case D3DCMP_NEVER:        return 0u;
	case D3DCMP_LESS:         return 1u;
	case D3DCMP_LESSEQUAL:    return 2u;
	case D3DCMP_EQUAL:        return 3u;
	case D3DCMP_GREATEREQUAL: return 4u;
	case D3DCMP_GREATER:      return 5u;
	case D3DCMP_NOTEQUAL:     return 6u;
	case D3DCMP_ALWAYS:
	default:                  return 7u;
	}
}

static ULONG
R128MapStencilOp(DWORD d3dOp)
{
	switch (d3dOp) {
	case D3DSTENCILOP_ZERO:    return 1u;
	case D3DSTENCILOP_REPLACE: return 2u;
	case D3DSTENCILOP_INCRSAT:
	case D3DSTENCILOP_INCR:    return 3u;
	case D3DSTENCILOP_DECRSAT:
	case D3DSTENCILOP_DECR:    return 4u;
	case D3DSTENCILOP_INVERT:  return 5u;
	case D3DSTENCILOP_KEEP:
	default:                   return 0u;
	}
}

static ULONG
R128MapBlendFactor(DWORD d3dBlend)
{
	switch (d3dBlend) {
	case D3DBLEND_ZERO:            return R128_ALPHA_BLEND_ZERO;
	case D3DBLEND_ONE:             return R128_ALPHA_BLEND_ONE;
	case D3DBLEND_SRCCOLOR:        return R128_ALPHA_BLEND_SRCCOLOR;
	case D3DBLEND_INVSRCCOLOR:     return R128_ALPHA_BLEND_INVSRCCOLOR;
	case D3DBLEND_SRCALPHA:        return R128_ALPHA_BLEND_SRCALPHA;
	case D3DBLEND_INVSRCALPHA:     return R128_ALPHA_BLEND_INVSRCALPHA;
	case D3DBLEND_DESTALPHA:       return R128_ALPHA_BLEND_DESTALPHA;
	case D3DBLEND_INVDESTALPHA:    return R128_ALPHA_BLEND_INVDESTALPHA;
	case D3DBLEND_DESTCOLOR:       return R128_ALPHA_BLEND_DESTCOLOR;
	case D3DBLEND_INVDESTCOLOR:    return R128_ALPHA_BLEND_INVDESTCOLOR;
	case D3DBLEND_SRCALPHASAT:     return R128_ALPHA_BLEND_SRCALPHASAT;
	case D3DBLEND_BOTHSRCALPHA:    return R128_ALPHA_BLEND_BOTHSRCALPHA;
	case D3DBLEND_BOTHINVSRCALPHA: return R128_ALPHA_BLEND_BOTHINVSRCALPHA;
	default:                       return R128_ALPHA_BLEND_ONE;
	}
}

static ULONG
R128MapTexAddress(DWORD addr, ULONG shift)
{
	ULONG v = 0u;
	switch (addr) {
	case D3DTADDRESS_MIRROR: v = 1u; break;
	case D3DTADDRESS_CLAMP:  v = 2u; break;
	case D3DTADDRESS_BORDER: v = 3u; break;
	case D3DTADDRESS_WRAP:
	default:                 v = 0u; break;
	}
	return v << shift;
}

static ULONG
R128MapColorArgToFactor(DWORD arg, BOOL isStage1)
{
	DWORD base = arg & D3DTA_SELECTMASK;
	BOOL comp = (arg & D3DTA_COMPLEMENT) != 0;
	BOOL alphaRep = (arg & D3DTA_ALPHAREPLICATE) != 0;

	if (base == D3DTA_TEXTURE) {
		if (alphaRep) {
			return comp ? R128_COLOR_FACTOR_NALPHA : R128_COLOR_FACTOR_ALPHA;
		}
		return comp ? R128_COLOR_FACTOR_NTEX : R128_COLOR_FACTOR_TEX;
	}
	if (base == D3DTA_TFACTOR) {
		return comp ? R128_COLOR_FACTOR_NCONST_COLOR : R128_COLOR_FACTOR_CONST_COLOR;
	}
	if (base == D3DTA_CURRENT && isStage1) {
		return R128_COLOR_FACTOR_PREV_COLOR;
	}
	return R128_COLOR_FACTOR_TEX;
}

static ULONG
R128MapColorArgToInput(DWORD arg, BOOL isStage1)
{
	DWORD base = arg & D3DTA_SELECTMASK;
	BOOL alphaRep = (arg & D3DTA_ALPHAREPLICATE) != 0;

	if (base == D3DTA_TFACTOR) {
		return alphaRep ? R128_INPUT_FACTOR_CONST_ALPHA : R128_INPUT_FACTOR_CONST_COLOR;
	}
	if (base == D3DTA_CURRENT && isStage1) {
		return alphaRep ? R128_INPUT_FACTOR_PREV_ALPHA : R128_INPUT_FACTOR_PREV_COLOR;
	}
	// Stage 0 D3DTA_CURRENT == D3DTA_DIFFUSE.
	return alphaRep ? R128_INPUT_FACTOR_INT_ALPHA : R128_INPUT_FACTOR_INT_COLOR;
}

static ULONG
R128MapAlphaArgToInput(DWORD arg, BOOL isStage1)
{
	DWORD base = arg & D3DTA_SELECTMASK;
	if (base == D3DTA_TFACTOR) {
		return R128_INP_FACTOR_A_CONST_ALPHA;
	}
	if (base == D3DTA_CURRENT && isStage1) {
		return R128_INP_FACTOR_A_PREV_ALPHA;
	}
	return R128_INP_FACTOR_A_INT_ALPHA;
}

static ULONG
R128BuildCombineReg(PR128_D3D_CTX ctx, ULONG stage, BOOL texHasAlpha)
{
	BOOL isStage1 = (stage == 1u);
	DWORD cop = ctx->tss[stage][D3DTSS_COLOROP];
	DWORD carg1 = ctx->tss[stage][D3DTSS_COLORARG1];
	DWORD carg2 = ctx->tss[stage][D3DTSS_COLORARG2];
	DWORD aop = ctx->tss[stage][D3DTSS_ALPHAOP];
	DWORD aarg1 = ctx->tss[stage][D3DTSS_ALPHAARG1];
	DWORD aarg2 = ctx->tss[stage][D3DTSS_ALPHAARG2];
	ULONG cf, inf, cfn;
	ULONG af, ina, afn;

	// Normalize arg order so D3DTA_TEXTURE sits in color-factor slot when present.
	if ((carg2 & D3DTA_SELECTMASK) == D3DTA_TEXTURE && (carg1 & D3DTA_SELECTMASK) != D3DTA_TEXTURE) {
		if (cop != D3DTOP_SELECTARG1 && cop != D3DTOP_SELECTARG2 &&
		    cop != D3DTOP_BLENDDIFFUSEALPHA && cop != D3DTOP_BLENDTEXTUREALPHA &&
		    cop != D3DTOP_BLENDFACTORALPHA) {
			DWORD tmp = carg1; carg1 = carg2; carg2 = tmp;
		}
	}

	if (cop == D3DTOP_SELECTARG1) {
		if ((carg1 & D3DTA_SELECTMASK) == D3DTA_TEXTURE || (carg1 & D3DTA_SELECTMASK) == D3DTA_TFACTOR) {
			cfn = R128_COMB_COPY;
			cf = R128MapColorArgToFactor(carg1, isStage1);
			inf = R128_INPUT_FACTOR_INT_COLOR;
		} else {
			cfn = R128_COMB_COPY_INP;
			cf = R128_COLOR_FACTOR_TEX;
			inf = R128MapColorArgToInput(carg1, isStage1);
		}
	} else if (cop == D3DTOP_SELECTARG2) {
		if ((carg2 & D3DTA_SELECTMASK) == D3DTA_TEXTURE || (carg2 & D3DTA_SELECTMASK) == D3DTA_TFACTOR) {
			cfn = R128_COMB_COPY;
			cf = R128MapColorArgToFactor(carg2, isStage1);
			inf = R128_INPUT_FACTOR_INT_COLOR;
		} else {
			cfn = R128_COMB_COPY_INP;
			cf = R128_COLOR_FACTOR_TEX;
			inf = R128MapColorArgToInput(carg2, isStage1);
		}
	} else {
		cf = R128MapColorArgToFactor(carg1, isStage1);
		inf = R128MapColorArgToInput(carg2, isStage1);
		switch (cop) {
		case D3DTOP_MODULATE:          cfn = R128_COMB_MODULATE; break;
		case D3DTOP_MODULATE2X:        cfn = R128_COMB_MODULATE2X; break;
		case D3DTOP_MODULATE4X:        cfn = R128_COMB_MODULATE4X; break;
		case D3DTOP_ADD:               cfn = R128_COMB_ADD; break;
		case D3DTOP_ADDSIGNED:         cfn = R128_COMB_ADDSIGNED; break;
		case D3DTOP_ADDSIGNED2X:       cfn = R128_COMB_ADDSIGNED2X; break;
		case D3DTOP_BLENDDIFFUSEALPHA: cfn = R128_COMB_BLEND_ITERATE_ALPHA; break;
		case D3DTOP_BLENDTEXTUREALPHA: cfn = R128_COMB_BLEND_TEX_ALPHA; break;
		case D3DTOP_BLENDFACTORALPHA:  cfn = R128_COMB_BLEND_CONST_ALPHA; break;
		default:                       cfn = R128_COMB_MODULATE; break;
		}
	}

	// Alpha combiner.
	if (aop == D3DTOP_DISABLE) {
		afn = R128_COMB_ALPHA_COPY_INP;
		af = R128_ALPHA_FACTOR_TEX_ALPHA;
		ina = isStage1 ? R128_INP_FACTOR_A_PREV_ALPHA : R128_INP_FACTOR_A_INT_ALPHA;
	} else if (aop == D3DTOP_SELECTARG1) {
		if ((aarg1 & D3DTA_SELECTMASK) == D3DTA_TEXTURE && texHasAlpha) {
			if (aarg1 & D3DTA_COMPLEMENT) {
				afn = R128_COMB_ALPHA_COPY;
				af = R128_ALPHA_FACTOR_NTEX_ALPHA;
			} else {
				afn = R128_COMB_ALPHA_DIS;
				af = R128_ALPHA_FACTOR_TEX_ALPHA;
			}
			ina = R128_INP_FACTOR_A_INT_ALPHA;
		} else {
			afn = R128_COMB_ALPHA_COPY_INP;
			af = R128_ALPHA_FACTOR_TEX_ALPHA;
			ina = R128MapAlphaArgToInput(
				((aarg1 & D3DTA_SELECTMASK) == D3DTA_TEXTURE) ? D3DTA_CURRENT : aarg1, isStage1);
		}
	} else if (aop == D3DTOP_SELECTARG2) {
		if ((aarg2 & D3DTA_SELECTMASK) == D3DTA_TEXTURE && texHasAlpha) {
			if (aarg2 & D3DTA_COMPLEMENT) {
				afn = R128_COMB_ALPHA_COPY;
				af = R128_ALPHA_FACTOR_NTEX_ALPHA;
			} else {
				afn = R128_COMB_ALPHA_DIS;
				af = R128_ALPHA_FACTOR_TEX_ALPHA;
			}
			ina = R128_INP_FACTOR_A_INT_ALPHA;
		} else {
			afn = R128_COMB_ALPHA_COPY_INP;
			af = R128_ALPHA_FACTOR_TEX_ALPHA;
			ina = R128MapAlphaArgToInput(
				((aarg2 & D3DTA_SELECTMASK) == D3DTA_TEXTURE) ? D3DTA_CURRENT : aarg2, isStage1);
		}
	} else {
		DWORD texArg = aarg1, inpArg = aarg2;
		if ((aarg2 & D3DTA_SELECTMASK) == D3DTA_TEXTURE && (aarg1 & D3DTA_SELECTMASK) != D3DTA_TEXTURE) {
			texArg = aarg2; inpArg = aarg1;
		}
		af = (texArg & D3DTA_COMPLEMENT) ? R128_ALPHA_FACTOR_NTEX_ALPHA : R128_ALPHA_FACTOR_TEX_ALPHA;
		ina = R128MapAlphaArgToInput(inpArg, isStage1);
		if (!texHasAlpha && aop == D3DTOP_MODULATE && (texArg & D3DTA_SELECTMASK) == D3DTA_TEXTURE) {
			// 1.0 * inp == inp for X8R8G8B8 / X1R5G5B5 / R5G6B5 textures.
			afn = R128_COMB_ALPHA_COPY_INP;
		} else {
			switch (aop) {
			case D3DTOP_MODULATE:    afn = R128_COMB_ALPHA_MODULATE; break;
			case D3DTOP_MODULATE2X:  afn = R128_COMB_ALPHA_MODULATE2X; break;
			case D3DTOP_MODULATE4X:  afn = R128_COMB_ALPHA_MODULATE4X; break;
			case D3DTOP_ADD:         afn = R128_COMB_ALPHA_ADD; break;
			case D3DTOP_ADDSIGNED:   afn = R128_COMB_ALPHA_ADDSIGNED; break;
			case D3DTOP_ADDSIGNED2X: afn = R128_COMB_ALPHA_ADDSIGNED2X; break;
			default:                 afn = R128_COMB_ALPHA_MODULATE; break;
			}
		}
	}

	return cfn | cf | inf | afn | af | ina;
}

static ULONG
R128BuildTexCntlReg(PR128_D3D_CTX ctx, ULONG stage, PR128_D3D_SURF tex, BOOL bSecSt)
{
	DWORD minF = ctx->tss[stage][D3DTSS_MINFILTER];
	DWORD magF = ctx->tss[stage][D3DTSS_MAGFILTER];
	DWORD mipF = ctx->tss[stage][D3DTSS_MIPFILTER];
	DWORD addrU = ctx->tss[stage][D3DTSS_ADDRESSU];
	DWORD addrV = ctx->tss[stage][D3DTSS_ADDRESSV];
	ULONG cntl = tex->ulTexDatatype;
	BOOL useMips = (tex->ulMipCount > 1u && mipF != D3DTEXF_NONE);

	if (stage == 1u && bSecSt) {
		cntl |= R128_SEC_SELECT_SEC_ST;
	}
	if (magF == D3DTEXF_LINEAR) {
		cntl |= R128_MAG_BLEND_LINEAR;
	} else {
		cntl |= R128_MAG_BLEND_NEAREST;
	}
	if (useMips) {
		if (mipF == D3DTEXF_LINEAR && minF == D3DTEXF_LINEAR) {
			cntl |= R128_MIN_BLEND_TRILINEAR;
		} else if (minF == D3DTEXF_LINEAR) {
			cntl |= R128_MIN_BLEND_MIP_LINEAR;
		} else {
			cntl |= R128_MIN_BLEND_MIP_NEAREST;
		}
	} else {
		cntl |= R128_MIP_MAP_DISABLE;
		cntl |= (minF == D3DTEXF_LINEAR) ? R128_MIN_BLEND_LINEAR : R128_MIN_BLEND_NEAREST;
	}

	cntl |= R128MapTexAddress(addrU, 8u);
	cntl |= R128MapTexAddress(addrV, 11u);
	return cntl;
}

static ULONG
R128PackTexSizePitch(PR128_D3D_SURF tex, BOOL useMips)
{
	ULONG l2w = tex->ulLog2W;
	ULONG l2h = tex->ulLog2H;
	ULONG sz = (l2w > l2h) ? l2w : l2h;
	ULONG minSz = sz;

	if (useMips && tex->ulMipCount > 1u) {
		ULONG last = tex->ulMipCount - 1u;
		minSz = (sz > last) ? (sz - last) : 0u;
	}
	return (l2w << R128_TEX_PITCH_SHIFT) |
	       (sz << R128_TEX_SIZE_SHIFT) |
	       (l2h << R128_TEX_HEIGHT_SHIFT) |
	       (minSz << R128_TEX_MIN_SIZE_SHIFT);
}

static VOID
R128FillTexMipSlots(PR128_D3D_SURF tex, ULONG slots[R128_D3D_MAX_MIPS])
{
	ULONG sz = (tex->ulLog2W > tex->ulLog2H) ? tex->ulLog2W : tex->ulLog2H;
	ULONG i;

	// Rage 128 mip offset slots are indexed by log2(levelSize), with base in slot `sz`.
	for (i = 0; i < R128_D3D_MAX_MIPS; i++) {
		slots[i] = tex->ulMipOffsets[0];
	}
	for (i = 0; i < tex->ulMipCount && i <= sz; i++) {
		slots[sz - i] = tex->ulMipOffsets[i];
	}
	if (tex->ulMipCount > 0 && sz >= tex->ulMipCount) {
		ULONG smallest = tex->ulMipOffsets[tex->ulMipCount - 1u];
		for (i = 0; i < sz - (tex->ulMipCount - 1u); i++) {
			slots[i] = smallest;
		}
	}
}

static VOID
R128D3dSyncState(PR128_D3D_CTX ctx)
{
	PR128_PDEV ppdev = ctx->ppdev;
	PR128_D3D_SURF rt, zb, t0, t1;
	ULONG dirty;
	BOOL bNeedTexFlush;

	if (ctx->ulStateGen != ppdev->ul3dStateGen || !ppdev->b3dSetupDone) {
		ctx->ulDirty = R128_DIRTY_ALL;
		ctx->bFlushTexCache = TRUE;
	}
	if (ppdev->bTexCacheDirty) {
		ctx->bFlushTexCache = TRUE;
		ctx->ulDirty |= (R128_DIRTY_TEX0 | R128_DIRTY_TEX1 | R128_DIRTY_STATE);
	}
	dirty = ctx->ulDirty;
	if (dirty == 0) {
		return;
	}

	rt = R128LookupSurf(ppdev, ctx->lpDDLcl, ctx->hRenderTarget);
	zb = R128LookupSurf(ppdev, ctx->lpDDLcl, ctx->hZBuffer);
	t0 = (ctx->tss[0][D3DTSS_COLOROP] != D3DTOP_DISABLE && ctx->hTex[0] != 0)
		? R128LookupSurf(ppdev, ctx->lpDDLcl, ctx->hTex[0]) : NULL;
	t1 = (t0 != NULL && ctx->tss[1][D3DTSS_COLOROP] != D3DTOP_DISABLE && ctx->hTex[1] != 0)
		? R128LookupSurf(ppdev, ctx->lpDDLcl, ctx->hTex[1]) : NULL;
	if (t0 != NULL && (t0->bSysMem || t0->ulTexDatatype == 0)) t0 = NULL;
	if (t1 != NULL && (t1->bSysMem || t1->ulTexDatatype == 0)) t1 = NULL;

	ctx->bStage0On = (t0 != NULL);
	ctx->bStage1On = (t1 != NULL);
	ctx->ulUvIndex0 = ctx->tss[0][D3DTSS_TEXCOORDINDEX] & 7u;
	ctx->ulUvIndex1 = ctx->tss[1][D3DTSS_TEXCOORDINDEX] & 7u;
	ctx->bStage1UsesSecSt = (ctx->bStage1On && ctx->ulUvIndex1 != ctx->ulUvIndex0);

	// Common 3D setup + dynamic TEX_CACHE_SPLIT (full 16 KB for single-TMU, 8+8 KB for dual-TMU).
	if (!ppdev->b3dSetupDone || ctx->ulStateGen != ppdev->ul3dStateGen ||
	    (dirty & (R128_DIRTY_TEX0 | R128_DIRTY_TEX1))) {
		ULONG scale3d =
			R128_SCALE_DITHER_TABLE |
			R128_TEX_CACHE_SIZE_FULL |
			R128_DITHER_INIT_RESET |
			R128_SCALE_3D_TEXMAP_SHADE |
			R128_SCALE_PIX_REPLICATE |
			R128_TEX_MAP_ALPHA_IN_TEXTURE |
			R128_TEX_CACHE_LINE_SIZE_4QW;
		if (t1 != NULL) {
			scale3d |= R128_TEX_CACHE_SPLIT;
		}
		R128CceWait(ppdev, 8u);
		R128CceEmitReg(ppdev, R128_SCALE_3D_CNTL, scale3d);
		if (!ppdev->b3dSetupDone || ctx->ulStateGen != ppdev->ul3dStateGen) {
			R128CceEmitReg(ppdev, R128_SETUP_CNTL,
				R128_COLOR_GOURAUD |
				R128_PRIM_TYPE_TRI |
				R128_TEXTURE_ST_MULT_W |
				R128_STARTING_VERTEX_1 |
				R128_ENDING_VERTEX_3 |
				R128_SUB_PIX_4BITS);
			R128CceEmitReg(ppdev, R128_WINDOW_XY_OFFSET, 0u);
		}
		ppdev->b3dSetupDone = TRUE;
	}

	// Destination render target, viewport scissor, and color write mask.
	if ((dirty & (R128_DIRTY_DST | R128_DIRTY_STATE)) && rt != NULL && !rt->bSysMem) {
		ULONG dstType = (rt->ulBypp == 2u) ? R128_GMC_DST_16BPP : R128_GMC_DST_32BPP;
		ULONG gmc = R128_GMC_DST_PITCH_OFFSET_CNTL |
		            R128_GMC_DST_CLIPPING |
		            R128_GMC_BRUSH_SOLID_COLOR |
		            dstType |
		            R128_GMC_SRC_DATATYPE_COLOR |
		            R128_GMC_ROP3_SRCCOPY |
		            R128_GMC_DP_SRC_RECT |
		            R128_GMC_3D_FCN_EN |
		            R128_GMC_CLR_CMP_CNTL_DIS |
		            R128_GMC_AUX_CLIP_DIS |
		            R128_GMC_WR_MSK_DIS;
		LONG scL = ctx->vpX;
		LONG scT = ctx->vpY;
		LONG scR = ctx->vpX + ctx->vpW;
		LONG scB = ctx->vpY + ctx->vpH;
		DWORD cwe = ctx->rs[D3DRS_COLORWRITEENABLE];
		ULONG planeMask = 0u;

		if (scL < 0) scL = 0;
		if (scT < 0) scT = 0;
		if (scR > (LONG)rt->cx) scR = (LONG)rt->cx;
		if (scB > (LONG)rt->cy) scB = (LONG)rt->cy;
		if (scR <= scL) scR = scL + 1;
		if (scB <= scT) scB = scT + 1;

		if (rt->ulBypp == 4u) {
			if (cwe & D3DCOLORWRITEENABLE_ALPHA) planeMask |= 0xFF000000u;
			if (cwe & D3DCOLORWRITEENABLE_RED)   planeMask |= 0x00FF0000u;
			if (cwe & D3DCOLORWRITEENABLE_GREEN) planeMask |= 0x0000FF00u;
			if (cwe & D3DCOLORWRITEENABLE_BLUE)  planeMask |= 0x000000FFu;
		} else {
			if (cwe & D3DCOLORWRITEENABLE_RED)   planeMask |= 0xF800u;
			if (cwe & D3DCOLORWRITEENABLE_GREEN) planeMask |= 0x07E0u;
			if (cwe & D3DCOLORWRITEENABLE_BLUE)  planeMask |= 0x001Fu;
		}
		if (planeMask == 0u) {
			planeMask = 0xFFFFFFFFu;
		}

		ctx->ulDstBypp = rt->ulBypp;
		ctx->ulDstDataType = dstType;

		R128CceWait(ppdev, 12u);
		R128CceEmitReg(ppdev, R128_DP_GUI_MASTER_CNTL, gmc);
		R128CceEmitReg(ppdev, R128_DST_PITCH_OFFSET,
			R128_PACK_PITCH_OFFSET(rt->ulVramOffset, rt->ulPitchPixels));
		R128CceEmitReg(ppdev, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
		R128CceEmitReg(ppdev, R128_SC_TOP_LEFT, ((ULONG)scT << 16) | ((ULONG)scL & 0x3FFFu));
		R128CceEmitReg(ppdev, R128_SC_BOTTOM_RIGHT,
			((ULONG)(scB - 1) << 16) | ((ULONG)(scR - 1) & 0x3FFFu));
		R128CceEmitReg(ppdev, R128_PLANE_3D_MASK_C, planeMask);
	}

	// FPU setup: culling, fill mode, flat vs Gouraud shading.
	if (dirty & R128_DIRTY_FPU) {
		ULONG modeBits = 3u; // SOLID
		ULONG frontBits, backBits, fpu;
		DWORD cull = ctx->rs[D3DRS_CULLMODE];
		DWORD fill = ctx->rs[D3DRS_FILLMODE];
		DWORD shade = ctx->rs[D3DRS_SHADEMODE];

		if (fill == D3DFILL_POINT) modeBits = 1u;
		else if (fill == D3DFILL_WIREFRAME) modeBits = 2u;

		if (cull == D3DCULL_NONE) {
			fpu = R128_FRONT_DIR_CW;
			frontBits = modeBits << 3;
			backBits = modeBits << 1;
		} else if (cull == D3DCULL_CW) {
			fpu = R128_FRONT_DIR_CCW;
			frontBits = modeBits << 3;
			backBits = R128_BACKFACE_NONE;
		} else {
			// Default D3DCULL_CCW: CW is front, CCW is back (culled).
			fpu = R128_FRONT_DIR_CW;
			frontBits = modeBits << 3;
			backBits = R128_BACKFACE_NONE;
		}

		fpu |= frontBits | backBits |
		       ((shade == D3DSHADE_FLAT) ? R128_FPU_COLOR_FLAT : R128_FPU_COLOR_GOURAUD) |
		       R128_FPU_SUB_PIX_4BITS |
		       R128_FPU_MODE_3D |
		       R128_TRAP_BITS_DISABLE |
		       R128_XFACTOR_2 |
		       R128_YFACTOR_2 |
		       R128_FLAT_SHADE_VERTEX_D3D |
		       R128_FPU_ROUND_TRUNCATE |
		       R128_WM_SEL_8DW;

		R128CceWait(ppdev, 2u);
		R128CceEmitReg(ppdev, R128_PM4_VC_FPU_SETUP, fpu);
	}

	// Z / Stencil buffer state.
	if (dirty & (R128_DIRTY_Z | R128_DIRTY_STATE)) {
		if (zb != NULL && !zb->bSysMem) {
			ULONG zWidth = (zb->fmt == D3DFMT_D16) ? R128_Z_PIX_WIDTH_16 : R128_Z_PIX_WIDTH_24;
			ULONG zSten = zWidth |
			              (R128MapCmpFunc(ctx->rs[D3DRS_ZFUNC]) << R128_Z_TEST_SHIFT) |
			              (R128MapCmpFunc(ctx->rs[D3DRS_STENCILFUNC]) << R128_STENCIL_TEST_SHIFT) |
			              (R128MapStencilOp(ctx->rs[D3DRS_STENCILFAIL]) << R128_STENCIL_FAIL_SHIFT) |
			              (R128MapStencilOp(ctx->rs[D3DRS_STENCILPASS]) << R128_STENCIL_ZPASS_SHIFT) |
			              (R128MapStencilOp(ctx->rs[D3DRS_STENCILZFAIL]) << R128_STENCIL_ZFAIL_SHIFT);
			ULONG srm = (ctx->rs[D3DRS_STENCILREF] & 0xFFu) |
			            ((ctx->rs[D3DRS_STENCILMASK] & 0xFFu) << 16) |
			            ((ctx->rs[D3DRS_STENCILWRITEMASK] & 0xFFu) << 24);
			R128CceWait(ppdev, 8u);
			R128CceEmitReg(ppdev, R128_Z_OFFSET_C, zb->ulVramOffset);
			R128CceEmitReg(ppdev, R128_Z_PITCH_C, (zb->ulPitchPixels >> 3) & 0x3FFu);
			R128CceEmitReg(ppdev, R128_Z_STEN_CNTL_C, zSten);
			R128CceEmitReg(ppdev, R128_STEN_REF_MASK_C, srm);
		}
	}

	// Blend, alpha test, fog, constant color, and TEX_CNTL_C (emitted BEFORE PRIM/SEC_TEX per r128 DRM).
	bNeedTexFlush = (t0 != NULL && (ctx->bFlushTexCache || ppdev->bTexCacheDirty));
	if (dirty & (R128_DIRTY_STATE | R128_DIRTY_Z | R128_DIRTY_TEX0 | R128_DIRTY_TEX1)) {
		ULONG misc = R128_MISC_SCALE_3D_TEXMAP_SHADE | R128_MISC_SCALE_PIX_REPLICATE;
		ULONG texCntl = (0x3Fu << R128_LOD_BIAS_SHIFT);
		ULONG blendOp = (ctx->rs[D3DRS_BLENDOP] == D3DBLENDOP_SUBTRACT)
			? R128_ALPHA_COMB_SUB_CLAMP : R128_ALPHA_COMB_ADD_CLAMP;

		misc |= (ctx->rs[D3DRS_ALPHAREF] & 0xFFu);
		misc |= blendOp;
		misc |= R128_FOG_VERTEX;
		misc |= (R128MapBlendFactor(ctx->rs[D3DRS_SRCBLEND]) << R128_ALPHA_BLEND_SRC_SHIFT);
		misc |= (R128MapBlendFactor(ctx->rs[D3DRS_DESTBLEND]) << R128_ALPHA_BLEND_DST_SHIFT);
		misc |= (R128MapCmpFunc(ctx->rs[D3DRS_ALPHAFUNC]) << R128_ALPHA_TEST_SHIFT);

		if (zb != NULL && !zb->bSysMem) {
			if (ctx->rs[D3DRS_ZENABLE] != D3DZB_FALSE) {
				texCntl |= R128_Z_ENABLE;
				if (ctx->rs[D3DRS_ZWRITEENABLE]) {
					texCntl |= R128_Z_WRITE_ENABLE;
				}
			}
			if (ctx->rs[D3DRS_STENCILENABLE] && zb->fmt == D3DFMT_D24S8) {
				texCntl |= R128_STENCIL_ENABLE;
			}
		}
		if (t0 != NULL) {
			texCntl |= R128_TEXMAP_ENABLE;
			if (t1 != NULL) {
				texCntl |= R128_SEC_TEXMAP_ENABLE;
			}
		}
		if (ctx->rs[D3DRS_FOGENABLE])       texCntl |= R128_FOG_ENABLE;
		if (ctx->rs[D3DRS_DITHERENABLE])    texCntl |= R128_DITHER_ENABLE;
		if (ctx->rs[D3DRS_ALPHABLENDENABLE]) texCntl |= R128_ALPHA_ENABLE;
		if (ctx->rs[D3DRS_ALPHATESTENABLE]) texCntl |= R128_ALPHA_TEST_ENABLE;
		if (ctx->rs[D3DRS_SPECULARENABLE])  texCntl |= R128_SPECULAR_ENABLE;

		R128CceWait(ppdev, 12u);
		R128CceEmitReg(ppdev, R128_MISC_3D_STATE_CNTL_REG, misc);
		R128CceEmitReg(ppdev, R128_FOG_COLOR_C, ctx->rs[D3DRS_FOGCOLOR] & 0x00FFFFFFu);
		R128CceEmitReg(ppdev, R128_CONSTANT_COLOR_C, ctx->rs[D3DRS_TEXTUREFACTOR]);
		if (bNeedTexFlush) {
			// Guarantee a clean 0 -> 1 TEX_CACHE_FLUSH edge and flush/invalidate pixel cache first.
			R128CceEmitReg(ppdev, R128_PC_GUI_CTLSTAT, R128_PC_RI_GUI | R128_PC_FLUSH_GUI);
			R128CceEmitReg(ppdev, R128_TEX_CNTL_C, texCntl);
			R128CceEmitReg(ppdev, R128_TEX_CNTL_C, texCntl | R128_TEX_CACHE_FLUSH);
			ctx->bFlushTexCache = FALSE;
			ppdev->bTexCacheDirty = FALSE;
		} else {
			R128CceEmitReg(ppdev, R128_TEX_CNTL_C, texCntl);
		}
	}

	// Texture unit 0 & 1 bindings + combiners (burst-written with TEX_SIZE_PITCH_C before offsets).
	if (dirty & (R128_DIRTY_TEX0 | R128_DIRTY_TEX1)) {
		ULONG txSize = 0u;
		ULONG i;
		if (t0 != NULL) {
			BOOL mips0 = (t0->ulMipCount > 1u && ctx->tss[0][D3DTSS_MIPFILTER] != D3DTEXF_NONE);
			txSize |= R128PackTexSizePitch(t0, mips0);
		}
		if (t1 != NULL) {
			BOOL mips1 = (t1->ulMipCount > 1u && ctx->tss[1][D3DTSS_MIPFILTER] != D3DTEXF_NONE);
			txSize |= (R128PackTexSizePitch(t1, mips1) << 16);
		}
		if (t0 != NULL) {
			ULONG cntl0 = R128BuildTexCntlReg(ctx, 0u, t0, FALSE);
			ULONG comb0 = R128BuildCombineReg(ctx, 0u, t0->bHasAlpha);
			ULONG slots0[R128_D3D_MAX_MIPS];
			R128FillTexMipSlots(t0, slots0);
			R128CceWait(ppdev, 18u);
			R128CceEmit(ppdev, R128_CCE_PACKET0(R128_PRIM_TEX_CNTL_C, 13u));
			R128CceEmit(ppdev, cntl0);
			R128CceEmit(ppdev, comb0);
			R128CceEmit(ppdev, txSize);
			for (i = 0; i < R128_D3D_MAX_MIPS; i++) {
				R128CceEmit(ppdev, slots0[i]);
			}
			R128CceEmitReg(ppdev, R128_PRIM_TEX_BORDER_COLOR_C, ctx->tss[0][D3DTSS_BORDERCOLOR]);
		}
		if (t1 != NULL) {
			ULONG cntl1 = R128BuildTexCntlReg(ctx, 1u, t1, ctx->bStage1UsesSecSt);
			ULONG comb1 = R128BuildCombineReg(ctx, 1u, t1->bHasAlpha);
			ULONG slots1[R128_D3D_MAX_MIPS];
			R128FillTexMipSlots(t1, slots1);
			R128CceWait(ppdev, 16u);
			R128CceEmit(ppdev, R128_CCE_PACKET0(R128_SEC_TEX_CNTL_C, 12u));
			R128CceEmit(ppdev, cntl1);
			R128CceEmit(ppdev, comb1);
			for (i = 0; i < R128_D3D_MAX_MIPS; i++) {
				R128CceEmit(ppdev, slots1[i]);
			}
			R128CceEmitReg(ppdev, R128_SEC_TEX_BORDER_COLOR_C, ctx->tss[1][D3DTSS_BORDERCOLOR]);
		}
	}

	ctx->ulDirty = 0u;
	ctx->ulStateGen = ppdev->ul3dStateGen;
}

// FVF parser for transformed D3D8 vertices (D3DFVF_XYZRHW).

static BOOL
R128ParseFvf(DWORD fvf, ULONG stride, R128_FVF_LAYOUT *out)
{
	ULONG off = 0, i;

	memset(out, 0, sizeof(*out));
	if ((fvf & D3DFVF_POSITION_MASK) != D3DFVF_XYZRHW) {
		return FALSE;
	}
	off = 16u; // x, y, z, rhw
	if (fvf & D3DFVF_PSIZE) {
		off += 4u;
	}
	if (fvf & D3DFVF_DIFFUSE) {
		out->bHasDiffuse = TRUE;
		out->offDiffuse = off;
		off += 4u;
	}
	if (fvf & D3DFVF_SPECULAR) {
		out->bHasSpecular = TRUE;
		out->offSpecular = off;
		off += 4u;
	}
	out->numTex = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
	if (out->numTex > 8u) {
		out->numTex = 8u;
	}
	for (i = 0; i < out->numTex; i++) {
		DWORD szCode = (fvf >> (16u + i * 2u)) & 3u;
		ULONG nFloats = 2u;
		out->offTex[i] = off;
		if (szCode == D3DFVF_TEXTUREFORMAT1) nFloats = 1u;
		else if (szCode == D3DFVF_TEXTUREFORMAT3) nFloats = 3u;
		else if (szCode == D3DFVF_TEXTUREFORMAT4) nFloats = 4u;
		off += nFloats * 4u;
	}
	out->cbVertex = (stride >= off) ? stride : off;
	return TRUE;
}

static __inline VOID
R128EmitOneVertex(
	PR128_PDEV             ppdev,
	const BYTE            *vptr,
	const R128_FVF_LAYOUT *lay,
	BOOL                   bSpec,
	BOOL                   bTex0,
	BOOL                   bTex1,
	ULONG                  uvIdx0,
	ULONG                  uvIdx1
	)
{
	const float *pos = (const float *)vptr;
	ULONG diff = lay->bHasDiffuse ? *(const ULONG *)(vptr + lay->offDiffuse) : 0xFFFFFFFFu;

	R128CceEmit(ppdev, R128D3dFloatBits(pos[0]));
	R128CceEmit(ppdev, R128D3dFloatBits(pos[1]));
	R128CceEmit(ppdev, R128D3dFloatBits(pos[2]));
	R128CceEmit(ppdev, R128D3dFloatBits(pos[3]));
	R128CceEmit(ppdev, diff);

	if (bSpec) {
		ULONG spec = lay->bHasSpecular ? *(const ULONG *)(vptr + lay->offSpecular) : 0xFF000000u;
		R128CceEmit(ppdev, spec);
	}
	if (bTex0) {
		if (uvIdx0 < lay->numTex) {
			const float *uv = (const float *)(vptr + lay->offTex[uvIdx0]);
			R128CceEmit(ppdev, R128D3dFloatBits(uv[0]));
			R128CceEmit(ppdev, R128D3dFloatBits(uv[1]));
		} else {
			R128CceEmit(ppdev, 0u);
			R128CceEmit(ppdev, 0u);
		}
	}
	if (bTex1) {
		if (uvIdx1 < lay->numTex) {
			const float *uv = (const float *)(vptr + lay->offTex[uvIdx1]);
			R128CceEmit(ppdev, R128D3dFloatBits(uv[0]));
			R128CceEmit(ppdev, R128D3dFloatBits(uv[1]));
		} else {
			R128CceEmit(ppdev, 0u);
			R128CceEmit(ppdev, 0u);
		}
	}
}

static ULONG
R128PrimVertexCount(D3DPRIMITIVETYPE primType, ULONG primCount)
{
	switch (primType) {
	case D3DPT_POINTLIST:     return primCount;
	case D3DPT_LINELIST:      return primCount * 2u;
	case D3DPT_LINESTRIP:     return primCount + 1u;
	case D3DPT_TRIANGLELIST:  return primCount * 3u;
	case D3DPT_TRIANGLESTRIP: return primCount + 2u;
	case D3DPT_TRIANGLEFAN:   return primCount + 2u;
	default:                  return 0u;
	}
}

static ULONG
R128MapPrimType(D3DPRIMITIVETYPE primType)
{
	switch (primType) {
	case D3DPT_POINTLIST:     return R128_CCE_VC_CNTL_PRIM_TYPE_POINT_LIST;
	case D3DPT_LINELIST:      return R128_CCE_VC_CNTL_PRIM_TYPE_LINE_LIST;
	case D3DPT_LINESTRIP:     return R128_CCE_VC_CNTL_PRIM_TYPE_LINE_STRIP;
	case D3DPT_TRIANGLELIST:  return R128_CCE_VC_CNTL_PRIM_TYPE_TRI_LIST;
	case D3DPT_TRIANGLESTRIP: return R128_CCE_VC_CNTL_PRIM_TYPE_TRI_STRIP;
	case D3DPT_TRIANGLEFAN:   return R128_CCE_VC_CNTL_PRIM_TYPE_TRI_FAN;
	default:                  return 0u;
	}
}

static __inline ULONG
R128FetchIndex(const BYTE *idxBase, ULONG idxStride, ULONG i)
{
	if (idxStride == 4u) {
		return ((const ULONG *)idxBase)[i];
	}
	return (ULONG)((const USHORT *)idxBase)[i];
}

// Batched PIO CCE emitter for both non-indexed and indexed primitives.
static VOID
R128D3dEmitPrims(
	PR128_D3D_CTX    ctx,
	D3DPRIMITIVETYPE primType,
	ULONG            primCount,
	const BYTE      *vtxBase,
	ULONG            vtxStride,
	const BYTE      *idxBase,
	ULONG            idxStride
	)
{
	PR128_PDEV ppdev = ctx->ppdev;
	R128_FVF_LAYOUT lay;
	ULONG hwPrim, vcFmt, dwPerVtx, totalVerts;
	BOOL bSpec, bTex0, bTex1;
	ULONG pos;

	if (primCount == 0 || vtxBase == NULL) {
		return;
	}
	hwPrim = R128MapPrimType(primType);
	totalVerts = R128PrimVertexCount(primType, primCount);
	if (hwPrim == 0 || totalVerts == 0) {
		return;
	}
	if (!R128ParseFvf(ctx->dwFvf, vtxStride, &lay)) {
		return;
	}

	R128D3dSyncState(ctx);

	bSpec = (ctx->rs[D3DRS_SPECULARENABLE] || ctx->rs[D3DRS_FOGENABLE]);
	bTex0 = ctx->bStage0On;
	bTex1 = ctx->bStage1UsesSecSt;

	vcFmt = R128_CCE_VC_FRMT_RHW | R128_CCE_VC_FRMT_DIFFUSE_ARGB;
	dwPerVtx = 5u;
	if (bSpec) { vcFmt |= R128_CCE_VC_FRMT_SPEC_FRGB; dwPerVtx += 1u; }
	if (bTex0) { vcFmt |= R128_CCE_VC_FRMT_S_T;       dwPerVtx += 2u; }
	if (bTex1) { vcFmt |= R128_CCE_VC_FRMT_S2_T2;     dwPerVtx += 2u; }

	// Triangle fans chunk by repeating vertex 0 + last edge vertex; triangle strips chunk on
	// even triangle boundaries (2-vertex overlap) so strip winding polarity stays invariant.
	pos = 0u;
	while (pos < totalVerts) {
		ULONG chunkVerts, pktDwords, i;
		ULONG remain = totalVerts - pos;

		if (primType == D3DPT_TRIANGLEFAN && pos > 0u) {
			ULONG maxBody = R128_D3D_MAX_VTX_CHUNK - 2u;
			ULONG body = (remain < maxBody) ? remain : maxBody;
			chunkVerts = body + 2u;
			pktDwords = chunkVerts * dwPerVtx + 2u;
			R128CceWait(ppdev, 3u);
			R128CceEmit(ppdev, R128_CCE_PACKET3(R128_CCE_PACKET3_3D_RNDR_GEN_PRIM, pktDwords - 1u));
			R128CceEmit(ppdev, vcFmt);
			R128CceEmit(ppdev, hwPrim | R128_CCE_VC_CNTL_PRIM_WALK_RING |
				(chunkVerts << R128_CCE_VC_CNTL_NUM_SHIFT));

			{
				ULONG vi0 = (idxBase != NULL) ? R128FetchIndex(idxBase, idxStride, 0u) : 0u;
				ULONG viPrev = (idxBase != NULL) ? R128FetchIndex(idxBase, idxStride, pos - 1u) : (pos - 1u);
				R128CceWait(ppdev, dwPerVtx * 2u);
				R128EmitOneVertex(ppdev, vtxBase + vi0 * lay.cbVertex, &lay, bSpec, bTex0, bTex1, ctx->ulUvIndex0, ctx->ulUvIndex1);
				R128EmitOneVertex(ppdev, vtxBase + viPrev * lay.cbVertex, &lay, bSpec, bTex0, bTex1, ctx->ulUvIndex0, ctx->ulUvIndex1);
			}
			for (i = 0; i < body; i++) {
				ULONG vi = (idxBase != NULL) ? R128FetchIndex(idxBase, idxStride, pos + i) : (pos + i);
				R128CceWait(ppdev, dwPerVtx);
				R128EmitOneVertex(ppdev, vtxBase + vi * lay.cbVertex, &lay, bSpec, bTex0, bTex1, ctx->ulUvIndex0, ctx->ulUvIndex1);
			}
			pos += body;
			ppdev->bHwBusy = TRUE;
			continue;
		}

		if (primType == D3DPT_TRIANGLESTRIP) {
			if (remain <= R128_D3D_MAX_VTX_CHUNK) {
				chunkVerts = remain;
			} else {
				// Even vertex count (even number of triangles) preserves CW/CCW parity across split.
				chunkVerts = R128_D3D_MAX_VTX_CHUNK & ~1u;
			}
		} else if (primType == D3DPT_LINESTRIP) {
			chunkVerts = (remain <= R128_D3D_MAX_VTX_CHUNK) ? remain : R128_D3D_MAX_VTX_CHUNK;
		} else if (primType == D3DPT_TRIANGLELIST) {
			chunkVerts = (remain <= R128_D3D_MAX_VTX_CHUNK) ? remain : (R128_D3D_MAX_VTX_CHUNK - (R128_D3D_MAX_VTX_CHUNK % 3u));
		} else if (primType == D3DPT_LINELIST) {
			chunkVerts = (remain <= R128_D3D_MAX_VTX_CHUNK) ? remain : (R128_D3D_MAX_VTX_CHUNK & ~1u);
		} else {
			chunkVerts = (remain <= R128_D3D_MAX_VTX_CHUNK) ? remain : R128_D3D_MAX_VTX_CHUNK;
		}

		pktDwords = chunkVerts * dwPerVtx + 2u;
		R128CceWait(ppdev, 3u);
		R128CceEmit(ppdev, R128_CCE_PACKET3(R128_CCE_PACKET3_3D_RNDR_GEN_PRIM, pktDwords - 1u));
		R128CceEmit(ppdev, vcFmt);
		R128CceEmit(ppdev, hwPrim | R128_CCE_VC_CNTL_PRIM_WALK_RING |
			(chunkVerts << R128_CCE_VC_CNTL_NUM_SHIFT));

		for (i = 0; i < chunkVerts; i++) {
			ULONG vi = (idxBase != NULL) ? R128FetchIndex(idxBase, idxStride, pos + i) : (pos + i);
			R128CceWait(ppdev, dwPerVtx);
			R128EmitOneVertex(ppdev, vtxBase + vi * lay.cbVertex, &lay, bSpec, bTex0, bTex1, ctx->ulUvIndex0, ctx->ulUvIndex1);
		}
		ppdev->bHwBusy = TRUE;

		if (pos + chunkVerts >= totalVerts) {
			break;
		}
		if (primType == D3DPT_TRIANGLESTRIP) {
			pos += chunkVerts - 2u;
		} else if (primType == D3DPT_LINESTRIP) {
			pos += chunkVerts - 1u;
		} else {
			pos += chunkVerts;
		}
	}
}

static ULONG
R128ConvertColor32To16(ULONG argb)
{
	ULONG r = (argb >> 16) & 0xFFu;
	ULONG g = (argb >> 8) & 0xFFu;
	ULONG b = argb & 0xFFu;
	return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

static VOID
R128D3dClear(PR128_D3D_CTX ctx, const D3DNTHAL_DP2CLEAR *pClear, ULONG numRects)
{
	PR128_PDEV ppdev = ctx->ppdev;
	PR128_D3D_SURF rt = R128LookupSurf(ppdev, ctx->lpDDLcl, ctx->hRenderTarget);
	PR128_D3D_SURF zb = R128LookupSurf(ppdev, ctx->lpDDLcl, ctx->hZBuffer);
	ULONG i, loopCount = (numRects == 0u) ? 1u : numRects;
	RECTL vpRect;

	vpRect.left = ctx->vpX;
	vpRect.top = ctx->vpY;
	vpRect.right = ctx->vpX + ctx->vpW;
	vpRect.bottom = ctx->vpY + ctx->vpH;

	for (i = 0; i < loopCount; i++) {
		RECTL rc;
		if (numRects == 0u || (pClear->dwFlags & D3DNTCLEAR_COMPUTERECTS)) {
			rc = vpRect;
		} else {
			rc.left = pClear->Rects[i].left;
			rc.top = pClear->Rects[i].top;
			rc.right = pClear->Rects[i].right;
			rc.bottom = pClear->Rects[i].bottom;
		}

		if ((pClear->dwFlags & D3DCLEAR_TARGET) && rt != NULL && !rt->bSysMem) {
			RECTL c = rc;
			if (c.left < 0) c.left = 0;
			if (c.top < 0) c.top = 0;
			if (c.right > (LONG)rt->cx) c.right = (LONG)rt->cx;
			if (c.bottom > (LONG)rt->cy) c.bottom = (LONG)rt->cy;
			if (c.left < c.right && c.top < c.bottom) {
				ULONG dt = (rt->ulBypp == 2u) ? R128_GMC_DST_16BPP : R128_GMC_DST_32BPP;
				ULONG val = (rt->ulBypp == 2u)
					? R128ConvertColor32To16(pClear->dwFillColor)
					: pClear->dwFillColor;
				R128HwSolidFillFormat(ppdev, rt->ulVramOffset, rt->ulPitchPixels, dt, &c, val, 0xFFFFFFFFu);
			}
		}

		if ((pClear->dwFlags & (D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)) && zb != NULL && !zb->bSysMem) {
			RECTL c = rc;
			if (c.left < 0) c.left = 0;
			if (c.top < 0) c.top = 0;
			if (c.right > (LONG)zb->cx) c.right = (LONG)zb->cx;
			if (c.bottom > (LONG)zb->cy) c.bottom = (LONG)zb->cy;
			if (c.left < c.right && c.top < c.bottom) {
				float zf = pClear->dvFillDepth;
				if (zf < 0.0f) zf = 0.0f;
				if (zf > 1.0f) zf = 1.0f;

				if (zb->fmt == D3DFMT_D16) {
					if (pClear->dwFlags & D3DCLEAR_ZBUFFER) {
						ULONG z16 = (zf >= 1.0f) ? 0xFFFFu :
							(zf <= 0.0f) ? 0u : (ULONG)((double)zf * 65535.0 + 0.5);
						R128HwSolidFillFormat(ppdev, zb->ulVramOffset, zb->ulPitchPixels,
							R128_GMC_DST_16BPP, &c, z16, 0xFFFFFFFFu);
					}
				} else {
					// Avoid 24-bit float overflow: 1.0f * 16777215.0f + 0.5f rounds to 0x01000000.
					ULONG z24 = (zf >= 1.0f) ? 0x00FFFFFFu :
						(zf <= 0.0f) ? 0u : (ULONG)((double)zf * 16777215.0 + 0.5);
					ULONG st8 = (pClear->dwFlags & D3DCLEAR_STENCIL) ? (pClear->dwFillStencil & 0xFFu) : 0u;
					ULONG mask = 0u;
					if (pClear->dwFlags & D3DCLEAR_ZBUFFER) mask |= 0x00FFFFFFu;
					if ((pClear->dwFlags & D3DCLEAR_STENCIL) && zb->fmt == D3DFMT_D24S8) mask |= 0xFF000000u;
					if (mask != 0u) {
						R128HwSolidFillFormat(ppdev, zb->ulVramOffset, zb->ulPitchPixels,
							R128_GMC_DST_32BPP, &c, (st8 << 24) | z24, mask);
					}
				}
			}
		}
	}
}

static VOID
R128D3dTexBlt(PR128_D3D_CTX ctx, const D3DNTHAL_DP2TEXBLT *pBlt)
{
	PR128_PDEV ppdev = ctx->ppdev;
	PR128_D3D_SURF dst = R128LookupSurf(ppdev, ctx->lpDDLcl, pBlt->dwDDDestSurface);
	PR128_D3D_SURF src = R128LookupSurf(ppdev, ctx->lpDDLcl, pBlt->dwDDSrcSurface);
	ULONG lvl, nLevels;

	if (dst == NULL || src == NULL || dst->bSysMem || dst->ulBypp != src->ulBypp) {
		return;
	}

	// Copy top level (respecting rSrc/pDest), then any attached mipmap sublevels.
	nLevels = (src->ulMipCount < dst->ulMipCount) ? src->ulMipCount : dst->ulMipCount;
	if (nLevels == 0u) {
		return;
	}

	for (lvl = 0; lvl < nLevels; lvl++) {
		RECTL rcDst;
		LONG srcX, srcY;

		if (lvl == 0u) {
			LONG w = pBlt->rSrc.right - pBlt->rSrc.left;
			LONG h = pBlt->rSrc.bottom - pBlt->rSrc.top;
			if (w <= 0 || h <= 0) {
				w = (LONG)src->ulMipW[0];
				h = (LONG)src->ulMipH[0];
				srcX = 0;
				srcY = 0;
			} else {
				srcX = pBlt->rSrc.left;
				srcY = pBlt->rSrc.top;
			}
			rcDst.left = pBlt->pDest.x;
			rcDst.top = pBlt->pDest.y;
			rcDst.right = rcDst.left + w;
			rcDst.bottom = rcDst.top + h;
		} else {
			rcDst.left = 0;
			rcDst.top = 0;
			rcDst.right = (LONG)dst->ulMipW[lvl];
			rcDst.bottom = (LONG)dst->ulMipH[lvl];
			srcX = 0;
			srcY = 0;
		}

		if (src->bSysMem) {
			if (src->pMipSysPtrs[lvl] != NULL) {
				__try {
					R128UploadBytesRaw(
						ppdev, dst->ulMipOffsets[lvl], dst->lMipPitches[lvl], dst->ulBypp,
						dst->ulMipW[lvl], dst->ulMipH[lvl], &rcDst,
						src->pMipSysPtrs[lvl], src->lMipPitches[lvl],
						rcDst.left - srcX, rcDst.top - srcY);
				} __except (1) {
					break;
				}
			}
		} else {
			// VRAM-to-VRAM copy via small staging buffer (handles non-8px mip widths cleanly).
			ULONG w = (ULONG)(rcDst.right - rcDst.left);
			ULONG h = (ULONG)(rcDst.bottom - rcDst.top);
			ULONG rowBytes = w * dst->ulBypp;
			PBYTE tmp = (PBYTE)EngAllocMem(0, rowBytes * h, R128_ALLOC_TAG);
			if (tmp != NULL) {
				RECTL rcSrc = { srcX, srcY, srcX + (LONG)w, srcY + (LONG)h };
				R128ReadbackBytesRaw(
					ppdev, src->ulMipOffsets[lvl], src->lMipPitches[lvl], src->ulBypp,
					src->ulMipW[lvl], src->ulMipH[lvl], &rcSrc, tmp, (LONG)rowBytes, srcX, srcY);
				R128UploadBytesRaw(
					ppdev, dst->ulMipOffsets[lvl], dst->lMipPitches[lvl], dst->ulBypp,
					dst->ulMipW[lvl], dst->ulMipH[lvl], &rcDst, tmp, (LONG)rowBytes, rcDst.left, rcDst.top);
				EngFreeMem(tmp);
			}
		}
	}

	ctx->bFlushTexCache = TRUE;
	ppdev->bTexCacheDirty = TRUE;
	ctx->ulDirty |= (R128_DIRTY_TEX0 | R128_DIRTY_TEX1);
}

// D3D8 HAL callbacks.

static VOID
R128InitDefaultStates(PR128_D3D_CTX ctx)
{
	ULONG s;

	memset(ctx->rs, 0, sizeof(ctx->rs));
	ctx->rs[D3DRS_ZENABLE]          = (ctx->hZBuffer != 0) ? D3DZB_TRUE : D3DZB_FALSE;
	ctx->rs[D3DRS_FILLMODE]         = D3DFILL_SOLID;
	ctx->rs[D3DRS_SHADEMODE]        = D3DSHADE_GOURAUD;
	ctx->rs[D3DRS_ZWRITEENABLE]     = TRUE;
	ctx->rs[D3DRS_ALPHATESTENABLE]  = FALSE;
	ctx->rs[D3DRS_SRCBLEND]         = D3DBLEND_ONE;
	ctx->rs[D3DRS_DESTBLEND]        = D3DBLEND_ZERO;
	ctx->rs[D3DRS_CULLMODE]         = D3DCULL_CCW;
	ctx->rs[D3DRS_ZFUNC]            = D3DCMP_LESSEQUAL;
	ctx->rs[D3DRS_ALPHAREF]         = 0u;
	ctx->rs[D3DRS_ALPHAFUNC]        = D3DCMP_ALWAYS;
	ctx->rs[D3DRS_DITHERENABLE]     = FALSE;
	ctx->rs[D3DRS_ALPHABLENDENABLE] = FALSE;
	ctx->rs[D3DRS_FOGENABLE]        = FALSE;
	ctx->rs[D3DRS_SPECULARENABLE]   = FALSE;
	ctx->rs[D3DRS_FOGCOLOR]         = 0u;
	ctx->rs[D3DRS_STENCILENABLE]    = FALSE;
	ctx->rs[D3DRS_STENCILFAIL]      = D3DSTENCILOP_KEEP;
	ctx->rs[D3DRS_STENCILZFAIL]     = D3DSTENCILOP_KEEP;
	ctx->rs[D3DRS_STENCILPASS]      = D3DSTENCILOP_KEEP;
	ctx->rs[D3DRS_STENCILFUNC]      = D3DCMP_ALWAYS;
	ctx->rs[D3DRS_STENCILREF]       = 0u;
	ctx->rs[D3DRS_STENCILMASK]      = 0xFFFFFFFFu;
	ctx->rs[D3DRS_STENCILWRITEMASK] = 0xFFFFFFFFu;
	ctx->rs[D3DRS_TEXTUREFACTOR]    = 0xFFFFFFFFu;
	ctx->rs[D3DRS_COLORWRITEENABLE] = 0x0000000Fu;
	ctx->rs[D3DRS_BLENDOP]          = D3DBLENDOP_ADD;

	memset(ctx->tss, 0, sizeof(ctx->tss));
	for (s = 0; s < R128_D3D_MAX_STAGES; s++) {
		ctx->tss[s][D3DTSS_COLOROP]       = (s == 0u) ? D3DTOP_MODULATE : D3DTOP_DISABLE;
		ctx->tss[s][D3DTSS_COLORARG1]     = D3DTA_TEXTURE;
		ctx->tss[s][D3DTSS_COLORARG2]     = D3DTA_CURRENT;
		ctx->tss[s][D3DTSS_ALPHAOP]       = (s == 0u) ? D3DTOP_SELECTARG1 : D3DTOP_DISABLE;
		ctx->tss[s][D3DTSS_ALPHAARG1]     = D3DTA_TEXTURE;
		ctx->tss[s][D3DTSS_ALPHAARG2]     = D3DTA_CURRENT;
		ctx->tss[s][D3DTSS_TEXCOORDINDEX] = s;
		ctx->tss[s][D3DTSS_ADDRESSU]      = D3DTADDRESS_WRAP;
		ctx->tss[s][D3DTSS_ADDRESSV]      = D3DTADDRESS_WRAP;
		ctx->tss[s][D3DTSS_MAGFILTER]     = D3DTEXF_POINT;
		ctx->tss[s][D3DTSS_MINFILTER]     = D3DTEXF_POINT;
		ctx->tss[s][D3DTSS_MIPFILTER]     = D3DTEXF_NONE;
		ctx->hTex[s] = 0u;
	}
}

static DWORD APIENTRY
R128D3dContextCreate(LPD3DNTHAL_CONTEXTCREATEDATA lpCcd)
{
	PR128_PDEV ppdev;
	PR128_D3D_CTX ctx;
	PR128_D3D_SURF rt;

	if (lpCcd == NULL || lpCcd->lpDDLcl == NULL || lpCcd->lpDDSLcl == NULL) {
		return DDHAL_DRIVER_HANDLED;
	}
	ppdev = (PR128_PDEV)lpCcd->lpDDLcl->lpGbl->dhpdev;
	if (ppdev == NULL || !ppdev->bCce3d || !ppdev->bEnabled) {
		lpCcd->ddrval = DDERR_GENERIC;
		return DDHAL_DRIVER_HANDLED;
	}

	ctx = (PR128_D3D_CTX)EngAllocMem(FL_ZERO_MEMORY, sizeof(R128_D3D_CTX), R128_ALLOC_TAG);
	if (ctx == NULL) {
		lpCcd->ddrval = DDERR_OUTOFMEMORY;
		return DDHAL_DRIVER_HANDLED;
	}

	ctx->ppdev = ppdev;
	ctx->lpDDLcl = lpCcd->lpDDLcl;
	if (lpCcd->lpDDSLcl->lpSurfMore != NULL) {
		ctx->hRenderTarget = lpCcd->lpDDSLcl->lpSurfMore->dwSurfaceHandle;
	}
	if (lpCcd->lpDDSZLcl != NULL && lpCcd->lpDDSZLcl->lpSurfMore != NULL) {
		ctx->hZBuffer = lpCcd->lpDDSZLcl->lpSurfMore->dwSurfaceHandle;
	}

	rt = R128LookupSurf(ppdev, ctx->lpDDLcl, ctx->hRenderTarget);
	ctx->vpX = 0;
	ctx->vpY = 0;
	ctx->vpW = (rt != NULL) ? (LONG)rt->cx : (LONG)ppdev->cxScreen;
	ctx->vpH = (rt != NULL) ? (LONG)rt->cy : (LONG)ppdev->cyScreen;
	ctx->fMinZ = 0.0f;
	ctx->fMaxZ = 1.0f;

	R128InitDefaultStates(ctx);
	ctx->ulDirty = R128_DIRTY_ALL;
	ctx->ulStateGen = ppdev->ul3dStateGen - 1u;
	ctx->bFlushTexCache = TRUE;

	lpCcd->dwhContext = (ULONG_PTR)ctx;
	lpCcd->ddrval = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128D3dContextDestroy(LPD3DNTHAL_CONTEXTDESTROYDATA lpCdd)
{
	PR128_D3D_CTX ctx = (PR128_D3D_CTX)lpCdd->dwhContext;
	if (ctx != NULL) {
		if (ctx->ppdev != NULL && ctx->ppdev->bHwBusy) {
			R128WaitIdle(ctx->ppdev);
		}
		EngFreeMem(ctx);
	}
	lpCdd->ddrval = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128D3dContextDestroyAll(LPD3DNTHAL_CONTEXTDESTROYALLDATA lpCdad)
{
	lpCdad->ddrval = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128D3dValidateTextureStageState(LPD3DNTHAL_VALIDATETEXTURESTAGESTATEDATA lpVts)
{
	PR128_D3D_CTX ctx = (PR128_D3D_CTX)lpVts->dwhContext;
	ULONG s;

	if (ctx == NULL) {
		lpVts->ddrval = D3DERR_INVALIDCALL;
		return DDHAL_DRIVER_HANDLED;
	}
	for (s = 0; s < R128_D3D_MAX_STAGES; s++) {
		DWORD op = ctx->tss[s][D3DTSS_COLOROP];
		if (op == D3DTOP_DISABLE) {
			break;
		}
		switch (op) {
		case D3DTOP_SELECTARG1:
		case D3DTOP_SELECTARG2:
		case D3DTOP_MODULATE:
		case D3DTOP_MODULATE2X:
		case D3DTOP_MODULATE4X:
		case D3DTOP_ADD:
		case D3DTOP_ADDSIGNED:
		case D3DTOP_ADDSIGNED2X:
		case D3DTOP_BLENDDIFFUSEALPHA:
		case D3DTOP_BLENDTEXTUREALPHA:
		case D3DTOP_BLENDFACTORALPHA:
			break;
		default:
			lpVts->dwNumPasses = 0;
			lpVts->ddrval = D3DERR_UNSUPPORTEDCOLOROPERATION;
			return DDHAL_DRIVER_HANDLED;
		}
	}
	lpVts->dwNumPasses = 1;
	lpVts->ddrval = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static const BYTE *
R128ResolveStream0Base(PR128_D3D_CTX ctx, LPD3DNTHAL_DRAWPRIMITIVES2DATA lpdp2d, ULONG *pStride)
{
	if (ctx->bStream0Um && (lpdp2d->dwFlags & D3DNTHALDP2_USERMEMVERTICES)) {
		*pStride = (ctx->dwStream0Stride != 0) ? ctx->dwStream0Stride : lpdp2d->dwVertexSize;
		return (const BYTE *)lpdp2d->lpVertices;
	}
	if (ctx->dwStream0Handle != 0) {
		PR128_D3D_SURF vb = R128LookupSurf(ctx->ppdev, ctx->lpDDLcl, ctx->dwStream0Handle);
		if (vb != NULL && vb->bSysMem && vb->pvSysMem != NULL) {
			*pStride = (ctx->dwStream0Stride != 0) ? ctx->dwStream0Stride : lpdp2d->dwVertexSize;
			return vb->pvSysMem;
		}
	}
	*pStride = (ctx->dwStream0Stride != 0) ? ctx->dwStream0Stride : lpdp2d->dwVertexSize;
	if (lpdp2d->dwFlags & D3DNTHALDP2_USERMEMVERTICES) {
		return (const BYTE *)lpdp2d->lpVertices;
	}
	if (lpdp2d->lpDDVertex != NULL && lpdp2d->lpDDVertex->lpGbl != NULL) {
		return (const BYTE *)lpdp2d->lpDDVertex->lpGbl->fpVidMem;
	}
	return NULL;
}

static const BYTE *
R128ResolveIndexBase(PR128_D3D_CTX ctx, ULONG *pIdxStride)
{
	PR128_D3D_SURF ib;
	if (ctx->dwIndexHandle == 0) {
		return NULL;
	}
	ib = R128LookupSurf(ctx->ppdev, ctx->lpDDLcl, ctx->dwIndexHandle);
	if (ib == NULL || !ib->bSysMem || ib->pvSysMem == NULL) {
		return NULL;
	}
	*pIdxStride = (ctx->dwIndexStride == 4u) ? 4u : 2u;
	return ib->pvSysMem;
}

static DWORD APIENTRY
R128D3dDrawPrimitives2(LPD3DNTHAL_DRAWPRIMITIVES2DATA lpdp2d)
{
	PR128_D3D_CTX ctx = (PR128_D3D_CTX)lpdp2d->dwhContext;
	PR128_PDEV ppdev;
	const BYTE *cmdBase, *cmdPtr, *cmdEnd;
	BOOL bDrew = FALSE;

	if (ctx == NULL || ctx->ppdev == NULL || !ctx->ppdev->bEnabled || !ctx->ppdev->bCce3d) {
		lpdp2d->ddrval = DDERR_SURFACELOST;
		return DDHAL_DRIVER_HANDLED;
	}
	ppdev = ctx->ppdev;

	if (lpdp2d->lpDDCommands == NULL || lpdp2d->lpDDCommands->lpGbl == NULL ||
	    lpdp2d->lpDDCommands->lpGbl->fpVidMem == 0) {
		lpdp2d->ddrval = DDERR_INVALIDPARAMS;
		return DDHAL_DRIVER_HANDLED;
	}

	if (lpdp2d->dwVertexType != 0) {
		ctx->dwFvf = lpdp2d->dwVertexType;
	}

	cmdBase = (const BYTE *)lpdp2d->lpDDCommands->lpGbl->fpVidMem + lpdp2d->dwCommandOffset;
	cmdPtr = cmdBase;
	cmdEnd = cmdBase + lpdp2d->dwCommandLength;

	__try {
		while (cmdPtr + sizeof(D3DNTHAL_DP2COMMAND) <= cmdEnd) {
			const D3DNTHAL_DP2COMMAND *lpCmd = (const D3DNTHAL_DP2COMMAND *)cmdPtr;
			const BYTE *pData = cmdPtr + sizeof(D3DNTHAL_DP2COMMAND);
			ULONG count = (ULONG)lpCmd->wStateCount;
			ULONG i;

			switch (lpCmd->bCommand) {
			case D3DNTDP2OP_RENDERSTATE: {
				const D3DNTHAL_DP2RENDERSTATE *pRs = (const D3DNTHAL_DP2RENDERSTATE *)pData;
				for (i = 0; i < count; i++) {
					DWORD st = (DWORD)pRs[i].RenderState;
					DWORD val = pRs[i].dwState;
					if (lpdp2d->lpdwRStates != NULL && st < R128_D3D_MAX_RS) {
						lpdp2d->lpdwRStates[st] = val;
					}
					if (st < R128_D3D_MAX_RS) {
						ctx->rs[st] = val;
						if (st == D3DRS_CULLMODE || st == D3DRS_FILLMODE || st == D3DRS_SHADEMODE) {
							ctx->ulDirty |= R128_DIRTY_FPU;
						} else if (st == D3DRS_ZFUNC || st == D3DRS_STENCILFUNC ||
						           st == D3DRS_STENCILFAIL || st == D3DRS_STENCILZFAIL ||
						           st == D3DRS_STENCILPASS || st == D3DRS_STENCILREF ||
						           st == D3DRS_STENCILMASK || st == D3DRS_STENCILWRITEMASK) {
							ctx->ulDirty |= R128_DIRTY_Z;
						} else if (st == D3DRS_COLORWRITEENABLE) {
							ctx->ulDirty |= R128_DIRTY_DST;
						} else {
							ctx->ulDirty |= R128_DIRTY_STATE;
						}
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2RENDERSTATE);
				break;
			}

			case D3DNTDP2OP_TEXTURESTAGESTATE: {
				const D3DNTHAL_DP2TEXTURESTAGESTATE *pTss = (const D3DNTHAL_DP2TEXTURESTAGESTATE *)pData;
				for (i = 0; i < count; i++) {
					ULONG stage = (ULONG)pTss[i].wStage;
					ULONG st = (ULONG)pTss[i].TSState;
					DWORD val = pTss[i].dwValue;
					if (stage < R128_D3D_MAX_STAGES) {
						if (st == D3DTSS_TEXTUREMAP) {
							ctx->hTex[stage] = val;
							ctx->bFlushTexCache = TRUE;
						} else if (st < R128_D3D_MAX_TSS) {
							ctx->tss[stage][st] = val;
						}
						ctx->ulDirty |= (stage == 0u) ? R128_DIRTY_TEX0 : R128_DIRTY_TEX1;
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2TEXTURESTAGESTATE);
				break;
			}

			case D3DNTDP2OP_VIEWPORTINFO: {
				const D3DNTHAL_DP2VIEWPORTINFO *pVp = (const D3DNTHAL_DP2VIEWPORTINFO *)pData;
				if (count > 0) {
					const D3DNTHAL_DP2VIEWPORTINFO *last = &pVp[count - 1u];
					ctx->vpX = (LONG)last->dwX;
					ctx->vpY = (LONG)last->dwY;
					ctx->vpW = (LONG)last->dwWidth;
					ctx->vpH = (LONG)last->dwHeight;
					ctx->ulDirty |= R128_DIRTY_DST;
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2VIEWPORTINFO);
				break;
			}

			case D3DNTDP2OP_ZRANGE: {
				const D3DNTHAL_DP2ZRANGE *pZr = (const D3DNTHAL_DP2ZRANGE *)pData;
				if (count > 0) {
					ctx->fMinZ = pZr[count - 1u].dvMinZ;
					ctx->fMaxZ = pZr[count - 1u].dvMaxZ;
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2ZRANGE);
				break;
			}

			case D3DNTDP2OP_WINFO:
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2WINFO);
				break;

			case D3DNTDP2OP_SETRENDERTARGET: {
				const D3DNTHAL_DP2SETRENDERTARGET *pRt = (const D3DNTHAL_DP2SETRENDERTARGET *)pData;
				if (count > 0) {
					const D3DNTHAL_DP2SETRENDERTARGET *last = &pRt[count - 1u];
					ctx->hRenderTarget = last->hRenderTarget;
					ctx->hZBuffer = last->hZBuffer;
					ctx->ulDirty |= (R128_DIRTY_DST | R128_DIRTY_Z | R128_DIRTY_STATE);
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2SETRENDERTARGET);
				break;
			}

			case D3DNTDP2OP_CLEAR: {
				const D3DNTHAL_DP2CLEAR *pClr = (const D3DNTHAL_DP2CLEAR *)pData;
				R128D3dClear(ctx, pClr, count);
				cmdPtr = pData + sizeof(D3DNTHAL_DP2CLEAR) - sizeof(RECT) + count * sizeof(RECT);
				break;
			}

			case D3DNTDP2OP_TEXBLT: {
				const D3DNTHAL_DP2TEXBLT *pTb = (const D3DNTHAL_DP2TEXBLT *)pData;
				for (i = 0; i < count; i++) {
					R128D3dTexBlt(ctx, &pTb[i]);
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2TEXBLT);
				break;
			}

			case D3DNTDP2OP_BUFFERBLT: {
				const D3DNTHAL_DP2BUFFERBLT *pBb = (const D3DNTHAL_DP2BUFFERBLT *)pData;
				for (i = 0; i < count; i++) {
					PR128_D3D_SURF d = R128LookupSurf(ppdev, ctx->lpDDLcl, pBb[i].dwDDDestSurface);
					PR128_D3D_SURF s = R128LookupSurf(ppdev, ctx->lpDDLcl, pBb[i].dwDDSrcSurface);
					if (d != NULL && s != NULL && d->bSysMem && s->bSysMem &&
					    d->pvSysMem != NULL && s->pvSysMem != NULL && pBb[i].rSrc.Size > 0u) {
						memcpy(d->pvSysMem + pBb[i].dwOffset, s->pvSysMem + pBb[i].rSrc.Offset, pBb[i].rSrc.Size);
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2BUFFERBLT);
				break;
			}

			case D3DNTDP2OP_SETVERTEXSHADER: {
				const D3DNTHAL_DP2VERTEXSHADER *pVs = (const D3DNTHAL_DP2VERTEXSHADER *)pData;
				if (count > 0) {
					ctx->dwFvf = pVs[count - 1u].dwHandle;
					if (ctx->dwFvf == 0) {
						ctx->dwStream0Handle = 0;
						ctx->bStream0Um = FALSE;
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2VERTEXSHADER);
				break;
			}

			case D3DNTDP2OP_SETSTREAMSOURCE: {
				const D3DNTHAL_DP2SETSTREAMSOURCE *pSs = (const D3DNTHAL_DP2SETSTREAMSOURCE *)pData;
				for (i = 0; i < count; i++) {
					if (pSs[i].dwStream == 0u) {
						ctx->dwStream0Handle = pSs[i].dwVBHandle;
						ctx->dwStream0Stride = pSs[i].dwStride;
						ctx->bStream0Um = FALSE;
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2SETSTREAMSOURCE);
				break;
			}

			case D3DNTDP2OP_SETSTREAMSOURCEUM: {
				const D3DNTHAL_DP2SETSTREAMSOURCEUM *pSs = (const D3DNTHAL_DP2SETSTREAMSOURCEUM *)pData;
				for (i = 0; i < count; i++) {
					if (pSs[i].dwStream == 0u) {
						ctx->dwStream0Handle = 0u;
						ctx->dwStream0Stride = pSs[i].dwStride;
						ctx->bStream0Um = TRUE;
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2SETSTREAMSOURCEUM);
				break;
			}

			case D3DNTDP2OP_SETINDICES: {
				const D3DNTHAL_DP2SETINDICES *pSi = (const D3DNTHAL_DP2SETINDICES *)pData;
				if (count > 0) {
					ctx->dwIndexHandle = pSi[count - 1u].dwVBHandle;
					ctx->dwIndexStride = pSi[count - 1u].dwStride;
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2SETINDICES);
				break;
			}

			case D3DNTDP2OP_DRAWPRIMITIVE: {
				const D3DNTHAL_DP2DRAWPRIMITIVE *pDp = (const D3DNTHAL_DP2DRAWPRIMITIVE *)pData;
				ULONG stride = 0u;
				const BYTE *vb = R128ResolveStream0Base(ctx, lpdp2d, &stride);
				for (i = 0; i < count; i++) {
					if (vb != NULL && stride != 0u) {
						R128D3dEmitPrims(ctx, pDp[i].primType, pDp[i].PrimitiveCount,
							vb + pDp[i].VStart * stride, stride, NULL, 0u);
						bDrew = TRUE;
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2DRAWPRIMITIVE);
				break;
			}

			case D3DNTDP2OP_DRAWPRIMITIVE2: {
				const D3DNTHAL_DP2DRAWPRIMITIVE2 *pDp = (const D3DNTHAL_DP2DRAWPRIMITIVE2 *)pData;
				ULONG stride = 0u;
				const BYTE *vb = R128ResolveStream0Base(ctx, lpdp2d, &stride);
				for (i = 0; i < count; i++) {
					if (vb != NULL && stride != 0u) {
						R128D3dEmitPrims(ctx, pDp[i].primType, pDp[i].PrimitiveCount,
							vb + pDp[i].FirstVertexOffset, stride, NULL, 0u);
						bDrew = TRUE;
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2DRAWPRIMITIVE2);
				break;
			}

			case D3DNTDP2OP_DRAWINDEXEDPRIMITIVE: {
				const D3DNTHAL_DP2DRAWINDEXEDPRIMITIVE *pDp = (const D3DNTHAL_DP2DRAWINDEXEDPRIMITIVE *)pData;
				ULONG stride = 0u, idxStride = 2u;
				const BYTE *vb = R128ResolveStream0Base(ctx, lpdp2d, &stride);
				const BYTE *ib = R128ResolveIndexBase(ctx, &idxStride);
				for (i = 0; i < count; i++) {
					if (vb != NULL && ib != NULL && stride != 0u) {
						R128D3dEmitPrims(ctx, pDp[i].primType, pDp[i].PrimitiveCount,
							vb + (LONG)pDp[i].BaseVertexIndex * (LONG)stride, stride,
							ib + pDp[i].StartIndex * idxStride, idxStride);
						bDrew = TRUE;
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2DRAWINDEXEDPRIMITIVE);
				break;
			}

			case D3DNTDP2OP_DRAWINDEXEDPRIMITIVE2: {
				const D3DNTHAL_DP2DRAWINDEXEDPRIMITIVE2 *pDp = (const D3DNTHAL_DP2DRAWINDEXEDPRIMITIVE2 *)pData;
				ULONG stride = 0u, idxStride = 2u;
				const BYTE *vb = R128ResolveStream0Base(ctx, lpdp2d, &stride);
				const BYTE *ib = R128ResolveIndexBase(ctx, &idxStride);
				for (i = 0; i < count; i++) {
					if (vb != NULL && ib != NULL && stride != 0u) {
						R128D3dEmitPrims(ctx, pDp[i].primType, pDp[i].PrimitiveCount,
							vb + (LONG)pDp[i].BaseVertexOffset, stride,
							ib + pDp[i].StartIndexOffset, idxStride);
						bDrew = TRUE;
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2DRAWINDEXEDPRIMITIVE2);
				break;
			}

			case D3DNTDP2OP_CLIPPEDTRIANGLEFAN: {
				const D3DNTHAL_CLIPPEDTRIANGLEFAN *pFan = (const D3DNTHAL_CLIPPEDTRIANGLEFAN *)pData;
				ULONG stride = 0u;
				const BYTE *vb = R128ResolveStream0Base(ctx, lpdp2d, &stride);
				for (i = 0; i < count; i++) {
					if (vb != NULL && stride != 0u) {
						R128D3dEmitPrims(ctx, D3DPT_TRIANGLEFAN, pFan[i].PrimitiveCount,
							vb + pFan[i].FirstVertexOffset, stride, NULL, 0u);
						bDrew = TRUE;
					}
				}
				cmdPtr = pData + count * sizeof(D3DNTHAL_CLIPPEDTRIANGLEFAN);
				break;
			}

			case D3DNTDP2OP_STATESET:
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2STATESET);
				break;
			case D3DNTDP2OP_SETPRIORITY:
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2SETPRIORITY);
				break;
			case D3DNTDP2OP_SETTEXLOD:
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2SETTEXLOD);
				break;
			case D3DNTDP2OP_ADDDIRTYRECT:
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2ADDDIRTYRECT);
				break;
			case D3DNTDP2OP_ADDDIRTYBOX:
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2ADDDIRTYBOX);
				break;
			case D3DNTDP2OP_SETPIXELSHADER:
			case D3DNTDP2OP_DELETEPIXELSHADER:
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2PIXELSHADER);
				break;
			case D3DNTDP2OP_DELETEVERTEXSHADER:
				cmdPtr = pData + count * sizeof(D3DNTHAL_DP2VERTEXSHADER);
				break;

			default:
				if (ppdev->pfnParseUnknownCommand != NULL) {
					LPVOID nextCmd = NULL;
					HRESULT hr = ppdev->pfnParseUnknownCommand((LPVOID)lpCmd, &nextCmd);
					if (hr == DD_OK && (const BYTE *)nextCmd > cmdPtr) {
						cmdPtr = (const BYTE *)nextCmd;
						break;
					}
				}
				lpdp2d->dwErrorOffset = (DWORD)(cmdPtr - cmdBase);
				lpdp2d->ddrval = D3DNTERR_COMMAND_UNPARSED;
				return DDHAL_DRIVER_HANDLED;
			}
		}
	} __except (1) {
		lpdp2d->ddrval = DDERR_GENERIC;
		return DDHAL_DRIVER_HANDLED;
	}

	if (bDrew) {
		// Restore clean scissor/mask/3D state and invalidate accel3d setup so GDI ops
		// (Luna Start button, taskbar icons, alpha cursors) never inherit D3D culling/Z/scissor.
		R128CceWait(ppdev, 14u);
		R128CceEmitReg(ppdev, R128_SC_TOP_LEFT, 0x00000000u);
		R128CceEmitReg(ppdev, R128_SC_BOTTOM_RIGHT, 0x1FFF1FFFu);
		R128CceEmitReg(ppdev, R128_PLANE_3D_MASK_C, 0xFFFFFFFFu);
		R128CceEmitReg(ppdev, R128_Z_STEN_CNTL_C, 0u);
		R128CceEmitReg(ppdev, R128_TEX_CNTL_C, 0u);
		R128CceEmitReg(ppdev, R128_PC_GUI_CTLSTAT, R128_PC_FLUSH_ALL);
		R128CcePadEven(ppdev);
		ppdev->b3dSetupDone = FALSE;
		ctx->ulDirty = R128_DIRTY_ALL;
		ppdev->bHwBusy = TRUE;
	}

	lpdp2d->ddrval = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

// D3DCAPS8 + legacy D3D GlobalDriverData / Callbacks registration.

static D3DNTHAL_GLOBALDRIVERDATA s_R128D3dGlobalData;
static D3DNTHAL_CALLBACKS s_R128D3dCallbacks;

static VOID
R128FillD3dCaps8(PR128_PDEV ppdev, D3DCAPS8 *c)
{
	memset(c, 0, sizeof(*c));
	c->DeviceType = D3DDEVTYPE_HAL;
	c->AdapterOrdinal = 0;

	c->Caps = DDCAPS_BLT | DDCAPS_BLTCOLORFILL | DDCAPS_READSCANLINE |
	          DDCAPS_COLORKEY | DDCAPS_BLTSTRETCH;
	c->Caps2 = D3DCAPS2_CANRENDERWINDOWED | D3DCAPS2_DYNAMICTEXTURES;
	c->PresentationIntervals = D3DPRESENT_INTERVAL_ONE | D3DPRESENT_INTERVAL_IMMEDIATE;

	c->DevCaps =
		D3DDEVCAPS_EXECUTESYSTEMMEMORY |
		D3DDEVCAPS_TLVERTEXSYSTEMMEMORY |
		D3DDEVCAPS_TEXTUREVIDEOMEMORY |
		D3DDEVCAPS_DRAWPRIMTLVERTEX |
		D3DDEVCAPS_CANRENDERAFTERFLIP |
		D3DDEVCAPS_DRAWPRIMITIVES2 |
		D3DDEVCAPS_DRAWPRIMITIVES2EX |
		D3DDEVCAPS_HWRASTERIZATION;

	c->PrimitiveMiscCaps =
		D3DPMISCCAPS_MASKZ |
		D3DPMISCCAPS_CULLNONE |
		D3DPMISCCAPS_CULLCW |
		D3DPMISCCAPS_CULLCCW |
		D3DPMISCCAPS_COLORWRITEENABLE |
		D3DPMISCCAPS_BLENDOP;

	c->RasterCaps =
		D3DPRASTERCAPS_DITHER |
		D3DPRASTERCAPS_ZTEST |
		D3DPRASTERCAPS_FOGVERTEX;

	c->ZCmpCaps =
		D3DPCMPCAPS_NEVER | D3DPCMPCAPS_LESS | D3DPCMPCAPS_EQUAL |
		D3DPCMPCAPS_LESSEQUAL | D3DPCMPCAPS_GREATER | D3DPCMPCAPS_NOTEQUAL |
		D3DPCMPCAPS_GREATEREQUAL | D3DPCMPCAPS_ALWAYS;
	c->AlphaCmpCaps = c->ZCmpCaps;

	c->SrcBlendCaps =
		D3DPBLENDCAPS_ZERO | D3DPBLENDCAPS_ONE |
		D3DPBLENDCAPS_SRCCOLOR | D3DPBLENDCAPS_INVSRCCOLOR |
		D3DPBLENDCAPS_SRCALPHA | D3DPBLENDCAPS_INVSRCALPHA |
		D3DPBLENDCAPS_DESTALPHA | D3DPBLENDCAPS_INVDESTALPHA |
		D3DPBLENDCAPS_DESTCOLOR | D3DPBLENDCAPS_INVDESTCOLOR |
		D3DPBLENDCAPS_SRCALPHASAT | D3DPBLENDCAPS_BOTHSRCALPHA |
		D3DPBLENDCAPS_BOTHINVSRCALPHA;
	c->DestBlendCaps = c->SrcBlendCaps;

	c->ShadeCaps =
		D3DPSHADECAPS_COLORGOURAUDRGB |
		D3DPSHADECAPS_SPECULARGOURAUDRGB |
		D3DPSHADECAPS_ALPHAGOURAUDBLEND |
		D3DPSHADECAPS_FOGGOURAUD;

	c->TextureCaps =
		D3DPTEXTURECAPS_PERSPECTIVE |
		D3DPTEXTURECAPS_POW2 |
		D3DPTEXTURECAPS_ALPHA |
		D3DPTEXTURECAPS_MIPMAP;

	c->TextureFilterCaps =
		D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR |
		D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR |
		D3DPTFILTERCAPS_MAGFPOINT | D3DPTFILTERCAPS_MAGFLINEAR;

	c->TextureAddressCaps =
		D3DPTADDRESSCAPS_WRAP | D3DPTADDRESSCAPS_MIRROR |
		D3DPTADDRESSCAPS_CLAMP | D3DPTADDRESSCAPS_BORDER |
		D3DPTADDRESSCAPS_INDEPENDENTUV;

	c->LineCaps =
		D3DLINECAPS_TEXTURE | D3DLINECAPS_ZTEST |
		D3DLINECAPS_BLEND | D3DLINECAPS_ALPHACMP | D3DLINECAPS_FOG;

	c->MaxTextureWidth = 1024u;
	c->MaxTextureHeight = 1024u;
	c->MaxVolumeExtent = 0u;
	c->MaxTextureRepeat = 2048u;
	c->MaxTextureAspectRatio = 1024u;
	c->MaxAnisotropy = 1u;
	c->MaxVertexW = 1.0e10f;

	c->StencilCaps =
		D3DSTENCILCAPS_KEEP | D3DSTENCILCAPS_ZERO | D3DSTENCILCAPS_REPLACE |
		D3DSTENCILCAPS_INCRSAT | D3DSTENCILCAPS_DECRSAT | D3DSTENCILCAPS_INVERT;

	c->FVFCaps = 2u | D3DFVFCAPS_DONOTSTRIPELEMENTS;
	c->TextureOpCaps =
		D3DTEXOPCAPS_DISABLE | D3DTEXOPCAPS_SELECTARG1 | D3DTEXOPCAPS_SELECTARG2 |
		D3DTEXOPCAPS_MODULATE | D3DTEXOPCAPS_MODULATE2X | D3DTEXOPCAPS_MODULATE4X |
		D3DTEXOPCAPS_ADD | D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_ADDSIGNED2X |
		D3DTEXOPCAPS_BLENDDIFFUSEALPHA | D3DTEXOPCAPS_BLENDTEXTUREALPHA |
		D3DTEXOPCAPS_BLENDFACTORALPHA;
	c->MaxTextureBlendStages = 2u;
	c->MaxSimultaneousTextures = 2u;

	c->MaxPointSize = 1.0f;
	c->MaxPrimitiveCount = 65535u;
	c->MaxVertexIndex = 65535u;
	c->MaxStreams = 1u;
	c->MaxStreamStride = 256u;
	c->VertexShaderVersion = D3DVS_VERSION(0, 0);
	c->PixelShaderVersion = D3DPS_VERSION(0, 0);
	c->MaxPixelShaderValue = 1.0f;

	(VOID)ppdev;
}

VOID
R128D3dFillHalInfo(PR128_PDEV ppdev, DD_HALINFO *pHalInfo)
{
	memset(&s_R128D3dGlobalData, 0, sizeof(s_R128D3dGlobalData));
	s_R128D3dGlobalData.dwSize = sizeof(s_R128D3dGlobalData);
	s_R128D3dGlobalData.hwCaps.dwSize = sizeof(s_R128D3dGlobalData.hwCaps);
	s_R128D3dGlobalData.hwCaps.dwFlags = D3DDD_COLORMODEL | D3DDD_DEVCAPS | D3DDD_TRICAPS | D3DDD_DEVICERENDERBITDEPTH | D3DDD_DEVICEZBUFFERBITDEPTH;
	s_R128D3dGlobalData.hwCaps.dcmColorModel = D3DCOLOR_RGB;
	s_R128D3dGlobalData.hwCaps.dwDevCaps =
		D3DDEVCAPS_EXECUTESYSTEMMEMORY | D3DDEVCAPS_TLVERTEXSYSTEMMEMORY |
		D3DDEVCAPS_TEXTUREVIDEOMEMORY | D3DDEVCAPS_DRAWPRIMTLVERTEX |
		D3DDEVCAPS_DRAWPRIMITIVES2 | D3DDEVCAPS_DRAWPRIMITIVES2EX |
		D3DDEVCAPS_HWRASTERIZATION;
	s_R128D3dGlobalData.hwCaps.dwDeviceRenderBitDepth = DDBD_16 | DDBD_32;
	s_R128D3dGlobalData.hwCaps.dwDeviceZBufferBitDepth = DDBD_16 | DDBD_24 | DDBD_32;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwSize = sizeof(D3DPRIMCAPS);
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwMiscCaps = D3DPMISCCAPS_MASKZ | D3DPMISCCAPS_CULLNONE | D3DPMISCCAPS_CULLCW | D3DPMISCCAPS_CULLCCW;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwRasterCaps = D3DPRASTERCAPS_DITHER | D3DPRASTERCAPS_ZTEST | D3DPRASTERCAPS_FOGVERTEX;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwZCmpCaps = 0xFFu;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwSrcBlendCaps = 0x1FFFu;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwDestBlendCaps = 0x1FFFu;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwAlphaCmpCaps = 0xFFu;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwShadeCaps = D3DPSHADECAPS_COLORGOURAUDRGB | D3DPSHADECAPS_SPECULARGOURAUDRGB | D3DPSHADECAPS_ALPHAGOURAUDBLEND | D3DPSHADECAPS_FOGGOURAUD;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwTextureCaps = D3DPTEXTURECAPS_PERSPECTIVE | D3DPTEXTURECAPS_POW2 | D3DPTEXTURECAPS_ALPHA;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwTextureFilterCaps = D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MAGFPOINT | D3DPTFILTERCAPS_MAGFLINEAR;
	s_R128D3dGlobalData.hwCaps.dpcTriCaps.dwTextureAddressCaps = D3DPTADDRESSCAPS_WRAP | D3DPTADDRESSCAPS_MIRROR | D3DPTADDRESSCAPS_CLAMP | D3DPTADDRESSCAPS_BORDER;

	memset(&s_R128D3dCallbacks, 0, sizeof(s_R128D3dCallbacks));
	s_R128D3dCallbacks.dwSize = sizeof(s_R128D3dCallbacks);
	s_R128D3dCallbacks.ContextCreate = R128D3dContextCreate;
	s_R128D3dCallbacks.ContextDestroy = R128D3dContextDestroy;
	s_R128D3dCallbacks.ContextDestroyAll = R128D3dContextDestroyAll;

	pHalInfo->dwFlags |= DDHALINFO_GETDRIVERINFO2;
	pHalInfo->ddCaps.ddsCaps.dwCaps |=
		DDSCAPS_3DDEVICE | DDSCAPS_TEXTURE | DDSCAPS_ZBUFFER | DDSCAPS_MIPMAP;
	pHalInfo->lpD3DGlobalDriverData = &s_R128D3dGlobalData;
	pHalInfo->lpD3DHALCallbacks = &s_R128D3dCallbacks;
	pHalInfo->lpD3DBufCallbacks = NULL;
	(VOID)ppdev;
}

BOOL
R128D3dGetDriverInfo(PR128_PDEV ppdev, PDD_GETDRIVERINFODATA lpInfo)
{
	if (!ppdev->bCce3d || ppdev->ulBitCount == 8u) {
		return FALSE;
	}

	if (R128D3dGuidsEqual(&lpInfo->guidInfo, &s_GuidMisc2Callbacks)) {
		DD_MISCELLANEOUS2CALLBACKS m2;
		DWORD sz = (lpInfo->dwExpectedSize < sizeof(m2)) ? lpInfo->dwExpectedSize : (DWORD)sizeof(m2);
		memset(&m2, 0, sizeof(m2));
		m2.dwSize = sizeof(m2);
		m2.dwFlags = DDHAL_MISC2CB32_GETDRIVERSTATE |
		             DDHAL_MISC2CB32_CREATESURFACEEX |
		             DDHAL_MISC2CB32_DESTROYDDLOCAL;
		m2.GetDriverState = R128DdGetDriverState;
		m2.CreateSurfaceEx = R128DdCreateSurfaceEx;
		m2.DestroyDDLocal = R128DdDestroyDDLocal;
		memcpy(lpInfo->lpvData, &m2, sz);
		lpInfo->dwActualSize = sizeof(m2);
		lpInfo->ddRVal = DD_OK;
		return TRUE;
	}

	if (R128D3dGuidsEqual(&lpInfo->guidInfo, &s_GuidD3dCallbacks3)) {
		D3DNTHAL_CALLBACKS3 cb3;
		DWORD sz = (lpInfo->dwExpectedSize < sizeof(cb3)) ? lpInfo->dwExpectedSize : (DWORD)sizeof(cb3);
		memset(&cb3, 0, sizeof(cb3));
		cb3.dwSize = sizeof(cb3);
		cb3.dwFlags = D3DNTHAL3_CB32_VALIDATETEXTURESTAGESTATE | D3DNTHAL3_CB32_DRAWPRIMITIVES2;
		cb3.ValidateTextureStageState = R128D3dValidateTextureStageState;
		cb3.DrawPrimitives2 = R128D3dDrawPrimitives2;
		memcpy(lpInfo->lpvData, &cb3, sz);
		lpInfo->dwActualSize = sizeof(cb3);
		lpInfo->ddRVal = DD_OK;
		return TRUE;
	}

	if (R128D3dGuidsEqual(&lpInfo->guidInfo, &s_GuidD3dExtendedCaps)) {
		D3DNTHAL_D3DEXTENDEDCAPS ec;
		DWORD sz = (lpInfo->dwExpectedSize < sizeof(ec)) ? lpInfo->dwExpectedSize : (DWORD)sizeof(ec);
		memset(&ec, 0, sizeof(ec));
		ec.dwSize = sizeof(ec);
		ec.dwMinTextureWidth = 1u;
		ec.dwMaxTextureWidth = 1024u;
		ec.dwMinTextureHeight = 1u;
		ec.dwMaxTextureHeight = 1024u;
		ec.dwMaxTextureRepeat = 2048u;
		ec.dwMaxTextureAspectRatio = 1024u;
		ec.dwMaxAnisotropy = 1u;
		ec.dwStencilCaps =
			D3DSTENCILCAPS_KEEP | D3DSTENCILCAPS_ZERO | D3DSTENCILCAPS_REPLACE |
			D3DSTENCILCAPS_INCRSAT | D3DSTENCILCAPS_DECRSAT | D3DSTENCILCAPS_INVERT;
		ec.dwFVFCaps = 2u | D3DFVFCAPS_DONOTSTRIPELEMENTS;
		ec.dwTextureOpCaps =
			D3DTEXOPCAPS_DISABLE | D3DTEXOPCAPS_SELECTARG1 | D3DTEXOPCAPS_SELECTARG2 |
			D3DTEXOPCAPS_MODULATE | D3DTEXOPCAPS_MODULATE2X | D3DTEXOPCAPS_MODULATE4X |
			D3DTEXOPCAPS_ADD | D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_ADDSIGNED2X |
			D3DTEXOPCAPS_BLENDDIFFUSEALPHA | D3DTEXOPCAPS_BLENDTEXTUREALPHA |
			D3DTEXOPCAPS_BLENDFACTORALPHA;
		ec.wMaxTextureBlendStages = 2u;
		ec.wMaxSimultaneousTextures = 2u;
		ec.dvMaxVertexW = 1.0e10f;
		memcpy(lpInfo->lpvData, &ec, sz);
		lpInfo->dwActualSize = sizeof(ec);
		lpInfo->ddRVal = DD_OK;
		return TRUE;
	}

	if (R128D3dGuidsEqual(&lpInfo->guidInfo, &s_GuidD3dParseUnknown)) {
		ppdev->pfnParseUnknownCommand = (PFND3DNTPARSEUNKNOWNCOMMAND)lpInfo->lpvData;
		lpInfo->ddRVal = DD_OK;
		return TRUE;
	}

	if (R128D3dGuidsEqual(&lpInfo->guidInfo, &s_GuidZPixelFormats)) {
		struct {
			DWORD         dwCount;
			DDPIXELFORMAT fmts[3];
		} zbuf;
		DWORD sz;
		memset(&zbuf, 0, sizeof(zbuf));
		zbuf.dwCount = 3u;
		zbuf.fmts[0].dwSize = sizeof(DDPIXELFORMAT);
		zbuf.fmts[0].dwFlags = DDPF_ZBUFFER;
		zbuf.fmts[0].dwZBufferBitDepth = 16u;
		zbuf.fmts[0].dwZBitMask = 0x0000FFFFu;

		zbuf.fmts[1].dwSize = sizeof(DDPIXELFORMAT);
		zbuf.fmts[1].dwFlags = DDPF_ZBUFFER | DDPF_STENCILBUFFER;
		zbuf.fmts[1].dwZBufferBitDepth = 32u;
		zbuf.fmts[1].dwStencilBitDepth = 8u;
		zbuf.fmts[1].dwZBitMask = 0x00FFFFFFu;
		zbuf.fmts[1].dwStencilBitMask = 0xFF000000u;

		zbuf.fmts[2].dwSize = sizeof(DDPIXELFORMAT);
		zbuf.fmts[2].dwFlags = DDPF_ZBUFFER;
		zbuf.fmts[2].dwZBufferBitDepth = 32u;
		zbuf.fmts[2].dwZBitMask = 0x00FFFFFFu;

		sz = (lpInfo->dwExpectedSize < sizeof(zbuf)) ? lpInfo->dwExpectedSize : (DWORD)sizeof(zbuf);
		memcpy(lpInfo->lpvData, &zbuf, sz);
		lpInfo->dwActualSize = sizeof(zbuf);
		lpInfo->ddRVal = DD_OK;
		return TRUE;
	}

	if (R128D3dGuidsEqual(&lpInfo->guidInfo, &s_GuidGetDriverInfo2)) {
		DDNT_GETDRIVERINFO2DATA *pgdi2 = (DDNT_GETDRIVERINFO2DATA *)lpInfo->lpvData;
		if (pgdi2 == NULL || pgdi2->dwMagic != _NT_D3DGDI2_MAGIC) {
			return FALSE;
		}
		switch (pgdi2->dwType) {
		case _NT_D3DGDI2_TYPE_DXVERSION: {
			DDNT_DXVERSION *pVer = (DDNT_DXVERSION *)lpInfo->lpvData;
			ppdev->dwDxVersion = pVer->dwDXVersion;
			lpInfo->dwActualSize = sizeof(DDNT_DXVERSION);
			lpInfo->ddRVal = DD_OK;
			return TRUE;
		}
		case _NT_D3DGDI2_TYPE_GETD3DCAPS8: {
			D3DCAPS8 caps;
			DWORD sz = (pgdi2->dwExpectedSize < sizeof(caps)) ? pgdi2->dwExpectedSize : (DWORD)sizeof(caps);
			R128FillD3dCaps8(ppdev, &caps);
			memcpy(lpInfo->lpvData, &caps, sz);
			lpInfo->dwActualSize = sz;
			lpInfo->ddRVal = DD_OK;
			return TRUE;
		}
		case _NT_D3DGDI2_TYPE_GETFORMATCOUNT: {
			DDNT_GETFORMATCOUNTDATA *pCnt = (DDNT_GETFORMATCOUNTDATA *)lpInfo->lpvData;
			pCnt->dwFormatCount = (DWORD)(sizeof(s_R128Formats) / sizeof(s_R128Formats[0]));
			pCnt->dwReserved = 0u;
			lpInfo->dwActualSize = sizeof(DDNT_GETFORMATCOUNTDATA);
			lpInfo->ddRVal = DD_OK;
			return TRUE;
		}
		case _NT_D3DGDI2_TYPE_GETFORMAT: {
			DDNT_GETFORMATDATA *pFmt = (DDNT_GETFORMATDATA *)lpInfo->lpvData;
			DWORD idx = pFmt->dwFormatIndex;
			DWORD nFmts = (DWORD)(sizeof(s_R128Formats) / sizeof(s_R128Formats[0]));
			if (idx >= nFmts) {
				lpInfo->ddRVal = DDERR_INVALIDPARAMS;
				return TRUE;
			}
			memset(&pFmt->format, 0, sizeof(pFmt->format));
			pFmt->format.dwSize = sizeof(DDPIXELFORMAT);
			pFmt->format.dwFlags = DDPF_D3DFORMAT;
			pFmt->format.dwFourCC = (DWORD)s_R128Formats[idx].fmt;
			pFmt->format.dwOperations = s_R128Formats[idx].ops;
			lpInfo->dwActualSize = sizeof(DDNT_GETFORMATDATA);
			lpInfo->ddRVal = DD_OK;
			return TRUE;
		}
		default:
			lpInfo->ddRVal = DDERR_CURRENTLYNOTAVAIL;
			return TRUE;
		}
	}

	return FALSE;
}
