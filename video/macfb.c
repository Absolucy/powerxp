/*
 * Mac99 32bpp linear framebuffer video device driver (macfb.sys) for XP SP1 PPC.
 * Exposes \Device\Video0 directly from the ARC RUNTIME_BLOCK framebuffer so
 * framebuf.dll + win32k.sys work identically on QEMU Mac99, iMac G3, and Sawtooth G4.
 */

#include <ntos.h>
#include <inbv.h>
#include <ntddvdeo.h>
#include <runtime.h>

typedef struct _MACFB_EXT {
	PVOID FbVa;
	PHYSICAL_ADDRESS FbPhys;
	ULONG FbLength;
	ULONG Width;
	ULONG Height;
	ULONG Stride;
} MACFB_EXT, *PMACFB_EXT;

static VOID
MacfbFillModeInfo(
	IN PMACFB_EXT Ext,
	OUT PVIDEO_MODE_INFORMATION Info
	)
{
	RtlZeroMemory(Info, sizeof(*Info));
	Info->Length = sizeof(*Info);
	Info->ModeIndex = 0;
	Info->VisScreenWidth = Ext->Width;
	Info->VisScreenHeight = Ext->Height;
	Info->ScreenStride = Ext->Stride;
	Info->NumberOfPlanes = 1;
	Info->BitsPerPlane = 32;
	Info->Frequency = 60;
	Info->XMillimeter = 320;
	Info->YMillimeter = 240;
	Info->NumberRedBits = 8;
	Info->NumberGreenBits = 8;
	Info->NumberBlueBits = 8;
	Info->RedMask = 0x00FF0000u;
	Info->GreenMask = 0x0000FF00u;
	Info->BlueMask = 0x000000FFu;
	Info->AttributeFlags = VIDEO_MODE_COLOR | VIDEO_MODE_GRAPHICS;
	Info->VideoMemoryBitmapWidth = Ext->Width;
	Info->VideoMemoryBitmapHeight = Ext->Height;
}

static NTSTATUS
MacfbCreateClose(
	IN PDEVICE_OBJECT DeviceObject,
	IN PIRP Irp
	)
{
	UNREFERENCED_PARAMETER(DeviceObject);
	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = 0;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);
	return STATUS_SUCCESS;
}

static NTSTATUS
MacfbDeviceControl(
	IN PDEVICE_OBJECT DeviceObject,
	IN PIRP Irp
	)
{
	PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(Irp);
	PMACFB_EXT ext = (PMACFB_EXT)DeviceObject->DeviceExtension;
	PVOID buf = Irp->AssociatedIrp.SystemBuffer;
	ULONG outLen = irpSp->Parameters.DeviceIoControl.OutputBufferLength;
	NTSTATUS status = STATUS_SUCCESS;
	ULONG_PTR info = 0;

	switch (irpSp->Parameters.DeviceIoControl.IoControlCode) {
	case IOCTL_VIDEO_INIT_WIN32K_CALLBACKS:
		if (outLen < sizeof(VIDEO_WIN32K_CALLBACKS) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_WIN32K_CALLBACKS cb = (PVIDEO_WIN32K_CALLBACKS)buf;
			cb->bACPI = FALSE;
			cb->pPhysDeviceObject = NULL;
			cb->DualviewFlags = 0;
			info = sizeof(VIDEO_WIN32K_CALLBACKS);
		}
		break;

	case IOCTL_VIDEO_USE_DEVICE_IN_SESSION:
		if (outLen >= sizeof(VIDEO_DEVICE_SESSION_STATUS) && buf != NULL) {
			PVIDEO_DEVICE_SESSION_STATUS st = (PVIDEO_DEVICE_SESSION_STATUS)buf;
			st->bSuccess = TRUE;
			info = sizeof(VIDEO_DEVICE_SESSION_STATUS);
		}
		break;

	case IOCTL_VIDEO_QUERY_NUM_AVAIL_MODES:
		if (outLen < sizeof(VIDEO_NUM_MODES) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_NUM_MODES nm = (PVIDEO_NUM_MODES)buf;
			nm->NumModes = 1;
			nm->ModeInformationLength = sizeof(VIDEO_MODE_INFORMATION);
			info = sizeof(VIDEO_NUM_MODES);
		}
		break;

	case IOCTL_VIDEO_QUERY_AVAIL_MODES:
	case IOCTL_VIDEO_QUERY_CURRENT_MODE:
		if (outLen < sizeof(VIDEO_MODE_INFORMATION) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			MacfbFillModeInfo(ext, (PVIDEO_MODE_INFORMATION)buf);
			info = sizeof(VIDEO_MODE_INFORMATION);
		}
		break;

	case IOCTL_VIDEO_SET_CURRENT_MODE:
		/* Hand display ownership from bootvid to win32k so boot prints never scribble over GUI. */
		InbvNotifyDisplayOwnershipLost(NULL);
		if (outLen >= sizeof(ULONG) && buf != NULL) {
			*(PULONG)buf = 0;
			info = sizeof(ULONG);
		}
		break;

	case IOCTL_VIDEO_MAP_VIDEO_MEMORY:
		if (outLen < sizeof(VIDEO_MEMORY_INFORMATION) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_MEMORY_INFORMATION vmi = (PVIDEO_MEMORY_INFORMATION)buf;
			vmi->VideoRamBase = ext->FbVa;
			vmi->VideoRamLength = ext->FbLength;
			vmi->FrameBufferBase = ext->FbVa;
			vmi->FrameBufferLength = ext->FbLength;
			info = sizeof(VIDEO_MEMORY_INFORMATION);
		}
		break;

	case IOCTL_VIDEO_UNMAP_VIDEO_MEMORY:
	case IOCTL_VIDEO_RESET_DEVICE:
		break;

	default:
		status = STATUS_NOT_IMPLEMENTED;
		break;
	}

	Irp->IoStatus.Status = status;
	Irp->IoStatus.Information = info;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);
	return status;
}

static NTSTATUS
MacfbRegisterDeviceMap(
	VOID
	)
{
	static WCHAR regPath[] = L"\\Registry\\Machine\\System\\CurrentControlSet\\Services\\macfb\\Device0";
	ULONG maxObj = 0;
	NTSTATUS st;

	st = RtlCreateRegistryKey(RTL_REGISTRY_DEVICEMAP, L"VIDEO");
	if (!NT_SUCCESS(st)) {
		return st;
	}
	RtlWriteRegistryValue(
		RTL_REGISTRY_DEVICEMAP,
		L"VIDEO",
		L"MaxObjectNumber",
		REG_DWORD,
		&maxObj,
		sizeof(maxObj)
	);
	RtlWriteRegistryValue(
		RTL_REGISTRY_DEVICEMAP,
		L"VIDEO",
		L"\\Device\\Video0",
		REG_SZ,
		regPath,
		sizeof(regPath)
	);
	return STATUS_SUCCESS;
}

NTSTATUS
DriverEntry(
	IN PDRIVER_OBJECT DriverObject,
	IN PUNICODE_STRING RegistryPath
	)
{
	PFRAME_BUFFER fb;
	PDEVICE_OBJECT devObj = NULL;
	PMACFB_EXT ext;
	UNICODE_STRING devName;
	PHYSICAL_ADDRESS phys;
	PVOID va;
	NTSTATUS st;

	UNREFERENCED_PARAMETER(RegistryPath);

	fb = (PFRAME_BUFFER)RUNTIME_BLOCK[RUNTIME_FRAME_BUFFER];
	if (fb == NULL || fb->PointerArc == 0u || fb->Length == 0u) {
		DbgPrint("[macfb] no ARC RUNTIME_FRAME_BUFFER found\n");
		return STATUS_DEVICE_DOES_NOT_EXIST;
	}

	phys.QuadPart = (LONGLONG)(ULONG)fb->PointerArc;
	va = MmMapIoSpace(phys, fb->Length, MmNonCached);
	if (va == NULL) {
		DbgPrint("[macfb] MmMapIoSpace failed phys=%08lx len=%lu\n",
			(ULONG)fb->PointerArc, (ULONG)fb->Length);
		return STATUS_INSUFFICIENT_RESOURCES;
	}

	RtlInitUnicodeString(&devName, L"\\Device\\Video0");
	st = IoCreateDevice(
		DriverObject,
		sizeof(MACFB_EXT),
		&devName,
		FILE_DEVICE_VIDEO,
		0,
		FALSE,
		&devObj
	);
	if (!NT_SUCCESS(st)) {
		MmUnmapIoSpace(va, fb->Length);
		if (st == STATUS_OBJECT_NAME_COLLISION) {
			DbgPrint("[macfb] \\Device\\Video0 already claimed, skipping\n");
			return STATUS_DEVICE_DOES_NOT_EXIST;
		}
		return st;
	}

	ext = (PMACFB_EXT)devObj->DeviceExtension;
	ext->FbVa = va;
	ext->FbPhys = phys;
	ext->FbLength = fb->Length;
	ext->Width = fb->Width;
	ext->Height = fb->Height;
	ext->Stride = fb->Stride;

	devObj->Flags |= DO_BUFFERED_IO;
	devObj->Flags &= ~DO_DEVICE_INITIALIZING;

	DriverObject->MajorFunction[IRP_MJ_CREATE] = MacfbCreateClose;
	DriverObject->MajorFunction[IRP_MJ_CLOSE] = MacfbCreateClose;
	DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = MacfbDeviceControl;

	st = MacfbRegisterDeviceMap();
	DbgPrint("[macfb] DriverEntry ready: %lux%lu stride=%lu phys=%08lx va=%p devmap=0x%08lx\n",
		ext->Width, ext->Height, ext->Stride, (ULONG)fb->PointerArc, ext->FbVa, st);
	return STATUS_SUCCESS;
}
