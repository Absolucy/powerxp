// Lightweight remote input and file transfer daemon for Windows XP SP1 PowerPC.
// Accepts plain-text commands on TCP port 5950 for SendInput and raw file PUT/GET.

#define WIN32_LEAN_AND_MEAN
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <winsock2.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REMINPUT_DEFAULT_PORT 5950
#define REMINPUT_LINE_MAX     1024
#define REMINPUT_IDLE_MS      30000
#define REMINPUT_XFER_BUF     32768
#define REMINPUT_MAX_FILE     0x7FFFFFFFUL
#define REMINPUT_EXEC_CAP     262144
#define REMINPUT_EXEC_MAX_MS  600000UL

#define HELD_KEY_NORM 1
#define HELD_KEY_EXT  2

#define HELD_BTN_LEFT   1
#define HELD_BTN_RIGHT  2
#define HELD_BTN_MIDDLE 4

typedef struct {
	SOCKET sock;
	char buf[1024];
	int pos;
	int len;
} CLIENT_CONN;

static int g_quiet = 0;
static HDESK g_desk = NULL;
static BYTE g_xfer_buf[REMINPUT_XFER_BUF];

static void serial_log(const char *fmt, ...) {
	char a[256];
	WCHAR w[256];
	UNICODE_STRING u;
	va_list ap;
	int n, i;

	va_start(ap, fmt);
	n = _vsnprintf(a, sizeof(a) - 1, fmt, ap);
	va_end(ap);
	if (n < 0 || n >= (int)sizeof(a) - 1) n = (int)sizeof(a) - 1;
	a[n] = '\0';
	for (i = 0; i < n; i++) w[i] = (WCHAR)(UCHAR)a[i];
	w[n] = L'\0';
	u.Buffer = w;
	u.Length = (USHORT)(n * sizeof(WCHAR));
	u.MaximumLength = (USHORT)((n + 1) * sizeof(WCHAR));
	NtDisplayString(&u);
	if (!g_quiet) {
		fputs(a, stdout);
		fflush(stdout);
	}
}

static void attach_input_desktop(void) {
	HDESK desk = OpenInputDesktop(0, FALSE, MAXIMUM_ALLOWED);
	if (!desk) return;
	if (SetThreadDesktop(desk)) {
		if (g_desk) CloseDesktop(g_desk);
		g_desk = desk;
	} else {
		CloseDesktop(desk);
	}
}

static UINT send_inputs(UINT count, LPINPUT inputs) {
	UINT sent = SendInput(count, inputs, sizeof(INPUT));
	if (sent == 0 && GetLastError() == ERROR_ACCESS_DENIED) {
		attach_input_desktop();
		sent = SendInput(count, inputs, sizeof(INPUT));
	}
	return sent;
}

static int send_all(SOCKET sock, const char *buf, int len) {
	int off = 0;
	while (off < len) {
		int n = send(sock, buf + off, len - off, 0);
		if (n <= 0) return -1;
		off += n;
	}
	return 0;
}

static int replyf(SOCKET sock, const char *fmt, ...) {
	char buf[REMINPUT_LINE_MAX];
	va_list ap;
	int n;

	va_start(ap, fmt);
	n = _vsnprintf(buf, sizeof(buf) - 1, fmt, ap);
	va_end(ap);
	if (n < 0 || n >= (int)sizeof(buf) - 1) n = (int)sizeof(buf) - 1;
	buf[n] = '\0';
	return send_all(sock, buf, n);
}

// Returns >= 0 line length, -1 on EOF/socket error, -2 if line exceeds cap.
static int conn_read_line(CLIENT_CONN *c, char *out, int cap) {
	int n = 0;
	for (;;) {
		while (c->pos < c->len) {
			char ch = c->buf[c->pos++];
			if (ch == '\r') continue;
			if (ch == '\n') {
				out[n] = '\0';
				return n;
			}
			if (n >= cap - 1) return -2;
			out[n++] = ch;
		}
		c->pos = 0;
		c->len = recv(c->sock, c->buf, sizeof(c->buf), 0);
		if (c->len <= 0) return -1;
	}
}

static int conn_read_exact(CLIENT_CONN *c, BYTE *dst, DWORD need) {
	while (need > 0) {
		if (c->pos < c->len) {
			DWORD avail = (DWORD)(c->len - c->pos);
			DWORD take = avail < need ? avail : need;
			memcpy(dst, c->buf + c->pos, take);
			c->pos += (int)take;
			dst += take;
			need -= take;
		} else {
			int got = recv(c->sock, (char *)dst, (int)need, 0);
			if (got <= 0) return 0;
			dst += got;
			need -= (DWORD)got;
		}
	}
	return 1;
}

static int utf8_to_wide(const char *src, WCHAR *dst, int cap) {
	return MultiByteToWideChar(CP_UTF8, 0, src, -1, dst, cap) > 0;
}

static int handle_ps(CLIENT_CONN *c) {
	HANDLE heap = GetProcessHeap();
	ULONG cap = 65536;
	BYTE *buf = NULL;
	NTSTATUS st = STATUS_INFO_LENGTH_MISMATCH;
	char *out = NULL;
	DWORD out_cap = 16384;
	DWORD out_len = 0;
	ULONG off = 0;

	while (cap <= 4 * 1024 * 1024) {
		ULONG ret_len = 0;
		buf = (BYTE *)HeapAlloc(heap, 0, cap);
		if (!buf) return replyf(c->sock, "ERR oom\n") == 0 ? 1 : -1;
		st = NtQuerySystemInformation(SystemProcessInformation, buf, cap, &ret_len);
		if (st != STATUS_INFO_LENGTH_MISMATCH) break;
		HeapFree(heap, 0, buf);
		buf = NULL;
		cap = ret_len > cap ? ret_len + 16384 : cap * 2;
	}
	if (!NT_SUCCESS(st) || !buf) {
		if (buf) HeapFree(heap, 0, buf);
		return replyf(c->sock, "ERR query 0x%08lx\n", (ULONG)st) == 0 ? 1 : -1;
	}

	out = (char *)HeapAlloc(heap, 0, out_cap);
	if (!out) {
		HeapFree(heap, 0, buf);
		return replyf(c->sock, "ERR oom\n") == 0 ? 1 : -1;
	}

	for (;;) {
		PSYSTEM_PROCESS_INFORMATION spi = (PSYSTEM_PROCESS_INFORMATION)(buf + off);
		char name[260];
		char row[320];
		int n;

		if (spi->ImageName.Buffer && spi->ImageName.Length > 0) {
			int wchars = (int)(spi->ImageName.Length / sizeof(WCHAR));
			int got = WideCharToMultiByte(CP_UTF8, 0, spi->ImageName.Buffer, wchars,
				name, sizeof(name) - 1, NULL, NULL);
			if (got < 0) got = 0;
			name[got] = '\0';
		} else {
			strcpy(name, "System Idle Process");
		}

		n = _snprintf(row, sizeof(row) - 1, "%lu %lu %lu %lu %s\n",
			(ULONG)(ULONG_PTR)spi->UniqueProcessId,
			(ULONG)(ULONG_PTR)spi->InheritedFromUniqueProcessId,
			(ULONG)spi->NumberOfThreads,
			(ULONG)(spi->WorkingSetSize / 1024),
			name);
		if (n < 0 || n >= (int)sizeof(row) - 1) n = (int)sizeof(row) - 1;
		row[n] = '\0';

		if (out_len + (DWORD)n > out_cap) {
			DWORD next_cap = out_cap * 2;
			char *grown;
			while (next_cap < out_len + (DWORD)n) next_cap *= 2;
			grown = (char *)HeapReAlloc(heap, 0, out, next_cap);
			if (!grown) {
				HeapFree(heap, 0, out);
				HeapFree(heap, 0, buf);
				return replyf(c->sock, "ERR oom\n") == 0 ? 1 : -1;
			}
			out = grown;
			out_cap = next_cap;
		}
		memcpy(out + out_len, row, (size_t)n);
		out_len += (DWORD)n;

		if (spi->NextEntryOffset == 0) break;
		off += spi->NextEntryOffset;
	}

	HeapFree(heap, 0, buf);
	if (replyf(c->sock, "OK %lu\n", out_len) != 0 ||
		(out_len > 0 && send_all(c->sock, out, (int)out_len) != 0)) {
		HeapFree(heap, 0, out);
		return -1;
	}
	HeapFree(heap, 0, out);
	return 1;
}

static int handle_start(CLIENT_CONN *c, const char *args) {
	WCHAR wcmd[REMINPUT_LINE_MAX];
	STARTUPINFOW si;
	PROCESS_INFORMATION pi;

	while (*args == ' ') args++;
	if (args[0] == '\0' || !utf8_to_wide(args, wcmd, REMINPUT_LINE_MAX))
		return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;

	RtlZeroMemory(&si, sizeof(si));
	RtlZeroMemory(&pi, sizeof(pi));
	si.cb = sizeof(si);
	si.lpDesktop = L"WinSta0\\Default";
	if (!CreateProcessW(NULL, wcmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
		return replyf(c->sock, "ERR spawn %lu\n", GetLastError()) == 0 ? 1 : -1;

	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
	return replyf(c->sock, "OK %lu\n", pi.dwProcessId) == 0 ? 1 : -1;
}

static void drain_pipe(HANDLE hRead, BYTE *out, DWORD *out_len, DWORD cap) {
	for (;;) {
		DWORD avail = 0;
		DWORD got = 0;
		if (!PeekNamedPipe(hRead, NULL, 0, NULL, &avail, NULL) || avail == 0)
			break;
		if (avail > REMINPUT_XFER_BUF) avail = REMINPUT_XFER_BUF;
		if (!ReadFile(hRead, g_xfer_buf, avail, &got, NULL) || got == 0)
			break;
		if (*out_len < cap) {
			DWORD keep = cap - *out_len;
			if (got < keep) keep = got;
			memcpy(out + *out_len, g_xfer_buf, keep);
			*out_len += keep;
		}
	}
}

static int handle_exec(CLIENT_CONN *c, const char *args) {
	char *end = NULL;
	unsigned long timeout_ms;
	const char *cmd;
	WCHAR wcmd[REMINPUT_LINE_MAX];
	SECURITY_ATTRIBUTES sa;
	HANDLE hRead = NULL, hWrite = NULL, hNul = INVALID_HANDLE_VALUE;
	STARTUPINFOW si;
	PROCESS_INFORMATION pi;
	HANDLE heap = GetProcessHeap();
	BYTE *out = NULL;
	DWORD out_len = 0;
	DWORD start_tick, exit_code = 0;
	int timed_out = 0;

	while (*args == ' ') args++;
	if (*args < '0' || *args > '9')
		return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
	timeout_ms = strtoul(args, &end, 10);
	if (end == args || *end != ' ')
		return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
	if (timeout_ms < 100) timeout_ms = 100;
	if (timeout_ms > REMINPUT_EXEC_MAX_MS) timeout_ms = REMINPUT_EXEC_MAX_MS;

	cmd = end;
	while (*cmd == ' ') cmd++;
	if (cmd[0] == '\0' || !utf8_to_wide(cmd, wcmd, REMINPUT_LINE_MAX))
		return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;

	RtlZeroMemory(&sa, sizeof(sa));
	sa.nLength = sizeof(sa);
	sa.bInheritHandle = TRUE;
	if (!CreatePipe(&hRead, &hWrite, &sa, 0))
		return replyf(c->sock, "ERR pipe %lu\n", GetLastError()) == 0 ? 1 : -1;
	SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

	hNul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
		&sa, OPEN_EXISTING, 0, NULL);

	RtlZeroMemory(&si, sizeof(si));
	RtlZeroMemory(&pi, sizeof(pi));
	si.cb = sizeof(si);
	si.lpDesktop = L"WinSta0\\Default";
	si.dwFlags = STARTF_USESTDHANDLES;
	si.hStdInput = (hNul != INVALID_HANDLE_VALUE) ? hNul : NULL;
	si.hStdOutput = hWrite;
	si.hStdError = hWrite;

	if (!CreateProcessW(NULL, wcmd, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
		DWORD err = GetLastError();
		CloseHandle(hRead);
		CloseHandle(hWrite);
		if (hNul != INVALID_HANDLE_VALUE) CloseHandle(hNul);
		return replyf(c->sock, "ERR spawn %lu\n", err) == 0 ? 1 : -1;
	}
	CloseHandle(hWrite);
	if (hNul != INVALID_HANDLE_VALUE) CloseHandle(hNul);
	CloseHandle(pi.hThread);

	out = (BYTE *)HeapAlloc(heap, 0, REMINPUT_EXEC_CAP);
	if (!out) {
		TerminateProcess(pi.hProcess, 1);
		CloseHandle(pi.hProcess);
		CloseHandle(hRead);
		return replyf(c->sock, "ERR oom\n") == 0 ? 1 : -1;
	}

	start_tick = GetTickCount();
	for (;;) {
		DWORD wr;
		drain_pipe(hRead, out, &out_len, REMINPUT_EXEC_CAP);
		wr = WaitForSingleObject(pi.hProcess, 25);
		if (wr == WAIT_OBJECT_0) {
			drain_pipe(hRead, out, &out_len, REMINPUT_EXEC_CAP);
			break;
		}
		if (GetTickCount() - start_tick >= (DWORD)timeout_ms) {
			timed_out = 1;
			TerminateProcess(pi.hProcess, 124);
			WaitForSingleObject(pi.hProcess, 500);
			drain_pipe(hRead, out, &out_len, REMINPUT_EXEC_CAP);
			break;
		}
	}

	GetExitCodeProcess(pi.hProcess, &exit_code);
	CloseHandle(pi.hProcess);
	CloseHandle(hRead);

	if (timed_out) {
		HeapFree(heap, 0, out);
		return replyf(c->sock, "ERR timeout\n") == 0 ? 1 : -1;
	}
	if (replyf(c->sock, "OK %lu %lu\n", exit_code, out_len) != 0 ||
		(out_len > 0 && send_all(c->sock, (const char *)out, (int)out_len) != 0)) {
		HeapFree(heap, 0, out);
		return -1;
	}
	HeapFree(heap, 0, out);
	return 1;
}

static int handle_kill(CLIENT_CONN *c, const char *args) {
	unsigned long pid = 0;
	HANDLE hProc;

	if (sscanf(args, "%lu", &pid) != 1 || pid == 0)
		return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
	if (pid <= 4 || pid == GetCurrentProcessId())
		return replyf(c->sock, "ERR protected\n") == 0 ? 1 : -1;

	hProc = OpenProcess(PROCESS_TERMINATE, FALSE, (DWORD)pid);
	if (!hProc)
		return replyf(c->sock, "ERR open %lu\n", GetLastError()) == 0 ? 1 : -1;
	if (!TerminateProcess(hProc, 1)) {
		DWORD err = GetLastError();
		CloseHandle(hProc);
		return replyf(c->sock, "ERR terminate %lu\n", err) == 0 ? 1 : -1;
	}
	CloseHandle(hProc);
	return replyf(c->sock, "OK\n") == 0 ? 1 : -1;
}

static DWORD move_replace_locked(const WCHAR *wtmp, const WCHAR *wpath, char *bak_suffix, int bak_cap) {
	WCHAR wbak[512];
	int path_len;
	int i;
	DWORD err;

	bak_suffix[0] = '\0';
	if (MoveFileExW(wtmp, wpath, MOVEFILE_REPLACE_EXISTING))
		return NO_ERROR;
	err = GetLastError();
	if (err != ERROR_ACCESS_DENIED && err != ERROR_SHARING_VIOLATION)
		return err;

	path_len = lstrlenW(wpath);
	for (i = 0; i <= 32; i++) {
		int j;
		if (i == 0)
			_snprintf(bak_suffix, bak_cap, ".bak");
		else
			_snprintf(bak_suffix, bak_cap, ".bak.%d", i);
		bak_suffix[bak_cap - 1] = '\0';
		if (path_len + (int)strlen(bak_suffix) >= 512)
			return ERROR_FILENAME_EXCED_RANGE;
		lstrcpyW(wbak, wpath);
		for (j = 0; bak_suffix[j]; j++)
			wbak[path_len + j] = (WCHAR)(UCHAR)bak_suffix[j];
		wbak[path_len + j] = L'\0';

		if (MoveFileExW(wpath, wbak, MOVEFILE_REPLACE_EXISTING)) {
			if (MoveFileExW(wtmp, wpath, MOVEFILE_REPLACE_EXISTING))
				return NO_ERROR;
			err = GetLastError();
			MoveFileExW(wbak, wpath, 0);
			bak_suffix[0] = '\0';
			return err;
		}
		err = GetLastError();
		if (err != ERROR_ACCESS_DENIED && err != ERROR_SHARING_VIOLATION) {
			bak_suffix[0] = '\0';
			return err;
		}
	}
	bak_suffix[0] = '\0';
	return err;
}

static int handle_put(CLIENT_CONN *c, const char *args, int replace) {
	char *end = NULL;
	unsigned long size;
	const char *path;
	WCHAR wpath[512];
	WCHAR wtmp[512];
	const WCHAR *wopen;
	HANDLE hFile;
	DWORD rem;

	while (*args == ' ') args++;
	if (*args < '0' || *args > '9')
		return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
	size = strtoul(args, &end, 10);
	if (end == args || *end != ' ' || size > REMINPUT_MAX_FILE)
		return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
	path = end;
	while (*path == ' ') path++;
	if (path[0] == '\0' || !utf8_to_wide(path, wpath, 512))
		return replyf(c->sock, "ERR path\n") == 0 ? 1 : -1;

	if (replace) {
		int n = lstrlenW(wpath);
		if (n + 16 >= 512)
			return replyf(c->sock, "ERR path\n") == 0 ? 1 : -1;
		lstrcpyW(wtmp, wpath);
		lstrcpyW(wtmp + n, L".new");
		wopen = wtmp;
	} else {
		wopen = wpath;
	}

	hFile = CreateFileW(wopen, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return replyf(c->sock, "ERR open %lu\n", GetLastError()) == 0 ? 1 : -1;

	if (replyf(c->sock, "READY\n") != 0) {
		CloseHandle(hFile);
		DeleteFileW(wopen);
		return -1;
	}

	rem = (DWORD)size;
	while (rem > 0) {
		DWORD chunk = rem > REMINPUT_XFER_BUF ? REMINPUT_XFER_BUF : rem;
		DWORD written = 0;
		if (!conn_read_exact(c, g_xfer_buf, chunk)) {
			CloseHandle(hFile);
			DeleteFileW(wopen);
			return -1;
		}
		if (!WriteFile(hFile, g_xfer_buf, chunk, &written, NULL) || written != chunk) {
			DWORD err = GetLastError();
			CloseHandle(hFile);
			DeleteFileW(wopen);
			replyf(c->sock, "ERR write %lu\n", err);
			return -1;
		}
		rem -= chunk;
	}

	FlushFileBuffers(hFile);
	CloseHandle(hFile);

	if (replace) {
		char bak_suffix[16];
		DWORD err = move_replace_locked(wtmp, wpath, bak_suffix, sizeof(bak_suffix));
		if (err != NO_ERROR) {
			DeleteFileW(wtmp);
			return replyf(c->sock, "ERR replace %lu\n", err) == 0 ? 1 : -1;
		}
		if (bak_suffix[0])
			return replyf(c->sock, "OK %lu %s%s\n", size, path, bak_suffix) == 0 ? 1 : -1;
	}
	return replyf(c->sock, "OK %lu\n", size) == 0 ? 1 : -1;
}

static int handle_get(CLIENT_CONN *c, const char *args) {
	WCHAR wpath[512];
	HANDLE hFile;
	DWORD size, high = 0, rem;

	while (*args == ' ') args++;
	if (args[0] == '\0' || !utf8_to_wide(args, wpath, 512))
		return replyf(c->sock, "ERR path\n") == 0 ? 1 : -1;

	hFile = CreateFileW(wpath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
		NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return replyf(c->sock, "ERR open %lu\n", GetLastError()) == 0 ? 1 : -1;

	size = GetFileSize(hFile, &high);
	if ((size == INVALID_FILE_SIZE && GetLastError() != NO_ERROR) || high != 0 || size > REMINPUT_MAX_FILE) {
		CloseHandle(hFile);
		return replyf(c->sock, "ERR size\n") == 0 ? 1 : -1;
	}

	if (replyf(c->sock, "OK %lu\n", size) != 0) {
		CloseHandle(hFile);
		return -1;
	}

	rem = size;
	while (rem > 0) {
		DWORD chunk = rem > REMINPUT_XFER_BUF ? REMINPUT_XFER_BUF : rem;
		DWORD got = 0;
		if (!ReadFile(hFile, g_xfer_buf, chunk, &got, NULL) || got == 0) {
			CloseHandle(hFile);
			return -1;
		}
		if (send_all(c->sock, (const char *)g_xfer_buf, (int)got) != 0) {
			CloseHandle(hFile);
			return -1;
		}
		rem -= got;
	}

	CloseHandle(hFile);
	return 1;
}

static int inject_key(UINT vk, UINT scan, int ext, int up) {
	INPUT in;
	RtlZeroMemory(&in, sizeof(in));
	in.type = INPUT_KEYBOARD;
	in.ki.wVk = (WORD)vk;
	in.ki.wScan = (WORD)(scan ? scan : MapVirtualKeyW(vk, 0));
	in.ki.dwFlags = (ext ? KEYEVENTF_EXTENDEDKEY : 0) | (up ? KEYEVENTF_KEYUP : 0);
	return send_inputs(1, &in) == 1;
}

static int inject_button(int btn_bit, int up) {
	INPUT in;
	DWORD flag = 0;

	if (btn_bit == HELD_BTN_LEFT)
		flag = up ? MOUSEEVENTF_LEFTUP : MOUSEEVENTF_LEFTDOWN;
	else if (btn_bit == HELD_BTN_RIGHT)
		flag = up ? MOUSEEVENTF_RIGHTUP : MOUSEEVENTF_RIGHTDOWN;
	else if (btn_bit == HELD_BTN_MIDDLE)
		flag = up ? MOUSEEVENTF_MIDDLEUP : MOUSEEVENTF_MIDDLEDOWN;
	else
		return 0;

	RtlZeroMemory(&in, sizeof(in));
	in.type = INPUT_MOUSE;
	in.mi.dwFlags = flag;
	return send_inputs(1, &in) == 1;
}

// Release anything the client left held down so an interrupted script cannot stick Shift/Ctrl/mouse.
static void release_held(BYTE held_vk[256], BYTE *held_btns) {
	int vk;

	for (vk = 1; vk < 255; vk++) {
		if (held_vk[vk] & HELD_KEY_NORM) inject_key((UINT)vk, 0, 0, 1);
		if (held_vk[vk] & HELD_KEY_EXT) inject_key((UINT)vk, 0, 1, 1);
		held_vk[vk] = 0;
	}
	if (*held_btns & HELD_BTN_LEFT) inject_button(HELD_BTN_LEFT, 1);
	if (*held_btns & HELD_BTN_RIGHT) inject_button(HELD_BTN_RIGHT, 1);
	if (*held_btns & HELD_BTN_MIDDLE) inject_button(HELD_BTN_MIDDLE, 1);
	*held_btns = 0;
}

// Returns 1 to continue, 0 on clean QUIT, -1 on socket or framing error.
static int handle_command(CLIENT_CONN *c, const char *line, BYTE held_vk[256], BYTE *held_btns) {
	char cmd[16];
	char a1[16], a2[16];
	long x, y, delta;
	unsigned int vk, scan, ext, cp;
	const char *rest;

	cmd[0] = '\0';
	if (sscanf(line, "%15s", cmd) != 1) return 1;
	rest = line;
	while (*rest == ' ') rest++;
	while (*rest && *rest != ' ') rest++;

	if (_stricmp(cmd, "PING") == 0) {
		int cx = GetSystemMetrics(SM_CXSCREEN);
		int cy = GetSystemMetrics(SM_CYSCREEN);
		POINT pt;
		pt.x = 0;
		pt.y = 0;
		GetCursorPos(&pt);
		return replyf(c->sock, "OK %d %d %ld %ld\n", cx, cy, pt.x, pt.y) == 0 ? 1 : -1;
	}

	if (_stricmp(cmd, "QUIT") == 0) {
		replyf(c->sock, "OK\n");
		return 0;
	}

	if (_stricmp(cmd, "PUT") == 0)
		return handle_put(c, rest, 0);

	if (_stricmp(cmd, "REPLACE") == 0)
		return handle_put(c, rest, 1);

	if (_stricmp(cmd, "GET") == 0)
		return handle_get(c, rest);

	if (_stricmp(cmd, "PS") == 0)
		return handle_ps(c);

	if (_stricmp(cmd, "START") == 0)
		return handle_start(c, rest);

	if (_stricmp(cmd, "EXEC") == 0)
		return handle_exec(c, rest);

	if (_stricmp(cmd, "KILL") == 0)
		return handle_kill(c, rest);

	if (_stricmp(cmd, "MOVE") == 0) {
		int cx, cy;
		INPUT in;
		POINT pt;
		if (sscanf(line, "%*15s %ld %ld", &x, &y) != 2)
			return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
		cx = GetSystemMetrics(SM_CXSCREEN);
		cy = GetSystemMetrics(SM_CYSCREEN);
		if (cx <= 0 || cy <= 0)
			return replyf(c->sock, "ERR screen\n") == 0 ? 1 : -1;
		if (x < 0) x = 0;
		if (x >= cx) x = cx - 1;
		if (y < 0) y = 0;
		if (y >= cy) y = cy - 1;
		RtlZeroMemory(&in, sizeof(in));
		in.type = INPUT_MOUSE;
		// win32k GetMouseCoord computes (dx * cx) >> 16, so ceiling division lands on the exact pixel.
		in.mi.dx = (LONG)((((ULONG)x * 65536UL) + (ULONG)cx - 1UL) / (ULONG)cx);
		in.mi.dy = (LONG)((((ULONG)y * 65536UL) + (ULONG)cy - 1UL) / (ULONG)cy);
		in.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
		if (send_inputs(1, &in) != 1)
			return replyf(c->sock, "ERR sendinput %lu\n", GetLastError()) == 0 ? 1 : -1;
		pt.x = x;
		pt.y = y;
		GetCursorPos(&pt);
		return replyf(c->sock, "OK %ld %ld\n", pt.x, pt.y) == 0 ? 1 : -1;
	}

	if (_stricmp(cmd, "REL") == 0) {
		INPUT in;
		if (sscanf(line, "%*15s %ld %ld", &x, &y) != 2)
			return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
		RtlZeroMemory(&in, sizeof(in));
		in.type = INPUT_MOUSE;
		in.mi.dx = (LONG)x;
		in.mi.dy = (LONG)y;
		in.mi.dwFlags = MOUSEEVENTF_MOVE;
		if (send_inputs(1, &in) != 1)
			return replyf(c->sock, "ERR sendinput %lu\n", GetLastError()) == 0 ? 1 : -1;
		return replyf(c->sock, "OK\n") == 0 ? 1 : -1;
	}

	if (_stricmp(cmd, "BTN") == 0) {
		int btn_bit = 0;
		int up;
		if (sscanf(line, "%*15s %15s %15s", a1, a2) != 2)
			return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
		if (_stricmp(a1, "left") == 0) btn_bit = HELD_BTN_LEFT;
		else if (_stricmp(a1, "right") == 0) btn_bit = HELD_BTN_RIGHT;
		else if (_stricmp(a1, "middle") == 0) btn_bit = HELD_BTN_MIDDLE;
		else return replyf(c->sock, "ERR button\n") == 0 ? 1 : -1;

		if (_stricmp(a2, "down") == 0) up = 0;
		else if (_stricmp(a2, "up") == 0) up = 1;
		else return replyf(c->sock, "ERR state\n") == 0 ? 1 : -1;

		if (!inject_button(btn_bit, up))
			return replyf(c->sock, "ERR sendinput %lu\n", GetLastError()) == 0 ? 1 : -1;
		if (up) *held_btns &= (BYTE)~btn_bit;
		else *held_btns |= (BYTE)btn_bit;
		return replyf(c->sock, "OK\n") == 0 ? 1 : -1;
	}

	if (_stricmp(cmd, "WHEEL") == 0) {
		INPUT in;
		if (sscanf(line, "%*15s %ld", &delta) != 1)
			return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
		RtlZeroMemory(&in, sizeof(in));
		in.type = INPUT_MOUSE;
		in.mi.mouseData = (DWORD)delta;
		in.mi.dwFlags = MOUSEEVENTF_WHEEL;
		if (send_inputs(1, &in) != 1)
			return replyf(c->sock, "ERR sendinput %lu\n", GetLastError()) == 0 ? 1 : -1;
		return replyf(c->sock, "OK\n") == 0 ? 1 : -1;
	}

	if (_stricmp(cmd, "KEY") == 0) {
		int n, up;
		BYTE bit;
		scan = 0;
		ext = 0;
		n = sscanf(line, "%*15s %15s %x %x %u", a1, &vk, &scan, &ext);
		if (n < 2 || vk == 0 || vk >= 255)
			return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
		if (_stricmp(a1, "down") == 0) up = 0;
		else if (_stricmp(a1, "up") == 0) up = 1;
		else return replyf(c->sock, "ERR state\n") == 0 ? 1 : -1;

		if (!inject_key(vk, scan, ext != 0, up))
			return replyf(c->sock, "ERR sendinput %lu\n", GetLastError()) == 0 ? 1 : -1;
		bit = ext ? HELD_KEY_EXT : HELD_KEY_NORM;
		if (up) held_vk[vk] &= (BYTE)~bit;
		else held_vk[vk] |= bit;
		return replyf(c->sock, "OK\n") == 0 ? 1 : -1;
	}

	if (_stricmp(cmd, "UNI") == 0) {
		INPUT ins[2];
		if (sscanf(line, "%*15s %x", &cp) != 1 || cp == 0 || cp > 0xFFFF)
			return replyf(c->sock, "ERR args\n") == 0 ? 1 : -1;
		RtlZeroMemory(ins, sizeof(ins));
		ins[0].type = INPUT_KEYBOARD;
		ins[0].ki.wScan = (WORD)cp;
		ins[0].ki.dwFlags = KEYEVENTF_UNICODE;
		ins[1].type = INPUT_KEYBOARD;
		ins[1].ki.wScan = (WORD)cp;
		ins[1].ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
		if (send_inputs(2, ins) != 2)
			return replyf(c->sock, "ERR sendinput %lu\n", GetLastError()) == 0 ? 1 : -1;
		return replyf(c->sock, "OK\n") == 0 ? 1 : -1;
	}

	return replyf(c->sock, "ERR unknown\n") == 0 ? 1 : -1;
}

static void serve_client(SOCKET sock) {
	CLIENT_CONN conn;
	char line[REMINPUT_LINE_MAX];
	int one = 1;
	DWORD timeout_ms = REMINPUT_IDLE_MS;
	BYTE held_vk[256];
	BYTE held_btns = 0;

	conn.sock = sock;
	conn.pos = 0;
	conn.len = 0;
	RtlZeroMemory(held_vk, sizeof(held_vk));
	setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, (const char *)&one, sizeof(one));
	setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout_ms, sizeof(timeout_ms));
	attach_input_desktop();

	for (;;) {
		int len = conn_read_line(&conn, line, sizeof(line));
		int rc;
		if (len == -2) {
			replyf(sock, "ERR line too long\n");
			break;
		}
		if (len < 0) break;
		rc = handle_command(&conn, line, held_vk, &held_btns);
		if (rc <= 0) break;
	}

	release_held(held_vk, &held_btns);
}

static SOCKET open_listener(USHORT port) {
	int attempt;
	for (attempt = 0; attempt < 60; attempt++) {
		SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
		if (s != INVALID_SOCKET) {
			struct sockaddr_in addr;
			int one = 1;
			setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char *)&one, sizeof(one));
			RtlZeroMemory(&addr, sizeof(addr));
			addr.sin_family = AF_INET;
			addr.sin_addr.s_addr = htonl(INADDR_ANY);
			addr.sin_port = htons(port);
			if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) == 0 && listen(s, 4) == 0)
				return s;
			serial_log("[reminput] bind/listen :%u attempt %d failed wsa=%d\n",
				(unsigned)port, attempt + 1, WSAGetLastError());
			closesocket(s);
		} else {
			serial_log("[reminput] socket() attempt %d failed wsa=%d\n",
				attempt + 1, WSAGetLastError());
		}
		Sleep(500);
	}
	return INVALID_SOCKET;
}

int main(int argc, char **argv) {
	WSADATA wsa;
	HANDLE mutex;
	SOCKET listener;
	USHORT port = REMINPUT_DEFAULT_PORT;
	int i;

	for (i = 1; i < argc; i++) {
		if (_stricmp(argv[i], "/quiet") == 0 || _stricmp(argv[i], "-q") == 0) {
			g_quiet = 1;
		} else if ((_stricmp(argv[i], "/port") == 0 || _stricmp(argv[i], "-p") == 0) && i + 1 < argc) {
			int p = atoi(argv[++i]);
			if (p > 0 && p <= 65535) port = (USHORT)p;
		}
	}

	mutex = CreateMutexW(NULL, TRUE, L"Global\\PowerXpRemInput");
	if (mutex && GetLastError() == ERROR_ALREADY_EXISTS) {
		serial_log("[reminput] already running\n");
		CloseHandle(mutex);
		return 0;
	}

	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
		serial_log("[reminput] WSAStartup failed\n");
		if (mutex) CloseHandle(mutex);
		return 1;
	}

	listener = open_listener(port);
	if (listener == INVALID_SOCKET) {
		serial_log("[reminput] failed to listen on :%u\n", (unsigned)port);
		WSACleanup();
		if (mutex) CloseHandle(mutex);
		return 1;
	}

	serial_log("[reminput] listening on 0.0.0.0:%u\n", (unsigned)port);

	for (;;) {
		struct sockaddr_in peer;
		int peer_len = sizeof(peer);
		SOCKET client = accept(listener, (struct sockaddr *)&peer, &peer_len);
		if (client == INVALID_SOCKET) {
			Sleep(100);
			continue;
		}
		serve_client(client);
		closesocket(client);
	}
}
