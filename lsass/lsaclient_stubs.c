/* Local named-pipe user session key for lsaclient.dll (matches userkey.c LocalSessionKey). */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>

/* The Win32 wrapper in security.c normally links this from eventapi.c. */
ULONG BaseSetLastNTError(NTSTATUS status)
{
	ULONG error = RtlNtStatusToDosError(status);
	SetLastError(error);
	return error;
}

NTSTATUS WINAPI
SystemFunction028(PVOID Handle, PVOID SessionKey)
{
	static const UCHAR localKey[16] = "SystemLibraryDTC";
	(void)Handle;
	if (!SessionKey)
		return STATUS_INVALID_PARAMETER;
	RtlCopyMemory(SessionKey, localKey, sizeof(localKey));
	return STATUS_LOCAL_USER_SESSION_KEY;
}
