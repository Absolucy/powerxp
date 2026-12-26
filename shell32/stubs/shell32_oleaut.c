/*
 * Real BSTR + core VARIANT helpers for shell32.dll (used until oleaut32.dll is built).
 */

#include <windows.h>
#include <objbase.h>
#include <oleauto.h>
#include <string.h>

#define DEFINE_IMP(name) void * const __imp_##name = (void *)&name

static BSTR alloc_bstr_bytes(const void *src, UINT cb)
{
	DWORD *raw = (DWORD *)CoTaskMemAlloc(sizeof(DWORD) + cb + sizeof(WCHAR));
	if (!raw)
		return NULL;
	raw[0] = cb;
	BYTE *dst = (BYTE *)(raw + 1);
	if (src && cb)
		memcpy(dst, src, cb);
	else if (cb)
		memset(dst, 0, cb);
	dst[cb] = 0;
	dst[cb + 1] = 0;
	return (BSTR)dst;
}

BSTR WINAPI SysAllocStringLen(const OLECHAR *pch, UINT cch)
{
	return alloc_bstr_bytes(pch, cch * sizeof(WCHAR));
}

BSTR WINAPI SysAllocString(const OLECHAR *psz)
{
	if (!psz)
		return NULL;
	return SysAllocStringLen(psz, (UINT)lstrlenW(psz));
}
DEFINE_IMP(SysAllocString);

BSTR WINAPI SysAllocStringByteLen(LPCSTR psz, UINT len)
{
	return alloc_bstr_bytes(psz, len);
}

void WINAPI SysFreeString(BSTR bstr)
{
	if (!bstr)
		return;
	CoTaskMemFree(((DWORD *)bstr) - 1);
}
DEFINE_IMP(SysFreeString);

UINT WINAPI SysStringByteLen(BSTR bstr)
{
	if (!bstr)
		return 0;
	return ((const DWORD *)bstr)[-1];
}

UINT WINAPI SysStringLen(BSTR bstr)
{
	return SysStringByteLen(bstr) / sizeof(WCHAR);
}

HRESULT WINAPI VariantClear(VARIANTARG *pvarg)
{
	if (!pvarg)
		return E_INVALIDARG;
	switch (V_VT(pvarg)) {
	case VT_BSTR:
		if (V_BSTR(pvarg))
			SysFreeString(V_BSTR(pvarg));
		break;
	case VT_UNKNOWN:
	case VT_DISPATCH:
		if (V_UNKNOWN(pvarg))
			V_UNKNOWN(pvarg)->lpVtbl->Release(V_UNKNOWN(pvarg));
		break;
	default:
		break;
	}
	memset(pvarg, 0, sizeof(*pvarg));
	V_VT(pvarg) = VT_EMPTY;
	return S_OK;
}
DEFINE_IMP(VariantClear);

HRESULT WINAPI VariantCopy(VARIANTARG *pvargDest, VARIANTARG *pvargSrc)
{
	if (!pvargDest || !pvargSrc)
		return E_INVALIDARG;
	if (pvargDest == pvargSrc)
		return S_OK;
	VariantClear(pvargDest);
	*pvargDest = *pvargSrc;
	if (V_VT(pvargSrc) == VT_BSTR && V_BSTR(pvargSrc)) {
		V_BSTR(pvargDest) = SysAllocStringByteLen((LPCSTR)V_BSTR(pvargSrc), SysStringByteLen(V_BSTR(pvargSrc)));
		if (!V_BSTR(pvargDest)) {
			V_VT(pvargDest) = VT_EMPTY;
			return E_OUTOFMEMORY;
		}
	} else if ((V_VT(pvargSrc) == VT_UNKNOWN || V_VT(pvargSrc) == VT_DISPATCH) && V_UNKNOWN(pvargSrc)) {
		V_UNKNOWN(pvargSrc)->lpVtbl->AddRef(V_UNKNOWN(pvargSrc));
	}
	return S_OK;
}

HRESULT WINAPI VariantChangeType(VARIANTARG *pvargDest, VARIANTARG *pvarSrc, USHORT wFlags, VARTYPE vt)
{
	(void)wFlags;
	if (!pvargDest || !pvarSrc)
		return E_INVALIDARG;
	if (V_VT(pvarSrc) == vt)
		return VariantCopy(pvargDest, pvarSrc);
	if (vt == VT_EMPTY) {
		VariantClear(pvargDest);
		return S_OK;
	}
	if (vt == VT_I4 && (V_VT(pvarSrc) == VT_UI4 || V_VT(pvarSrc) == VT_INT || V_VT(pvarSrc) == VT_I2 || V_VT(pvarSrc) == VT_UI2 || V_VT(pvarSrc) == VT_BOOL)) {
		LONG v = (V_VT(pvarSrc) == VT_I2 || V_VT(pvarSrc) == VT_BOOL) ? (LONG)V_I2(pvarSrc) :
		         (V_VT(pvarSrc) == VT_UI2) ? (LONG)V_UI2(pvarSrc) : (LONG)V_I4(pvarSrc);
		VariantClear(pvargDest);
		V_VT(pvargDest) = VT_I4;
		V_I4(pvargDest) = v;
		return S_OK;
	}
	return DISP_E_TYPEMISMATCH;
}
DEFINE_IMP(VariantChangeType);

HRESULT WINAPI VarCmp(LPVARIANT pvarLeft, LPVARIANT pvarRight, LCID lcid, ULONG dwFlags)
{
	(void)pvarLeft; (void)pvarRight; (void)lcid; (void)dwFlags;
	return VARCMP_EQ;
}
HRESULT WINAPI VarDiv(LPVARIANT a, LPVARIANT b, LPVARIANT r) { (void)a; (void)b; (void)r; return E_NOTIMPL; }
HRESULT WINAPI VarMul(LPVARIANT a, LPVARIANT b, LPVARIANT r) { (void)a; (void)b; (void)r; return E_NOTIMPL; }
HRESULT WINAPI VarNeg(LPVARIANT a, LPVARIANT r) { (void)a; (void)r; return E_NOTIMPL; }
HRESULT WINAPI VarPow(LPVARIANT a, LPVARIANT b, LPVARIANT r) { (void)a; (void)b; (void)r; return E_NOTIMPL; }
HRESULT WINAPI VarRound(LPVARIANT a, int d, LPVARIANT r) { (void)a; (void)d; (void)r; return E_NOTIMPL; }

INT WINAPI DosDateTimeToVariantTime(USHORT wDOSDate, USHORT wDOSTime, DOUBLE *pvtime)
{
	(void)wDOSDate; (void)wDOSTime;
	if (pvtime) *pvtime = 0.0;
	return 0;
}
DEFINE_IMP(DosDateTimeToVariantTime);

INT WINAPI VariantTimeToDosDateTime(DOUBLE vtime, USHORT *pwDOSDate, USHORT *pwDOSTime)
{
	(void)vtime;
	if (pwDOSDate) *pwDOSDate = 0;
	if (pwDOSTime) *pwDOSTime = 0;
	return 0;
}
DEFINE_IMP(VariantTimeToDosDateTime);

INT WINAPI SystemTimeToVariantTime(LPSYSTEMTIME lpSystemTime, DOUBLE *pvtime)
{
	(void)lpSystemTime;
	if (pvtime) *pvtime = 0.0;
	return 0;
}
DEFINE_IMP(SystemTimeToVariantTime);

INT WINAPI VariantTimeToSystemTime(DOUBLE vtime, LPSYSTEMTIME lpSystemTime)
{
	(void)vtime;
	if (lpSystemTime) memset(lpSystemTime, 0, sizeof(*lpSystemTime));
	return 0;
}
DEFINE_IMP(VariantTimeToSystemTime);

SAFEARRAY * WINAPI SafeArrayCreateVector(VARTYPE vt, LONG lLbound, ULONG cElements)
{
	(void)vt; (void)lLbound; (void)cElements;
	return NULL;
}
DEFINE_IMP(SafeArrayCreateVector);

HRESULT WINAPI SafeArrayAccessData(SAFEARRAY *psa, void **ppvData) { (void)psa; if (ppvData) *ppvData = NULL; return E_NOTIMPL; }
HRESULT WINAPI SafeArrayUnaccessData(SAFEARRAY *psa) { (void)psa; return E_NOTIMPL; }
UINT WINAPI SafeArrayGetDim(SAFEARRAY *psa) { (void)psa; return 0; }
HRESULT WINAPI SafeArrayGetLBound(SAFEARRAY *psa, UINT nDim, LONG *plLbound) { (void)psa; (void)nDim; if (plLbound) *plLbound = 0; return E_NOTIMPL; }
HRESULT WINAPI SafeArrayGetUBound(SAFEARRAY *psa, UINT nDim, LONG *plUbound) { (void)psa; (void)nDim; if (plUbound) *plUbound = 0; return E_NOTIMPL; }

HRESULT WINAPI LoadTypeLib(const OLECHAR *szFile, ITypeLib **pptlib) { (void)szFile; if (pptlib) *pptlib = NULL; return TYPE_E_CANTLOADLIBRARY; }
DEFINE_IMP(LoadTypeLib);
HRESULT WINAPI LoadRegTypeLib(REFGUID rguid, WORD wVerMajor, WORD wVerMinor, LCID lcid, ITypeLib **pptlib)
{
	(void)rguid; (void)wVerMajor; (void)wVerMinor; (void)lcid;
	if (pptlib) *pptlib = NULL;
	return TYPE_E_LIBNOTREGISTERED;
}
DEFINE_IMP(LoadRegTypeLib);
HRESULT WINAPI RegisterTypeLib(ITypeLib *ptlib, OLECHAR *szFullPath, OLECHAR *szHelpDir) { (void)ptlib; (void)szFullPath; (void)szHelpDir; return E_NOTIMPL; }
HRESULT WINAPI SetErrorInfo(ULONG dwReserved, IErrorInfo *perrinfo) { (void)dwReserved; (void)perrinfo; return S_OK; }
DEFINE_IMP(SetErrorInfo);
HRESULT WINAPI OleCreatePropertyFrame(HWND hwndOwner, UINT x, UINT y, LPCOLESTR lpszCaption, ULONG cObjects, LPUNKNOWN *ppUnk, ULONG cPages, LPCLSID pPageClsID, LCID lcid, DWORD dwReserved, LPVOID pvReserved)
{
	(void)hwndOwner; (void)x; (void)y; (void)lpszCaption; (void)cObjects; (void)ppUnk;
	(void)cPages; (void)pPageClsID; (void)lcid; (void)dwReserved; (void)pvReserved;
	return E_NOTIMPL;
}
