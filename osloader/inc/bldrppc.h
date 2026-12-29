#ifndef _BLDRPPC_
#define _BLDRPPC_

#if defined(_PPC_)

#ifndef TARGET_IMAGE
#define TARGET_IMAGE IMAGE_FILE_MACHINE_POWERPC
#endif

#ifndef BlIsTerminalConnected
#define BlIsTerminalConnected() FALSE
#endif

// PPC KSEG0 BAT covers at most 256 MB (0x00000..0x10000 pages).
#define BL_PPC_MAX_KSEG0_PAGES  ((256 * 1024 * 1024) >> PAGE_SHIFT)

#define BL_KERNEL_RANGE_LOW     0
#define BL_KERNEL_RANGE_HIGH    BL_PPC_MAX_KSEG0_PAGES
#define BL_DRIVER_RANGE_LOW     0
#define BL_DRIVER_RANGE_HIGH    BL_PPC_MAX_KSEG0_PAGES
#define BL_DISK_CACHE_RANGE_LOW 0
#define BL_DISK_CACHE_RANGE_HIGH BL_PPC_MAX_KSEG0_PAGES
#define BL_DECOMPRESS_RANGE_LOW 0
#define BL_DECOMPRESS_RANGE_HIGH BL_PPC_MAX_KSEG0_PAGES
#define BL_XIPROM_RANGE_LOW     0
#define BL_XIPROM_RANGE_HIGH    BL_PPC_MAX_KSEG0_PAGES

#ifndef EFI_PARTITION_SUPPORT
#define EFI_PARTITION_SUPPORT 1
#endif

#ifndef HW_CURSOR
#define HW_CURSOR(x, y) ((void)0)
#endif

#define DOWN_ARROW  0x5000
#define UP_ARROW    0x4800
#define HOME_KEY    0x4700
#define END_KEY     0x4F00
#define LEFT_KEY    0x4B00
#define RIGHT_KEY   0x4D00
#define INS_KEY     0x5200
#define DEL_KEY     0x5300
#define BKSP_KEY    0x0E08
#define TAB_KEY     0x0009
#define BACKTAB_KEY 0x0F00
#define F1_KEY      0x3B00
#define F2_KEY      0x3C00
#define F3_KEY      0x3D00
#define F5_KEY      0x3F00
#define F6_KEY      0x4000
#define F7_KEY      0x4100
#define F8_KEY      0x4200
#define F10_KEY     0x4400
#define F11_KEY     0xD900
#define F12_KEY     0xDA00
#define ENTER_KEY   0x000D
#define ESCAPE_KEY  0x011B

ULONG
BlGetKey (
	VOID
	);

#ifndef FwGetPathMnemonicKey
#define FwGetPathMnemonicKey BlGetPathMnemonicKey
#endif

// Synthetic high bit marking a ramdisk(0) device handle returned by BlPpcArcOpen.
#define BL_PPC_RAMDISK_HANDLE_BIT 0x40000000UL

ARC_STATUS
BlPpcArcOpen (
	IN CHAR * FIRMWARE_PTR OpenPath,
	IN OPEN_MODE OpenMode,
	OUT ULONG * FIRMWARE_PTR FileId
	);

ARC_STATUS
BlPpcArcClose (
	IN ULONG FileId
	);

ARC_STATUS
BlPpcArcRead (
	IN ULONG FileId,
	OUT VOID * FIRMWARE_PTR Buffer,
	IN ULONG Length,
	OUT ULONG * FIRMWARE_PTR Count
	);

ARC_STATUS
BlPpcArcWrite (
	IN ULONG FileId,
	IN VOID * FIRMWARE_PTR Buffer,
	IN ULONG Length,
	OUT ULONG * FIRMWARE_PTR Count
	);

ARC_STATUS
BlPpcArcSeek (
	IN ULONG FileId,
	IN LARGE_INTEGER * FIRMWARE_PTR Offset,
	IN SEEK_MODE SeekMode
	);

ARC_STATUS
BlPpcArcGetFileInformation (
	IN ULONG FileId,
	OUT PFILE_INFORMATION FileInformation
	);

#ifndef BL_PPC_RAW_ARC_IO

#ifdef ArcOpen
#undef ArcOpen
#endif
#define ArcOpen(OpenPath, OpenMode, FileId) \
	BlPpcArcOpen((OpenPath), (OpenMode), (FileId))

#ifdef ArcRead
#undef ArcRead
#endif
#define ArcRead(FileId, Buffer, Length, Count) \
	BlPpcArcRead((FileId), (Buffer), (Length), (Count))

#ifdef ArcWrite
#undef ArcWrite
#endif
#define ArcWrite(FileId, Buffer, Length, Count) \
	BlPpcArcWrite((FileId), (Buffer), (Length), (Count))

#ifdef ArcSeek
#undef ArcSeek
#endif
#define ArcSeek(FileId, Offset, SeekMode) \
	BlPpcArcSeek((FileId), (Offset), (SeekMode))

#ifdef ArcGetFileInformation
#undef ArcGetFileInformation
#endif
#define ArcGetFileInformation(FileId, FileInformation) \
	BlPpcArcGetFileInformation((FileId), (FileInformation))

#endif // BL_PPC_RAW_ARC_IO

VOID
BlPpcTrace (
	IN CONST CHAR *Format,
	...
	);

BOOLEAN
BlPpcChooseBootMode (
	IN CONST CHAR *PartPath
	);

BOOLEAN
BlPpcZstdProbe (
	IN CONST VOID *Header,
	IN ULONG HeaderSize,
	OUT ULONGLONG *UncompressedSize
	);

ARC_STATUS
BlPpcZstdDecompress (
	IN ULONG DeviceId,
	IN ULONG FileId,
	IN BOOLEAN RawPartition,
	IN ULONGLONG CompressedSize,
	OUT PVOID OutBuffer,
	IN ULONGLONG OutSize
	);

// Forward declarations for VGA/logo/console helpers referenced by osloader.c / regboot.c / advboot.c.
VOID
TextClearDisplay (
	VOID
	);

VOID
TextGetCursorPosition (
	OUT PULONG X,
	OUT PULONG Y
	);

#define ARC_DISPLAY_CLEAR()              BlClearScreen()
#define ARC_DISPLAY_CLEAR_TO_EOD()       BlClearToEndOfScreen()
#define ARC_DISPLAY_CLEAR_TO_EOL()       BlClearToEndOfLine()
#define ARC_DISPLAY_ATTRIBUTES_OFF()     BlSetInverseMode(FALSE)
#define ARC_DISPLAY_INVERSE_VIDEO()      BlSetInverseMode(TRUE)
#define ARC_DISPLAY_POSITION_CURSOR(x,y) BlPositionCursor((x) + 1, (y) + 1)
#define REBOOT_PROCESSOR()               ArcReboot()
#define GET_COUNTER()                    (ArcGetRelativeTime() * 18)

#endif // _PPC_

#endif // _BLDRPPC_
