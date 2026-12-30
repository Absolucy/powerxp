/*
 * Minimal real-syscall advapi32.dll for Windows XP SP1 PowerPC bring-up.
 * Implements Win32 Registry, Token, SID, ACL, Security Descriptor, and
 * Impersonation APIs directly on top of ntdll.dll and kernel32.dll,
 * without pulling in rpcrt4/secur32/crypt32/winspool.
 */

#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <ntddksec.h>

#ifndef RTL_ENCRYPT_OPTION_CROSS_PROCESS
#define RTL_ENCRYPT_OPTION_CROSS_PROCESS 0x01
#define RTL_ENCRYPT_OPTION_SAME_LOGON    0x02
#endif

static HANDLE g_KsecDevice = NULL;

static HANDLE
AdvGetKsecDevice(VOID)
{
	UNICODE_STRING name;
	OBJECT_ATTRIBUTES oa;
	IO_STATUS_BLOCK iosb;
	HANDLE hFile = g_KsecDevice;
	NTSTATUS st;

	if (hFile)
		return hFile;

	RtlInitUnicodeString(&name, DD_KSEC_DEVICE_NAME_U);
	InitializeObjectAttributes(&oa, &name, 0, NULL, NULL);
	st = NtOpenFile(
		&hFile,
		SYNCHRONIZE | FILE_READ_DATA,
		&oa,
		&iosb,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		FILE_SYNCHRONOUS_IO_ALERT
	);
	if (!NT_SUCCESS(st))
		return NULL;

	if (InterlockedCompareExchange((LONG *)&g_KsecDevice, (LONG)hFile, 0) != 0) {
		NtClose(hFile);
		return g_KsecDevice;
	}
	return hFile;
}

BOOL
WINAPI
DllMain(
	HINSTANCE Instance,
	DWORD Reason,
	LPVOID Reserved
	)
{
	UNREFERENCED_PARAMETER(Instance);
	if (Reason == DLL_PROCESS_DETACH && !Reserved && g_KsecDevice) {
		HANDLE h = (HANDLE)InterlockedExchange((LONG *)&g_KsecDevice, 0);
		if (h)
			NtClose(h);
	}
	return TRUE;
}

static NTSTATUS
AdvOpenPredefinedKey(
	HKEY Key,
	ACCESS_MASK Access,
	PHANDLE OutHandle,
	PBOOLEAN NeedClose
	)
{
	UNICODE_STRING path;
	OBJECT_ATTRIBUTES oa;

	*NeedClose = FALSE;
	if (((ULONG_PTR)Key & 0x80000000UL) == 0) {
		*OutHandle = (HANDLE)Key;
		return STATUS_SUCCESS;
	}

	if (Key == HKEY_CURRENT_USER) {
		NTSTATUS st = RtlOpenCurrentUser(Access, OutHandle);
		if (NT_SUCCESS(st)) {
			*NeedClose = TRUE;
			return st;
		}
		RtlInitUnicodeString(&path, L"\\Registry\\User\\.DEFAULT");
	} else if (Key == HKEY_LOCAL_MACHINE) {
		RtlInitUnicodeString(&path, L"\\Registry\\Machine");
	} else if (Key == HKEY_USERS) {
		RtlInitUnicodeString(&path, L"\\Registry\\User");
	} else if (Key == HKEY_CLASSES_ROOT) {
		RtlInitUnicodeString(&path, L"\\Registry\\Machine\\Software\\Classes");
	} else if (Key == HKEY_CURRENT_CONFIG) {
		RtlInitUnicodeString(&path, L"\\Registry\\Machine\\System\\CurrentControlSet\\Hardware Profiles\\Current");
	} else {
		return STATUS_INVALID_HANDLE;
	}

	InitializeObjectAttributes(&oa, &path, OBJ_CASE_INSENSITIVE, NULL, NULL);
	*NeedClose = TRUE;
	return NtOpenKey(OutHandle, Access, &oa);
}

LONG
WINAPI
RegCloseKey(
	HKEY hKey
	)
{
	if (hKey == NULL) {
		return ERROR_INVALID_HANDLE;
	}
	if (((ULONG_PTR)hKey & 0x80000000UL) != 0) {
		return ERROR_SUCCESS;
	}
	return (LONG)RtlNtStatusToDosError(NtClose((HANDLE)hKey));
}

LONG
WINAPI
RegOpenCurrentUser(
	REGSAM samDesired,
	PHKEY phkResult
	)
{
	HANDLE h = NULL;
	NTSTATUS st;

	if (phkResult == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	st = AdvOpenPredefinedKey(HKEY_CURRENT_USER, samDesired, &h, &(BOOLEAN){FALSE});
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	*phkResult = (HKEY)h;
	return ERROR_SUCCESS;
}

LONG
WINAPI
RegOpenKeyExW(
	HKEY hKey,
	LPCWSTR lpSubKey,
	DWORD ulOptions,
	REGSAM samDesired,
	PHKEY phkResult
	)
{
	HANDLE root = NULL;
	BOOLEAN closeRoot = FALSE;
	UNICODE_STRING sub;
	OBJECT_ATTRIBUTES oa;
	HANDLE out = NULL;
	NTSTATUS st;

	UNREFERENCED_PARAMETER(ulOptions);
	if (phkResult == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	*phkResult = NULL;

	if (lpSubKey == NULL || lpSubKey[0] == L'\0') {
		ACCESS_MASK desired = samDesired ? samDesired : MAXIMUM_ALLOWED;
		st = AdvOpenPredefinedKey(hKey, desired, &out, &closeRoot);
		if (!NT_SUCCESS(st)) {
			return (LONG)RtlNtStatusToDosError(st);
		}
		if (!closeRoot) {
			HANDLE dup = NULL;
			RtlInitUnicodeString(&sub, L"");
			InitializeObjectAttributes(&oa, &sub, OBJ_CASE_INSENSITIVE, out, NULL);
			st = NtOpenKey(&dup, desired, &oa);
			if (!NT_SUCCESS(st)) {
				ULONG dupOpts = (desired == MAXIMUM_ALLOWED) ? DUPLICATE_SAME_ACCESS : 0;
				st = NtDuplicateObject(
					NtCurrentProcess(),
					out,
					NtCurrentProcess(),
					&dup,
					dupOpts ? 0 : desired,
					0,
					dupOpts
				);
			}
			if (!NT_SUCCESS(st)) {
				return (LONG)RtlNtStatusToDosError(st);
			}
			out = dup;
		}
		*phkResult = (HKEY)out;
		return ERROR_SUCCESS;
	}

	st = AdvOpenPredefinedKey(hKey, KEY_READ, &root, &closeRoot);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}

	RtlInitUnicodeString(&sub, lpSubKey);
	InitializeObjectAttributes(&oa, &sub, OBJ_CASE_INSENSITIVE, root, NULL);
	st = NtOpenKey(&out, samDesired ? samDesired : MAXIMUM_ALLOWED, &oa);
	if (closeRoot) {
		NtClose(root);
	}
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	*phkResult = (HKEY)out;
	return ERROR_SUCCESS;
}

LONG
WINAPI
RegOpenKeyW(
	HKEY hKey,
	LPCWSTR lpSubKey,
	PHKEY phkResult
	)
{
	return RegOpenKeyExW(hKey, lpSubKey, 0, MAXIMUM_ALLOWED, phkResult);
}

LONG
WINAPI
RegOpenKeyExA(
	HKEY hKey,
	LPCSTR lpSubKey,
	DWORD ulOptions,
	REGSAM samDesired,
	PHKEY phkResult
	)
{
	ANSI_STRING as;
	UNICODE_STRING us;
	LONG err;

	if (lpSubKey == NULL) {
		return RegOpenKeyExW(hKey, NULL, ulOptions, samDesired, phkResult);
	}
	RtlInitAnsiString(&as, lpSubKey);
	if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&us, &as, TRUE))) {
		return ERROR_NOT_ENOUGH_MEMORY;
	}
	err = RegOpenKeyExW(hKey, us.Buffer, ulOptions, samDesired, phkResult);
	RtlFreeUnicodeString(&us);
	return err;
}

LONG
WINAPI
RegOpenKeyA(
	HKEY hKey,
	LPCSTR lpSubKey,
	PHKEY phkResult
	)
{
	return RegOpenKeyExA(hKey, lpSubKey, 0, MAXIMUM_ALLOWED, phkResult);
}

LONG
WINAPI
RegCreateKeyExW(
	HKEY hKey,
	LPCWSTR lpSubKey,
	DWORD Reserved,
	LPWSTR lpClass,
	DWORD dwOptions,
	REGSAM samDesired,
	LPSECURITY_ATTRIBUTES lpSecurityAttributes,
	PHKEY phkResult,
	LPDWORD lpdwDisposition
	)
{
	HANDLE root = NULL;
	BOOLEAN closeRoot = FALSE;
	UNICODE_STRING sub, cls;
	OBJECT_ATTRIBUTES oa;
	HANDLE out = NULL;
	ULONG disp = 0;
	NTSTATUS st;

	UNREFERENCED_PARAMETER(Reserved);
	if (phkResult == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	*phkResult = NULL;

	st = AdvOpenPredefinedKey(hKey, KEY_CREATE_SUB_KEY | KEY_READ, &root, &closeRoot);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}

	RtlInitUnicodeString(&sub, lpSubKey ? lpSubKey : L"");
	RtlInitUnicodeString(&cls, lpClass);
	InitializeObjectAttributes(
		&oa,
		&sub,
		OBJ_CASE_INSENSITIVE,
		root,
		lpSecurityAttributes ? lpSecurityAttributes->lpSecurityDescriptor : NULL
	);
	st = NtCreateKey(
		&out,
		samDesired ? samDesired : MAXIMUM_ALLOWED,
		&oa,
		0,
		lpClass ? &cls : NULL,
		dwOptions,
		&disp
	);
	if (st == STATUS_OBJECT_NAME_NOT_FOUND && lpSubKey != NULL && lpSubKey[0] != L'\0') {
		/* Create missing intermediate subkeys component by component. */
		HANDLE cur = root;
		BOOLEAN closeCur = FALSE;
		LPCWSTR p = lpSubKey;

		while (*p == L'\\') {
			p++;
		}
		while (*p != L'\0') {
			LPCWSTR sep = p;
			LPCWSTR next;
			UNICODE_STRING seg;
			HANDLE nxt = NULL;
			BOOLEAN isLeaf;

			while (*sep != L'\0' && *sep != L'\\') {
				sep++;
			}
			next = sep;
			while (*next == L'\\') {
				next++;
			}
			isLeaf = (*next == L'\0');
			seg.Buffer = (PWSTR)p;
			seg.Length = (USHORT)((sep - p) * sizeof(WCHAR));
			seg.MaximumLength = seg.Length;
			InitializeObjectAttributes(
				&oa,
				&seg,
				OBJ_CASE_INSENSITIVE,
				cur,
				(isLeaf && lpSecurityAttributes) ? lpSecurityAttributes->lpSecurityDescriptor : NULL
			);
			st = NtCreateKey(
				&nxt,
				isLeaf ? (samDesired ? samDesired : MAXIMUM_ALLOWED) : (KEY_CREATE_SUB_KEY | KEY_READ),
				&oa,
				0,
				(isLeaf && lpClass) ? &cls : NULL,
				dwOptions,
				&disp
			);
			if (closeCur) {
				NtClose(cur);
				closeCur = FALSE;
			}
			if (!NT_SUCCESS(st)) {
				break;
			}
			if (isLeaf) {
				out = nxt;
				break;
			}
			cur = nxt;
			closeCur = TRUE;
			p = next;
		}
		if (closeCur) {
			NtClose(cur);
		}
	}
	if (closeRoot) {
		NtClose(root);
	}
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	*phkResult = (HKEY)out;
	if (lpdwDisposition != NULL) {
		*lpdwDisposition = disp;
	}
	return ERROR_SUCCESS;
}

LONG
WINAPI
RegCreateKeyExA(
	HKEY hKey,
	LPCSTR lpSubKey,
	DWORD Reserved,
	LPSTR lpClass,
	DWORD dwOptions,
	REGSAM samDesired,
	LPSECURITY_ATTRIBUTES lpSecurityAttributes,
	PHKEY phkResult,
	LPDWORD lpdwDisposition
	)
{
	ANSI_STRING asSub, asCls;
	UNICODE_STRING usSub, usCls;
	LONG err;

	usSub.Buffer = NULL;
	usCls.Buffer = NULL;
	if (lpSubKey != NULL) {
		RtlInitAnsiString(&asSub, lpSubKey);
		if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&usSub, &asSub, TRUE))) {
			return ERROR_NOT_ENOUGH_MEMORY;
		}
	}
	if (lpClass != NULL) {
		RtlInitAnsiString(&asCls, lpClass);
		if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&usCls, &asCls, TRUE))) {
			if (usSub.Buffer) RtlFreeUnicodeString(&usSub);
			return ERROR_NOT_ENOUGH_MEMORY;
		}
	}
	err = RegCreateKeyExW(
		hKey,
		usSub.Buffer,
		Reserved,
		usCls.Buffer,
		dwOptions,
		samDesired,
		lpSecurityAttributes,
		phkResult,
		lpdwDisposition
	);
	if (usSub.Buffer) RtlFreeUnicodeString(&usSub);
	if (usCls.Buffer) RtlFreeUnicodeString(&usCls);
	return err;
}

LONG
WINAPI
RegQueryValueExW(
	HKEY hKey,
	LPCWSTR lpValueName,
	LPDWORD lpReserved,
	LPDWORD lpType,
	LPBYTE lpData,
	LPDWORD lpcbData
	)
{
	HANDLE key = NULL;
	BOOLEAN closeKey = FALSE;
	UNICODE_STRING valName;
	UCHAR stackBuf[256];
	PKEY_VALUE_PARTIAL_INFORMATION info = (PKEY_VALUE_PARTIAL_INFORMATION)stackBuf;
	ULONG bufLen = sizeof(stackBuf);
	ULONG resLen = 0;
	NTSTATUS st;

	UNREFERENCED_PARAMETER(lpReserved);
	if (lpData != NULL && lpcbData == NULL) {
		return ERROR_INVALID_PARAMETER;
	}

	st = AdvOpenPredefinedKey(hKey, KEY_QUERY_VALUE, &key, &closeKey);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}

	RtlInitUnicodeString(&valName, lpValueName ? lpValueName : L"");
	st = NtQueryValueKey(key, &valName, KeyValuePartialInformation, info, bufLen, &resLen);
	if (st == STATUS_BUFFER_OVERFLOW || st == STATUS_BUFFER_TOO_SMALL) {
		info = (PKEY_VALUE_PARTIAL_INFORMATION)RtlAllocateHeap(RtlProcessHeap(), 0, resLen);
		if (info == NULL) {
			if (closeKey) NtClose(key);
			return ERROR_NOT_ENOUGH_MEMORY;
		}
		bufLen = resLen;
		st = NtQueryValueKey(key, &valName, KeyValuePartialInformation, info, bufLen, &resLen);
	}
	if (closeKey) {
		NtClose(key);
	}

	if (!NT_SUCCESS(st)) {
		if ((PVOID)info != (PVOID)stackBuf) {
			RtlFreeHeap(RtlProcessHeap(), 0, info);
		}
		return (LONG)RtlNtStatusToDosError(st);
	}

	if (lpType != NULL) {
		*lpType = info->Type;
	}
	if (lpcbData != NULL) {
		DWORD needed = info->DataLength;
		if (lpData != NULL) {
			if (*lpcbData < needed) {
				*lpcbData = needed;
				if ((PVOID)info != (PVOID)stackBuf) {
					RtlFreeHeap(RtlProcessHeap(), 0, info);
				}
				return ERROR_MORE_DATA;
			}
			RtlCopyMemory(lpData, info->Data, needed);
		}
		*lpcbData = needed;
	}
	if ((PVOID)info != (PVOID)stackBuf) {
		RtlFreeHeap(RtlProcessHeap(), 0, info);
	}
	return ERROR_SUCCESS;
}

LONG
WINAPI
RegQueryValueExA(
	HKEY hKey,
	LPCSTR lpValueName,
	LPDWORD lpReserved,
	LPDWORD lpType,
	LPBYTE lpData,
	LPDWORD lpcbData
	)
{
	ANSI_STRING asName;
	UNICODE_STRING usName;
	DWORD type = 0;
	DWORD wLen = 0;
	LONG err;

	usName.Buffer = NULL;
	if (lpValueName != NULL) {
		RtlInitAnsiString(&asName, lpValueName);
		if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&usName, &asName, TRUE))) {
			return ERROR_NOT_ENOUGH_MEMORY;
		}
	}

	err = RegQueryValueExW(hKey, usName.Buffer, lpReserved, &type, NULL, &wLen);
	if (err != ERROR_SUCCESS) {
		if (usName.Buffer) RtlFreeUnicodeString(&usName);
		return err;
	}
	if (lpType != NULL) {
		*lpType = type;
	}
	if (type == REG_SZ || type == REG_EXPAND_SZ || type == REG_MULTI_SZ) {
		PWSTR wBuf = (PWSTR)RtlAllocateHeap(RtlProcessHeap(), 0, wLen + sizeof(WCHAR));
		ULONG aBytes = 0;
		if (wBuf == NULL) {
			if (usName.Buffer) RtlFreeUnicodeString(&usName);
			return ERROR_NOT_ENOUGH_MEMORY;
		}
		err = RegQueryValueExW(hKey, usName.Buffer, lpReserved, &type, (LPBYTE)wBuf, &wLen);
		if (usName.Buffer) RtlFreeUnicodeString(&usName);
		if (err != ERROR_SUCCESS) {
			RtlFreeHeap(RtlProcessHeap(), 0, wBuf);
			return err;
		}
		RtlUnicodeToMultiByteSize(&aBytes, wBuf, wLen);
		if (lpcbData != NULL) {
			if (lpData != NULL) {
				if (*lpcbData < aBytes) {
					*lpcbData = aBytes;
					RtlFreeHeap(RtlProcessHeap(), 0, wBuf);
					return ERROR_MORE_DATA;
				}
				RtlUnicodeToMultiByteN((PCHAR)lpData, *lpcbData, &aBytes, wBuf, wLen);
			}
			*lpcbData = aBytes;
		}
		RtlFreeHeap(RtlProcessHeap(), 0, wBuf);
		return ERROR_SUCCESS;
	}

	err = RegQueryValueExW(hKey, usName.Buffer, lpReserved, lpType, lpData, lpcbData);
	if (usName.Buffer) RtlFreeUnicodeString(&usName);
	return err;
}

LONG
WINAPI
RegSetValueExW(
	HKEY hKey,
	LPCWSTR lpValueName,
	DWORD Reserved,
	DWORD dwType,
	CONST BYTE *lpData,
	DWORD cbData
	)
{
	HANDLE key = NULL;
	BOOLEAN closeKey = FALSE;
	UNICODE_STRING valName;
	NTSTATUS st;

	UNREFERENCED_PARAMETER(Reserved);
	st = AdvOpenPredefinedKey(hKey, KEY_SET_VALUE, &key, &closeKey);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	RtlInitUnicodeString(&valName, lpValueName ? lpValueName : L"");
	st = NtSetValueKey(key, &valName, 0, dwType, (PVOID)lpData, cbData);
	if (closeKey) {
		NtClose(key);
	}
	return (LONG)RtlNtStatusToDosError(st);
}

LONG
WINAPI
RegSetValueExA(
	HKEY hKey,
	LPCSTR lpValueName,
	DWORD Reserved,
	DWORD dwType,
	CONST BYTE *lpData,
	DWORD cbData
	)
{
	ANSI_STRING asName;
	UNICODE_STRING usName;
	LONG err;

	usName.Buffer = NULL;
	if (lpValueName != NULL) {
		RtlInitAnsiString(&asName, lpValueName);
		if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&usName, &asName, TRUE))) {
			return ERROR_NOT_ENOUGH_MEMORY;
		}
	}
	if ((dwType == REG_SZ || dwType == REG_EXPAND_SZ || dwType == REG_MULTI_SZ) && lpData != NULL && cbData > 0) {
		ULONG wBytes = 0;
		PWSTR wBuf;
		RtlMultiByteToUnicodeSize(&wBytes, (PCCH)lpData, cbData);
		wBuf = (PWSTR)RtlAllocateHeap(RtlProcessHeap(), 0, wBytes + sizeof(WCHAR));
		if (wBuf == NULL) {
			if (usName.Buffer) RtlFreeUnicodeString(&usName);
			return ERROR_NOT_ENOUGH_MEMORY;
		}
		RtlMultiByteToUnicodeN(wBuf, wBytes, &wBytes, (PCCH)lpData, cbData);
		err = RegSetValueExW(hKey, usName.Buffer, Reserved, dwType, (CONST BYTE *)wBuf, wBytes);
		RtlFreeHeap(RtlProcessHeap(), 0, wBuf);
	} else {
		err = RegSetValueExW(hKey, usName.Buffer, Reserved, dwType, lpData, cbData);
	}
	if (usName.Buffer) RtlFreeUnicodeString(&usName);
	return err;
}

LONG
WINAPI
RegDeleteValueW(
	HKEY hKey,
	LPCWSTR lpValueName
	)
{
	HANDLE key = NULL;
	BOOLEAN closeKey = FALSE;
	UNICODE_STRING valName;
	NTSTATUS st;

	st = AdvOpenPredefinedKey(hKey, KEY_SET_VALUE, &key, &closeKey);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	RtlInitUnicodeString(&valName, lpValueName ? lpValueName : L"");
	st = NtDeleteValueKey(key, &valName);
	if (closeKey) NtClose(key);
	return (LONG)RtlNtStatusToDosError(st);
}

LONG
WINAPI
RegDeleteKeyW(
	HKEY hKey,
	LPCWSTR lpSubKey
	)
{
	HKEY sub = NULL;
	LONG err = RegOpenKeyExW(hKey, lpSubKey, 0, DELETE, &sub);
	NTSTATUS st;

	if (err != ERROR_SUCCESS) {
		return err;
	}
	st = NtDeleteKey((HANDLE)sub);
	NtClose((HANDLE)sub);
	return (LONG)RtlNtStatusToDosError(st);
}

LONG
WINAPI
RegFlushKey(
	HKEY hKey
	)
{
	HANDLE key = NULL;
	BOOLEAN closeKey = FALSE;
	NTSTATUS st = AdvOpenPredefinedKey(hKey, KEY_QUERY_VALUE, &key, &closeKey);

	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	st = NtFlushKey(key);
	if (closeKey) NtClose(key);
	return (LONG)RtlNtStatusToDosError(st);
}

LONG
WINAPI
RegEnumKeyExW(
	HKEY hKey,
	DWORD dwIndex,
	LPWSTR lpName,
	LPDWORD lpcchName,
	LPDWORD lpReserved,
	LPWSTR lpClass,
	LPDWORD lpcchClass,
	PFILETIME lpftLastWriteTime
	)
{
	HANDLE key = NULL;
	BOOLEAN closeKey = FALSE;
	UCHAR stackBuf[512];
	PKEY_NODE_INFORMATION info = (PKEY_NODE_INFORMATION)stackBuf;
	ULONG resLen = 0;
	NTSTATUS st;

	UNREFERENCED_PARAMETER(lpReserved);
	if (lpName == NULL || lpcchName == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	st = AdvOpenPredefinedKey(hKey, KEY_ENUMERATE_SUB_KEYS, &key, &closeKey);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	st = NtEnumerateKey(key, dwIndex, KeyNodeInformation, info, sizeof(stackBuf), &resLen);
	if (closeKey) NtClose(key);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	{
		DWORD chars = info->NameLength / sizeof(WCHAR);
		if (*lpcchName <= chars) {
			*lpcchName = chars;
			return ERROR_MORE_DATA;
		}
		RtlCopyMemory(lpName, info->Name, info->NameLength);
		lpName[chars] = L'\0';
		*lpcchName = chars;
	}
	if (lpClass != NULL && lpcchClass != NULL && *lpcchClass > 0) {
		lpClass[0] = L'\0';
		*lpcchClass = 0;
	}
	if (lpftLastWriteTime != NULL) {
		lpftLastWriteTime->dwLowDateTime = info->LastWriteTime.LowPart;
		lpftLastWriteTime->dwHighDateTime = (DWORD)info->LastWriteTime.HighPart;
	}
	return ERROR_SUCCESS;
}

LONG
WINAPI
RegEnumValueW(
	HKEY hKey,
	DWORD dwIndex,
	LPWSTR lpValueName,
	LPDWORD lpcchValueName,
	LPDWORD lpReserved,
	LPDWORD lpType,
	LPBYTE lpData,
	LPDWORD lpcbData
	)
{
	HANDLE key = NULL;
	BOOLEAN closeKey = FALSE;
	UCHAR stackBuf[512];
	PKEY_VALUE_FULL_INFORMATION info = (PKEY_VALUE_FULL_INFORMATION)stackBuf;
	ULONG resLen = 0;
	NTSTATUS st;

	UNREFERENCED_PARAMETER(lpReserved);
	if (lpValueName == NULL || lpcchValueName == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	st = AdvOpenPredefinedKey(hKey, KEY_QUERY_VALUE, &key, &closeKey);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	st = NtEnumerateValueKey(key, dwIndex, KeyValueFullInformation, info, sizeof(stackBuf), &resLen);
	if (st == STATUS_BUFFER_OVERFLOW || st == STATUS_BUFFER_TOO_SMALL) {
		info = (PKEY_VALUE_FULL_INFORMATION)RtlAllocateHeap(RtlProcessHeap(), 0, resLen);
		if (info == NULL) {
			if (closeKey) NtClose(key);
			return ERROR_NOT_ENOUGH_MEMORY;
		}
		st = NtEnumerateValueKey(key, dwIndex, KeyValueFullInformation, info, resLen, &resLen);
	}
	if (closeKey) NtClose(key);
	if (!NT_SUCCESS(st)) {
		if ((PVOID)info != (PVOID)stackBuf) RtlFreeHeap(RtlProcessHeap(), 0, info);
		return (LONG)RtlNtStatusToDosError(st);
	}
	{
		DWORD chars = info->NameLength / sizeof(WCHAR);
		if (*lpcchValueName <= chars) {
			*lpcchValueName = chars;
			if ((PVOID)info != (PVOID)stackBuf) RtlFreeHeap(RtlProcessHeap(), 0, info);
			return ERROR_MORE_DATA;
		}
		RtlCopyMemory(lpValueName, info->Name, info->NameLength);
		lpValueName[chars] = L'\0';
		*lpcchValueName = chars;
	}
	if (lpType != NULL) {
		*lpType = info->Type;
	}
	if (lpcbData != NULL) {
		if (lpData != NULL) {
			if (*lpcbData < info->DataLength) {
				*lpcbData = info->DataLength;
				if ((PVOID)info != (PVOID)stackBuf) RtlFreeHeap(RtlProcessHeap(), 0, info);
				return ERROR_MORE_DATA;
			}
			RtlCopyMemory(lpData, (PUCHAR)info + info->DataOffset, info->DataLength);
		}
		*lpcbData = info->DataLength;
	}
	if ((PVOID)info != (PVOID)stackBuf) RtlFreeHeap(RtlProcessHeap(), 0, info);
	return ERROR_SUCCESS;
}

LONG
WINAPI
RegQueryInfoKeyW(
	HKEY hKey,
	LPWSTR lpClass,
	LPDWORD lpcchClass,
	LPDWORD lpReserved,
	LPDWORD lpcSubKeys,
	LPDWORD lpcbMaxSubKeyLen,
	LPDWORD lpcbMaxClassLen,
	LPDWORD lpcValues,
	LPDWORD lpcbMaxValueNameLen,
	LPDWORD lpcbMaxValueLen,
	LPDWORD lpcbSecurityDescriptor,
	PFILETIME lpftLastWriteTime
	)
{
	HANDLE key = NULL;
	BOOLEAN closeKey = FALSE;
	UCHAR stackBuf[256];
	PKEY_FULL_INFORMATION info = (PKEY_FULL_INFORMATION)stackBuf;
	ULONG bufLen = sizeof(stackBuf);
	ULONG resLen = 0;
	LONG ret = ERROR_SUCCESS;
	NTSTATUS st;

	UNREFERENCED_PARAMETER(lpReserved);
	if (lpClass != NULL && lpcchClass == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	st = AdvOpenPredefinedKey(hKey, KEY_QUERY_VALUE, &key, &closeKey);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	st = NtQueryKey(key, KeyFullInformation, info, bufLen, &resLen);
	if (st == STATUS_BUFFER_OVERFLOW && resLen > bufLen) {
		info = (PKEY_FULL_INFORMATION)RtlAllocateHeap(RtlProcessHeap(), 0, resLen);
		if (info == NULL) {
			if (closeKey) NtClose(key);
			return ERROR_NOT_ENOUGH_MEMORY;
		}
		bufLen = resLen;
		st = NtQueryKey(key, KeyFullInformation, info, bufLen, &resLen);
	}
	if (closeKey) NtClose(key);
	if (!NT_SUCCESS(st)) {
		if ((PVOID)info != (PVOID)stackBuf) RtlFreeHeap(RtlProcessHeap(), 0, info);
		return (LONG)RtlNtStatusToDosError(st);
	}
	if (lpClass != NULL) {
		DWORD cch = info->ClassLength / sizeof(WCHAR);
		if (cch + 1 > *lpcchClass) {
			*lpcchClass = cch;
			ret = ERROR_MORE_DATA;
		} else {
			if (cch > 0) {
				RtlCopyMemory(lpClass, (const BYTE *)info + info->ClassOffset, cch * sizeof(WCHAR));
			}
			lpClass[cch] = L'\0';
			*lpcchClass = cch;
		}
	} else if (lpcchClass != NULL) {
		*lpcchClass = info->ClassLength / sizeof(WCHAR);
	}
	if (lpcSubKeys) *lpcSubKeys = info->SubKeys;
	if (lpcbMaxSubKeyLen) *lpcbMaxSubKeyLen = info->MaxNameLen / sizeof(WCHAR);
	if (lpcbMaxClassLen) *lpcbMaxClassLen = info->MaxClassLen / sizeof(WCHAR);
	if (lpcValues) *lpcValues = info->Values;
	if (lpcbMaxValueNameLen) *lpcbMaxValueNameLen = info->MaxValueNameLen / sizeof(WCHAR);
	if (lpcbMaxValueLen) *lpcbMaxValueLen = info->MaxValueDataLen;
	if (lpcbSecurityDescriptor) *lpcbSecurityDescriptor = 0;
	if (lpftLastWriteTime) {
		lpftLastWriteTime->dwLowDateTime = info->LastWriteTime.LowPart;
		lpftLastWriteTime->dwHighDateTime = (DWORD)info->LastWriteTime.HighPart;
	}
	if ((PVOID)info != (PVOID)stackBuf) RtlFreeHeap(RtlProcessHeap(), 0, info);
	return ret;
}

/*
 * Token, Privilege, SID, ACL, and Security Descriptor APIs.
 */

static BOOL
AdvSetLastErrorFromStatus(
	NTSTATUS Status
	)
{
	if (NT_SUCCESS(Status)) {
		return TRUE;
	}
	SetLastError(RtlNtStatusToDosError(Status));
	return FALSE;
}

BOOL
WINAPI
OpenProcessToken(
	HANDLE ProcessHandle,
	DWORD DesiredAccess,
	PHANDLE TokenHandle
	)
{
	return AdvSetLastErrorFromStatus(NtOpenProcessToken(ProcessHandle, DesiredAccess, TokenHandle));
}

BOOL
WINAPI
OpenThreadToken(
	HANDLE ThreadHandle,
	DWORD DesiredAccess,
	BOOL OpenAsSelf,
	PHANDLE TokenHandle
	)
{
	return AdvSetLastErrorFromStatus(
		NtOpenThreadToken(ThreadHandle, DesiredAccess, (BOOLEAN)(OpenAsSelf != 0), TokenHandle)
	);
}

BOOL
WINAPI
GetTokenInformation(
	HANDLE TokenHandle,
	TOKEN_INFORMATION_CLASS TokenInformationClass,
	LPVOID TokenInformation,
	DWORD TokenInformationLength,
	PDWORD ReturnLength
	)
{
	return AdvSetLastErrorFromStatus(
		NtQueryInformationToken(
			TokenHandle,
			TokenInformationClass,
			TokenInformation,
			TokenInformationLength,
			ReturnLength
		)
	);
}

BOOL
WINAPI
SetTokenInformation(
	HANDLE TokenHandle,
	TOKEN_INFORMATION_CLASS TokenInformationClass,
	LPVOID TokenInformation,
	DWORD TokenInformationLength
	)
{
	return AdvSetLastErrorFromStatus(
		NtSetInformationToken(TokenHandle, TokenInformationClass, TokenInformation, TokenInformationLength)
	);
}

BOOL
WINAPI
AdjustTokenPrivileges(
	HANDLE TokenHandle,
	BOOL DisableAllPrivileges,
	PTOKEN_PRIVILEGES NewState,
	DWORD BufferLength,
	PTOKEN_PRIVILEGES PreviousState,
	PDWORD ReturnLength
	)
{
	NTSTATUS st = NtAdjustPrivilegesToken(
		TokenHandle,
		(BOOLEAN)(DisableAllPrivileges != 0),
		NewState,
		BufferLength,
		PreviousState,
		ReturnLength
	);
	SetLastError(RtlNtStatusToDosError(st));
	return NT_SUCCESS(st);
}

BOOL
WINAPI
ImpersonateLoggedOnUser(
	HANDLE hToken
	)
{
	HANDLE impToken = NULL;
	SECURITY_QUALITY_OF_SERVICE sqos;
	OBJECT_ATTRIBUTES oa;
	NTSTATUS st;

	sqos.Length = sizeof(sqos);
	sqos.ImpersonationLevel = SecurityImpersonation;
	sqos.ContextTrackingMode = SECURITY_DYNAMIC_TRACKING;
	sqos.EffectiveOnly = FALSE;
	InitializeObjectAttributes(&oa, NULL, 0, NULL, NULL);
	oa.SecurityQualityOfService = &sqos;

	st = NtDuplicateToken(hToken, TOKEN_IMPERSONATE | TOKEN_QUERY, &oa, FALSE, TokenImpersonation, &impToken);
	if (!NT_SUCCESS(st)) {
		return AdvSetLastErrorFromStatus(st);
	}
	st = NtSetInformationThread(NtCurrentThread(), ThreadImpersonationToken, &impToken, sizeof(impToken));
	NtClose(impToken);
	return AdvSetLastErrorFromStatus(st);
}

BOOL
WINAPI
ImpersonateSelf(
	SECURITY_IMPERSONATION_LEVEL ImpersonationLevel
	)
{
	return AdvSetLastErrorFromStatus(RtlImpersonateSelf(ImpersonationLevel));
}

BOOL
WINAPI
RevertToSelf(
	VOID
	)
{
	HANDLE nullTok = NULL;
	return AdvSetLastErrorFromStatus(
		NtSetInformationThread(NtCurrentThread(), ThreadImpersonationToken, &nullTok, sizeof(nullTok))
	);
}

BOOL
WINAPI
AllocateAndInitializeSid(
	PSID_IDENTIFIER_AUTHORITY pIdentifierAuthority,
	BYTE nSubAuthorityCount,
	DWORD nSubAuthority0,
	DWORD nSubAuthority1,
	DWORD nSubAuthority2,
	DWORD nSubAuthority3,
	DWORD nSubAuthority4,
	DWORD nSubAuthority5,
	DWORD nSubAuthority6,
	DWORD nSubAuthority7,
	PSID *pSid
	)
{
	return AdvSetLastErrorFromStatus(
		RtlAllocateAndInitializeSid(
			pIdentifierAuthority,
			nSubAuthorityCount,
			nSubAuthority0, nSubAuthority1, nSubAuthority2, nSubAuthority3,
			nSubAuthority4, nSubAuthority5, nSubAuthority6, nSubAuthority7,
			pSid
		)
	);
}

PVOID
WINAPI
FreeSid(
	PSID pSid
	)
{
	return RtlFreeSid(pSid);
}

DWORD
WINAPI
GetLengthSid(
	PSID pSid
	)
{
	return RtlLengthSid(pSid);
}

DWORD
WINAPI
GetSidLengthRequired(
	UCHAR nSubAuthorityCount
	)
{
	return RtlLengthRequiredSid(nSubAuthorityCount);
}

BOOL
WINAPI
InitializeSid(
	PSID Sid,
	PSID_IDENTIFIER_AUTHORITY pIdentifierAuthority,
	BYTE nSubAuthorityCount
	)
{
	NTSTATUS st = RtlInitializeSid(Sid, pIdentifierAuthority, nSubAuthorityCount);
	if (!NT_SUCCESS(st)) {
		SetLastError(RtlNtStatusToDosError(st));
		return FALSE;
	}
	return TRUE;
}

BOOL
WINAPI
CopySid(
	DWORD nDestinationSidLength,
	PSID pDestinationSid,
	PSID pSourceSid
	)
{
	return AdvSetLastErrorFromStatus(RtlCopySid(nDestinationSidLength, pDestinationSid, pSourceSid));
}

BOOL
WINAPI
EqualSid(
	PSID pSid1,
	PSID pSid2
	)
{
	return RtlEqualSid(pSid1, pSid2) ? TRUE : FALSE;
}

BOOL
WINAPI
IsValidSid(
	PSID pSid
	)
{
	return RtlValidSid(pSid) ? TRUE : FALSE;
}

BOOL
WINAPI
InitializeSecurityDescriptor(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	DWORD dwRevision
	)
{
	return AdvSetLastErrorFromStatus(RtlCreateSecurityDescriptor(pSecurityDescriptor, dwRevision));
}

BOOL
WINAPI
SetSecurityDescriptorDacl(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	BOOL bDaclPresent,
	PACL pDacl,
	BOOL bDaclDefaulted
	)
{
	return AdvSetLastErrorFromStatus(
		RtlSetDaclSecurityDescriptor(
			pSecurityDescriptor,
			(BOOLEAN)(bDaclPresent != 0),
			pDacl,
			(BOOLEAN)(bDaclDefaulted != 0)
		)
	);
}

BOOL
WINAPI
SetSecurityDescriptorOwner(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	PSID pOwner,
	BOOL bOwnerDefaulted
	)
{
	return AdvSetLastErrorFromStatus(
		RtlSetOwnerSecurityDescriptor(pSecurityDescriptor, pOwner, (BOOLEAN)(bOwnerDefaulted != 0))
	);
}

BOOL
WINAPI
SetSecurityDescriptorGroup(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	PSID pGroup,
	BOOL bGroupDefaulted
	)
{
	return AdvSetLastErrorFromStatus(
		RtlSetGroupSecurityDescriptor(pSecurityDescriptor, pGroup, (BOOLEAN)(bGroupDefaulted != 0))
	);
}

BOOL
WINAPI
InitializeAcl(
	PACL pAcl,
	DWORD nAclLength,
	DWORD dwAclRevision
	)
{
	return AdvSetLastErrorFromStatus(RtlCreateAcl(pAcl, nAclLength, dwAclRevision));
}

BOOL
WINAPI
AddAccessAllowedAce(
	PACL pAcl,
	DWORD dwAceRevision,
	DWORD AccessMask,
	PSID pSid
	)
{
	return AdvSetLastErrorFromStatus(RtlAddAccessAllowedAce(pAcl, dwAceRevision, AccessMask, pSid));
}

BOOL
WINAPI
AddAccessAllowedAceEx(
	PACL pAcl,
	DWORD dwAceRevision,
	DWORD AceFlags,
	DWORD AccessMask,
	PSID pSid
	)
{
	return AdvSetLastErrorFromStatus(RtlAddAccessAllowedAceEx(pAcl, dwAceRevision, AceFlags, AccessMask, pSid));
}

BOOL
WINAPI
GetUserNameW(
	LPWSTR lpBuffer,
	LPDWORD pcbBuffer
	)
{
	static const WCHAR kSys[] = L"SYSTEM";
	DWORD need = sizeof(kSys) / sizeof(WCHAR);

	if (pcbBuffer == NULL) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	if (*pcbBuffer < need || lpBuffer == NULL) {
		*pcbBuffer = need;
		SetLastError(ERROR_INSUFFICIENT_BUFFER);
		return FALSE;
	}
	RtlCopyMemory(lpBuffer, kSys, sizeof(kSys));
	*pcbBuffer = need;
	return TRUE;
}

BOOL
WINAPI
GetUserNameA(
	LPSTR lpBuffer,
	LPDWORD pcbBuffer
	)
{
	static const CHAR kSys[] = "SYSTEM";
	DWORD need = sizeof(kSys);

	if (pcbBuffer == NULL) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	if (*pcbBuffer < need || lpBuffer == NULL) {
		*pcbBuffer = need;
		SetLastError(ERROR_INSUFFICIENT_BUFFER);
		return FALSE;
	}
	RtlCopyMemory(lpBuffer, kSys, sizeof(kSys));
	*pcbBuffer = need;
	return TRUE;
}

BOOL
WINAPI
CreateProcessAsUserW(
	HANDLE hToken,
	LPCWSTR lpApplicationName,
	LPWSTR lpCommandLine,
	LPSECURITY_ATTRIBUTES lpProcessAttributes,
	LPSECURITY_ATTRIBUTES lpThreadAttributes,
	BOOL bInheritHandles,
	DWORD dwCreationFlags,
	LPVOID lpEnvironment,
	LPCWSTR lpCurrentDirectory,
	LPSTARTUPINFOW lpStartupInfo,
	LPPROCESS_INFORMATION lpProcessInformation
	)
{
	UNREFERENCED_PARAMETER(hToken);
	return CreateProcessW(
		lpApplicationName,
		lpCommandLine,
		lpProcessAttributes,
		lpThreadAttributes,
		bInheritHandles,
		dwCreationFlags,
		lpEnvironment,
		lpCurrentDirectory,
		lpStartupInfo,
		lpProcessInformation
	);
}

BOOL
WINAPI
SystemFunction036(
	PVOID RandomBuffer,
	ULONG RandomBufferLength
	)
{
	HANDLE hKsec;
	PUCHAR p = (PUCHAR)RandomBuffer;
	ULONG remaining = RandomBufferLength;

	if (remaining == 0)
		return TRUE;
	if (!p)
		return FALSE;

	hKsec = AdvGetKsecDevice();
	if (!hKsec)
		return FALSE;

	while (remaining > 0) {
		IO_STATUS_BLOCK iosb;
		ULONG chunk = remaining > 65536UL ? 65536UL : remaining;
		NTSTATUS st = NtDeviceIoControlFile(
			hKsec,
			NULL,
			NULL,
			NULL,
			&iosb,
			IOCTL_KSEC_RNG,
			NULL,
			0,
			p,
			chunk
		);
		if (!NT_SUCCESS(st))
			return FALSE;
		p += chunk;
		remaining -= chunk;
	}
	return TRUE;
}

HANDLE
WINAPI
RegisterEventSourceW(
	LPCWSTR lpUNCServerName,
	LPCWSTR lpSourceName
	)
{
	UNREFERENCED_PARAMETER(lpUNCServerName);
	UNREFERENCED_PARAMETER(lpSourceName);
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return NULL;
}

BOOL
WINAPI
DeregisterEventSource(
	HANDLE hEventLog
	)
{
	UNREFERENCED_PARAMETER(hEventLog);
	return TRUE;
}

BOOL
WINAPI
ReportEventW(
	HANDLE hEventLog,
	WORD wType,
	WORD wCategory,
	DWORD dwEventID,
	PSID lpUserSid,
	WORD wNumStrings,
	DWORD dwDataSize,
	LPCWSTR *lpStrings,
	LPVOID lpRawData
	)
{
	UNREFERENCED_PARAMETER(hEventLog);
	UNREFERENCED_PARAMETER(wType);
	UNREFERENCED_PARAMETER(wCategory);
	UNREFERENCED_PARAMETER(dwEventID);
	UNREFERENCED_PARAMETER(lpUserSid);
	UNREFERENCED_PARAMETER(wNumStrings);
	UNREFERENCED_PARAMETER(dwDataSize);
	UNREFERENCED_PARAMETER(lpStrings);
	UNREFERENCED_PARAMETER(lpRawData);
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

LONG
WINAPI
RegEnumKeyW(
	HKEY hKey,
	DWORD dwIndex,
	LPWSTR lpName,
	DWORD cchName
	)
{
	DWORD cch = cchName;
	return RegEnumKeyExW(hKey, dwIndex, lpName, &cch, NULL, NULL, NULL, NULL);
}

LONG
WINAPI
RegQueryValueW(
	HKEY hKey,
	LPCWSTR lpSubKey,
	LPWSTR lpData,
	PLONG lpcbData
	)
{
	HKEY hSub = hKey;
	LONG rc;
	DWORD type = 0;
	DWORD cb = lpcbData ? (DWORD)*lpcbData : 0;

	if (lpSubKey != NULL && lpSubKey[0] != L'\0') {
		rc = RegOpenKeyExW(hKey, lpSubKey, 0, KEY_QUERY_VALUE, &hSub);
		if (rc != ERROR_SUCCESS) {
			return rc;
		}
	}

	rc = RegQueryValueExW(hSub, NULL, NULL, &type, (LPBYTE)lpData, &cb);
	if (lpcbData != NULL) {
		*lpcbData = (LONG)cb;
	}
	if (hSub != hKey) {
		RegCloseKey(hSub);
	}
	return rc;
}

LONG
WINAPI
RegSetValueW(
	HKEY hKey,
	LPCWSTR lpSubKey,
	DWORD dwType,
	LPCWSTR lpData,
	DWORD cbData
	)
{
	HKEY hSub = hKey;
	LONG rc;
	DWORD len = 0;

	if (lpSubKey != NULL && lpSubKey[0] != L'\0') {
		rc = RegCreateKeyExW(hKey, lpSubKey, 0, NULL, 0, KEY_SET_VALUE, NULL, &hSub, NULL);
		if (rc != ERROR_SUCCESS) {
			return rc;
		}
	}

	if (lpData != NULL) {
		while (lpData[len] != L'\0') {
			len++;
		}
		cbData = (len + 1) * sizeof(WCHAR);
	}

	rc = RegSetValueExW(hSub, NULL, 0, dwType, (const BYTE *)lpData, cbData);
	if (hSub != hKey) {
		RegCloseKey(hSub);
	}
	return rc;
}

BOOL
WINAPI
GetFileSecurityW(
	LPCWSTR lpFileName,
	SECURITY_INFORMATION RequestedInformation,
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	DWORD nLength,
	LPDWORD lpnLengthNeeded
	)
{
	UNREFERENCED_PARAMETER(lpFileName);
	UNREFERENCED_PARAMETER(RequestedInformation);
	UNREFERENCED_PARAMETER(pSecurityDescriptor);
	UNREFERENCED_PARAMETER(nLength);
	if (lpnLengthNeeded != NULL) {
		*lpnLengthNeeded = 0;
	}
	SetLastError(ERROR_NOT_SUPPORTED);
	return FALSE;
}

BOOL
WINAPI
GetSecurityDescriptorOwner(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	PSID *pOwner,
	LPBOOL lpbOwnerDefaulted
	)
{
	BOOLEAN defaulted = FALSE;
	NTSTATUS st = RtlGetOwnerSecurityDescriptor(pSecurityDescriptor, pOwner, &defaulted);
	if (!NT_SUCCESS(st)) {
		SetLastError(RtlNtStatusToDosError(st));
		return FALSE;
	}
	if (lpbOwnerDefaulted != NULL) {
		*lpbOwnerDefaulted = defaulted ? TRUE : FALSE;
	}
	return TRUE;
}

BOOL
WINAPI
LookupAccountSidW(
	LPCWSTR lpSystemName,
	PSID Sid,
	LPWSTR Name,
	LPDWORD cchName,
	LPWSTR ReferencedDomainName,
	LPDWORD cchReferencedDomainName,
	PSID_NAME_USE peUse
	)
{
	UNREFERENCED_PARAMETER(lpSystemName);
	UNREFERENCED_PARAMETER(Sid);
	UNREFERENCED_PARAMETER(Name);
	UNREFERENCED_PARAMETER(cchName);
	UNREFERENCED_PARAMETER(ReferencedDomainName);
	UNREFERENCED_PARAMETER(cchReferencedDomainName);
	UNREFERENCED_PARAMETER(peUse);
	SetLastError(ERROR_NONE_MAPPED);
	return FALSE;
}

BOOL
WINAPI
SaferIdentifyLevel(
	DWORD dwNumProperties,
	PVOID pCodeProperties,
	PHANDLE pLevelHandle,
	LPVOID lpReserved
	)
{
	UNREFERENCED_PARAMETER(dwNumProperties);
	UNREFERENCED_PARAMETER(pCodeProperties);
	UNREFERENCED_PARAMETER(lpReserved);
	if (pLevelHandle == NULL) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	*pLevelHandle = (HANDLE)(ULONG_PTR)1;
	return TRUE;
}

BOOL
WINAPI
SaferComputeTokenFromLevel(
	HANDLE LevelHandle,
	HANDLE InAccessToken,
	PHANDLE OutAccessToken,
	DWORD dwFlags,
	LPVOID lpReserved
	)
{
	UNREFERENCED_PARAMETER(LevelHandle);
	UNREFERENCED_PARAMETER(InAccessToken);
	UNREFERENCED_PARAMETER(dwFlags);
	UNREFERENCED_PARAMETER(lpReserved);
	if (OutAccessToken != NULL) {
		*OutAccessToken = NULL;
	}
	return TRUE;
}

BOOL
WINAPI
SaferCloseLevel(
	HANDLE hLevelHandle
	)
{
	UNREFERENCED_PARAMETER(hLevelHandle);
	return TRUE;
}

BOOL
WINAPI
SaferRecordEventLogEntry(
	HANDLE hLevel,
	LPCWSTR szTargetPath,
	LPVOID lpReserved
	)
{
	UNREFERENCED_PARAMETER(hLevel);
	UNREFERENCED_PARAMETER(szTargetPath);
	UNREFERENCED_PARAMETER(lpReserved);
	return TRUE;
}

LONG
WINAPI
RegCreateKeyW(
	HKEY hKey,
	LPCWSTR lpSubKey,
	PHKEY phkResult
	)
{
	if (phkResult == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	if (lpSubKey == NULL || lpSubKey[0] == L'\0') {
		*phkResult = hKey;
		return ERROR_SUCCESS;
	}
	return RegCreateKeyExW(
		hKey,
		lpSubKey,
		0,
		NULL,
		REG_OPTION_NON_VOLATILE,
		KEY_ALL_ACCESS,
		NULL,
		phkResult,
		NULL
	);
}

LONG
WINAPI
RegCreateKeyA(
	HKEY hKey,
	LPCSTR lpSubKey,
	PHKEY phkResult
	)
{
	if (phkResult == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	if (lpSubKey == NULL || lpSubKey[0] == '\0') {
		*phkResult = hKey;
		return ERROR_SUCCESS;
	}
	return RegCreateKeyExA(
		hKey,
		lpSubKey,
		0,
		NULL,
		REG_OPTION_NON_VOLATILE,
		KEY_ALL_ACCESS,
		NULL,
		phkResult,
		NULL
	);
}

BOOL
WINAPI
IsTextUnicode(
	CONST VOID *lpv,
	int iSize,
	LPINT lpiResult
	)
{
	return RtlIsTextUnicode((PVOID)lpv, iSize, lpiResult) ? TRUE : FALSE;
}

LONG
WINAPI
RegDeleteKeyA(
	HKEY hKey,
	LPCSTR lpSubKey
	)
{
	ANSI_STRING as;
	UNICODE_STRING us;
	LONG err;

	if (lpSubKey == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	RtlInitAnsiString(&as, lpSubKey);
	if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&us, &as, TRUE))) {
		return ERROR_NOT_ENOUGH_MEMORY;
	}
	err = RegDeleteKeyW(hKey, us.Buffer);
	RtlFreeUnicodeString(&us);
	return err;
}

LONG
WINAPI
RegDeleteValueA(
	HKEY hKey,
	LPCSTR lpValueName
	)
{
	ANSI_STRING as;
	UNICODE_STRING us;
	LONG err;

	if (lpValueName == NULL || lpValueName[0] == '\0') {
		return RegDeleteValueW(hKey, L"");
	}
	RtlInitAnsiString(&as, lpValueName);
	if (!NT_SUCCESS(RtlAnsiStringToUnicodeString(&us, &as, TRUE))) {
		return ERROR_NOT_ENOUGH_MEMORY;
	}
	err = RegDeleteValueW(hKey, us.Buffer);
	RtlFreeUnicodeString(&us);
	return err;
}

LONG
WINAPI
RegEnumKeyExA(
	HKEY hKey,
	DWORD dwIndex,
	LPSTR lpName,
	LPDWORD lpcchName,
	LPDWORD lpReserved,
	LPSTR lpClass,
	LPDWORD lpcchClass,
	PFILETIME lpftLastWriteTime
	)
{
	WCHAR wName[260];
	DWORD wNameLen = 260;
	LONG err;
	ULONG aBytes = 0;

	if (lpName == NULL || lpcchName == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	err = RegEnumKeyExW(hKey, dwIndex, wName, &wNameLen, lpReserved, NULL, NULL, lpftLastWriteTime);
	if (err != ERROR_SUCCESS) {
		return err;
	}
	RtlUnicodeToMultiByteSize(&aBytes, wName, wNameLen * sizeof(WCHAR));
	if (*lpcchName <= aBytes) {
		*lpcchName = aBytes;
		return ERROR_MORE_DATA;
	}
	RtlUnicodeToMultiByteN(lpName, *lpcchName - 1, &aBytes, wName, wNameLen * sizeof(WCHAR));
	lpName[aBytes] = '\0';
	*lpcchName = aBytes;
	if (lpClass != NULL && lpcchClass != NULL && *lpcchClass > 0) {
		lpClass[0] = '\0';
		*lpcchClass = 0;
	}
	return ERROR_SUCCESS;
}

LONG
WINAPI
RegEnumKeyA(
	HKEY hKey,
	DWORD dwIndex,
	LPSTR lpName,
	DWORD cchName
	)
{
	DWORD len = cchName;
	return RegEnumKeyExA(hKey, dwIndex, lpName, &len, NULL, NULL, NULL, NULL);
}

LONG
WINAPI
RegEnumValueA(
	HKEY hKey,
	DWORD dwIndex,
	LPSTR lpValueName,
	LPDWORD lpcchValueName,
	LPDWORD lpReserved,
	LPDWORD lpType,
	LPBYTE lpData,
	LPDWORD lpcbData
	)
{
	WCHAR wName[512];
	DWORD wNameLen = 512;
	DWORD type = 0;
	DWORD wDataLen = 0;
	LONG err;
	ULONG aNameBytes = 0;

	if (lpValueName == NULL || lpcchValueName == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	err = RegEnumValueW(hKey, dwIndex, wName, &wNameLen, lpReserved, &type, NULL, &wDataLen);
	if (err != ERROR_SUCCESS) {
		return err;
	}
	RtlUnicodeToMultiByteSize(&aNameBytes, wName, wNameLen * sizeof(WCHAR));
	if (*lpcchValueName <= aNameBytes) {
		*lpcchValueName = aNameBytes;
		return ERROR_MORE_DATA;
	}
	if (lpType != NULL) {
		*lpType = type;
	}
	if (lpcbData != NULL) {
		if (type == REG_SZ || type == REG_EXPAND_SZ || type == REG_MULTI_SZ) {
			PWSTR wBuf = (PWSTR)RtlAllocateHeap(RtlProcessHeap(), 0, wDataLen + sizeof(WCHAR));
			ULONG aBytes = 0;
			DWORD tmpNameLen = 512;
			if (wBuf == NULL) {
				return ERROR_NOT_ENOUGH_MEMORY;
			}
			err = RegEnumValueW(hKey, dwIndex, wName, &tmpNameLen, lpReserved, &type, (LPBYTE)wBuf, &wDataLen);
			if (err != ERROR_SUCCESS) {
				RtlFreeHeap(RtlProcessHeap(), 0, wBuf);
				return err;
			}
			RtlUnicodeToMultiByteSize(&aBytes, wBuf, wDataLen);
			if (lpData != NULL) {
				if (*lpcbData < aBytes) {
					*lpcbData = aBytes;
					RtlFreeHeap(RtlProcessHeap(), 0, wBuf);
					return ERROR_MORE_DATA;
				}
				RtlUnicodeToMultiByteN((PCHAR)lpData, *lpcbData, &aBytes, wBuf, wDataLen);
			}
			*lpcbData = aBytes;
			RtlFreeHeap(RtlProcessHeap(), 0, wBuf);
		} else {
			DWORD tmpNameLen = 512;
			err = RegEnumValueW(hKey, dwIndex, wName, &tmpNameLen, lpReserved, lpType, lpData, lpcbData);
			if (err != ERROR_SUCCESS) {
				return err;
			}
		}
	}
	RtlUnicodeToMultiByteN(lpValueName, *lpcchValueName - 1, &aNameBytes, wName, wNameLen * sizeof(WCHAR));
	lpValueName[aNameBytes] = '\0';
	*lpcchValueName = aNameBytes;
	return ERROR_SUCCESS;
}

LONG
WINAPI
RegQueryInfoKeyA(
	HKEY hKey,
	LPSTR lpClass,
	LPDWORD lpcchClass,
	LPDWORD lpReserved,
	LPDWORD lpcSubKeys,
	LPDWORD lpcbMaxSubKeyLen,
	LPDWORD lpcbMaxClassLen,
	LPDWORD lpcValues,
	LPDWORD lpcbMaxValueNameLen,
	LPDWORD lpcbMaxValueLen,
	LPDWORD lpcbSecurityDescriptor,
	PFILETIME lpftLastWriteTime
	)
{
	WCHAR stackCls[256];
	LPWSTR wCls = NULL;
	DWORD wCap = 0;
	LONG err;

	if (lpClass != NULL) {
		if (lpcchClass == NULL) {
			return ERROR_INVALID_PARAMETER;
		}
		wCls = stackCls;
		wCap = RTL_NUMBER_OF(stackCls);
	}
	err = RegQueryInfoKeyW(
		hKey,
		wCls,
		lpClass != NULL ? &wCap : lpcchClass,
		lpReserved,
		lpcSubKeys,
		lpcbMaxSubKeyLen,
		lpcbMaxClassLen,
		lpcValues,
		lpcbMaxValueNameLen,
		lpcbMaxValueLen,
		lpcbSecurityDescriptor,
		lpftLastWriteTime
	);
	if (err == ERROR_MORE_DATA && lpClass != NULL) {
		wCap += 1;
		wCls = (LPWSTR)RtlAllocateHeap(RtlProcessHeap(), 0, wCap * sizeof(WCHAR));
		if (wCls == NULL) {
			return ERROR_NOT_ENOUGH_MEMORY;
		}
		err = RegQueryInfoKeyW(
			hKey,
			wCls,
			&wCap,
			lpReserved,
			lpcSubKeys,
			lpcbMaxSubKeyLen,
			lpcbMaxClassLen,
			lpcValues,
			lpcbMaxValueNameLen,
			lpcbMaxValueLen,
			lpcbSecurityDescriptor,
			lpftLastWriteTime
		);
	}
	if (err == ERROR_SUCCESS && lpClass != NULL) {
		ULONG ansiLen = 0;
		ULONG written = 0;
		RtlUnicodeToMultiByteSize(&ansiLen, wCls, wCap * sizeof(WCHAR));
		if (ansiLen + 1 > *lpcchClass) {
			*lpcchClass = ansiLen;
			err = ERROR_MORE_DATA;
		} else {
			if (ansiLen > 0) {
				RtlUnicodeToMultiByteN(lpClass, ansiLen, &written, wCls, wCap * sizeof(WCHAR));
			}
			lpClass[written] = '\0';
			*lpcchClass = written;
		}
	}
	if (wCls != NULL && wCls != stackCls) {
		RtlFreeHeap(RtlProcessHeap(), 0, wCls);
	}
	return err;
}

BOOL
WINAPI
AddAccessDeniedAce(
	PACL pAcl,
	DWORD dwAceRevision,
	DWORD AccessMask,
	PSID pSid
	)
{
	return AdvSetLastErrorFromStatus(RtlAddAccessDeniedAce(pAcl, dwAceRevision, AccessMask, pSid));
}

BOOL
WINAPI
GetAce(
	PACL pAcl,
	DWORD dwAceIndex,
	LPVOID *pAce
	)
{
	return AdvSetLastErrorFromStatus(RtlGetAce(pAcl, dwAceIndex, pAce));
}

BOOL
WINAPI
LookupPrivilegeValueW(
	LPCWSTR lpSystemName,
	LPCWSTR lpName,
	PLUID lpLuid
	)
{
	static const struct {
		LPCWSTR Name;
		ULONG LowPart;
	} table[] = {
		{ L"SeCreateTokenPrivilege", 2 },
		{ L"SeAssignPrimaryTokenPrivilege", 3 },
		{ L"SeLockMemoryPrivilege", 4 },
		{ L"SeIncreaseQuotaPrivilege", 5 },
		{ L"SeMachineAccountPrivilege", 6 },
		{ L"SeTcbPrivilege", 7 },
		{ L"SeSecurityPrivilege", 8 },
		{ L"SeTakeOwnershipPrivilege", 9 },
		{ L"SeLoadDriverPrivilege", 10 },
		{ L"SeSystemProfilePrivilege", 11 },
		{ L"SeSystemtimePrivilege", 12 },
		{ L"SeProfileSingleProcessPrivilege", 13 },
		{ L"SeIncreaseBasePriorityPrivilege", 14 },
		{ L"SeCreatePagefilePrivilege", 15 },
		{ L"SeCreatePermanentPrivilege", 16 },
		{ L"SeBackupPrivilege", 17 },
		{ L"SeRestorePrivilege", 18 },
		{ L"SeShutdownPrivilege", 19 },
		{ L"SeDebugPrivilege", 20 },
		{ L"SeAuditPrivilege", 21 },
		{ L"SeSystemEnvironmentPrivilege", 22 },
		{ L"SeChangeNotifyPrivilege", 23 },
		{ L"SeRemoteShutdownPrivilege", 24 },
		{ L"SeUndockPrivilege", 25 },
		{ L"SeSyncAgentPrivilege", 26 },
		{ L"SeEnableDelegationPrivilege", 27 },
		{ L"SeManageVolumePrivilege", 28 },
		{ L"SeImpersonatePrivilege", 29 },
		{ L"SeCreateGlobalPrivilege", 30 },
	};
	SIZE_T i;

	UNREFERENCED_PARAMETER(lpSystemName);
	if (lpName == NULL || lpLuid == NULL) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	for (i = 0; i < sizeof(table) / sizeof(table[0]); ++i) {
		if (_wcsicmp(lpName, table[i].Name) == 0) {
			lpLuid->LowPart = table[i].LowPart;
			lpLuid->HighPart = 0;
			return TRUE;
		}
	}
	SetLastError(ERROR_NO_SUCH_PRIVILEGE);
	return FALSE;
}

LONG
WINAPI
RegLoadKeyW(
	HKEY hKey,
	LPCWSTR lpSubKey,
	LPCWSTR lpFile
	)
{
	HANDLE root = NULL;
	BOOLEAN closeRoot = FALSE;
	UNICODE_STRING subName;
	UNICODE_STRING ntPath;
	OBJECT_ATTRIBUTES keyOa;
	OBJECT_ATTRIBUTES fileOa;
	NTSTATUS st;

	if (lpSubKey == NULL || lpFile == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	st = AdvOpenPredefinedKey(hKey, KEY_READ, &root, &closeRoot);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	if (!RtlDosPathNameToNtPathName_U(lpFile, &ntPath, NULL, NULL)) {
		if (closeRoot) NtClose(root);
		return ERROR_PATH_NOT_FOUND;
	}
	RtlInitUnicodeString(&subName, lpSubKey);
	InitializeObjectAttributes(&keyOa, &subName, OBJ_CASE_INSENSITIVE, root, NULL);
	InitializeObjectAttributes(&fileOa, &ntPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
	st = NtLoadKey(&keyOa, &fileOa);
	RtlFreeUnicodeString(&ntPath);
	if (closeRoot) NtClose(root);
	return (LONG)RtlNtStatusToDosError(st);
}

LONG
WINAPI
RegUnLoadKeyW(
	HKEY hKey,
	LPCWSTR lpSubKey
	)
{
	HANDLE root = NULL;
	BOOLEAN closeRoot = FALSE;
	UNICODE_STRING subName;
	OBJECT_ATTRIBUTES keyOa;
	NTSTATUS st;

	if (lpSubKey == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	st = AdvOpenPredefinedKey(hKey, KEY_READ, &root, &closeRoot);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	RtlInitUnicodeString(&subName, lpSubKey);
	InitializeObjectAttributes(&keyOa, &subName, OBJ_CASE_INSENSITIVE, root, NULL);
	st = NtUnloadKey(&keyOa);
	if (closeRoot) NtClose(root);
	return (LONG)RtlNtStatusToDosError(st);
}

LONG
WINAPI
RegSaveKeyW(
	HKEY hKey,
	LPCWSTR lpFile,
	LPSECURITY_ATTRIBUTES lpSecurityAttributes
	)
{
	HANDLE key = NULL;
	BOOLEAN closeKey = FALSE;
	HANDLE hFile;
	NTSTATUS st;

	if (lpFile == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	st = AdvOpenPredefinedKey(hKey, KEY_READ, &key, &closeKey);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	hFile = CreateFileW(
		lpFile,
		GENERIC_WRITE,
		0,
		lpSecurityAttributes,
		CREATE_NEW,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);
	if (hFile == INVALID_HANDLE_VALUE) {
		LONG err = (LONG)GetLastError();
		if (closeKey) NtClose(key);
		return err;
	}
	st = NtSaveKey(key, hFile);
	CloseHandle(hFile);
	if (closeKey) NtClose(key);
	return (LONG)RtlNtStatusToDosError(st);
}

LONG
WINAPI
RegRestoreKeyW(
	HKEY hKey,
	LPCWSTR lpFile,
	DWORD dwFlags
	)
{
	HANDLE key = NULL;
	BOOLEAN closeKey = FALSE;
	HANDLE hFile;
	NTSTATUS st;

	if (lpFile == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	st = AdvOpenPredefinedKey(hKey, KEY_WRITE, &key, &closeKey);
	if (!NT_SUCCESS(st)) {
		return (LONG)RtlNtStatusToDosError(st);
	}
	hFile = CreateFileW(
		lpFile,
		GENERIC_READ,
		FILE_SHARE_READ,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);
	if (hFile == INVALID_HANDLE_VALUE) {
		LONG err = (LONG)GetLastError();
		if (closeKey) NtClose(key);
		return err;
	}
	st = NtRestoreKey(key, hFile, dwFlags);
	CloseHandle(hFile);
	if (closeKey) NtClose(key);
	return (LONG)RtlNtStatusToDosError(st);
}

LONG
WINAPI
RegConnectRegistryW(
	LPCWSTR lpMachineName,
	HKEY hKey,
	PHKEY phkResult
	)
{
	if (phkResult == NULL) {
		return ERROR_INVALID_PARAMETER;
	}
	if (lpMachineName == NULL || lpMachineName[0] == L'\0') {
		return RegOpenKeyExW(hKey, NULL, 0, MAXIMUM_ALLOWED, phkResult);
	}
	return ERROR_BAD_NETPATH;
}

VOID
WINAPI
MapGenericMask(
	PDWORD AccessMask,
	PGENERIC_MAPPING GenericMapping
	)
{
	RtlMapGenericMask(AccessMask, GenericMapping);
}

BOOL
WINAPI
SetSecurityDescriptorSacl(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	BOOL bSaclPresent,
	PACL pSacl,
	BOOL bSaclDefaulted
	)
{
	return AdvSetLastErrorFromStatus(
		RtlSetSaclSecurityDescriptor(pSecurityDescriptor, (BOOLEAN)bSaclPresent, pSacl, (BOOLEAN)bSaclDefaulted)
	);
}

BOOL
WINAPI
GetSecurityDescriptorGroup(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	PSID *pGroup,
	LPBOOL lpbGroupDefaulted
	)
{
	BOOLEAN defaulted = FALSE;
	NTSTATUS st = RtlGetGroupSecurityDescriptor(pSecurityDescriptor, pGroup, &defaulted);
	if (lpbGroupDefaulted != NULL) {
		*lpbGroupDefaulted = defaulted ? TRUE : FALSE;
	}
	return AdvSetLastErrorFromStatus(st);
}

BOOL
WINAPI
GetSecurityDescriptorControl(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	PSECURITY_DESCRIPTOR_CONTROL pControl,
	LPDWORD lpdwRevision
	)
{
	return AdvSetLastErrorFromStatus(
		RtlGetControlSecurityDescriptor(pSecurityDescriptor, pControl, lpdwRevision)
	);
}

BOOL
WINAPI
GetSecurityDescriptorDacl(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	LPBOOL lpbDaclPresent,
	PACL *pDacl,
	LPBOOL lpbDaclDefaulted
	)
{
	BOOLEAN present = FALSE;
	BOOLEAN defaulted = FALSE;
	NTSTATUS st = RtlGetDaclSecurityDescriptor(pSecurityDescriptor, &present, pDacl, &defaulted);
	if (lpbDaclPresent != NULL) *lpbDaclPresent = present ? TRUE : FALSE;
	if (lpbDaclDefaulted != NULL) *lpbDaclDefaulted = defaulted ? TRUE : FALSE;
	return AdvSetLastErrorFromStatus(st);
}

BOOL
WINAPI
GetSecurityDescriptorSacl(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	LPBOOL lpbSaclPresent,
	PACL *pSacl,
	LPBOOL lpbSaclDefaulted
	)
{
	BOOLEAN present = FALSE;
	BOOLEAN defaulted = FALSE;
	NTSTATUS st = RtlGetSaclSecurityDescriptor(pSecurityDescriptor, &present, pSacl, &defaulted);
	if (lpbSaclPresent != NULL) *lpbSaclPresent = present ? TRUE : FALSE;
	if (lpbSaclDefaulted != NULL) *lpbSaclDefaulted = defaulted ? TRUE : FALSE;
	return AdvSetLastErrorFromStatus(st);
}

PUCHAR
WINAPI
GetSidSubAuthorityCount(
	PSID pSid
	)
{
	return RtlSubAuthorityCountSid(pSid);
}

PDWORD
WINAPI
GetSidSubAuthority(
	PSID pSid,
	DWORD nSubAuthority
	)
{
	return RtlSubAuthoritySid(pSid, nSubAuthority);
}

BOOL
WINAPI
IsValidSecurityDescriptor(
	PSECURITY_DESCRIPTOR pSecurityDescriptor
	)
{
	return RtlValidSecurityDescriptor(pSecurityDescriptor) ? TRUE : FALSE;
}

BOOL
WINAPI
MakeSelfRelativeSD(
	PSECURITY_DESCRIPTOR pAbsoluteSecurityDescriptor,
	PSECURITY_DESCRIPTOR pSelfRelativeSecurityDescriptor,
	LPDWORD lpdwBufferLength
	)
{
	NTSTATUS st = RtlAbsoluteToSelfRelativeSD(
		pAbsoluteSecurityDescriptor,
		pSelfRelativeSecurityDescriptor,
		lpdwBufferLength);
	return AdvSetLastErrorFromStatus(st);
}

DWORD
WINAPI
GetSecurityDescriptorLength(
	PSECURITY_DESCRIPTOR pSecurityDescriptor
	)
{
	return RtlLengthSecurityDescriptor(pSecurityDescriptor);
}

BOOL
WINAPI
SetThreadToken(
	PHANDLE Thread,
	HANDLE Token
	)
{
	HANDLE target = (Thread != NULL) ? *Thread : NtCurrentThread();
	NTSTATUS st = NtSetInformationThread(
		target,
		ThreadImpersonationToken,
		&Token,
		sizeof(HANDLE));
	return AdvSetLastErrorFromStatus(st);
}

#ifndef FSCTL_PIPE_IMPERSONATE
#define FSCTL_PIPE_IMPERSONATE 0x0011001C
#endif

BOOL
WINAPI
ImpersonateNamedPipeClient(
	HANDLE hNamedPipe
	)
{
	IO_STATUS_BLOCK iosb;
	NTSTATUS st = NtFsControlFile(
		hNamedPipe,
		NULL,
		NULL,
		NULL,
		&iosb,
		FSCTL_PIPE_IMPERSONATE,
		NULL,
		0,
		NULL,
		0);
	return AdvSetLastErrorFromStatus(st);
}

static NTSTATUS
AdvKsecCryptMemory(
	PVOID Memory,
	ULONG MemoryLength,
	ULONG OptionFlags,
	BOOLEAN Decrypt
	)
{
	HANDLE hKsec;
	IO_STATUS_BLOCK iosb;
	ULONG ioctl;

	switch (OptionFlags) {
	case 0:
		ioctl = Decrypt ? IOCTL_KSEC_DECRYPT_MEMORY : IOCTL_KSEC_ENCRYPT_MEMORY;
		break;
	case RTL_ENCRYPT_OPTION_CROSS_PROCESS:
		ioctl = Decrypt ? IOCTL_KSEC_DECRYPT_MEMORY_CROSS_PROC : IOCTL_KSEC_ENCRYPT_MEMORY_CROSS_PROC;
		break;
	case RTL_ENCRYPT_OPTION_SAME_LOGON:
		ioctl = Decrypt ? IOCTL_KSEC_DECRYPT_MEMORY_SAME_LOGON : IOCTL_KSEC_ENCRYPT_MEMORY_SAME_LOGON;
		break;
	default:
		return STATUS_INVALID_PARAMETER;
	}

	hKsec = AdvGetKsecDevice();
	if (!hKsec)
		return STATUS_UNSUCCESSFUL;

	return NtDeviceIoControlFile(
		hKsec,
		NULL,
		NULL,
		NULL,
		&iosb,
		ioctl,
		Memory,
		MemoryLength,
		Memory,
		MemoryLength
	);
}

BOOL
WINAPI
SystemFunction035(
	LPCSTR lpszDllFilePath
	)
{
	/* PowerXP builds do not ship Microsoft Authenticode .sig sidecars for SSPI DLLs. */
	(void)lpszDllFilePath;
	return TRUE;
}

NTSTATUS
WINAPI
SystemFunction040(
	PVOID Memory,
	ULONG MemoryLength,
	ULONG OptionFlags
	)
{
	return AdvKsecCryptMemory(Memory, MemoryLength, OptionFlags, FALSE);
}

NTSTATUS
WINAPI
SystemFunction041(
	PVOID Memory,
	ULONG MemoryLength,
	ULONG OptionFlags
	)
{
	return AdvKsecCryptMemory(Memory, MemoryLength, OptionFlags, TRUE);
}

ULONG
__cdecl
TraceMessage(
	ULONG64 LoggerHandle,
	ULONG MessageFlags,
	LPGUID MessageGuid,
	USHORT MessageNumber,
	...
	)
{
	(void)LoggerHandle;
	(void)MessageFlags;
	(void)MessageGuid;
	(void)MessageNumber;
	return ERROR_SUCCESS;
}

BOOL
WINAPI
LookupAccountNameW(
	LPCWSTR lpSystemName,
	LPCWSTR lpAccountName,
	PSID Sid,
	LPDWORD cbSid,
	LPWSTR ReferencedDomainName,
	LPDWORD cchReferencedDomainName,
	PSID_NAME_USE peUse
	)
{
	(void)lpSystemName;
	(void)lpAccountName;
	(void)Sid;
	(void)cbSid;
	(void)ReferencedDomainName;
	(void)cchReferencedDomainName;
	(void)peUse;
	SetLastError(ERROR_NONE_MAPPED);
	return FALSE;
}

BOOL
WINAPI
AccessCheck(
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	HANDLE ClientToken,
	DWORD DesiredAccess,
	PGENERIC_MAPPING GenericMapping,
	PPRIVILEGE_SET PrivilegeSet,
	LPDWORD PrivilegeSetLength,
	LPDWORD GrantedAccess,
	LPBOOL AccessStatus
	)
{
	NTSTATUS access_st = STATUS_SUCCESS;
	NTSTATUS st = NtAccessCheck(
		pSecurityDescriptor,
		ClientToken,
		DesiredAccess,
		GenericMapping,
		PrivilegeSet,
		PrivilegeSetLength,
		GrantedAccess,
		&access_st);
	if (!NT_SUCCESS(st)) {
		return AdvSetLastErrorFromStatus(st);
	}
	if (AccessStatus != NULL) {
		*AccessStatus = NT_SUCCESS(access_st) ? TRUE : FALSE;
	}
	if (!NT_SUCCESS(access_st)) {
		SetLastError(RtlNtStatusToDosError(access_st));
	}
	return TRUE;
}

BOOL
WINAPI
AllocateLocallyUniqueId(
	PLUID Luid
	)
{
	NTSTATUS st = NtAllocateLocallyUniqueId(Luid);
	return AdvSetLastErrorFromStatus(st);
}

BOOL
WINAPI
DuplicateToken(
	HANDLE ExistingTokenHandle,
	SECURITY_IMPERSONATION_LEVEL ImpersonationLevel,
	PHANDLE DuplicateTokenHandle
	)
{
	SECURITY_QUALITY_OF_SERVICE sqos;
	OBJECT_ATTRIBUTES oa;
	NTSTATUS st;

	sqos.Length = sizeof(sqos);
	sqos.ImpersonationLevel = ImpersonationLevel;
	sqos.ContextTrackingMode = SECURITY_STATIC_TRACKING;
	sqos.EffectiveOnly = FALSE;

	InitializeObjectAttributes(&oa, NULL, 0, NULL, NULL);
	oa.SecurityQualityOfService = &sqos;

	st = NtDuplicateToken(
		ExistingTokenHandle,
		TOKEN_IMPERSONATE | TOKEN_QUERY,
		&oa,
		FALSE,
		TokenImpersonation,
		DuplicateTokenHandle);
	return AdvSetLastErrorFromStatus(st);
}

BOOL
WINAPI
CryptAcquireContextA(
	HCRYPTPROV *phProv,
	LPCSTR pszContainer,
	LPCSTR pszProvider,
	DWORD dwProvType,
	DWORD dwFlags
	)
{
	(void)pszContainer;
	(void)pszProvider;
	(void)dwProvType;
	if ((dwFlags & CRYPT_VERIFYCONTEXT) && phProv) {
		*phProv = (HCRYPTPROV)0x1001;
		return TRUE;
	}
	if (phProv) *phProv = 0;
	SetLastError(NTE_PROVIDER_DLL_FAIL);
	return FALSE;
}

BOOL
WINAPI
CryptAcquireContextW(
	HCRYPTPROV *phProv,
	LPCWSTR pszContainer,
	LPCWSTR pszProvider,
	DWORD dwProvType,
	DWORD dwFlags
	)
{
	(void)pszContainer;
	(void)pszProvider;
	(void)dwProvType;
	if ((dwFlags & CRYPT_VERIFYCONTEXT) && phProv) {
		*phProv = (HCRYPTPROV)0x1001;
		return TRUE;
	}
	if (phProv) *phProv = 0;
	SetLastError(NTE_PROVIDER_DLL_FAIL);
	return FALSE;
}

BOOL
WINAPI
CryptGenRandom(
	HCRYPTPROV hProv,
	DWORD dwLen,
	BYTE *pbBuffer
	)
{
	(void)hProv;
	if (!pbBuffer && dwLen) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	if (!SystemFunction036(pbBuffer, dwLen)) {
		SetLastError(NTE_FAIL);
		return FALSE;
	}
	return TRUE;
}

BOOL
WINAPI
CryptReleaseContext(
	HCRYPTPROV hProv,
	DWORD dwFlags
	)
{
	(void)hProv;
	(void)dwFlags;
	return TRUE;
}

DWORD
WINAPI
DuplicateEncryptionInfoFile(
	LPCWSTR SrcFileName,
	LPCWSTR DstFileName,
	DWORD dwCreationDistribution,
	DWORD dwAttributes,
	LPSECURITY_ATTRIBUTES lpSecurityAttributes
	)
{
	(void)SrcFileName;
	(void)DstFileName;
	(void)dwCreationDistribution;
	(void)dwAttributes;
	(void)lpSecurityAttributes;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD
WINAPI
InstallApplication(
	PVOID pInstallInfo
	)
{
	(void)pInstallInfo;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

LONG
WINAPI
RegNotifyChangeKeyValue(
	HKEY hKey,
	BOOL bWatchSubtree,
	DWORD dwNotifyFilter,
	HANDLE hEvent,
	BOOL fAsynchronous
	)
{
	/* An asynchronous provider notification can complete after we return.
	 * Like XP's local registry client, we never read the completion block. */
	static IO_STATUS_BLOCK iosb;
	HANDLE hReal = NULL;
	BOOLEAN needClose = FALSE;
	NTSTATUS st;

	if (fAsynchronous && !hEvent)
		return ERROR_INVALID_PARAMETER;
	st = AdvOpenPredefinedKey(hKey, KEY_NOTIFY, &hReal, &needClose);
	if (!NT_SUCCESS(st))
		return RtlNtStatusToDosError(st);

	st = NtNotifyChangeKey(
		hReal,
		hEvent,
		NULL,
		NULL,
		&iosb,
		dwNotifyFilter,
		bWatchSubtree ? TRUE : FALSE,
		NULL,
		0,
		fAsynchronous ? TRUE : FALSE);
	if (needClose)
		NtClose(hReal);
	if (st == STATUS_PENDING)
		return ERROR_SUCCESS;
	return NT_SUCCESS(st) ? ERROR_SUCCESS : RtlNtStatusToDosError(st);
}

LONG
WINAPI
RegQueryValueA(
	HKEY hKey,
	LPCSTR lpSubKey,
	LPSTR lpData,
	PLONG lpcbData
	)
{
	HKEY hSub = hKey;
	LONG rc;
	DWORD type = 0;
	DWORD cb;

	if (lpSubKey != NULL && lpSubKey[0] != '\0') {
		rc = RegOpenKeyExA(hKey, lpSubKey, 0, KEY_QUERY_VALUE, &hSub);
		if (rc != ERROR_SUCCESS)
			return rc;
	}
	cb = (lpcbData != NULL) ? (DWORD)(*lpcbData) : 0;
	rc = RegQueryValueExA(hSub, "", NULL, &type, (LPBYTE)lpData, lpcbData ? &cb : NULL);
	if (lpcbData != NULL)
		*lpcbData = (LONG)cb;
	if (hSub != hKey)
		RegCloseKey(hSub);
	return rc;
}

LONG
WINAPI
RegSetValueA(
	HKEY hKey,
	LPCSTR lpSubKey,
	DWORD dwType,
	LPCSTR lpData,
	DWORD cbData
	)
{
	HKEY hSub = hKey;
	LONG rc;

	if (dwType != REG_SZ)
		return ERROR_INVALID_PARAMETER;
	if (lpSubKey != NULL && lpSubKey[0] != '\0') {
		rc = RegCreateKeyExA(hKey, lpSubKey, 0, NULL, 0, KEY_SET_VALUE, NULL, &hSub, NULL);
		if (rc != ERROR_SUCCESS)
			return rc;
	}
	if (lpData != NULL)
		cbData = (DWORD)strlen(lpData) + 1;
	rc = RegSetValueExA(hSub, "", 0, REG_SZ, (const BYTE *)lpData, cbData);
	if (hSub != hKey)
		RegCloseKey(hSub);
	return rc;
}

BOOL
WINAPI
CheckTokenMembership(
	HANDLE TokenHandle,
	PSID SidToCheck,
	PBOOL IsMember
	)
{
	HANDLE hTok = TokenHandle;
	BOOLEAN needClose = FALSE;
	ULONG len = 0;
	PTOKEN_GROUPS groups = NULL;
	NTSTATUS st;
	ULONG i;

	if (IsMember == NULL || SidToCheck == NULL) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	*IsMember = FALSE;
	if (hTok == NULL) {
		st = NtOpenThreadToken(NtCurrentThread(), TOKEN_QUERY, TRUE, &hTok);
		if (!NT_SUCCESS(st))
			st = NtOpenProcessToken(NtCurrentProcess(), TOKEN_QUERY, &hTok);
		if (!NT_SUCCESS(st)) {
			SetLastError(RtlNtStatusToDosError(st));
			return FALSE;
		}
		needClose = TRUE;
	}
	st = NtQueryInformationToken(hTok, TokenGroups, NULL, 0, &len);
	if (st == STATUS_BUFFER_TOO_SMALL && len > 0) {
		groups = (PTOKEN_GROUPS)RtlAllocateHeap(RtlProcessHeap(), 0, len);
		if (groups != NULL) {
			st = NtQueryInformationToken(hTok, TokenGroups, groups, len, &len);
			if (NT_SUCCESS(st)) {
				for (i = 0; i < groups->GroupCount; i++) {
					if ((groups->Groups[i].Attributes & SE_GROUP_ENABLED) &&
					    RtlEqualSid(groups->Groups[i].Sid, SidToCheck)) {
						*IsMember = TRUE;
						break;
					}
				}
			}
			RtlFreeHeap(RtlProcessHeap(), 0, groups);
		}
	}
	if (needClose)
		NtClose(hTok);
	return TRUE;
}

BOOL
WINAPI
ConvertSidToStringSidW(
	PSID Sid,
	LPWSTR *StringSid
	)
{
	UNICODE_STRING us;
	NTSTATUS st;
	LPWSTR buf;

	if (Sid == NULL || StringSid == NULL) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	*StringSid = NULL;
	st = RtlConvertSidToUnicodeString(&us, Sid, TRUE);
	if (!NT_SUCCESS(st)) {
		SetLastError(RtlNtStatusToDosError(st));
		return FALSE;
	}
	buf = (LPWSTR)LocalAlloc(LMEM_FIXED, us.Length + sizeof(WCHAR));
	if (buf == NULL) {
		RtlFreeUnicodeString(&us);
		SetLastError(ERROR_NOT_ENOUGH_MEMORY);
		return FALSE;
	}
	memcpy(buf, us.Buffer, us.Length);
	buf[us.Length / sizeof(WCHAR)] = L'\0';
	RtlFreeUnicodeString(&us);
	*StringSid = buf;
	return TRUE;
}

BOOL
WINAPI
CreateProcessWithLogonW(
	LPCWSTR lpUsername,
	LPCWSTR lpDomain,
	LPCWSTR lpPassword,
	DWORD dwLogonFlags,
	LPCWSTR lpApplicationName,
	LPWSTR lpCommandLine,
	DWORD dwCreationFlags,
	LPVOID lpEnvironment,
	LPCWSTR lpCurrentDirectory,
	LPSTARTUPINFOW lpStartupInfo,
	LPPROCESS_INFORMATION lpProcessInformation
	)
{
	(void)lpUsername; (void)lpDomain; (void)lpPassword; (void)dwLogonFlags;
	(void)lpApplicationName; (void)lpCommandLine; (void)dwCreationFlags;
	(void)lpEnvironment; (void)lpCurrentDirectory; (void)lpStartupInfo;
	(void)lpProcessInformation;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL
WINAPI
DecryptFileW(
	LPCWSTR lpFileName,
	DWORD dwReserved
	)
{
	(void)lpFileName; (void)dwReserved;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL
WINAPI
EncryptFileW(
	LPCWSTR lpFileName
	)
{
	(void)lpFileName;
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

DWORD
WINAPI
GetNamedSecurityInfoW(
	LPWSTR pObjectName,
	DWORD ObjectType,
	SECURITY_INFORMATION SecurityInfo,
	PSID *ppsidOwner,
	PSID *ppsidGroup,
	PACL *ppDacl,
	PACL *ppSacl,
	PSECURITY_DESCRIPTOR *ppSecurityDescriptor
	)
{
	(void)pObjectName; (void)ObjectType; (void)SecurityInfo;
	if (ppsidOwner) *ppsidOwner = NULL;
	if (ppsidGroup) *ppsidGroup = NULL;
	if (ppDacl) *ppDacl = NULL;
	if (ppSacl) *ppSacl = NULL;
	if (ppSecurityDescriptor) *ppSecurityDescriptor = NULL;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD
WINAPI
SetNamedSecurityInfoW(
	LPWSTR pObjectName,
	DWORD ObjectType,
	SECURITY_INFORMATION SecurityInfo,
	PSID psidOwner,
	PSID psidGroup,
	PACL pDacl,
	PACL pSacl
	)
{
	(void)pObjectName; (void)ObjectType; (void)SecurityInfo;
	(void)psidOwner; (void)psidGroup; (void)pDacl; (void)pSacl;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD
WINAPI
TreeResetNamedSecurityInfoW(
	LPWSTR pObjectName,
	DWORD ObjectType,
	SECURITY_INFORMATION SecurityInfo,
	PSID pOwner,
	PSID pGroup,
	PACL pDacl,
	PACL pSacl,
	BOOL KeepExplicit,
	PVOID fnProgress,
	DWORD ProgressInvokeSetting,
	PVOID Args
	)
{
	(void)pObjectName; (void)ObjectType; (void)SecurityInfo;
	(void)pOwner; (void)pGroup; (void)pDacl; (void)pSacl;
	(void)KeepExplicit; (void)fnProgress; (void)ProgressInvokeSetting; (void)Args;
	return ERROR_CALL_NOT_IMPLEMENTED;
}

LONG
WINAPI
RegSetKeySecurity(
	HKEY hKey,
	SECURITY_INFORMATION SecurityInformation,
	PSECURITY_DESCRIPTOR pSecurityDescriptor
	)
{
	HANDLE hReal = NULL;
	BOOLEAN needClose = FALSE;
	NTSTATUS st;

	st = AdvOpenPredefinedKey(hKey, WRITE_DAC | WRITE_OWNER, &hReal, &needClose);
	if (!NT_SUCCESS(st))
		return RtlNtStatusToDosError(st);
	st = NtSetSecurityObject(hReal, SecurityInformation, pSecurityDescriptor);
	if (needClose)
		NtClose(hReal);
	return NT_SUCCESS(st) ? ERROR_SUCCESS : RtlNtStatusToDosError(st);
}

BOOL
WINAPI
SetFileSecurityW(
	LPCWSTR lpFileName,
	SECURITY_INFORMATION SecurityInformation,
	PSECURITY_DESCRIPTOR pSecurityDescriptor
	)
{
	HANDLE hFile;
	NTSTATUS st;
	DWORD access = 0;

	if (SecurityInformation & (OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION))
		access |= WRITE_OWNER;
	if (SecurityInformation & DACL_SECURITY_INFORMATION)
		access |= WRITE_DAC;
	if (SecurityInformation & SACL_SECURITY_INFORMATION)
		access |= ACCESS_SYSTEM_SECURITY;
	if (access == 0)
		access = WRITE_DAC;
	hFile = CreateFileW(lpFileName, access, FILE_SHARE_READ | FILE_SHARE_WRITE,
		NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return FALSE;
	st = NtSetSecurityObject(hFile, SecurityInformation, pSecurityDescriptor);
	CloseHandle(hFile);
	if (!NT_SUCCESS(st)) {
		SetLastError(RtlNtStatusToDosError(st));
		return FALSE;
	}
	return TRUE;
}

BOOL
WINAPI
SaferCreateLevel(
	DWORD dwScopeId,
	DWORD dwLevelId,
	DWORD OpenFlags,
	PVOID *pLevelHandle,
	LPVOID lpReserved
	)
{
	(void)dwScopeId; (void)dwLevelId; (void)OpenFlags; (void)lpReserved;
	if (pLevelHandle)
		*pLevelHandle = (PVOID)(ULONG_PTR)0x5AFEE001;
	return TRUE;
}

BOOL
WINAPI
SaferGetLevelInformation(
	PVOID LevelHandle,
	DWORD dwInfoType,
	LPVOID lpQueryBuffer,
	DWORD dwInBufferSize,
	LPDWORD lpdwOutBufferSize
	)
{
	(void)LevelHandle; (void)dwInfoType; (void)lpQueryBuffer; (void)dwInBufferSize;
	if (lpdwOutBufferSize) *lpdwOutBufferSize = 0;
	SetLastError(ERROR_NOT_FOUND);
	return FALSE;
}

BOOL
WINAPI
SaferGetPolicyInformation(
	DWORD dwScopeId,
	DWORD SaferPolicyInfoClass,
	DWORD InfoBufferSize,
	PVOID InfoBuffer,
	PDWORD InfoBufferRetSize,
	LPVOID lpReserved
	)
{
	(void)dwScopeId; (void)SaferPolicyInfoClass; (void)InfoBufferSize;
	(void)InfoBuffer; (void)lpReserved;
	if (InfoBufferRetSize) *InfoBufferRetSize = 0;
	SetLastError(ERROR_NOT_FOUND);
	return FALSE;
}

BOOL
WINAPI
SaferiIsExecutableFileType(
	LPCWSTR szFullPathname,
	BOOLEAN bFromShellExecute
	)
{
	(void)szFullPathname; (void)bFromShellExecute;
	return FALSE;
}

BOOL
WINAPI
GetAclInformation(
	PACL pAcl,
	LPVOID pAclInformation,
	DWORD nAclInformationLength,
	ACL_INFORMATION_CLASS dwAclInformationClass
	)
{
	return AdvSetLastErrorFromStatus(
		RtlQueryInformationAcl(pAcl, pAclInformation, nAclInformationLength, dwAclInformationClass));
}

BOOL
WINAPI
DeleteAce(
	PACL pAcl,
	DWORD dwAceIndex
	)
{
	return AdvSetLastErrorFromStatus(RtlDeleteAce(pAcl, dwAceIndex));
}

BOOL
WINAPI
AddAce(
	PACL pAcl,
	DWORD dwAceRevision,
	DWORD dwStartingAceIndex,
	LPVOID pAceList,
	DWORD nAceListLength
	)
{
	return AdvSetLastErrorFromStatus(
		RtlAddAce(pAcl, dwAceRevision, dwStartingAceIndex, pAceList, nAceListLength));
}

BOOL
WINAPI
IsValidAcl(
	PACL pAcl
	)
{
	return RtlValidAcl(pAcl) ? TRUE : FALSE;
}

BOOL
WINAPI
GetKernelObjectSecurity(
	HANDLE Handle,
	SECURITY_INFORMATION RequestedInformation,
	PSECURITY_DESCRIPTOR pSecurityDescriptor,
	DWORD nLength,
	LPDWORD lpnLengthNeeded
	)
{
	return AdvSetLastErrorFromStatus(
		NtQuerySecurityObject(Handle, RequestedInformation, pSecurityDescriptor, nLength, lpnLengthNeeded));
}

BOOL
WINAPI
LookupAccountNameA(
	LPCSTR lpSystemName,
	LPCSTR lpAccountName,
	PSID Sid,
	LPDWORD cbSid,
	LPSTR ReferencedDomainName,
	LPDWORD cchReferencedDomainName,
	PSID_NAME_USE peUse
	)
{
	(void)lpSystemName; (void)lpAccountName; (void)Sid; (void)cbSid;
	(void)ReferencedDomainName; (void)cchReferencedDomainName; (void)peUse;
	SetLastError(ERROR_NONE_MAPPED);
	return FALSE;
}

BOOL
WINAPI
LookupPrivilegeValueA(
	LPCSTR lpSystemName,
	LPCSTR lpName,
	PLUID lpLuid
	)
{
	WCHAR wSys[128], wName[128];
	LPCWSTR pSys = NULL;
	if (lpSystemName) {
		if (!MultiByteToWideChar(CP_ACP, 0, lpSystemName, -1, wSys, 128))
			return FALSE;
		pSys = wSys;
	}
	if (!lpName || !MultiByteToWideChar(CP_ACP, 0, lpName, -1, wName, 128))
		return FALSE;
	return LookupPrivilegeValueW(pSys, wName, lpLuid);
}

static BOOL
AdvExtractDomainSid(PSID pSid, SID *outDom)
{
	static const SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
	UCHAR count;
	ULONG i;
	if (!pSid || !RtlValidSid(pSid))
		return FALSE;
	count = *RtlSubAuthorityCountSid(pSid);
	if (RtlEqualMemory(RtlIdentifierAuthoritySid(pSid), &ntAuth, sizeof(ntAuth)) &&
		count >= 1 && *RtlSubAuthoritySid(pSid, 0) == SECURITY_NT_NON_UNIQUE) {
		if (count < 4)
			return FALSE;
		RtlInitializeSid(outDom, (PSID_IDENTIFIER_AUTHORITY)&ntAuth, 4);
		for (i = 0; i < 4; i++)
			*RtlSubAuthoritySid(outDom, i) = *RtlSubAuthoritySid(pSid, i);
		return TRUE;
	}
	return FALSE;
}

BOOL
WINAPI
EqualDomainSid(
	PSID pSid1,
	PSID pSid2,
	BOOL *pfEqual
	)
{
	UCHAR dom1[SECURITY_MAX_SID_SIZE], dom2[SECURITY_MAX_SID_SIZE];
	if (!pfEqual || !pSid1 || !pSid2 || !RtlValidSid(pSid1) || !RtlValidSid(pSid2)) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	if (!AdvExtractDomainSid(pSid1, (SID *)dom1) || !AdvExtractDomainSid(pSid2, (SID *)dom2)) {
		SetLastError(ERROR_NON_DOMAIN_SID);
		return FALSE;
	}
	*pfEqual = RtlEqualSid((PSID)dom1, (PSID)dom2) ? TRUE : FALSE;
	return TRUE;
}

BOOL
WINAPI
GetWindowsAccountDomainSid(
	PSID pSid,
	PSID pDomainSid,
	DWORD *cbDomainSid
	)
{
	UCHAR dom[SECURITY_MAX_SID_SIZE];
	ULONG len;
	if (!cbDomainSid || !pSid || !RtlValidSid(pSid)) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	if (!AdvExtractDomainSid(pSid, (SID *)dom)) {
		SetLastError(ERROR_NON_DOMAIN_SID);
		return FALSE;
	}
	len = RtlLengthSid((PSID)dom);
	if (*cbDomainSid < len || !pDomainSid) {
		*cbDomainSid = len;
		SetLastError(ERROR_INSUFFICIENT_BUFFER);
		return FALSE;
	}
	RtlCopySid(*cbDomainSid, pDomainSid, (PSID)dom);
	*cbDomainSid = len;
	return TRUE;
}

BOOL
WINAPI
IsTokenRestricted(
	HANDLE TokenHandle
	)
{
	ULONG needed = 0;
	NTSTATUS st = NtQueryInformationToken(
		TokenHandle, TokenRestrictedSids, NULL, 0, &needed);
	if (st == STATUS_BUFFER_TOO_SMALL && needed > sizeof(TOKEN_GROUPS)) {
		PTOKEN_GROUPS groups = (PTOKEN_GROUPS)HeapAlloc(GetProcessHeap(), 0, needed);
		if (groups) {
			BOOL restricted = FALSE;
			if (NT_SUCCESS(NtQueryInformationToken(
					TokenHandle, TokenRestrictedSids, groups, needed, &needed))) {
				restricted = groups->GroupCount > 0;
			}
			HeapFree(GetProcessHeap(), 0, groups);
			return restricted;
		}
	}
	return FALSE;
}

ULONG
WINAPI
RegisterTraceGuidsW(
	PVOID RequestAddress,
	PVOID RequestContext,
	LPCGUID ControlGuid,
	ULONG GuidCount,
	PVOID TraceGuidReg,
	LPCWSTR MofImagePath,
	LPCWSTR MofResourceName,
	PULONG64 RegistrationHandle
	)
{
	(void)RequestAddress; (void)RequestContext; (void)ControlGuid;
	(void)GuidCount; (void)TraceGuidReg; (void)MofImagePath; (void)MofResourceName;
	if (RegistrationHandle)
		*RegistrationHandle = 1;
	return ERROR_SUCCESS;
}

ULONG64
WINAPI
GetTraceLoggerHandle(
	PVOID Buffer
	)
{
	(void)Buffer;
	return 0;
}

ULONG
WINAPI
TraceEvent(
	ULONG64 TraceHandle,
	PVOID EventTrace
	)
{
	(void)TraceHandle; (void)EventTrace;
	return ERROR_SUCCESS;
}

BOOL
WINAPI
ReportEventA(
	HANDLE hEventLog,
	WORD wType,
	WORD wCategory,
	DWORD dwEventID,
	PSID lpUserSid,
	WORD wNumStrings,
	DWORD dwDataSize,
	LPCSTR *lpStrings,
	LPVOID lpRawData
	)
{
	(void)hEventLog; (void)wType; (void)wCategory; (void)dwEventID;
	(void)lpUserSid; (void)wNumStrings; (void)dwDataSize;
	(void)lpStrings; (void)lpRawData;
	return TRUE;
}

NTSTATUS
NTAPI
ElfRegisterEventSourceW(
	PUNICODE_STRING UNCServerName,
	PUNICODE_STRING ModuleName,
	PHANDLE LogHandle
	)
{
	(void)UNCServerName; (void)ModuleName;
	if (LogHandle)
		*LogHandle = (HANDLE)(ULONG_PTR)0x454C4601;
	return STATUS_SUCCESS;
}

NTSTATUS
NTAPI
ElfReportEventW(
	HANDLE LogHandle,
	USHORT EventType,
	USHORT EventCategory,
	ULONG EventID,
	PSID UserSID,
	USHORT NumStrings,
	ULONG DataSize,
	PUNICODE_STRING *Strings,
	PVOID Data,
	USHORT Flags,
	PULONG RecordNumber,
	PULONG TimeWritten
	)
{
	(void)LogHandle; (void)EventType; (void)EventCategory; (void)EventID;
	(void)UserSID; (void)NumStrings; (void)DataSize; (void)Strings;
	(void)Data; (void)Flags;
	if (RecordNumber) *RecordNumber = 0;
	if (TimeWritten) *TimeWritten = 0;
	return STATUS_SUCCESS;
}

NTSTATUS
NTAPI
ElfDeregisterEventSource(
	HANDLE LogHandle
	)
{
	(void)LogHandle;
	return STATUS_SUCCESS;
}

UCHAR
WINAPI
GetTraceEnableLevel(
	ULONG64 TraceHandle
	)
{
	(void)TraceHandle;
	return 0;
}

PSID_IDENTIFIER_AUTHORITY
WINAPI
GetSidIdentifierAuthority(
	PSID pSid
	)
{
	return RtlIdentifierAuthoritySid(pSid);
}

BOOL
WINAPI
FindFirstFreeAce(
	PACL pAcl,
	LPVOID *pAce
	)
{
	return RtlFirstFreeAce(pAcl, pAce) ? TRUE : FALSE;
}

BOOL
WINAPI
AddAccessAllowedObjectAce(
	PACL pAcl,
	DWORD dwAceRevision,
	DWORD AceFlags,
	DWORD AccessMask,
	GUID *ObjectTypeGuid,
	GUID *InheritedObjectTypeGuid,
	PSID pSid
	)
{
	NTSTATUS st = RtlAddAccessAllowedObjectAce(
		pAcl, dwAceRevision, AceFlags, AccessMask,
		ObjectTypeGuid, InheritedObjectTypeGuid, pSid);
	if (!NT_SUCCESS(st)) {
		SetLastError(RtlNtStatusToDosError(st));
		return FALSE;
	}
	return TRUE;
}

BOOL
WINAPI
AddAccessDeniedObjectAce(
	PACL pAcl,
	DWORD dwAceRevision,
	DWORD AceFlags,
	DWORD AccessMask,
	GUID *ObjectTypeGuid,
	GUID *InheritedObjectTypeGuid,
	PSID pSid
	)
{
	NTSTATUS st = RtlAddAccessDeniedObjectAce(
		pAcl, dwAceRevision, AceFlags, AccessMask,
		ObjectTypeGuid, InheritedObjectTypeGuid, pSid);
	if (!NT_SUCCESS(st)) {
		SetLastError(RtlNtStatusToDosError(st));
		return FALSE;
	}
	return TRUE;
}

BOOL
WINAPI
AddAuditAccessAce(
	PACL pAcl,
	DWORD dwAceRevision,
	DWORD dwAccessMask,
	PSID pSid,
	BOOL bAuditSuccess,
	BOOL bAuditFailure
	)
{
	NTSTATUS st = RtlAddAuditAccessAce(
		pAcl, dwAceRevision, dwAccessMask, pSid,
		(BOOLEAN)(bAuditSuccess != FALSE),
		(BOOLEAN)(bAuditFailure != FALSE));
	if (!NT_SUCCESS(st)) {
		SetLastError(RtlNtStatusToDosError(st));
		return FALSE;
	}
	return TRUE;
}

BOOL
WINAPI
ConvertSidToStringSidA(
	PSID Sid,
	LPSTR *StringSid
	)
{
	UNICODE_STRING u;
	NTSTATUS st;
	ULONG len, i;
	LPSTR out;

	if (!Sid || !StringSid) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	*StringSid = NULL;
	st = RtlConvertSidToUnicodeString(&u, Sid, TRUE);
	if (!NT_SUCCESS(st)) {
		SetLastError(RtlNtStatusToDosError(st));
		return FALSE;
	}
	len = u.Length / sizeof(WCHAR);
	out = (LPSTR)LocalAlloc(LMEM_FIXED, len + 1);
	if (!out) {
		RtlFreeUnicodeString(&u);
		SetLastError(ERROR_NOT_ENOUGH_MEMORY);
		return FALSE;
	}
	for (i = 0; i < len; i++)
		out[i] = (CHAR)(u.Buffer[i] & 0xFF);
	out[len] = '\0';
	RtlFreeUnicodeString(&u);
	*StringSid = out;
	return TRUE;
}

LONG
WINAPI
RegReplaceKeyW(
	HKEY hKey,
	LPCWSTR lpSubKey,
	LPCWSTR lpNewFile,
	LPCWSTR lpOldFile
	)
{
	(void)hKey; (void)lpSubKey; (void)lpNewFile; (void)lpOldFile;
	return ERROR_CALL_NOT_IMPLEMENTED;
}
