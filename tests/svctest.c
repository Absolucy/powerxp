/* Installed only by build_disk.py --service-test. SCM starts the controller
 * at boot. The controller starts a separate worker and sends it a stop. */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <ntlsa.h>
#include <stdio.h>

static HANDLE stopEvent;

static void Log(LPCWSTR message, DWORD value)
{
	WCHAR buf[192];
	UNICODE_STRING line;
	_snwprintf(buf, 191, L"[svctest] %s %lu\n", message, value);
	buf[191] = 0;
	RtlInitUnicodeString(&line, buf);
	NtDisplayString(&line);
}

static BOOL TestPolicy(void)
{
	LSA_OBJECT_ATTRIBUTES attrs = { sizeof(attrs) };
	LSA_HANDLE policy;
	PPOLICY_ACCOUNT_DOMAIN_INFO info = NULL;
	WCHAR name[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD count = MAX_COMPUTERNAME_LENGTH + 1;
	UNICODE_STRING expected;
	BOOL ok = FALSE;
	NTSTATUS status;

	if (!GetComputerNameW(name, &count))
		return FALSE;
	RtlInitUnicodeString(&expected, name);
	status = LsaOpenPolicy(NULL, &attrs, POLICY_CREATE_ACCOUNT, &policy);
	if (status != STATUS_ACCESS_DENIED) {
		Log(L"wrong write-access result", status);
		if (NT_SUCCESS(status))
			LsaClose(policy);
		return FALSE;
	}
	status = LsaOpenPolicy(NULL, &attrs, POLICY_VIEW_LOCAL_INFORMATION, &policy);
	if (!NT_SUCCESS(status)) {
		Log(L"LsaOpenPolicy failed", status);
		return FALSE;
	}
	status = LsaQueryInformationPolicy(policy, PolicyAuditEventsInformation, (PVOID *)&info);
	if (status != STATUS_NOT_SUPPORTED || info) {
		Log(L"wrong unsupported-class result", status);
		LsaClose(policy);
		return FALSE;
	}
	status = LsaQueryInformationPolicy(policy, PolicyAccountDomainInformation, (PVOID *)&info);
	if (NT_SUCCESS(status)) {
		SID_IDENTIFIER_AUTHORITY nt = SECURITY_NT_AUTHORITY;
		PSID sid = info->DomainSid;
		ok = RtlEqualUnicodeString(&info->DomainName, &expected, TRUE) &&
			IsValidSid(sid) && *GetSidSubAuthorityCount(sid) == 4 &&
			RtlEqualMemory(&((SID *)sid)->IdentifierAuthority, &nt, sizeof(nt)) &&
			*GetSidSubAuthority(sid, 0) == SECURITY_NT_NON_UNIQUE;
		if (ok)
			Log(L"local policy SID last component", *GetSidSubAuthority(sid, 3));
		LsaFreeMemory(info);
	} else {
		Log(L"LsaQueryInformationPolicy failed", status);
	}
	LsaClose(policy);
	return ok;
}

static BOOL WaitForState(SC_HANDLE service, DWORD desired)
{
	SERVICE_STATUS status;
	DWORD start = GetTickCount();
	do {
		if (!QueryServiceStatus(service, &status))
			return FALSE;
		if (status.dwCurrentState == desired)
			return TRUE;
		Sleep(100);
	} while (GetTickCount() - start < 15000);
	Log(L"unexpected state", status.dwCurrentState);
	SetLastError(ERROR_TIMEOUT);
	return FALSE;
}

static BOOL TestServices(void)
{
	SC_HANDLE manager, sam, worker, missing;
	SERVICE_STATUS_PROCESS status;
	SERVICE_STATUS reply;
	DWORD size;
	BOOL ok = FALSE;
	HANDLE ready = OpenEventW(SYNCHRONIZE, FALSE, L"SC_AutoStartComplete");

	/* StartServiceW needs the controller to release its startup lock first. */
	if (!ready || WaitForSingleObject(ready, 30000) != WAIT_OBJECT_0) {
		Log(L"autostart did not complete", GetLastError());
		return FALSE;
	}
	CloseHandle(ready);
	manager = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);
	if (!manager) {
		Log(L"OpenSCManagerW failed", GetLastError());
		return FALSE;
	}
	sam = OpenServiceW(manager, L"SamSs", SERVICE_QUERY_STATUS);
	if (!sam || !WaitForState(sam, SERVICE_RUNNING) ||
		!QueryServiceStatusEx(sam, SC_STATUS_PROCESS_INFO, (BYTE *)&status, sizeof(status), &size)) {
		Log(L"SamSs query failed", GetLastError());
		goto done;
	}
	Log(L"SamSs running pid", status.dwProcessId);
	if (!TestPolicy())
		goto done;
	missing = OpenServiceW(manager, L"PowerXpMissing", SERVICE_QUERY_STATUS);
	if (missing || GetLastError() != ERROR_SERVICE_DOES_NOT_EXIST) {
		Log(L"wrong missing-service result", GetLastError());
		if (missing)
			CloseServiceHandle(missing);
		goto done;
	}
	worker = OpenServiceW(manager, L"PowerXpWorker", SERVICE_START | SERVICE_STOP | SERVICE_QUERY_STATUS);
	if (!worker) {
		Log(L"worker open failed", GetLastError());
		goto done;
	}
	if (!StartServiceW(worker, 0, NULL) || !WaitForState(worker, SERVICE_RUNNING))
		Log(L"worker start failed", GetLastError());
	else if (!ControlService(worker, SERVICE_CONTROL_STOP, &reply) || !WaitForState(worker, SERVICE_STOPPED))
		Log(L"worker stop failed", GetLastError());
	else
		ok = TRUE;
	CloseServiceHandle(worker);
done:
	if (sam)
		CloseServiceHandle(sam);
	CloseServiceHandle(manager);
	return ok;
}

static VOID WINAPI Control(DWORD code)
{
	if (code == SERVICE_CONTROL_STOP) {
		Log(L"received stop in pid", GetCurrentProcessId());
		SetEvent(stopEvent);
	}
}

static VOID WINAPI ServiceMain(DWORD argc, LPWSTR *argv)
{
	SERVICE_STATUS_HANDLE handle;
	SERVICE_STATUS status = { SERVICE_WIN32_OWN_PROCESS, SERVICE_RUNNING };
	BOOL worker = argc && !lstrcmpiW(argv[0], L"PowerXpWorker");
	BOOL ok;
	Log(worker ? L"worker pid" : L"controller pid", GetCurrentProcessId());
	stopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
	handle = RegisterServiceCtrlHandlerW(argv[0], Control);
	if (!handle || !stopEvent) {
		Log(L"register failed", GetLastError());
		return;
	}
	if (worker)
		status.dwControlsAccepted = SERVICE_ACCEPT_STOP;
	if (!SetServiceStatus(handle, &status)) {
		Log(L"set running failed", GetLastError());
		return;
	}
	ok = worker ? WaitForSingleObject(stopEvent, 30000) == WAIT_OBJECT_0 : TestServices();
	status.dwCurrentState = SERVICE_STOPPED;
	status.dwControlsAccepted = 0;
	status.dwWin32ExitCode = ok ? NO_ERROR : ERROR_GEN_FAILURE;
	/* The dispatcher can return and exit the process as soon as we report STOPPED. */
	if (!worker)
		Log(ok ? L"PASS" : L"FAIL", status.dwWin32ExitCode);
	CloseHandle(stopEvent);
	SetServiceStatus(handle, &status);
}

VOID WINAPI WinMainCRTStartup(void)
{
	SERVICE_TABLE_ENTRYW table[] = { { L"", ServiceMain }, { NULL, NULL } };
	if (!StartServiceCtrlDispatcherW(table)) {
		Log(L"dispatcher failed", GetLastError());
		ExitProcess(1);
	}
	ExitProcess(0);
}
