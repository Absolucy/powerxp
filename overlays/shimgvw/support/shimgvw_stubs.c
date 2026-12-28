/* Optional delay-loaded / printing / htmlhelp stubs for shimgvw.dll */
typedef unsigned long DWORD;
typedef int BOOL;
typedef void *HANDLE;
typedef void *HWND;
typedef const unsigned short *LPCWSTR;
typedef unsigned short *LPWSTR;

HWND HtmlHelpW(HWND hwndCaller, LPCWSTR pszFile, unsigned int uCommand, unsigned long dwData)
{
	(void)hwndCaller; (void)pszFile; (void)uCommand; (void)dwData;
	return (HWND)0;
}

BOOL OpenPrinterW(LPWSTR pPrinterName, HANDLE *phPrinter, void *pDefault)
{
	(void)pPrinterName; (void)pDefault;
	if (phPrinter) *phPrinter = (HANDLE)0;
	return 0;
}

BOOL ClosePrinter(HANDLE hPrinter)
{
	(void)hPrinter;
	return 1;
}

long DocumentPropertiesW(HWND hWnd, HANDLE hPrinter, LPWSTR pDeviceName, void *pDevModeOutput, void *pDevModeInput, DWORD fMode)
{
	(void)hWnd; (void)hPrinter; (void)pDeviceName; (void)pDevModeOutput; (void)pDevModeInput; (void)fMode;
	return -1;
}

BOOL EnumPrintersW(DWORD Flags, LPWSTR Name, DWORD Level, void *pPrinterEnum, DWORD cbBuf, DWORD *pcbNeeded, DWORD *pcReturned)
{
	(void)Flags; (void)Name; (void)Level; (void)pPrinterEnum; (void)cbBuf;
	if (pcbNeeded) *pcbNeeded = 0;
	if (pcReturned) *pcReturned = 0;
	return 0;
}
