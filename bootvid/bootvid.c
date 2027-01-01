/* Mac99 32bpp linear-framebuffer bootvid.dll for Windows XP SP1 PowerPC. */

#include <ntos.h>
#include <bootvid.h>
#include <runtime.h>

extern UCHAR FontData[];

#define FONT_HEIGHT   13u
#define STRING_HEIGHT 14u
#define FONT_WIDTH    8u

#define BOOT_WIDTH  640u
#define BOOT_HEIGHT 480u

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

/* XP draws on a 640x480 VGA surface. Keep the indices until the video
 * miniport takes over, since the logo and animation cells start out black. */
static PUCHAR s_Indices = NULL;
static PUCHAR s_PhysicalBase = NULL;
static ULONG s_PhysicalWidth;
static ULONG s_PhysicalHeight;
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
	colorIdx &= 0xFu;
	if (s_Indices != NULL) {
		s_Indices[y * BOOT_WIDTH + x] = (UCHAR)colorIdx;
	}
	NativeWrite32(s_FbBase + (y * s_FbStride) + (x * 4u), s_Palette[colorIdx]);
}

static inline ULONG GetPixelIndex(ULONG x, ULONG y)
{
	ULONG i, xrgb;
	if (s_Indices != NULL) {
		return s_Indices[y * BOOT_WIDTH + x];
	}
	xrgb = NativeRead32(s_FbBase + y * s_FbStride + x * 4u);
	for (i = 0; i < 16u; i++) {
		if (s_Palette[i] == (xrgb & 0x00FFFFFFu)) {
			return i;
		}
	}
	return 0u;
}

/* A VGA palette write changes the pixels already on screen. Pass NULL to
 * black out the image before handing the framebuffer to the miniport. */
static VOID SetPalette(PBV_RGBQUAD pal, ULONG colors)
{
	ULONG x, y, i, changed = 0;
	for (i = 0; i < colors; i++) {
		ULONG rgb = 0;
		if (pal != NULL) {
			rgb = ((ULONG)pal[i].rgbRed << 16) |
			      ((ULONG)pal[i].rgbGreen << 8) | pal[i].rgbBlue;
		}
		if (rgb != s_Palette[i]) {
			s_Palette[i] = rgb;
			changed |= 1u << i;
		}
	}
	if (s_Indices == NULL || changed == 0u) {
		return;
	}
	for (y = 0; y < s_FbHeight; y++) {
		PUCHAR src = s_Indices + y * BOOT_WIDTH;
		PUCHAR dst = s_FbBase + y * s_FbStride;
		for (x = 0; x < s_FbWidth; x++) {
			/* Avoid uncached stores to the black background on every fade step. */
			if (changed & (1u << src[x])) {
				NativeWrite32(dst + x * 4u, s_Palette[src[x]]);
			}
		}
	}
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
		if (s_Indices != NULL) {
			RtlMoveMemory(s_Indices + y * BOOT_WIDTH + x1,
			              s_Indices + (y + lines) * BOOT_WIDTH + x1, x2 - x1 + 1u);
		}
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
		PFRAME_BUFFER fb = (PFRAME_BUFFER)RUNTIME_BLOCK[RUNTIME_FRAME_BUFFER];
		if (fb == NULL || fb->PointerArc == 0u || fb->Length == 0u) {
			return FALSE;
		}

		/* On failure, leave the HAL text console in charge. */
		s_Indices = ExAllocatePoolWithTag(NonPagedPool, BOOT_WIDTH * BOOT_HEIGHT, 'diVB');
		if (s_Indices == NULL) {
			return FALSE;
		}
		phys.QuadPart = (LONGLONG)(ULONG)fb->PointerArc;
		s_PhysicalBase = (PUCHAR)MmMapIoSpace(phys, fb->Length, MmNonCached);
		if (s_PhysicalBase == NULL) {
			ExFreePool(s_Indices);
			s_Indices = NULL;
			return FALSE;
		}

		RtlZeroMemory(s_Indices, BOOT_WIDTH * BOOT_HEIGHT);
		s_PhysicalWidth = fb->Width;
		s_PhysicalHeight = fb->Height;
		s_FbStride = fb->Stride;
		s_FbBase = s_PhysicalBase;
		s_FbWidth = s_PhysicalWidth;
		s_FbHeight = s_PhysicalHeight;
		if (s_FbWidth > BOOT_WIDTH) {
			s_FbBase += ((s_FbWidth - BOOT_WIDTH) / 2u) * 4u;
			s_FbWidth = BOOT_WIDTH;
		}
		if (s_FbHeight > BOOT_HEIGHT) {
			s_FbBase += ((s_FbHeight - BOOT_HEIGHT) / 2u) * s_FbStride;
			s_FbHeight = BOOT_HEIGHT;
		}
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
	/* Clear the old image before the Rage 128 changes pitch and depth. */
	if (s_DisplayOwned && s_Indices != NULL) {
		SetPalette(NULL, 16u);
	}
	s_DisplayOwned = FALSE;
	if (s_Indices != NULL) {
		PUCHAR indices = s_Indices;
		s_Indices = NULL;
		ExFreePool(indices);
	}
	/* A later bugcheck must work without allocating memory. */
	s_FbBase = s_PhysicalBase;
	s_FbWidth = s_PhysicalWidth;
	s_FbHeight = s_PhysicalHeight;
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
	PUCHAR base = s_FbBase;

	if (!s_DisplayOwned || s_FbBase == NULL || s_FbWidth == 0u || s_FbHeight == 0u) {
		return;
	}
	color &= 0xFu;
	if (x2 >= s_FbWidth) {
		x2 = s_FbWidth - 1u;
	}
	if (y2 >= s_FbHeight) {
		y2 = s_FbHeight - 1u;
	}
	if (x1 > x2 || y1 > y2) {
		return;
	}

	if (s_Indices != NULL) {
		for (y = y1; y <= y2; y++) {
			RtlFillMemory(s_Indices + y * BOOT_WIDTH + x1, x2 - x1 + 1u, color);
		}
	}
	/* Clear the borders too on resets and bugchecks. */
	if (x1 == 0u && y1 == 0u && x2 >= BOOT_WIDTH - 1u && y2 >= BOOT_HEIGHT - 1u) {
		s_BgColor = color;
		if (color == 0u || color == 4u || s_Indices == NULL) {
			base = s_PhysicalBase;
			x2 = s_PhysicalWidth - 1u;
			y2 = s_PhysicalHeight - 1u;
		}
	}
	pixel = s_Palette[color];
	for (y = y1; y <= y2; y++) {
		PUCHAR row = base + (y * s_FbStride);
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
	ULONG colors;
	PUCHAR bits;
	LONG w, h, row;
	ULONG scanBytes;

	if (Buffer == NULL || !s_DisplayOwned || s_FbBase == NULL) {
		return;
	}

	bih = (PBV_BITMAPINFOHEADER)Buffer;
	pal = (PBV_RGBQUAD)(Buffer + bih->biSize);
	colors = (bih->biClrUsed != 0u && bih->biClrUsed <= 16u) ? bih->biClrUsed : 16u;
	/* anim.c loads the VGA palette with a 1x1 DIB at (0,480). */
	SetPalette(pal, colors);
	if (y >= s_FbHeight || bih->biBitCount * bih->biPlanes > 4u || bih->biWidth <= 0 || bih->biHeight == 0) {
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

	if (Buffer == NULL || !s_DisplayOwned || s_FbBase == NULL) {
		return;
	}
	for (row = 0; row < height; row++) {
		PUCHAR dst = Buffer + (row * lDelta);
		ULONG py = y + row;
		for (col = 0; col < width; col += 2u) {
			ULONG c0 = 0u, c1 = 0u;
			if (py < s_FbHeight) {
				if (x + col < s_FbWidth) {
					c0 = GetPixelIndex(x + col, py);
				}
				if (col + 1u < width && x + col + 1u < s_FbWidth) {
					c1 = GetPixelIndex(x + col + 1u, py);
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
