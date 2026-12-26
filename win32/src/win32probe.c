#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

static VOID
ProbeLog(const char *fmt, ...)
{
	char ansiBuf[256];
	WCHAR wideBuf[256];
	UNICODE_STRING ustr;
	va_list ap;
	int n;
	int i;

	va_start(ap, fmt);
	n = _vsnprintf(ansiBuf, sizeof(ansiBuf) - 1, fmt, ap);
	va_end(ap);

	if (n < 0 || n >= (int)(sizeof(ansiBuf) - 1)) {
		n = (int)(sizeof(ansiBuf) - 1);
	}
	ansiBuf[n] = '\0';

	DbgPrint("%s", ansiBuf);

	for (i = 0; i < n; i++) {
		wideBuf[i] = (WCHAR)(UCHAR)ansiBuf[i];
	}
	wideBuf[n] = L'\0';
	ustr.Buffer = wideBuf;
	ustr.Length = (USHORT)(n * sizeof(WCHAR));
	ustr.MaximumLength = (USHORT)((n + 1) * sizeof(WCHAR));

	NtDisplayString(&ustr);
}

static volatile LONG WorkerRan = 0;

static DWORD
WINAPI
WorkerThreadProc(
	IN LPVOID lpParameter
	)
{
	DWORD val = (DWORD)(ULONG_PTR)lpParameter;
	InterlockedIncrement(&WorkerRan);
	ProbeLog("[win32probe] worker tid=%lu param=0x%08lx tick=%lu\n",
		GetCurrentThreadId(),
		val,
		GetTickCount());
	return val ^ 0x5A5A5A5AUL;
}

VOID
WINAPI
Win32ProbeStartup(
	VOID
	)
{
	OSVERSIONINFOW osv;
	SYSTEM_INFO si;
	DWORD tick1, tick2;
	PVOID mem;
	HANDLE hThread;
	DWORD tid = 0;
	DWORD waitRes;
	DWORD exitCode = 0;
	DWORD ok = 1;

	ProbeLog("[win32probe] XP SP1 PowerPC Win32 probe starting (pid=%lu tid=%lu)\n",
		GetCurrentProcessId(),
		GetCurrentThreadId());

	RtlZeroMemory(&osv, sizeof(osv));
	osv.dwOSVersionInfoSize = sizeof(osv);
	if (GetVersionExW(&osv)) {
		ProbeLog("[win32probe] GetVersionExW: %lu.%lu build %lu platform=%lu\n",
			osv.dwMajorVersion,
			osv.dwMinorVersion,
			osv.dwBuildNumber,
			osv.dwPlatformId);
	} else {
		ProbeLog("[win32probe] GetVersionExW FAILED err=%lu\n", GetLastError());
		ok = 0;
	}

	tick1 = GetTickCount();
	RtlZeroMemory(&si, sizeof(si));
	GetSystemInfo(&si);
	ProbeLog("[win32probe] GetSystemInfo: arch=%u page=%lu cpus=%lu level=%u rev=0x%04x min=%p max=%p\n",
		(unsigned)si.wProcessorArchitecture,
		si.dwPageSize,
		si.dwNumberOfProcessors,
		(unsigned)si.wProcessorLevel,
		(unsigned)si.wProcessorRevision,
		si.lpMinimumApplicationAddress,
		si.lpMaximumApplicationAddress);

	mem = VirtualAlloc(NULL, 65536, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (mem != NULL) {
		ULONG *p = (ULONG *)mem;
		p[0] = 0x12345678UL;
		p[16383] = 0xDEADBEEFUL;
		if (p[0] == 0x12345678UL && p[16383] == 0xDEADBEEFUL) {
			ProbeLog("[win32probe] VirtualAlloc 64K at %p read/write OK\n", mem);
		} else {
			ProbeLog("[win32probe] VirtualAlloc 64K at %p verify FAILED\n", mem);
			ok = 0;
		}
		if (!VirtualFree(mem, 0, MEM_RELEASE)) {
			ProbeLog("[win32probe] VirtualFree FAILED err=%lu\n", GetLastError());
			ok = 0;
		}
	} else {
		ProbeLog("[win32probe] VirtualAlloc FAILED err=%lu\n", GetLastError());
		ok = 0;
	}

	hThread = CreateThread(NULL, 0, WorkerThreadProc, (LPVOID)0xCAFEBABEUL, 0, &tid);
	if (hThread != NULL) {
		waitRes = WaitForSingleObject(hThread, 5000);
		GetExitCodeThread(hThread, &exitCode);
		CloseHandle(hThread);
		ProbeLog("[win32probe] CreateThread tid=%lu wait=%lu exit=0x%08lx ran=%ld\n",
			tid, waitRes, exitCode, WorkerRan);
		if (waitRes != WAIT_OBJECT_0 || exitCode != (0xCAFEBABEUL ^ 0x5A5A5A5AUL) || WorkerRan != 1) {
			ok = 0;
		}
	} else {
		ProbeLog("[win32probe] CreateThread FAILED err=%lu\n", GetLastError());
		ok = 0;
	}

	tick2 = GetTickCount();
	ProbeLog("[win32probe] GetTickCount: start=%lu end=%lu delta=%lu ms status=%s\n",
		tick1, tick2, tick2 - tick1, ok ? "PASS" : "FAIL");

	/* Stay alive when launched as winlogon.exe so smss.exe does not raise 0xC000021A. */
	for (;;) {
		Sleep(5000);
		ProbeLog("[win32probe] alive tick=%lu\n", GetTickCount());
	}
}
