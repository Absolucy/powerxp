/* Out-of-line C++ helpers and unified Fusion heap array new/delete for sxs.dll */
#define _WIN32_WINNT 0x0501
#include <windows.h>

extern "C" HANDLE g_hHeap;

BOOL FusionpIsDriveLetter(WCHAR ch)
{
	return ((ch >= L'a' && ch <= L'z') || (ch >= L'A' && ch <= L'Z')) ? TRUE : FALSE;
}

void * __cdecl operator new[](size_t cb)
{
	HANDLE h = g_hHeap ? g_hHeap : GetProcessHeap();
	return HeapAlloc(h, 0, cb);
}

void __cdecl operator delete[](void *pv)
{
	if (pv != NULL) {
		HANDLE h = g_hHeap ? g_hHeap : GetProcessHeap();
		HeapFree(h, 0, pv);
	}
}
