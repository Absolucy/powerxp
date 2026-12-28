#pragma once
#include <stdint.h>
#include <ctype.h>
#include <string.h>
#include <strings.h>
typedef void VOID;
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short USHORT, WORD, WCHAR;
typedef unsigned int UINT, DWORD;
typedef long LONG;
typedef unsigned long ULONG;
typedef char *LPSTR, *PSTR;
typedef const char *LPCSTR;
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif
#define LOBYTE(w) ((BYTE)((w) & 0xff))
#define max(a, b) (((a) > (b)) ? (a) : (b))
#define _stricmp strcasecmp
#define _strcmpi strcasecmp
#define _strnicmp strncasecmp
#define _strdup strdup
#define LCMAP_UPPERCASE 0x00000200
static inline int LCMapStringW(DWORD locale, DWORD flags, const WCHAR *src, int cchSrc, WCHAR *dst, int cchDst) {
	(void)locale; (void)flags;
	if (cchSrc <= 0 || cchDst <= 0) return 0;
	for (int i = 0; i < cchSrc && i < cchDst; i++) {
		WCHAR c = src[i];
		dst[i] = (c < 128) ? (WCHAR)toupper((int)c) : c;
	}
	return cchSrc < cchDst ? cchSrc : cchDst;
}
static inline char *_strupr(char *s) {
	for (char *p = s; *p; p++) *p = (char)toupper((unsigned char)*p);
	return s;
}
static inline char *_strlwr(char *s) {
	for (char *p = s; *p; p++) *p = (char)tolower((unsigned char)*p);
	return s;
}
