/* Console startup for XP's Unicode sc.exe. */
#include <windows.h>
#include <stdlib.h>

typedef struct { int newmode; } _startupinfo;

int __cdecl wmain(DWORD argc, LPWSTR *argv);
int __cdecl __wgetmainargs(int *, LPWSTR **, LPWSTR **, int, _startupinfo *);
void __cdecl __set_app_type(int);

void __cdecl wmainCRTStartup(void)
{
	int argc;
	_startupinfo info = { 0 };
	LPWSTR *argv, *envp;

	__set_app_type(1);
	if (__wgetmainargs(&argc, &argv, &envp, 0, &info) < 0)
		exit(EXIT_FAILURE);
	exit(wmain(argc, argv));
}
