/* Exercise registry-driven DLL selection, shared globals and per-service controls. */
#include <windows.h>
#include <netevent.h>
#include "svchost_test.h"

void Log(LPCWSTR message, DWORD value);

#define HOST_KEY L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Svchost"
#define SERVICE_KEY L"SYSTEM\\CurrentControlSet\\Services\\"

static BOOL TestEventMessages(void)
{
	static const struct {
		LPCWSTR file;
		DWORD id;
	} messages[] = {
		{ L"netevent.dll", EVENT_EventlogStarted },
		{ L"netevent.dll", EVENT_SERVICE_STATUS_SUCCESS },
		{ L"els.dll", 256 },       /* Application log name */
		{ L"msaudite.dll", 512 }, /* System startup */
		{ L"msobjs.dll", 1537 },  /* DELETE */
		{ L"eventlog.dll", 1 },   /* Devices */
	};
	DWORD i;
	for (i = 0; i < sizeof(messages) / sizeof(messages[0]); i++) {
		WCHAR text[256];
		HMODULE module = LoadLibraryExW(messages[i].file, NULL, LOAD_LIBRARY_AS_DATAFILE);
		BOOL ok = module && FormatMessageW(FORMAT_MESSAGE_FROM_HMODULE | FORMAT_MESSAGE_IGNORE_INSERTS,
		                                   module, messages[i].id, 0, text, 256, NULL);
		if (!ok)
			Log(messages[i].file, GetLastError());
		if (module)
			FreeLibrary(module);
		if (!ok)
			return FALSE;
	}
	return TRUE;
}

static DWORD ConfigureService(LPCWSTR key, BOOL alternate)
{
	static const WCHAR dll[] = L"%SystemRoot%\\system32\\svctest.dll";
	static const WCHAR entry[] = L"AlternateMain";
	HKEY parameters;
	DWORD err, disposition;
	err = RegCreateKeyExW(HKEY_LOCAL_MACHINE, key, 0, NULL, 0, KEY_SET_VALUE, NULL,
	                      &parameters, &disposition);
	if (err)
		return err;
	if (disposition != REG_CREATED_NEW_KEY) {
		RegCloseKey(parameters);
		return ERROR_ALREADY_EXISTS;
	}
	err = RegSetValueExW(parameters, L"ServiceDll", 0, REG_EXPAND_SZ, (const BYTE *)dll, sizeof(dll));
	if (!err && alternate)
		err = RegSetValueExW(parameters, L"ServiceMain", 0, REG_SZ, (const BYTE *)entry, sizeof(entry));
	RegCloseKey(parameters);
	return err;
}

static DWORD CheckService(SC_HANDLE service, DWORD state, DWORD *pid)
{
	DWORD size, start = GetTickCount();
	SERVICE_STATUS_PROCESS status;
	do {
		if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE *)&status, sizeof(status), &size))
			return GetLastError();
		if (status.dwCurrentState == SERVICE_STOPPED && status.dwWin32ExitCode)
			return status.dwWin32ExitCode;
		if (status.dwCurrentState == state) {
			if (state == SERVICE_RUNNING) {
				if (status.dwServiceType != SERVICE_WIN32_SHARE_PROCESS || !status.dwProcessId ||
				    (*pid && *pid != status.dwProcessId))
					return ERROR_INVALID_DATA;
				*pid = status.dwProcessId;
			}
			return NO_ERROR;
		}
		if (status.dwCurrentState == SERVICE_STOPPED)
			return ERROR_SERVICE_NOT_ACTIVE;
		Sleep(50);
	} while (GetTickCount() - start < 10000);
	return ERROR_TIMEOUT;
}

BOOL TestSvchost(SC_HANDLE manager)
{
	static const WCHAR group[] = HOST_FIRST L"\0" HOST_SECOND L"\0";
	static const LPCWSTR names[] = { HOST_FIRST, HOST_SECOND };
	static const LPCWSTR keys[] = {
		SERVICE_KEY HOST_FIRST L"\\Parameters", SERVICE_KEY HOST_SECOND L"\\Parameters",
	};
	LPCWSTR argument = HOST_ARGUMENT;
	SC_HANDLE services[2] = { NULL, NULL };
	SERVICE_STATUS reply;
	HKEY host;
	DWORD err, i, pid = 0, size = 0;
	BOOL added = FALSE, running[2] = { FALSE, FALSE };

	if (!TestEventMessages())
		return FALSE;
	err = RegOpenKeyExW(HKEY_LOCAL_MACHINE, HOST_KEY, 0, KEY_QUERY_VALUE | KEY_SET_VALUE, &host);
	if (err) {
		Log(L"svchost key open failed", err);
		return FALSE;
	}
	err = RegQueryValueExW(host, HOST_GROUP, NULL, NULL, NULL, &size);
	if (err != ERROR_FILE_NOT_FOUND) {
		if (!err)
			err = ERROR_ALREADY_EXISTS;
		goto done;
	}
	for (i = 0; i < 2; i++) {
		services[i] = CreateServiceW(manager, names[i], NULL,
			SERVICE_QUERY_STATUS | SERVICE_START | SERVICE_STOP | DELETE,
			SERVICE_WIN32_SHARE_PROCESS, SERVICE_DEMAND_START, SERVICE_ERROR_NORMAL,
			L"%SystemRoot%\\system32\\svchost.exe -k " HOST_GROUP, NULL, NULL, NULL, NULL, NULL);
		if (!services[i]) {
			err = GetLastError();
			goto done;
		}
		err = ConfigureService(keys[i], i != 0);
		if (err)
			goto done;
	}
	err = RegSetValueExW(host, HOST_GROUP, 0, REG_MULTI_SZ, (const BYTE *)group, sizeof(group));
	if (err)
		goto done;
	added = TRUE;
	for (i = 0; i < 2; i++) {
		if (!StartServiceW(services[i], 1, &argument)) {
			err = GetLastError();
			goto done;
		}
		running[i] = TRUE;
		err = CheckService(services[i], SERVICE_RUNNING, &pid);
		if (err)
			goto done;
	}
	for (i = 0; i < 2; i++) {
		if (!ControlService(services[i], SERVICE_CONTROL_STOP, &reply)) {
			err = GetLastError();
			goto done;
		}
		err = CheckService(services[i], SERVICE_STOPPED, NULL);
		if (err)
			goto done;
		running[i] = FALSE;
		if (!i && (err = CheckService(services[1], SERVICE_RUNNING, &pid)) != NO_ERROR)
			goto done;
	}

done:
	for (i = 0; i < 2; i++) {
		if (!services[i])
			continue;
		if (running[i] && ControlService(services[i], SERVICE_CONTROL_STOP, &reply))
			CheckService(services[i], SERVICE_STOPPED, NULL);
		if (!DeleteService(services[i]) && !err)
			err = GetLastError();
		CloseServiceHandle(services[i]);
	}
	if (added) {
		DWORD cleanup = RegDeleteValueW(host, HOST_GROUP);
		if (!err)
			err = cleanup;
	}
	RegCloseKey(host);
	if (err)
		Log(L"svchost shared service test failed", err);
	else
		Log(L"svchost shared service tests passed, PID", pid);
	return err == NO_ERROR;
}
