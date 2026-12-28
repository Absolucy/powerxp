#pragma once
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#ifndef NAN
#define NAN __builtin_nanf("")
#endif
#ifndef INFINITY
#define INFINITY __builtin_inff()
#endif
#ifndef ARRAYSIZE
#define ARRAYSIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
/* XP WideCharToMultiByte(CP_UTF8) rejects non-zero flags with ERROR_INVALID_FLAGS */
#ifndef WC_ERR_INVALID_CHARS
#define WC_ERR_INVALID_CHARS 0
#endif
#ifndef SCRIPTPROP_INVOKEVERSIONING
#define SCRIPTPROP_INVOKEVERSIONING 0x00004000
#endif
#ifndef SCRIPT_E_REPORTED
#define SCRIPT_E_REPORTED ((HRESULT)0x80020101L)
#endif

#ifndef wcsnicmp
#define wcsnicmp _wcsnicmp
#endif
#ifndef wcsicmp
#define wcsicmp _wcsicmp
#endif
#ifndef wcsdup
#define wcsdup _wcsdup
#endif

/* XP msvcrt swprintf() takes 2 args (buf, fmt); Wine jscript uses C99 3-arg swprintf(buf, n, fmt, ...). */
static inline int jscript_swprintf(wchar_t *buf, size_t n, const wchar_t *fmt, ...)
{
	va_list ap;
	int r;
	va_start(ap, fmt);
	r = _vsnwprintf(buf, n, fmt, ap);
	va_end(ap);
	if (n && (r < 0 || (size_t)r >= n))
		buf[n - 1] = 0;
	return r;
}
#define swprintf jscript_swprintf

#ifndef RtlGenRandom
unsigned char SystemFunction036(void *buf, unsigned long len);
#define RtlGenRandom SystemFunction036
#endif

static inline const unsigned short *jscript_wmemchr(const unsigned short *s, unsigned short c, size_t n)
{
	while (n--) {
		if (*s == c)
			return s;
		s++;
	}
	return NULL;
}
#ifndef wmemchr
#define wmemchr(s, c, n) ((wchar_t *)jscript_wmemchr((const unsigned short *)(s), (unsigned short)(c), (n)))
#endif
