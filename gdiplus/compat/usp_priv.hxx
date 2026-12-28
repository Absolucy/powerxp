#pragma once
// Compat definitions replacing stripped engine/text/uniscribe/usp_priv.hxx.

typedef UINT32 DWCHAR;

#ifndef HISURROGATE
#define HISURROGATE(ch) (((ch) >= 0xD800) && ((ch) <= 0xDBFF))
#endif
#ifndef LOSURROGATE
#define LOSURROGATE(ch) (((ch) >= 0xDC00) && ((ch) <= 0xDFFF))
#endif

#ifndef PINVALID
#define PINVALID ((void *)(INT_PTR)(-1))
#endif

#ifndef WCH_IGNORABLE
#define WCH_IGNORABLE ((WCHAR)0xFFFF)
#endif

#ifndef U_ZWJ
#define U_ZWJ ((WCHAR)0x200D)
#endif

#ifndef CHAR_CLASS_MAX
#define CHAR_CLASS_MAX (CHAR_CLASS_UNICODE_MAX + 4)
#endif

inline CHAR_CLASS CharClassFromCh(WCHAR ch)
{
	const CHAR_CLASS *page = pccUnicodeClass[(unsigned int)ch >> 8];
	if ((ULONG_PTR)page < CHAR_CLASS_UNICODE_MAX)
		return (CHAR_CLASS)(ULONG_PTR)page;
	return page[(unsigned int)ch & 0xFF];
}

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

#ifndef assert
#define assert ASSERT
#endif

inline HRESULT ThaiBreak(
	const WCHAR *string,
	INT length,
	const SCRIPT_ANALYSIS *analysis,
	SCRIPT_LOGATTR *breaks)
{
	(void)string;
	(void)analysis;
	if (breaks && length > 0)
		GpMemset(breaks, 0, sizeof(SCRIPT_LOGATTR) * length);
	return S_OK;
}

inline HRESULT WINAPI SimpleBreak(
	const WCHAR *string,
	INT length,
	const SCRIPT_ANALYSIS *analysis,
	SCRIPT_LOGATTR *breaks)
{
	(void)string;
	(void)analysis;
	if (breaks && length > 0)
		GpMemset(breaks, 0, sizeof(SCRIPT_LOGATTR) * length);
	return S_OK;
}

extern const WCHAR languageDigits[64][10];
