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
#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef WC_ERR_INVALID_CHARS
#define WC_ERR_INVALID_CHARS 0
#endif
#ifndef SCRIPTPROP_INVOKEVERSIONING
#define SCRIPTPROP_INVOKEVERSIONING 0x00004000
#endif
#ifndef SCRIPT_E_REPORTED
#define SCRIPT_E_REPORTED ((HRESULT)0x80020101L)
#endif
#ifndef SCRIPT_E_RECORDED
#define SCRIPT_E_RECORDED ((HRESULT)0x86664004L)
#endif
#ifndef FIND_STARTSWITH
#define FIND_STARTSWITH 0x00100000
#define FIND_ENDSWITH   0x00200000
#define FIND_FROMSTART  0x00400000
#define FIND_FROMEND    0x00800000
#endif
int FindStringOrdinal(unsigned long flags, const wchar_t *src, int src_len,
	const wchar_t *val, int val_len, int ignore_case);
#ifndef wcsnicmp
#define wcsnicmp _wcsnicmp
#endif
#ifndef wcsicmp
#define wcsicmp _wcsicmp
#endif
#ifndef wcsdup
#define wcsdup _wcsdup
#endif
#ifndef strnicmp
#define strnicmp _strnicmp
#endif
#ifndef stricmp
#define stricmp _stricmp
#endif

static inline int vbscript_swprintf(wchar_t *buf, size_t n, const wchar_t *fmt, ...)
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
#define swprintf vbscript_swprintf

static inline const unsigned short *vbscript_wmemchr(const unsigned short *s, unsigned short c, size_t n)
{
	while (n--) {
		if (*s == c)
			return s;
		s++;
	}
	return NULL;
}
#ifndef wmemchr
#define wmemchr(s, c, n) ((wchar_t *)vbscript_wmemchr((const unsigned short *)(s), (unsigned short)(c), (n)))
#endif

#ifndef SORT_DIGITSASNUMBERS
#define SORT_DIGITSASNUMBERS 0x00000008
#endif
#ifndef CSTR_EQUAL
#define CSTR_LESS_THAN 1
#define CSTR_EQUAL 2
#define CSTR_GREATER_THAN 3
#endif
