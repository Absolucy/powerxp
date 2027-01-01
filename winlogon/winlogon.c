/*
 * Clean-room Windows XP SP1 PowerPC winlogon.exe.
 * Implements the IDA-verified XP win32k/winsrv/smss startup contract from
 * re/winlogon_re_notes.md: RegisterLogonProcess -> WinSta0 -> Winlogon desktop ->
 * Default desktop -> SAS window + SetLogonNotifyWindow -> SCM + LSA -> LoadLocalFonts ->
 * SwitchDesktop(Default) -> SetWindowStationUser -> UpdatePerUserSystemParameters ->
 * shell launch on WinSta0\Default + infinite message/process loop (never exits).
 */

#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

VOID
WlLog(
	const char *fmt,
	...
	)
{
	char a[192];
	WCHAR w[192];
	UNICODE_STRING u;
	va_list ap;
	int n, i;

	va_start(ap, fmt);
	n = _vsnprintf(a, sizeof(a) - 1, fmt, ap);
	va_end(ap);
	if (n < 0 || n >= (int)sizeof(a) - 1) {
		n = (int)sizeof(a) - 1;
	}
	a[n] = '\0';
	for (i = 0; i < n; i++) {
		w[i] = (WCHAR)(UCHAR)a[i];
	}
	w[n] = L'\0';
	u.Buffer = w;
	u.Length = (USHORT)(n * sizeof(WCHAR));
	u.MaximumLength = (USHORT)((n + 1) * sizeof(WCHAR));
	NtDisplayString(&u);
}

#ifndef WM_LOGONNOTIFY
#define WM_LOGONNOTIFY  0x004C
#endif
#ifndef LOGON_LOGOFF
#define LOGON_LOGOFF    0
#endif
#ifndef MOD_SAS
#define MOD_SAS         0x8000
#endif
#ifndef UPUSP_USERLOGGEDON
#define UPUSP_USERLOGGEDON 0x00000001
#endif

/* XP private user32.dll exports (verified against XP SP3 winlogon.exe and nt5src). */
BOOL WINAPI RegisterLogonProcess(DWORD dwProcessId, BOOL fSecure);
BOOL WINAPI SetLogonNotifyWindow(HWND hWndNotify);
BOOL WINAPI SetWindowStationUser(HWINSTA hWindowStation, PLUID pLuidUser, PSID pSidUser, DWORD cbSidUser);
BOOL WINAPI UpdatePerUserSystemParameters(HANDLE hToken, DWORD dwFlags);
VOID WINAPI LoadLocalFonts(VOID);

static BOOLEAN g_ShuttingDown = FALSE;
static HWND g_HwndSAS = NULL;

typedef struct {
	LPCWSTR Name;
	HANDLE Process;
	DWORD Pid;
	HANDLE Wait;
} SYSTEM_PROCESS;

static SYSTEM_PROCESS g_ServiceController = { L"services.exe" };
static SYSTEM_PROCESS g_Lsa = { L"lsass.exe" };

static VOID CALLBACK
SystemProcessExited(PVOID context, BOOLEAN timedOut)
{
	SYSTEM_PROCESS *child = context;
	DWORD code;

	if (GetExitCodeProcess(child->Process, &code))
		WlLog("[winlogon] %ws exited code=0x%08lx\n", child->Name, code);
	CloseHandle(child->Process);
}

static VOID
StartSystemProcess(SYSTEM_PROCESS *child)
{
	WCHAR path[MAX_PATH];
	STARTUPINFOW si = { sizeof(si) };
	PROCESS_INFORMATION pi;
	DWORD n = GetSystemDirectoryW(path, MAX_PATH);

	if (!n || n >= MAX_PATH || n + 1 + lstrlenW(child->Name) >= MAX_PATH) {
		WlLog("[winlogon] cannot resolve system directory for %ws\n", child->Name);
		return;
	}
	path[n++] = L'\\';
	lstrcpyW(path + n, child->Name);
	si.lpDesktop = L"";
	si.dwFlags = STARTF_FORCEOFFFEEDBACK;
	if (!CreateProcessW(path, NULL, NULL, NULL, FALSE, CREATE_UNICODE_ENVIRONMENT,
			NULL, NULL, &si, &pi)) {
		WlLog("[winlogon] %ws failed to start err=%lu\n", child->Name, GetLastError());
		return;
	}
	CloseHandle(pi.hThread);
	WlLog("[winlogon] %ws started pid=%lu\n", child->Name, pi.dwProcessId);
	child->Process = pi.hProcess;
	child->Pid = pi.dwProcessId;
}

static VOID
WatchSystemProcess(SYSTEM_PROCESS *child)
{
	if (child->Process && !RegisterWaitForSingleObject(&child->Wait, child->Process, SystemProcessExited,
			child, INFINITE, WT_EXECUTEONLYONCE)) {
		WlLog("[winlogon] cannot watch %ws err=%lu\n", child->Name, GetLastError());
		CloseHandle(child->Process);
	}
}

static BOOL
CheckSystemService(SC_HANDLE manager, LPCWSTR name, DWORD expectedPid)
{
	SC_HANDLE service = OpenServiceW(manager, name, SERVICE_QUERY_STATUS);
	SERVICE_STATUS_PROCESS status;
	DWORD needed;
	BOOL ok = FALSE;
	if (!service || !QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE *)&status, sizeof(status), &needed))
		WlLog("[winlogon] %ws query failed err=%lu\n", name, GetLastError());
	else if (status.dwCurrentState != SERVICE_RUNNING || !status.dwProcessId ||
	         (expectedPid && status.dwProcessId != expectedPid))
		WlLog("[winlogon] unexpected %ws state=%lu pid=%lu\n", name, status.dwCurrentState, status.dwProcessId);
	else {
		WlLog("[winlogon] %ws running pid=%lu\n", name, status.dwProcessId);
		ok = TRUE;
	}
	if (service)
		CloseServiceHandle(service);
	return ok;
}

static VOID
WaitForSystemServices(VOID)
{
	HANDLE handles[3] = { g_ServiceController.Process, g_Lsa.Process };
	SC_HANDLE manager;
	DWORD result;
	BOOL ready;

	if (!handles[0] || !handles[1])
		return;
	/* The two processes depend on one another during startup. Wait for the
	 * controller to finish autostart or for either process to exit. */
	handles[2] = CreateEventW(NULL, TRUE, FALSE, L"SC_AutoStartComplete");
	if (!handles[2]) {
		WlLog("[winlogon] SCM event failed err=%lu\n", GetLastError());
		return;
	}
	result = WaitForMultipleObjects(3, handles, FALSE, 15000);
	CloseHandle(handles[2]);
	if (result != WAIT_OBJECT_0 + 2) {
		WlLog("[winlogon] SCM startup incomplete (wait=%lu)\n", result);
		return;
	}
	manager = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);
	if (!manager) {
		WlLog("[winlogon] OpenSCManager failed err=%lu\n", GetLastError());
		return;
	}
	ready = CheckSystemService(manager, L"EventLog", g_ServiceController.Pid);
	ready &= CheckSystemService(manager, L"RpcSs", 0);
	ready &= CheckSystemService(manager, L"SamSs", g_Lsa.Pid);
	if (ready) {
		/* Accept the boot so the kernel clears CmpHoldLazyFlush and enables hive lazy flushing. */
		if (NotifyBootConfigStatus(TRUE))
			WlLog("[winlogon] NotifyBootConfigStatus OK\n");
		else if (GetLastError() == ERROR_ALREADY_RUNNING_LKG)
			WlLog("[winlogon] NotifyBootConfigStatus OK (already LKG)\n");
		else
			WlLog("[winlogon] NotifyBootConfigStatus failed err=%lu\n", GetLastError());
	}
	CloseServiceHandle(manager);
}

static VOID
DoShutdown(
	DWORD Flags
	)
{
	BOOLEAN wasEnabled = FALSE;
	SHUTDOWN_ACTION action = ShutdownNoReboot;

	if (g_ShuttingDown) {
		return;
	}
	g_ShuttingDown = TRUE;

	WlLog("[winlogon] DoShutdown flags=0x%08lx\n", Flags);
	ExitWindowsEx(EWX_LOGOFF | EWX_FORCE | (Flags & (EWX_SHUTDOWN | EWX_REBOOT | EWX_POWEROFF)), 0);

	if (Flags & EWX_REBOOT) {
		action = ShutdownReboot;
	} else if (Flags & EWX_POWEROFF) {
		action = ShutdownPowerOff;
	}

	/* SE_SHUTDOWN_PRIVILEGE = 19 */
	RtlAdjustPrivilege(19, TRUE, FALSE, &wasEnabled);
	NtShutdownSystem(action);

	/* Never exit: smss.exe bugchecks 0xC000021A if winlogon terminates. */
	for (;;) {
		SleepEx(INFINITE, FALSE);
	}
}

static LRESULT
CALLBACK
SASWndProc(
	HWND hWnd,
	UINT Msg,
	WPARAM wParam,
	LPARAM lParam
	)
{
	switch (Msg) {
	case WM_CREATE:
		RegisterHotKey(hWnd, 0, MOD_SAS | MOD_CONTROL | MOD_ALT, VK_DELETE);
		RegisterHotKey(hWnd, 4, MOD_CONTROL | MOD_SHIFT, VK_ESCAPE);
		return 0;

	case WM_HOTKEY:
		DbgPrint("[winlogon] SAS hotkey id=%lu\n", (ULONG)wParam);
		return 0;

	case WM_LOGONNOTIFY:
		DbgPrint("[winlogon] WM_LOGONNOTIFY wParam=%lu lParam=0x%08lx\n", (ULONG)wParam, (ULONG)lParam);
		if (wParam == LOGON_LOGOFF && (lParam & (EWX_SHUTDOWN | EWX_REBOOT | EWX_POWEROFF))) {
			DoShutdown((DWORD)lParam);
		}
		return 0;

	default:
		return DefWindowProcW(hWnd, Msg, wParam, lParam);
	}
}

static VOID
ReadShellCommand(
	LPWSTR OutBuf,
	DWORD OutChars
	)
{
	HKEY hKey = NULL;
	DWORD type = 0;
	DWORD cb = OutChars * sizeof(WCHAR);

	if (RegOpenKeyExW(
			HKEY_LOCAL_MACHINE,
			L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Winlogon",
			0,
			KEY_QUERY_VALUE,
			&hKey) == ERROR_SUCCESS) {
		if (RegQueryValueExW(hKey, L"Shell", NULL, &type, (LPBYTE)OutBuf, &cb) == ERROR_SUCCESS &&
			(type == REG_SZ || type == REG_EXPAND_SZ) && OutBuf[0] != L'\0') {
			RegCloseKey(hKey);
			return;
		}
		RegCloseKey(hKey);
	}
	lstrcpynW(OutBuf, L"C:\\WINDOWS\\system32\\xpgui_demo.exe", (int)OutChars);
}

static VOID
PlayStartupSound(
	VOID
	)
{
	typedef UINT (WINAPI *PFN_WAVEOUTGETNUMDEVS)(VOID);
	typedef BOOL (WINAPI *PFN_PLAYSOUNDW)(LPCWSTR, HMODULE, DWORD);
	HMODULE hWinmm = LoadLibraryW(L"winmm.dll");
	PFN_WAVEOUTGETNUMDEVS pGetNumDevs;
	PFN_PLAYSOUNDW pPlaySoundW;
	UINT numDevs;

	if (hWinmm == NULL) {
		WlLog("[winlogon] winmm.dll not available (err=%lu)\n", GetLastError());
		return;
	}
	pGetNumDevs = (PFN_WAVEOUTGETNUMDEVS)GetProcAddress(hWinmm, "waveOutGetNumDevs");
	pPlaySoundW = (PFN_PLAYSOUNDW)GetProcAddress(hWinmm, "PlaySoundW");
	numDevs = pGetNumDevs ? pGetNumDevs() : 0;
	WlLog("[winlogon] winmm loaded: waveOutGetNumDevs=%u\n", numDevs);
	if (numDevs > 0 && pPlaySoundW != NULL) {
		/* SND_ASYNC (0x0001) | SND_NODEFAULT (0x0002) | SND_FILENAME (0x00020000) */
		BOOL ok = pPlaySoundW(L"C:\\WINDOWS\\Media\\Windows XP Startup.wav", NULL, 0x00020003u);
		WlLog("[winlogon] PlaySoundW(Startup) -> %d\n", (int)ok);
	}
}

typedef DWORD (WINAPI *PFN_W32TIMESYNCNOW)(LPCWSTR, ULONG, ULONG);

static DWORD WINAPI
DhcpWatcherThread(
	LPVOID Param
	)
{
	HANDLE hProc = (HANDLE)Param;
	DWORD exitCode = 0;

	WaitForSingleObject(hProc, INFINITE);
	GetExitCodeProcess(hProc, &exitCode);
	WlLog("[winlogon] dhcpc exited code=0x%08lx\n", exitCode);
	CloseHandle(hProc);

	if (exitCode == 0) {
		HMODULE hW32Time = LoadLibraryW(L"w32time.dll");
		if (hW32Time != NULL) {
			PFN_W32TIMESYNCNOW pSync = (PFN_W32TIMESYNCNOW)GetProcAddress(hW32Time, "W32TimeSyncNow");
			if (pSync != NULL) {
				DWORD rc = pSync(NULL, TRUE, 0);
				SYSTEMTIME st;
				GetSystemTime(&st);
				WlLog("[winlogon] w32time sync rc=%lu utc=%04u-%02u-%02u %02u:%02u:%02u\n",
					rc, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
			}
			FreeLibrary(hW32Time);
		}
	}
	return 0;
}

static VOID
StartDhcpClient(
	VOID
	)
{
	STARTUPINFOW si;
	PROCESS_INFORMATION pi;
	WCHAR cmdLine[128];

	RtlZeroMemory(&si, sizeof(si));
	RtlZeroMemory(&pi, sizeof(pi));
	si.cb = sizeof(si);
	si.lpDesktop = L"WinSta0\\Default";
	lstrcpynW(cmdLine, L"C:\\WINDOWS\\system32\\dhcpc.exe /quiet", 128);
	if (CreateProcessW(NULL, cmdLine, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
		HANDLE hThread;
		WlLog("[winlogon] dhcpc started pid=%lu\n", pi.dwProcessId);
		CloseHandle(pi.hThread);
		hThread = CreateThread(NULL, 0, DhcpWatcherThread, pi.hProcess, 0, NULL);
		if (hThread) {
			CloseHandle(hThread);
		} else {
			CloseHandle(pi.hProcess);
		}
	}
}

static VOID
StartRemoteInput(
	VOID
	)
{
	STARTUPINFOW si;
	PROCESS_INFORMATION pi;
	WCHAR cmdLine[128];

	RtlZeroMemory(&si, sizeof(si));
	RtlZeroMemory(&pi, sizeof(pi));
	si.cb = sizeof(si);
	si.lpDesktop = L"WinSta0\\Default";
	lstrcpynW(cmdLine, L"C:\\WINDOWS\\system32\\reminput.exe /quiet", 128);
	if (CreateProcessW(NULL, cmdLine, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
		WlLog("[winlogon] reminput started pid=%lu\n", pi.dwProcessId);
		CloseHandle(pi.hThread);
		CloseHandle(pi.hProcess);
	}
}

static VOID
WinlogonMain(
	HINSTANCE hInstance
	)
{
	HWINSTA hWinSta = NULL;
	HDESK hDeskWinlogon = NULL;
	HDESK hDeskDefault = NULL;
	HANDLE hToken = NULL;
	LUID luidNone = { 0, 0 };
	WNDCLASSW wc;
	WCHAR shellCmd[260];

	WlLog("[winlogon] XP SP1 PowerPC winlogon starting pid=%lu\n", GetCurrentProcessId());

	SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
	SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);

	if (!RegisterLogonProcess(GetCurrentProcessId(), TRUE)) {
		WlLog("[winlogon] RegisterLogonProcess failed err=%lu\n", GetLastError());
	} else {
		WlLog("[winlogon] RegisterLogonProcess OK\n");
	}

	/* WinSta0 MUST be the first window station in the session so win32k binds gTermIO. */
	hWinSta = CreateWindowStationW(L"WinSta0", 0, MAXIMUM_ALLOWED, NULL);
	if (hWinSta == NULL) {
		WlLog("[winlogon] CreateWindowStationW(WinSta0) failed err=%lu\n", GetLastError());
		goto stall;
	}
	WlLog("[winlogon] WinSta0=%p\n", hWinSta);
	SetProcessWindowStation(hWinSta);

	/* Winlogon desktop MUST be created first so win32k locks grpdeskLogon. */
	hDeskWinlogon = CreateDesktopW(L"Winlogon", NULL, NULL, 0, MAXIMUM_ALLOWED, NULL);
	hDeskDefault = CreateDesktopW(L"Default", NULL, NULL, 0, MAXIMUM_ALLOWED, NULL);
	if (hDeskWinlogon == NULL || hDeskDefault == NULL) {
		WlLog("[winlogon] CreateDesktopW failed winlogon=%p default=%p err=%lu\n",
			hDeskWinlogon, hDeskDefault, GetLastError());
		goto stall;
	}
	WlLog("[winlogon] Desktops OK winlogon=%p default=%p\n", hDeskWinlogon, hDeskDefault);

	SetThreadDesktop(hDeskWinlogon);
	SwitchDesktop(hDeskWinlogon);

	RtlZeroMemory(&wc, sizeof(wc));
	wc.style = CS_SAVEBITS;
	wc.lpfnWndProc = SASWndProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"SAS window class";
	RegisterClassW(&wc);

	g_HwndSAS = CreateWindowExW(
		0,
		L"SAS window class",
		L"SAS window",
		WS_OVERLAPPEDWINDOW,
		0, 0, 0, 0,
		NULL, NULL,
		hInstance,
		NULL
	);
	WlLog("[winlogon] SAS hwnd=%p\n", g_HwndSAS);
	if (g_HwndSAS != NULL) {
		SetLogonNotifyWindow(g_HwndSAS);
	}

	/* Launch both before waiting on any services. The controller connects to
	 * LSASS's dispatcher while building its initial service database. */
	StartSystemProcess(&g_ServiceController);
	StartSystemProcess(&g_Lsa);

	WlLog("[winlogon] loading local fonts...\n");
	LoadLocalFonts();

	SwitchDesktop(hDeskDefault);

	SetWindowStationUser(hWinSta, &luidNone, NULL, 0);

	if (NT_SUCCESS(NtOpenProcessToken(NtCurrentProcess(), MAXIMUM_ALLOWED, &hToken))) {
		UpdatePerUserSystemParameters(hToken, UPUSP_USERLOGGEDON);
		NtClose(hToken);
	}

	{
		extern VOID StartThemeServerAndApplyLuna(VOID);
		StartThemeServerAndApplyLuna();
	}

	WaitForSystemServices();
	WatchSystemProcess(&g_ServiceController);
	WatchSystemProcess(&g_Lsa);
	PlayStartupSound();
	StartDhcpClient();
	StartRemoteInput();

	WlLog("[winlogon] WinSta0\\Default active; launching shell...\n");

	for (;;) {
		STARTUPINFOW si;
		PROCESS_INFORMATION pi;
		WCHAR cmdLine[260];

		ReadShellCommand(shellCmd, sizeof(shellCmd) / sizeof(shellCmd[0]));
		lstrcpynW(cmdLine, shellCmd, sizeof(cmdLine) / sizeof(cmdLine[0]));

		RtlZeroMemory(&si, sizeof(si));
		RtlZeroMemory(&pi, sizeof(pi));
		si.cb = sizeof(si);
		si.lpDesktop = L"WinSta0\\Default";

		WlLog("[winlogon] CreateProcessW: %ws\n", cmdLine);
		if (!CreateProcessW(NULL, cmdLine, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
			DWORD err1 = GetLastError();
			WCHAR fallback[260];
			DWORD n = GetSystemDirectoryW(fallback, 220);
			WlLog("[winlogon] shell launch failed err=%lu sysdir=%ws\n", err1, n ? fallback : L"(empty)");
			if (n > 0) {
				lstrcpynW(fallback + n, L"\\xpgui_demo.exe", 40);
				if (CreateProcessW(NULL, fallback, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
					WlLog("[winlogon] fallback launched %ws pid=%lu\n", fallback, pi.dwProcessId);
					goto wait_shell;
				}
				WlLog("[winlogon] fallback %ws failed err=%lu\n", fallback, GetLastError());
			}
			Sleep(2000);
			continue;
		}
		WlLog("[winlogon] shell started pid=%lu\n", pi.dwProcessId);
	wait_shell:
		CloseHandle(pi.hThread);

		for (;;) {
			DWORD wr = MsgWaitForMultipleObjects(1, &pi.hProcess, FALSE, INFINITE, QS_ALLINPUT);
			if (wr == WAIT_OBJECT_0) {
				DWORD exitCode = 0;
				GetExitCodeProcess(pi.hProcess, &exitCode);
				WlLog("[winlogon] shell pid=%lu exited with code 0x%08lx\n", pi.dwProcessId, exitCode);
				break;
			}
			if (wr == WAIT_OBJECT_0 + 1) {
				MSG msg;
				while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
					TranslateMessage(&msg);
					DispatchMessageW(&msg);
				}
			}
		}
		CloseHandle(pi.hProcess);
		Sleep(500);
	}

stall:
	for (;;) {
		Sleep(60000);
	}
}

VOID
WINAPI
WinMainCRTStartup(
	VOID
	)
{
	WinlogonMain(GetModuleHandleW(NULL));
	for (;;) {
		Sleep(60000);
	}
}
