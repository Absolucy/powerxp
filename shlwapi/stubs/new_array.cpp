#include <stddef.h>

void * __cdecl operator new(size_t cb);
void __cdecl operator delete(void *p);

/* Forward array new[]/delete[] to this DLL's custom scalar operator new/delete
 * so Clang's ??_U/??_V calls never mix msvcrt's heap with this DLL's private heap. */
void * __cdecl operator new[](size_t cb) { return ::operator new(cb); }
void __cdecl operator delete[](void *p) { ::operator delete(p); }
