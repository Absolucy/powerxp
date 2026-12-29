/* Mac99 32bpp linear-framebuffer bootvid.dll for Windows XP SP1 PowerPC. */

#include <ntos.h>
#include <bootvid.h>
#include <runtime.h>

extern UCHAR FontData[];

#define FONT_HEIGHT   13u
#define STRING_HEIGHT 14u
#define FONT_WIDTH    8u

#define MACIO_DEFAULT_PHYS   0x80000000u
#define MACIO_ESCC_OFFSET    0x00013000u
#define ESCC_CHANA_OFFSET    0x20u
#define ESCC_CTRL_OFF        0x00u
#define ESCC_DATA_OFF        0x10u
#define ESCC_RR0_TX_EMPTY    0x04u

#ifndef BI_RGB
#define BI_RGB  0u
#define BI_RLE4 2u
#endif

typedef struct _BV_BITMAPINFOHEADER {
	ULONG  biSize;
	LONG   biWidth;
	LONG   biHeight;
	USHORT biPlanes;
	USHORT biBitCount;
	ULONG  biCompression;
	ULONG  biSizeImage;
	LONG   biXPelsPerMeter;
	LONG   biYPelsPerMeter;
	ULONG  biClrUsed;
	ULONG  biClrImportant;
} BV_BITMAPINFOHEADER, *PBV_BITMAPINFOHEADER;

typedef struct _BV_RGBQUAD {
	UCHAR rgbBlue;
	UCHAR rgbGreen;
	UCHAR rgbRed;
	UCHAR rgbReserved;
} BV_RGBQUAD, *PBV_RGBQUAD;

static PFRAME_BUFFER s_FbConfig = NULL;
static PUCHAR s_FbBase = NULL;
static ULONG s_FbWidth = 640u;
static ULONG s_FbHeight = 480u;
static ULONG s_FbStride = 0u;
static BOOLEAN s_FbInitialized = FALSE;
static BOOLEAN s_DisplayOwned = TRUE;

static PUCHAR s_EsccBase = NULL;
static PUCHAR s_EsccChanA = NULL;
static BOOLEAN s_EsccDead = FALSE;

static ULONG s_CurrX = 0u;
static ULONG s_CurrY = 0u;
static ULONG s_ScrollX1 = 0u;
static ULONG s_ScrollY1 = 0u;
static ULONG s_ScrollX2 = 639u;
static ULONG s_ScrollY2 = 479u;
static ULONG s_TextColor = 15u;
static ULONG s_BgColor = 4u;

/* Default 16-color XP bootvid palette (XRGB8888; color 4 is BSOD blue). */
static ULONG s_Palette[16] = {
	0x00000000u, /* 0: black */
	0x00800000u, /* 1: dark red */
	0x00008000u, /* 2: dark green */
	0x00808000u, /* 3: brown/olive */
	0x000000A8u, /* 4: BSOD blue */
	0x00800080u, /* 5: dark magenta */
	0x00008080u, /* 6: dark cyan */
	0x00C0C0C0u, /* 7: light gray */
	0x00808080u, /* 8: dark gray */
	0x00FF0000u, /* 9: bright red */
	0x0000FF00u, /* 10: bright green */
	0x00FFFF00u, /* 11: yellow */
	0x000000FFu, /* 12: bright blue */
	0x00FF00FFu, /* 13: bright magenta */
	0x0000FFFFu, /* 14: bright cyan */
	0x00FFFFFFu  /* 15: white */
};

static VOID EsccPutChar(UCHAR ch)
{
	ULONG spin;
	if (s_EsccChanA == NULL || s_EsccDead) {
		return;
	}
	for (spin = 0; spin < 4096u; spin++) {
		UCHAR rr0 = MmioRead8(s_EsccChanA + ESCC_CTRL_OFF);
		if (rr0 == 0xFFu) {
			s_EsccDead = TRUE;
			return;
		}
		if ((rr0 & ESCC_RR0_TX_EMPTY) != 0) {
			MmioWrite8(s_EsccChanA + ESCC_DATA_OFF, ch);
			return;
		}
	}
	s_EsccDead = TRUE;
}

static VOID EsccPutString(PUCHAR s)
{
	if (s == NULL || s_EsccChanA == NULL) {
		return;
	}
	while (*s != '\0') {
		if (*s == '\n') {
			EsccPutChar('\r');
		}
		EsccPutChar(*s++);
	}
}

static inline VOID PutPixel32(ULONG x, ULONG y, ULONG colorIdx)
{
	if (s_FbBase == NULL || x >= s_FbWidth || y >= s_FbHeight) {
		return;
	}
	NativeWrite32(s_FbBase + (y * s_FbStride) + (x * 4u), s_Palette[colorIdx & 0xFu]);
}

static inline ULONG FindNearestPalette(ULONG xrgb)
{
	ULONG i;
	for (i = 0; i < 16u; i++) {
		if (s_Palette[i] == (xrgb & 0x00FFFFFFu)) {
			return i;
		}
	}
	return 0u;
}

static VOID ResetPaletteDefaults(VOID)
{
	static const ULONG kDefault[16] = {
		0x00000000u, 0x00800000u, 0x00008000u, 0x00808000u,
		0x000000A8u, 0x00800080u, 0x00008080u, 0x00C0C0C0u,
		0x00808080u, 0x00FF0000u, 0x0000FF00u, 0x00FFFF00u,
		0x000000FFu, 0x00FF00FFu, 0x0000FFFFu, 0x00FFFFFFu
	};
	ULONG i;
	for (i = 0; i < 16u; i++) {
		s_Palette[i] = kDefault[i];
	}
}

static VOID ScrollUp(ULONG lines)
{
	ULONG y;
	ULONG x1 = s_ScrollX1;
	ULONG x2 = s_ScrollX2;
	ULONG y1 = s_ScrollY1;
	ULONG y2 = s_ScrollY2;
	ULONG rowBytes;

	if (s_FbBase == NULL || x2 >= s_FbWidth) {
		x2 = (s_FbWidth > 0u) ? (s_FbWidth - 1u) : 0u;
	}
	if (y2 >= s_FbHeight) {
		y2 = (s_FbHeight > 0u) ? (s_FbHeight - 1u) : 0u;
	}
	if (s_FbBase == NULL || x1 > x2 || y1 + lines > y2) {
		return;
	}

	rowBytes = (x2 - x1 + 1u) * 4u;
	for (y = y1; y + lines <= y2; y++) {
		RtlMoveMemory(
			s_FbBase + (y * s_FbStride) + (x1 * 4u),
			s_FbBase + ((y + lines) * s_FbStride) + (x1 * 4u),
			rowBytes);
	}
	VidSolidColorFill(x1, y2 - lines + 1u, x2, y2, s_BgColor);
}

static VOID DrawGlyph(UCHAR ch, ULONG x, ULONG y, BOOLEAN transparent)
{
	ULONG row, col;
	PUCHAR glyph = &FontData[(ULONG)ch * FONT_HEIGHT];

	if (s_FbBase == NULL) {
		return;
	}
	for (row = 0; row < FONT_HEIGHT; row++) {
		UCHAR bits = glyph[row];
		ULONG py = y + row;
		if (py >= s_FbHeight) {
			break;
		}
		for (col = 0; col < FONT_WIDTH; col++) {
			ULONG px = x + col;
			if (px >= s_FbWidth) {
				break;
			}
			if ((bits & (0x80u >> col)) != 0) {
				PutPixel32(px, py, s_TextColor);
			} else if (!transparent) {
				PutPixel32(px, py, s_BgColor);
			}
		}
	}
}

BOOLEAN VidInitialize(BOOLEAN SetMode)
{
	PHYSICAL_ADDRESS phys;

	if (!s_FbInitialized) {
		s_FbConfig = (PFRAME_BUFFER)RUNTIME_BLOCK[RUNTIME_FRAME_BUFFER];
		if (s_FbConfig == NULL || s_FbConfig->PointerArc == 0u || s_FbConfig->Length == 0u) {
			return FALSE;
		}

		phys.QuadPart = (LONGLONG)(ULONG)s_FbConfig->PointerArc;
		s_FbBase = (PUCHAR)MmMapIoSpace(phys, s_FbConfig->Length, MmNonCached);
		if (s_FbBase == NULL) {
			return FALSE;
		}

		s_FbWidth = s_FbConfig->Width;
		s_FbHeight = s_FbConfig->Height;
		s_FbStride = s_FbConfig->Stride;
		s_ScrollX1 = 0u;
		s_ScrollY1 = 0u;
		s_ScrollX2 = (s_FbWidth > 0u) ? (s_FbWidth - 1u) : 639u;
		s_ScrollY2 = (s_FbHeight > 0u) ? (s_FbHeight - 1u) : 479u;

		/* Also map Mac-IO ESCC Channel A so boot/BSOD strings echo to serial. */
		phys.QuadPart = (LONGLONG)(MACIO_DEFAULT_PHYS + MACIO_ESCC_OFFSET);
		s_EsccBase = (PUCHAR)MmMapIoSpace(phys, PAGE_SIZE, MmNonCached);
		if (s_EsccBase != NULL) {
			s_EsccChanA = s_EsccBase + ESCC_CHANA_OFFSET;
		}

		s_FbInitialized = TRUE;
		s_DisplayOwned = TRUE;
	}

	if (SetMode) {
		VidResetDisplay(TRUE);
	}
	return TRUE;
}

VOID VidResetDisplay(BOOLEAN SetMode)
{
	UNREFERENCED_PARAMETER(SetMode);

	s_DisplayOwned = TRUE;
	ResetPaletteDefaults();
	s_CurrX = 0u;
	s_CurrY = 0u;
	s_ScrollX1 = 0u;
	s_ScrollY1 = 0u;
	s_ScrollX2 = (s_FbWidth > 0u) ? (s_FbWidth - 1u) : 639u;
	s_ScrollY2 = (s_FbHeight > 0u) ? (s_FbHeight - 1u) : 479u;
	s_TextColor = 15u;
	s_BgColor = 0u;

	if (s_FbBase != NULL) {
		VidSolidColorFill(0u, 0u, s_ScrollX2, s_ScrollY2, 0u);
	}
}

VOID VidCleanUp(VOID)
{
	s_DisplayOwned = FALSE;
}

ULONG VidSetTextColor(ULONG Color)
{
	ULONG prev = s_TextColor;
	s_TextColor = Color & 0xFu;
	return prev;
}

VOID VidSetScrollRegion(ULONG x1, ULONG y1, ULONG x2, ULONG y2)
{
	s_ScrollX1 = x1;
	s_ScrollY1 = y1;
	s_ScrollX2 = (x2 < s_FbWidth) ? x2 : ((s_FbWidth > 0u) ? (s_FbWidth - 1u) : x2);
	s_ScrollY2 = (y2 < s_FbHeight) ? y2 : ((s_FbHeight > 0u) ? (s_FbHeight - 1u) : y2);
	s_CurrX = s_ScrollX1;
	s_CurrY = s_ScrollY1;
}

VOID VidSolidColorFill(ULONG x1, ULONG y1, ULONG x2, ULONG y2, ULONG color)
{
	ULONG x, y;
	ULONG pixel;

	if (!s_DisplayOwned || s_FbBase == NULL || s_FbWidth == 0u || s_FbHeight == 0u) {
		return;
	}
	/* Track full-screen fills as background color for text scrolling (e.g. BSOD color 4). */
	if (x1 == 0u && y1 == 0u && x2 >= 639u && y2 >= 479u) {
		s_BgColor = color & 0xFu;
		x2 = s_FbWidth - 1u;
		y2 = s_FbHeight - 1u;
	}
	if (x2 >= s_FbWidth) {
		x2 = s_FbWidth - 1u;
	}
	if (y2 >= s_FbHeight) {
		y2 = s_FbHeight - 1u;
	}
	if (x1 > x2 || y1 > y2) {
		return;
	}

	pixel = s_Palette[color & 0xFu];
	for (y = y1; y <= y2; y++) {
		PUCHAR row = s_FbBase + (y * s_FbStride);
		for (x = x1; x <= x2; x++) {
			NativeWrite32(row + (x * 4u), pixel);
		}
	}
}

VOID VidDisplayString(PUCHAR str)
{
	if (str == NULL) {
		return;
	}
	EsccPutString(str);
	if (!s_DisplayOwned || s_FbBase == NULL) {
		return;
	}

	while (*str != '\0') {
		UCHAR ch = *str++;
		if (ch == '\r') {
			s_CurrX = s_ScrollX1;
		} else if (ch == '\n') {
			s_CurrX = s_ScrollX1;
			s_CurrY += STRING_HEIGHT;
			if (s_CurrY + STRING_HEIGHT > s_ScrollY2 + 1u) {
				ScrollUp(STRING_HEIGHT);
				s_CurrY = (s_ScrollY2 + 1u >= STRING_HEIGHT) ? (s_ScrollY2 + 1u - STRING_HEIGHT) : s_ScrollY1;
			}
		} else {
			if (s_CurrX + FONT_WIDTH > s_ScrollX2 + 1u) {
				s_CurrX = s_ScrollX1;
				s_CurrY += STRING_HEIGHT;
				if (s_CurrY + STRING_HEIGHT > s_ScrollY2 + 1u) {
					ScrollUp(STRING_HEIGHT);
					s_CurrY = (s_ScrollY2 + 1u >= STRING_HEIGHT) ? (s_ScrollY2 + 1u - STRING_HEIGHT) : s_ScrollY1;
				}
			}
			DrawGlyph(ch, s_CurrX, s_CurrY, FALSE);
			s_CurrX += FONT_WIDTH;
		}
	}
}

VOID VidDisplayStringXY(PUCHAR s, ULONG x, ULONG y, BOOLEAN Transparent)
{
	if (s == NULL) {
		return;
	}
	EsccPutString(s);
	EsccPutChar('\n');
	if (!s_DisplayOwned || s_FbBase == NULL) {
		return;
	}
	while (*s != '\0') {
		DrawGlyph(*s++, x, y, Transparent);
		x += FONT_WIDTH;
	}
}

static VOID Rle4Blit(ULONG x, ULONG y, LONG width, LONG height, PUCHAR src)
{
	LONG curX = (LONG)x;
	LONG curY = (height > 0) ? ((LONG)y + height - 1) : (LONG)y;
	LONG stepY = (height > 0) ? -1 : 1;
	LONG absH = (height > 0) ? height : -height;
	LONG minY = (LONG)y;
	LONG maxY = (LONG)y + absH - 1;

	while (curY >= minY && curY <= maxY) {
		UCHAR count = *src++;
		UCHAR val = *src++;
		if (count != 0u) {
			UCHAR hi = (val >> 4) & 0xFu;
			UCHAR lo = val & 0xFu;
			ULONG i;
			for (i = 0; i < count; i++) {
				if (curX >= (LONG)x && curX < (LONG)x + width) {
					PutPixel32((ULONG)curX, (ULONG)curY, (i & 1u) ? lo : hi);
				}
				curX++;
			}
		} else {
			if (val == 0u) {
				curX = (LONG)x;
				curY += stepY;
			} else if (val == 1u) {
				break;
			} else if (val == 2u) {
				curX += *src++;
				curY += stepY * (LONG)(*src++);
			} else {
				ULONG i;
				ULONG bytesRead = (val + 1u) / 2u;
				for (i = 0; i < val; i++) {
					UCHAR b = src[i / 2u];
					UCHAR px = (i & 1u) ? (b & 0xFu) : ((b >> 4) & 0xFu);
					if (curX >= (LONG)x && curX < (LONG)x + width) {
						PutPixel32((ULONG)curX, (ULONG)curY, px);
					}
					curX++;
				}
				src += (bytesRead + 1u) & ~1u;
			}
		}
	}
}

VOID VidBitBlt(PUCHAR Buffer, ULONG x, ULONG y)
{
	PBV_BITMAPINFOHEADER bih;
	PBV_RGBQUAD pal;
	ULONG colors, i;
	PUCHAR bits;
	LONG w, h, row;
	ULONG scanBytes;

	if (Buffer == NULL || !s_DisplayOwned || s_FbBase == NULL) {
		return;
	}

	bih = (PBV_BITMAPINFOHEADER)Buffer;
	pal = (PBV_RGBQUAD)(Buffer + bih->biSize);
	colors = (bih->biClrUsed != 0u && bih->biClrUsed <= 16u) ? bih->biClrUsed : 16u;
	for (i = 0; i < colors; i++) {
		s_Palette[i] = ((ULONG)pal[i].rgbRed << 16) |
		               ((ULONG)pal[i].rgbGreen << 8) |
		               ((ULONG)pal[i].rgbBlue);
	}

	if (bih->biBitCount * bih->biPlanes > 4u || bih->biWidth <= 0 || bih->biHeight == 0) {
		return;
	}

	bits = Buffer + bih->biSize + (colors * sizeof(BV_RGBQUAD));
	w = bih->biWidth;
	h = bih->biHeight;

	if (bih->biCompression == BI_RLE4) {
		Rle4Blit(x, y, w, h, bits);
		return;
	}

	scanBytes = (ULONG)((((w * bih->biBitCount) + 31) & ~31) >> 3);
	if (h > 0) {
		for (row = 0; row < h; row++) {
			PUCHAR src = bits + ((ULONG)(h - 1 - row) * scanBytes);
			LONG col;
			for (col = 0; col < w; col++) {
				UCHAR c = (bih->biBitCount == 4u)
					? ((col & 1) ? (src[col >> 1] & 0xFu) : ((src[col >> 1] >> 4) & 0xFu))
					: ((src[col >> 3] >> (7 - (col & 7))) & 1u);
				PutPixel32(x + (ULONG)col, y + (ULONG)row, c);
			}
		}
	} else {
		LONG absH = -h;
		for (row = 0; row < absH; row++) {
			PUCHAR src = bits + ((ULONG)row * scanBytes);
			LONG col;
			for (col = 0; col < w; col++) {
				UCHAR c = (bih->biBitCount == 4u)
					? ((col & 1) ? (src[col >> 1] & 0xFu) : ((src[col >> 1] >> 4) & 0xFu))
					: ((src[col >> 3] >> (7 - (col & 7))) & 1u);
				PutPixel32(x + (ULONG)col, y + (ULONG)row, c);
			}
		}
	}
}

VOID VidScreenToBufferBlt(
	PUCHAR Buffer,
	ULONG x,
	ULONG y,
	ULONG width,
	ULONG height,
	ULONG lDelta
	)
{
	ULONG row, col;

	if (Buffer == NULL || s_FbBase == NULL) {
		return;
	}
	for (row = 0; row < height; row++) {
		PUCHAR dst = Buffer + (row * lDelta);
		ULONG py = y + row;
		for (col = 0; col < width; col += 2u) {
			ULONG c0 = 0u, c1 = 0u;
			if (py < s_FbHeight) {
				if (x + col < s_FbWidth) {
					c0 = FindNearestPalette(NativeRead32(s_FbBase + (py * s_FbStride) + ((x + col) * 4u)));
				}
				if (col + 1u < width && x + col + 1u < s_FbWidth) {
					c1 = FindNearestPalette(NativeRead32(s_FbBase + (py * s_FbStride) + ((x + col + 1u) * 4u)));
				}
			}
			dst[col >> 1] = (UCHAR)((c0 << 4) | (c1 & 0xFu));
		}
	}
}

VOID VidBufferToScreenBlt(
	PUCHAR Buffer,
	ULONG x,
	ULONG y,
	ULONG width,
	ULONG height,
	ULONG lDelta
	)
{
	ULONG row, col;

	if (Buffer == NULL || !s_DisplayOwned || s_FbBase == NULL) {
		return;
	}
	for (row = 0; row < height; row++) {
		PUCHAR src = Buffer + (row * lDelta);
		ULONG py = y + row;
		if (py >= s_FbHeight) {
			break;
		}
		for (col = 0; col < width; col++) {
			UCHAR b = src[col >> 1];
			UCHAR c = (col & 1u) ? (b & 0xFu) : ((b >> 4) & 0xFu);
			PutPixel32(x + col, py, c);
		}
	}
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
	UNREFERENCED_PARAMETER(DriverObject);
	UNREFERENCED_PARAMETER(RegistryPath);
	return STATUS_SUCCESS;
}
