#define BL_PPC_RAW_ARC_IO 1
#include "bldr.h"
#include "ramdisk.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

extern BOOLEAN RamdiskActive;

// Global boot state normally provided by bd, netboot, hdlsterm, and vga/vmode.
LOGICAL BdDebuggerEnabled = FALSE;
BOOLEAN BlBootingFromNet = FALSE;
ULONG NetServerIpAddress = 0;
BOOLEAN DisplayLogoOnBoot = FALSE;
BOOLEAN GraphicsMode = FALSE;
HEADLESS_LOADER_BLOCK LoaderRedirectionInformation = { 0 };

VOID
BlPpcTrace(
	IN CONST CHAR *Format,
	...
	)
{
	CHAR Buffer[256];
	va_list Args;
	int Len;
	ULONG Count;
	ULONG DevId;

	va_start(Args, Format);
	Len = _vsnprintf(Buffer, sizeof(Buffer) - 1, Format, Args);
	va_end(Args);

	if (Len <= 0) {
		return;
	}
	if ((ULONG)Len >= sizeof(Buffer)) {
		Len = sizeof(Buffer) - 1;
	}
	Buffer[Len] = '\0';

	DevId = (BlConsoleOutDeviceId != 0) ? BlConsoleOutDeviceId : ARC_CONSOLE_OUTPUT;
	((PARC_WRITE_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[WriteRoutine]))(
		DevId, Buffer, (ULONG)Len, &Count);
}

// ARC I/O wrappers intercepting ramdisk(0) handles cleanly on PPC ARC firmware.
ARC_STATUS
BlPpcArcOpen(
	IN CHAR * FIRMWARE_PTR OpenPath,
	IN OPEN_MODE OpenMode,
	OUT ULONG * FIRMWARE_PTR FileId
	)
{
	ULONG Slot;

	if (RamdiskActive && OpenPath != NULL) {
		if (RamdiskOpen(OpenPath, OpenMode, &Slot) == ESUCCESS) {
			*FileId = Slot | BL_PPC_RAMDISK_HANDLE_BIT;
			return ESUCCESS;
		}
	}

	return ((PARC_OPEN_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[OpenRoutine]))(
		OpenPath, OpenMode, FileId);
}

ARC_STATUS
BlPpcArcClose(
	IN ULONG FileId
	)
{
	if (FileId & BL_PPC_RAMDISK_HANDLE_BIT) {
		return RamdiskClose(FileId & ~BL_PPC_RAMDISK_HANDLE_BIT);
	}

	return ((PARC_CLOSE_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[CloseRoutine]))(FileId);
}

ARC_STATUS
BlPpcArcRead(
	IN ULONG FileId,
	OUT VOID * FIRMWARE_PTR Buffer,
	IN ULONG Length,
	OUT ULONG * FIRMWARE_PTR Count
	)
{
	if (FileId & BL_PPC_RAMDISK_HANDLE_BIT) {
		return RamdiskRead(FileId & ~BL_PPC_RAMDISK_HANDLE_BIT, Buffer, Length, Count);
	}

	return ((PARC_READ_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[ReadRoutine]))(
		FileId, Buffer, Length, Count);
}

ARC_STATUS
BlPpcArcWrite(
	IN ULONG FileId,
	IN VOID * FIRMWARE_PTR Buffer,
	IN ULONG Length,
	OUT ULONG * FIRMWARE_PTR Count
	)
{
	if (FileId & BL_PPC_RAMDISK_HANDLE_BIT) {
		return RamdiskWrite(FileId & ~BL_PPC_RAMDISK_HANDLE_BIT, Buffer, Length, Count);
	}

	return ((PARC_WRITE_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[WriteRoutine]))(
		FileId, Buffer, Length, Count);
}

ARC_STATUS
BlPpcArcSeek(
	IN ULONG FileId,
	IN LARGE_INTEGER * FIRMWARE_PTR Offset,
	IN SEEK_MODE SeekMode
	)
{
	if (FileId & BL_PPC_RAMDISK_HANDLE_BIT) {
		return RamdiskSeek(FileId & ~BL_PPC_RAMDISK_HANDLE_BIT, Offset, SeekMode);
	}

	return ((PARC_SEEK_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[SeekRoutine]))(
		FileId, Offset, SeekMode);
}

ARC_STATUS
BlPpcArcGetFileInformation(
	IN ULONG FileId,
	OUT PFILE_INFORMATION FileInformation
	)
{
	if (FileId & BL_PPC_RAMDISK_HANDLE_BIT) {
		return RamdiskGetFileInfo(FileId & ~BL_PPC_RAMDISK_HANDLE_BIT, FileInformation);
	}

	return ((PARC_GET_FILE_INFO_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[GetFileInformationRoutine]))(
		FileId, FileInformation);
}

// Kernel / debug stubs required by bootlib, bconfig, and bldrrtl.
VOID
KeBugCheck(
	IN ULONG BugCheckCode
	)
{
	BlPpcTrace("[osloader] BugCheck 0x%08lx\r\n", BugCheckCode);
	for (;;) {
	}
}

VOID
KeBugCheckEx(
	IN ULONG BugCheckCode,
	IN ULONG_PTR P1,
	IN ULONG_PTR P2,
	IN ULONG_PTR P3,
	IN ULONG_PTR P4
	)
{
	BlPpcTrace("[osloader] BugCheckEx 0x%08lx (%08lx, %08lx, %08lx, %08lx)\r\n",
			   BugCheckCode, (ULONG)P1, (ULONG)P2, (ULONG)P3, (ULONG)P4);
	for (;;) {
	}
}

LARGE_INTEGER
KeQueryPerformanceCounter(
	OUT PLARGE_INTEGER Frequency OPTIONAL
	)
{
	LARGE_INTEGER Counter;
	Counter.QuadPart = 0;
	if (Frequency != NULL) {
		Frequency->QuadPart = 0;
	}
	return Counter;
}

VOID
KeStallExecutionProcessor(
	IN ULONG MicroSeconds
	)
{
	ULONG Index;
	ULONG Limit = (MicroSeconds * 40) / 4;
	volatile ULONG Sink = 0;

	for (Index = 0; Index < Limit; Index += 1) {
		Sink = Index;
	}
}

PVOID
MmDbgReadCheck(
	IN PVOID VirtualAddress
	)
{
	return VirtualAddress;
}

PVOID
MmDbgTranslatePhysicalAddress(
	IN PHYSICAL_ADDRESS PhysicalAddress
	)
{
	return (PVOID)PhysicalAddress.LowPart;
}

PVOID
MmDbgWriteCheck(
	IN PVOID VirtualAddress
	)
{
	return VirtualAddress;
}

VOID
RtlAssert(
	IN PVOID FailedAssertion,
	IN PVOID FileName,
	IN ULONG LineNumber,
	IN PCHAR Message OPTIONAL
	)
{
	BlPpcTrace("[osloader] ASSERT %s (%s:%lu) %s\r\n",
			   FailedAssertion ? (PCHAR)FailedAssertion : "",
			   FileName ? (PCHAR)FileName : "",
			   LineNumber,
			   Message ? Message : "");
	for (;;) {
	}
}

// Boot debugger stubs (ENABLE_LOADER_DEBUG is off).
VOID
BdInitDebugger(
	IN PCHAR LoaderName,
	IN PVOID LoaderBase,
	IN PCHAR Options
	)
{
	UNREFERENCED_PARAMETER(LoaderName);
	UNREFERENCED_PARAMETER(LoaderBase);
	UNREFERENCED_PARAMETER(Options);
}

ARC_STATUS
BdPullRemoteFile(
	IN PCHAR FileName,
	IN ULONG FileAttributes,
	IN ULONG CreateDisposition,
	IN ULONG CreateOptions,
	IN ULONG FileId
	)
{
	UNREFERENCED_PARAMETER(FileName);
	UNREFERENCED_PARAMETER(FileAttributes);
	UNREFERENCED_PARAMETER(CreateDisposition);
	UNREFERENCED_PARAMETER(CreateOptions);
	UNREFERENCED_PARAMETER(FileId);
	return EINVAL;
}

// Netboot stubs (ARC local / ramdisk boot only).
ARC_STATUS
NetInitialize(
	VOID
	)
{
	return ESUCCESS;
}

PBL_DEVICE_ENTRY_TABLE
IsNetFileStructure(
	IN ULONG DeviceId,
	IN PVOID StructureContext
	)
{
	UNREFERENCED_PARAMETER(DeviceId);
	UNREFERENCED_PARAMETER(StructureContext);
	return NULL;
}

NTSTATUS
NetFillNetworkLoaderBlock(
	IN PNETWORK_LOADER_BLOCK NetworkLoaderBlock
	)
{
	UNREFERENCED_PARAMETER(NetworkLoaderBlock);
	return STATUS_UNSUCCESSFUL;
}

VOID
NetTerminate(
	VOID
	)
{
}

// Headless terminal stubs.
BOOLEAN
BlTerminalHandleLoaderFailure(
	VOID
	)
{
	return FALSE;
}

VOID
BlInitializeHeadlessPort(
	VOID
	)
{
}

// VGA / graphics logo stubs (no x86 VGA ports on Mac99 PPC).
VOID
VgaEnableVideo(
	VOID
	)
{
}

VOID
LoadBootLogoBitmap(
	IN ULONG DriveId,
	IN PCHAR Path
	)
{
	UNREFERENCED_PARAMETER(DriveId);
	UNREFERENCED_PARAMETER(Path);
}

VOID
PrepareGfxProgressBar(
	VOID
	)
{
}

VOID
BlRedrawGfxProgressBar(
	VOID
	)
{
}

VOID
BlUpdateGfxProgressBar(
	IN ULONG fPercentage
	)
{
	UNREFERENCED_PARAMETER(fPercentage);
}

VOID
DrawBitmap(
	VOID
	)
{
}

VOID
PaletteOff(
	VOID
	)
{
}

VOID
PaletteOn(
	VOID
	)
{
}

VOID
TextClearDisplay(
	VOID
	)
{
	BlClearScreen();
}

VOID
TextGetCursorPosition(
	OUT PULONG X,
	OUT PULONG Y
	)
{
	PARC_DISPLAY_STATUS Status = NULL;

	if (SYSTEM_BLOCK->FirmwareVectorLength > (sizeof(PVOID) * GetDisplayStatusRoutine)) {
		Status = ((PARC_GET_DISPLAY_STATUS_ROUTINE)(
			SYSTEM_BLOCK->FirmwareVector[GetDisplayStatusRoutine]))(BlConsoleOutDeviceId);
	}
	if (Status != NULL) {
		*X = Status->CursorXPosition;
		*Y = Status->CursorYPosition;
	} else {
		*X = 0;
		*Y = 0;
	}
}

VOID
BlPrint(
	PTCHAR cp,
	...
	)
{
	CHAR Buffer[512];
	va_list Args;
	int Len;
	ULONG Count;

	va_start(Args, cp);
	Len = _vsnprintf(Buffer, sizeof(Buffer) - 1, cp, Args);
	va_end(Args);

	if (Len <= 0) {
		return;
	}
	if ((ULONG)Len >= sizeof(Buffer)) {
		Len = sizeof(Buffer) - 1;
	}
	Buffer[Len] = '\0';
	((PARC_WRITE_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[WriteRoutine]))(
		BlConsoleOutDeviceId, Buffer, (ULONG)Len, &Count);
}

// 256-entry highest-set-bit lookup table used by bconfig (HvpEnlistFreeCell).
const CCHAR KiFindFirstSetLeft[256] = {
	0, 0, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3,
	4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
	5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
	5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

ULONG
BlGetKey(
	VOID
	)
{
	UCHAR Ch = 0;
	ULONG Count = 0;

	if (((PARC_READ_STATUS_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[ReadStatusRoutine]))(
			BlConsoleInDeviceId) != ESUCCESS) {
		return 0;
	}

	if (((PARC_READ_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[ReadRoutine]))(
			BlConsoleInDeviceId, &Ch, 1, &Count) != ESUCCESS || Count == 0) {
		return 0;
	}

	if (Ch == 0x1B || Ch == 0x9B) {
		if (Ch == 0x1B) {
			if (((PARC_READ_STATUS_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[ReadStatusRoutine]))(
					BlConsoleInDeviceId) != ESUCCESS) {
				return ESCAPE_KEY;
			}
			((PARC_READ_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[ReadRoutine]))(
				BlConsoleInDeviceId, &Ch, 1, &Count);
			if (Ch != '[') {
				return ESCAPE_KEY;
			}
		}
		if (((PARC_READ_ROUTINE)(SYSTEM_BLOCK->FirmwareVector[ReadRoutine]))(
				BlConsoleInDeviceId, &Ch, 1, &Count) != ESUCCESS || Count == 0) {
			return ESCAPE_KEY;
		}
		switch (Ch) {
		case 'A': return UP_ARROW;
		case 'B': return DOWN_ARROW;
		case 'C': return RIGHT_KEY;
		case 'D': return LEFT_KEY;
		case 'H': return HOME_KEY;
		case 'K': return END_KEY;
		default:  return 0;
		}
	}

	if (Ch == '\r' || Ch == '\n') {
		return ENTER_KEY;
	}
	if (Ch == '\b' || Ch == 0x7F) {
		return BKSP_KEY;
	}
	return (ULONG)Ch;
}

BOOLEAN
BlPpcChooseBootMode(
	IN CONST CHAR *PartPath
	)
{
	ULONG DevId = 0;
	FILE_INFORMATION Info;
	ULONGLONG PartBytes = 0;
	ULONG PartPages;
	ULONG HeadroomPages = (32 * 1024 * 1024) >> PAGE_SHIFT;
	ULONG MaxFreePages = 0;
	PMEMORY_DESCRIPTOR Desc = NULL;
	BOOLEAN UseRamdisk = TRUE;
	BOOLEAN Timed = TRUE;
	ULONG Countdown = 5;
	ULONG PrevTime;

	if (ArcOpen((CHAR *)PartPath, ArcOpenReadOnly, &DevId) != ESUCCESS) {
		return FALSE;
	}
	RtlZeroMemory(&Info, sizeof(Info));
	if (ArcGetFileInformation(DevId, &Info) == ESUCCESS) {
		PartBytes = (ULONGLONG)Info.EndingAddress.QuadPart;
	}
	ArcClose(DevId);

	// If xp.zst sits on the same partition, check its decompressed size instead.
	ULONG ZstMb = 0;
	{
		CHAR ZstPath[260];
		ULONG ZstId = 0;
		_snprintf(ZstPath, sizeof(ZstPath) - 1, "%s\\xp.zst", PartPath);
		ZstPath[sizeof(ZstPath) - 1] = '\0';
		if (ArcOpen(ZstPath, ArcOpenReadOnly, &ZstId) == ESUCCESS) {
			UCHAR Hdr[32];
			ULONG HdrCount = 0;
			ULONGLONG ZstBytes = 0;
			FILE_INFORMATION ZstInfo;
			RtlZeroMemory(&ZstInfo, sizeof(ZstInfo));
			if (ArcGetFileInformation(ZstId, &ZstInfo) == ESUCCESS) {
				ZstMb = (ULONG)(ZstInfo.EndingAddress.QuadPart >> 20);
			}
			if (ArcRead(ZstId, Hdr, sizeof(Hdr), &HdrCount) == ESUCCESS &&
			    BlPpcZstdProbe(Hdr, HdrCount, &ZstBytes)) {
				PartBytes = ZstBytes;
			}
			ArcClose(ZstId);
		}
	}

	PartPages = (ULONG)((PartBytes + PAGE_SIZE - 1) >> PAGE_SHIFT);
	while ((Desc = ArcGetMemoryDescriptor(Desc)) != NULL) {
		ULONG Start;
		ULONG End;
		if (Desc->MemoryType != MemoryFree) {
			continue;
		}
		Start = Desc->BasePage;
		if (Start >= BL_PPC_MAX_KSEG0_PAGES) {
			continue;
		}
		End = Start + Desc->PageCount;
		if (End > BL_PPC_MAX_KSEG0_PAGES) {
			End = BL_PPC_MAX_KSEG0_PAGES;
		}
		if (End > Start && (End - Start) > MaxFreePages) {
			MaxFreePages = End - Start;
		}
	}

	if (PartBytes == 0 || PartPages + HeadroomPages > MaxFreePages) {
		BlPpcTrace(
			"[osloader] RAM disk skipped (%lu MB volume, %lu MB contiguous <256MB); booting direct\r\n",
			(ULONG)(PartBytes >> 20),
			MaxFreePages >> (20 - PAGE_SHIFT));
		return FALSE;
	}

	// Drain any key still sitting in the ARC input buffer from the menu.
	while (BlGetKey() != 0) {
	}

	if (ZstMb > 0) {
		BlPpcTrace("\r\nWindows XP PowerPC Boot Mode (%lu MB volume, %lu MB zstd):\r\n",
			(ULONG)(PartBytes >> 20), ZstMb);
	} else {
		BlPpcTrace("\r\nWindows XP PowerPC Boot Mode (%lu MB volume):\r\n", (ULONG)(PartBytes >> 20));
	}
	BlPpcTrace("  [1] RAM disk (fast, changes reset on reboot)\r\n");
	BlPpcTrace("  [2] Direct USB / Disk (slower on USB 1.1, persistent)\r\n");
	BlPpcTrace("\r> [1] RAM disk - booting in %lus (press 1, 2, Up/Down, or Enter)   ", Countdown);

	PrevTime = ArcGetRelativeTime();
	for (;;) {
		ULONG Key = BlGetKey();
		if (Key == '1') {
			UseRamdisk = TRUE;
			break;
		}
		if (Key == '2') {
			UseRamdisk = FALSE;
			break;
		}
		if (Key == ENTER_KEY) {
			break;
		}
		if (Key == UP_ARROW || Key == DOWN_ARROW) {
			UseRamdisk = !UseRamdisk;
			Timed = FALSE;
			BlPpcTrace(
				"\r> %s - press Enter to boot (or 1 / 2)                      ",
				UseRamdisk ? "[1] RAM disk" : "[2] Direct USB / Disk");
		}
		if (Timed) {
			ULONG Now = ArcGetRelativeTime();
			if (Now != PrevTime) {
				PrevTime = Now;
				if (Countdown <= 1) {
					break;
				}
				Countdown--;
				BlPpcTrace(
					"\r> [1] RAM disk - booting in %lus (press 1, 2, Up/Down, or Enter)   ",
					Countdown);
			}
		}
	}

	BlPpcTrace("\r\n");
	return UseRamdisk;
}
