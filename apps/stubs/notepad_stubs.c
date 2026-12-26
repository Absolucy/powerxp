/*
 * Minimal fallback stubs for optional shell32 / htmlhelp / winspool calls in XP notepad.exe
 * until shell32.dll and winspool.drv are built.
 */

#include <windows.h>
#include <winspool.h>

INT
WINAPI
ShellAboutW(
	HWND hWnd,
	LPCWSTR szApp,
	LPCWSTR szOtherStuff,
	HICON hIcon
	)
{
	WCHAR msg[256];
	(void)hIcon;
	wsprintfW(
		msg,
		L"%s\n%s\nWindows XP SP1 (Build 2600) PowerPC",
		szApp ? szApp : L"Notepad",
		szOtherStuff ? szOtherStuff : L""
	);
	MessageBoxW(hWnd, msg, szApp ? szApp : L"About Notepad", MB_OK | MB_ICONINFORMATION);
	return 1;
}

VOID WINAPI DragAcceptFiles(HWND hWnd, BOOL fAccept) { (void)hWnd; (void)fAccept; }

UINT WINAPI DragQueryFileW(HDROP hDrop, UINT iFile, LPWSTR lpszFile, UINT cch)
{
	(void)hDrop; (void)iFile; (void)lpszFile; (void)cch;
	return 0;
}

VOID WINAPI DragFinish(HDROP hDrop) { (void)hDrop; }

HWND
WINAPI
HtmlHelpW(
	HWND hwndCaller,
	LPCWSTR pszFile,
	UINT uCommand,
	DWORD_PTR dwData
	)
{
	(void)hwndCaller; (void)pszFile; (void)uCommand; (void)dwData;
	return NULL;
}

HWND
WINAPI
HtmlHelpA(
	HWND hwndCaller,
	LPCSTR pszFile,
	UINT uCommand,
	DWORD_PTR dwData
	)
{
	(void)hwndCaller; (void)pszFile; (void)uCommand; (void)dwData;
	return NULL;
}

BOOL WINAPI OpenPrinterW(LPWSTR pName, LPHANDLE phPrinter, LPPRINTER_DEFAULTSW pDef)
{
	(void)pName; (void)pDef;
	if (phPrinter) *phPrinter = NULL;
	SetLastError(ERROR_INVALID_PRINTER_NAME);
	return FALSE;
}

BOOL WINAPI ClosePrinter(HANDLE hPrinter) { (void)hPrinter; return TRUE; }

LONG WINAPI DocumentPropertiesW(HWND hWnd, HANDLE hPrinter, LPWSTR pDevName, PDEVMODEW pOut, PDEVMODEW pIn, DWORD fMode)
{
	(void)hWnd; (void)hPrinter; (void)pDevName; (void)pOut; (void)pIn; (void)fMode;
	return -1;
}

BOOL WINAPI GetPrinterDriverW(HANDLE hPrinter, LPWSTR pEnv, DWORD Level, LPBYTE pBuf, DWORD cbBuf, LPDWORD pcbNeeded)
{
	(void)hPrinter; (void)pEnv; (void)Level; (void)pBuf; (void)cbBuf;
	if (pcbNeeded) *pcbNeeded = 0;
	return FALSE;
}
