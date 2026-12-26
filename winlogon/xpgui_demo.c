/*
 * Native Win32 GUI bring-up showcase for Windows XP SP1 PowerPC.
 * Renders a classic XP-styled desktop window with GDI title gradient,
 * live system specs (OS build, CPU count, RAM, uptime), and interactive controls.
 */

#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <rpc.h>
#include <objbase.h>
#include <shellapi.h>
#include <shlobj.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static HANDLE g_LogFile = INVALID_HANDLE_VALUE;

static VOID
DemoLog(
	const char *fmt,
	...
	)
{
	char a[256];
	va_list ap;
	int n;
	DWORD written = 0;

	va_start(ap, fmt);
	n = _vsnprintf(a, sizeof(a) - 1, fmt, ap);
	va_end(ap);
	if (n < 0 || n >= (int)sizeof(a) - 1) {
		n = (int)sizeof(a) - 1;
	}
	a[n] = '\0';
	DbgPrint("%s", a);
	if (g_LogFile != INVALID_HANDLE_VALUE) {
		WriteFile(g_LogFile, a, (DWORD)n, &written, NULL);
		FlushFileBuffers(g_LogFile);
	}
}

#define IDC_BTN_INFO   101
#define IDC_BTN_PING   102
#define IDC_EDIT_INPUT 103
#define IDC_BTN_CMD    104
#define IDC_BTN_CALC   105
#define IDC_BTN_NOTE   106
#define IDC_BTN_TASK   107
#define IDC_BTN_REG    108
#define IDT_CLOCK      1

static VOID
LaunchSystemApp(
	LPCWSTR ExeName,
	DWORD CreationFlags
	)
{
	WCHAR path[260];
	DWORD n = GetSystemDirectoryW(path, 220);
	STARTUPINFOW si;
	PROCESS_INFORMATION pi;

	if (n == 0 || n >= 220) {
		DemoLog("[xpgui_demo] GetSystemDirectoryW failed err=%lu\n", GetLastError());
		return;
	}
	lstrcpynW(path + n, L"\\", 260 - (int)n);
	lstrcpynW(path + n + 1, ExeName, 260 - (int)n - 1);

	RtlZeroMemory(&si, sizeof(si));
	RtlZeroMemory(&pi, sizeof(pi));
	si.cb = sizeof(si);
	if (!CreateProcessW(path, path, NULL, NULL, FALSE, CreationFlags, NULL, NULL, &si, &pi)) {
		DemoLog("[xpgui_demo] launch %ws failed err=%lu\n", path, GetLastError());
		return;
	}
	DemoLog("[xpgui_demo] launched %ws pid=%lu\n", path, pi.dwProcessId);
	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
}

static ULONG g_ClickCount = 0;
static HWND g_hEdit = NULL;
static WCHAR g_DriveList[64] = L"(none)";
static HICON g_ShellIcons[4] = { NULL, NULL, NULL, NULL };
static WCHAR g_ComShellSummary[128] = L"COM/Shell: pending";

static DWORD
LogException(
	const char *tag,
	EXCEPTION_POINTERS *ep
	)
{
	if (ep && ep->ExceptionRecord) {
		DemoLog("[comshell] EXCEPTION in %s: code=0x%08lx addr=%p\n",
			tag,
			ep->ExceptionRecord->ExceptionCode,
			ep->ExceptionRecord->ExceptionAddress);
	}
	return EXCEPTION_EXECUTE_HANDLER;
}

static VOID
RunComShellSelfTest(
	VOID
	)
{
	int pass = 0;
	int total = 5;

	/* 1. rpcrt4.dll: UuidCreate + UuidToStringW + RpcStringBindingComposeW */
	__try {
		UUID u;
		unsigned short *uStr = NULL, *bStr = NULL;
		RPC_STATUS st;
		RtlZeroMemory(&u, sizeof(u));
		st = UuidCreate(&u);
		if ((st == RPC_S_OK || st == RPC_S_UUID_LOCAL_ONLY) &&
			UuidToStringW(&u, &uStr) == RPC_S_OK && uStr &&
			RpcStringBindingComposeW(NULL, L"ncalrpc", NULL, L"epmapper", NULL, &bStr) == RPC_S_OK && bStr) {
			pass++;
			DemoLog("[comshell] PASS rpcrt4: uuid=%ws bind=%ws\n", (const WCHAR *)uStr, (const WCHAR *)bStr);
			RpcStringFreeW(&bStr);
			RpcStringFreeW(&uStr);
		} else {
			DemoLog("[comshell] FAIL rpcrt4: st=%ld\n", (long)st);
		}
	} __except(LogException("rpcrt4", GetExceptionInformation())) {}

	/* 2. ole32.dll: CoInitializeEx + CoCreateGuid + StringFromGUID2 + CoTaskMemAlloc */
	__try {
		HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
		GUID g;
		WCHAR gbuf[64];
		void *mem;
		if (SUCCEEDED(hr) && SUCCEEDED(CoCreateGuid(&g)) && StringFromGUID2(&g, gbuf, 64) > 0 && (mem = CoTaskMemAlloc(256)) != NULL) {
			RtlFillMemory(mem, 256, 0x5A);
			CoTaskMemFree(mem);
			pass++;
			DemoLog("[comshell] PASS ole32 core: guid=%ws\n", gbuf);
		} else {
			DemoLog("[comshell] FAIL ole32 core: hr=0x%08lx\n", (unsigned long)hr);
		}
	} __except(LogException("ole32_core", GetExceptionInformation())) {}

	/* 3. ole32.dll: CreateStreamOnHGlobal IStream write + seek + read */
	__try {
		IStream *pStm = NULL;
		const char msg[] = "Hello COM PPC!";
		char rbuf[32];
		ULONG cbW = 0, cbR = 0;
		LARGE_INTEGER zero;
		HRESULT hr = CreateStreamOnHGlobal(NULL, TRUE, &pStm);
		if (SUCCEEDED(hr) && pStm) {
			hr = pStm->lpVtbl->Write(pStm, msg, (ULONG)sizeof(msg), &cbW);
			zero.QuadPart = 0;
			if (SUCCEEDED(hr) && cbW == sizeof(msg) && SUCCEEDED(pStm->lpVtbl->Seek(pStm, zero, STREAM_SEEK_SET, NULL))) {
				RtlZeroMemory(rbuf, sizeof(rbuf));
				if (SUCCEEDED(pStm->lpVtbl->Read(pStm, rbuf, sizeof(msg), &cbR)) && cbR == sizeof(msg) && memcmp(rbuf, msg, sizeof(msg)) == 0) {
					pass++;
					DemoLog("[comshell] PASS ole32 IStream: \"%s\"\n", rbuf);
				}
			}
			pStm->lpVtbl->Release(pStm);
		} else {
			DemoLog("[comshell] FAIL ole32 IStream: hr=0x%08lx\n", (unsigned long)hr);
		}
	} __except(LogException("ole32_istream", GetExceptionInformation())) {}

	/* 4. ole32.dll: Structured Storage StgCreateDocfile + StgOpenStorage round-trip */
	__try {
		IStorage *pStg = NULL;
		IStream *pStm = NULL;
		const WCHAR *stgPath = L"C:\\comtest.stg";
		const char payload[] = "StructuredStoragePPC2600";
		char rbuf[32];
		ULONG cbW = 0, cbR = 0;
		BOOL ok = FALSE;
		HRESULT hr = StgCreateDocfile(stgPath, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, &pStg);
		if (SUCCEEDED(hr) && pStg) {
			hr = pStg->lpVtbl->CreateStream(pStg, L"Data", STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &pStm);
			if (SUCCEEDED(hr) && pStm) {
				hr = pStm->lpVtbl->Write(pStm, payload, (ULONG)sizeof(payload), &cbW);
				pStm->lpVtbl->Release(pStm);
				pStm = NULL;
			}
			hr = pStg->lpVtbl->Commit(pStg, STGC_DEFAULT);
			pStg->lpVtbl->Release(pStg);
			pStg = NULL;
			if (SUCCEEDED(hr) && cbW == sizeof(payload)) {
				hr = StgOpenStorage(stgPath, NULL, STGM_READ | STGM_SHARE_EXCLUSIVE, NULL, 0, &pStg);
				if (SUCCEEDED(hr) && pStg) {
					hr = pStg->lpVtbl->OpenStream(pStg, L"Data", NULL, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &pStm);
					if (SUCCEEDED(hr) && pStm) {
						RtlZeroMemory(rbuf, sizeof(rbuf));
						hr = pStm->lpVtbl->Read(pStm, rbuf, sizeof(payload), &cbR);
						if (SUCCEEDED(hr) && cbR == sizeof(payload) && memcmp(rbuf, payload, sizeof(payload)) == 0) {
							ok = TRUE;
							pass++;
							DemoLog("[comshell] PASS ole32 Docfile: \"%s\"\n", rbuf);
						}
						pStm->lpVtbl->Release(pStm);
					}
					pStg->lpVtbl->Release(pStg);
				}
			}
			DeleteFileW(stgPath);
		}
		if (!ok) DemoLog("[comshell] FAIL ole32 Docfile: hr=0x%08lx\n", (unsigned long)hr);
	} __except(LogException("ole32_docfile", GetExceptionInformation())) {}

	/* 5. shell32.dll: CommandLineToArgvW + SHGetSpecialFolderPathW + SHGetDesktopFolder + ExtractIconExW */
	__try {
		int argc = 0, gotIcons = 0, i;
		LPWSTR *argv = NULL;
		WCHAR winDir[MAX_PATH];
		IShellFolder *pDesktop = NULL;
		HRESULT hrDesk = E_FAIL;
		static const int kIconIdx[4] = { 15, 3, 8, 21 };
		BOOL okArgv = FALSE, okFolder = FALSE, okDesk = FALSE;

		argv = CommandLineToArgvW(L"xp.exe \"hello ppc\" 2600", &argc);
		if (argv) {
			okArgv = (argc == 3 && lstrcmpW(argv[1], L"hello ppc") == 0);
			LocalFree(argv);
		}
		winDir[0] = L'\0';
		okFolder = SHGetSpecialFolderPathW(NULL, winDir, CSIDL_WINDOWS, FALSE);
		hrDesk = SHGetDesktopFolder(&pDesktop);
		if (SUCCEEDED(hrDesk) && pDesktop) {
			okDesk = TRUE;
			pDesktop->lpVtbl->Release(pDesktop);
		}
		for (i = 0; i < 4; i++) {
			HICON hLg = NULL;
			if (ExtractIconExW(L"C:\\WINDOWS\\system32\\shell32.dll", kIconIdx[i], &hLg, NULL, 1) >= 1 && hLg != NULL) {
				g_ShellIcons[i] = hLg;
				gotIcons++;
			}
		}
		DemoLog("[comshell] shell32: argv=%d folder=%d(%ws) desktop=0x%08lx icons=%d/4\n",
			okArgv, okFolder, winDir, (unsigned long)hrDesk, gotIcons);
		if (okArgv && okFolder && okDesk && gotIcons == 4) {
			pass++;
			DemoLog("[comshell] PASS shell32 core!\n");
		}
	} __except(LogException("shell32_tests", GetExceptionInformation())) {}

	wsprintfW(g_ComShellSummary, L"COM/Shell   : %d/%d PASS (rpcrt4 + ole32 + shell32)", pass, total);
	DemoLog("[comshell] SUMMARY: %d/%d PASS\n", pass, total);
}

static VOID
ScanLogicalDrives(
	VOID
	)
{
	DWORD mask = GetLogicalDrives();
	WCHAR *p = g_DriveList;
	int i;

	g_DriveList[0] = L'\0';
	for (i = 0; i < 26; i++) {
		if ((mask & (1u << i)) != 0) {
			if (p != g_DriveList) {
				*p++ = L' ';
			}
			*p++ = (WCHAR)(L'A' + i);
			*p++ = L':';
			*p++ = L'\\';
		}
	}
	*p = L'\0';
	if (g_DriveList[0] == L'\0') {
		lstrcpyW(g_DriveList, L"(none)");
	}
}
static SYSTEM_INFO g_SysInfo;
static OSVERSIONINFOW g_OsVer;
static MEMORYSTATUS g_MemStatus;
static HFONT g_FontTitle = NULL;
static HFONT g_FontBody = NULL;
static HFONT g_FontMono = NULL;

static VOID
DrawDesktopBanner(
	HDC hdc,
	const RECT *rc
	)
{
	HBRUSH brBg, brTop, brAccent, brCard, brBorder;
	HPEN penBorder, oldPen;
	HFONT oldFont;
	RECT r;
	WCHAR buf[256];
	ULONG secs = GetTickCount() / 1000u;

	/* Soft XP-classic desktop card background */
	brBg = CreateSolidBrush(RGB(236, 233, 216));
	FillRect(hdc, rc, brBg);
	DeleteObject(brBg);

	/* Blue XP header strip */
	r.left = 0;
	r.top = 0;
	r.right = rc->right;
	r.bottom = 64;
	brTop = CreateSolidBrush(RGB(0, 78, 152));
	FillRect(hdc, &r, brTop);
	DeleteObject(brTop);

	/* Orange-gold XP accent stripe */
	r.top = 64;
	r.bottom = 68;
	brAccent = CreateSolidBrush(RGB(232, 148, 32));
	FillRect(hdc, &r, brAccent);
	DeleteObject(brAccent);

	SetBkMode(hdc, TRANSPARENT);
	SetTextColor(hdc, RGB(255, 255, 255));
	oldFont = (HFONT)SelectObject(hdc, g_FontTitle);
	TextOutW(hdc, 20, 14, L"Microsoft Windows XP SP1  -  PowerPC Mac99", 42);

	SelectObject(hdc, g_FontBody);
	SetTextColor(hdc, RGB(205, 228, 255));
	TextOutW(hdc, 20, 40, L"Native 32-bit PowerPC Win32 GUI (win32k.sys + CSRSS + framebuf.dll)", 67);

	/* Info card */
	r.left = 20;
	r.top = 86;
	r.right = rc->right - 20;
	r.bottom = 266;
	brCard = CreateSolidBrush(RGB(255, 255, 255));
	brBorder = CreateSolidBrush(RGB(145, 167, 180));
	FillRect(hdc, &r, brCard);
	FrameRect(hdc, &r, brBorder);
	DeleteObject(brCard);
	DeleteObject(brBorder);

	SetTextColor(hdc, RGB(24, 24, 32));
	SelectObject(hdc, g_FontMono);

	wsprintfW(
		buf,
		L"OS Version  : Windows NT %lu.%lu (Build %lu)",
		g_OsVer.dwMajorVersion,
		g_OsVer.dwMinorVersion,
		g_OsVer.dwBuildNumber & 0xFFFFu
	);
	TextOutW(hdc, 36, 102, buf, lstrlenW(buf));

	wsprintfW(
		buf,
		L"Architecture: PowerPC (%lu CPU, PageSize %lu B)",
		g_SysInfo.dwNumberOfProcessors,
		g_SysInfo.dwPageSize
	);
	TextOutW(hdc, 36, 128, buf, lstrlenW(buf));

	wsprintfW(
		buf,
		L"Physical RAM: %lu MB total  /  %lu MB available",
		(ULONG)(g_MemStatus.dwTotalPhys / (1024u * 1024u)),
		(ULONG)(g_MemStatus.dwAvailPhys / (1024u * 1024u))
	);
	TextOutW(hdc, 36, 154, buf, lstrlenW(buf));

	wsprintfW(
		buf,
		L"Display     : %dx%d 32bpp  |  Drives: %s",
		GetSystemMetrics(SM_CXSCREEN),
		GetSystemMetrics(SM_CYSCREEN),
		g_DriveList
	);
	TextOutW(hdc, 36, 180, buf, lstrlenW(buf));

	wsprintfW(
		buf,
		L"Uptime      : %lu.%02lu s    (Button clicks: %lu)",
		secs,
		(GetTickCount() % 1000u) / 10u,
		g_ClickCount
	);
	TextOutW(hdc, 36, 198, buf, lstrlenW(buf));

	TextOutW(hdc, 36, 218, g_ComShellSummary, lstrlenW(g_ComShellSummary));

	/* Color test swatches + extracted real shell32.dll icons */
	penBorder = CreatePen(PS_SOLID, 1, RGB(64, 64, 64));
	oldPen = (HPEN)SelectObject(hdc, penBorder);
	{
		static const COLORREF kColors[6] = {
			RGB(220, 48, 32),   /* Red */
			RGB(46, 168, 60),   /* Green */
			RGB(36, 108, 224),  /* Blue */
			RGB(240, 192, 24),  /* Yellow */
			RGB(0, 128, 128),   /* Teal */
			RGB(128, 64, 192),  /* Purple */
		};
		int i;
		for (i = 0; i < 6; i++) {
			HBRUSH sw = CreateSolidBrush(kColors[i]);
			HBRUSH ob = (HBRUSH)SelectObject(hdc, sw);
			Rectangle(hdc, 36 + i * 48, 238, 76 + i * 48, 258);
			SelectObject(hdc, ob);
			DeleteObject(sw);
		}
		for (i = 0; i < 4; i++) {
			if (g_ShellIcons[i] != NULL) {
				DrawIconEx(hdc, 356 + i * 42, 228, g_ShellIcons[i], 32, 32, 0, NULL, DI_NORMAL);
			}
		}
	}
	SelectObject(hdc, oldPen);
	DeleteObject(penBorder);
	SelectObject(hdc, oldFont);
}

static LRESULT
CALLBACK
DemoWndProc(
	HWND hWnd,
	UINT Msg,
	WPARAM wParam,
	LPARAM lParam
	)
{
	switch (Msg) {
	case WM_CREATE:
		CreateWindowExW(
			0,
			L"BUTTON",
			L"Refresh Info",
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
			20, 282, 120, 28,
			hWnd,
			(HMENU)IDC_BTN_INFO,
			GetModuleHandleW(NULL),
			NULL
		);
		CreateWindowExW(
			0,
			L"BUTTON",
			L"About XP PPC",
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
			152, 282, 120, 28,
			hWnd,
			(HMENU)IDC_BTN_PING,
			GetModuleHandleW(NULL),
			NULL
		);
		CreateWindowExW(
			0,
			L"BUTTON",
			L"Command Prompt",
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
			20, 318, 130, 28,
			hWnd,
			(HMENU)IDC_BTN_CMD,
			GetModuleHandleW(NULL),
			NULL
		);
		CreateWindowExW(
			0,
			L"BUTTON",
			L"Calculator",
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
			162, 318, 120, 28,
			hWnd,
			(HMENU)IDC_BTN_CALC,
			GetModuleHandleW(NULL),
			NULL
		);
		CreateWindowExW(
			0,
			L"BUTTON",
			L"Notepad",
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
			294, 318, 120, 28,
			hWnd,
			(HMENU)IDC_BTN_NOTE,
			GetModuleHandleW(NULL),
			NULL
		);
		CreateWindowExW(
			0,
			L"BUTTON",
			L"Task Manager",
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
			20, 354, 130, 28,
			hWnd,
			(HMENU)IDC_BTN_TASK,
			GetModuleHandleW(NULL),
			NULL
		);
		CreateWindowExW(
			0,
			L"BUTTON",
			L"Registry Editor",
			WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
			162, 354, 130, 28,
			hWnd,
			(HMENU)IDC_BTN_REG,
			GetModuleHandleW(NULL),
			NULL
		);
		g_hEdit = CreateWindowExW(
			WS_EX_CLIENTEDGE,
			L"EDIT",
			L"",
			WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
			284, 284, 268, 24,
			hWnd,
			(HMENU)IDC_EDIT_INPUT,
			GetModuleHandleW(NULL),
			NULL
		);
		if (g_hEdit != NULL) {
			SendMessageW(g_hEdit, WM_SETFONT, (WPARAM)g_FontBody, FALSE);
			SetFocus(g_hEdit);
		}
		SetTimer(hWnd, IDT_CLOCK, 1000, NULL);
		return 0;

	case WM_TIMER:
		GlobalMemoryStatus(&g_MemStatus);
		InvalidateRect(hWnd, NULL, FALSE);
		return 0;

	case WM_COMMAND:
		if (LOWORD(wParam) == IDC_BTN_INFO) {
			g_ClickCount++;
			ScanLogicalDrives();
			DemoLog("[xpgui_demo] Refresh Info clicked! count=%lu\n", g_ClickCount);
			GlobalMemoryStatus(&g_MemStatus);
			InvalidateRect(hWnd, NULL, FALSE);
		} else if (LOWORD(wParam) == IDC_BTN_PING) {
			DemoLog("[xpgui_demo] About XP PPC clicked -> ShellAboutW!\n");
			ShellAboutW(
				hWnd,
				L"Windows XP SP1 PowerPC",
				L"Native 32-bit PowerPC (rpcrt4 + ole32 + shell32)",
				g_ShellIcons[0]
			);
		} else if (LOWORD(wParam) == IDC_BTN_CMD) {
			LaunchSystemApp(L"cmd.exe", CREATE_NEW_CONSOLE);
		} else if (LOWORD(wParam) == IDC_BTN_CALC) {
			LaunchSystemApp(L"calc.exe", 0);
		} else if (LOWORD(wParam) == IDC_BTN_NOTE) {
			LaunchSystemApp(L"notepad.exe", 0);
		} else if (LOWORD(wParam) == IDC_BTN_TASK) {
			LaunchSystemApp(L"taskmgr.exe", 0);
		} else if (LOWORD(wParam) == IDC_BTN_REG) {
			LaunchSystemApp(L"regedit.exe", 0);
		} else if (LOWORD(wParam) == IDC_EDIT_INPUT && HIWORD(wParam) == EN_CHANGE && g_hEdit != NULL) {
			WCHAR text[64];
			int len = GetWindowTextW(g_hEdit, text, 63);
			if (len >= 0) {
				char ascii[64];
				int i;
				for (i = 0; i < len && i < 63; i++) {
					ascii[i] = (text[i] >= 0x20 && text[i] < 0x7F) ? (char)text[i] : '?';
				}
				ascii[i] = '\0';
				DemoLog("[xpgui_demo] EDIT text=\"%s\"\n", ascii);
			}
		}
		return 0;

	case WM_PAINT:
		{
			PAINTSTRUCT ps;
			RECT rc;
			HDC hdc = BeginPaint(hWnd, &ps);
			GetClientRect(hWnd, &rc);
			DrawDesktopBanner(hdc, &rc);
			EndPaint(hWnd, &ps);
		}
		return 0;

	case WM_DESTROY:
		KillTimer(hWnd, IDT_CLOCK);
		PostQuitMessage(0);
		return 0;

	default:
		return DefWindowProcW(hWnd, Msg, wParam, lParam);
	}
}

VOID
WINAPI
WinMainCRTStartup(
	VOID
	)
{
	HINSTANCE hInst = GetModuleHandleW(NULL);
	WNDCLASSW wc;
	HWND hWnd;
	MSG msg;
	int scrW, scrH, winW, winH;

	g_LogFile = CreateFileW(L"C:\\comshell.log", GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	DemoLog("[xpgui_demo] Win32 GUI demo starting!\n");

	RtlZeroMemory(&g_SysInfo, sizeof(g_SysInfo));
	GetSystemInfo(&g_SysInfo);
	RtlZeroMemory(&g_OsVer, sizeof(g_OsVer));
	g_OsVer.dwOSVersionInfoSize = sizeof(g_OsVer);
	GetVersionExW(&g_OsVer);
	RtlZeroMemory(&g_MemStatus, sizeof(g_MemStatus));
	g_MemStatus.dwLength = sizeof(g_MemStatus);
	GlobalMemoryStatus(&g_MemStatus);
	ScanLogicalDrives();
	RunComShellSelfTest();

	g_FontTitle = CreateFontW(-20, 0, 0, 0, FW_BOLD, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, 0, L"Tahoma");
	g_FontBody = CreateFontW(-13, 0, 0, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, 0, L"Tahoma");
	g_FontMono = CreateFontW(-14, 0, 0, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, FIXED_PITCH, L"Courier New");

	RtlZeroMemory(&wc, sizeof(wc));
	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = DemoWndProc;
	wc.hInstance = hInst;
	wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
	wc.lpszClassName = L"XpPpcGuiDemoClass";

	if (!RegisterClassW(&wc)) {
		DemoLog("[xpgui_demo] RegisterClassW failed err=%lu\n", GetLastError());
		ExitProcess(1);
	}

	scrW = GetSystemMetrics(SM_CXSCREEN);
	scrH = GetSystemMetrics(SM_CYSCREEN);
	winW = 580;
	winH = 430;

	hWnd = CreateWindowExW(
		0,
		L"XpPpcGuiDemoClass",
		L"Windows XP SP1 PowerPC - Live Desktop",
		WS_OVERLAPPEDWINDOW | WS_VISIBLE,
		(scrW > winW) ? (scrW - winW) / 2 : 20,
		(scrH > winH) ? (scrH - winH) / 2 : 20,
		winW,
		winH,
		NULL,
		NULL,
		hInst,
		NULL
	);
	if (hWnd == NULL) {
		DemoLog("[xpgui_demo] CreateWindowExW failed err=%lu\n", GetLastError());
		ExitProcess(2);
	}

	ShowWindow(hWnd, SW_SHOWNORMAL);
	UpdateWindow(hWnd);
	DemoLog("[xpgui_demo] window created hwnd=%p (%dx%d screen)\n", hWnd, scrW, scrH);

	while (GetMessageW(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
	ExitProcess(0);
}
