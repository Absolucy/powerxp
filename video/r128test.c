// Pixel-exact GDI 2D acceleration correctness and throughput test for r128disp.dll.
// Compares VRAM primary + offscreen DFB rendering against a pure software 32bpp DIB reference.
#include <windows.h>
#include <string.h>

typedef struct _R128_UNICODE_STRING {
	USHORT Length;
	USHORT MaximumLength;
	PWSTR  Buffer;
} R128_UNICODE_STRING;

extern LONG NTAPI NtDisplayString(R128_UNICODE_STRING *String);

#define TEST_W 320
#define TEST_H 240

static HANDLE s_hLogFile = INVALID_HANDLE_VALUE;

static void LogLine(const char *fmt, ...) {
	char buf[512];
	WCHAR wbuf[512];
	R128_UNICODE_STRING u;
	va_list ap;
	DWORD len, i, written = 0;
	HANDLE hOut;

	va_start(ap, fmt);
	wvsprintfA(buf, fmt, ap);
	va_end(ap);
	strcat(buf, "\r\n");
	len = (DWORD)strlen(buf);

	// Emit to serial/boot display via NtDisplayString so headless QEMU captures it.
	for (i = 0; i < len && i < 510; i++) {
		wbuf[i] = (WCHAR)(UCHAR)buf[i];
	}
	wbuf[i] = L'\0';
	u.Buffer = wbuf;
	u.Length = (USHORT)(i * sizeof(WCHAR));
	u.MaximumLength = (USHORT)((i + 1) * sizeof(WCHAR));
	NtDisplayString(&u);

	OutputDebugStringA(buf);
	hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut != NULL && hOut != INVALID_HANDLE_VALUE) {
		WriteFile(hOut, buf, len, &written, NULL);
	}
	if (s_hLogFile != INVALID_HANDLE_VALUE) {
		WriteFile(s_hLogFile, buf, len, &written, NULL);
	}
}

typedef struct _DIB32 {
	HDC hdc;
	HBITMAP hbm;
	HBITMAP hbmOld;
	DWORD *bits;
	int w, h;
} DIB32;

static BOOL CreateDib32(DIB32 *d, int w, int h) {
	BITMAPINFO bi;
	memset(d, 0, sizeof(*d));
	memset(&bi, 0, sizeof(bi));
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = w;
	bi.bmiHeader.biHeight = -h; // top-down
	bi.bmiHeader.biPlanes = 1;
	bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;
	d->hdc = CreateCompatibleDC(NULL);
	if (!d->hdc) return FALSE;
	d->hbm = CreateDIBSection(d->hdc, &bi, DIB_RGB_COLORS, (void **)&d->bits, NULL, 0);
	if (!d->hbm) {
		DeleteDC(d->hdc);
		return FALSE;
	}
	d->hbmOld = (HBITMAP)SelectObject(d->hdc, d->hbm);
	d->w = w;
	d->h = h;
	return TRUE;
}

static void DestroyDib32(DIB32 *d) {
	if (d->hdc) {
		if (d->hbmOld) SelectObject(d->hdc, d->hbmOld);
		if (d->hbm) DeleteObject(d->hbm);
		DeleteDC(d->hdc);
	}
	memset(d, 0, sizeof(*d));
}

static int CompareSurfaces(
	const char *name,
	HDC hdcHw,
	DIB32 *refDib,
	DIB32 *readbackDib,
	int tol
) {
	int x, y, mismatches = 0;
	int firstX = -1, firstY = -1;
	DWORD firstHw = 0, firstRef = 0;

	BitBlt(readbackDib->hdc, 0, 0, TEST_W, TEST_H, hdcHw, 0, 0, SRCCOPY);
	GdiFlush();

	for (y = 0; y < TEST_H; y++) {
		const DWORD *rowHw = readbackDib->bits + y * TEST_W;
		const DWORD *rowRef = refDib->bits + y * TEST_W;
		for (x = 0; x < TEST_W; x++) {
			DWORD a = rowHw[x] & 0x00FFFFFFu;
			DWORD b = rowRef[x] & 0x00FFFFFFu;
			if (a != b) {
				int dr = (int)((a >> 16) & 0xFF) - (int)((b >> 16) & 0xFF);
				int dg = (int)((a >> 8) & 0xFF) - (int)((b >> 8) & 0xFF);
				int db = (int)(a & 0xFF) - (int)(b & 0xFF);
				if (dr < 0) dr = -dr;
				if (dg < 0) dg = -dg;
				if (db < 0) db = -db;
				if (dr > tol || dg > tol || db > tol) {
					if (mismatches == 0) {
						firstX = x; firstY = y;
						firstHw = a; firstRef = b;
					}
					mismatches++;
				}
			}
		}
	}
	if (mismatches == 0) {
		LogLine("[r128test] PASS %-26s (0 mismatches, tol=%d)", name, tol);
		return 1;
	}
	LogLine("[r128test] FAIL %-26s (%d mismatches, first@(%d,%d) hw=%06lx ref=%06lx)",
		name, mismatches, firstX, firstY, (unsigned long)firstHw, (unsigned long)firstRef);
	return 0;
}

static void ClearBoth(HDC hdcHw, HDC hdcRef, COLORREF clr) {
	HBRUSH br = CreateSolidBrush(clr);
	RECT rc = { 0, 0, TEST_W, TEST_H };
	FillRect(hdcHw, &rc, br);
	FillRect(hdcRef, &rc, br);
	DeleteObject(br);
}

static void DrawTestPattern(HDC hdc, int w, int h) {
	int i;
	RECT rc = { 0, 0, w, h };
	HBRUSH bg = CreateSolidBrush(RGB(24, 48, 96));
	FillRect(hdc, &rc, bg);
	DeleteObject(bg);
	for (i = 0; i < 6; i++) {
		RECT r = { 8 + i * 20, 8 + i * 12, 48 + i * 20, 44 + i * 12 };
		HBRUSH b = CreateSolidBrush(RGB(40 + i * 35, 220 - i * 30, 60 + i * 25));
		FillRect(hdc, &r, b);
		DeleteObject(b);
	}
}

static LRESULT CALLBACK TestWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	return DefWindowProcA(hwnd, msg, wp, lp);
}

static int RunTests(void) {
	WNDCLASSA wc;
	HWND hwnd;
	HDC hdcWin;
	DIB32 refDib, readDib, srcDib, alphaDib;
	int passed = 0, total = 0;
	MSG msg;
	DWORD t0, t1;

	s_hLogFile = CreateFileA("C:\\r128test.log", GENERIC_WRITE, FILE_SHARE_READ,
		NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	memset(&wc, 0, sizeof(wc));
	wc.lpfnWndProc = TestWndProc;
	wc.hInstance = GetModuleHandleA(NULL);
	wc.lpszClassName = "R128TestWnd";
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	RegisterClassA(&wc);

	hwnd = CreateWindowExA(
		WS_EX_TOPMOST, "R128TestWnd", "r128 2D test",
		WS_POPUP | WS_VISIBLE,
		32, 32, TEST_W, TEST_H,
		NULL, NULL, wc.hInstance, NULL);
	if (!hwnd) {
		LogLine("[r128test] FATAL CreateWindowExA failed");
		return 1;
	}
	ShowWindow(hwnd, SW_SHOW);
	UpdateWindow(hwnd);
	while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessageA(&msg);
	}

	hdcWin = GetDC(hwnd);
	if (!CreateDib32(&refDib, TEST_W, TEST_H) ||
	    !CreateDib32(&readDib, TEST_W, TEST_H) ||
	    !CreateDib32(&srcDib, 96, 96) ||
	    !CreateDib32(&alphaDib, 96, 96)) {
		LogLine("[r128test] FATAL CreateDib32 failed");
		return 1;
	}

	// Prepare source DIBs (opaque RGB + premultiplied BGRA).
	{
		int x, y;
		for (y = 0; y < 96; y++) {
			for (x = 0; x < 96; x++) {
				BYTE r = (BYTE)(x * 255 / 95);
				BYTE g = (BYTE)(y * 255 / 95);
				BYTE b = (BYTE)((x ^ y) * 2);
				BYTE a = (BYTE)(x * 255 / 95);
				if ((x / 12 + y / 12) % 3 == 0) {
					srcDib.bits[y * 96 + x] = 0x00FF00FFu; // magenta colorkey
				} else {
					srcDib.bits[y * 96 + x] = ((DWORD)r << 16) | ((DWORD)g << 8) | b;
				}
				// Premultiplied BGRA for AC_SRC_ALPHA.
				alphaDib.bits[y * 96 + x] =
					((DWORD)a << 24) |
					(((DWORD)(r * a / 255)) << 16) |
					(((DWORD)(g * a / 255)) << 8) |
					((DWORD)(b * a / 255));
			}
		}
	}

	LogLine("[r128test] starting 2D correctness & throughput suite (%dx%d)", TEST_W, TEST_H);

	// 1. Solid fills + BLACKNESS + WHITENESS.
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(0x12, 0x34, 0x56));
	{
		HBRUSH b1 = CreateSolidBrush(RGB(0xE0, 0x40, 0x20));
		RECT r1 = { 10, 10, 120, 90 };
		FillRect(hdcWin, &r1, b1); FillRect(refDib.hdc, &r1, b1);
		DeleteObject(b1);
		PatBlt(hdcWin, 130, 10, 80, 60, BLACKNESS);
		PatBlt(refDib.hdc, 130, 10, 80, 60, BLACKNESS);
		PatBlt(hdcWin, 220, 10, 80, 60, WHITENESS);
		PatBlt(refDib.hdc, 220, 10, 80, 60, WHITENESS);
	}
	passed += CompareSurfaces("solid_fills", hdcWin, &refDib, &readDib, 0);

	// 2. Non-trivial ROPs (PATINVERT, DSTINVERT).
	total++;
	{
		HBRUSH bx = CreateSolidBrush(RGB(0xAA, 0x55, 0xF0));
		HBRUSH oldHw = (HBRUSH)SelectObject(hdcWin, bx);
		HBRUSH oldRef = (HBRUSH)SelectObject(refDib.hdc, bx);
		PatBlt(hdcWin, 30, 20, 140, 100, PATINVERT);
		PatBlt(refDib.hdc, 30, 20, 140, 100, PATINVERT);
		PatBlt(hdcWin, 80, 60, 120, 90, DSTINVERT);
		PatBlt(refDib.hdc, 80, 60, 120, 90, DSTINVERT);
		SelectObject(hdcWin, oldHw);
		SelectObject(refDib.hdc, oldRef);
		DeleteObject(bx);
	}
	passed += CompareSurfaces("rops_xor_invert", hdcWin, &refDib, &readDib, 0);

	// 3. 8x8 mono pattern brush with brush origin.
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(32, 32, 32));
	{
		static const WORD bits8[8] = { 0xAA, 0x55, 0xCC, 0x33, 0xF0, 0x0F, 0x81, 0x7E };
		HBITMAP hpat = CreateBitmap(8, 8, 1, 1, bits8);
		HBRUSH bpat = CreatePatternBrush(hpat);
		RECT rp = { 15, 25, 285, 205 };
		SetTextColor(hdcWin, RGB(255, 220, 40)); SetBkColor(hdcWin, RGB(20, 40, 160));
		SetTextColor(refDib.hdc, RGB(255, 220, 40)); SetBkColor(refDib.hdc, RGB(20, 40, 160));
		SetBrushOrgEx(hdcWin, 3, 5, NULL);
		SetBrushOrgEx(refDib.hdc, 3, 5, NULL);
		FillRect(hdcWin, &rp, bpat);
		FillRect(refDib.hdc, &rp, bpat);
		DeleteObject(bpat);
		DeleteObject(hpat);
	}
	passed += CompareSurfaces("mono_pattern_brush", hdcWin, &refDib, &readDib, 0);

	// 4. Overlapping screen-to-screen copies in all 4 directions.
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(10, 20, 30));
	BitBlt(hdcWin, 60, 50, 96, 96, srcDib.hdc, 0, 0, SRCCOPY);
	BitBlt(refDib.hdc, 60, 50, 96, 96, srcDib.hdc, 0, 0, SRCCOPY);
	BitBlt(hdcWin, 73, 61, 96, 96, hdcWin, 60, 50, SRCCOPY);
	BitBlt(refDib.hdc, 73, 61, 96, 96, refDib.hdc, 60, 50, SRCCOPY);
	BitBlt(hdcWin, 64, 54, 96, 96, hdcWin, 73, 61, SRCCOPY);
	BitBlt(refDib.hdc, 64, 54, 96, 96, refDib.hdc, 73, 61, SRCCOPY);
	BitBlt(hdcWin, 80, 42, 96, 96, hdcWin, 64, 54, SRCCOPY);
	BitBlt(refDib.hdc, 80, 42, 96, 96, refDib.hdc, 64, 54, SRCCOPY);
	BitBlt(hdcWin, 55, 68, 96, 96, hdcWin, 80, 42, SRCCOPY);
	BitBlt(refDib.hdc, 55, 68, 96, 96, refDib.hdc, 80, 42, SRCCOPY);
	passed += CompareSurfaces("overlap_blit_4dirs", hdcWin, &refDib, &readDib, 0);

	// 5. Offscreen VRAM Device Bitmap (DFB) create, draw, DFB<->Screen, DFB<->DFB, delete/reuse.
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(16, 16, 24));
	{
		HDC dcDfb1 = CreateCompatibleDC(hdcWin);
		HDC dcDfb2 = CreateCompatibleDC(hdcWin);
		HBITMAP bmDfb1 = CreateCompatibleBitmap(hdcWin, 160, 120);
		HBITMAP bmDfb2 = CreateCompatibleBitmap(hdcWin, 160, 120);
		HBITMAP old1 = (HBITMAP)SelectObject(dcDfb1, bmDfb1);
		HBITMAP old2 = (HBITMAP)SelectObject(dcDfb2, bmDfb2);

		DIB32 refDfb1, refDfb2;
		CreateDib32(&refDfb1, 160, 120);
		CreateDib32(&refDfb2, 160, 120);

		DrawTestPattern(dcDfb1, 160, 120);
		DrawTestPattern(refDfb1.hdc, 160, 120);

		// RAM -> DFB upload
		BitBlt(dcDfb1, 40, 10, 96, 96, srcDib.hdc, 0, 0, SRCCOPY);
		BitBlt(refDfb1.hdc, 40, 10, 96, 96, srcDib.hdc, 0, 0, SRCCOPY);

		// DFB1 -> DFB2 VRAM blit
		BitBlt(dcDfb2, 0, 0, 160, 120, dcDfb1, 0, 0, SRCCOPY);
		BitBlt(refDfb2.hdc, 0, 0, 160, 120, refDfb1.hdc, 0, 0, SRCCOPY);

		// DFB2 -> Screen VRAM blit
		BitBlt(hdcWin, 20, 20, 160, 120, dcDfb2, 0, 0, SRCCOPY);
		BitBlt(refDib.hdc, 20, 20, 160, 120, refDfb2.hdc, 0, 0, SRCCOPY);

		// Screen -> DFB1 -> Screen roundtrip
		BitBlt(dcDfb1, 0, 0, 120, 90, hdcWin, 40, 35, SRCCOPY);
		BitBlt(refDfb1.hdc, 0, 0, 120, 90, refDib.hdc, 40, 35, SRCCOPY);
		BitBlt(hdcWin, 185, 110, 120, 90, dcDfb1, 0, 0, SRCCOPY);
		BitBlt(refDib.hdc, 185, 110, 120, 90, refDfb1.hdc, 0, 0, SRCCOPY);

		SelectObject(dcDfb1, old1);
		SelectObject(dcDfb2, old2);
		DeleteObject(bmDfb1);
		DeleteObject(bmDfb2);
		DeleteDC(dcDfb1);
		DeleteDC(dcDfb2);
		DestroyDib32(&refDfb1);
		DestroyDib32(&refDfb2);
	}
	passed += CompareSurfaces("offscreen_dfb_chain", hdcWin, &refDib, &readDib, 0);

	// 6. Complex multi-rect CLIPOBJ (RGN_XOR frame + inner hole).
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(0x20, 0x60, 0xA0));
	{
		HRGN r1 = CreateRectRgn(20, 20, 300, 220);
		HRGN r2 = CreateRectRgn(90, 60, 230, 180);
		HRGN r3 = CreateRectRgn(130, 95, 190, 145);
		HBRUSH br = CreateSolidBrush(RGB(240, 180, 30));
		RECT full = { 0, 0, TEST_W, TEST_H };
		CombineRgn(r1, r1, r2, RGN_XOR);
		CombineRgn(r1, r1, r3, RGN_OR);

		SelectClipRgn(hdcWin, r1);
		SelectClipRgn(refDib.hdc, r1);
		FillRect(hdcWin, &full, br);
		FillRect(refDib.hdc, &full, br);
		BitBlt(hdcWin, 50, 40, 96, 96, srcDib.hdc, 0, 0, SRCCOPY);
		BitBlt(refDib.hdc, 50, 40, 96, 96, srcDib.hdc, 0, 0, SRCCOPY);
		BitBlt(hdcWin, 160, 50, 96, 96, hdcWin, 50, 40, SRCCOPY);
		BitBlt(refDib.hdc, 160, 50, 96, 96, refDib.hdc, 50, 40, SRCCOPY);
		SelectClipRgn(hdcWin, NULL);
		SelectClipRgn(refDib.hdc, NULL);
		DeleteObject(br);
		DeleteObject(r1);
		DeleteObject(r2);
		DeleteObject(r3);
	}
	passed += CompareSurfaces("complex_clip_rgn", hdcWin, &refDib, &readDib, 0);

	// 7. TransparentBlt (DFB -> Screen colorkey).
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(40, 120, 80));
	{
		HDC dcDfb = CreateCompatibleDC(hdcWin);
		HBITMAP bmDfb = CreateCompatibleBitmap(hdcWin, 96, 96);
		HBITMAP old = (HBITMAP)SelectObject(dcDfb, bmDfb);
		BitBlt(dcDfb, 0, 0, 96, 96, srcDib.hdc, 0, 0, SRCCOPY);
		TransparentBlt(hdcWin, 40, 40, 96, 96, dcDfb, 0, 0, 96, 96, RGB(255, 0, 255));
		TransparentBlt(refDib.hdc, 40, 40, 96, 96, srcDib.hdc, 0, 0, 96, 96, RGB(255, 0, 255));
		TransparentBlt(hdcWin, 170, 80, 96, 96, srcDib.hdc, 0, 0, 96, 96, RGB(255, 0, 255));
		TransparentBlt(refDib.hdc, 170, 80, 96, 96, srcDib.hdc, 0, 0, 96, 96, RGB(255, 0, 255));
		SelectObject(dcDfb, old);
		DeleteObject(bmDfb);
		DeleteDC(dcDfb);
	}
	passed += CompareSurfaces("transparent_blt", hdcWin, &refDib, &readDib, 0);

	// 8. StretchBlt (nearest up/down).
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(25, 25, 25));
	SetStretchBltMode(hdcWin, COLORONCOLOR);
	SetStretchBltMode(refDib.hdc, COLORONCOLOR);
	StretchBlt(hdcWin, 10, 10, 160, 140, srcDib.hdc, 0, 0, 96, 96, SRCCOPY);
	StretchBlt(refDib.hdc, 10, 10, 160, 140, srcDib.hdc, 0, 0, 96, 96, SRCCOPY);
	StretchBlt(hdcWin, 190, 40, 48, 48, srcDib.hdc, 0, 0, 96, 96, SRCCOPY);
	StretchBlt(refDib.hdc, 190, 40, 48, 48, srcDib.hdc, 0, 0, 96, 96, SRCCOPY);
	passed += CompareSurfaces("stretch_blt", hdcWin, &refDib, &readDib, 2);

	// 9. GradientFill (H, V, and triangle).
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(10, 10, 10));
	{
		TRIVERTEX tv[5];
		GRADIENT_RECT gr;
		GRADIENT_TRIANGLE gt;
		memset(tv, 0, sizeof(tv));
		tv[0].x = 10;  tv[0].y = 10;  tv[0].Red = 0xFF00; tv[0].Green = 0x2000; tv[0].Blue = 0x2000;
		tv[1].x = 150; tv[1].y = 110; tv[1].Red = 0x2000; tv[1].Green = 0x4000; tv[1].Blue = 0xFF00;
		gr.UpperLeft = 0; gr.LowerRight = 1;
		GradientFill(hdcWin, tv, 2, &gr, 1, GRADIENT_FILL_RECT_H);
		GradientFill(refDib.hdc, tv, 2, &gr, 1, GRADIENT_FILL_RECT_H);

		tv[0].x = 165; tv[0].y = 10;  tv[0].Red = 0x2000; tv[0].Green = 0xFF00; tv[0].Blue = 0x4000;
		tv[1].x = 305; tv[1].y = 110; tv[1].Red = 0xFF00; tv[1].Green = 0xFF00; tv[1].Blue = 0x1000;
		GradientFill(hdcWin, tv, 2, &gr, 1, GRADIENT_FILL_RECT_V);
		GradientFill(refDib.hdc, tv, 2, &gr, 1, GRADIENT_FILL_RECT_V);

		tv[2].x = 160; tv[2].y = 125; tv[2].Red = 0xFF00; tv[2].Green = 0x0000; tv[2].Blue = 0x0000;
		tv[3].x = 40;  tv[3].y = 225; tv[3].Red = 0x0000; tv[3].Green = 0xFF00; tv[3].Blue = 0x0000;
		tv[4].x = 280; tv[4].y = 225; tv[4].Red = 0x0000; tv[4].Green = 0x0000; tv[4].Blue = 0xFF00;
		gt.Vertex1 = 2; gt.Vertex2 = 3; gt.Vertex3 = 4;
		GradientFill(hdcWin, tv, 5, &gt, 1, GRADIENT_FILL_TRIANGLE);
		GradientFill(refDib.hdc, tv, 5, &gt, 1, GRADIENT_FILL_TRIANGLE);
	}
	passed += CompareSurfaces("gradient_fill_h_v_tri", hdcWin, &refDib, &readDib, 3);

	// 10. AlphaBlend (constant alpha + per-pixel AC_SRC_ALPHA + combined).
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(30, 60, 140));
	{
		BLENDFUNCTION bf;
		bf.BlendOp = AC_SRC_OVER;
		bf.BlendFlags = 0;
		bf.SourceConstantAlpha = 128;
		bf.AlphaFormat = 0;
		AlphaBlend(hdcWin, 10, 20, 96, 96, srcDib.hdc, 0, 0, 96, 96, bf);
		AlphaBlend(refDib.hdc, 10, 20, 96, 96, srcDib.hdc, 0, 0, 96, 96, bf);

		bf.SourceConstantAlpha = 255;
		bf.AlphaFormat = AC_SRC_ALPHA;
		AlphaBlend(hdcWin, 112, 20, 96, 96, alphaDib.hdc, 0, 0, 96, 96, bf);
		AlphaBlend(refDib.hdc, 112, 20, 96, 96, alphaDib.hdc, 0, 0, 96, 96, bf);

		bf.SourceConstantAlpha = 160;
		bf.AlphaFormat = AC_SRC_ALPHA;
		AlphaBlend(hdcWin, 214, 20, 96, 96, alphaDib.hdc, 0, 0, 96, 96, bf);
		AlphaBlend(refDib.hdc, 214, 20, 96, 96, alphaDib.hdc, 0, 0, 96, 96, bf);
	}
	passed += CompareSurfaces("alpha_blend_all", hdcWin, &refDib, &readDib, 3);

	// 11. Lines (H, V, diagonal in all 4 directions).
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(0, 0, 0));
	{
		HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 255, 128));
		HPEN oHw = (HPEN)SelectObject(hdcWin, pen);
		HPEN oRef = (HPEN)SelectObject(refDib.hdc, pen);
		int pts[][4] = {
			{ 10, 20, 300, 20 },
			{ 300, 35, 10, 35 },
			{ 20, 45, 20, 220 },
			{ 40, 220, 40, 45 },
			{ 60, 50, 260, 200 },
			{ 260, 50, 60, 200 },
			{ 260, 210, 60, 60 },
			{ 60, 210, 260, 60 },
		};
		int i;
		for (i = 0; i < (int)(sizeof(pts) / sizeof(pts[0])); i++) {
			MoveToEx(hdcWin, pts[i][0], pts[i][1], NULL);
			LineTo(hdcWin, pts[i][2], pts[i][3]);
			MoveToEx(refDib.hdc, pts[i][0], pts[i][1], NULL);
			LineTo(refDib.hdc, pts[i][2], pts[i][3]);
		}
		SelectObject(hdcWin, oHw);
		SelectObject(refDib.hdc, oRef);
		DeleteObject(pen);
	}
	passed += CompareSurfaces("lines_hv_diag", hdcWin, &refDib, &readDib, 0);

	// 12. TextOut (opaque + transparent).
	total++;
	ClearBoth(hdcWin, refDib.hdc, RGB(24, 32, 48));
	{
		const char *s1 = "Rage 128 XP 2D Accel!";
		const char *s2 = "Transparent text test 0123456789";
		HFONT hf = (HFONT)GetStockObject(SYSTEM_FONT);
		SelectObject(hdcWin, hf);
		SelectObject(refDib.hdc, hf);
		SetTextColor(hdcWin, RGB(255, 255, 255));
		SetBkColor(hdcWin, RGB(0, 64, 128));
		SetBkMode(hdcWin, OPAQUE);
		SetTextColor(refDib.hdc, RGB(255, 255, 255));
		SetBkColor(refDib.hdc, RGB(0, 64, 128));
		SetBkMode(refDib.hdc, OPAQUE);
		TextOutA(hdcWin, 16, 24, s1, (int)strlen(s1));
		TextOutA(refDib.hdc, 16, 24, s1, (int)strlen(s1));

		SetBkMode(hdcWin, TRANSPARENT);
		SetBkMode(refDib.hdc, TRANSPARENT);
		SetTextColor(hdcWin, RGB(255, 220, 80));
		SetTextColor(refDib.hdc, RGB(255, 220, 80));
		TextOutA(hdcWin, 16, 64, s2, (int)strlen(s2));
		TextOutA(refDib.hdc, 16, 64, s2, (int)strlen(s2));
	}
	passed += CompareSurfaces("text_out_opaque_trans", hdcWin, &refDib, &readDib, 0);

	LogLine("[r128test] SUMMARY: %d/%d correctness tests passed", passed, total);

	// Throughput micro-benchmarks (real numbers visible on serial + console).
	{
		int i;
		RECT full = { 0, 0, TEST_W, TEST_H };
		HBRUSH br = CreateSolidBrush(RGB(64, 128, 220));
		HDC dcDfb = CreateCompatibleDC(hdcWin);
		HBITMAP bmDfb = CreateCompatibleBitmap(hdcWin, 256, 200);
		HBITMAP old = (HBITMAP)SelectObject(dcDfb, bmDfb);
		DrawTestPattern(dcDfb, 256, 200);
		GdiFlush();

		t0 = GetTickCount();
		for (i = 0; i < 200; i++) {
			FillRect(hdcWin, &full, br);
		}
		GdiFlush();
		t1 = GetTickCount();
		LogLine("[r128test] BENCH solid_fill 200x(%dx%d): %lu ms", TEST_W, TEST_H, (unsigned long)(t1 - t0));

		t0 = GetTickCount();
		for (i = 0; i < 200; i++) {
			BitBlt(hdcWin, 16, 16, 256, 200, hdcWin, 0, 0, SRCCOPY);
		}
		GdiFlush();
		t1 = GetTickCount();
		LogLine("[r128test] BENCH scr_to_scr 200x(256x200): %lu ms", (unsigned long)(t1 - t0));

		t0 = GetTickCount();
		for (i = 0; i < 200; i++) {
			BitBlt(hdcWin, 16, 16, 256, 200, dcDfb, 0, 0, SRCCOPY);
		}
		GdiFlush();
		t1 = GetTickCount();
		LogLine("[r128test] BENCH dfb_to_scr 200x(256x200): %lu ms", (unsigned long)(t1 - t0));

		t0 = GetTickCount();
		for (i = 0; i < 200; i++) {
			BitBlt(hdcWin, 16, 16, 96, 96, srcDib.hdc, 0, 0, SRCCOPY);
		}
		GdiFlush();
		t1 = GetTickCount();
		LogLine("[r128test] BENCH ram_to_vram 200x(96x96): %lu ms", (unsigned long)(t1 - t0));

		SelectObject(dcDfb, old);
		DeleteObject(bmDfb);
		DeleteDC(dcDfb);
		DeleteObject(br);
	}

	DestroyDib32(&alphaDib);
	DestroyDib32(&srcDib);
	DestroyDib32(&readDib);
	DestroyDib32(&refDib);
	ReleaseDC(hwnd, hdcWin);
	DestroyWindow(hwnd);
	if (s_hLogFile != INVALID_HANDLE_VALUE) {
		CloseHandle(s_hLogFile);
		s_hLogFile = INVALID_HANDLE_VALUE;
	}
	return (passed == total) ? 0 : 1;
}

void mainCRTStartup(void) {
	ExitProcess((UINT)RunTests());
}
