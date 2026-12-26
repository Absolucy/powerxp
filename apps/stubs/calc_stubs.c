/*
 * Minimal shell32 / htmlhelp shims for XP calc.exe until shell32.dll is ported.
 */

#include <windows.h>

int WINAPI
ShellAboutW(
	HWND hWnd,
	LPCWSTR szApp,
	LPCWSTR szOtherStuff,
	HICON hIcon
)
{
	WCHAR body[256];
	(void)hIcon;
	wsprintfW(
		body,
		L"%s\nWindows XP SP1 PowerPC (Build 2600.1106)%s%s",
		szApp ? szApp : L"Calculator",
		szOtherStuff ? L"\n" : L"",
		szOtherStuff ? szOtherStuff : L""
	);
	MessageBoxW(hWnd, body, szApp ? szApp : L"About", MB_OK | MB_ICONINFORMATION);
	return 1;
}

HWND WINAPI
HtmlHelpW(
	HWND hwndCaller,
	LPCWSTR pszFile,
	UINT uCommand,
	DWORD_PTR dwData
)
{
	(void)hwndCaller;
	(void)pszFile;
	(void)uCommand;
	(void)dwData;
	return NULL;
}
