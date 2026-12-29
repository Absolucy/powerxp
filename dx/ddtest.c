// DirectDraw 7 correctness and throughput test suite for XP SP1 PowerPC (Rage 128 HAL + HEL).
#define INITGUID
#include <windows.h>
#include <ddraw.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

typedef struct _UNICODE_STRING {
	USHORT Length;
	USHORT MaximumLength;
	PWSTR  Buffer;
} UNICODE_STRING;

typedef LONG (WINAPI *PFN_NtDisplayString)(UNICODE_STRING *String);

static PFN_NtDisplayString s_pfnNtDisplayString = NULL;
static HANDLE s_logHandle = INVALID_HANDLE_VALUE;
static int s_passCount = 0;
static int s_failCount = 0;

static void
LogLine(const char *fmt, ...)
{
	char buf[512];
	WCHAR wbuf[512];
	va_list ap;
	int n, i;
	DWORD written = 0;
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

	va_start(ap, fmt);
	n = _vsnprintf(buf, sizeof(buf) - 1, fmt, ap);
	va_end(ap);
	if (n < 0 || n >= (int)sizeof(buf) - 1) {
		n = (int)sizeof(buf) - 1;
	}
	buf[n] = '\0';

	if (hOut != INVALID_HANDLE_VALUE && hOut != NULL) {
		WriteFile(hOut, buf, (DWORD)n, &written, NULL);
	}
	if (s_logHandle != INVALID_HANDLE_VALUE) {
		WriteFile(s_logHandle, buf, (DWORD)n, &written, NULL);
	}
	if (s_pfnNtDisplayString != NULL) {
		UNICODE_STRING us;
		for (i = 0; i < n && i < 510; i++) {
			wbuf[i] = (WCHAR)(unsigned char)buf[i];
		}
		wbuf[i] = 0;
		us.Length = (USHORT)(i * sizeof(WCHAR));
		us.MaximumLength = (USHORT)((i + 1) * sizeof(WCHAR));
		us.Buffer = wbuf;
		s_pfnNtDisplayString(&us);
	}
}

static void
RecordResult(const char *name, BOOL ok, const char *detail)
{
	if (ok) {
		s_passCount++;
		LogLine("[ddtest] PASS %-26s (%s)\n", name, detail ? detail : "ok");
	} else {
		s_failCount++;
		LogLine("[ddtest] FAIL %-26s (%s)\n", name, detail ? detail : "failed");
	}
}

static DWORD
PackRgb(const DDPIXELFORMAT *pf, BYTE r, BYTE g, BYTE b)
{
	if (pf->dwRGBBitCount == 32) {
		return ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b;
	}
	if (pf->dwRGBBitCount == 16) {
		if (pf->dwGBitMask == 0x07E0u) {
			return (((DWORD)(r >> 3) & 0x1Fu) << 11) |
			       (((DWORD)(g >> 2) & 0x3Fu) << 5) |
			       ((DWORD)(b >> 3) & 0x1Fu);
		}
		return (((DWORD)(r >> 3) & 0x1Fu) << 10) |
		       (((DWORD)(g >> 3) & 0x1Fu) << 5) |
		       ((DWORD)(b >> 3) & 0x1Fu);
	}
	return (DWORD)b;
}

static DWORD
ReadSurfPixel(const BYTE *base, LONG pitch, DWORD bypp, int x, int y)
{
	const BYTE *p = base + y * pitch + x * (int)bypp;
	if (bypp == 4) return (*(const DWORD *)p) & 0x00FFFFFFu;
	if (bypp == 2) return *(const WORD *)p;
	return p[0];
}

static void
WriteSurfPixel(BYTE *base, LONG pitch, DWORD bypp, int x, int y, DWORD px)
{
	BYTE *p = base + y * pitch + x * (int)bypp;
	if (bypp == 4) {
		*(DWORD *)p = px;
	} else if (bypp == 2) {
		*(WORD *)p = (WORD)px;
	} else {
		p[0] = (BYTE)px;
	}
}

static HRESULT
CreateOffscreen(
	IDirectDraw7 *dd,
	DWORD w,
	DWORD h,
	BOOL videoMem,
	IDirectDrawSurface7 **ppSurf)
{
	DDSURFACEDESC2 ddsd;
	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	ddsd.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
	ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | (videoMem ? DDSCAPS_VIDEOMEMORY : DDSCAPS_SYSTEMMEMORY);
	ddsd.dwWidth = w;
	ddsd.dwHeight = h;
	return IDirectDraw7_CreateSurface(dd, &ddsd, ppSurf, NULL);
}

static LRESULT CALLBACK
TestWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static HWND
CreateTestWindow(void)
{
	WNDCLASSA wc;
	ZeroMemory(&wc, sizeof(wc));
	wc.lpfnWndProc = TestWndProc;
	wc.hInstance = GetModuleHandleA(NULL);
	wc.lpszClassName = "DDTestWndClass";
	RegisterClassA(&wc);
	return CreateWindowExA(
		0, wc.lpszClassName, "DD7 Test", WS_POPUP,
		0, 0, 320, 240, NULL, NULL, wc.hInstance, NULL);
}

static void
TestVramLockWriteReadback(IDirectDraw7 *dd, const DDPIXELFORMAT *pf, DWORD bypp)
{
	IDirectDrawSurface7 *surf = NULL;
	DDSURFACEDESC2 ddsd;
	HRESULT hr;
	int x, y, mismatches = 0;
	char detail[160];
	RECT subRc = { 33, 19, 117, 81 };

	hr = CreateOffscreen(dd, 256, 256, TRUE, &surf);
	if (FAILED(hr)) {
		sprintf(detail, "CreateSurface VRAM failed hr=0x%08lX", (unsigned long)hr);
		RecordResult("vram_lock_write_readback", FALSE, detail);
		return;
	}

	// Full-surface WRITEONLY lock + unique even/odd X pattern (catches ^4 pair-swap or byte-swap).
	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	hr = IDirectDrawSurface7_Lock(surf, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL);
	if (FAILED(hr)) {
		sprintf(detail, "Lock(WRITEONLY) failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(surf);
		RecordResult("vram_lock_write_readback", FALSE, detail);
		return;
	}
	for (y = 0; y < 256; y++) {
		for (x = 0; x < 256; x++) {
			DWORD c = PackRgb(pf, (BYTE)((x * 3 + y) & 0xFF), (BYTE)((x ^ (y * 5)) & 0xFF), (BYTE)((x * 7 + 19) & 0xFF));
			WriteSurfPixel((BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y, c);
		}
	}
	IDirectDrawSurface7_Unlock(surf, NULL);

	// Sub-rectangle lock update.
	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	hr = IDirectDrawSurface7_Lock(surf, &subRc, &ddsd, DDLOCK_WAIT, NULL);
	if (FAILED(hr)) {
		sprintf(detail, "Lock(subRect) failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(surf);
		RecordResult("vram_lock_write_readback", FALSE, detail);
		return;
	}
	for (y = 0; y < subRc.bottom - subRc.top; y++) {
		for (x = 0; x < subRc.right - subRc.left; x++) {
			DWORD c = PackRgb(pf, 0xF0, (BYTE)(x * 2), (BYTE)(0xE0 - y));
			WriteSurfPixel((BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y, c);
		}
	}
	IDirectDrawSurface7_Unlock(surf, &subRc);

	// Full READONLY readback & exact verification.
	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	hr = IDirectDrawSurface7_Lock(surf, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_READONLY, NULL);
	if (FAILED(hr)) {
		sprintf(detail, "Lock(READONLY) failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(surf);
		RecordResult("vram_lock_write_readback", FALSE, detail);
		return;
	}
	detail[0] = '\0';
	for (y = 0; y < 256; y++) {
		for (x = 0; x < 256; x++) {
			DWORD exp;
			DWORD got = ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y);
			if (x >= subRc.left && x < subRc.right && y >= subRc.top && y < subRc.bottom) {
				exp = PackRgb(pf, 0xF0, (BYTE)((x - subRc.left) * 2), (BYTE)(0xE0 - (y - subRc.top)));
			} else {
				exp = PackRgb(pf, (BYTE)((x * 3 + y) & 0xFF), (BYTE)((x ^ (y * 5)) & 0xFF), (BYTE)((x * 7 + 19) & 0xFF));
			}
			if (got != exp) {
				if (mismatches == 0) {
					sprintf(detail, "first@(%d,%d) got=0x%06lX exp=0x%06lX",
						x, y, (unsigned long)got, (unsigned long)exp);
				}
				mismatches++;
			}
		}
	}
	IDirectDrawSurface7_Unlock(surf, NULL);
	IDirectDrawSurface7_Release(surf);

	if (mismatches == 0) {
		RecordResult("vram_lock_write_readback", TRUE, "65536 px exact + subrect exact");
	} else {
		char msg[200];
		sprintf(msg, "%d mismatches, %s", mismatches, detail);
		RecordResult("vram_lock_write_readback", FALSE, msg);
	}
}

static void
TestHwColorFillAndVramBlt(IDirectDraw7 *dd, const DDPIXELFORMAT *pf, DWORD bypp)
{
	IDirectDrawSurface7 *surfA = NULL, *surfB = NULL;
	DDBLTFX fx;
	DDSURFACEDESC2 ddsd;
	HRESULT hr;
	DWORD cBg = PackRgb(pf, 0x18, 0x30, 0x60);
	DWORD cBox = PackRgb(pf, 0xE0, 0x40, 0x20);
	DWORD cBar = PackRgb(pf, 0x20, 0xD0, 0x80);
	RECT rBox = { 20, 20, 100, 90 };
	RECT rBar = { 40, 40, 80, 70 };
	RECT rDst = { 110, 30, 190, 100 };
	RECT rOvSrc = { 110, 30, 170, 90 };
	RECT rOvDst = { 126, 42, 186, 102 }; // overlapping down-right copy
	DWORD *ref = NULL;
	int x, y, mismatches = 0;
	char detail[160];

	if (FAILED(CreateOffscreen(dd, 256, 160, TRUE, &surfA)) ||
	    FAILED(CreateOffscreen(dd, 256, 160, TRUE, &surfB))) {
		if (surfA) IDirectDrawSurface7_Release(surfA);
		if (surfB) IDirectDrawSurface7_Release(surfB);
		RecordResult("hw_colorfill_and_vram_blt", FALSE, "CreateSurface failed");
		return;
	}

	ref = (DWORD *)malloc(256 * 160 * sizeof(DWORD));
	for (y = 0; y < 160; y++) {
		for (x = 0; x < 256; x++) ref[y * 256 + x] = cBg;
	}

	ZeroMemory(&fx, sizeof(fx));
	fx.dwSize = sizeof(fx);
	fx.dwFillColor = cBg;
	hr = IDirectDrawSurface7_Blt(surfA, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
	if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_Blt(surfB, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
	fx.dwFillColor = cBox;
	if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_Blt(surfA, &rBox, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
	fx.dwFillColor = cBar;
	if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_Blt(surfA, &rBar, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);

	// VRAM->VRAM copy surfA[rBox] -> surfB[rDst], then self-overlap down-right on surfB.
	if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_Blt(surfB, &rDst, surfA, &rBox, DDBLT_WAIT, NULL);
	if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_Blt(surfB, &rOvDst, surfB, &rOvSrc, DDBLT_WAIT, NULL);

	if (FAILED(hr)) {
		sprintf(detail, "Blt failed hr=0x%08lX", (unsigned long)hr);
		free(ref);
		IDirectDrawSurface7_Release(surfA);
		IDirectDrawSurface7_Release(surfB);
		RecordResult("hw_colorfill_and_vram_blt", FALSE, detail);
		return;
	}

	// Build exact CPU reference for surfB.
	for (y = rDst.top; y < rDst.bottom; y++) {
		for (x = rDst.left; x < rDst.right; x++) {
			int sx = rBox.left + (x - rDst.left);
			int sy = rBox.top + (y - rDst.top);
			ref[y * 256 + x] = (sx >= rBar.left && sx < rBar.right && sy >= rBar.top && sy < rBar.bottom) ? cBar : cBox;
		}
	}
	for (y = (rOvDst.bottom - rOvDst.top) - 1; y >= 0; y--) {
		for (x = (rOvDst.right - rOvDst.left) - 1; x >= 0; x--) {
			ref[(rOvDst.top + y) * 256 + (rOvDst.left + x)] =
				ref[(rOvSrc.top + y) * 256 + (rOvSrc.left + x)];
		}
	}

	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	hr = IDirectDrawSurface7_Lock(surfB, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_READONLY, NULL);
	if (SUCCEEDED(hr)) {
		detail[0] = '\0';
		for (y = 0; y < 160; y++) {
			for (x = 0; x < 256; x++) {
				DWORD got = ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y);
				if (got != ref[y * 256 + x]) {
					if (mismatches == 0) {
						sprintf(detail, "first@(%d,%d) got=0x%06lX exp=0x%06lX",
							x, y, (unsigned long)got, (unsigned long)ref[y * 256 + x]);
					}
					mismatches++;
				}
			}
		}
		IDirectDrawSurface7_Unlock(surfB, NULL);
	} else {
		mismatches = -1;
		sprintf(detail, "Lock failed hr=0x%08lX", (unsigned long)hr);
	}

	free(ref);
	IDirectDrawSurface7_Release(surfA);
	IDirectDrawSurface7_Release(surfB);

	if (mismatches == 0) {
		RecordResult("hw_colorfill_and_vram_blt", TRUE, "0 mismatches incl overlap");
	} else {
		char msg[200];
		sprintf(msg, "%d mismatches, %s", mismatches, detail);
		RecordResult("hw_colorfill_and_vram_blt", FALSE, msg);
	}
}

static void
TestSrcColorKeyBlt(IDirectDraw7 *dd, const DDPIXELFORMAT *pf, DWORD bypp)
{
	IDirectDrawSurface7 *src = NULL, *dst = NULL;
	DDBLTFX fx;
	DDCOLORKEY ck;
	DDSURFACEDESC2 ddsd;
	HRESULT hr;
	DWORD cBg = PackRgb(pf, 0x10, 0x20, 0x40);
	DWORD cKey = PackRgb(pf, 0xFF, 0x00, 0xFF);
	DWORD cSpr = PackRgb(pf, 0x20, 0xFF, 0x40);
	RECT r1 = { 10, 10, 74, 74 };
	RECT r2 = { 90, 10, 154, 74 };
	int x, y, mismatches = 0;
	char detail[160];

	if (FAILED(CreateOffscreen(dd, 64, 64, TRUE, &src)) ||
	    FAILED(CreateOffscreen(dd, 164, 84, TRUE, &dst))) {
		if (src) IDirectDrawSurface7_Release(src);
		if (dst) IDirectDrawSurface7_Release(dst);
		RecordResult("hw_src_colorkey_blt", FALSE, "CreateSurface failed");
		return;
	}

	// Fill dst with cBg.
	ZeroMemory(&fx, sizeof(fx));
	fx.dwSize = sizeof(fx);
	fx.dwFillColor = cBg;
	IDirectDrawSurface7_Blt(dst, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);

	// Draw checkerboard of cKey (transparent) and cSpr (opaque) into src.
	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	IDirectDrawSurface7_Lock(src, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL);
	for (y = 0; y < 64; y++) {
		for (x = 0; x < 64; x++) {
			BOOL opaque = (((x >> 3) ^ (y >> 3)) & 1) != 0;
			WriteSurfPixel((BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y, opaque ? cSpr : cKey);
		}
	}
	IDirectDrawSurface7_Unlock(src, NULL);

	// Test 1: SetColorKey + DDBLT_KEYSRC.
	ck.dwColorSpaceLowValue = cKey;
	ck.dwColorSpaceHighValue = cKey;
	hr = IDirectDrawSurface7_SetColorKey(src, DDCKEY_SRCBLT, &ck);
	if (SUCCEEDED(hr)) {
		hr = IDirectDrawSurface7_Blt(dst, &r1, src, NULL, DDBLT_WAIT | DDBLT_KEYSRC, NULL);
	}
	// Test 2: DDBLT_KEYSRCOVERRIDE.
	if (SUCCEEDED(hr)) {
		ZeroMemory(&fx, sizeof(fx));
		fx.dwSize = sizeof(fx);
		fx.ddckSrcColorkey = ck;
		hr = IDirectDrawSurface7_Blt(dst, &r2, src, NULL, DDBLT_WAIT | DDBLT_KEYSRCOVERRIDE, &fx);
	}
	if (FAILED(hr)) {
		sprintf(detail, "Blt colorkey failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(src);
		IDirectDrawSurface7_Release(dst);
		RecordResult("hw_src_colorkey_blt", FALSE, detail);
		return;
	}

	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	IDirectDrawSurface7_Lock(dst, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_READONLY, NULL);
	detail[0] = '\0';
	for (y = 0; y < 64; y++) {
		for (x = 0; x < 64; x++) {
			BOOL opaque = (((x >> 3) ^ (y >> 3)) & 1) != 0;
			DWORD exp = opaque ? cSpr : cBg;
			DWORD g1 = ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, r1.left + x, r1.top + y);
			DWORD g2 = ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, r2.left + x, r2.top + y);
			if (g1 != exp || g2 != exp) {
				if (mismatches == 0) {
					sprintf(detail, "first@(%d,%d) g1=0x%06lX g2=0x%06lX exp=0x%06lX",
						x, y, (unsigned long)g1, (unsigned long)g2, (unsigned long)exp);
				}
				mismatches++;
			}
		}
	}
	IDirectDrawSurface7_Unlock(dst, NULL);
	IDirectDrawSurface7_Release(src);
	IDirectDrawSurface7_Release(dst);

	if (mismatches == 0) {
		RecordResult("hw_src_colorkey_blt", TRUE, "KEYSRC + KEYSRCOVERRIDE exact");
	} else {
		char msg[200];
		sprintf(msg, "%d mismatches, %s", mismatches, detail);
		RecordResult("hw_src_colorkey_blt", FALSE, msg);
	}
}

static void
TestStretchBltVram(IDirectDraw7 *dd, const DDPIXELFORMAT *pf, DWORD bypp)
{
	IDirectDrawSurface7 *src = NULL, *dst = NULL;
	DDSURFACEDESC2 ddsd;
	HRESULT hr;
	DWORD cTL = PackRgb(pf, 0xE0, 0x20, 0x20);
	DWORD cTR = PackRgb(pf, 0x20, 0xE0, 0x20);
	DWORD cBL = PackRgb(pf, 0x20, 0x20, 0xE0);
	DWORD cBR = PackRgb(pf, 0xE0, 0xE0, 0x20);
	RECT rUp = { 8, 8, 148, 118 };   // 96x96 -> 140x110
	RECT rDn = { 160, 8, 208, 56 };  // 96x96 -> 48x48
	int x, y, mismatches = 0;
	char detail[160];

	if (FAILED(CreateOffscreen(dd, 96, 96, TRUE, &src)) ||
	    FAILED(CreateOffscreen(dd, 224, 128, TRUE, &dst))) {
		if (src) IDirectDrawSurface7_Release(src);
		if (dst) IDirectDrawSurface7_Release(dst);
		RecordResult("stretch_blt_vram", FALSE, "CreateSurface failed");
		return;
	}

	// Fill 4 solid quadrants in 96x96 source.
	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	IDirectDrawSurface7_Lock(src, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL);
	for (y = 0; y < 96; y++) {
		for (x = 0; x < 96; x++) {
			DWORD c = (y < 48) ? ((x < 48) ? cTL : cTR) : ((x < 48) ? cBL : cBR);
			WriteSurfPixel((BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y, c);
		}
	}
	IDirectDrawSurface7_Unlock(src, NULL);

	hr = IDirectDrawSurface7_Blt(dst, &rUp, src, NULL, DDBLT_WAIT, NULL);
	if (SUCCEEDED(hr)) {
		hr = IDirectDrawSurface7_Blt(dst, &rDn, src, NULL, DDBLT_WAIT, NULL);
	}
	if (FAILED(hr)) {
		sprintf(detail, "Stretch Blt failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(src);
		IDirectDrawSurface7_Release(dst);
		RecordResult("stretch_blt_vram", FALSE, detail);
		return;
	}

	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	IDirectDrawSurface7_Lock(dst, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_READONLY, NULL);
	detail[0] = '\0';
	// Check interiors of all 4 quadrants on both upscale and downscale.
	{
		const struct { int x, y; DWORD exp; } pts[] = {
			{ rUp.left + 20,  rUp.top + 20, cTL },
			{ rUp.right - 20, rUp.top + 20, cTR },
			{ rUp.left + 20,  rUp.bottom - 20, cBL },
			{ rUp.right - 20, rUp.bottom - 20, cBR },
			{ rDn.left + 8,   rDn.top + 8, cTL },
			{ rDn.right - 8,  rDn.top + 8, cTR },
			{ rDn.left + 8,   rDn.bottom - 8, cBL },
			{ rDn.right - 8,  rDn.bottom - 8, cBR },
		};
		int i;
		for (i = 0; i < (int)(sizeof(pts) / sizeof(pts[0])); i++) {
			DWORD got = ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, pts[i].x, pts[i].y);
			if (got != pts[i].exp) {
				if (mismatches == 0) {
					sprintf(detail, "pt[%d](%d,%d) got=0x%06lX exp=0x%06lX",
						i, pts[i].x, pts[i].y, (unsigned long)got, (unsigned long)pts[i].exp);
				}
				mismatches++;
			}
		}
	}
	IDirectDrawSurface7_Unlock(dst, NULL);
	IDirectDrawSurface7_Release(src);
	IDirectDrawSurface7_Release(dst);

	if (mismatches == 0) {
		RecordResult("stretch_blt_vram", TRUE, "upscale 140x110 + downscale 48x48 exact");
	} else {
		RecordResult("stretch_blt_vram", FALSE, detail);
	}
}

static void
TestSysmemInteropAndClipper(IDirectDraw7 *dd, const DDPIXELFORMAT *pf, DWORD bypp)
{
	IDirectDrawSurface7 *sysA = NULL, *vram = NULL, *sysB = NULL;
	IDirectDrawClipper *clip = NULL;
	DDSURFACEDESC2 ddsd;
	DDBLTFX fx;
	HRESULT hr;
	DWORD cBg = PackRgb(pf, 0x08, 0x08, 0x08);
	DWORD cFg = PackRgb(pf, 0x40, 0xB0, 0xF0);
	int x, y, mismatches = 0;
	char detail[160];

	if (FAILED(CreateOffscreen(dd, 128, 128, FALSE, &sysA)) ||
	    FAILED(CreateOffscreen(dd, 128, 128, TRUE, &vram)) ||
	    FAILED(CreateOffscreen(dd, 128, 128, FALSE, &sysB))) {
		if (sysA) IDirectDrawSurface7_Release(sysA);
		if (vram) IDirectDrawSurface7_Release(vram);
		if (sysB) IDirectDrawSurface7_Release(sysB);
		RecordResult("sysmem_interop_clipper", FALSE, "CreateSurface failed");
		return;
	}

	// Paint gradient in sysA.
	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	IDirectDrawSurface7_Lock(sysA, NULL, &ddsd, DDLOCK_WAIT, NULL);
	for (y = 0; y < 128; y++) {
		for (x = 0; x < 128; x++) {
			WriteSurfPixel((BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y,
				PackRgb(pf, (BYTE)(x * 2), (BYTE)(y * 2), (BYTE)((x + y) & 0xFF)));
		}
	}
	IDirectDrawSurface7_Unlock(sysA, NULL);

	// Blt sysA -> vram -> sysB and compare exact.
	hr = IDirectDrawSurface7_Blt(vram, NULL, sysA, NULL, DDBLT_WAIT, NULL);
	if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_Blt(sysB, NULL, vram, NULL, DDBLT_WAIT, NULL);
	if (FAILED(hr)) {
		sprintf(detail, "sys<->vram Blt failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(sysA);
		IDirectDrawSurface7_Release(vram);
		IDirectDrawSurface7_Release(sysB);
		RecordResult("sysmem_interop_clipper", FALSE, detail);
		return;
	}

	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	IDirectDrawSurface7_Lock(sysB, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_READONLY, NULL);
	detail[0] = '\0';
	for (y = 0; y < 128; y++) {
		for (x = 0; x < 128; x++) {
			DWORD exp = PackRgb(pf, (BYTE)(x * 2), (BYTE)(y * 2), (BYTE)((x + y) & 0xFF));
			DWORD got = ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y);
			if (got != exp) {
				if (mismatches == 0) {
					sprintf(detail, "sys->vram->sys @(%d,%d) got=0x%06lX exp=0x%06lX",
						x, y, (unsigned long)got, (unsigned long)exp);
				}
				mismatches++;
			}
		}
	}
	IDirectDrawSurface7_Unlock(sysB, NULL);

	// Now test 2-rect IDirectDrawClipper on vram.
	if (mismatches == 0) {
		BYTE rgnBuf[sizeof(RGNDATAHEADER) + 2 * sizeof(RECT)];
		RGNDATA *rd = (RGNDATA *)rgnBuf;
		RECT *rects = (RECT *)rd->Buffer;
		RECT full = { 0, 0, 128, 128 };

		ZeroMemory(&fx, sizeof(fx));
		fx.dwSize = sizeof(fx);
		fx.dwFillColor = cBg;
		IDirectDrawSurface7_Blt(vram, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);

		hr = IDirectDraw7_CreateClipper(dd, 0, &clip, NULL);
		if (SUCCEEDED(hr)) {
			rd->rdh.dwSize = sizeof(RGNDATAHEADER);
			rd->rdh.iType = RDH_RECTANGLES;
			rd->rdh.nCount = 2;
			rd->rdh.nRgnSize = 2 * sizeof(RECT);
			rd->rdh.rcBound.left = 10; rd->rdh.rcBound.top = 10;
			rd->rdh.rcBound.right = 110; rd->rdh.rcBound.bottom = 110;
			rects[0].left = 10; rects[0].top = 10; rects[0].right = 50; rects[0].bottom = 50;
			rects[1].left = 70; rects[1].top = 70; rects[1].right = 110; rects[1].bottom = 110;
			hr = IDirectDrawClipper_SetClipList(clip, rd, 0);
			if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_SetClipper(vram, clip);
			fx.dwFillColor = cFg;
			if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_Blt(vram, &full, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
		}
		if (FAILED(hr)) {
			mismatches = -1;
			sprintf(detail, "Clipper failed hr=0x%08lX", (unsigned long)hr);
		} else {
			ZeroMemory(&ddsd, sizeof(ddsd));
			ddsd.dwSize = sizeof(ddsd);
			IDirectDrawSurface7_Lock(vram, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_READONLY, NULL);
			for (y = 0; y < 128; y++) {
				for (x = 0; x < 128; x++) {
					BOOL inside = (x >= 10 && x < 50 && y >= 10 && y < 50) ||
					              (x >= 70 && x < 110 && y >= 70 && y < 110);
					DWORD exp = inside ? cFg : cBg;
					DWORD got = ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y);
					if (got != exp) {
						if (mismatches == 0) {
							sprintf(detail, "clip @(%d,%d) got=0x%06lX exp=0x%06lX",
								x, y, (unsigned long)got, (unsigned long)exp);
						}
						mismatches++;
					}
				}
			}
			IDirectDrawSurface7_Unlock(vram, NULL);
		}
	}

	if (clip) IDirectDrawClipper_Release(clip);
	IDirectDrawSurface7_Release(sysA);
	IDirectDrawSurface7_Release(vram);
	IDirectDrawSurface7_Release(sysB);

	if (mismatches == 0) {
		RecordResult("sysmem_interop_clipper", TRUE, "sys<->vram + 2-rect clipper exact");
	} else {
		RecordResult("sysmem_interop_clipper", FALSE, detail);
	}
}

static void
TestGdiGetDcInterop(IDirectDraw7 *dd, const DDPIXELFORMAT *pf, DWORD bypp)
{
	IDirectDrawSurface7 *surf = NULL;
	HDC hdc = NULL;
	DDSURFACEDESC2 ddsd;
	HRESULT hr;
	DWORD cRed = PackRgb(pf, 0xC0, 0x20, 0x20);
	DWORD cWhite = PackRgb(pf, 0xFF, 0xFF, 0xFF);
	int x, y, textPixels = 0;
	BOOL ok = TRUE;
	char detail[160];

	if (FAILED(CreateOffscreen(dd, 160, 64, TRUE, &surf))) {
		RecordResult("gdi_getdc_interop", FALSE, "CreateSurface failed");
		return;
	}

	hr = IDirectDrawSurface7_GetDC(surf, &hdc);
	if (FAILED(hr) || hdc == NULL) {
		sprintf(detail, "GetDC failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(surf);
		RecordResult("gdi_getdc_interop", FALSE, detail);
		return;
	}
	{
		RECT r = { 0, 0, 160, 64 };
		HBRUSH hbr = CreateSolidBrush(RGB(0xC0, 0x20, 0x20));
		FillRect(hdc, &r, hbr);
		DeleteObject(hbr);
		SetBkMode(hdc, TRANSPARENT);
		SetTextColor(hdc, RGB(0xFF, 0xFF, 0xFF));
		TextOutA(hdc, 12, 20, "DD7+GDI OK", 10);
	}
	hr = IDirectDrawSurface7_ReleaseDC(surf, hdc);
	if (FAILED(hr)) {
		sprintf(detail, "ReleaseDC failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(surf);
		RecordResult("gdi_getdc_interop", FALSE, detail);
		return;
	}

	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	hr = IDirectDrawSurface7_Lock(surf, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_READONLY, NULL);
	if (FAILED(hr)) {
		sprintf(detail, "Lock after ReleaseDC failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(surf);
		RecordResult("gdi_getdc_interop", FALSE, detail);
		return;
	}
	if (ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, 2, 2) != cRed) {
		ok = FALSE;
		sprintf(detail, "bg pixel got=0x%06lX exp=0x%06lX",
			(unsigned long)ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, 2, 2),
			(unsigned long)cRed);
	}
	for (y = 16; y < 48; y++) {
		for (x = 8; x < 152; x++) {
			if (ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, x, y) == cWhite) {
				textPixels++;
			}
		}
	}
	IDirectDrawSurface7_Unlock(surf, NULL);
	IDirectDrawSurface7_Release(surf);

	if (ok && textPixels > 30) {
		sprintf(detail, "bg exact, %d white glyph px", textPixels);
		RecordResult("gdi_getdc_interop", TRUE, detail);
	} else {
		if (ok) sprintf(detail, "too few glyph pixels (%d)", textPixels);
		RecordResult("gdi_getdc_interop", FALSE, detail);
	}
}

static void
TestPrimaryFlipAndBench(IDirectDraw7 *dd, HWND hwnd, const DDPIXELFORMAT *pf, DWORD bypp)
{
	DDSURFACEDESC2 ddsd;
	DDSCAPS2 caps;
	IDirectDrawSurface7 *primary = NULL, *back = NULL;
	DDBLTFX fx;
	HRESULT hr;
	DWORD cFrame0 = PackRgb(pf, 0x10, 0x60, 0xC0);
	DWORD cFrame1 = PackRgb(pf, 0xA0, 0x20, 0x40);
	DWORD scanLine = 0;
	DWORD got0 = 0, got1 = 0;
	char detail[160];

	hr = IDirectDraw7_SetCooperativeLevel(dd, hwnd, DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN);
	if (FAILED(hr)) {
		sprintf(detail, "SetCooperativeLevel(EXCLUSIVE) failed hr=0x%08lX", (unsigned long)hr);
		RecordResult("primary_and_page_flip", FALSE, detail);
		return;
	}

	ZeroMemory(&ddsd, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	ddsd.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
	ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;
	ddsd.dwBackBufferCount = 1;
	hr = IDirectDraw7_CreateSurface(dd, &ddsd, &primary, NULL);
	if (FAILED(hr)) {
		sprintf(detail, "CreateSurface(FLIP) failed hr=0x%08lX", (unsigned long)hr);
		IDirectDraw7_SetCooperativeLevel(dd, hwnd, DDSCL_NORMAL);
		RecordResult("primary_and_page_flip", FALSE, detail);
		return;
	}

	ZeroMemory(&caps, sizeof(caps));
	caps.dwCaps = DDSCAPS_BACKBUFFER;
	hr = IDirectDrawSurface7_GetAttachedSurface(primary, &caps, &back);
	if (FAILED(hr) || back == NULL) {
		sprintf(detail, "GetAttachedSurface failed hr=0x%08lX", (unsigned long)hr);
		IDirectDrawSurface7_Release(primary);
		IDirectDraw7_SetCooperativeLevel(dd, hwnd, DDSCL_NORMAL);
		RecordResult("primary_and_page_flip", FALSE, detail);
		return;
	}

	// Render frame 0 to backbuffer, flip, verify primary now holds cFrame0.
	ZeroMemory(&fx, sizeof(fx));
	fx.dwSize = sizeof(fx);
	fx.dwFillColor = cFrame0;
	hr = IDirectDrawSurface7_Blt(back, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
	if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_Flip(primary, NULL, DDFLIP_WAIT);
	if (SUCCEEDED(hr)) {
		ZeroMemory(&ddsd, sizeof(ddsd));
		ddsd.dwSize = sizeof(ddsd);
		hr = IDirectDrawSurface7_Lock(primary, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_READONLY, NULL);
		if (SUCCEEDED(hr)) {
			got0 = ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, 64, 64);
			IDirectDrawSurface7_Unlock(primary, NULL);
		}
	}

	// Render frame 1 to backbuffer, flip again, verify primary now holds cFrame1.
	if (SUCCEEDED(hr)) {
		fx.dwFillColor = cFrame1;
		hr = IDirectDrawSurface7_Blt(back, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
		if (SUCCEEDED(hr)) hr = IDirectDrawSurface7_Flip(primary, NULL, DDFLIP_WAIT);
		if (SUCCEEDED(hr)) {
			ZeroMemory(&ddsd, sizeof(ddsd));
			ddsd.dwSize = sizeof(ddsd);
			hr = IDirectDrawSurface7_Lock(primary, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_READONLY, NULL);
			if (SUCCEEDED(hr)) {
				got1 = ReadSurfPixel((const BYTE *)ddsd.lpSurface, ddsd.lPitch, bypp, 64, 64);
				IDirectDrawSurface7_Unlock(primary, NULL);
			}
		}
	}

	IDirectDraw7_WaitForVerticalBlank(dd, DDWAITVB_BLOCKBEGIN, NULL);
	IDirectDraw7_GetScanLine(dd, &scanLine);

	if (SUCCEEDED(hr) && got0 == cFrame0 && got1 == cFrame1) {
		sprintf(detail, "2 hw flips exact, scanline=%lu", (unsigned long)scanLine);
		RecordResult("primary_and_page_flip", TRUE, detail);
	} else {
		sprintf(detail, "hr=0x%08lX f0=0x%06lX(exp 0x%06lX) f1=0x%06lX(exp 0x%06lX)",
			(unsigned long)hr, (unsigned long)got0, (unsigned long)cFrame0,
			(unsigned long)got1, (unsigned long)cFrame1);
		RecordResult("primary_and_page_flip", FALSE, detail);
	}

	// Benchmark 60 hardware flips (NOVSYNC for raw flip overhead, plus colorfill+flip).
	if (SUCCEEDED(hr)) {
		DWORD t0 = GetTickCount();
		int i;
		for (i = 0; i < 60; i++) {
			fx.dwFillColor = (i & 1) ? cFrame0 : cFrame1;
			IDirectDrawSurface7_Blt(back, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
			IDirectDrawSurface7_Flip(primary, NULL, DDFLIP_WAIT | DDFLIP_NOVSYNC);
		}
		{
			DWORD dt = GetTickCount() - t0;
			LogLine("[ddtest] BENCH full_fill+flip 60x: %lu ms\n", (unsigned long)dt);
		}
	}

	IDirectDrawSurface7_Release(back);
	IDirectDrawSurface7_Release(primary);
	IDirectDraw7_FlipToGDISurface(dd);
	IDirectDraw7_SetCooperativeLevel(dd, hwnd, DDSCL_NORMAL);
}

static void
RunBenchmarks(IDirectDraw7 *dd, const DDPIXELFORMAT *pf, DWORD bypp)
{
	IDirectDrawSurface7 *surfA = NULL, *surfB = NULL;
	DDBLTFX fx;
	DDSURFACEDESC2 ddsd;
	DWORD t0, dt;
	int i;

	if (FAILED(CreateOffscreen(dd, 512, 384, TRUE, &surfA)) ||
	    FAILED(CreateOffscreen(dd, 512, 384, TRUE, &surfB))) {
		if (surfA) IDirectDrawSurface7_Release(surfA);
		if (surfB) IDirectDrawSurface7_Release(surfB);
		return;
	}

	ZeroMemory(&fx, sizeof(fx));
	fx.dwSize = sizeof(fx);

	t0 = GetTickCount();
	for (i = 0; i < 200; i++) {
		fx.dwFillColor = PackRgb(pf, (BYTE)i, (BYTE)(i * 3), 0x80);
		IDirectDrawSurface7_Blt(surfA, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
	}
	IDirectDrawSurface7_GetBltStatus(surfA, DDGBS_ISBLTDONE);
	dt = GetTickCount() - t0;
	LogLine("[ddtest] BENCH hw_colorfill 200x(512x384): %lu ms\n", (unsigned long)dt);

	t0 = GetTickCount();
	for (i = 0; i < 200; i++) {
		IDirectDrawSurface7_Blt(surfB, NULL, surfA, NULL, DDBLT_WAIT, NULL);
	}
	IDirectDrawSurface7_GetBltStatus(surfB, DDGBS_ISBLTDONE);
	dt = GetTickCount() - t0;
	LogLine("[ddtest] BENCH hw_vram_blt  200x(512x384): %lu ms\n", (unsigned long)dt);

	t0 = GetTickCount();
	for (i = 0; i < 50; i++) {
		ZeroMemory(&ddsd, sizeof(ddsd));
		ddsd.dwSize = sizeof(ddsd);
		if (SUCCEEDED(IDirectDrawSurface7_Lock(surfA, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL))) {
			memset(ddsd.lpSurface, i & 0xFF, (size_t)ddsd.lPitch * 384u);
			IDirectDrawSurface7_Unlock(surfA, NULL);
		}
	}
	dt = GetTickCount() - t0;
	LogLine("[ddtest] BENCH vram_lock_wr  50x(512x384x%luB): %lu ms\n", (unsigned long)bypp, (unsigned long)dt);

	IDirectDrawSurface7_Release(surfA);
	IDirectDrawSurface7_Release(surfB);
}

int
main(void)
{
	HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
	IDirectDraw7 *dd = NULL;
	DDCAPS halCaps, helCaps;
	DDSURFACEDESC2 dispMode;
	DDSCAPS2 vidCaps;
	DWORD vidTotal = 0, vidFree = 0;
	HWND hwnd;
	HRESULT hr;
	DWORD bypp;
	char detail[200];

	if (hNtdll != NULL) {
		s_pfnNtDisplayString = (PFN_NtDisplayString)GetProcAddress(hNtdll, "NtDisplayString");
	}
	s_logHandle = CreateFileA("C:\\ddtest.log", GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	LogLine("[ddtest] starting DirectDraw 7 HAL/HEL verification suite\n");

	hr = DirectDrawCreateEx(NULL, (LPVOID *)&dd, &IID_IDirectDraw7, NULL);
	if (FAILED(hr) || dd == NULL) {
		sprintf(detail, "DirectDrawCreateEx failed hr=0x%08lX", (unsigned long)hr);
		RecordResult("dd_init_and_caps", FALSE, detail);
		if (s_logHandle != INVALID_HANDLE_VALUE) CloseHandle(s_logHandle);
		return 1;
	}

	hwnd = CreateTestWindow();
	hr = IDirectDraw7_SetCooperativeLevel(dd, hwnd, DDSCL_NORMAL);
	if (FAILED(hr)) {
		sprintf(detail, "SetCooperativeLevel(NORMAL) failed hr=0x%08lX", (unsigned long)hr);
		RecordResult("dd_init_and_caps", FALSE, detail);
		DestroyWindow(hwnd);
		IDirectDraw7_Release(dd);
		if (s_logHandle != INVALID_HANDLE_VALUE) CloseHandle(s_logHandle);
		return 1;
	}

	ZeroMemory(&halCaps, sizeof(halCaps));
	halCaps.dwSize = sizeof(halCaps);
	ZeroMemory(&helCaps, sizeof(helCaps));
	helCaps.dwSize = sizeof(helCaps);
	IDirectDraw7_GetCaps(dd, &halCaps, &helCaps);

	ZeroMemory(&dispMode, sizeof(dispMode));
	dispMode.dwSize = sizeof(dispMode);
	IDirectDraw7_GetDisplayMode(dd, &dispMode);

	ZeroMemory(&vidCaps, sizeof(vidCaps));
	vidCaps.dwCaps = DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;
	IDirectDraw7_GetAvailableVidMem(dd, &vidCaps, &vidTotal, &vidFree);

	LogLine("[ddtest] mode=%lux%lux%lu HAL caps=0x%08lX ckey=0x%08lX fx=0x%08lX dds=0x%08lX vidmem=%lu/%lu KB\n",
		(unsigned long)dispMode.dwWidth,
		(unsigned long)dispMode.dwHeight,
		(unsigned long)dispMode.ddpfPixelFormat.dwRGBBitCount,
		(unsigned long)halCaps.dwCaps,
		(unsigned long)halCaps.dwCKeyCaps,
		(unsigned long)halCaps.dwFXCaps,
		(unsigned long)halCaps.ddsCaps.dwCaps,
		(unsigned long)(vidFree / 1024u),
		(unsigned long)(vidTotal / 1024u));

	{
		BOOL halActive = (halCaps.dwCaps & (DDCAPS_BLT | DDCAPS_BLTCOLORFILL)) == (DDCAPS_BLT | DDCAPS_BLTCOLORFILL) &&
		                 vidTotal > 0;
		sprintf(detail, "HAL=%s vidmem=%luKB", halActive ? "ACTIVE" : "NONE", (unsigned long)(vidTotal / 1024u));
		RecordResult("dd_init_and_caps", halActive, detail);
	}

	bypp = (dispMode.ddpfPixelFormat.dwRGBBitCount + 7u) / 8u;
	if (bypp == 0) bypp = 4;

	TestVramLockWriteReadback(dd, &dispMode.ddpfPixelFormat, bypp);
	TestHwColorFillAndVramBlt(dd, &dispMode.ddpfPixelFormat, bypp);
	TestSrcColorKeyBlt(dd, &dispMode.ddpfPixelFormat, bypp);
	TestStretchBltVram(dd, &dispMode.ddpfPixelFormat, bypp);
	TestSysmemInteropAndClipper(dd, &dispMode.ddpfPixelFormat, bypp);
	TestGdiGetDcInterop(dd, &dispMode.ddpfPixelFormat, bypp);
	TestPrimaryFlipAndBench(dd, hwnd, &dispMode.ddpfPixelFormat, bypp);
	RunBenchmarks(dd, &dispMode.ddpfPixelFormat, bypp);

	LogLine("[ddtest] SUMMARY: %d/%d correctness tests passed\n",
		s_passCount, s_passCount + s_failCount);

	DestroyWindow(hwnd);
	IDirectDraw7_Release(dd);
	if (s_logHandle != INVALID_HANDLE_VALUE) {
		CloseHandle(s_logHandle);
	}
	return (s_failCount == 0) ? 0 : 1;
}
