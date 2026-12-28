#include <windows.h>

HRESULT WINAPI DllCanUnloadNow(void)
{
	return S_FALSE;
}

HRESULT WINAPI DllRegisterServer(void)
{
	return S_OK;
}

HRESULT WINAPI DllUnregisterServer(void)
{
	return S_OK;
}

/* Vista CompareStringEx fallback onto XP CompareStringW for invariant/system/user locales. */
int WINAPI CompareStringEx(LPCWSTR locale, DWORD flags, LPCWSTR s1, int c1, LPCWSTR s2, int c2,
	void *ver, void *res, LPARAM lparam)
{
	LCID lcid = LOCALE_USER_DEFAULT;
	(void)ver; (void)res; (void)lparam;
	if (!locale || !*locale)
		lcid = LOCALE_INVARIANT;
	return CompareStringW(lcid, flags & ~0x00000008u, s1, c1, s2, c2);
}

/* Vista FindStringOrdinal implementation for XP (used by InStr, InStrRev, Replace, RegExp). */
static int vbs_match_at(const WCHAR *a, const WCHAR *b, int len, BOOL ignore_case)
{
	if (!ignore_case)
		return memcmp(a, b, (size_t)len * sizeof(WCHAR)) == 0;
	return CompareStringW(LOCALE_INVARIANT, NORM_IGNORECASE, a, len, b, len) == CSTR_EQUAL;
}

int WINAPI FindStringOrdinal(DWORD flags, LPCWSTR src, int src_len, LPCWSTR val, int val_len, BOOL ignore_case)
{
	int i;
	if (!src || !val) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return -1;
	}
	if (src_len < 0) src_len = lstrlenW(src);
	if (val_len < 0) val_len = lstrlenW(val);
	if (val_len == 0) {
		if (flags & (FIND_ENDSWITH | FIND_FROMEND))
			return src_len;
		return 0;
	}
	if (val_len > src_len) {
		SetLastError(0);
		return -1;
	}
	if (flags & FIND_STARTSWITH)
		return vbs_match_at(src, val, val_len, ignore_case) ? 0 : -1;
	if (flags & FIND_ENDSWITH)
		return vbs_match_at(src + src_len - val_len, val, val_len, ignore_case) ? (src_len - val_len) : -1;
	if (flags & FIND_FROMEND) {
		for (i = src_len - val_len; i >= 0; i--) {
			if (vbs_match_at(src + i, val, val_len, ignore_case))
				return i;
		}
		SetLastError(0);
		return -1;
	}
	for (i = 0; i <= src_len - val_len; i++) {
		if (vbs_match_at(src + i, val, val_len, ignore_case))
			return i;
	}
	SetLastError(0);
	return -1;
}

wchar_t *wmemset(wchar_t *s, wchar_t c, size_t n)
{
	size_t i;
	for (i = 0; i < n; i++)
		s[i] = c;
	return s;
}
