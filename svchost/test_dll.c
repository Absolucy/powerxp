/* Two independent services in one DLL, loaded by XP's actual svchost. */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <svcs.h>
#include "../tests/svchost_test.h"

static PSVCHOST_GLOBAL_DATA shared;
static LONG pushes;

__declspec(dllexport) VOID SvchostPushServiceGlobals(PSVCHOST_GLOBAL_DATA data)
{
	if (!shared)
		shared = data;
	if (shared == data)
		InterlockedIncrement(&pushes);
}

static DWORD WINAPI Control(DWORD code, DWORD event, LPVOID data, LPVOID context)
{
	if (code == SERVICE_CONTROL_STOP)
		return SetEvent(context) ? NO_ERROR : GetLastError();
	return code == SERVICE_CONTROL_INTERROGATE ? NO_ERROR : ERROR_CALL_NOT_IMPLEMENTED;
}

static void RunService(DWORD argc, LPWSTR *argv, LPCWSTR expected, LONG ordinal)
{
	SERVICE_STATUS status = { SERVICE_WIN32_SHARE_PROCESS, SERVICE_STOPPED };
	SERVICE_STATUS_HANDLE handle;
	HANDLE stop = CreateEventW(NULL, TRUE, FALSE, NULL);
	if (!stop)
		return;
	handle = RegisterServiceCtrlHandlerExW(argv[0], Control, stop);
	if (!handle) {
		CloseHandle(stop);
		return;
	}
	if (argc != 2 || lstrcmpiW(argv[0], expected) || lstrcmpW(argv[1], HOST_ARGUMENT)) {
		status.dwWin32ExitCode = ERROR_INVALID_PARAMETER;
	} else if (!shared || pushes != ordinal ||
	           !IsValidSid(shared->LocalSystemSid) || !IsValidSid(shared->AliasAdminsSid) ||
	           !shared->StartRpcServer || !shared->StopRpcServer || !shared->StopRpcServerEx ||
	           !shared->NetBiosOpen || !shared->NetBiosClose || !shared->NetBiosReset) {
		status.dwWin32ExitCode = ERROR_INVALID_DATA;
	} else {
		shared->NetBiosOpen();
		status.dwCurrentState = SERVICE_RUNNING;
		status.dwControlsAccepted = SERVICE_ACCEPT_STOP;
		if (!SetServiceStatus(handle, &status))
			status.dwWin32ExitCode = GetLastError();
		else if (WaitForSingleObject(stop, 30000) != WAIT_OBJECT_0)
			status.dwWin32ExitCode = ERROR_TIMEOUT;
		shared->NetBiosClose();
	}
	CloseHandle(stop);
	status.dwCurrentState = SERVICE_STOPPED;
	status.dwControlsAccepted = 0;
	SetServiceStatus(handle, &status);
}

__declspec(dllexport) VOID WINAPI ServiceMain(DWORD argc, LPWSTR *argv)
{
	RunService(argc, argv, HOST_FIRST, 1);
}

__declspec(dllexport) VOID WINAPI AlternateMain(DWORD argc, LPWSTR *argv)
{
	RunService(argc, argv, HOST_SECOND, 2);
}
