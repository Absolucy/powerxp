// Mount Manager queries for the legacy Mac99 partition devices.
#pragma once

#include <mountdev.h>
#include <stdio.h>

static NTSTATUS MacVolumeQuery(
	ULONG Code, PVOID Buffer, ULONG Length, PULONG_PTR Information,
	ULONG Disk, ULONG Partition, ULONG Signature, PLARGE_INTEGER Offset)
{
	WCHAR name[64];
	UCHAR id[12];
	PVOID value;
	USHORT size;
	PMOUNTDEV_NAME reply = Buffer;
	ULONG header = FIELD_OFFSET(MOUNTDEV_NAME, Name);

	// Both IOCTLs return a USHORT byte count followed by that many bytes.
	C_ASSERT(FIELD_OFFSET(MOUNTDEV_NAME, Name) == FIELD_OFFSET(MOUNTDEV_UNIQUE_ID, UniqueId));
	*Information = 0;
	if (Length < header) {
		return STATUS_BUFFER_TOO_SMALL;
	}

	if (Code == IOCTL_MOUNTDEV_QUERY_UNIQUE_ID && Signature != 0) {
		// XP's MBR identity is the little-endian disk signature and byte offset.
		// Neither the output buffer nor the offset field is 8-byte aligned.
		RtlCopyMemory(id, &Signature, sizeof(Signature));
		RtlCopyMemory(id + sizeof(Signature), Offset, sizeof(*Offset));
		value = id;
		size = sizeof(id);
	} else {
		// Unsigned media only have a device identity for the current enumeration.
		size = (USHORT)(swprintf(name, L"\\Device\\Harddisk%u\\Partition%u",
			Disk, Partition) * sizeof(WCHAR));
		value = name;
	}

	reply->NameLength = size;
	*Information = header;
	if (Length < header + size) {
		return STATUS_BUFFER_OVERFLOW;
	}
	RtlCopyMemory(reply->Name, value, size);
	*Information += size;
	return STATUS_SUCCESS;
}
