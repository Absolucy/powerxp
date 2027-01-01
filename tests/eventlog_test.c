/* End-to-end client -> services.exe -> .evt checks on --service-test images. */
#include <windows.h>
#include <string.h>
#include <netevent.h>
#include "svchost_test.h"

void Log(LPCWSTR message, DWORD value);

#define EVENT_ID 0x40001234
static const BYTE payload[] = { 0x80, 0, 2, 0x7f, 4, 0xff, 6 };
static const WCHAR text[] = L"PowerXP \x03a9 event";

static BOOL CheckRecord(HANDLE log, DWORD number)
{
	DWORD buffer[1024], bytes, needed;
	EVENTLOGRECORD *r = (EVENTLOGRECORD *)buffer;
	if (!ReadEventLogW(log, EVENTLOG_SEEK_READ | EVENTLOG_FORWARDS_READ,
	                   number, buffer, sizeof(buffer), &bytes, &needed))
		return FALSE;
	if (bytes < sizeof(*r) || r->Length > bytes || r->Length < sizeof(*r) + sizeof(text) ||
	    r->RecordNumber != number || r->EventID != EVENT_ID ||
	    r->EventType != EVENTLOG_INFORMATION_TYPE || r->EventCategory != 3 ||
	    r->NumStrings != 1 || r->StringOffset > r->Length - sizeof(text) ||
	    memcmp((BYTE *)r + r->StringOffset, text, sizeof(text)) ||
	    r->DataLength != sizeof(payload) || r->DataOffset > r->Length - sizeof(payload) ||
	    memcmp((BYTE *)r + r->DataOffset, payload, sizeof(payload)) ||
	    lstrcmpW((WCHAR *)(r + 1), L"PowerXpSource")) {
		SetLastError(ERROR_INVALID_DATA);
		return FALSE;
	}
	return TRUE;
}

#define WIDEN(s) L##s
#define CHECK(call) do { if (!(call)) { Log(L"EventLog " WIDEN(#call), GetLastError()); goto done; } } while (0)

/* An unregistered source should go to Application and retain its name. */
static BOOL TestApplication(void)
{
	static const WCHAR source[] = L"PowerXpUnregistered";
	SID_IDENTIFIER_AUTHORITY nt = SECURITY_NT_AUTHORITY;
	PSID system = NULL;
	HANDLE writer = NULL, log = NULL;
	DWORD start, oldest, count, bytes, needed, buffer[2048];
	EVENTLOGRECORD *r = (EVENTLOGRECORD *)buffer;
	BOOL ok = FALSE;

	CHECK(AllocateAndInitializeSid(&nt, 1, SECURITY_LOCAL_SYSTEM_RID, 0, 0, 0, 0, 0, 0, 0, &system));
	CHECK((log = OpenEventLogW(NULL, L"Application")) != NULL);
	CHECK(GetNumberOfEventLogRecords(log, &start));
	CHECK((writer = RegisterEventSourceW(NULL, source)) != NULL);
	CHECK(ReportEventW(writer, EVENTLOG_INFORMATION_TYPE, 0, EVENT_ID, system, 0, 0, NULL, NULL));
	CHECK(GetNumberOfEventLogRecords(log, &count) && count > start);
	CHECK(GetOldestEventLogRecord(log, &oldest));
	while (count > start) {
		CHECK(ReadEventLogW(log, EVENTLOG_SEEK_READ | EVENTLOG_BACKWARDS_READ, oldest + --count,
		                    buffer, sizeof(buffer), &bytes, &needed));
		if (bytes < sizeof(*r) + sizeof(source) || r->EventID != EVENT_ID ||
		    memcmp(r + 1, source, sizeof(source)))
			continue;
		CHECK(r->UserSidLength == GetLengthSid(system) && r->UserSidOffset <= bytes - r->UserSidLength);
		CHECK(EqualSid(system, (BYTE *)r + r->UserSidOffset));
		Log(L"Application source and SID OK", r->RecordNumber);
		ok = TRUE;
		break;
	}
done:
	if (writer) DeregisterEventSource(writer);
	if (log) CloseEventLog(log);
	if (system) FreeSid(system);
	return ok;
}

static DWORD WINAPI WriteRecord(void *writer)
{
	LPCWSTR insert = text;
	/* XP pulses notification events. Let the subscribing thread enter its wait. */
	Sleep(150);
	if (!ReportEventW(writer, EVENTLOG_INFORMATION_TYPE, 3, EVENT_ID, NULL, 1,
	                  sizeof(payload), &insert, (PVOID)payload))
		return GetLastError();
	return NO_ERROR;
}

/* Service status events are queued outside the SCM database lock. Scan
 * backwards for both the XP boot records and our demand-start service. */
static BOOL CheckSystemEvents(HANDLE log, BOOL secondBoot)
{
	DWORD start = GetTickCount(), oldest, count, bytes, needed, buffer[2048];
	BOOL started = FALSE, stopped = FALSE;
	do {
		DWORD i;
		BOOL startup = FALSE;
		if (!GetOldestEventLogRecord(log, &oldest) || !GetNumberOfEventLogRecords(log, &count))
			return FALSE;
		for (i = count; i; --i) {
			EVENTLOGRECORD *r = (EVENTLOGRECORD *)buffer;
			WCHAR *source = (WCHAR *)(r + 1), *service, *state;
			if (!ReadEventLogW(log, EVENTLOG_SEEK_READ | EVENTLOG_BACKWARDS_READ,
			                   oldest + i - 1, buffer, sizeof(buffer), &bytes, &needed))
				return FALSE;
			if (startup) {
				/* Only a clean previous shutdown has 6006 before this boot. */
				if (!lstrcmpiW(source, L"EventLog")) {
					if (r->EventID == EVENT_EventlogStopped) {
						Log(L"EventLog clean stop OK", r->RecordNumber);
						break;
					}
					if (r->EventID == EVENT_EventlogStarted)
						break;
				}
				continue;
			}
			if (r->EventID == EVENT_EventlogStarted && !lstrcmpiW(source, L"EventLog")) {
				startup = TRUE;
				if (!secondBoot || !started || !stopped)
					break;
				continue;
			}
			if (r->EventID != EVENT_SERVICE_STATUS_SUCCESS || r->NumStrings != 2 ||
			    lstrcmpiW(source, L"Service Control Manager"))
				continue;
			service = (WCHAR *)((BYTE *)r + r->StringOffset);
			if (!lstrcmpiW(service, HOST_FIRST)) {
				state = service + lstrlenW(service) + 1;
				started |= !lstrcmpiW(state, L"running");
				stopped |= !lstrcmpiW(state, L"stopped");
			}
		}
		if (startup && started && stopped) {
			Log(L"EventLog boot and SCM events OK", count);
			return TRUE;
		}
		Sleep(100);
	} while (GetTickCount() - start < 5000);
	SetLastError(ERROR_TIMEOUT);
	return FALSE;
}

#define ROLL_WRITES 105
#define ROLL_DATA 8100
#define ROLL_ID 8000

/* The service updates Sources when its registry monitor discovers a new
 * subkey. RegisterEventSourceW alone would silently fall back to Application. */
static BOOL AddSource(LPCWSTR source)
{
	HKEY log, key;
	DWORD start, type, bytes;
	WCHAR names[256], *name;
	LONG error = RegOpenKeyExW(HKEY_LOCAL_MACHINE,
		L"SYSTEM\\CurrentControlSet\\Services\\EventLog\\PowerXpRollover",
		0, KEY_QUERY_VALUE | KEY_CREATE_SUB_KEY, &log);
	if (error) {
		SetLastError(error);
		return FALSE;
	}
	error = RegCreateKeyExW(log, source, 0, NULL, REG_OPTION_NON_VOLATILE, KEY_READ, NULL, &key, NULL);
	if (!error) {
		RegCloseKey(key);
		start = GetTickCount();
		do {
			bytes = sizeof(names);
			error = RegQueryValueExW(log, L"Sources", NULL, &type, (BYTE *)names, &bytes);
			if (!error && type == REG_MULTI_SZ && bytes >= 2 * sizeof(WCHAR)) {
				WCHAR *end = names + bytes / sizeof(WCHAR);
				end[-1] = 0;
				for (name = names; name < end && *name; name += lstrlenW(name) + 1) {
					if (!lstrcmpiW(name, source)) {
						RegCloseKey(log);
						return TRUE;
					}
				}
			}
			Sleep(50);
		} while (GetTickCount() - start < 5000);
		error = ERROR_TIMEOUT;
	}
	RegCloseKey(log);
	SetLastError(error);
	return FALSE;
}

static BOOL CheckRollRecord(HANDLE log, DWORD number, LPCWSTR source, DWORD index)
{
	DWORD buffer[4096], bytes, needed;
	EVENTLOGRECORD *r = (EVENTLOGRECORD *)buffer;
	DWORD sourceSize = (lstrlenW(source) + 1) * sizeof(WCHAR);
	BYTE data[ROLL_DATA];
	memset(data, (BYTE)index, sizeof(data));
	if (!ReadEventLogW(log, EVENTLOG_SEEK_READ | EVENTLOG_BACKWARDS_READ, number,
	                   buffer, sizeof(buffer), &bytes, &needed))
		return FALSE;
	if (bytes < sizeof(*r) || r->Length > bytes || r->Length < sizeof(*r) + sourceSize + sizeof(data) ||
	    r->RecordNumber != number || r->EventID != ROLL_ID + index ||
	    memcmp(r + 1, source, sourceSize) || r->DataLength != sizeof(data) ||
	    r->DataOffset > r->Length - sizeof(data) || memcmp((BYTE *)r + r->DataOffset, data, sizeof(data))) {
		SetLastError(ERROR_INVALID_DATA);
		return FALSE;
	}
	return TRUE;
}

static BOOL TestRollover(BOOL secondBoot)
{
	static const WCHAR first[] = L"PowerXpHotPlug1";
	LPCWSTR source = secondBoot ? L"PowerXpHotPlug2" : first;
	HANDLE log = NULL, writer = NULL;
	DWORD i, count, oldest, previous;
	BYTE data[ROLL_DATA];
	BOOL ok = FALSE;
	CHECK(GetFileAttributesW(L"C:\\WINDOWS\\system32\\config\\PxRoll.Evt") != INVALID_FILE_ATTRIBUTES);
	CHECK((log = OpenEventLogW(NULL, L"PowerXpRollover")) != NULL);
	CHECK(GetNumberOfEventLogRecords(log, &count));
	CHECK(GetOldestEventLogRecord(log, &oldest));
	previous = count ? oldest + count - 1 : 0;
	if (secondBoot) {
		CHECK(count && count < ROLL_WRITES);
		CHECK(CheckRollRecord(log, previous, first, ROLL_WRITES - 1));
		Log(L"EventLog rollover persisted", count);
	}
	CHECK(AddSource(source));
	CHECK((writer = RegisterEventSourceW(NULL, source)) != NULL);
	/* Exceed this log's 512 KiB quota with zero retention. The oldest
	 * records must be overwritten without restarting the record numbers. */
	for (i = 0; i < ROLL_WRITES; i++) {
		memset(data, (BYTE)i, sizeof(data));
		CHECK(ReportEventW(writer, EVENTLOG_INFORMATION_TYPE, 0, ROLL_ID + i,
		                   NULL, 0, sizeof(data), NULL, data));
	}
	CHECK(GetNumberOfEventLogRecords(log, &count));
	CHECK(GetOldestEventLogRecord(log, &oldest));
	CHECK(count && count < ROLL_WRITES && oldest + count - 1 == previous + ROLL_WRITES);
	CHECK(CheckRollRecord(log, oldest, source, ROLL_WRITES - count));
	CHECK(CheckRollRecord(log, oldest + count - 1, source, ROLL_WRITES - 1));
	Log(L"EventLog registry and rollover OK", count);
	ok = TRUE;
done:
	if (writer) DeregisterEventSource(writer);
	if (log) CloseEventLog(log);
	return ok;
}

BOOL TestEventLog(BOOL secondBoot)
{
	static const WCHAR backup[] = L"C:\\WINDOWS\\TEMP\\PxBackup.evt";
	static LPCWSTR logs[] = { L"System", L"Security" };
	HANDLE log = NULL, writer = NULL, copy = NULL, changed = NULL;
	DWORD i, oldest, count, bytes, needed, buffer[1024];
	EVENTLOGRECORD *record = (EVENTLOGRECORD *)buffer;
	EVENTLOG_FULL_INFORMATION full;
	HANDLE thread = NULL;
	DWORD wait, error;
	LPCSTR ansi = "PowerXP ANSI";
	BOOL ok = FALSE;
	if (!TestApplication())
		return FALSE;
	for (i = 0; i < sizeof(logs) / sizeof(logs[0]); ++i) {
		CHECK((log = OpenEventLogW(NULL, logs[i])) != NULL);
		CHECK(GetNumberOfEventLogRecords(log, &count));
		Log(logs[i], count);
		if (!lstrcmpW(logs[i], L"System"))
			CHECK(CheckSystemEvents(log, secondBoot));
		CHECK(CloseEventLog(log));
		log = NULL;
	}

	CHECK((log = OpenEventLogW(NULL, L"PowerXpLog")) != NULL);
	CHECK(GetEventLogInformation(log, EVENTLOG_FULL_INFO, &full, sizeof(full), &needed));
	CHECK(!full.dwFull);
	if (secondBoot) {
		CHECK(GetNumberOfEventLogRecords(log, &count) && count == 2);
		CHECK(GetOldestEventLogRecord(log, &oldest));
		CHECK(CheckRecord(log, oldest));
		Log(L"EventLog persisted record", oldest);
	}

	/* Confirm the custom log exists before clearing it. An unknown source
	 * would otherwise open Application by default. */
	CHECK(GetFileAttributesW(L"C:\\WINDOWS\\system32\\config\\PxTest.Evt") != INVALID_FILE_ATTRIBUTES);
	CHECK(ClearEventLogW(log, NULL));
	/* Clear invalidates the read cursor on existing handles. */
	CHECK(CloseEventLog(log));
	CHECK((log = OpenEventLogW(NULL, L"PowerXpLog")) != NULL);
	CHECK(GetNumberOfEventLogRecords(log, &count) && count == 0);
	CHECK((changed = CreateEventW(NULL, TRUE, FALSE, NULL)) != NULL);
	CHECK(NotifyChangeEventLog(log, changed));
	CHECK((writer = RegisterEventSourceW(NULL, L"PowerXpSource")) != NULL);
	CHECK((thread = CreateThread(NULL, 0, WriteRecord, writer, 0, NULL)) != NULL);
	wait = WaitForSingleObject(changed, 5000);
	CHECK(WaitForSingleObject(thread, 5000) == WAIT_OBJECT_0);
	CHECK(GetExitCodeThread(thread, &error));
	if (error) {
		Log(L"EventLog ReportEventW failed", error);
		goto done;
	}
	if (wait != WAIT_OBJECT_0) {
		Log(L"EventLog notification wait", wait);
		goto done;
	}
	CHECK(DeregisterEventSource(writer));
	writer = NULL;
	CHECK(GetOldestEventLogRecord(log, &oldest));
	CHECK(CheckRecord(log, oldest));
	CHECK((writer = RegisterEventSourceA(NULL, "PowerXpSource")) != NULL);
	CHECK(ReportEventA(writer, EVENTLOG_WARNING_TYPE, 4, EVENT_ID + 1, NULL, 1, 0, &ansi, NULL));
	CHECK(GetNumberOfEventLogRecords(log, &count) && count == 2);
	CHECK(ReadEventLogA(log, EVENTLOG_SEEK_READ | EVENTLOG_BACKWARDS_READ, oldest + 1,
	                   buffer, sizeof(buffer), &bytes, &needed));
	CHECK(bytes >= sizeof(*record) && record->EventID == EVENT_ID + 1 &&
	      record->StringOffset < bytes && !lstrcmpA((char *)record + record->StringOffset, ansi));
	CHECK(BackupEventLogW(log, backup));
	CHECK((copy = OpenBackupEventLogW(NULL, backup)) != NULL);
	CHECK(GetNumberOfEventLogRecords(copy, &count) && count == 2);
	CHECK(CheckRecord(copy, oldest));
	CHECK(CloseEventLog(copy));
	copy = NULL;
	CHECK(DeleteFileW(backup));
	Log(L"EventLog notify, Unicode, ANSI, backup and clear OK", oldest);
	ok = TestRollover(secondBoot);
done:
	if (thread) CloseHandle(thread);
	if (copy) CloseEventLog(copy);
	if (writer) DeregisterEventSource(writer);
	if (log) CloseEventLog(log);
	if (changed) CloseHandle(changed);
	return ok;
}
