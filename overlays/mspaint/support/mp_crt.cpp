#include <windows.h>
#include <stdlib.h>

extern int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int);

typedef void (__cdecl *_PVFV)(void);
void * __cdecl operator new(size_t sz) { return malloc(sz ? sz : 1); }
void __cdecl operator delete(void *p) { free(p); }
void * __cdecl operator new[](size_t sz) { return malloc(sz ? sz : 1); }
void __cdecl operator delete[](void *p) { free(p); }

extern "C" {
extern const GUID GUID_NULL = { 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } };
#pragma section(".CRT$XCA", read)
#pragma section(".CRT$XCZ", read)
__declspec(allocate(".CRT$XCA")) _PVFV __xc_a[1] = { 0 };
__declspec(allocate(".CRT$XCZ")) _PVFV __xc_z[1] = { 0 };
extern _PVFV *__onexitbegin;
extern _PVFV *__onexitend;
void __cdecl _initterm(_PVFV *, _PVFV *);
typedef struct { int newmode; } _startupinfo;
int __cdecl __wgetmainargs(int *, wchar_t ***, wchar_t ***, int, _startupinfo *);
void __cdecl __set_app_type(int);

HWND HtmlHelpW(HWND hwndCaller, LPCWSTR pszFile, UINT uCommand, DWORD_PTR dwData)
{
	(void)hwndCaller; (void)pszFile; (void)uCommand; (void)dwData;
	return NULL;
}

void __cdecl wWinMainCRTStartup(void)
{
	int argc = 0;
	wchar_t **argv = NULL;
	wchar_t **envp = NULL;
	_startupinfo st = { 0 };
	__set_app_type(2);
	__onexitbegin = __onexitend = (_PVFV *)(-1);
	__wgetmainargs(&argc, &argv, &envp, 0, &st);
	_initterm(__xc_a, __xc_z);
	STARTUPINFOW si;
	LPWSTR cmd = GetCommandLineW();
	int show = SW_SHOWDEFAULT;
	si.cb = sizeof(si);
	GetStartupInfoW(&si);
	if (si.dwFlags & STARTF_USESHOWWINDOW)
		show = si.wShowWindow;
	if (*cmd == L'"') {
		cmd++;
		while (*cmd && *cmd != L'"') cmd++;
		if (*cmd == L'"') cmd++;
	} else {
		while (*cmd && *cmd != L' ' && *cmd != L'\t') cmd++;
	}
	while (*cmd == L' ' || *cmd == L'\t') cmd++;
	int rc = wWinMain(GetModuleHandleW(NULL), NULL, cmd, show);
	ExitProcess((UINT)rc);
}
}
