/* Native BootExecute test. "stortest" tests C:; "stortest D:" selects D:.
 * Boot 1 creates a file without replacing anything. Boot 2 verifies its
 * contents and mount identity before removing it. No Win32 dependency. */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <mountdev.h>
#include <stdio.h>

#define TEST_FILE L"PowerXP-stortest.bin"
#define TEMP_FILE L"PowerXP-stortest.tmp"

typedef struct {
	WCHAR Letter;
	WCHAR Volume[49];  /* \??\Volume{GUID} and a terminator */
	UCHAR Id[12];      /* MBR disk signature + 64-bit partition offset */
	UCHAR Pattern[8193];
} TEST_DATA;

static TEST_DATA expected;
static UCHAR actual[sizeof(TEST_DATA) + 1];

static VOID Log(PCWSTR format, ...)
{
	WCHAR buffer[192];
	UNICODE_STRING line;
	va_list args;
	va_start(args, format);
	_vsnwprintf(buffer, RTL_NUMBER_OF(buffer) - 1, format, args);
	va_end(args);
	buffer[RTL_NUMBER_OF(buffer) - 1] = 0;
	RtlInitUnicodeString(&line, buffer);
	NtDisplayString(&line);
}

static VOID Check(PCWSTR step, NTSTATUS status)
{
	if (!NT_SUCCESS(status)) {
		Log(L"[stortest] FAIL %s 0x%08lx\n", step, status);
		NtTerminateProcess(NtCurrentProcess(), status);
	}
}

static VOID Require(PCWSTR step, BOOLEAN ok)
{
	if (!ok)
		Check(step, STATUS_DATA_ERROR);
}

static NTSTATUS Open(PHANDLE handle, PCWSTR path, ACCESS_MASK access, ULONG disposition)
{
	UNICODE_STRING name;
	OBJECT_ATTRIBUTES attrs;
	IO_STATUS_BLOCK io;
	RtlInitUnicodeString(&name, path);
	InitializeObjectAttributes(&attrs, &name, OBJ_CASE_INSENSITIVE, NULL, NULL);
	return NtCreateFile(handle, access | SYNCHRONIZE, &attrs, &io, NULL, FILE_ATTRIBUTE_NORMAL,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, disposition,
		FILE_SYNCHRONOUS_IO_NONALERT | FILE_NON_DIRECTORY_FILE |
		(disposition == FILE_CREATE ? FILE_WRITE_THROUGH : 0), NULL, 0);
}

/* Query by the mounted device's ID so an unrelated volume cannot supply
 * a missing drive letter or GUID. Both entries must be in the database. */
static VOID CheckMountPoints(HANDLE volume)
{
	struct {
		MOUNTDEV_UNIQUE_ID Value;
		UCHAR Tail[12];
	} id;
	struct {
		MOUNTMGR_MOUNT_POINT Point;
		UCHAR Id[12];
	} query = {0};
	static union {
		MOUNTMGR_MOUNT_POINTS Points;
		UCHAR Bytes[4096];
	} result;
	HANDLE manager;
	IO_STATUS_BLOCK io;
	ULONG i, size;
	BOOLEAN foundLetter = FALSE;
	PMOUNTMGR_MOUNT_POINTS points = &result.Points;

	Check(L"device ID", NtDeviceIoControlFile(volume, NULL, NULL, NULL, &io,
		IOCTL_MOUNTDEV_QUERY_UNIQUE_ID, NULL, 0, &id, sizeof(id)));
	Require(L"MBR ID size", id.Value.UniqueIdLength == sizeof(query.Id) &&
		io.Information >= FIELD_OFFSET(MOUNTDEV_UNIQUE_ID, UniqueId) + sizeof(query.Id));
	RtlCopyMemory(expected.Id, id.Value.UniqueId, sizeof(expected.Id));
	query.Point.UniqueIdOffset = FIELD_OFFSET(typeof(query), Id);
	query.Point.UniqueIdLength = sizeof(query.Id);
	RtlCopyMemory(query.Id, expected.Id, sizeof(query.Id));

	Check(L"open MountMgr", Open(&manager, MOUNTMGR_DEVICE_NAME, FILE_READ_DATA, FILE_OPEN));
	Check(L"query points", NtDeviceIoControlFile(manager, NULL, NULL, NULL, &io,
		IOCTL_MOUNTMGR_QUERY_POINTS, &query, sizeof(query), &result, sizeof(result)));
	NtClose(manager);
	size = points->Size;
	Require(L"mount table size", size == io.Information && size <= sizeof(result) &&
		size >= FIELD_OFFSET(MOUNTMGR_MOUNT_POINTS, MountPoints) &&
		points->NumberOfMountPoints <= (size - FIELD_OFFSET(MOUNTMGR_MOUNT_POINTS, MountPoints)) /
			sizeof(MOUNTMGR_MOUNT_POINT));
	for (i = 0; i < points->NumberOfMountPoints; i++) {
		PMOUNTMGR_MOUNT_POINT point = &points->MountPoints[i];
		UNICODE_STRING link;
		ULONG offset = point->SymbolicLinkNameOffset;
		Require(L"link bounds", !(offset & 1) && offset <= size &&
			point->SymbolicLinkNameLength <= size - offset);
		link.Buffer = (PWSTR)(result.Bytes + offset);
		link.MaximumLength = link.Length = point->SymbolicLinkNameLength;
		if (point->UniqueIdLength != sizeof(expected.Id) || point->UniqueIdOffset > size ||
			sizeof(expected.Id) > size - point->UniqueIdOffset ||
			!RtlEqualMemory(result.Bytes + point->UniqueIdOffset, expected.Id, sizeof(expected.Id)))
			continue;
		if (MOUNTMGR_IS_DRIVE_LETTER(&link) && link.Buffer[12] == expected.Letter)
			foundLetter = TRUE;
		if (MOUNTMGR_IS_NT_VOLUME_NAME(&link))
			RtlCopyMemory(expected.Volume, link.Buffer, link.Length);
	}
	Require(L"missing drive letter", foundLetter);
	Require(L"missing volume GUID", expected.Volume[0] != 0);
	Log(L"[stortest] MountMgr %c: %s ID=%lu bytes\n", expected.Letter, expected.Volume,
		(ULONG)sizeof(expected.Id));
}

static VOID CheckVolume(VOID)
{
	WCHAR path[] = L"\\??\\C:";
	HANDLE volume;
	IO_STATUS_BLOCK io;
	NTFS_VOLUME_DATA_BUFFER data;
	path[4] = expected.Letter;
	Check(L"open volume", Open(&volume, path, FILE_READ_DATA, FILE_OPEN));
	CheckMountPoints(volume);
	Check(L"NTFS volume data", NtFsControlFile(volume, NULL, NULL, NULL, &io,
		FSCTL_GET_NTFS_VOLUME_DATA, NULL, 0, &data, sizeof(data)));
	Require(L"NTFS geometry", io.Information == sizeof(data) && data.BytesPerSector &&
		data.BytesPerCluster >= data.BytesPerSector && data.MftValidDataLength.QuadPart > 0);
	Log(L"[stortest] NTFS cluster=%lu record=%lu\n", data.BytesPerCluster, data.BytesPerFileRecordSegment);
	NtClose(volume);
}

static VOID Seed(VOID)
{
	WCHAR temp[] = L"\\??\\C:\\" TEMP_FILE;
	struct {
		FILE_RENAME_INFORMATION Info;
		WCHAR Tail[RTL_NUMBER_OF(TEST_FILE)];
	} rename = {0};
	HANDLE file;
	IO_STATUS_BLOCK io;
	temp[4] = expected.Letter;
	Check(L"create temp", Open(&file, temp, FILE_WRITE_DATA | DELETE, FILE_CREATE));
	Check(L"write", NtWriteFile(file, NULL, NULL, NULL, &io, &expected, sizeof(expected), NULL, NULL));
	Require(L"short write", io.Information == sizeof(expected));
	Check(L"flush", NtFlushBuffersFile(file, &io));
	rename.Info.FileNameLength = sizeof(TEST_FILE) - sizeof(WCHAR);
	RtlCopyMemory(rename.Info.FileName, TEST_FILE, rename.Info.FileNameLength);
	Check(L"rename", NtSetInformationFile(file, &io, &rename, sizeof(rename), FileRenameInformation));
	Check(L"flush rename", NtFlushBuffersFile(file, &io));
	Check(L"close", NtClose(file));
}

VOID NtProcessStartup(PPEB peb)
{
	UNICODE_STRING command = peb->ProcessParameters->CommandLine;
	ULONG i, n = command.Length / sizeof(WCHAR);
	WCHAR path[96];
	IO_STATUS_BLOCK io;
	HANDLE file;
	NTSTATUS status;
	BOOLEAN seeded;
	FILE_DISPOSITION_INFORMATION remove = {TRUE};

	expected.Letter = L'C';
	for (i = 0; i < n && command.Buffer[i] != L' '; i++) {}
	if (i < n) {
		Require(L"expected a drive letter", i + 3 == n && command.Buffer[i+2] == L':');
		expected.Letter = RtlUpcaseUnicodeChar(command.Buffer[i+1]);
		Require(L"invalid drive", expected.Letter >= L'A' && expected.Letter <= L'Z');
	}
	Log(L"[stortest] checking %c:\n", expected.Letter);
	CheckVolume();
	for (i = 0; i < sizeof(expected.Pattern); i++)
		expected.Pattern[i] = (UCHAR)(i * 31 + (i >> 8));

	/* Read via the GUID path, after creating and renaming via the drive letter. */
	_snwprintf(path, RTL_NUMBER_OF(path), L"%s\\" TEST_FILE, expected.Volume);
	status = Open(&file, path, FILE_READ_DATA | DELETE, FILE_OPEN);
	seeded = status == STATUS_OBJECT_NAME_NOT_FOUND;
	if (seeded) {
		Seed();
		status = Open(&file, path, FILE_READ_DATA, FILE_OPEN);
	}
	Check(L"open by GUID", status);
	Check(L"read", NtReadFile(file, NULL, NULL, NULL, &io, actual, sizeof(actual), NULL, NULL));
	Require(L"payload or mount identity changed", io.Information == sizeof(expected) &&
		RtlEqualMemory(actual, &expected, sizeof(expected)));
	if (!seeded)
		Check(L"delete", NtSetInformationFile(file, &io, &remove, sizeof(remove), FileDispositionInformation));
	Check(L"close", NtClose(file));
	Log(L"[stortest] PASS %s\n", seeded ? L"seeded" : L"verified");
	NtTerminateProcess(NtCurrentProcess(), STATUS_SUCCESS);
}
