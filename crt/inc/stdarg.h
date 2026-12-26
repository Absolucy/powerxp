/***
*stdarg.h - Clang-safe variable argument macros for PowerPC Windows NT CRT build
*
* Overrides nt5src/base/crts/crtw32/h/stdarg.h, whose hand-rolled _M_PPC
* va_start breaks under Clang because Clang spills varargs to the caller's
* home area while &v points to a callee local copy.
****/

#ifndef _INC_STDARG
#define _INC_STDARG

#if !defined(_WIN32)
#error ERROR: Only Win32 target supported!
#endif

#ifdef _MSC_VER
#pragma pack(push, 8)
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_CRTBLD) && !defined(_INTERNAL_IFSTRIP_)
#include <cruntime.h>
#endif

#if !defined(_W64)
#define _W64
#endif

#ifndef _UINTPTR_T_DEFINED
#ifdef _WIN64
typedef unsigned __int64 uintptr_t;
#else
typedef _W64 unsigned int uintptr_t;
#endif
#define _UINTPTR_T_DEFINED
#endif

#ifndef _VA_LIST_DEFINED
typedef char *va_list;
#define _VA_LIST_DEFINED
#endif

#ifdef __cplusplus
#define _ADDRESSOF(v)   (&reinterpret_cast<const char &>(v))
#else
#define _ADDRESSOF(v)   (&(v))
#endif

#define _INTSIZEOF(n)   ((sizeof(n) + sizeof(int) - 1) & ~(sizeof(int) - 1))
#define _ALIGNIT(ap, t) ((((int)(ap)) + (sizeof(t) < 8 ? 3 : 7)) & (sizeof(t) < 8 ? ~3 : ~7))

#if defined(__clang__)
#define va_start(ap, v) __builtin_va_start(ap, v)
#define va_arg(ap, t)   __builtin_va_arg(ap, t)
#define va_end(ap)      __builtin_va_end(ap)
#else
#define va_start(ap, v) (ap = (va_list)_ADDRESSOF(v) + _INTSIZEOF(v))
#define va_arg(ap, t)   (*(t *)((ap = (char *)(_ALIGNIT(ap, t) + _INTSIZEOF(t))) - _INTSIZEOF(t)))
#define va_end(ap)      (ap = (va_list)0)
#endif

#ifdef __cplusplus
}
#endif

#ifdef _MSC_VER
#pragma pack(pop)
#endif

#endif /* _INC_STDARG */
