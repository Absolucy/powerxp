/* Zero-initializing array new/delete matching crtfree.cpp for comctl32 v6 */
#include <windows.h>

void * __cdecl operator new[](size_t cb)
{
	return LocalAlloc(LPTR, cb);
}

void __cdecl operator delete[](void *pv)
{
	if (pv) {
		LocalFree((HLOCAL)pv);
	}
}
