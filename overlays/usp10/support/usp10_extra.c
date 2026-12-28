#include <windows.h>

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
	(void)reserved;
	if (reason == DLL_PROCESS_ATTACH)
		DisableThreadLibraryCalls(hinst);
	return TRUE;
}

HRESULT WINAPI ScriptPositionSingleGlyph(
	HDC hdc, void *psc, void *psa, unsigned long tagScript, unsigned long tagLangSys,
	unsigned long tagFeature, unsigned long lParameter, unsigned short wGlyphId,
	int iAdvance, int goOffsetX, int goOffsetY, int *piOutAdvance, int *pOutGoOffset)
{
	(void)hdc; (void)psc; (void)psa; (void)tagScript; (void)tagLangSys;
	(void)tagFeature; (void)lParameter; (void)wGlyphId; (void)iAdvance;
	(void)goOffsetX; (void)goOffsetY; (void)piOutAdvance; (void)pOutGoOffset;
	return E_NOTIMPL;
}

HRESULT WINAPI ScriptSubstituteSingleGlyph(
	HDC hdc, void *psc, void *psa, unsigned long tagScript, unsigned long tagLangSys,
	unsigned long tagFeature, unsigned long lParameter, unsigned short wGlyphId,
	unsigned short *pwOutGlyphId)
{
	(void)hdc; (void)psc; (void)psa; (void)tagScript; (void)tagLangSys;
	(void)tagFeature; (void)lParameter; (void)wGlyphId;
	if (pwOutGlyphId)
		*pwOutGlyphId = wGlyphId;
	return E_NOTIMPL;
}

HRESULT WINAPI UspAllocCache(int size, void **ptr)
{
	if (!ptr)
		return E_INVALIDARG;
	*ptr = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, (SIZE_T)(size > 0 ? size : 1));
	return *ptr ? S_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI UspAllocTemp(int size, void **ptr)
{
	return UspAllocCache(size, ptr);
}

HRESULT WINAPI UspFreeMem(void *ptr)
{
	if (ptr)
		HeapFree(GetProcessHeap(), 0, ptr);
	return S_OK;
}
