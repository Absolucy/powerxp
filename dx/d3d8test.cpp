// Direct3D 8.1 correctness and throughput test suite for XP SP1 PowerPC (Rage 128 HAL + d3d8.dll SW T&L/VS 1.1).
#define INITGUID
#include <windows.h>
#include <d3d8.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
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
		LogLine("[d3d8test] PASS %-28s (%s)\n", name, detail ? detail : "ok");
	} else {
		s_failCount++;
		LogLine("[d3d8test] FAIL %-28s (%s)\n", name, detail ? detail : "failed");
	}
}

static LRESULT CALLBACK
TestWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
	if (msg == WM_DESTROY) {
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProcA(hwnd, msg, wp, lp);
}

static void
PumpMessages(void)
{
	MSG msg;
	while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessageA(&msg);
	}
}

struct Rgb {
	int r, g, b;
};

static BOOL
SampleBackBuffer(IDirect3DDevice8 *dev, D3DFORMAT fmt, int x, int y, Rgb *out)
{
	IDirect3DSurface8 *bb = NULL;
	D3DLOCKED_RECT lr;
	HRESULT hr;

	hr = dev->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &bb);
	if (FAILED(hr) || bb == NULL) {
		return FALSE;
	}
	memset(&lr, 0, sizeof(lr));
	hr = bb->LockRect(&lr, NULL, D3DLOCK_READONLY);
	if (FAILED(hr)) {
		bb->Release();
		return FALSE;
	}

	const BYTE *row = (const BYTE *)lr.pBits + y * lr.Pitch;
	if (fmt == D3DFMT_R5G6B5) {
		WORD px = ((const WORD *)row)[x];
		out->r = (int)(((px >> 11) & 0x1Fu) * 255u / 31u);
		out->g = (int)(((px >> 5) & 0x3Fu) * 255u / 63u);
		out->b = (int)((px & 0x1Fu) * 255u / 31u);
	} else if (fmt == D3DFMT_X1R5G5B5 || fmt == D3DFMT_A1R5G5B5) {
		WORD px = ((const WORD *)row)[x];
		out->r = (int)(((px >> 10) & 0x1Fu) * 255u / 31u);
		out->g = (int)(((px >> 5) & 0x1Fu) * 255u / 31u);
		out->b = (int)((px & 0x1Fu) * 255u / 31u);
	} else {
		DWORD px = ((const DWORD *)row)[x];
		out->r = (int)((px >> 16) & 0xFFu);
		out->g = (int)((px >> 8) & 0xFFu);
		out->b = (int)(px & 0xFFu);
	}

	bb->UnlockRect();
	bb->Release();
	return TRUE;
}

static BOOL
RgbNear(const Rgb &c, int r, int g, int b, int tol)
{
	return abs(c.r - r) <= tol && abs(c.g - g) <= tol && abs(c.b - b) <= tol;
}

// Vertex structures.
struct VtxRhwColor {
	float x, y, z, rhw;
	D3DCOLOR color;
};
static const DWORD FVF_RHW_COLOR = D3DFVF_XYZRHW | D3DFVF_DIFFUSE;

struct VtxRhwTex1 {
	float x, y, z, rhw;
	D3DCOLOR color;
	float u, v;
};
static const DWORD FVF_RHW_TEX1 = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1;

struct VtxRhwTex2 {
	float x, y, z, rhw;
	D3DCOLOR color;
	float u0, v0;
	float u1, v1;
};
static const DWORD FVF_RHW_TEX2 = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX2;

struct VtxPosNorm {
	float x, y, z;
	float nx, ny, nz;
};
static const DWORD FVF_POS_NORM = D3DFVF_XYZ | D3DFVF_NORMAL;

struct VtxPosNormTex {
	float x, y, z;
	float nx, ny, nz;
	float u, v;
};
static const DWORD FVF_POS_NORM_TEX = D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1;

struct VtxPosOnly {
	float x, y, z;
};

static void
MatIdentity(D3DMATRIX *m)
{
	memset(m, 0, sizeof(*m));
	m->_11 = m->_22 = m->_33 = m->_44 = 1.0f;
}

static void
MatMul(D3DMATRIX *out, const D3DMATRIX *a, const D3DMATRIX *b)
{
	D3DMATRIX r;
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			float s = 0.0f;
			for (int k = 0; k < 4; k++) {
				s += a->m[i][k] * b->m[k][j];
			}
			r.m[i][j] = s;
		}
	}
	*out = r;
}

static void
MatRotY(D3DMATRIX *m, float rad)
{
	float c = (float)cos((double)rad);
	float s = (float)sin((double)rad);
	MatIdentity(m);
	m->_11 = c;  m->_13 = -s;
	m->_31 = s;  m->_33 = c;
}

static void
MatRotX(D3DMATRIX *m, float rad)
{
	float c = (float)cos((double)rad);
	float s = (float)sin((double)rad);
	MatIdentity(m);
	m->_22 = c;  m->_23 = s;
	m->_32 = -s; m->_33 = c;
}

static void
MatTranslate(D3DMATRIX *m, float tx, float ty, float tz)
{
	MatIdentity(m);
	m->_41 = tx;
	m->_42 = ty;
	m->_43 = tz;
}

static void
MatPerspectiveFovLH(D3DMATRIX *m, float fovY, float aspect, float zn, float zf)
{
	float ys = 1.0f / (float)tan((double)fovY * 0.5);
	float xs = ys / aspect;
	memset(m, 0, sizeof(*m));
	m->_11 = xs;
	m->_22 = ys;
	m->_33 = zf / (zf - zn);
	m->_34 = 1.0f;
	m->_43 = (-zn * zf) / (zf - zn);
}

static void
ResetBasicState(IDirect3DDevice8 *dev)
{
	dev->SetRenderState(D3DRS_LIGHTING, FALSE);
	dev->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
	dev->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	dev->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
	dev->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	dev->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
	dev->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	dev->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	dev->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
	dev->SetRenderState(D3DRS_FOGENABLE, FALSE);
	dev->SetRenderState(D3DRS_DITHERENABLE, FALSE);
	dev->SetTexture(0, NULL);
	dev->SetTexture(1, NULL);
	dev->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
	dev->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	dev->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	dev->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	dev->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
	dev->SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);
	dev->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_POINT);
	dev->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_POINT);
	dev->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_NONE);
	dev->SetTextureStageState(1, D3DTSS_MINFILTER, D3DTEXF_POINT);
	dev->SetTextureStageState(1, D3DTSS_MAGFILTER, D3DTEXF_POINT);
	dev->SetTextureStageState(1, D3DTSS_MIPFILTER, D3DTEXF_NONE);
}

static void
TestClearColorAndZ(IDirect3DDevice8 *dev, D3DFORMAT fmt)
{
	char detail[128];
	Rgb c0 = {}, c1 = {};
	HRESULT hr = dev->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
		D3DCOLOR_XRGB(0x20, 0x40, 0x60), 1.0f, 0);
	BOOL ok = SUCCEEDED(hr) &&
		SampleBackBuffer(dev, fmt, 16, 16, &c0) &&
		SampleBackBuffer(dev, fmt, 256, 192, &c1) &&
		RgbNear(c0, 0x20, 0x40, 0x60, 12) &&
		RgbNear(c1, 0x20, 0x40, 0x60, 12);
	_snprintf(detail, sizeof(detail), "hr=0x%08lX c0=(%d,%d,%d) c1=(%d,%d,%d)",
		(unsigned long)hr, c0.r, c0.g, c0.b, c1.r, c1.g, c1.b);
	RecordResult("clear_color_and_z", ok, detail);
}

static void
TestGouraudAndCull(IDirect3DDevice8 *dev, D3DFORMAT fmt)
{
	char detail[160];
	ResetBasicState(dev);
	dev->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	dev->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);

	// Left: CW frontfacing RGB triangle.
	VtxRhwColor cw[3] = {
		{ 140.0f,  40.0f, 0.5f, 1.0f, D3DCOLOR_XRGB(255,   0,   0) },
		{ 240.0f, 320.0f, 0.5f, 1.0f, D3DCOLOR_XRGB(  0, 255,   0) },
		{  40.0f, 320.0f, 0.5f, 1.0f, D3DCOLOR_XRGB(  0,   0, 255) },
	};
	// Right: CCW backfacing triangle (must be culled by D3DCULL_CCW).
	VtxRhwColor ccw[3] = {
		{ 380.0f,  40.0f, 0.5f, 1.0f, D3DCOLOR_XRGB(255, 255,   0) },
		{ 280.0f, 320.0f, 0.5f, 1.0f, D3DCOLOR_XRGB(255, 255,   0) },
		{ 480.0f, 320.0f, 0.5f, 1.0f, D3DCOLOR_XRGB(255, 255,   0) },
	};

	dev->BeginScene();
	dev->SetVertexShader(FVF_RHW_COLOR);
	dev->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1, cw, sizeof(VtxRhwColor));
	dev->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1, ccw, sizeof(VtxRhwColor));
	dev->EndScene();
	dev->Present(NULL, NULL, NULL, NULL);

	Rgb top = {}, mid = {}, br = {}, bl = {}, culled = {};
	BOOL ok = SampleBackBuffer(dev, fmt, 140, 80, &top) &&
		SampleBackBuffer(dev, fmt, 140, 226, &mid) &&
		SampleBackBuffer(dev, fmt, 210, 300, &br) &&
		SampleBackBuffer(dev, fmt, 70, 300, &bl) &&
		SampleBackBuffer(dev, fmt, 380, 220, &culled) &&
		(top.r > 180 && top.g < 60 && top.b < 60) &&
		(br.g > 150 && br.r < 70 && br.b < 70) &&
		(bl.b > 150 && bl.r < 70 && bl.g < 70) &&
		(mid.r > 50 && mid.g > 50 && mid.b > 50) &&
		RgbNear(culled, 0, 0, 0, 4);

	_snprintf(detail, sizeof(detail), "top=(%d,%d,%d) mid=(%d,%d,%d) culled=(%d,%d,%d)",
		top.r, top.g, top.b, mid.r, mid.g, mid.b, culled.r, culled.g, culled.b);
	RecordResult("gouraud_tri_and_cull", ok, detail);
}

static void
DrawRhwQuad(IDirect3DDevice8 *dev, float x0, float y0, float x1, float y1, float z, D3DCOLOR color)
{
	VtxRhwColor q[4] = {
		{ x0, y0, z, 1.0f, color },
		{ x1, y0, z, 1.0f, color },
		{ x0, y1, z, 1.0f, color },
		{ x1, y1, z, 1.0f, color },
	};
	dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof(VtxRhwColor));
}

static void
TestZBufferOcclusion(IDirect3DDevice8 *dev, D3DFORMAT fmt)
{
	char detail[160];
	ResetBasicState(dev);
	dev->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
	dev->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	dev->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
	dev->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);

	dev->BeginScene();
	dev->SetVertexShader(FVF_RHW_COLOR);
	// Near red, then far blue overlapping it (must stay behind red), then nearest green in center.
	DrawRhwQuad(dev, 110.0f,  70.0f, 310.0f, 270.0f, 0.30f, D3DCOLOR_XRGB(240,  16,  16));
	DrawRhwQuad(dev,  60.0f,  30.0f, 360.0f, 310.0f, 0.70f, D3DCOLOR_XRGB( 16,  16, 240));
	DrawRhwQuad(dev, 170.0f, 130.0f, 250.0f, 210.0f, 0.10f, D3DCOLOR_XRGB( 16, 240,  16));
	dev->EndScene();
	dev->Present(NULL, NULL, NULL, NULL);

	Rgb outerBlue = {}, midRed = {}, coreGreen = {};
	BOOL ok = SampleBackBuffer(dev, fmt, 80, 50, &outerBlue) &&
		SampleBackBuffer(dev, fmt, 130, 100, &midRed) &&
		SampleBackBuffer(dev, fmt, 210, 170, &coreGreen) &&
		(outerBlue.b > 200 && outerBlue.r < 32 && outerBlue.g < 32) &&
		(midRed.r > 200 && midRed.g < 32 && midRed.b < 32) &&
		(coreGreen.g > 200 && coreGreen.r < 32 && coreGreen.b < 32);

	_snprintf(detail, sizeof(detail), "blue=(%d,%d,%d) red=(%d,%d,%d) green=(%d,%d,%d)",
		outerBlue.r, outerBlue.g, outerBlue.b, midRed.r, midRed.g, midRed.b,
		coreGreen.r, coreGreen.g, coreGreen.b);
	RecordResult("zbuffer_occlusion", ok, detail);
}

static void
TestPerspectiveTexture(IDirect3DDevice8 *dev, D3DFORMAT fmt)
{
	char detail[180];
	IDirect3DTexture8 *tex32 = NULL;
	IDirect3DTexture8 *tex16 = NULL;
	HRESULT hr32, hr16;
	D3DLOCKED_RECT lr;

	ResetBasicState(dev);
	hr32 = dev->CreateTexture(64, 64, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &tex32);
	hr16 = dev->CreateTexture(64, 64, 1, 0, D3DFMT_R5G6B5, D3DPOOL_MANAGED, &tex16);
	if (FAILED(hr32) || FAILED(hr16)) {
		if (tex32) tex32->Release();
		if (tex16) tex16->Release();
		_snprintf(detail, sizeof(detail), "CreateTexture failed hr32=0x%08lX hr16=0x%08lX",
			(unsigned long)hr32, (unsigned long)hr16);
		RecordResult("perspective_texture_32_16", FALSE, detail);
		return;
	}

	// 32-bit texture: Red for u < 0.65 (x < 42), Blue for u >= 0.65 (x >= 42).
	if (SUCCEEDED(tex32->LockRect(0, &lr, NULL, 0))) {
		for (int y = 0; y < 64; y++) {
			DWORD *row = (DWORD *)((BYTE *)lr.pBits + y * lr.Pitch);
			for (int x = 0; x < 64; x++) {
				row[x] = (x < 42) ? 0xFFFF1010u : 0xFF1010FFu;
			}
		}
		tex32->UnlockRect(0);
	}
	// 16-bit RGB565 texture: top half Yellow (0xFFE0), bottom half Cyan (0x07FF).
	if (SUCCEEDED(tex16->LockRect(0, &lr, NULL, 0))) {
		for (int y = 0; y < 64; y++) {
			WORD *row = (WORD *)((BYTE *)lr.pBits + y * lr.Pitch);
			WORD val = (y < 32) ? 0xFFE0u : 0x07FFu;
			for (int x = 0; x < 64; x++) {
				row[x] = val;
			}
		}
		tex16->UnlockRect(0);
	}

	dev->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);
	dev->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	dev->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	dev->SetTextureStageState(0, D3DTSS_ADDRESSU, D3DTADDRESS_CLAMP);
	dev->SetTextureStageState(0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);

	// Left quad [20..220]: left rhw=0.25, right rhw=1.0.
	// Perspective-correct u at x=120 (t=0.5) is (0.5*1.0)/(0.5*0.25+0.5*1.0) = 0.80 -> Blue!
	// Affine would give u=0.50 -> Red. At x=60 (t=0.2), perspective u=0.50 -> Red!
	VtxRhwTex1 qPersp[4] = {
		{  20.0f,  60.0f, 0.5f, 0.25f, 0xFFFFFFFFu, 0.0f, 0.0f },
		{ 220.0f,  60.0f, 0.5f, 1.00f, 0xFFFFFFFFu, 1.0f, 0.0f },
		{  20.0f, 260.0f, 0.5f, 0.25f, 0xFFFFFFFFu, 0.0f, 1.0f },
		{ 220.0f, 260.0f, 0.5f, 1.00f, 0xFFFFFFFFu, 1.0f, 1.0f },
	};
	VtxRhwTex1 q16[4] = {
		{ 270.0f,  60.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f },
		{ 470.0f,  60.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 1.0f, 0.0f },
		{ 270.0f, 260.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 0.0f, 1.0f },
		{ 470.0f, 260.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 1.0f, 1.0f },
	};

	dev->BeginScene();
	dev->SetVertexShader(FVF_RHW_TEX1);
	dev->SetTexture(0, tex32);
	dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, qPersp, sizeof(VtxRhwTex1));
	dev->SetTexture(0, tex16);
	dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q16, sizeof(VtxRhwTex1));
	dev->EndScene();
	dev->Present(NULL, NULL, NULL, NULL);

	Rgb pLeft = {}, pMid = {}, tTop = {}, tBot = {};
	BOOL ok = SampleBackBuffer(dev, fmt, 60, 160, &pLeft) &&
		SampleBackBuffer(dev, fmt, 120, 160, &pMid) &&
		SampleBackBuffer(dev, fmt, 370, 110, &tTop) &&
		SampleBackBuffer(dev, fmt, 370, 210, &tBot) &&
		(pLeft.r > 200 && pLeft.b < 40) &&
		(pMid.b > 200 && pMid.r < 40) &&
		(tTop.r > 200 && tTop.g > 200 && tTop.b < 32) &&
		(tBot.r < 32 && tBot.g > 200 && tBot.b > 200);

	_snprintf(detail, sizeof(detail), "pLeft=(%d,%d,%d) pMid=(%d,%d,%d) y=(%d,%d,%d) c=(%d,%d,%d)",
		pLeft.r, pLeft.g, pLeft.b, pMid.r, pMid.g, pMid.b,
		tTop.r, tTop.g, tTop.b, tBot.r, tBot.g, tBot.b);
	RecordResult("perspective_texture_32_16", ok, detail);

	dev->SetTexture(0, NULL);
	tex32->Release();
	tex16->Release();
}

static void
TestDualTmuMultitexture(IDirect3DDevice8 *dev, D3DFORMAT fmt)
{
	char detail[160];
	IDirect3DTexture8 *t0 = NULL;
	IDirect3DTexture8 *t1 = NULL;
	D3DLOCKED_RECT lr;

	ResetBasicState(dev);
	if (FAILED(dev->CreateTexture(32, 32, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &t0)) ||
	    FAILED(dev->CreateTexture(32, 32, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &t1))) {
		if (t0) t0->Release();
		if (t1) t1->Release();
		RecordResult("dual_tmu_multitexture", FALSE, "CreateTexture failed");
		return;
	}

	// Stage 0: warm yellow-white (255, 255, 128).
	if (SUCCEEDED(t0->LockRect(0, &lr, NULL, 0))) {
		for (int y = 0; y < 32; y++) {
			DWORD *row = (DWORD *)((BYTE *)lr.pBits + y * lr.Pitch);
			for (int x = 0; x < 32; x++) {
				row[x] = 0xFFFFFF80u;
			}
		}
		t0->UnlockRect(0);
	}
	// Stage 1: left half (u1 < 0.5) = cyan-dim (128, 255, 255); right half = red-dim (255, 64, 255).
	if (SUCCEEDED(t1->LockRect(0, &lr, NULL, 0))) {
		for (int y = 0; y < 32; y++) {
			DWORD *row = (DWORD *)((BYTE *)lr.pBits + y * lr.Pitch);
			for (int x = 0; x < 32; x++) {
				row[x] = (x < 16) ? 0xFF80FFFFu : 0xFFFF40FFu;
			}
		}
		t1->UnlockRect(0);
	}

	dev->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);
	dev->SetTexture(0, t0);
	dev->SetTexture(1, t1);
	dev->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	dev->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	dev->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
	dev->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
	dev->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	dev->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
	dev->SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);

	VtxRhwTex2 q[4] = {
		{  60.0f,  60.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f, 0.0f, 0.0f },
		{ 440.0f,  60.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 1.0f, 0.0f, 1.0f, 0.0f },
		{  60.0f, 300.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 0.0f, 1.0f, 0.0f, 1.0f },
		{ 440.0f, 300.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 1.0f, 1.0f, 1.0f, 1.0f },
	};

	dev->BeginScene();
	dev->SetVertexShader(FVF_RHW_TEX2);
	dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof(VtxRhwTex2));
	dev->EndScene();
	dev->Present(NULL, NULL, NULL, NULL);

	Rgb left = {}, right = {};
	// Left expected: (128, 255, 128). Right expected: (255, 64, 128).
	BOOL ok = SampleBackBuffer(dev, fmt, 150, 180, &left) &&
		SampleBackBuffer(dev, fmt, 350, 180, &right) &&
		RgbNear(left, 128, 255, 128, 28) &&
		RgbNear(right, 255, 64, 128, 28);

	_snprintf(detail, sizeof(detail), "left=(%d,%d,%d) right=(%d,%d,%d)",
		left.r, left.g, left.b, right.r, right.g, right.b);
	RecordResult("dual_tmu_multitexture", ok, detail);

	dev->SetTexture(0, NULL);
	dev->SetTexture(1, NULL);
	t0->Release();
	t1->Release();
}

static void
TestAlphaBlendAndTest(IDirect3DDevice8 *dev, D3DFORMAT fmt)
{
	char detail[160];
	IDirect3DTexture8 *tex = NULL;
	D3DLOCKED_RECT lr;

	ResetBasicState(dev);
	if (FAILED(dev->CreateTexture(32, 32, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &tex))) {
		RecordResult("alpha_blend_and_test", FALSE, "CreateTexture failed");
		return;
	}
	// Left half opaque green (A=255), right half transparent red (A=0).
	if (SUCCEEDED(tex->LockRect(0, &lr, NULL, 0))) {
		for (int y = 0; y < 32; y++) {
			DWORD *row = (DWORD *)((BYTE *)lr.pBits + y * lr.Pitch);
			for (int x = 0; x < 32; x++) {
				row[x] = (x < 16) ? 0xFF00F000u : 0x00F00000u;
			}
		}
		tex->UnlockRect(0);
	}

	dev->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 0, 240), 1.0f, 0);

	dev->BeginScene();
	// Left: 50% translucent red over solid blue -> ~(120, 0, 120).
	dev->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	dev->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	dev->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	dev->SetVertexShader(FVF_RHW_COLOR);
	DrawRhwQuad(dev, 40.0f, 60.0f, 220.0f, 300.0f, 0.5f, D3DCOLOR_ARGB(128, 240, 0, 0));

	// Right: alpha-test cutout (keep A >= 128).
	dev->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	dev->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	dev->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
	dev->SetRenderState(D3DRS_ALPHAREF, 128);
	dev->SetTexture(0, tex);
	dev->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	dev->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	dev->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	dev->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	VtxRhwTex1 qCut[4] = {
		{ 260.0f,  60.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f },
		{ 460.0f,  60.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 1.0f, 0.0f },
		{ 260.0f, 300.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 0.0f, 1.0f },
		{ 460.0f, 300.0f, 0.5f, 1.0f, 0xFFFFFFFFu, 1.0f, 1.0f },
	};
	dev->SetVertexShader(FVF_RHW_TEX1);
	dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, qCut, sizeof(VtxRhwTex1));
	dev->EndScene();
	dev->Present(NULL, NULL, NULL, NULL);

	Rgb blended = {}, kept = {}, cut = {};
	BOOL ok = SampleBackBuffer(dev, fmt, 130, 180, &blended) &&
		SampleBackBuffer(dev, fmt, 310, 180, &kept) &&
		SampleBackBuffer(dev, fmt, 410, 180, &cut) &&
		RgbNear(blended, 120, 0, 120, 26) &&
		(kept.g > 200 && kept.r < 24 && kept.b < 24) &&
		(cut.b > 200 && cut.r < 24 && cut.g < 24);

	_snprintf(detail, sizeof(detail), "blend=(%d,%d,%d) keep=(%d,%d,%d) cut=(%d,%d,%d)",
		blended.r, blended.g, blended.b, kept.r, kept.g, kept.b, cut.r, cut.g, cut.b);
	RecordResult("alpha_blend_and_test", ok, detail);

	dev->SetTexture(0, NULL);
	tex->Release();
}

static void
TestSwTnlLightingAndClip(IDirect3DDevice8 *dev, D3DFORMAT fmt)
{
	char detail[160];
	D3DMATRIX mWorld, mView, mProj;
	D3DLIGHT8 light;
	D3DMATERIAL8 mat;

	ResetBasicState(dev);
	dev->SetRenderState(D3DRS_LIGHTING, TRUE);
	dev->SetRenderState(D3DRS_AMBIENT, D3DCOLOR_XRGB(0, 0, 0));

	MatIdentity(&mWorld);
	MatTranslate(&mView, 0.0f, 0.0f, 3.0f);
	MatPerspectiveFovLH(&mProj, 3.14159265f / 3.0f, 512.0f / 384.0f, 0.5f, 50.0f);
	dev->SetTransform(D3DTS_WORLD, &mWorld);
	dev->SetTransform(D3DTS_VIEW, &mView);
	dev->SetTransform(D3DTS_PROJECTION, &mProj);

	memset(&light, 0, sizeof(light));
	light.Type = D3DLIGHT_DIRECTIONAL;
	light.Diffuse.r = 1.0f; light.Diffuse.g = 1.0f; light.Diffuse.b = 1.0f; light.Diffuse.a = 1.0f;
	light.Direction.x = 0.0f; light.Direction.y = 0.0f; light.Direction.z = 1.0f;
	dev->SetLight(0, &light);
	dev->LightEnable(0, TRUE);

	memset(&mat, 0, sizeof(mat));
	mat.Diffuse.r = 1.0f; mat.Diffuse.g = 0.5f; mat.Diffuse.b = 0.0f; mat.Diffuse.a = 1.0f;
	dev->SetMaterial(&mat);

	dev->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);

	// Extends far past the left & top frustum planes (forces d3dtnl clipping + CLIPPEDTRIANGLEFAN).
	VtxPosNorm quad[4] = {
		{ -6.0f,  4.0f, 0.0f,  0.0f, 0.0f, -1.0f },
		{  0.2f,  4.0f, 0.0f,  0.0f, 0.0f, -1.0f },
		{ -6.0f, -1.0f, 0.0f,  0.0f, 0.0f, -1.0f },
		{  0.2f, -1.0f, 0.0f,  0.0f, 0.0f, -1.0f },
	};

	dev->BeginScene();
	dev->SetVertexShader(FVF_POS_NORM);
	dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad, sizeof(VtxPosNorm));
	dev->EndScene();
	dev->Present(NULL, NULL, NULL, NULL);

	Rgb lit = {}, bg = {};
	BOOL ok = SampleBackBuffer(dev, fmt, 120, 120, &lit) &&
		SampleBackBuffer(dev, fmt, 440, 192, &bg) &&
		RgbNear(lit, 255, 128, 0, 30) &&
		RgbNear(bg, 0, 0, 0, 6);

	_snprintf(detail, sizeof(detail), "lit=(%d,%d,%d) bg=(%d,%d,%d)",
		lit.r, lit.g, lit.b, bg.r, bg.g, bg.b);
	RecordResult("sw_tnl_lighting_and_clip", ok, detail);
}

static void
TestVertexShader11(IDirect3DDevice8 *dev, D3DFORMAT fmt)
{
	char detail[160];
	DWORD hVs = 0;

	// vs.1.1
	// m4x4 oPos, v0, c0
	// mov  oD0,  c4
	static const DWORD decl[] = {
		D3DVSD_STREAM(0),
		D3DVSD_REG(D3DVSDE_POSITION, D3DVSDT_FLOAT3),
		D3DVSD_END()
	};
	static const DWORD code[] = {
		D3DVS_VERSION(1, 1),
		D3DSIO_M4x4,
		0x80000000u | D3DSPR_RASTOUT | D3DSP_WRITEMASK_ALL | D3DSRO_POSITION,
		0x80000000u | D3DSPR_INPUT | D3DVS_NOSWIZZLE | 0u,
		0x80000000u | D3DSPR_CONST | D3DVS_NOSWIZZLE | 0u,
		D3DSIO_MOV,
		0x80000000u | D3DSPR_ATTROUT | D3DSP_WRITEMASK_ALL | 0u,
		0x80000000u | D3DSPR_CONST | D3DVS_NOSWIZZLE | 4u,
		D3DVS_END()
	};

	ResetBasicState(dev);
	HRESULT hr = dev->CreateVertexShader(decl, code, &hVs, 0);
	if (FAILED(hr) || hVs == 0) {
		_snprintf(detail, sizeof(detail), "CreateVertexShader hr=0x%08lX", (unsigned long)hr);
		RecordResult("vertex_shader_1_1", FALSE, detail);
		return;
	}

	float c0_4[20] = {
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f,
		0.0f, 0.85f, 0.90f, 1.0f,
	};
	dev->SetVertexShaderConstant(0, c0_4, 5);
	dev->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);

	VtxPosOnly tri[3] = {
		{  0.0f,  0.7f, 0.5f },
		{  0.7f, -0.7f, 0.5f },
		{ -0.7f, -0.7f, 0.5f },
	};

	dev->BeginScene();
	dev->SetVertexShader(hVs);
	dev->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1, tri, sizeof(VtxPosOnly));
	dev->EndScene();
	dev->Present(NULL, NULL, NULL, NULL);

	Rgb center = {}, corner = {};
	BOOL ok = SampleBackBuffer(dev, fmt, 256, 220, &center) &&
		SampleBackBuffer(dev, fmt, 20, 20, &corner) &&
		RgbNear(center, 0, 217, 230, 24) &&
		RgbNear(corner, 0, 0, 0, 6);

	_snprintf(detail, sizeof(detail), "center=(%d,%d,%d) corner=(%d,%d,%d)",
		center.r, center.g, center.b, corner.r, corner.g, corner.b);
	RecordResult("vertex_shader_1_1", ok, detail);

	dev->SetVertexShader(FVF_RHW_COLOR);
	dev->DeleteVertexShader(hVs);
}

static void
TestBenchTexturedCube(IDirect3DDevice8 *dev, D3DFORMAT fmt)
{
	char detail[160];
	IDirect3DVertexBuffer8 *vb = NULL;
	IDirect3DIndexBuffer8 *ib = NULL;
	IDirect3DTexture8 *tex = NULL;

	static const VtxPosNormTex verts[24] = {
		// Front (-Z)
		{ -1,  1, -1,  0,  0, -1, 0, 0 }, {  1,  1, -1,  0,  0, -1, 1, 0 },
		{  1, -1, -1,  0,  0, -1, 1, 1 }, { -1, -1, -1,  0,  0, -1, 0, 1 },
		// Back (+Z)
		{  1,  1,  1,  0,  0,  1, 0, 0 }, { -1,  1,  1,  0,  0,  1, 1, 0 },
		{ -1, -1,  1,  0,  0,  1, 1, 1 }, {  1, -1,  1,  0,  0,  1, 0, 1 },
		// Left (-X)
		{ -1,  1,  1, -1,  0,  0, 0, 0 }, { -1,  1, -1, -1,  0,  0, 1, 0 },
		{ -1, -1, -1, -1,  0,  0, 1, 1 }, { -1, -1,  1, -1,  0,  0, 0, 1 },
		// Right (+X)
		{  1,  1, -1,  1,  0,  0, 0, 0 }, {  1,  1,  1,  1,  0,  0, 1, 0 },
		{  1, -1,  1,  1,  0,  0, 1, 1 }, {  1, -1, -1,  1,  0,  0, 0, 1 },
		// Top (+Y)
		{ -1,  1,  1,  0,  1,  0, 0, 0 }, {  1,  1,  1,  0,  1,  0, 1, 0 },
		{  1,  1, -1,  0,  1,  0, 1, 1 }, { -1,  1, -1,  0,  1,  0, 0, 1 },
		// Bottom (-Y)
		{ -1, -1, -1,  0, -1,  0, 0, 0 }, {  1, -1, -1,  0, -1,  0, 1, 0 },
		{  1, -1,  1,  0, -1,  0, 1, 1 }, { -1, -1,  1,  0, -1,  0, 0, 1 },
	};
	static const WORD inds[36] = {
		 0, 1, 2,  0, 2, 3,   4, 5, 6,  4, 6, 7,
		 8, 9,10,  8,10,11,  12,13,14, 12,14,15,
		16,17,18, 16,18,19,  20,21,22, 20,22,23,
	};

	ResetBasicState(dev);
	if (FAILED(dev->CreateVertexBuffer(sizeof(verts), 0, FVF_POS_NORM_TEX, D3DPOOL_MANAGED, &vb)) ||
	    FAILED(dev->CreateIndexBuffer(sizeof(inds), 0, D3DFMT_INDEX16, D3DPOOL_MANAGED, &ib)) ||
	    FAILED(dev->CreateTexture(64, 64, 4, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &tex))) {
		if (vb) vb->Release();
		if (ib) ib->Release();
		if (tex) tex->Release();
		RecordResult("bench_textured_cube", FALSE, "resource creation failed");
		return;
	}

	BYTE *pData = NULL;
	if (SUCCEEDED(vb->Lock(0, sizeof(verts), &pData, 0))) {
		memcpy(pData, verts, sizeof(verts));
		vb->Unlock();
	}
	if (SUCCEEDED(ib->Lock(0, sizeof(inds), &pData, 0))) {
		memcpy(pData, inds, sizeof(inds));
		ib->Unlock();
	}

	// Fill 4 mip levels (64, 32, 16, 8) with a bright checker pattern.
	for (UINT lvl = 0; lvl < 4; lvl++) {
		UINT sz = 64u >> lvl;
		D3DLOCKED_RECT lr;
		if (SUCCEEDED(tex->LockRect(lvl, &lr, NULL, 0))) {
			for (UINT y = 0; y < sz; y++) {
				DWORD *row = (DWORD *)((BYTE *)lr.pBits + y * lr.Pitch);
				for (UINT x = 0; x < sz; x++) {
					UINT cell = ((x * 4u) / sz) ^ ((y * 4u) / sz);
					row[x] = (cell & 1u) ? 0xFFFFD040u : 0xFF3080FFu;
				}
			}
			tex->UnlockRect(lvl);
		}
	}

	D3DMATRIX mView, mProj;
	MatTranslate(&mView, 0.0f, 0.0f, 4.2f);
	MatPerspectiveFovLH(&mProj, 3.14159265f / 3.0f, 512.0f / 384.0f, 0.5f, 50.0f);
	dev->SetTransform(D3DTS_VIEW, &mView);
	dev->SetTransform(D3DTS_PROJECTION, &mProj);

	D3DLIGHT8 light;
	memset(&light, 0, sizeof(light));
	light.Type = D3DLIGHT_DIRECTIONAL;
	light.Diffuse.r = 1.0f; light.Diffuse.g = 1.0f; light.Diffuse.b = 1.0f; light.Diffuse.a = 1.0f;
	light.Direction.x = 0.3f; light.Direction.y = -0.4f; light.Direction.z = 0.85f;
	dev->SetLight(0, &light);
	dev->LightEnable(0, TRUE);

	D3DMATERIAL8 mat;
	memset(&mat, 0, sizeof(mat));
	mat.Diffuse.r = 1.0f; mat.Diffuse.g = 1.0f; mat.Diffuse.b = 1.0f; mat.Diffuse.a = 1.0f;
	mat.Ambient.r = 0.35f; mat.Ambient.g = 0.35f; mat.Ambient.b = 0.35f; mat.Ambient.a = 1.0f;
	dev->SetMaterial(&mat);

	dev->SetRenderState(D3DRS_LIGHTING, TRUE);
	dev->SetRenderState(D3DRS_AMBIENT, D3DCOLOR_XRGB(90, 90, 100));
	dev->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
	dev->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	dev->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	dev->SetTexture(0, tex);
	dev->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	dev->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	dev->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	dev->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
	dev->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
	dev->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);

	dev->SetStreamSource(0, vb, sizeof(VtxPosNormTex));
	dev->SetIndices(ib, 0);
	dev->SetVertexShader(FVF_POS_NORM_TEX);

	LARGE_INTEGER freq, t0, t1;
	QueryPerformanceFrequency(&freq);
	QueryPerformanceCounter(&t0);

	const int kFrames = 120;
	for (int f = 0; f < kFrames; f++) {
		D3DMATRIX rx, ry, w;
		MatRotX(&rx, 0.35f + (float)f * 0.03f);
		MatRotY(&ry, (float)f * 0.05f);
		MatMul(&w, &rx, &ry);
		dev->SetTransform(D3DTS_WORLD, &w);

		dev->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(12, 16, 28), 1.0f, 0);
		dev->BeginScene();
		dev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 24, 0, 12);
		dev->EndScene();
		dev->Present(NULL, NULL, NULL, NULL);
		if ((f & 15) == 0) {
			PumpMessages();
		}
	}
	QueryPerformanceCounter(&t1);

	double ms = (freq.QuadPart > 0) ? ((double)(t1.QuadPart - t0.QuadPart) * 1000.0 / (double)freq.QuadPart) : 0.0;
	double fps = (ms > 0.0) ? ((double)kFrames * 1000.0 / ms) : 0.0;

	Rgb center = {};
	BOOL ok = SampleBackBuffer(dev, fmt, 256, 192, &center) &&
		!RgbNear(center, 12, 16, 28, 8);
	_snprintf(detail, sizeof(detail), "%d frames in %.1f ms (%.1f FPS), center=(%d,%d,%d)",
		kFrames, ms, fps, center.r, center.g, center.b);
	RecordResult("bench_textured_cube", ok, detail);

	dev->SetStreamSource(0, NULL, 0);
	dev->SetIndices(NULL, 0);
	dev->SetTexture(0, NULL);
	vb->Release();
	ib->Release();
	tex->Release();
}

int
main(void)
{
	HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
	if (hNtdll != NULL) {
		s_pfnNtDisplayString = (PFN_NtDisplayString)GetProcAddress(hNtdll, "NtDisplayString");
	}
	s_logHandle = CreateFileA("C:\\d3d8test.log", GENERIC_WRITE, FILE_SHARE_READ, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	LogLine("[d3d8test] starting Direct3D 8.1 correctness & benchmark suite\n");

	IDirect3D8 *d3d = Direct3DCreate8(D3D_SDK_VERSION);
	if (d3d == NULL) {
		RecordResult("d3d8_init_and_caps", FALSE, "Direct3DCreate8 returned NULL");
		if (s_logHandle != INVALID_HANDLE_VALUE) CloseHandle(s_logHandle);
		return 1;
	}

	UINT nAdapters = d3d->GetAdapterCount();
	D3DADAPTER_IDENTIFIER8 ident;
	D3DDISPLAYMODE mode;
	D3DCAPS8 caps;
	memset(&ident, 0, sizeof(ident));
	memset(&mode, 0, sizeof(mode));
	memset(&caps, 0, sizeof(caps));

	HRESULT hrId = d3d->GetAdapterIdentifier(D3DADAPTER_DEFAULT, 0, &ident);
	HRESULT hrMode = d3d->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &mode);
	HRESULT hrCaps = d3d->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, &caps);

	LogLine("[d3d8test] adapters=%u driver='%s' desc='%s' mode=%ux%u fmt=%u\n",
		nAdapters, ident.Driver, ident.Description, mode.Width, mode.Height, (unsigned)mode.Format);

	if (FAILED(hrCaps)) {
		char detail[128];
		_snprintf(detail, sizeof(detail), "no 3D HAL on this adapter (hr=0x%08lX); enum ok",
			(unsigned long)hrCaps);
		RecordResult("d3d8_init_and_caps", (nAdapters >= 1 && SUCCEEDED(hrId) && SUCCEEDED(hrMode)), detail);
		LogLine("[d3d8test] SUMMARY: %d/%d passed (3D HAL tests skipped: non-3D adapter)\n",
			s_passCount, s_passCount + s_failCount);
		d3d->Release();
		if (s_logHandle != INVALID_HANDLE_VALUE) CloseHandle(s_logHandle);
		return (s_failCount == 0) ? 0 : 1;
	}

	HRESULT hrTex32 = d3d->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, mode.Format,
		0, D3DRTYPE_TEXTURE, D3DFMT_A8R8G8B8);
	HRESULT hrTex16 = d3d->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, mode.Format,
		0, D3DRTYPE_TEXTURE, D3DFMT_R5G6B5);
	HRESULT hrD24 = d3d->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, mode.Format,
		D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24S8);
	HRESULT hrD16 = d3d->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, mode.Format,
		D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D16);
	D3DFORMAT depthFmt = SUCCEEDED(hrD24) ? D3DFMT_D24S8 : D3DFMT_D16;

	{
		char detail[160];
		BOOL capsOk = (nAdapters >= 1 && SUCCEEDED(hrId) && SUCCEEDED(hrMode) &&
			(caps.DevCaps & D3DDEVCAPS_HWRASTERIZATION) != 0 &&
			caps.MaxSimultaneousTextures >= 2 &&
			SUCCEEDED(hrTex32) && SUCCEEDED(hrTex16) &&
			(SUCCEEDED(hrD24) || SUCCEEDED(hrD16)));
		_snprintf(detail, sizeof(detail), "tmu=%u maxTex=%ux%u depthFmt=%u",
			caps.MaxSimultaneousTextures, caps.MaxTextureWidth, caps.MaxTextureHeight, (unsigned)depthFmt);
		RecordResult("d3d8_init_and_caps", capsOk, detail);
	}

	WNDCLASSA wc;
	memset(&wc, 0, sizeof(wc));
	wc.lpfnWndProc = TestWndProc;
	wc.hInstance = GetModuleHandleA(NULL);
	wc.lpszClassName = "D3D8TestWnd";
	RegisterClassA(&wc);

	RECT wr = { 0, 0, 512, 384 };
	AdjustWindowRect(&wr, WS_OVERLAPPEDWINDOW, FALSE);
	HWND hwnd = CreateWindowA("D3D8TestWnd", "Rage 128 Direct3D 8.1 Test",
		WS_OVERLAPPEDWINDOW | WS_VISIBLE, 40, 40,
		wr.right - wr.left, wr.bottom - wr.top,
		NULL, NULL, wc.hInstance, NULL);
	ShowWindow(hwnd, SW_SHOW);
	UpdateWindow(hwnd);
	PumpMessages();

	D3DPRESENT_PARAMETERS pp;
	memset(&pp, 0, sizeof(pp));
	pp.Windowed = TRUE;
	pp.SwapEffect = D3DSWAPEFFECT_COPY;
	pp.BackBufferFormat = mode.Format;
	pp.BackBufferWidth = 512;
	pp.BackBufferHeight = 384;
	pp.BackBufferCount = 1;
	pp.EnableAutoDepthStencil = TRUE;
	pp.AutoDepthStencilFormat = depthFmt;
	pp.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;
	pp.hDeviceWindow = hwnd;

	IDirect3DDevice8 *dev = NULL;
	HRESULT hrDev = d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hwnd,
		D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &dev);
	if (FAILED(hrDev) || dev == NULL) {
		char detail[96];
		_snprintf(detail, sizeof(detail), "CreateDevice hr=0x%08lX", (unsigned long)hrDev);
		RecordResult("create_device_hal", FALSE, detail);
		DestroyWindow(hwnd);
		d3d->Release();
		if (s_logHandle != INVALID_HANDLE_VALUE) CloseHandle(s_logHandle);
		return 1;
	}

	TestClearColorAndZ(dev, mode.Format);
	TestGouraudAndCull(dev, mode.Format);
	TestZBufferOcclusion(dev, mode.Format);
	TestPerspectiveTexture(dev, mode.Format);
	TestDualTmuMultitexture(dev, mode.Format);
	TestAlphaBlendAndTest(dev, mode.Format);
	TestSwTnlLightingAndClip(dev, mode.Format);
	TestVertexShader11(dev, mode.Format);
	TestBenchTexturedCube(dev, mode.Format);

	LogLine("[d3d8test] SUMMARY: %d/%d tests passed\n", s_passCount, s_passCount + s_failCount);

	dev->Release();
	DestroyWindow(hwnd);
	d3d->Release();
	if (s_logHandle != INVALID_HANDLE_VALUE) CloseHandle(s_logHandle);
	return (s_failCount == 0) ? 0 : 1;
}
