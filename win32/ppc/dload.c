#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>

/*
 * Minimal delay-load failure hook exported PRIVATE by kernel32.dll.
 * Returning NULL tells callers no fallback stub exists.
 */

FARPROC
WINAPI
DelayLoadFailureHook(
	IN LPCSTR pszDllName,
	IN LPCSTR pszProcName
	)
{
	UNREFERENCED_PARAMETER(pszDllName);
	UNREFERENCED_PARAMETER(pszProcName);
	return NULL;
}
