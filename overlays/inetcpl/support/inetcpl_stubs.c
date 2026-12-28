#include <windows.h>

/* advpack.dll is delay-loaded in inetcpl only for DllInstall (RegInstall). */
HRESULT WINAPI RegInstall(HMODULE hm, LPCSTR pszSection, const void *pstTable) {
	(void)hm;
	(void)pszSection;
	(void)pstTable;
	return E_NOTIMPL;
}
