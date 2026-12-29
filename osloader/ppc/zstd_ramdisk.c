#include "bldr.h"
#include "ramdisk.h"
#define ZSTD_STATIC_LINKING_ONLY
#include "../third_party/zstd/zstd.h"

extern void BlPpcZstdArenaReset(void);

#define BL_ZSTD_READ_CHUNK (128 * 1024)
static UCHAR s_ZstdReadBuf[BL_ZSTD_READ_CHUNK];

BOOLEAN
BlPpcZstdProbe(
	IN CONST VOID *Header,
	IN ULONG HeaderSize,
	OUT ULONGLONG *UncompressedSize
	)
{
	CONST UCHAR *b = (CONST UCHAR *)Header;
	unsigned long long contentSize;

	if (Header == NULL || HeaderSize < 4 || UncompressedSize == NULL) {
		return FALSE;
	}
	// Zstandard frame magic: 0xFD2FB528 little-endian (28 B5 2F FD).
	if (b[0] != 0x28 || b[1] != 0xB5 || b[2] != 0x2F || b[3] != 0xFD) {
		return FALSE;
	}

	contentSize = ZSTD_getFrameContentSize(Header, HeaderSize);
	if (contentSize == ZSTD_CONTENTSIZE_UNKNOWN ||
	    contentSize == ZSTD_CONTENTSIZE_ERROR ||
	    contentSize == 0) {
		BlPpcTrace("[osloader] zstd ramdisk header missing content size (compress a file, not stdin)\r\n");
		return FALSE;
	}

	*UncompressedSize = (ULONGLONG)contentSize;
	return TRUE;
}

ARC_STATUS
BlPpcZstdDecompress(
	IN ULONG DeviceId,
	IN ULONG FileId,
	IN BOOLEAN RawPartition,
	IN ULONGLONG CompressedSize,
	OUT PVOID OutBuffer,
	IN ULONGLONG OutSize
	)
{
	ZSTD_DCtx *dctx;
	ZSTD_outBuffer outBuf;
	LARGE_INTEGER offset;
	ULONGLONG remaining;
	ULONG startTime;
	ULONG lastPercent = 101;
	size_t ret = 1;
	ARC_STATUS status;

	BlPpcZstdArenaReset();

	dctx = ZSTD_createDCtx();
	if (dctx == NULL) {
		BlPpcTrace("[osloader] ZSTD_createDCtx failed\r\n");
		return ENOMEM;
	}

	// Write directly into the contiguous KSEG0 ramdisk pages with zero output ring-buffer copy.
	if (ZSTD_isError(ZSTD_DCtx_setParameter(dctx, ZSTD_d_stableOutBuffer, 1))) {
		BlPpcTrace("[osloader] ZSTD_d_stableOutBuffer failed\r\n");
		return EINVAL;
	}

	outBuf.dst = OutBuffer;
	outBuf.size = (size_t)OutSize;
	outBuf.pos = 0;

	offset.QuadPart = 0;
	remaining = CompressedSize;
	startTime = ArcGetRelativeTime();

	BlPpcTrace(
		"[osloader] decompressing zstd ramdisk (%lu KB -> %lu KB)...\r\n",
		(ULONG)(CompressedSize >> 10),
		(ULONG)(OutSize >> 10));

	while (remaining > 0 && ret != 0) {
		ULONG readLen = (remaining > BL_ZSTD_READ_CHUNK) ? BL_ZSTD_READ_CHUNK : (ULONG)remaining;
		ULONG count = 0;
		ZSTD_inBuffer inBuf;

		status = RawPartition
			? ArcSeek(DeviceId, &offset, SeekAbsolute)
			: BlSeek(FileId, &offset, SeekAbsolute);
		if (status != ESUCCESS) {
			BlPpcTrace("[osloader] zstd seek failed status=%lu\r\n", status);
			return status;
		}

		status = RawPartition
			? ArcRead(DeviceId, s_ZstdReadBuf, readLen, &count)
			: BlRead(FileId, s_ZstdReadBuf, readLen, &count);
		if (status != ESUCCESS || count != readLen) {
			BlPpcTrace("[osloader] zstd read failed status=%lu count=%lu/%lu\r\n", status, count, readLen);
			return (status != ESUCCESS) ? status : EIO;
		}

		offset.QuadPart += readLen;
		remaining -= readLen;

		inBuf.src = s_ZstdReadBuf;
		inBuf.size = readLen;
		inBuf.pos = 0;

		while (inBuf.pos < inBuf.size && ret != 0) {
			ret = ZSTD_decompressStream(dctx, &outBuf, &inBuf);
			if (ZSTD_isError(ret)) {
				BlPpcTrace("[osloader] zstd decode error=%lu at in=%lu out=%lu\r\n",
					(ULONG)ret, (ULONG)offset.QuadPart, (ULONG)outBuf.pos);
				return EIO;
			}
		}

		if (CompressedSize > 0) {
			ULONG pct = (ULONG)(((ULONGLONG)offset.QuadPart * 100ULL) / CompressedSize);
			if (pct != lastPercent) {
				BlUpdateProgressBar(pct);
				lastPercent = pct;
			}
		}
	}

	if (ret != 0 || (ULONGLONG)outBuf.pos != OutSize) {
		BlPpcTrace("[osloader] zstd truncated: ret=%lu out=%lu/%lu\r\n",
			(ULONG)ret, (ULONG)outBuf.pos, (ULONG)OutSize);
		return EIO;
	}

	{
		ULONG elapsed = ArcGetRelativeTime() - startTime;
		BlPpcTrace("[osloader] zstd ramdisk ready (%lu KB in %lus)\r\n",
			(ULONG)(OutSize >> 10), elapsed);
	}
	return ESUCCESS;
}
