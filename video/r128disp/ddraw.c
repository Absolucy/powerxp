// ATI Rage 128 / Rage 128 Pro DirectDraw HAL for Windows XP SP1 PowerPC.
// Shares one unified linear VRAM heap with GDI DFBs via dxg.sys, drives hardware
// 2D colorfill / VRAM blit / source colorkey / CCE 3D stretch / CRTC page flipping,
// and handles Uni-North MSR_LE=1 byte/address endianness cleanly on Lock/Unlock.

#include "r128disp.h"

// GUID for DdGetDriverInfo NT callbacks (matches ddrawint.h GUID_NTCallbacks).
static const GUID s_GuidNtCallbacks = {
	0x6FE9ECDEu, 0xDF89u, 0x11D1u, { 0x9Du, 0xB0u, 0x00u, 0x60u, 0x08u, 0x27u, 0x71u, 0xBAu }
};

static BOOL
R128GuidsEqual(const GUID *a, const GUID *b)
{
	return memcmp(a, b, sizeof(GUID)) == 0;
}

static VOID
R128SetDdRopBit(DWORD *ropTable, DWORD rop3)
{
	DWORD idx = (rop3 >> 16) & 0xFFu;
	ropTable[idx >> 5] |= (1u << (idx & 31u));
}

static ULONG
R128AlignStride(ULONG widthPx, ULONG bypp, ULONG *pPitchPxOut)
{
	ULONG pitchPx = (widthPx + 7u) & ~7u;
	ULONG stride;
	if (pitchPx == 0) {
		pitchPx = 8u;
	}
	stride = pitchPx * bypp;
	while ((stride & 31u) != 0) {
		pitchPx += 8u;
		stride = pitchPx * bypp;
	}
	if (pPitchPxOut != NULL) {
		*pPitchPxOut = pitchPx;
	}
	return stride;
}

static ULONG
R128SurfByppFromDd(PR128_PDEV ppdev, PDD_SURFACE_LOCAL lpSurf)
{
	if (lpSurf != NULL && lpSurf->lpGbl != NULL && (lpSurf->dwFlags & DDRAWISURF_HASPIXELFORMAT)) {
		const DDPIXELFORMAT *pf = &lpSurf->lpGbl->ddpfSurface;
		if (pf->dwFlags & DDPF_D3DFORMAT) {
			switch ((D3DFORMAT)pf->dwFourCC) {
			case D3DFMT_R5G6B5:
			case D3DFMT_X1R5G5B5:
			case D3DFMT_A1R5G5B5:
			case D3DFMT_A4R4G4B4:
			case D3DFMT_D16:
				return 2u;
			case D3DFMT_X8R8G8B8:
			case D3DFMT_A8R8G8B8:
			case D3DFMT_D24S8:
			case D3DFMT_D24X8:
				return 4u;
			default:
				break;
			}
		}
		if (pf->dwFlags & DDPF_ZBUFFER) {
			return (pf->dwZBufferBitDepth <= 16u) ? 2u : 4u;
		}
		if (pf->dwRGBBitCount == 16u) {
			return 2u;
		}
		if (pf->dwRGBBitCount == 32u) {
			return 4u;
		}
		if (pf->dwRGBBitCount == 8u) {
			return 1u;
		}
	}
	return ppdev->ulBypp;
}

static BOOL
R128IsSupportedD3dPixelFormat(const DDPIXELFORMAT *pf, DWORD caps)
{
	if (pf == NULL) {
		return FALSE;
	}
	if (pf->dwFlags & DDPF_D3DFORMAT) {
		switch ((D3DFORMAT)pf->dwFourCC) {
		case D3DFMT_X8R8G8B8:
		case D3DFMT_A8R8G8B8:
		case D3DFMT_R5G6B5:
		case D3DFMT_X1R5G5B5:
		case D3DFMT_A1R5G5B5:
		case D3DFMT_A4R4G4B4:
		case D3DFMT_D16:
		case D3DFMT_D24S8:
		case D3DFMT_D24X8:
			return TRUE;
		default:
			return FALSE;
		}
	}
	if ((caps & DDSCAPS_ZBUFFER) || (pf->dwFlags & DDPF_ZBUFFER)) {
		return pf->dwZBufferBitDepth == 16u || pf->dwZBufferBitDepth == 32u;
	}
	if (pf->dwFlags & DDPF_RGB) {
		if (pf->dwRGBBitCount == 32u) {
			return pf->dwRBitMask == 0x00FF0000u && pf->dwGBitMask == 0x0000FF00u && pf->dwBBitMask == 0x000000FFu;
		}
		if (pf->dwRGBBitCount == 16u) {
			if (pf->dwRBitMask == 0xF800u && pf->dwGBitMask == 0x07E0u && pf->dwBBitMask == 0x001Fu) return TRUE;
			if (pf->dwRBitMask == 0x7C00u && pf->dwGBitMask == 0x03E0u && pf->dwBBitMask == 0x001Fu) return TRUE;
			if (pf->dwRBitMask == 0x0F00u && pf->dwGBitMask == 0x00F0u && pf->dwBBitMask == 0x000Fu) return TRUE;
		}
	}
	return FALSE;
}

static BOOL
R128InitSurfFromDd(PR128_PDEV ppdev, PDD_SURFACE_LOCAL lpSurf, R128_SURF *out)
{
	PDD_SURFACE_GLOBAL gbl;
	ULONG stride, pitchPx;

	if (lpSurf == NULL || lpSurf->lpGbl == NULL || ppdev->ulBypp == 0) {
		return FALSE;
	}
	gbl = lpSurf->lpGbl;
	stride = (ULONG)gbl->lPitch;
	if (stride == 0 || (stride % ppdev->ulBypp) != 0) {
		return FALSE;
	}
	pitchPx = stride / ppdev->ulBypp;
	if ((pitchPx & 7u) != 0 || (gbl->fpVidMem & 31u) != 0) {
		return FALSE;
	}
	if (gbl->fpVidMem + stride * (ULONG)gbl->wHeight > ppdev->cbVram) {
		return FALSE;
	}

	memset(out, 0, sizeof(*out));
	out->ppdev = ppdev;
	out->bPrimary = (lpSurf->ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) != 0;
	out->bInVram = TRUE;
	out->ulVramOffset = (ULONG)gbl->fpVidMem;
	out->ulVramSize = stride * (ULONG)gbl->wHeight;
	out->ulPitchPixels = pitchPx;
	out->lDelta = (LONG)stride;
	out->ulPitchOffset = R128_PACK_PITCH_OFFSET(out->ulVramOffset, pitchPx);
	out->cx = (ULONG)gbl->wWidth;
	out->cy = (ULONG)gbl->wHeight;
	return TRUE;
}

static BOOL
R128IsInVBlank(PR128_PDEV ppdev)
{
	if (!ppdev->bVBlankWorks || ppdev->pvMmio == NULL) {
		return FALSE;
	}
	return (R128MmioRead32(ppdev, R128_CRTC_STATUS) & R128_CRTC_VBLANK_CUR) != 0;
}

static ULONG
R128CurrentScanLine(PR128_PDEV ppdev)
{
	if (!ppdev->bVBlankWorks || ppdev->pvMmio == NULL) {
		return 0;
	}
	return (R128MmioRead32(ppdev, R128_CRTC_VLINE_CRNT_VLINE) >> R128_CRTC_CRNT_VLINE_SHIFT) &
	       R128_CRTC_CRNT_VLINE_MASK;
}

// Probe briefly whether CRTC_STATUS / CRTC_VLINE tick on this hardware (real Rage 128 vs QEMU).
static VOID
R128ProbeVBlank(PR128_PDEV ppdev)
{
	LONGLONG freq = 0, t0 = 0, now = 0, limit;
	ULONG line0;

	ppdev->bVBlankWorks = FALSE;
	ppdev->liFlipDuration = 0;
	if (ppdev->pvMmio == NULL || !ppdev->bAccelFull) {
		return;
	}

	EngQueryPerformanceFrequency(&freq);
	if (freq <= 0) {
		return;
	}
	// Default conservative 60 Hz frame duration (~16.7 ms) as fallback.
	ppdev->liFlipDuration = freq / 60;

	line0 = (R128MmioRead32(ppdev, R128_CRTC_VLINE_CRNT_VLINE) >> R128_CRTC_CRNT_VLINE_SHIFT) &
	        R128_CRTC_CRNT_VLINE_MASK;
	EngQueryPerformanceCounter(&t0);
	limit = t0 + (freq / 200); // wait at most 5 ms for scanline movement
	do {
		ULONG line = (R128MmioRead32(ppdev, R128_CRTC_VLINE_CRNT_VLINE) >> R128_CRTC_CRNT_VLINE_SHIFT) &
		             R128_CRTC_CRNT_VLINE_MASK;
		if (line != line0) {
			ppdev->bVBlankWorks = TRUE;
			break;
		}
		EngQueryPerformanceCounter(&now);
	} while (now < limit);
}

VOID
R128DdResetDisplayOffset(PR128_PDEV ppdev)
{
	if (ppdev == NULL || ppdev->pvMmio == NULL) {
		return;
	}
	if (ppdev->ulFlipOffset != 0) {
		ULONG cntl = R128MmioRead32(ppdev, R128_CRTC_OFFSET_CNTL);
		R128WaitIdle(ppdev);
		R128FlushPixelCache(ppdev);
		R128MmioWrite32(ppdev, R128_CRTC_OFFSET_CNTL, (cntl & ~(1u << 15)) | R128_CRTC_OFFSET_FLIP_CNTL);
		R128MmioWrite32(ppdev, R128_CRTC_OFFSET, 0u);
		ppdev->ulFlipOffset = 0;
		ppdev->bFlipPending = FALSE;
	}
}

static VOID
R128ClearDdLocks(PR128_PDEV ppdev)
{
	memset(ppdev->aDdLocks, 0, sizeof(ppdev->aDdLocks));
}

static PR128_DD_LOCK
R128FindDdLock(PR128_PDEV ppdev, PDD_SURFACE_LOCAL lpSurf)
{
	ULONG i;
	for (i = 0; i < R128_MAX_DD_LOCKS; i++) {
		if (ppdev->aDdLocks[i].bInUse && ppdev->aDdLocks[i].lpSurf == lpSurf) {
			return &ppdev->aDdLocks[i];
		}
	}
	return NULL;
}

static PR128_DD_LOCK
R128AllocDdLock(PR128_PDEV ppdev, PDD_SURFACE_LOCAL lpSurf)
{
	ULONG i;
	PR128_DD_LOCK existing = R128FindDdLock(ppdev, lpSurf);
	if (existing != NULL) {
		return existing;
	}
	for (i = 0; i < R128_MAX_DD_LOCKS; i++) {
		if (!ppdev->aDdLocks[i].bInUse) {
			memset(&ppdev->aDdLocks[i], 0, sizeof(ppdev->aDdLocks[i]));
			ppdev->aDdLocks[i].bInUse = TRUE;
			ppdev->aDdLocks[i].lpSurf = lpSurf;
			return &ppdev->aDdLocks[i];
		}
	}
	return NULL;
}

// DirectDraw HAL callbacks.

static DWORD APIENTRY
R128DdMapMemory(PDD_MAPMEMORYDATA lpMapMemory)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpMapMemory->lpDD->dhpdev;
	VIDEO_SHARE_MEMORY shareMem;
	VIDEO_SHARE_MEMORY_INFORMATION shareInfo;
	DWORD returned = 0;

	memset(&shareMem, 0, sizeof(shareMem));
	shareMem.ProcessHandle = lpMapMemory->hProcess;

	if (lpMapMemory->bMap) {
		shareMem.RequestedVirtualAddress = NULL;
		shareMem.ViewOffset = 0;
		shareMem.ViewSize = ppdev->ulDdHeapEnd;
		if (EngDeviceIoControl(
				ppdev->hDriver,
				IOCTL_VIDEO_SHARE_VIDEO_MEMORY,
				&shareMem, sizeof(shareMem),
				&shareInfo, sizeof(shareInfo),
				&returned)) {
			lpMapMemory->ddRVal = DDERR_GENERIC;
			return DDHAL_DRIVER_HANDLED;
		}
		lpMapMemory->fpProcess = (FLATPTR)shareInfo.VirtualAddress;
	} else {
		shareMem.RequestedVirtualAddress = (PVOID)lpMapMemory->fpProcess;
		shareMem.ViewOffset = 0;
		shareMem.ViewSize = 0;
		EngDeviceIoControl(
			ppdev->hDriver,
			IOCTL_VIDEO_UNSHARE_VIDEO_MEMORY,
			&shareMem, sizeof(shareMem),
			NULL, 0,
			&returned);
	}

	lpMapMemory->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdCanCreateSurface(PDD_CANCREATESURFACEDATA lpCanCreate)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpCanCreate->lpDD->dhpdev;
	PDD_SURFACEDESC desc = lpCanCreate->lpDDSurfaceDesc;
	DWORD caps;
	BOOL bAllow3d;

	if (desc == NULL) {
		lpCanCreate->ddRVal = DDERR_INVALIDPARAMS;
		return DDHAL_DRIVER_HANDLED;
	}
	caps = desc->ddsCaps.dwCaps;
	bAllow3d = (ppdev->bCce3d && ppdev->ulBitCount != 8u);

	if (caps & (DDSCAPS_OVERLAY | DDSCAPS_EXECUTEBUFFER)) {
		lpCanCreate->ddRVal = DDERR_UNSUPPORTED;
		return DDHAL_DRIVER_HANDLED;
	}
	if (!bAllow3d && (caps & (DDSCAPS_ZBUFFER | DDSCAPS_TEXTURE | DDSCAPS_3DDEVICE))) {
		lpCanCreate->ddRVal = DDERR_UNSUPPORTED;
		return DDHAL_DRIVER_HANDLED;
	}
	if (lpCanCreate->bIsDifferentPixelFormat) {
		if (!bAllow3d || !(desc->dwFlags & DDSD_PIXELFORMAT) ||
		    !R128IsSupportedD3dPixelFormat(&desc->ddpfPixelFormat, caps)) {
			lpCanCreate->ddRVal = DDERR_INVALIDPIXELFORMAT;
			return DDHAL_DRIVER_HANDLED;
		}
	}
	if ((desc->dwFlags & DDSD_WIDTH) && desc->dwWidth > 2048u) {
		lpCanCreate->ddRVal = DDERR_INVALIDPARAMS;
		return DDHAL_DRIVER_HANDLED;
	}
	if ((desc->dwFlags & DDSD_HEIGHT) && desc->dwHeight > 2048u) {
		lpCanCreate->ddRVal = DDERR_INVALIDPARAMS;
		return DDHAL_DRIVER_HANDLED;
	}
	if (!ppdev->bEnabled) {
		lpCanCreate->ddRVal = DDERR_SURFACELOST;
		return DDHAL_DRIVER_HANDLED;
	}

	lpCanCreate->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdCreateSurface(PDD_CREATESURFACEDATA lpCreate)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpCreate->lpDD->dhpdev;
	PDD_SURFACEDESC desc = lpCreate->lpDDSurfaceDesc;
	DWORD i;

	for (i = 0; i < lpCreate->dwSCnt; i++) {
		PDD_SURFACE_LOCAL lcl = lpCreate->lplpSList[i];
		PDD_SURFACE_GLOBAL gbl = lcl->lpGbl;
		ULONG bypp = R128SurfByppFromDd(ppdev, lcl);
		ULONG stride, blockBytes;

		if (lcl->ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) {
			gbl->lPitch = ppdev->lDelta;
			gbl->fpVidMem = 0;
			if (i == 0 && desc != NULL) {
				desc->lPitch = ppdev->lDelta;
				desc->dwFlags |= DDSD_PITCH;
			}
			continue;
		}

		// Flipping backbuffers must match CRTC_PITCH (screen lDelta) for scanout.
		if ((lcl->ddsCaps.dwCaps & (DDSCAPS_FLIP | DDSCAPS_BACKBUFFER)) &&
		    (ULONG)gbl->wWidth == ppdev->cxScreen &&
		    (ULONG)gbl->wHeight == ppdev->cyScreen &&
		    bypp == ppdev->ulBypp) {
			stride = (ULONG)ppdev->lDelta;
		} else if ((lcl->ddsCaps.dwCaps & DDSCAPS_TEXTURE) &&
		           !(lcl->ddsCaps.dwCaps & DDSCAPS_3DDEVICE)) {
			// Rage 128 textures require power-of-two pitch in texels (each mip halves pitch down to 1).
			ULONG w = (ULONG)gbl->wWidth;
			ULONG pow2 = 1u;
			while (pow2 < w && pow2 < 2048u) {
				pow2 <<= 1;
			}
			stride = pow2 * bypp;
		} else {
			stride = R128AlignStride((ULONG)gbl->wWidth, bypp, NULL);
		}

		blockBytes = (stride * (ULONG)gbl->wHeight + 31u) & ~31u;
		if (blockBytes < 32u) {
			blockBytes = 32u;
		}
		gbl->lPitch = (LONG)stride;
		gbl->dwBlockSizeX = blockBytes;
		gbl->dwBlockSizeY = 1u;
		gbl->fpVidMem = DDHAL_PLEASEALLOC_BLOCKSIZE;
		if (i == 0 && desc != NULL) {
			desc->lPitch = (LONG)stride;
			desc->dwFlags |= DDSD_PITCH;
		}
	}

	lpCreate->ddRVal = DD_OK;
	return DDHAL_DRIVER_NOTHANDLED;
}

static DWORD APIENTRY
R128DdDestroySurface(PDD_DESTROYSURFACEDATA lpDestroy)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpDestroy->lpDD->dhpdev;
	PDD_SURFACE_LOCAL lcl = lpDestroy->lpDDSurface;
	PR128_DD_LOCK lock = R128FindDdLock(ppdev, lcl);

	if (lock != NULL) {
		lock->bInUse = FALSE;
	}
	if (lcl != NULL && (lcl->ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE)) {
		R128DdResetDisplayOffset(ppdev);
	}
	if (ppdev->bHwBusy) {
		R128WaitIdle(ppdev);
	}

	lpDestroy->ddRVal = DD_OK;
	return DDHAL_DRIVER_NOTHANDLED;
}

static DWORD APIENTRY
R128DdLock(PDD_LOCKDATA lpLock)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpLock->lpDD->dhpdev;
	PDD_SURFACE_LOCAL lcl = lpLock->lpDDSurface;
	PDD_SURFACE_GLOBAL gbl = lcl->lpGbl;
	R128_SURF surf;
	RECTL rc;
	ULONG rectByteOffset;
	PBYTE userSurfBase;

	if (ppdev->bHwBusy) {
		R128WaitIdle(ppdev);
	}
	if (ppdev->bFlipPending && (ULONG)gbl->fpVidMem == ppdev->ulFlipOffset) {
		LONGLONG now = 0;
		EngQueryPerformanceCounter(&now);
		if (ppdev->liFlipDuration > 0 && (now - ppdev->liFlipTime) < ppdev->liFlipDuration) {
			if (ppdev->bVBlankWorks && !R128IsInVBlank(ppdev)) {
				// Let flip settle cleanly without blocking forever.
			}
		}
		ppdev->bFlipPending = FALSE;
	}

	// True little-endian PCI bridges can hand out the direct BAR0 mapping.
	if (ppdev->bBusLittleEndian) {
		return DDHAL_DRIVER_NOTHANDLED;
	}

	// Uni-North BE bridge: sync locked rectangle from VRAM into the process's LE staging aperture.
	{
		ULONG bypp = R128SurfByppFromDd(ppdev, lcl);
		ULONG stride = (ULONG)gbl->lPitch;
		ULONG cx = (ULONG)gbl->wWidth;
		ULONG cy = (ULONG)gbl->wHeight;

		if (lpLock->fpProcess == 0 || bypp == 0 || stride == 0 ||
		    gbl->fpVidMem + stride * cy > ppdev->cbVram) {
			lpLock->ddRVal = DDERR_GENERIC;
			return DDHAL_DRIVER_HANDLED;
		}

		if (lpLock->bHasRect) {
			rc = lpLock->rArea;
			if (rc.left < 0) rc.left = 0;
			if (rc.top < 0) rc.top = 0;
			if (rc.right > (LONG)cx) rc.right = (LONG)cx;
			if (rc.bottom > (LONG)cy) rc.bottom = (LONG)cy;
		} else {
			rc.left = 0;
			rc.top = 0;
			rc.right = (LONG)cx;
			rc.bottom = (LONG)cy;
		}

		userSurfBase = (PBYTE)(lpLock->fpProcess + gbl->fpVidMem);
		// DirectDraw's own ddsblt.c passes DDLOCK_WRITEONLY for partial/colorkey HEL blits that
		// leave untouched pixels intact, so only skip VRAM readback on DDLOCK_DISCARDCONTENTS.
		if (!(lpLock->dwFlags & DDLOCK_DISCARDCONTENTS) &&
		    rc.left < rc.right && rc.top < rc.bottom) {
			__try {
				R128ReadbackBytesRaw(
					ppdev, (ULONG)gbl->fpVidMem, (LONG)stride, bypp,
					cx, cy, &rc, userSurfBase, (LONG)stride, 0, 0);
			} __except (1) {
				lpLock->ddRVal = DDERR_SURFACELOST;
				return DDHAL_DRIVER_HANDLED;
			}
		}

		{
			PR128_DD_LOCK lock = R128AllocDdLock(ppdev, lcl);
			if (lock != NULL) {
				lock->fpProcess = lpLock->fpProcess;
				lock->ulVramOffset = (ULONG)gbl->fpVidMem;
				lock->ulPitchPixels = stride / bypp;
				lock->ulBypp = bypp;
				lock->lDelta = (LONG)stride;
				lock->cx = cx;
				lock->cy = cy;
				lock->rcLocked = rc;
				lock->bReadOnly = (lpLock->dwFlags & DDLOCK_READONLY) != 0;
			}
		}

		rectByteOffset = (ULONG)rc.top * stride + (ULONG)rc.left * bypp;
		lpLock->lpSurfData = (LPVOID)(userSurfBase + rectByteOffset);
		lpLock->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}
}

static DWORD APIENTRY
R128DdUnlock(PDD_UNLOCKDATA lpUnlock)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpUnlock->lpDD->dhpdev;
	PDD_SURFACE_LOCAL lcl = lpUnlock->lpDDSurface;
	PR128_DD_LOCK lock;

	if (ppdev->bBusLittleEndian) {
		lpUnlock->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	lock = R128FindDdLock(ppdev, lcl);
	if (lock != NULL) {
		if (!lock->bReadOnly && lock->fpProcess != 0 &&
		    lock->rcLocked.left < lock->rcLocked.right &&
		    lock->rcLocked.top < lock->rcLocked.bottom) {
			PBYTE userSurfBase = (PBYTE)(lock->fpProcess + lock->ulVramOffset);

			__try {
				R128UploadBytesRaw(
					ppdev, lock->ulVramOffset, lock->lDelta, lock->ulBypp,
					lock->cx, lock->cy, &lock->rcLocked, userSurfBase, lock->lDelta, 0, 0);
				ppdev->bTexCacheDirty = TRUE;
			} __except (1) {
				// Process unmapped or exited mid-unlock; drop safely.
			}
		}
		lock->bInUse = FALSE;
	}

	lpUnlock->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdBlt(PDD_BLTDATA lpBlt)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpBlt->lpDD->dhpdev;
	DWORD flags = lpBlt->dwFlags;
	R128_SURF dstSurf, srcSurf;
	RECTL rDst, rSrc;

	if (!ppdev->bEnabled || !ppdev->bAccelBasic) {
		return DDHAL_DRIVER_NOTHANDLED;
	}
	if (!R128InitSurfFromDd(ppdev, lpBlt->lpDDDestSurface, &dstSurf)) {
		return DDHAL_DRIVER_NOTHANDLED;
	}

	rDst = lpBlt->rDest;
	if (rDst.left >= rDst.right || rDst.top >= rDst.bottom) {
		lpBlt->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	// Hardware solid color fill.
	if (flags & DDBLT_COLORFILL) {
		R128HwSolidFillRect(&dstSurf, &rDst, lpBlt->bltFX.dwFillColor & ppdev->ulColorMask);
		lpBlt->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	// Hardware BLACKNESS / WHITENESS / SRCCOPY ROPs.
	// dxg.sys passes DirectDraw's masked ROP (high byte of high word: 0x00CC0000, not 0x00CC0020).
	if (flags & DDBLT_ROP) {
		DWORD rop = lpBlt->bltFX.dwROP & 0x00FF0000u;
		if (rop == (BLACKNESS & 0x00FF0000u)) {
			R128HwSolidFillRect(&dstSurf, &rDst, 0u);
			lpBlt->ddRVal = DD_OK;
			return DDHAL_DRIVER_HANDLED;
		}
		if (rop == (WHITENESS & 0x00FF0000u)) {
			R128HwSolidFillRect(&dstSurf, &rDst, ppdev->ulColorMask);
			lpBlt->ddRVal = DD_OK;
			return DDHAL_DRIVER_HANDLED;
		}
		if (rop != (SRCCOPY & 0x00FF0000u)) {
			return DDHAL_DRIVER_NOTHANDLED;
		}
	}

	// Reject unsupported FX or destination colorkey so ddraw.dll can fall back cleanly.
	if ((flags & (DDBLT_KEYDEST | DDBLT_KEYDESTOVERRIDE | DDBLT_ZBUFFER |
	              DDBLT_ALPHADEST | DDBLT_ALPHASRC |
	              DDBLT_ALPHADESTCONSTOVERRIDE | DDBLT_ALPHASRCCONSTOVERRIDE |
	              DDBLT_ALPHADESTSURFACEOVERRIDE | DDBLT_ALPHASRCSURFACEOVERRIDE)) != 0) {
		return DDHAL_DRIVER_NOTHANDLED;
	}
	if ((flags & DDBLT_DDFX) &&
	    (lpBlt->bltFX.dwDDFX & (DDBLTFX_MIRRORLEFTRIGHT | DDBLTFX_MIRRORUPDOWN |
	                            DDBLTFX_ROTATE90 | DDBLTFX_ROTATE180 | DDBLTFX_ROTATE270)) != 0) {
		return DDHAL_DRIVER_NOTHANDLED;
	}

	if (lpBlt->lpDDSrcSurface == NULL) {
		return DDHAL_DRIVER_NOTHANDLED;
	}
	if (lpBlt->lpDDSrcSurface == lpBlt->lpDDDestSurface) {
		srcSurf = dstSurf;
	} else if (!R128InitSurfFromDd(ppdev, lpBlt->lpDDSrcSurface, &srcSurf)) {
		return DDHAL_DRIVER_NOTHANDLED;
	}

	rSrc = lpBlt->rSrc;
	if (rSrc.left >= rSrc.right || rSrc.top >= rSrc.bottom) {
		lpBlt->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	{
		LONG dstW = rDst.right - rDst.left;
		LONG dstH = rDst.bottom - rDst.top;
		LONG srcW = rSrc.right - rSrc.left;
		LONG srcH = rSrc.bottom - rSrc.top;
		BOOL bSrcKey = FALSE;
		ULONG keyLow = 0, keyHigh = 0;

		if (flags & DDBLT_KEYSRCOVERRIDE) {
			bSrcKey = TRUE;
			keyLow = lpBlt->bltFX.ddckSrcColorkey.dwColorSpaceLowValue;
			keyHigh = lpBlt->bltFX.ddckSrcColorkey.dwColorSpaceHighValue;
		} else if ((flags & DDBLT_KEYSRC) &&
		           (lpBlt->lpDDSrcSurface->dwFlags & DDRAWISURF_HASCKEYSRCBLT)) {
			bSrcKey = TRUE;
			keyLow = lpBlt->lpDDSrcSurface->ddckCKSrcBlt.dwColorSpaceLowValue;
			keyHigh = lpBlt->lpDDSrcSurface->ddckCKSrcBlt.dwColorSpaceHighValue;
		}

		// 1:1 VRAM-to-VRAM copy or hardware single-color source colorkey.
		if (dstW == srcW && dstH == srcH) {
			POINTL ptSrc = { rSrc.left, rSrc.top };
			if (bSrcKey) {
				if (!ppdev->bAccelFull || keyLow != keyHigh) {
					return DDHAL_DRIVER_NOTHANDLED;
				}
				if (R128HwTransparentBlitClipped(&dstSurf, &srcSurf, NULL, &rDst, &ptSrc, keyLow & ppdev->ulColorMask)) {
					lpBlt->ddRVal = DD_OK;
					return DDHAL_DRIVER_HANDLED;
				}
				return DDHAL_DRIVER_NOTHANDLED;
			}
			R128HwVramBlitRopClipped(&dstSurf, &srcSurf, NULL, &rDst, &ptSrc, 0xCCu, 0u, FALSE);
			lpBlt->ddRVal = DD_OK;
			return DDHAL_DRIVER_HANDLED;
		}

		// Hardware 3D texture stretch blit via PIO CCE (real Rage 128 silicon).
		if (!bSrcKey && ppdev->bCce3d && ppdev->ulBitCount != 8u) {
			if (R128Hw3dStretchBlt(&dstSurf, NULL, &srcSurf, NULL, &rDst, &rSrc, FALSE)) {
				lpBlt->ddRVal = DD_OK;
				return DDHAL_DRIVER_HANDLED;
			}
		}
	}

	return DDHAL_DRIVER_NOTHANDLED;
}

static DWORD APIENTRY
R128DdFlip(PDD_FLIPDATA lpFlip)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpFlip->lpDD->dhpdev;
	ULONG targetOffset;
	ULONG cntl;

	if (!ppdev->bEnabled || ppdev->pvMmio == NULL || lpFlip->lpSurfTarg == NULL) {
		lpFlip->ddRVal = DDERR_SURFACELOST;
		return DDHAL_DRIVER_HANDLED;
	}

	// Ensure all queued 2D/3D writes to the target backbuffer have retired to VRAM.
	R128WaitIdle(ppdev);
	R128FlushPixelCache(ppdev);

	targetOffset = (ULONG)lpFlip->lpSurfTarg->lpGbl->fpVidMem;
	cntl = R128MmioRead32(ppdev, R128_CRTC_OFFSET_CNTL);
	cntl &= ~(1u << 15); // keep linear scanout (never enable tiling)
	if (lpFlip->dwFlags & DDFLIP_NOVSYNC) {
		cntl &= ~R128_CRTC_OFFSET_FLIP_CNTL;
	} else {
		cntl |= R128_CRTC_OFFSET_FLIP_CNTL;
	}
	R128MmioWrite32(ppdev, R128_CRTC_OFFSET_CNTL, cntl);
	R128MmioWrite32(ppdev, R128_CRTC_OFFSET, targetOffset);

	ppdev->ulFlipOffset = targetOffset;
	EngQueryPerformanceCounter(&ppdev->liFlipTime);
	ppdev->bFlipPending = !(lpFlip->dwFlags & DDFLIP_NOVSYNC);

	lpFlip->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdGetBltStatus(PDD_GETBLTSTATUSDATA lpGetBltStatus)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpGetBltStatus->lpDD->dhpdev;
	if (lpGetBltStatus->dwFlags == DDGBS_CANBLT) {
		lpGetBltStatus->ddRVal = DD_OK;
	} else {
		if (ppdev->bHwBusy && ppdev->pvMmio != NULL) {
			ULONG gui = R128MmioRead32(ppdev, R128_GUI_STAT);
			if (gui & R128_GUI_ACTIVE) {
				lpGetBltStatus->ddRVal = DDERR_WASSTILLDRAWING;
				return DDHAL_DRIVER_HANDLED;
			}
			ppdev->bHwBusy = FALSE;
		}
		lpGetBltStatus->ddRVal = DD_OK;
	}
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdGetFlipStatus(PDD_GETFLIPSTATUSDATA lpGetFlipStatus)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpGetFlipStatus->lpDD->dhpdev;
	if (ppdev->bFlipPending) {
		LONGLONG now = 0;
		EngQueryPerformanceCounter(&now);
		if (ppdev->liFlipDuration > 0 && (now - ppdev->liFlipTime) < ppdev->liFlipDuration) {
			lpGetFlipStatus->ddRVal = DDERR_WASSTILLDRAWING;
			return DDHAL_DRIVER_HANDLED;
		}
		ppdev->bFlipPending = FALSE;
	}
	lpGetFlipStatus->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdWaitForVerticalBlank(PDD_WAITFORVERTICALBLANKDATA lpWait)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpWait->lpDD->dhpdev;
	LONGLONG freq = 0, t0 = 0, now = 0, deadline;

	if (!ppdev->bVBlankWorks) {
		if (lpWait->dwFlags == DDWAITVB_I_TESTVB) {
			lpWait->bIsInVB = FALSE;
		}
		lpWait->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	if (lpWait->dwFlags == DDWAITVB_I_TESTVB) {
		lpWait->bIsInVB = R128IsInVBlank(ppdev);
		lpWait->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	EngQueryPerformanceFrequency(&freq);
	EngQueryPerformanceCounter(&t0);
	deadline = t0 + (freq / 30); // 33 ms safety cap so blanked CRTCs can never hang

	if (lpWait->dwFlags == DDWAITVB_BLOCKBEGIN) {
		while (R128IsInVBlank(ppdev)) {
			EngQueryPerformanceCounter(&now);
			if (now >= deadline) break;
		}
		while (!R128IsInVBlank(ppdev)) {
			EngQueryPerformanceCounter(&now);
			if (now >= deadline) break;
		}
		lpWait->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	if (lpWait->dwFlags == DDWAITVB_BLOCKEND) {
		while (!R128IsInVBlank(ppdev)) {
			EngQueryPerformanceCounter(&now);
			if (now >= deadline) break;
		}
		while (R128IsInVBlank(ppdev)) {
			EngQueryPerformanceCounter(&now);
			if (now >= deadline) break;
		}
		lpWait->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	return DDHAL_DRIVER_NOTHANDLED;
}

static DWORD APIENTRY
R128DdGetScanLine(PDD_GETSCANLINEDATA lpScanLine)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpScanLine->lpDD->dhpdev;
	if (!ppdev->bVBlankWorks) {
		lpScanLine->dwScanLine = 0;
		lpScanLine->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}
	if (R128IsInVBlank(ppdev)) {
		lpScanLine->ddRVal = DDERR_VERTICALBLANKINPROGRESS;
	} else {
		lpScanLine->dwScanLine = R128CurrentScanLine(ppdev);
		lpScanLine->ddRVal = DD_OK;
	}
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdSetColorKey(PDD_SETCOLORKEYDATA lpSetColorKey)
{
	lpSetColorKey->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdFreeDriverMemory(PDD_FREEDRIVERMEMORYDATA lpFree)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpFree->lpDD->dhpdev;
	if (ppdev->pDfbHead != NULL) {
		R128EvictAllDfbsToDib(ppdev);
		lpFree->ddRVal = DD_OK;
	} else {
		lpFree->ddRVal = DDERR_OUTOFMEMORY;
	}
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdFlipToGDISurface(PDD_FLIPTOGDISURFACEDATA lpFlipToGdi)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpFlipToGdi->lpDD->dhpdev;
	R128DdResetDisplayOffset(ppdev);
	lpFlipToGdi->ddRVal = DD_OK;
	return DDHAL_DRIVER_HANDLED;
}

static DWORD APIENTRY
R128DdGetDriverInfo(PDD_GETDRIVERINFODATA lpInfo)
{
	PR128_PDEV ppdev = (PR128_PDEV)lpInfo->dhpdev;
	lpInfo->ddRVal = DDERR_CURRENTLYNOTAVAIL;

	// dxg.sys already accounts for our unified pvmList VRAM heap in DxDdGetAvailDriverMemory,
	// so only expose NT callbacks (FreeDriverMemory + FlipToGDISurface) and DX8 D3D info here.
	if (R128GuidsEqual(&lpInfo->guidInfo, &s_GuidNtCallbacks)) {
		DD_NTCALLBACKS ntcb;
		DWORD sz = (lpInfo->dwExpectedSize < sizeof(ntcb)) ? lpInfo->dwExpectedSize : (DWORD)sizeof(ntcb);
		memset(&ntcb, 0, sizeof(ntcb));
		ntcb.dwSize = sizeof(ntcb);
		ntcb.dwFlags = DDHAL_NTCB32_FREEDRIVERMEMORY | DDHAL_NTCB32_FLIPTOGDISURFACE;
		ntcb.FreeDriverMemory = R128DdFreeDriverMemory;
		ntcb.FlipToGDISurface = R128DdFlipToGDISurface;
		memcpy(lpInfo->lpvData, &ntcb, sz);
		lpInfo->dwActualSize = sizeof(ntcb);
		lpInfo->ddRVal = DD_OK;
		return DDHAL_DRIVER_HANDLED;
	}

	if (ppdev != NULL && R128D3dGetDriverInfo(ppdev, lpInfo)) {
		return DDHAL_DRIVER_HANDLED;
	}

	return DDHAL_DRIVER_HANDLED;
}

// Display driver DirectDraw DDI entry points.

BOOL APIENTRY
DrvGetDirectDrawInfo(
	DHPDEV       dhpdev,
	DD_HALINFO  *pHalInfo,
	DWORD       *pdwNumHeaps,
	VIDEOMEMORY *pvmList,
	DWORD       *pdwNumFourCC,
	DWORD       *pdwFourCC
	)
{
	PR128_PDEV ppdev = (PR128_PDEV)dhpdev;
	ULONG fbBytes, heapBytes;
	BOOL canFlip;

	(VOID)pdwFourCC;

	if (ppdev == NULL || ppdev->pvVram == NULL || ppdev->pvMmio == NULL) {
		return FALSE;
	}

	*pdwNumFourCC = 0;
	*pdwNumHeaps = 0;

	fbBytes = (ULONG)ppdev->lDelta * ppdev->cyScreen;
	heapBytes = (ppdev->ulDdHeapEnd > ppdev->ulHeapStart) ? (ppdev->ulDdHeapEnd - ppdev->ulHeapStart) : 0u;
	canFlip = (heapBytes >= fbBytes);

	if (pHalInfo != NULL) {
		memset(pHalInfo, 0, sizeof(*pHalInfo));
		pHalInfo->dwSize = sizeof(*pHalInfo);

		pHalInfo->vmiData.pvPrimary = ppdev->pvVram;
		pHalInfo->vmiData.fpPrimary = 0;
		pHalInfo->vmiData.dwDisplayWidth = ppdev->cxScreen;
		pHalInfo->vmiData.dwDisplayHeight = ppdev->cyScreen;
		pHalInfo->vmiData.lDisplayPitch = ppdev->lDelta;
		pHalInfo->vmiData.dwOffscreenAlign = R128_VRAM_ALIGN;
		pHalInfo->vmiData.dwZBufferAlign = R128_VRAM_ALIGN;
		pHalInfo->vmiData.dwTextureAlign = R128_VRAM_ALIGN;

		pHalInfo->vmiData.ddpfDisplay.dwSize = sizeof(DDPIXELFORMAT);
		pHalInfo->vmiData.ddpfDisplay.dwFlags = DDPF_RGB;
		pHalInfo->vmiData.ddpfDisplay.dwRGBBitCount = ppdev->ulBitCount;
		if (ppdev->ulBitCount == 8u) {
			pHalInfo->vmiData.ddpfDisplay.dwFlags |= DDPF_PALETTEINDEXED8;
		} else {
			pHalInfo->vmiData.ddpfDisplay.dwRBitMask = ppdev->flRed;
			pHalInfo->vmiData.ddpfDisplay.dwGBitMask = ppdev->flGreen;
			pHalInfo->vmiData.ddpfDisplay.dwBBitMask = ppdev->flBlue;
		}

		pHalInfo->ddCaps.dwSize = sizeof(pHalInfo->ddCaps);
		pHalInfo->ddCaps.dwVidMemTotal = heapBytes;
		pHalInfo->ddCaps.dwVidMemFree = heapBytes;
		pHalInfo->ddCaps.dwCaps = DDCAPS_BLT | DDCAPS_BLTCOLORFILL | DDCAPS_READSCANLINE;
		if (ppdev->bAccelFull) {
			pHalInfo->ddCaps.dwCaps |= DDCAPS_COLORKEY;
			pHalInfo->ddCaps.dwCKeyCaps = DDCKEYCAPS_SRCBLT;
		}
		if (ppdev->bCce3d && ppdev->ulBitCount != 8u) {
			pHalInfo->ddCaps.dwCaps |= DDCAPS_BLTSTRETCH;
			pHalInfo->ddCaps.dwFXCaps =
				DDFXCAPS_BLTSTRETCHX | DDFXCAPS_BLTSTRETCHY |
				DDFXCAPS_BLTSHRINKX | DDFXCAPS_BLTSHRINKY;
		}

		R128SetDdRopBit(pHalInfo->ddCaps.dwRops, SRCCOPY);
		R128SetDdRopBit(pHalInfo->ddCaps.dwRops, BLACKNESS);
		R128SetDdRopBit(pHalInfo->ddCaps.dwRops, WHITENESS);

		pHalInfo->ddCaps.ddsCaps.dwCaps =
			DDSCAPS_PRIMARYSURFACE |
			DDSCAPS_OFFSCREENPLAIN |
			DDSCAPS_VIDEOMEMORY |
			DDSCAPS_LOCALVIDMEM;
		if (canFlip) {
			pHalInfo->ddCaps.ddsCaps.dwCaps |= DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_BACKBUFFER;
		}

		pHalInfo->GetDriverInfo = R128DdGetDriverInfo;
		pHalInfo->dwFlags = DDHALINFO_GETDRIVERINFOSET | 0x00000001u; // DDHALINFO_ISPRIMARYDISPLAY
		pHalInfo->ddCaps.dwCaps2 |= DDCAPS2_CANRENDERWINDOWED;
		if (ppdev->bCce3d && ppdev->ulBitCount != 8u) {
			R128D3dFillHalInfo(ppdev, pHalInfo);
		}
	}

	if (heapBytes >= 64u * 1024u) {
		*pdwNumHeaps = 1;
		if (pvmList != NULL) {
			// Evict any pre-DirectDraw local-heap DFBs before transferring offscreen VRAM to dxg.sys.
			R128EvictAllDfbsToDib(ppdev);
			ppdev->pvmList = pvmList;

			memset(pvmList, 0, sizeof(*pvmList));
			pvmList->dwFlags = VIDMEM_ISLINEAR;
			pvmList->fpStart = ppdev->ulHeapStart;
			pvmList->fpEnd = ppdev->ulDdHeapEnd - 1u;
			// ddsCaps / ddsCapsAlt in VIDEOMEMORY specify disallowed surface caps.
			pvmList->ddsCaps.dwCaps = DDSCAPS_OVERLAY;
			pvmList->ddsCapsAlt.dwCaps = DDSCAPS_OVERLAY;
		}
	}

	return TRUE;
}

BOOL APIENTRY
DrvEnableDirectDraw(
	DHPDEV               dhpdev,
	DD_CALLBACKS        *pCallBacks,
	DD_SURFACECALLBACKS *pSurfaceCallBacks,
	DD_PALETTECALLBACKS *pPaletteCallBacks
	)
{
	PR128_PDEV ppdev = (PR128_PDEV)dhpdev;

	if (ppdev == NULL || ppdev->pvVram == NULL || ppdev->pvMmio == NULL) {
		return FALSE;
	}

	R128ClearDdLocks(ppdev);
	R128ProbeVBlank(ppdev);
	ppdev->ulFlipOffset = 0;
	ppdev->bFlipPending = FALSE;

	memset(pCallBacks, 0, sizeof(*pCallBacks));
	pCallBacks->dwSize = sizeof(*pCallBacks);
	pCallBacks->MapMemory = R128DdMapMemory;
	pCallBacks->CanCreateSurface = R128DdCanCreateSurface;
	pCallBacks->CreateSurface = R128DdCreateSurface;
	pCallBacks->WaitForVerticalBlank = R128DdWaitForVerticalBlank;
	pCallBacks->GetScanLine = R128DdGetScanLine;
	pCallBacks->dwFlags =
		DDHAL_CB32_MAPMEMORY |
		DDHAL_CB32_CANCREATESURFACE |
		DDHAL_CB32_CREATESURFACE |
		DDHAL_CB32_WAITFORVERTICALBLANK |
		DDHAL_CB32_GETSCANLINE;

	memset(pSurfaceCallBacks, 0, sizeof(*pSurfaceCallBacks));
	pSurfaceCallBacks->dwSize = sizeof(*pSurfaceCallBacks);
	pSurfaceCallBacks->DestroySurface = R128DdDestroySurface;
	pSurfaceCallBacks->Flip = R128DdFlip;
	pSurfaceCallBacks->Lock = R128DdLock;
	pSurfaceCallBacks->Unlock = R128DdUnlock;
	pSurfaceCallBacks->Blt = R128DdBlt;
	pSurfaceCallBacks->SetColorKey = R128DdSetColorKey;
	pSurfaceCallBacks->GetBltStatus = R128DdGetBltStatus;
	pSurfaceCallBacks->GetFlipStatus = R128DdGetFlipStatus;
	pSurfaceCallBacks->dwFlags =
		DDHAL_SURFCB32_DESTROYSURFACE |
		DDHAL_SURFCB32_FLIP |
		DDHAL_SURFCB32_LOCK |
		DDHAL_SURFCB32_UNLOCK |
		DDHAL_SURFCB32_BLT |
		DDHAL_SURFCB32_SETCOLORKEY |
		DDHAL_SURFCB32_GETBLTSTATUS |
		DDHAL_SURFCB32_GETFLIPSTATUS;

	memset(pPaletteCallBacks, 0, sizeof(*pPaletteCallBacks));
	pPaletteCallBacks->dwSize = sizeof(*pPaletteCallBacks);
	return TRUE;
}

VOID APIENTRY
DrvDisableDirectDraw(
	DHPDEV dhpdev
	)
{
	PR128_PDEV ppdev = (PR128_PDEV)dhpdev;
	if (ppdev == NULL) {
		return;
	}
	R128DdResetDisplayOffset(ppdev);
	R128D3dDisable(ppdev);
	R128EvictAllDfbsToDib(ppdev);
	R128ClearDdLocks(ppdev);
	ppdev->pvmList = NULL;
}
