#pragma once
#include <wchar.h>
#include <wctype.h>
#define strlenW wcslen
#define strcpyW wcscpy
#define strcatW wcscat
#define strcmpW wcscmp
#define strncmpW wcsncmp
#define strcmpiW _wcsicmp
#define strncmpiW _wcsnicmp
#define strchrW wcschr
#define strrchrW wcsrchr
#define strstrW wcsstr
#define strncpyW wcsncpy
#define sprintfW swprintf
#define vsprintfW vswprintf
#define atoiW _wtoi
#define isspaceW iswspace
#define isdigitW iswdigit
#define isalnumW iswalnum
#define isalphaW iswalpha
#define tolowerW towlower
#define toupperW towupper
static inline WCHAR *strlwrW(WCHAR *s) { return _wcslwr(s); }
