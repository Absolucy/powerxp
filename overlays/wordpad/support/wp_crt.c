#include <windows.h>
#include <stdlib.h>

extern int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int);
extern int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int);

void __cdecl WinMainCRTStartup(void)
{
	STARTUPINFOA si;
	LPSTR cmd = GetCommandLineA();
	int show = SW_SHOWDEFAULT;
	si.cb = sizeof(si);
	GetStartupInfoA(&si);
	if (si.dwFlags & STARTF_USESHOWWINDOW)
		show = si.wShowWindow;
	if (*cmd == '"') {
		cmd++;
		while (*cmd && *cmd != '"') cmd++;
		if (*cmd == '"') cmd++;
	} else {
		while (*cmd && *cmd != ' ' && *cmd != '\t') cmd++;
	}
	while (*cmd == ' ' || *cmd == '\t') cmd++;
	ExitProcess((UINT)WinMain(GetModuleHandleA(NULL), NULL, cmd, show));
}
