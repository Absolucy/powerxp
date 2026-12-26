/*
 * Clean-room in-process Windows XP Theme Service (\ThemeApiPort LPC server)
 * hosted by winlogon.exe. Delegates all session/section/hook state to real
 * uxtheme.dll server exports (uxthemep.lib) and activates Luna on startup.
 */

#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <lpcthemes.h>

/* Private uxtheme.dll server & loader ordinals (loaded dynamically AFTER WinSta0/Desktops exist) */
typedef HANDLE HTHEMEFILE;

typedef void *(WINAPI *PFN_SessionAllocate)(HANDLE, DWORD, void *, void *, void *, DWORD, DWORD);
typedef int (WINAPI *PFN_GetCurrentChangeNumber)(void *);
typedef int (WINAPI *PFN_GetNewChangeNumber)(void *);
typedef void (WINAPI *PFN_MarkSection)(HANDLE, DWORD, DWORD);
typedef BOOL (WINAPI *PFN_AreThemeHooksActive)(void *);
typedef HRESULT (WINAPI *PFN_ThemeHooksOn)(void *);
typedef HRESULT (WINAPI *PFN_ThemeHooksOff)(void *);
typedef HRESULT (WINAPI *PFN_SetGlobalTheme)(void *, HANDLE);
typedef HRESULT (WINAPI *PFN_GetGlobalTheme)(void *, HANDLE *);
typedef HRESULT (WINAPI *PFN_LoadTheme)(void *, HANDLE, HANDLE *, LPCWSTR, LPCWSTR, LPCWSTR);
typedef HRESULT (WINAPI *PFN_OpenThemeFile)(LPCWSTR, LPCWSTR, LPCWSTR, HTHEMEFILE *, BOOL);
typedef HRESULT (WINAPI *PFN_ApplyTheme)(HTHEMEFILE, DWORD, HWND);
typedef HRESULT (WINAPI *PFN_CloseThemeFile)(HTHEMEFILE);

static HMODULE g_hUxTheme = NULL;
static PFN_SessionAllocate pfnSessionAllocate = NULL;
static PFN_GetCurrentChangeNumber pfnGetCurrentChangeNumber = NULL;
static PFN_GetNewChangeNumber pfnGetNewChangeNumber = NULL;
static PFN_MarkSection pfnMarkSection = NULL;
static PFN_AreThemeHooksActive pfnAreThemeHooksActive = NULL;
static PFN_ThemeHooksOn pfnThemeHooksOn = NULL;
static PFN_ThemeHooksOff pfnThemeHooksOff = NULL;
static PFN_SetGlobalTheme pfnSetGlobalTheme = NULL;
static PFN_GetGlobalTheme pfnGetGlobalTheme = NULL;
static PFN_LoadTheme pfnLoadTheme = NULL;
static PFN_OpenThemeFile pfnOpenThemeFile = NULL;
static PFN_ApplyTheme pfnApplyTheme = NULL;
static PFN_CloseThemeFile pfnCloseThemeFile = NULL;
static void *pfnThemeHooksInstall = NULL;
static void *pfnThemeHooksRemove = NULL;
static void *pfnServerClearStockObjects = NULL;

static BOOL
LoadUxThemeServerExports(
	VOID
	)
{
	g_hUxTheme = LoadLibraryW(L"uxtheme.dll");
	if (!g_hUxTheme) {
		return FALSE;
	}
	pfnOpenThemeFile          = (PFN_OpenThemeFile)GetProcAddress(g_hUxTheme, (LPCSTR)2);
	pfnCloseThemeFile         = (PFN_CloseThemeFile)GetProcAddress(g_hUxTheme, (LPCSTR)3);
	pfnApplyTheme             = (PFN_ApplyTheme)GetProcAddress(g_hUxTheme, (LPCSTR)4);
	pfnSessionAllocate        = (PFN_SessionAllocate)GetProcAddress(g_hUxTheme, (LPCSTR)20);
	pfnThemeHooksOn           = (PFN_ThemeHooksOn)GetProcAddress(g_hUxTheme, (LPCSTR)22);
	pfnThemeHooksOff          = (PFN_ThemeHooksOff)GetProcAddress(g_hUxTheme, (LPCSTR)23);
	pfnAreThemeHooksActive    = (PFN_AreThemeHooksActive)GetProcAddress(g_hUxTheme, (LPCSTR)24);
	pfnGetCurrentChangeNumber = (PFN_GetCurrentChangeNumber)GetProcAddress(g_hUxTheme, (LPCSTR)25);
	pfnGetNewChangeNumber     = (PFN_GetNewChangeNumber)GetProcAddress(g_hUxTheme, (LPCSTR)26);
	pfnSetGlobalTheme         = (PFN_SetGlobalTheme)GetProcAddress(g_hUxTheme, (LPCSTR)27);
	pfnGetGlobalTheme         = (PFN_GetGlobalTheme)GetProcAddress(g_hUxTheme, (LPCSTR)28);
	pfnLoadTheme              = (PFN_LoadTheme)GetProcAddress(g_hUxTheme, (LPCSTR)30);
	pfnThemeHooksInstall      = (void *)GetProcAddress(g_hUxTheme, (LPCSTR)34);
	pfnThemeHooksRemove       = (void *)GetProcAddress(g_hUxTheme, (LPCSTR)35);
	pfnServerClearStockObjects = (void *)GetProcAddress(g_hUxTheme, (LPCSTR)62);
	pfnMarkSection            = (PFN_MarkSection)GetProcAddress(g_hUxTheme, (LPCSTR)63);

	return pfnOpenThemeFile && pfnCloseThemeFile && pfnApplyTheme &&
		pfnSessionAllocate && pfnThemeHooksOn && pfnThemeHooksOff &&
		pfnAreThemeHooksActive && pfnGetCurrentChangeNumber &&
		pfnGetNewChangeNumber && pfnSetGlobalTheme && pfnGetGlobalTheme &&
		pfnLoadTheme && pfnThemeHooksInstall && pfnThemeHooksRemove &&
		pfnServerClearStockObjects && pfnMarkSection;
}

#define QTS_AVAILABLE        (1 << 0)
#define QTS_RUNNING          (1 << 1)
#define AT_LOAD_SYSMETRICS   (1 << 0)
#define AT_SYNC_LOADMETRICS  (1 << 3)

extern VOID WlLog(const char *fmt, ...);

typedef struct _THEME_CLIENT_CTX {
	HANDLE hClientProcess;
	HANDLE hCommPort;
} THEME_CLIENT_CTX;

static void *g_ThemeSession = NULL;
static HANDLE g_ThemeReadyEvent = NULL;

static BOOL
ReadClientWStr(
	HANDLE hClientProc,
	LPCWSTR pClientStr,
	int cch,
	WCHAR *buf,
	int maxCch
	)
{
	SIZE_T nRead = 0;
	if (!pClientStr || cch <= 0 || cch > maxCch) {
		return FALSE;
	}
	if (!ReadProcessMemory(hClientProc, pClientStr, buf, (SIZE_T)cch * sizeof(WCHAR), &nRead)) {
		return FALSE;
	}
	buf[cch - 1] = L'\0';
	return TRUE;
}

static DWORD
WINAPI
ThemeApiPortThread(
	LPVOID lpParam
	)
{
	UNICODE_STRING portName;
	OBJECT_ATTRIBUTES oa;
	SECURITY_DESCRIPTOR sd;
	HANDLE hListenPort = NULL;
	NTSTATUS st;
	union {
		THEMESAPI_PORT_MESSAGE msg;
		BYTE raw[512];
	} reqBuf, replyBuf;
	BOOLEAN hasReply = FALSE;
	PVOID portCtx = NULL;

	(void)lpParam;

	InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION);
	SetSecurityDescriptorDacl(&sd, TRUE, NULL, FALSE);

	RtlInitUnicodeString(&portName, THEMES_PORT_NAME);
	InitializeObjectAttributes(&oa, &portName, OBJ_CASE_INSENSITIVE, NULL, &sd);

	st = NtCreatePort(
		&hListenPort,
		&oa,
		128,
		256,
		0
	);
	if (!NT_SUCCESS(st)) {
		WlLog("[themesrv] NtCreatePort(\\ThemeApiPort) failed 0x%08lx\n", st);
		if (g_ThemeReadyEvent) SetEvent(g_ThemeReadyEvent);
		return 1;
	}

	g_ThemeSession = pfnSessionAllocate(
		GetCurrentProcess(),
		1,
		pfnThemeHooksInstall,
		pfnThemeHooksRemove,
		pfnServerClearStockObjects,
		0,
		0
	);
	WlLog("[themesrv] \\ThemeApiPort ready, session=%p\n", g_ThemeSession);
	if (g_ThemeReadyEvent) {
		SetEvent(g_ThemeReadyEvent);
	}

	for (;;) {
		USHORT msgType;

		RtlZeroMemory(&reqBuf, sizeof(reqBuf));
		st = NtReplyWaitReceivePort(
			hListenPort,
			&portCtx,
			hasReply ? &replyBuf.msg.portMessage : NULL,
			&reqBuf.msg.portMessage
		);
		hasReply = FALSE;

		if (!NT_SUCCESS(st)) {
			WlLog("[themesrv] NtReplyWaitReceivePort st=0x%08lx\n", st);
			continue;
		}

		msgType = (USHORT)(reqBuf.msg.portMessage.u2.s2.Type & 0x00FF);

		if (msgType == LPC_CONNECTION_REQUEST) {
			OBJECT_ATTRIBUTES oaProc;
			HANDLE hClientProc = NULL;
			HANDLE hCommPort = NULL;
			THEME_CLIENT_CTX *ctx = NULL;
			BOOLEAN accept = FALSE;

			InitializeObjectAttributes(&oaProc, NULL, 0, NULL, NULL);
			if (NT_SUCCESS(NtOpenProcess(&hClientProc, PROCESS_DUP_HANDLE | PROCESS_VM_READ, &oaProc, &reqBuf.msg.portMessage.ClientId))) {
				ctx = (THEME_CLIENT_CTX *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(THEME_CLIENT_CTX));
				if (ctx) {
					ctx->hClientProcess = hClientProc;
					accept = TRUE;
				} else {
					NtClose(hClientProc);
				}
			}

			st = NtAcceptConnectPort(&hCommPort, ctx, &reqBuf.msg.portMessage, accept, NULL, NULL);
			if (NT_SUCCESS(st) && accept) {
				ctx->hCommPort = hCommPort;
				NtCompleteConnectPort(hCommPort);
			} else if (ctx) {
				if (ctx->hClientProcess) NtClose(ctx->hClientProcess);
				HeapFree(GetProcessHeap(), 0, ctx);
			}
			continue;
		}

		if (msgType == LPC_PORT_CLOSED || msgType == LPC_CLIENT_DIED) {
			THEME_CLIENT_CTX *ctx = (THEME_CLIENT_CTX *)portCtx;
			if (ctx) {
				if (ctx->hCommPort) NtClose(ctx->hCommPort);
				if (ctx->hClientProcess) NtClose(ctx->hClientProcess);
				HeapFree(GetProcessHeap(), 0, ctx);
			}
			continue;
		}

		if (msgType == LPC_REQUEST) {
			THEME_CLIENT_CTX *ctx = (THEME_CLIENT_CTX *)portCtx;
			HANDLE hClientProc = ctx ? ctx->hClientProcess : NULL;
			ULONG apiNum = reqBuf.msg.apiThemes.apiGeneric.ulAPINumber & API_GENERIC_NUMBER_MASK;
			NTSTATUS apiSt = STATUS_SUCCESS;

			switch (apiNum) {
			case API_THEMES_THEMEHOOKSON:
				reqBuf.msg.apiThemes.apiSpecific.apiThemeHooksOn.out.hr = pfnThemeHooksOn(g_ThemeSession);
				WlLog("[themesrv] ThemeHooksOn hr=0x%08lx\n", (ULONG)reqBuf.msg.apiThemes.apiSpecific.apiThemeHooksOn.out.hr);
				break;

			case API_THEMES_THEMEHOOKSOFF:
				reqBuf.msg.apiThemes.apiSpecific.apiThemeHooksOff.out.hr = pfnThemeHooksOff(g_ThemeSession);
				break;

			case API_THEMES_GETSTATUSFLAGS: {
				DWORD flags = QTS_AVAILABLE;
				if (pfnAreThemeHooksActive(g_ThemeSession)) {
					flags |= QTS_RUNNING;
				}
				reqBuf.msg.apiThemes.apiSpecific.apiGetStatusFlags.out.dwFlags = flags;
				break;
			}

			case API_THEMES_GETCURRENTCHANGENUMBER:
				reqBuf.msg.apiThemes.apiSpecific.apiGetCurrentChangeNumber.out.iChangeNumber =
					pfnGetCurrentChangeNumber(g_ThemeSession);
				break;

			case API_THEMES_GETNEWCHANGENUMBER:
				reqBuf.msg.apiThemes.apiSpecific.apiGetNewChangeNumber.out.iChangeNumber =
					pfnGetNewChangeNumber(g_ThemeSession);
				break;

			case API_THEMES_SETGLOBALTHEME: {
				HANDLE hIn = reqBuf.msg.apiThemes.apiSpecific.apiSetGlobalTheme.in.hSection;
				HANDLE hLocal = NULL;
				HRESULT hr = S_OK;
				if (hIn != NULL) {
					if (!hClientProc || !DuplicateHandle(hClientProc, hIn, GetCurrentProcess(), &hLocal, FILE_MAP_ALL_ACCESS, FALSE, 0)) {
						hr = HRESULT_FROM_WIN32(GetLastError());
					}
				}
				if (SUCCEEDED(hr)) {
					hr = pfnSetGlobalTheme(g_ThemeSession, hLocal);
					if (hLocal) CloseHandle(hLocal);
				}
				reqBuf.msg.apiThemes.apiSpecific.apiSetGlobalTheme.out.hr = hr;
				WlLog("[themesrv] SetGlobalTheme hr=0x%08lx\n", (ULONG)hr);
				break;
			}

			case API_THEMES_MARKSECTION: {
				HANDLE hIn = reqBuf.msg.apiThemes.apiSpecific.apiMarkSection.in.hSection;
				DWORD dwAdd = reqBuf.msg.apiThemes.apiSpecific.apiMarkSection.in.dwAdd;
				DWORD dwRem = reqBuf.msg.apiThemes.apiSpecific.apiMarkSection.in.dwRemove;
				HANDLE hLocal = NULL;
				if (hIn && hClientProc && DuplicateHandle(hClientProc, hIn, GetCurrentProcess(), &hLocal, FILE_MAP_ALL_ACCESS, FALSE, 0)) {
					pfnMarkSection(hLocal, dwAdd, dwRem);
					CloseHandle(hLocal);
				}
				break;
			}

			case API_THEMES_GETGLOBALTHEME: {
				HANDLE hLocal = NULL;
				HANDLE hClientSec = NULL;
				HRESULT hr = pfnGetGlobalTheme(g_ThemeSession, &hLocal);
				if (SUCCEEDED(hr) && hLocal != NULL) {
					if (!hClientProc || !DuplicateHandle(GetCurrentProcess(), hLocal, hClientProc, &hClientSec, FILE_MAP_READ, FALSE, 0)) {
						hr = HRESULT_FROM_WIN32(GetLastError());
					}
					CloseHandle(hLocal);
				}
				reqBuf.msg.apiThemes.apiSpecific.apiGetGlobalTheme.out.hSection = hClientSec;
				reqBuf.msg.apiThemes.apiSpecific.apiGetGlobalTheme.out.hr = hr;
				break;
			}

			case API_THEMES_CHECKTHEMESIGNATURE:
				reqBuf.msg.apiThemes.apiSpecific.apiCheckThemeSignature.out.hr = S_OK;
				break;

			case API_THEMES_LOADTHEME: {
				WCHAR szName[MAX_PATH];
				WCHAR szColor[MAX_PATH];
				WCHAR szSize[MAX_PATH];
				HANDLE hIn = reqBuf.msg.apiThemes.apiSpecific.apiLoadTheme.in.hSection;
				HANDLE hLocalIn = NULL;
				HANDLE hLocalOut = NULL;
				HANDLE hClientOut = NULL;
				HRESULT hr = E_INVALIDARG;

				if (hClientProc &&
					ReadClientWStr(hClientProc, reqBuf.msg.apiThemes.apiSpecific.apiLoadTheme.in.pszName,
						reqBuf.msg.apiThemes.apiSpecific.apiLoadTheme.in.cchName, szName, MAX_PATH) &&
					ReadClientWStr(hClientProc, reqBuf.msg.apiThemes.apiSpecific.apiLoadTheme.in.pszColor,
						reqBuf.msg.apiThemes.apiSpecific.apiLoadTheme.in.cchColor, szColor, MAX_PATH) &&
					ReadClientWStr(hClientProc, reqBuf.msg.apiThemes.apiSpecific.apiLoadTheme.in.pszSize,
						reqBuf.msg.apiThemes.apiSpecific.apiLoadTheme.in.cchSize, szSize, MAX_PATH)) {
					if (DuplicateHandle(hClientProc, hIn, GetCurrentProcess(), &hLocalIn, FILE_MAP_ALL_ACCESS, FALSE, 0)) {
						hr = pfnLoadTheme(g_ThemeSession, hLocalIn, &hLocalOut, szName, szColor, szSize);
						if (SUCCEEDED(hr) && hLocalOut) {
							if (!DuplicateHandle(GetCurrentProcess(), hLocalOut, hClientProc, &hClientOut, FILE_MAP_READ, FALSE, 0)) {
								hr = HRESULT_FROM_WIN32(GetLastError());
							}
							CloseHandle(hLocalOut);
						}
						CloseHandle(hLocalIn);
					} else {
						hr = HRESULT_FROM_WIN32(GetLastError());
					}
				}
				reqBuf.msg.apiThemes.apiSpecific.apiLoadTheme.out.hr = hr;
				reqBuf.msg.apiThemes.apiSpecific.apiLoadTheme.out.hSection = hClientOut;
				WlLog("[themesrv] LoadTheme hr=0x%08lx sec=%p\n", (ULONG)hr, hClientOut);
				break;
			}

			case API_THEMES_PING:
				apiSt = STATUS_SUCCESS;
				break;

			default:
				apiSt = STATUS_NOT_IMPLEMENTED;
				break;
			}

			reqBuf.msg.apiThemes.apiGeneric.status = apiSt;
			reqBuf.msg.portMessage.u1.s1.DataLength = sizeof(API_THEMES);
			reqBuf.msg.portMessage.u1.s1.TotalLength = (CSHORT)sizeof(THEMESAPI_PORT_MESSAGE);
			replyBuf.msg = reqBuf.msg;
			hasReply = TRUE;
		}
	}
}

static VOID
SetRegStrW(
	HKEY hKey,
	LPCWSTR name,
	LPCWSTR val
	)
{
	RegSetValueExW(hKey, name, 0, REG_SZ, (const BYTE *)val, (DWORD)((lstrlenW(val) + 1) * sizeof(WCHAR)));
}

VOID
StartThemeServerAndApplyLuna(
	VOID
	)
{
	HANDLE hThread;
	HKEY hKey = NULL;
	HTHEMEFILE hThemeFile = NULL;
	HRESULT hr;
	static const WCHAR szLunaPath[] = L"C:\\WINDOWS\\Resources\\Themes\\Luna\\luna.msstyles";
	static const WCHAR szBlissPath[] = L"C:\\WINDOWS\\Web\\Wallpaper\\Bliss.bmp";

	if (GetFileAttributesW(szLunaPath) == INVALID_FILE_ATTRIBUTES) {
		WlLog("[themesrv] luna.msstyles not present; skipping Luna\n");
		return;
	}
	if (!LoadUxThemeServerExports()) {
		WlLog("[themesrv] LoadLibraryW(uxtheme.dll) or exports failed err=%lu\n", GetLastError());
		return;
	}

	g_ThemeReadyEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
	hThread = CreateThread(NULL, 0, ThemeApiPortThread, NULL, 0, NULL);
	if (!hThread) {
		WlLog("[themesrv] CreateThread failed err=%lu\n", GetLastError());
		return;
	}
	CloseHandle(hThread);

	if (g_ThemeReadyEvent) {
		WaitForSingleObject(g_ThemeReadyEvent, 5000);
	}

	/* Populate HKCU ThemeManager values for Luna Blue (NormalColor / NormalSize) */
	if (RegCreateKeyExW(HKEY_CURRENT_USER,
			L"Software\\Microsoft\\Windows\\CurrentVersion\\ThemeManager",
			0, NULL, 0, KEY_ALL_ACCESS, NULL, &hKey, NULL) == ERROR_SUCCESS) {
		SetRegStrW(hKey, L"ThemeActive", L"1");
		SetRegStrW(hKey, L"DllName", szLunaPath);
		SetRegStrW(hKey, L"ColorName", L"NormalColor");
		SetRegStrW(hKey, L"SizeName", L"NormalSize");
		SetRegStrW(hKey, L"LoadedBefore", L"1");
		RegCloseKey(hKey);
	}

	hr = pfnOpenThemeFile(szLunaPath, L"NormalColor", L"NormalSize", &hThemeFile, FALSE);
	WlLog("[themesrv] OpenThemeFile(Luna) hr=0x%08lx h=%p\n", (ULONG)hr, hThemeFile);
	if (SUCCEEDED(hr) && hThemeFile != NULL) {
		hr = pfnApplyTheme(hThemeFile, AT_LOAD_SYSMETRICS | AT_SYNC_LOADMETRICS, NULL);
		WlLog("[themesrv] ApplyTheme(Luna) hr=0x%08lx\n", (ULONG)hr);
		pfnCloseThemeFile(hThemeFile);
	}

	if (GetFileAttributesW(szBlissPath) != INVALID_FILE_ATTRIBUTES) {
		if (RegCreateKeyExW(HKEY_CURRENT_USER,
				L"Control Panel\\Desktop",
				0, NULL, 0, KEY_ALL_ACCESS, NULL, &hKey, NULL) == ERROR_SUCCESS) {
			SetRegStrW(hKey, L"Wallpaper", szBlissPath);
			SetRegStrW(hKey, L"WallpaperStyle", L"2");
			SetRegStrW(hKey, L"TileWallpaper", L"0");
			RegCloseKey(hKey);
		}
		SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, (PVOID)szBlissPath, SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
		WlLog("[themesrv] Bliss wallpaper set\n");
	}
}
