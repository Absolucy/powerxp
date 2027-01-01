// Run the Mac99 boot video driver against a padded 800x600 XRGB framebuffer.
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef void VOID, *PDRIVER_OBJECT, *PUNICODE_STRING;
typedef uint8_t UCHAR, *PUCHAR, BOOLEAN;
typedef uint16_t USHORT;
typedef uint32_t ULONG;
typedef int32_t LONG, NTSTATUS;
typedef int64_t LONGLONG;
typedef struct { LONGLONG QuadPart; } PHYSICAL_ADDRESS;
typedef struct { ULONG PointerArc, Length, Width, Height, Stride; } FRAME_BUFFER, *PFRAME_BUFFER;

enum { FALSE, TRUE, STATUS_SUCCESS = 0, RUNTIME_FRAME_BUFFER = 0 };
static ULONG screen[600][816];
static FRAME_BUFFER host_fb = { 1, sizeof(screen), 800, 600, sizeof(screen[0]) };
static PFRAME_BUFFER RUNTIME_BLOCK[] = { &host_fb };
static ULONG writes;
static BOOLEAN failAllocation;
UCHAR FontData[256 * 13];

#define MmMapIoSpace(p, size, mode) ((p).QuadPart == host_fb.PointerArc ? screen : NULL)
#define MmioRead8(p) 0xff
#define MmioWrite8(p, v) ((void)(v))
#define NativeRead32(p) (*(ULONG *)(p))
#define NativeWrite32(p, v) (++writes, *(ULONG *)(p) = (v))
#define ExAllocatePoolWithTag(pool, size, tag) (failAllocation ? NULL : malloc(size))
#define ExFreePool free
#define RtlMoveMemory memmove
#define RtlZeroMemory(p, size) memset(p, 0, size)
#define RtlFillMemory(p, size, v) memset(p, v, size)
#define UNREFERENCED_PARAMETER(p) ((void)(p))
void VidSolidColorFill(ULONG, ULONG, ULONG, ULONG, ULONG);
void VidResetDisplay(BOOLEAN);
#include "../bootvid/bootvid.c"

typedef struct {
	BV_BITMAPINFOHEADER header;
	BV_RGBQUAD palette[16];
	UCHAR bits[16];
} DIB;

static ULONG pixel(ULONG x, ULONG y)
{
	return screen[y + (600 - 480) / 2][x + (800 - 640) / 2];
}

int main(void)
{
	// The logo and sprite sheet both start with an entirely black palette.
	DIB logo = {
		.header = { sizeof(BV_BITMAPINFOHEADER), 640, 480, 1, 4, BI_RLE4, .biSizeImage = 4 },
		.bits = { 2, 0x38, 0, 1 }
	};
	DIB sprites = {
		.header = { sizeof(BV_BITMAPINFOHEADER), 22, 9, 1, 4, BI_RLE4, .biSizeImage = 8 },
		.bits = { 8, 0, 6, 0x83, 8, 0, 0, 1 }
	};
	DIB fade = {
		.header = { sizeof(BV_BITMAPINFOHEADER), 1, 1, 1, 4, BI_RGB, .biSizeImage = 4 },
		.palette = { [3] = { 0xaa, 0x22, 0x11, 0 }, [8] = { 0xff, 0, 0, 0 } },
		.bits = { 0x30 }
	};
	UCHAR cell[9 * 4] = { 0 };
	memset(screen, 0x55, sizeof(screen));
	failAllocation = TRUE;
	assert(!VidInitialize(TRUE) && writes == 0);
	failAllocation = FALSE;
	assert(VidInitialize(TRUE));
	VidBitBlt((PUCHAR)&logo, 0, 0);
	VidBitBlt((PUCHAR)&sprites, 0, 0);
	assert(pixel(0, 479) == 0);
	VidScreenToBufferBlt(cell, 8, 0, 6, 9, 4);
	assert(cell[0] == 0 && cell[32] == 0x83 && cell[34] == 0x83);
	VidSolidColorFill(0, 0, 22, 9, 0);

	// XP changes the VGA palette by drawing one pixel just off screen.
	VidBitBlt((PUCHAR)&fade, 0, 480);
	assert(pixel(0, 479) == 0x1122aa && pixel(1, 479) == 0xff);
	assert(pixel(8, 8) == 0);
	assert(screen[480][0] == 0 && pixel(0, 480) == 0);
	writes = 0;
	VidBitBlt((PUCHAR)&fade, 0, 480);
	assert(writes == 0);

	VidBufferToScreenBlt(cell, 267, 354, 6, 9, 4);
	assert(pixel(267, 362) == 0xff && pixel(268, 362) == 0x1122aa);
	VidSolidColorFill(267, 354, 272, 362, 0x10);
	fade.palette[3].rgbRed = 0x44;
	VidBitBlt((PUCHAR)&fade, 0, 480);
	assert(pixel(0, 479) == 0x4422aa && pixel(268, 362) == 0);

	VidCleanUp();
	assert(pixel(0, 479) == 0 && pixel(1, 479) == 0);
	writes = 0;
	VidBitBlt((PUCHAR)&logo, 0, 0);
	VidBufferToScreenBlt(cell, 267, 354, 6, 9, 4);
	VidSolidColorFill(0, 0, 639, 479, 4);
	assert(writes == 0);

	// Bugchecks reacquire the full screen with the original text palette.
	VidResetDisplay(TRUE);
	VidSolidColorFill(0, 0, 639, 479, 4);
	assert(screen[0][0] == 0xa8 && screen[599][799] == 0xa8);
	for (int y = 0; y < 600; ++y) assert(screen[y][800] == 0x55555555);
}
