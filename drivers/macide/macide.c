// Mac99 KeyLargo / Pangea / Intrepid MMIO ATA/IDE block driver for Windows XP SP1 PowerPC.
// Probes Mac-IO ATA channels (+0x1F000, +0x20000, +0x21000) and optional PCI ATA-6
// controllers, exposes \Device\HarddiskN\Partition0..M for XP IopCreateArcNames,
// IoAssignDriveLetters, Mount Manager, Fastfat and NTFS (supporting both IDE mount and direct IDE boot).

#define DEVL 1
#include <ntddk.h>
#include <ntdddisk.h>
#include <ntddstor.h>
#include <ntddvol.h>
#include <macvolume.h>
#include <stdio.h>
#include <stdarg.h>
#include <runtime.h>

NTSYSAPI VOID NTAPI HalDisplayString(PUCHAR String);

static VOID IdeBootLog(const char *Fmt, ...) {
	char buf[160];
	va_list ap;
	int n;

	va_start(ap, Fmt);
	n = _vsnprintf(buf, sizeof(buf) - 1, Fmt, ap);
	va_end(ap);
	if (n < 0 || n >= (int)sizeof(buf) - 1) {
		n = (int)sizeof(buf) - 1;
	}
	buf[n] = '\0';
	DbgPrint("%s", buf);
	HalDisplayString((PUCHAR)buf);
}

#define SIGNATURE_MACIDE_DISK   0x4B44494Du // 'MIDK'
#define SIGNATURE_MACIDE_PART   0x5450494Du // 'MIPT'

#define MACIO_DEFAULT_PHYS      0x80000000u
#define MACIO_IDE_OFFSET        0x0001F000u
#define MACIO_IDE_STRIDE        0x00001000u
#define MACIO_IDE_CHANNELS      3u
#define ATA6_IDE_OFFSET         0x00002000u

// KeyLargo stride-16 MMIO ATA registers (real hardware requires Control/AltStatus at 0x16 << 4).
#define IDEREG_DATA             0x00u
#define IDEREG_ERROR            0x01u
#define IDEREG_FEATURE          0x01u
#define IDEREG_NSECTOR          0x02u
#define IDEREG_SECTOR           0x03u
#define IDEREG_LCYL             0x04u
#define IDEREG_HCYL             0x05u
#define IDEREG_CURRENT          0x06u
#define IDEREG_STATUS           0x07u
#define IDEREG_COMMAND          0x07u
#define IDEREG_CONTROL          0x16u
#define IDEREG_ASTATUS          0x16u

#define IDECON_NIEN             0x02u
#define IDEHEAD_DEV0            0xA0u
#define IDEHEAD_DEV1            0xB0u
#define IDEHEAD_LBA             0x40u

#define ERR_STAT                0x01u
#define DRQ_STAT                0x08u
#define DF_STAT                 0x20u
#define READY_STAT              0x40u
#define BUSY_STAT               0x80u

#define ATA_CMD_READ            0x20u
#define ATA_CMD_READ_EXT        0x24u
#define ATA_CMD_WRITE           0x30u
#define ATA_CMD_WRITE_EXT       0x34u
#define ATA_CMD_FLUSH_CACHE     0xE7u
#define ATA_CMD_FLUSH_CACHE_EXT 0xEAu
#define ATA_CMD_IDENTIFY        0xECu

#define MACIDE_MAX_CHANNELS     6u
#define MACIDE_MAX_DISKS        12u
#define MACIDE_MAX_PARTITIONS   16u
#define MACIDE_SECTOR_SIZE      512u
#define MACIDE_SECTOR_SHIFT     9u
#define MACIDE_MAX_PIO_SECTORS  255u

typedef struct _MACIDE_CHANNEL {
	PUCHAR MmioBase;
	ULONG MmioPhys;
	ULONG Index;
	LONG SelectedUnit;
} MACIDE_CHANNEL, *PMACIDE_CHANNEL;

typedef struct _MACIDE_DISK_EXT MACIDE_DISK_EXT, *PMACIDE_DISK_EXT;

typedef struct _MACIDE_PART_EXT {
	ULONG Signature;
	PDEVICE_OBJECT DeviceObject;
	PMACIDE_DISK_EXT Disk;
	LARGE_INTEGER StartingOffset;
	LARGE_INTEGER PartitionLength;
	ULONG HiddenSectors;
	ULONG PartitionNumber;
	UCHAR PartitionType;
	BOOLEAN RecognizedPartition;
} MACIDE_PART_EXT, *PMACIDE_PART_EXT;

struct _MACIDE_DISK_EXT {
	ULONG Signature;
	PDEVICE_OBJECT DeviceObject;
	PMACIDE_CHANNEL Channel;
	ULONG Unit;
	ULONG DiskNumber;
	ULONGLONG SectorCount;
	BOOLEAN UseLba48;
	ULONG DiskSignature;
	ULONG PartitionCount;
	PMACIDE_PART_EXT Partitions[MACIDE_MAX_PARTITIONS];
	CHAR Model[41];
};

static MACIDE_CHANNEL s_Channels[MACIDE_MAX_CHANNELS];
static ULONG s_ChannelCount = 0;
static PMACIDE_DISK_EXT s_Disks[MACIDE_MAX_DISKS];
static ULONG s_DiskCount = 0;

static KSPIN_LOCK s_QueueLock;
static LIST_ENTRY s_IrpQueue;
static KEVENT s_QueueEvent;
static volatile BOOLEAN s_StopWorker = FALSE;
static PVOID s_WorkerThread = NULL;

static __inline UCHAR IdeReadReg(PMACIDE_CHANNEL Chan, ULONG Reg) {
	return MmioRead8(Chan->MmioBase + (Reg << 4));
}

static __inline VOID IdeWriteReg(PMACIDE_CHANNEL Chan, ULONG Reg, UCHAR Val) {
	MmioWrite8(Chan->MmioBase + (Reg << 4), Val);
}

static __inline VOID IdeDelay400ns(PMACIDE_CHANNEL Chan) {
	(VOID)IdeReadReg(Chan, IDEREG_ASTATUS);
	(VOID)IdeReadReg(Chan, IDEREG_ASTATUS);
	(VOID)IdeReadReg(Chan, IDEREG_ASTATUS);
	(VOID)IdeReadReg(Chan, IDEREG_ASTATUS);
}

static BOOLEAN IdeWaitNotBusy(PMACIDE_CHANNEL Chan, ULONG TimeoutMs, PUCHAR OutStat) {
	ULONG i;
	UCHAR st = 0xFF;

	IdeDelay400ns(Chan);

	// Fast microsecond spin first so PIO transfers don't stall on millisecond sleeps.
	for (i = 0; i < 500u; i++) {
		st = IdeReadReg(Chan, IDEREG_STATUS);
		if ((st & BUSY_STAT) == 0) {
			if (OutStat != NULL) *OutStat = st;
			return TRUE;
		}
		KeStallExecutionProcessor(1);
	}

	for (i = 0; i < TimeoutMs * 20u; i++) {
		st = IdeReadReg(Chan, IDEREG_STATUS);
		if ((st & BUSY_STAT) == 0) {
			if (OutStat != NULL) *OutStat = st;
			return TRUE;
		}
		KeStallExecutionProcessor(50);
	}

	if (OutStat != NULL) *OutStat = st;
	return FALSE;
}

static BOOLEAN IdeSelectDrive(PMACIDE_CHANNEL Chan, ULONG Unit, BOOLEAN Lba, UCHAR HighNib) {
	UCHAR head = (UCHAR)((Unit ? IDEHEAD_DEV1 : IDEHEAD_DEV0) | (Lba ? IDEHEAD_LBA : 0) | (HighNib & 0x0Fu));
	UCHAR st;

	if (!IdeWaitNotBusy(Chan, 2000u, &st)) {
		return FALSE;
	}
	IdeWriteReg(Chan, IDEREG_CONTROL, IDECON_NIEN);
	IdeWriteReg(Chan, IDEREG_CURRENT, head);
	IdeDelay400ns(Chan);
	if (!IdeWaitNotBusy(Chan, 2000u, &st)) {
		return FALSE;
	}
	Chan->SelectedUnit = (LONG)Unit;
	return TRUE;
}

static BOOLEAN IdeIdentifyDrive(PMACIDE_CHANNEL Chan, ULONG Unit, PUSHORT IdWords) {
	UCHAR st;
	ULONG i;

	// Floating bus reads 0xFF or 0x7F; skip immediately so empty channels don't stall boot.
	st = IdeReadReg(Chan, IDEREG_STATUS);
	if (st == 0xFFu || st == 0x7Fu) {
		return FALSE;
	}

	IdeWriteReg(Chan, IDEREG_CONTROL, IDECON_NIEN);
	IdeWriteReg(Chan, IDEREG_CURRENT, (UCHAR)(Unit ? IDEHEAD_DEV1 : IDEHEAD_DEV0));
	IdeDelay400ns(Chan);

	st = IdeReadReg(Chan, IDEREG_STATUS);
	if (st == 0x00u || st == 0xFFu || st == 0x7Fu) {
		return FALSE;
	}
	if (!IdeWaitNotBusy(Chan, 500u, &st)) {
		return FALSE;
	}

	IdeWriteReg(Chan, IDEREG_NSECTOR, 0);
	IdeWriteReg(Chan, IDEREG_SECTOR, 0);
	IdeWriteReg(Chan, IDEREG_LCYL, 0);
	IdeWriteReg(Chan, IDEREG_HCYL, 0);
	IdeWriteReg(Chan, IDEREG_COMMAND, ATA_CMD_IDENTIFY);
	IdeDelay400ns(Chan);

	st = IdeReadReg(Chan, IDEREG_STATUS);
	if (st == 0x00u || st == 0xFFu) {
		return FALSE;
	}

	if (!IdeWaitNotBusy(Chan, 1000u, &st)) {
		return FALSE;
	}

	if ((st & ERR_STAT) != 0) {
		UCHAR cl = IdeReadReg(Chan, IDEREG_LCYL);
		UCHAR ch = IdeReadReg(Chan, IDEREG_HCYL);
		if (cl == 0x14u && ch == 0xEBu) {
			DbgPrint("[macide] ch%u.%u: ATAPI device detected (skipped)\n", Chan->Index, Unit);
		}
		return FALSE;
	}

	// Wait briefly for DRQ if not already set.
	for (i = 0; i < 1000u && (st & DRQ_STAT) == 0; i++) {
		if ((st & ERR_STAT) != 0) {
			return FALSE;
		}
		KeStallExecutionProcessor(10);
		st = IdeReadReg(Chan, IDEREG_STATUS);
	}
	if ((st & DRQ_STAT) == 0) {
		return FALSE;
	}

	MmioReadBuf16L(Chan->MmioBase + (IDEREG_DATA << 4), IdWords, 256u);
	IdeDelay400ns(Chan);
	return TRUE;
}

static VOID IdeExtractModel(const USHORT *IdWords, CHAR *OutModel) {
	ULONG i;
	CHAR *end;

	for (i = 0; i < 20u; i++) {
		USHORT w = IdWords[27u + i];
		OutModel[i * 2u] = (CHAR)((w >> 8) & 0xFFu);
		OutModel[i * 2u + 1u] = (CHAR)(w & 0xFFu);
	}
	OutModel[40] = '\0';
	end = OutModel + 40;
	while (end > OutModel && (end[-1] == ' ' || end[-1] == '\0')) {
		*--end = '\0';
	}
}

static NTSTATUS IdeTransferChunk(
	PMACIDE_DISK_EXT Disk,
	ULONGLONG Lba,
	ULONG Sectors,
	PUCHAR Buffer,
	BOOLEAN IsWrite
	)
{
	PMACIDE_CHANNEL chan = Disk->Channel;
	BOOLEAN useExt = (BOOLEAN)(Disk->UseLba48 && (Lba + Sectors > 0x0FFFFFFFULL || Sectors > 255u));
	UCHAR st;
	ULONG s;

	if (!IdeSelectDrive(chan, Disk->Unit, TRUE, useExt ? 0 : (UCHAR)((Lba >> 24) & 0x0Fu))) {
		return STATUS_IO_TIMEOUT;
	}

	IdeWriteReg(chan, IDEREG_CONTROL, IDECON_NIEN);

	if (useExt) {
		IdeWriteReg(chan, IDEREG_FEATURE, 0);
		IdeWriteReg(chan, IDEREG_NSECTOR, (UCHAR)((Sectors >> 8) & 0xFFu));
		IdeWriteReg(chan, IDEREG_SECTOR, (UCHAR)((Lba >> 24) & 0xFFu));
		IdeWriteReg(chan, IDEREG_LCYL, (UCHAR)((Lba >> 32) & 0xFFu));
		IdeWriteReg(chan, IDEREG_HCYL, (UCHAR)((Lba >> 40) & 0xFFu));

		IdeWriteReg(chan, IDEREG_FEATURE, 0);
		IdeWriteReg(chan, IDEREG_NSECTOR, (UCHAR)(Sectors & 0xFFu));
		IdeWriteReg(chan, IDEREG_SECTOR, (UCHAR)(Lba & 0xFFu));
		IdeWriteReg(chan, IDEREG_LCYL, (UCHAR)((Lba >> 8) & 0xFFu));
		IdeWriteReg(chan, IDEREG_HCYL, (UCHAR)((Lba >> 16) & 0xFFu));
		IdeWriteReg(chan, IDEREG_COMMAND, IsWrite ? ATA_CMD_WRITE_EXT : ATA_CMD_READ_EXT);
	} else {
		IdeWriteReg(chan, IDEREG_FEATURE, 0);
		IdeWriteReg(chan, IDEREG_NSECTOR, (UCHAR)(Sectors & 0xFFu));
		IdeWriteReg(chan, IDEREG_SECTOR, (UCHAR)(Lba & 0xFFu));
		IdeWriteReg(chan, IDEREG_LCYL, (UCHAR)((Lba >> 8) & 0xFFu));
		IdeWriteReg(chan, IDEREG_HCYL, (UCHAR)((Lba >> 16) & 0xFFu));
		IdeWriteReg(chan, IDEREG_COMMAND, IsWrite ? ATA_CMD_WRITE : ATA_CMD_READ);
	}

	for (s = 0; s < Sectors; s++) {
		if (!IdeWaitNotBusy(chan, 5000u, &st)) {
			return STATUS_IO_TIMEOUT;
		}
		if ((st & (ERR_STAT | DF_STAT)) != 0) {
			return STATUS_IO_DEVICE_ERROR;
		}
		if ((st & DRQ_STAT) == 0) {
			return STATUS_IO_DEVICE_ERROR;
		}

		if (IsWrite) {
			MmioWriteBuf16L(chan->MmioBase + (IDEREG_DATA << 4), (PUSHORT)Buffer, 256u);
		} else {
			MmioReadBuf16L(chan->MmioBase + (IDEREG_DATA << 4), (PUSHORT)Buffer, 256u);
		}
		Buffer += MACIDE_SECTOR_SIZE;
		IdeDelay400ns(chan);
	}

	if (IsWrite) {
		if (!IdeWaitNotBusy(chan, 5000u, &st)) {
			return STATUS_IO_TIMEOUT;
		}
		if ((st & (ERR_STAT | DF_STAT)) != 0) {
			return STATUS_IO_DEVICE_ERROR;
		}
	}

	return STATUS_SUCCESS;
}

static NTSTATUS IdeReadWriteSectors(
	PMACIDE_DISK_EXT Disk,
	ULONGLONG StartLba,
	ULONG TotalSectors,
	PUCHAR Buffer,
	BOOLEAN IsWrite
	)
{
	while (TotalSectors > 0) {
		ULONG chunk = (TotalSectors > MACIDE_MAX_PIO_SECTORS) ? MACIDE_MAX_PIO_SECTORS : TotalSectors;
		NTSTATUS st = IdeTransferChunk(Disk, StartLba, chunk, Buffer, IsWrite);
		if (!NT_SUCCESS(st)) {
			st = IdeTransferChunk(Disk, StartLba, chunk, Buffer, IsWrite);
			if (!NT_SUCCESS(st)) {
				return st;
			}
		}
		StartLba += chunk;
		TotalSectors -= chunk;
		Buffer += chunk * MACIDE_SECTOR_SIZE;
	}
	return STATUS_SUCCESS;
}

static NTSTATUS IdeFlushCache(PMACIDE_DISK_EXT Disk) {
	PMACIDE_CHANNEL chan = Disk->Channel;
	UCHAR st;

	if (!IdeSelectDrive(chan, Disk->Unit, TRUE, 0)) {
		return STATUS_IO_TIMEOUT;
	}
	IdeWriteReg(chan, IDEREG_COMMAND, Disk->UseLba48 ? ATA_CMD_FLUSH_CACHE_EXT : ATA_CMD_FLUSH_CACHE);
	if (!IdeWaitNotBusy(chan, 5000u, &st)) {
		return STATUS_IO_TIMEOUT;
	}
	return ((st & (ERR_STAT | DF_STAT)) != 0) ? STATUS_IO_DEVICE_ERROR : STATUS_SUCCESS;
}

static VOID MacIdeResolveExt(
	PDEVICE_OBJECT DeviceObject,
	PMACIDE_DISK_EXT *DiskOut,
	PMACIDE_PART_EXT *PartOut
	)
{
	ULONG sig = *(PULONG)DeviceObject->DeviceExtension;
	if (sig == SIGNATURE_MACIDE_PART) {
		PMACIDE_PART_EXT part = (PMACIDE_PART_EXT)DeviceObject->DeviceExtension;
		*PartOut = part;
		*DiskOut = part->Disk;
	} else {
		*PartOut = NULL;
		*DiskOut = (PMACIDE_DISK_EXT)DeviceObject->DeviceExtension;
	}
}

static VOID MacIdeFillGeometry(PMACIDE_DISK_EXT Disk, PDISK_GEOMETRY Geo) {
	ULONGLONG cyls = Disk->SectorCount / (63ULL * 16ULL);
	if (cyls == 0) {
		cyls = 1;
	}
	RtlZeroMemory(Geo, sizeof(*Geo));
	Geo->MediaType = FixedMedia;
	Geo->BytesPerSector = MACIDE_SECTOR_SIZE;
	Geo->SectorsPerTrack = 63u;
	Geo->TracksPerCylinder = 16u;
	Geo->Cylinders.QuadPart = (LONGLONG)cyls;
}

static VOID MacIdeProcessIrp(PIRP Irp) {
	PIO_STACK_LOCATION stack = IoGetCurrentIrpStackLocation(Irp);
	PDEVICE_OBJECT devObj = stack->DeviceObject;
	PMACIDE_DISK_EXT disk = NULL;
	PMACIDE_PART_EXT part = NULL;
	NTSTATUS status = STATUS_INVALID_DEVICE_REQUEST;
	ULONG_PTR info = 0;

	MacIdeResolveExt(devObj, &disk, &part);
	if (disk == NULL) {
		Irp->IoStatus.Status = STATUS_NO_SUCH_DEVICE;
		Irp->IoStatus.Information = 0;
		IoCompleteRequest(Irp, IO_NO_INCREMENT);
		return;
	}

	if (stack->MajorFunction == IRP_MJ_READ || stack->MajorFunction == IRP_MJ_WRITE) {
		BOOLEAN isWrite = (BOOLEAN)(stack->MajorFunction == IRP_MJ_WRITE);
		ULONG length = isWrite ? stack->Parameters.Write.Length : stack->Parameters.Read.Length;
		LARGE_INTEGER byteOff = isWrite ? stack->Parameters.Write.ByteOffset : stack->Parameters.Read.ByteOffset;
		ULONGLONG devLimit = (part != NULL)
			? (ULONGLONG)part->PartitionLength.QuadPart
			: (disk->SectorCount << MACIDE_SECTOR_SHIFT);
		ULONGLONG startOff = (part != NULL) ? (ULONGLONG)part->StartingOffset.QuadPart : 0ULL;

		if (length == 0) {
			status = STATUS_SUCCESS;
		} else if (byteOff.QuadPart < 0 ||
			(byteOff.LowPart & (MACIDE_SECTOR_SIZE - 1u)) != 0 ||
			(length & (MACIDE_SECTOR_SIZE - 1u)) != 0 ||
			(ULONGLONG)byteOff.QuadPart >= devLimit) {
			status = STATUS_INVALID_PARAMETER;
		} else {
			PVOID sysBuf = (Irp->MdlAddress != NULL)
				? MmGetSystemAddressForMdlSafe(Irp->MdlAddress, NormalPagePriority)
				: Irp->AssociatedIrp.SystemBuffer;
			if (sysBuf == NULL) {
				status = STATUS_INSUFFICIENT_RESOURCES;
			} else {
				ULONGLONG absOff;
				ULONGLONG startLba;
				ULONG numSectors;

				if ((ULONGLONG)byteOff.QuadPart + (ULONGLONG)length > devLimit) {
					length = (ULONG)(devLimit - (ULONGLONG)byteOff.QuadPart);
					length &= ~(MACIDE_SECTOR_SIZE - 1u);
				}
				absOff = startOff + (ULONGLONG)byteOff.QuadPart;
				startLba = absOff >> MACIDE_SECTOR_SHIFT;
				numSectors = length >> MACIDE_SECTOR_SHIFT;

				status = IdeReadWriteSectors(disk, startLba, numSectors, (PUCHAR)sysBuf, isWrite);
				// PIO writes have no FUA bit. Complete write-through IRPs only after the cache drains.
				if (NT_SUCCESS(status) && isWrite && (stack->Flags & SL_WRITE_THROUGH)) {
					status = IdeFlushCache(disk);
				}
				if (NT_SUCCESS(status)) {
					info = length;
					// Flush D-cache to I-cache on real G3/G4 after CPU PIO reads.
					if (!isWrite && Irp->MdlAddress != NULL) {
						KeFlushIoBuffers(Irp->MdlAddress, TRUE, FALSE);
					}
				} else {
					DbgPrint("[macide] hd%u %s fail lba=%lu cnt=%u st=%08x\n",
						disk->DiskNumber, isWrite ? "WR" : "RD",
						(ULONG)startLba, numSectors, status);
				}
			}
		}
	} else if (stack->MajorFunction == IRP_MJ_FLUSH_BUFFERS || stack->MajorFunction == IRP_MJ_SHUTDOWN) {
		status = IdeFlushCache(disk);
	} else if (stack->MajorFunction == IRP_MJ_DEVICE_CONTROL) {
		ULONG code = stack->Parameters.DeviceIoControl.IoControlCode;
		ULONG outLen = stack->Parameters.DeviceIoControl.OutputBufferLength;

		switch (code) {
		case IOCTL_MOUNTDEV_QUERY_DEVICE_NAME:
		case IOCTL_MOUNTDEV_QUERY_UNIQUE_ID:
			if (part != NULL) {
				status = MacVolumeQuery(code, Irp->AssociatedIrp.SystemBuffer, outLen, &info,
					disk->DiskNumber, part->PartitionNumber, disk->DiskSignature, &part->StartingOffset);
			}
			break;

		case IOCTL_DISK_CHECK_VERIFY:
		case IOCTL_STORAGE_CHECK_VERIFY:
		case IOCTL_STORAGE_CHECK_VERIFY2:
			if (outLen >= sizeof(ULONG) && Irp->AssociatedIrp.SystemBuffer != NULL) {
				*(PULONG)Irp->AssociatedIrp.SystemBuffer = 1u;
				info = sizeof(ULONG);
			}
			status = STATUS_SUCCESS;
			break;

		case IOCTL_DISK_IS_WRITABLE:
		case IOCTL_DISK_VERIFY:
		case IOCTL_VOLUME_ONLINE:
			status = STATUS_SUCCESS;
			break;

		case IOCTL_DISK_GET_DRIVE_GEOMETRY:
		case IOCTL_DISK_GET_MEDIA_TYPES:
		case IOCTL_STORAGE_GET_MEDIA_TYPES:
			if (outLen < sizeof(DISK_GEOMETRY)) {
				status = STATUS_BUFFER_TOO_SMALL;
			} else {
				MacIdeFillGeometry(disk, (PDISK_GEOMETRY)Irp->AssociatedIrp.SystemBuffer);
				info = sizeof(DISK_GEOMETRY);
				status = STATUS_SUCCESS;
			}
			break;

		case IOCTL_DISK_GET_DRIVE_GEOMETRY_EX:
			if (outLen < FIELD_OFFSET(DISK_GEOMETRY_EX, Data)) {
				status = STATUS_BUFFER_TOO_SMALL;
			} else {
				PDISK_GEOMETRY_EX gex = (PDISK_GEOMETRY_EX)Irp->AssociatedIrp.SystemBuffer;
				RtlZeroMemory(gex, FIELD_OFFSET(DISK_GEOMETRY_EX, Data));
				MacIdeFillGeometry(disk, &gex->Geometry);
				gex->DiskSize.QuadPart = (LONGLONG)(disk->SectorCount << MACIDE_SECTOR_SHIFT);
				info = FIELD_OFFSET(DISK_GEOMETRY_EX, Data);
				status = STATUS_SUCCESS;
			}
			break;

		case IOCTL_DISK_GET_LENGTH_INFO:
			if (outLen < sizeof(GET_LENGTH_INFORMATION)) {
				status = STATUS_BUFFER_TOO_SMALL;
			} else {
				PGET_LENGTH_INFORMATION li = (PGET_LENGTH_INFORMATION)Irp->AssociatedIrp.SystemBuffer;
				li->Length.QuadPart = (part != NULL)
					? part->PartitionLength.QuadPart
					: (LONGLONG)(disk->SectorCount << MACIDE_SECTOR_SHIFT);
				info = sizeof(GET_LENGTH_INFORMATION);
				status = STATUS_SUCCESS;
			}
			break;

		case IOCTL_DISK_GET_PARTITION_INFO:
			if (outLen < sizeof(PARTITION_INFORMATION)) {
				status = STATUS_BUFFER_TOO_SMALL;
			} else {
				PPARTITION_INFORMATION pi = (PPARTITION_INFORMATION)Irp->AssociatedIrp.SystemBuffer;
				RtlZeroMemory(pi, sizeof(*pi));
				if (part != NULL) {
					pi->StartingOffset = part->StartingOffset;
					pi->PartitionLength = part->PartitionLength;
					pi->HiddenSectors = part->HiddenSectors;
					pi->PartitionNumber = part->PartitionNumber;
					pi->PartitionType = part->PartitionType;
					pi->RecognizedPartition = part->RecognizedPartition;
				} else {
					pi->StartingOffset.QuadPart = 0;
					pi->PartitionLength.QuadPart = (LONGLONG)(disk->SectorCount << MACIDE_SECTOR_SHIFT);
					pi->PartitionNumber = 0;
				}
				info = sizeof(PARTITION_INFORMATION);
				status = STATUS_SUCCESS;
			}
			break;

		case IOCTL_DISK_GET_PARTITION_INFO_EX:
			if (outLen < sizeof(PARTITION_INFORMATION_EX)) {
				status = STATUS_BUFFER_TOO_SMALL;
			} else {
				PPARTITION_INFORMATION_EX pix = (PPARTITION_INFORMATION_EX)Irp->AssociatedIrp.SystemBuffer;
				RtlZeroMemory(pix, sizeof(*pix));
				pix->PartitionStyle = PARTITION_STYLE_MBR;
				if (part != NULL) {
					pix->StartingOffset = part->StartingOffset;
					pix->PartitionLength = part->PartitionLength;
					pix->PartitionNumber = part->PartitionNumber;
					pix->Mbr.PartitionType = part->PartitionType;
					pix->Mbr.RecognizedPartition = part->RecognizedPartition;
					pix->Mbr.HiddenSectors = part->HiddenSectors;
				} else {
					pix->StartingOffset.QuadPart = 0;
					pix->PartitionLength.QuadPart = (LONGLONG)(disk->SectorCount << MACIDE_SECTOR_SHIFT);
					pix->PartitionNumber = 0;
				}
				info = sizeof(PARTITION_INFORMATION_EX);
				status = STATUS_SUCCESS;
			}
			break;

		case IOCTL_DISK_GET_DRIVE_LAYOUT:
			{
				ULONG count = disk->PartitionCount;
				ULONG needed = FIELD_OFFSET(DRIVE_LAYOUT_INFORMATION, PartitionEntry) +
					((count > 0 ? count : 1u) * sizeof(PARTITION_INFORMATION));
				if (outLen < needed) {
					status = STATUS_BUFFER_TOO_SMALL;
				} else {
					PDRIVE_LAYOUT_INFORMATION dl = (PDRIVE_LAYOUT_INFORMATION)Irp->AssociatedIrp.SystemBuffer;
					ULONG i;
					RtlZeroMemory(dl, needed);
					dl->PartitionCount = count;
					dl->Signature = disk->DiskSignature;
					for (i = 0; i < count; i++) {
						PMACIDE_PART_EXT pe = disk->Partitions[i];
						if (pe != NULL) {
							dl->PartitionEntry[i].StartingOffset = pe->StartingOffset;
							dl->PartitionEntry[i].PartitionLength = pe->PartitionLength;
							dl->PartitionEntry[i].HiddenSectors = pe->HiddenSectors;
							dl->PartitionEntry[i].PartitionNumber = pe->PartitionNumber;
							dl->PartitionEntry[i].PartitionType = pe->PartitionType;
							dl->PartitionEntry[i].RecognizedPartition = pe->RecognizedPartition;
						}
					}
					info = needed;
					status = STATUS_SUCCESS;
				}
			}
			break;

		case IOCTL_STORAGE_GET_DEVICE_NUMBER:
			if (outLen < sizeof(STORAGE_DEVICE_NUMBER)) {
				status = STATUS_BUFFER_TOO_SMALL;
			} else {
				PSTORAGE_DEVICE_NUMBER sdn = (PSTORAGE_DEVICE_NUMBER)Irp->AssociatedIrp.SystemBuffer;
				sdn->DeviceType = FILE_DEVICE_DISK;
				sdn->DeviceNumber = disk->DiskNumber;
				sdn->PartitionNumber = (part != NULL) ? part->PartitionNumber : 0u;
				info = sizeof(STORAGE_DEVICE_NUMBER);
				status = STATUS_SUCCESS;
			}
			break;

		case IOCTL_VOLUME_GET_GPT_ATTRIBUTES:
			if (outLen < sizeof(VOLUME_GET_GPT_ATTRIBUTES_INFORMATION)) {
				status = STATUS_BUFFER_TOO_SMALL;
			} else {
				PVOLUME_GET_GPT_ATTRIBUTES_INFORMATION ga =
					(PVOLUME_GET_GPT_ATTRIBUTES_INFORMATION)Irp->AssociatedIrp.SystemBuffer;
				ga->GptAttributes = 0;
				info = sizeof(VOLUME_GET_GPT_ATTRIBUTES_INFORMATION);
				status = STATUS_SUCCESS;
			}
			break;

		default:
			status = STATUS_INVALID_DEVICE_REQUEST;
			break;
		}
	}

	Irp->IoStatus.Status = status;
	Irp->IoStatus.Information = info;
	IoCompleteRequest(Irp, NT_SUCCESS(status) ? IO_DISK_INCREMENT : IO_NO_INCREMENT);
}

static VOID MacIdeWorkerThread(PVOID Context) {
	(VOID)Context;

	// Prevent 100% CPU foreground apps from starving IDE disk I/O.
	KeSetPriorityThread(KeGetCurrentThread(), LOW_REALTIME_PRIORITY);

	while (!s_StopWorker) {
		KeWaitForSingleObject(&s_QueueEvent, Executive, KernelMode, FALSE, NULL);
		if (s_StopWorker) {
			break;
		}

		for (;;) {
			KIRQL oldIrql;
			PLIST_ENTRY entry = NULL;

			KeAcquireSpinLock(&s_QueueLock, &oldIrql);
			if (!IsListEmpty(&s_IrpQueue)) {
				entry = RemoveHeadList(&s_IrpQueue);
			}
			KeReleaseSpinLock(&s_QueueLock, oldIrql);

			if (entry == NULL) {
				break;
			}
			MacIdeProcessIrp(CONTAINING_RECORD(entry, IRP, Tail.Overlay.ListEntry));
		}
	}

	PsTerminateSystemThread(STATUS_SUCCESS);
}

static NTSTATUS MacIdeEnqueueIrp(PDEVICE_OBJECT DeviceObject, PIRP Irp) {
	KIRQL oldIrql;
	(VOID)DeviceObject;

	IoMarkIrpPending(Irp);
	KeAcquireSpinLock(&s_QueueLock, &oldIrql);
	InsertTailList(&s_IrpQueue, &Irp->Tail.Overlay.ListEntry);
	KeReleaseSpinLock(&s_QueueLock, oldIrql);
	KeSetEvent(&s_QueueEvent, IO_NO_INCREMENT, FALSE);
	return STATUS_PENDING;
}

static NTSTATUS MacIdeCreateClose(PDEVICE_OBJECT DeviceObject, PIRP Irp) {
	(VOID)DeviceObject;
	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = 0;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);
	return STATUS_SUCCESS;
}

static VOID MacIdeCreatePartitions(PDRIVER_OBJECT DriverObject, PMACIDE_DISK_EXT Disk) {
	PDRIVE_LAYOUT_INFORMATION layout = NULL;
	NTSTATUS st;
	ULONG i;

	st = IoReadPartitionTable(Disk->DeviceObject, MACIDE_SECTOR_SIZE, TRUE, &layout);
	if (!NT_SUCCESS(st) || layout == NULL) {
		DbgPrint("[macide] hd%u: IoReadPartitionTable st=%08x\n", Disk->DiskNumber, st);
		return;
	}

	Disk->DiskSignature = layout->Signature;
	for (i = 0; i < layout->PartitionCount && Disk->PartitionCount < MACIDE_MAX_PARTITIONS; i++) {
		PPARTITION_INFORMATION pi = &layout->PartitionEntry[i];
		ULONG partNum = i + 1u;
		CHAR nameBuf[64];
		STRING aName;
		UNICODE_STRING uName;
		PDEVICE_OBJECT partDev = NULL;
		PMACIDE_PART_EXT partExt;

		if (pi->PartitionLength.QuadPart == 0) {
			continue;
		}

		_snprintf(nameBuf, sizeof(nameBuf), "\\Device\\Harddisk%u\\Partition%u",
			Disk->DiskNumber, partNum);
		RtlInitString(&aName, nameBuf);
		if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&uName, &aName, TRUE))) {
			continue;
		}

		st = IoCreateDevice(
			DriverObject,
			sizeof(MACIDE_PART_EXT),
			&uName,
			FILE_DEVICE_DISK,
			0,
			FALSE,
			&partDev
			);
		RtlFreeUnicodeString(&uName);
		if (!NT_SUCCESS(st)) {
			continue;
		}

		partDev->Flags |= DO_DIRECT_IO;
		partDev->AlignmentRequirement = FILE_WORD_ALIGNMENT;
		partDev->StackSize = 1;

		partExt = (PMACIDE_PART_EXT)partDev->DeviceExtension;
		RtlZeroMemory(partExt, sizeof(*partExt));
		partExt->Signature = SIGNATURE_MACIDE_PART;
		partExt->DeviceObject = partDev;
		partExt->Disk = Disk;
		partExt->StartingOffset = pi->StartingOffset;
		partExt->PartitionLength = pi->PartitionLength;
		partExt->HiddenSectors = pi->HiddenSectors;
		partExt->PartitionNumber = partNum;
		partExt->PartitionType = pi->PartitionType;
		partExt->RecognizedPartition = pi->RecognizedPartition;

		partDev->Flags &= ~DO_DEVICE_INITIALIZING;
		Disk->Partitions[Disk->PartitionCount++] = partExt;

		IdeBootLog("[macide]   p%u: type=%02x off=%lu MB len=%lu MB\r\n",
			partNum,
			pi->PartitionType,
			(ULONG)(pi->StartingOffset.QuadPart >> 20),
			(ULONG)(pi->PartitionLength.QuadPart >> 20));
	}

	ExFreePool(layout);
}

static VOID MacIdeAttachDrive(PDRIVER_OBJECT DriverObject, PMACIDE_CHANNEL Chan, ULONG Unit) {
	USHORT id[256];
	ULONGLONG sectors;
	BOOLEAN useLba48 = FALSE;
	PCONFIGURATION_INFORMATION cfg;
	ULONG diskNum;
	CHAR nameBuf[64];
	STRING aName;
	UNICODE_STRING uName;
	OBJECT_ATTRIBUTES oa;
	HANDLE hDir = NULL;
	PDEVICE_OBJECT devObj = NULL;
	PMACIDE_DISK_EXT ext;
	NTSTATUS st;

	if (s_DiskCount >= MACIDE_MAX_DISKS) {
		return;
	}

	RtlZeroMemory(id, sizeof(id));
	if (!IdeIdentifyDrive(Chan, Unit, id)) {
		return;
	}

	// Reject ATAPI/non-ATA responses (bit 15 of word 0 set).
	if ((id[0] & 0x8000u) != 0) {
		return;
	}

	sectors = (ULONGLONG)id[60] | ((ULONGLONG)id[61] << 16);
	if ((id[83] & 0x0400u) != 0) {
		ULONGLONG lba48 = (ULONGLONG)id[100]
			| ((ULONGLONG)id[101] << 16)
			| ((ULONGLONG)id[102] << 32)
			| ((ULONGLONG)id[103] << 48);
		if (lba48 > sectors) {
			sectors = lba48;
			useLba48 = TRUE;
		}
	}
	if (sectors == 0) {
		return;
	}

	cfg = IoGetConfigurationInformation();
	diskNum = cfg->DiskCount;

	_snprintf(nameBuf, sizeof(nameBuf), "\\Device\\Harddisk%u", diskNum);
	RtlInitString(&aName, nameBuf);
	if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&uName, &aName, TRUE))) {
		return;
	}
	InitializeObjectAttributes(&oa, &uName, OBJ_CASE_INSENSITIVE | OBJ_PERMANENT, NULL, NULL);
	st = ZwCreateDirectoryObject(&hDir, DIRECTORY_ALL_ACCESS, &oa);
	RtlFreeUnicodeString(&uName);
	if (!NT_SUCCESS(st)) {
		return;
	}

	_snprintf(nameBuf, sizeof(nameBuf), "\\Device\\Harddisk%u\\Partition0", diskNum);
	RtlInitString(&aName, nameBuf);
	if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&uName, &aName, TRUE))) {
		ZwMakeTemporaryObject(hDir);
		ZwClose(hDir);
		return;
	}

	st = IoCreateDevice(
		DriverObject,
		sizeof(MACIDE_DISK_EXT),
		&uName,
		FILE_DEVICE_DISK,
		0,
		FALSE,
		&devObj
		);
	RtlFreeUnicodeString(&uName);
	if (!NT_SUCCESS(st)) {
		ZwMakeTemporaryObject(hDir);
		ZwClose(hDir);
		return;
	}
	ZwClose(hDir);

	devObj->Flags |= DO_DIRECT_IO;
	devObj->AlignmentRequirement = FILE_WORD_ALIGNMENT;
	devObj->StackSize = 1;

	ext = (PMACIDE_DISK_EXT)devObj->DeviceExtension;
	RtlZeroMemory(ext, sizeof(*ext));
	ext->Signature = SIGNATURE_MACIDE_DISK;
	ext->DeviceObject = devObj;
	ext->Channel = Chan;
	ext->Unit = Unit;
	ext->DiskNumber = diskNum;
	ext->SectorCount = sectors;
	ext->UseLba48 = useLba48;
	IdeExtractModel(id, ext->Model);

	devObj->Flags &= ~DO_DEVICE_INITIALIZING;
	cfg->DiskCount++;
	s_Disks[s_DiskCount++] = ext;

	IdeBootLog("[macide] hd%u ch%u.%u: \"%s\" (%lu MB, %s)\r\n",
		diskNum, Chan->Index, Unit, ext->Model,
		(ULONG)(sectors >> 11), useLba48 ? "LBA48" : "LBA28");

	MacIdeCreatePartitions(DriverObject, ext);
	IdeBootLog("[macide] hd%u: sig=%08x parts=%u\r\n",
		diskNum, ext->DiskSignature, ext->PartitionCount);
}

static VOID MacIdeAddChannel(ULONG PhysBase) {
	PHYSICAL_ADDRESS pa;
	PUCHAR va;
	PMACIDE_CHANNEL chan;

	if (s_ChannelCount >= MACIDE_MAX_CHANNELS) {
		return;
	}
	pa.QuadPart = (LONGLONG)PhysBase;
	va = (PUCHAR)MmMapIoSpace(pa, PAGE_SIZE, MmNonCached);
	if (va == NULL) {
		return;
	}

	chan = &s_Channels[s_ChannelCount];
	chan->MmioBase = va;
	chan->MmioPhys = PhysBase;
	chan->Index = s_ChannelCount;
	chan->SelectedUnit = -1;
	s_ChannelCount++;
}

static VOID MacIdeDiscoverChannels(VOID) {
	ULONG macIoPhys = MACIO_DEFAULT_PHYS;
	ULONG ata6Bases[2] = { 0, 0 };
	ULONG ata6Count = 0;
	ULONG bus, dev, func, i;

	// Locate KeyLargo/Pangea/Intrepid Mac-IO and optional Kauai/U2 ATA-6 on PCI.
	for (bus = 0; bus < 8u; bus++) {
		for (dev = 0; dev < PCI_MAX_DEVICES; dev++) {
			ULONG maxFunc = 1u;
			for (func = 0; func < maxFunc; func++) {
				PCI_SLOT_NUMBER slot;
				PCI_COMMON_CONFIG cfg;
				ULONG ret;

				slot.u.AsULONG = 0;
				slot.u.bits.DeviceNumber = dev;
				slot.u.bits.FunctionNumber = func;

				RtlZeroMemory(&cfg, sizeof(cfg));
				ret = HalGetBusDataByOffset(PCIConfiguration, bus, slot.u.AsULONG, &cfg, 0, PCI_COMMON_HDR_LENGTH);
				if (ret == 0) {
					dev = PCI_MAX_DEVICES;
					break;
				}
				if (ret < PCI_COMMON_HDR_LENGTH || cfg.VendorID == PCI_INVALID_VENDORID) {
					if (func == 0) break;
					continue;
				}
				if (func == 0 && (cfg.HeaderType & 0x80u) != 0) {
					maxFunc = PCI_MAX_FUNCTION;
				}

				if (cfg.VendorID == 0x106Bu) {
					ULONG bar0 = cfg.u.type0.BaseAddresses[0] & ~0xFu;
					if (bar0 != 0 && (cfg.DeviceID == 0x0022u || cfg.DeviceID == 0x0025u || cfg.DeviceID == 0x003Eu)) {
						macIoPhys = bar0;
					} else if (bar0 != 0 && ata6Count < 2u &&
						(cfg.DeviceID == 0x0033u || cfg.DeviceID == 0x003Bu || cfg.DeviceID == 0x0043u)) {
						ata6Bases[ata6Count++] = bar0;
					}
				}
			}
		}
	}

	for (i = 0; i < MACIO_IDE_CHANNELS; i++) {
		MacIdeAddChannel(macIoPhys + MACIO_IDE_OFFSET + i * MACIO_IDE_STRIDE);
	}

	for (i = 0; i < ata6Count; i++) {
		PHYSICAL_ADDRESS ctlPa;
		PVOID ctlVa;
		ctlPa.QuadPart = (LONGLONG)ata6Bases[i];
		ctlVa = MmMapIoSpace(ctlPa, PAGE_SIZE, MmNonCached);
		if (ctlVa != NULL) {
			MmioWrite32L(ctlVa, 7u);
			MmUnmapIoSpace(ctlVa, PAGE_SIZE);
		}
		MacIdeAddChannel(ata6Bases[i] + ATA6_IDE_OFFSET);
	}
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
	HANDLE hThread = NULL;
	NTSTATUS st;
	ULONG ch, unit;

	(VOID)RegistryPath;

	KeInitializeSpinLock(&s_QueueLock);
	InitializeListHead(&s_IrpQueue);
	KeInitializeEvent(&s_QueueEvent, SynchronizationEvent, FALSE);

	DriverObject->MajorFunction[IRP_MJ_CREATE] = MacIdeCreateClose;
	DriverObject->MajorFunction[IRP_MJ_CLOSE] = MacIdeCreateClose;
	DriverObject->MajorFunction[IRP_MJ_READ] = MacIdeEnqueueIrp;
	DriverObject->MajorFunction[IRP_MJ_WRITE] = MacIdeEnqueueIrp;
	DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = MacIdeEnqueueIrp;
	DriverObject->MajorFunction[IRP_MJ_FLUSH_BUFFERS] = MacIdeEnqueueIrp;
	DriverObject->MajorFunction[IRP_MJ_SHUTDOWN] = MacIdeEnqueueIrp;

	// Start the I/O worker before IoReadPartitionTable sends synchronous read IRPs.
	st = PsCreateSystemThread(&hThread, THREAD_ALL_ACCESS, NULL, NULL, NULL, MacIdeWorkerThread, NULL);
	if (!NT_SUCCESS(st)) {
		DbgPrint("[macide] PsCreateSystemThread failed (%08x)\n", st);
		return st;
	}
	ObReferenceObjectByHandle(hThread, THREAD_ALL_ACCESS, NULL, KernelMode, &s_WorkerThread, NULL);
	ZwClose(hThread);

	MacIdeDiscoverChannels();
	for (ch = 0; ch < s_ChannelCount; ch++) {
		for (unit = 0; unit < 2u; unit++) {
			MacIdeAttachDrive(DriverObject, &s_Channels[ch], unit);
		}
	}

	IdeBootLog("[macide] ready: %u ch, %u disk(s)\r\n", s_ChannelCount, s_DiskCount);
	return STATUS_SUCCESS;
}
