/*
 * Clean-room oleaut32.dll for Windows XP SP1 PowerPC.
 * Real BSTR, VARIANT, SAFEARRAY, VariantTime, ErrorInfo, and OleTranslateColor
 * backed by ole32's CoTaskMemAlloc/CoTaskMemFree so shell32/shdocvw/browseui/explorer
 * share a single OLE Automation heap.
 */

#include <windows.h>
#include <objbase.h>
#include <oleauto.h>
#include <olectl.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static DWORD g_tlsErrInfo = TLS_OUT_OF_INDEXES;

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
	(void)reserved;
	if (reason == DLL_PROCESS_ATTACH) {
		DisableThreadLibraryCalls(hinst);
		g_tlsErrInfo = TlsAlloc();
	} else if (reason == DLL_PROCESS_DETACH) {
		if (g_tlsErrInfo != TLS_OUT_OF_INDEXES) {
			TlsFree(g_tlsErrInfo);
			g_tlsErrInfo = TLS_OUT_OF_INDEXES;
		}
	}
	return TRUE;
}

HRESULT WINAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID *ppv)
{
	(void)rclsid; (void)riid;
	if (ppv) *ppv = NULL;
	return CLASS_E_CLASSNOTAVAILABLE;
}

HRESULT WINAPI DllCanUnloadNow(void) { return S_FALSE; }
HRESULT WINAPI DllRegisterServer(void) { return S_OK; }
HRESULT WINAPI DllUnregisterServer(void) { return S_OK; }

/* ---- BSTR ---- */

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

INT WINAPI SysReAllocStringLen(BSTR *pbstr, const OLECHAR *psz, UINT cch)
{
	BSTR nb;
	if (!pbstr)
		return FALSE;
	nb = SysAllocStringLen(psz, cch);
	if (!nb)
		return FALSE;
	if (*pbstr)
		SysFreeString(*pbstr);
	*pbstr = nb;
	return TRUE;
}

INT WINAPI SysReAllocString(BSTR *pbstr, const OLECHAR *psz)
{
	if (!pbstr)
		return FALSE;
	if (!psz) {
		if (*pbstr)
			SysFreeString(*pbstr);
		*pbstr = NULL;
		return TRUE;
	}
	return SysReAllocStringLen(pbstr, psz, (UINT)lstrlenW(psz));
}

/* ---- SAFEARRAY ---- */

/* We allocate 16 extra bytes before SAFEARRAY to store VARTYPE/GUID/IRecordInfo like Windows. */
typedef struct {
	GUID iid;
	VARTYPE vt;
	USHORT pad;
	IRecordInfo *recinfo;
} SA_PREFIX;

static SA_PREFIX *sa_prefix(const SAFEARRAY *psa)
{
	return ((SA_PREFIX *)psa) - 1;
}

static ULONG sa_elem_size_for_vt(VARTYPE vt)
{
	switch (vt) {
	case VT_I1: case VT_UI1: return 1;
	case VT_I2: case VT_UI2: case VT_BOOL: return 2;
	case VT_I4: case VT_UI4: case VT_INT: case VT_UINT:
	case VT_R4: case VT_ERROR: case VT_BSTR:
	case VT_UNKNOWN: case VT_DISPATCH: return 4;
	case VT_I8: case VT_UI8: case VT_R8: case VT_CY: case VT_DATE: return 8;
	case VT_VARIANT: return sizeof(VARIANT);
	case VT_DECIMAL: return sizeof(DECIMAL);
	default: return 4;
	}
}

static USHORT sa_features_for_vt(VARTYPE vt)
{
	USHORT f = FADF_HAVEVARTYPE;
	switch (vt) {
	case VT_BSTR: f |= FADF_BSTR; break;
	case VT_UNKNOWN: f |= FADF_UNKNOWN; break;
	case VT_DISPATCH: f |= FADF_DISPATCH; break;
	case VT_VARIANT: f |= FADF_VARIANT; break;
	default: break;
	}
	return f;
}

static ULONG sa_total_elems(const SAFEARRAY *psa)
{
	ULONG total = 1;
	USHORT i;
	if (!psa || psa->cDims == 0)
		return 0;
	for (i = 0; i < psa->cDims; i++)
		total *= psa->rgsabound[i].cElements;
	return total;
}

HRESULT WINAPI SafeArrayAllocDescriptorEx(VARTYPE vt, UINT cDims, SAFEARRAY **ppsaOut)
{
	SIZE_T extra_dims;
	SA_PREFIX *pfx;
	SAFEARRAY *psa;
	if (!ppsaOut)
		return E_INVALIDARG;
	*ppsaOut = NULL;
	if (cDims == 0 || cDims > 64)
		return E_INVALIDARG;
	extra_dims = (cDims > 1) ? (cDims - 1) * sizeof(SAFEARRAYBOUND) : 0;
	pfx = (SA_PREFIX *)CoTaskMemAlloc(sizeof(SA_PREFIX) + sizeof(SAFEARRAY) + extra_dims);
	if (!pfx)
		return E_OUTOFMEMORY;
	memset(pfx, 0, sizeof(SA_PREFIX) + sizeof(SAFEARRAY) + extra_dims);
	pfx->vt = vt;
	psa = (SAFEARRAY *)(pfx + 1);
	psa->cDims = (USHORT)cDims;
	psa->fFeatures = sa_features_for_vt(vt);
	psa->cbElements = sa_elem_size_for_vt(vt);
	*ppsaOut = psa;
	return S_OK;
}

HRESULT WINAPI SafeArrayAllocDescriptor(UINT cDims, SAFEARRAY **ppsaOut)
{
	HRESULT hr = SafeArrayAllocDescriptorEx(VT_EMPTY, cDims, ppsaOut);
	if (SUCCEEDED(hr) && *ppsaOut)
		(*ppsaOut)->fFeatures = 0;
	return hr;
}

HRESULT WINAPI SafeArrayAllocData(SAFEARRAY *psa)
{
	ULONG count, cb;
	if (!psa)
		return E_INVALIDARG;
	count = sa_total_elems(psa);
	cb = count * psa->cbElements;
	if (cb == 0) {
		psa->pvData = NULL;
		return S_OK;
	}
	psa->pvData = CoTaskMemAlloc(cb);
	if (!psa->pvData)
		return E_OUTOFMEMORY;
	memset(psa->pvData, 0, cb);
	return S_OK;
}

SAFEARRAY * WINAPI SafeArrayCreateEx(VARTYPE vt, UINT cDims, SAFEARRAYBOUND *rgsabound, PVOID pvExtra)
{
	SAFEARRAY *psa = NULL;
	UINT i;
	if (!rgsabound || cDims == 0)
		return NULL;
	if (FAILED(SafeArrayAllocDescriptorEx(vt, cDims, &psa)))
		return NULL;
	if (vt == VT_RECORD && pvExtra) {
		sa_prefix(psa)->recinfo = (IRecordInfo *)pvExtra;
		psa->fFeatures |= FADF_RECORD;
	}
	for (i = 0; i < cDims; i++)
		psa->rgsabound[i] = rgsabound[cDims - 1 - i];
	if (FAILED(SafeArrayAllocData(psa))) {
		SafeArrayDestroyDescriptor(psa);
		return NULL;
	}
	return psa;
}

SAFEARRAY * WINAPI SafeArrayCreate(VARTYPE vt, UINT cDims, SAFEARRAYBOUND *rgsabound)
{
	return SafeArrayCreateEx(vt, cDims, rgsabound, NULL);
}

SAFEARRAY * WINAPI SafeArrayCreateVectorEx(VARTYPE vt, LONG lLbound, ULONG cElements, PVOID pvExtra)
{
	SAFEARRAYBOUND b;
	b.cElements = cElements;
	b.lLbound = lLbound;
	return SafeArrayCreateEx(vt, 1, &b, pvExtra);
}

SAFEARRAY * WINAPI SafeArrayCreateVector(VARTYPE vt, LONG lLbound, ULONG cElements)
{
	return SafeArrayCreateVectorEx(vt, lLbound, cElements, NULL);
}

HRESULT WINAPI SafeArrayDestroyData(SAFEARRAY *psa)
{
	ULONG i, count;
	if (!psa)
		return S_OK;
	if (psa->cLocks > 0)
		return DISP_E_ARRAYISLOCKED;
	if (psa->pvData) {
		count = sa_total_elems(psa);
		if (psa->fFeatures & FADF_BSTR) {
			BSTR *arr = (BSTR *)psa->pvData;
			for (i = 0; i < count; i++)
				if (arr[i]) SysFreeString(arr[i]);
		} else if (psa->fFeatures & (FADF_UNKNOWN | FADF_DISPATCH)) {
			IUnknown **arr = (IUnknown **)psa->pvData;
			for (i = 0; i < count; i++)
				if (arr[i]) arr[i]->lpVtbl->Release(arr[i]);
		} else if (psa->fFeatures & FADF_VARIANT) {
			VARIANT *arr = (VARIANT *)psa->pvData;
			for (i = 0; i < count; i++)
				VariantClear(&arr[i]);
		}
		if (!(psa->fFeatures & (FADF_STATIC | FADF_FIXEDSIZE)))
			CoTaskMemFree(psa->pvData);
		psa->pvData = NULL;
	}
	return S_OK;
}

HRESULT WINAPI SafeArrayDestroyDescriptor(SAFEARRAY *psa)
{
	if (!psa)
		return S_OK;
	if (psa->cLocks > 0)
		return DISP_E_ARRAYISLOCKED;
	CoTaskMemFree(sa_prefix(psa));
	return S_OK;
}

HRESULT WINAPI SafeArrayDestroy(SAFEARRAY *psa)
{
	HRESULT hr;
	if (!psa)
		return S_OK;
	hr = SafeArrayDestroyData(psa);
	if (FAILED(hr))
		return hr;
	return SafeArrayDestroyDescriptor(psa);
}

UINT WINAPI SafeArrayGetDim(SAFEARRAY *psa) { return psa ? psa->cDims : 0; }
UINT WINAPI SafeArrayGetElemsize(SAFEARRAY *psa) { return psa ? psa->cbElements : 0; }

HRESULT WINAPI SafeArrayGetLBound(SAFEARRAY *psa, UINT nDim, LONG *plLbound)
{
	if (!psa || !plLbound || nDim == 0 || nDim > psa->cDims)
		return DISP_E_BADINDEX;
	*plLbound = psa->rgsabound[psa->cDims - nDim].lLbound;
	return S_OK;
}

HRESULT WINAPI SafeArrayGetUBound(SAFEARRAY *psa, UINT nDim, LONG *plUbound)
{
	SAFEARRAYBOUND *b;
	if (!psa || !plUbound || nDim == 0 || nDim > psa->cDims)
		return DISP_E_BADINDEX;
	b = &psa->rgsabound[psa->cDims - nDim];
	*plUbound = b->lLbound + (LONG)b->cElements - 1;
	return S_OK;
}

HRESULT WINAPI SafeArrayLock(SAFEARRAY *psa)
{
	if (!psa) return E_INVALIDARG;
	psa->cLocks++;
	return S_OK;
}

HRESULT WINAPI SafeArrayUnlock(SAFEARRAY *psa)
{
	if (!psa) return E_INVALIDARG;
	if (psa->cLocks == 0) return E_UNEXPECTED;
	psa->cLocks--;
	return S_OK;
}

HRESULT WINAPI SafeArrayAccessData(SAFEARRAY *psa, void **ppvData)
{
	if (!psa || !ppvData) return E_INVALIDARG;
	psa->cLocks++;
	*ppvData = psa->pvData;
	return S_OK;
}

HRESULT WINAPI SafeArrayUnaccessData(SAFEARRAY *psa)
{
	return SafeArrayUnlock(psa);
}

HRESULT WINAPI SafeArrayPtrOfIndex(SAFEARRAY *psa, LONG *rgIndices, void **ppvData)
{
	ULONG offset = 0, stride = 1;
	UINT d;
	if (!psa || !rgIndices || !ppvData) return E_INVALIDARG;
	for (d = 0; d < psa->cDims; d++) {
		SAFEARRAYBOUND *b = &psa->rgsabound[psa->cDims - 1 - d];
		LONG idx = rgIndices[d] - b->lLbound;
		if (idx < 0 || (ULONG)idx >= b->cElements)
			return DISP_E_BADINDEX;
		offset += (ULONG)idx * stride;
		stride *= b->cElements;
	}
	*ppvData = (BYTE *)psa->pvData + offset * psa->cbElements;
	return S_OK;
}

HRESULT WINAPI SafeArrayGetElement(SAFEARRAY *psa, LONG *rgIndices, void *pv)
{
	void *src = NULL;
	HRESULT hr;
	if (!pv) return E_INVALIDARG;
	hr = SafeArrayPtrOfIndex(psa, rgIndices, &src);
	if (FAILED(hr)) return hr;
	if (psa->fFeatures & FADF_BSTR) {
		BSTR s = *(BSTR *)src;
		*(BSTR *)pv = s ? SysAllocStringByteLen((LPCSTR)s, SysStringByteLen(s)) : NULL;
	} else if (psa->fFeatures & (FADF_UNKNOWN | FADF_DISPATCH)) {
		IUnknown *u = *(IUnknown **)src;
		if (u) u->lpVtbl->AddRef(u);
		*(IUnknown **)pv = u;
	} else if (psa->fFeatures & FADF_VARIANT) {
		VariantInit((VARIANT *)pv);
		return VariantCopy((VARIANT *)pv, (VARIANT *)src);
	} else {
		memcpy(pv, src, psa->cbElements);
	}
	return S_OK;
}

HRESULT WINAPI SafeArrayPutElement(SAFEARRAY *psa, LONG *rgIndices, void *pv)
{
	void *dst = NULL;
	HRESULT hr;
	hr = SafeArrayPtrOfIndex(psa, rgIndices, &dst);
	if (FAILED(hr)) return hr;
	if (psa->fFeatures & FADF_BSTR) {
		BSTR old = *(BSTR *)dst;
		BSTR s = (BSTR)pv;
		if (old) SysFreeString(old);
		*(BSTR *)dst = s ? SysAllocStringByteLen((LPCSTR)s, SysStringByteLen(s)) : NULL;
	} else if (psa->fFeatures & (FADF_UNKNOWN | FADF_DISPATCH)) {
		IUnknown *old = *(IUnknown **)dst;
		IUnknown *u = (IUnknown *)pv;
		if (u) u->lpVtbl->AddRef(u);
		if (old) old->lpVtbl->Release(old);
		*(IUnknown **)dst = u;
	} else if (psa->fFeatures & FADF_VARIANT) {
		return VariantCopy((VARIANT *)dst, (VARIANT *)pv);
	} else {
		if (!pv) return E_INVALIDARG;
		memcpy(dst, pv, psa->cbElements);
	}
	return S_OK;
}

HRESULT WINAPI SafeArrayCopyData(SAFEARRAY *psaSource, SAFEARRAY *psaTarget)
{
	ULONG count, i;
	if (!psaSource || !psaTarget) return E_INVALIDARG;
	count = sa_total_elems(psaSource);
	if (count != sa_total_elems(psaTarget) || psaSource->cbElements != psaTarget->cbElements)
		return E_INVALIDARG;
	if (!count || !psaSource->pvData || !psaTarget->pvData)
		return S_OK;
	if (psaSource->fFeatures & FADF_BSTR) {
		BSTR *s = (BSTR *)psaSource->pvData;
		BSTR *d = (BSTR *)psaTarget->pvData;
		for (i = 0; i < count; i++) {
			if (d[i]) SysFreeString(d[i]);
			d[i] = s[i] ? SysAllocStringByteLen((LPCSTR)s[i], SysStringByteLen(s[i])) : NULL;
		}
	} else if (psaSource->fFeatures & (FADF_UNKNOWN | FADF_DISPATCH)) {
		IUnknown **s = (IUnknown **)psaSource->pvData;
		IUnknown **d = (IUnknown **)psaTarget->pvData;
		for (i = 0; i < count; i++) {
			if (s[i]) s[i]->lpVtbl->AddRef(s[i]);
			if (d[i]) d[i]->lpVtbl->Release(d[i]);
			d[i] = s[i];
		}
	} else if (psaSource->fFeatures & FADF_VARIANT) {
		VARIANT *s = (VARIANT *)psaSource->pvData;
		VARIANT *d = (VARIANT *)psaTarget->pvData;
		for (i = 0; i < count; i++)
			VariantCopy(&d[i], &s[i]);
	} else {
		memcpy(psaTarget->pvData, psaSource->pvData, count * psaSource->cbElements);
	}
	return S_OK;
}

HRESULT WINAPI SafeArrayCopy(SAFEARRAY *psa, SAFEARRAY **ppsaOut)
{
	SAFEARRAY *dst = NULL;
	VARTYPE vt = VT_EMPTY;
	HRESULT hr;
	if (!ppsaOut) return E_INVALIDARG;
	*ppsaOut = NULL;
	if (!psa) return S_OK;
	SafeArrayGetVartype(psa, &vt);
	hr = SafeArrayAllocDescriptorEx(vt, psa->cDims, &dst);
	if (FAILED(hr)) return hr;
	dst->fFeatures = psa->fFeatures;
	dst->cbElements = psa->cbElements;
	memcpy(dst->rgsabound, psa->rgsabound, psa->cDims * sizeof(SAFEARRAYBOUND));
	hr = SafeArrayAllocData(dst);
	if (FAILED(hr)) {
		SafeArrayDestroyDescriptor(dst);
		return hr;
	}
	hr = SafeArrayCopyData(psa, dst);
	if (FAILED(hr)) {
		SafeArrayDestroy(dst);
		return hr;
	}
	*ppsaOut = dst;
	return S_OK;
}

HRESULT WINAPI SafeArrayRedim(SAFEARRAY *psa, SAFEARRAYBOUND *psaboundNew)
{
	ULONG old_count, new_count, copy_count;
	void *new_data;
	if (!psa || !psaboundNew || psa->cDims == 0) return E_INVALIDARG;
	if (psa->cLocks > 0) return DISP_E_ARRAYISLOCKED;
	old_count = sa_total_elems(psa);
	psa->rgsabound[0] = *psaboundNew;
	new_count = sa_total_elems(psa);
	new_data = new_count ? CoTaskMemAlloc(new_count * psa->cbElements) : NULL;
	if (new_count && !new_data) return E_OUTOFMEMORY;
	if (new_data) memset(new_data, 0, new_count * psa->cbElements);
	copy_count = old_count < new_count ? old_count : new_count;
	if (psa->pvData && new_data && copy_count)
		memcpy(new_data, psa->pvData, copy_count * psa->cbElements);
	if (psa->pvData)
		CoTaskMemFree(psa->pvData);
	psa->pvData = new_data;
	return S_OK;
}

HRESULT WINAPI SafeArrayGetVartype(SAFEARRAY *psa, VARTYPE *pvt)
{
	if (!psa || !pvt) return E_INVALIDARG;
	if (psa->fFeatures & FADF_HAVEVARTYPE) {
		*pvt = sa_prefix(psa)->vt;
		return S_OK;
	}
	if (psa->fFeatures & FADF_BSTR) { *pvt = VT_BSTR; return S_OK; }
	if (psa->fFeatures & FADF_UNKNOWN) { *pvt = VT_UNKNOWN; return S_OK; }
	if (psa->fFeatures & FADF_DISPATCH) { *pvt = VT_DISPATCH; return S_OK; }
	if (psa->fFeatures & FADF_VARIANT) { *pvt = VT_VARIANT; return S_OK; }
	*pvt = VT_EMPTY;
	return E_INVALIDARG;
}

HRESULT WINAPI SafeArraySetIID(SAFEARRAY *psa, REFGUID guid)
{
	if (!psa || !guid) return E_INVALIDARG;
	sa_prefix(psa)->iid = *guid;
	psa->fFeatures |= FADF_HAVEIID;
	return S_OK;
}

HRESULT WINAPI SafeArrayGetIID(SAFEARRAY *psa, GUID *pguid)
{
	if (!psa || !pguid) return E_INVALIDARG;
	if (!(psa->fFeatures & FADF_HAVEIID)) return E_INVALIDARG;
	*pguid = sa_prefix(psa)->iid;
	return S_OK;
}

HRESULT WINAPI SafeArraySetRecordInfo(SAFEARRAY *psa, IRecordInfo *prinfo)
{
	if (!psa) return E_INVALIDARG;
	sa_prefix(psa)->recinfo = prinfo;
	return S_OK;
}

HRESULT WINAPI SafeArrayGetRecordInfo(SAFEARRAY *psa, IRecordInfo **prinfo)
{
	if (!psa || !prinfo) return E_INVALIDARG;
	*prinfo = sa_prefix(psa)->recinfo;
	return (*prinfo) ? S_OK : E_INVALIDARG;
}

/* ---- VARIANT ---- */

void WINAPI VariantInit(VARIANTARG *pvarg)
{
	if (!pvarg) return;
	V_VT(pvarg) = VT_EMPTY;
}

HRESULT WINAPI VariantClear(VARIANTARG *pvarg)
{
	if (!pvarg)
		return E_INVALIDARG;
	if (!(V_VT(pvarg) & VT_BYREF)) {
		if (V_VT(pvarg) & VT_ARRAY) {
			if (V_ARRAY(pvarg)) {
				HRESULT hr = SafeArrayDestroy(V_ARRAY(pvarg));
				if (FAILED(hr)) return hr;
			}
		} else {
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
		}
	}
	memset(pvarg, 0, sizeof(*pvarg));
	V_VT(pvarg) = VT_EMPTY;
	return S_OK;
}

HRESULT WINAPI VariantCopy(VARIANTARG *pvargDest, VARIANTARG *pvargSrc)
{
	HRESULT hr;
	if (!pvargDest || !pvargSrc)
		return E_INVALIDARG;
	if (pvargDest == pvargSrc)
		return S_OK;
	hr = VariantClear(pvargDest);
	if (FAILED(hr))
		return hr;
	*pvargDest = *pvargSrc;
	if (!(V_VT(pvargSrc) & VT_BYREF)) {
		if (V_VT(pvargSrc) & VT_ARRAY) {
			if (V_ARRAY(pvargSrc)) {
				SAFEARRAY *copy = NULL;
				hr = SafeArrayCopy(V_ARRAY(pvargSrc), &copy);
				if (FAILED(hr)) {
					V_VT(pvargDest) = VT_EMPTY;
					return hr;
				}
				V_ARRAY(pvargDest) = copy;
			}
		} else if (V_VT(pvargSrc) == VT_BSTR && V_BSTR(pvargSrc)) {
			V_BSTR(pvargDest) = SysAllocStringByteLen((LPCSTR)V_BSTR(pvargSrc), SysStringByteLen(V_BSTR(pvargSrc)));
			if (!V_BSTR(pvargDest)) {
				V_VT(pvargDest) = VT_EMPTY;
				return E_OUTOFMEMORY;
			}
		} else if ((V_VT(pvargSrc) == VT_UNKNOWN || V_VT(pvargSrc) == VT_DISPATCH) && V_UNKNOWN(pvargSrc)) {
			V_UNKNOWN(pvargSrc)->lpVtbl->AddRef(V_UNKNOWN(pvargSrc));
		}
	}
	return S_OK;
}

HRESULT WINAPI VariantCopyInd(VARIANT *pvarDest, VARIANTARG *pvargSrc)
{
	VARIANT tmp;
	HRESULT hr;
	if (!pvarDest || !pvargSrc)
		return E_INVALIDARG;
	if (!(V_VT(pvargSrc) & VT_BYREF))
		return VariantCopy(pvarDest, pvargSrc);
	VariantInit(&tmp);
	if (V_VT(pvargSrc) == (VT_VARIANT | VT_BYREF)) {
		if (!V_VARIANTREF(pvargSrc)) return E_INVALIDARG;
		return VariantCopyInd(pvarDest, V_VARIANTREF(pvargSrc));
	}
	V_VT(&tmp) = V_VT(pvargSrc) & ~VT_BYREF;
	if (V_VT(&tmp) & VT_ARRAY) {
		V_ARRAY(&tmp) = V_ARRAYREF(pvargSrc) ? *V_ARRAYREF(pvargSrc) : NULL;
	} else {
		switch (V_VT(&tmp)) {
		case VT_I1: case VT_UI1: V_UI1(&tmp) = *V_UI1REF(pvargSrc); break;
		case VT_I2: case VT_UI2: case VT_BOOL: V_I2(&tmp) = *V_I2REF(pvargSrc); break;
		case VT_I4: case VT_UI4: case VT_INT: case VT_UINT: case VT_ERROR: case VT_R4:
			V_I4(&tmp) = *V_I4REF(pvargSrc); break;
		case VT_I8: case VT_UI8: case VT_R8: case VT_CY: case VT_DATE:
			V_R8(&tmp) = *V_R8REF(pvargSrc); break;
		case VT_BSTR: V_BSTR(&tmp) = *V_BSTRREF(pvargSrc); break;
		case VT_UNKNOWN: case VT_DISPATCH: V_UNKNOWN(&tmp) = *V_UNKNOWNREF(pvargSrc); break;
		default: return DISP_E_TYPEMISMATCH;
		}
	}
	hr = VariantCopy(pvarDest, &tmp);
	return hr;
}

static BOOL var_to_i64(const VARIANT *v, LONGLONG *out)
{
	switch (V_VT(v)) {
	case VT_EMPTY: case VT_NULL: *out = 0; return TRUE;
	case VT_I1: *out = V_I1(v); return TRUE;
	case VT_UI1: *out = V_UI1(v); return TRUE;
	case VT_I2: *out = V_I2(v); return TRUE;
	case VT_UI2: *out = V_UI2(v); return TRUE;
	case VT_BOOL: *out = V_BOOL(v); return TRUE;
	case VT_I4: case VT_INT: case VT_ERROR: *out = V_I4(v); return TRUE;
	case VT_UI4: case VT_UINT: *out = V_UI4(v); return TRUE;
	case VT_I8: *out = V_I8(v); return TRUE;
	case VT_UI8: *out = (LONGLONG)V_UI8(v); return TRUE;
	case VT_R4: *out = (LONGLONG)V_R4(v); return TRUE;
	case VT_R8: case VT_DATE: *out = (LONGLONG)V_R8(v); return TRUE;
	case VT_BSTR:
		if (!V_BSTR(v)) { *out = 0; return TRUE; }
		*out = _wtoi64(V_BSTR(v));
		return TRUE;
	default:
		return FALSE;
	}
}

HRESULT WINAPI VariantChangeTypeEx(VARIANTARG *pvargDest, VARIANTARG *pvarSrc, LCID lcid, USHORT wFlags, VARTYPE vt)
{
	VARIANT ind;
	VARIANT res;
	LONGLONG iv;
	HRESULT hr;
	(void)lcid; (void)wFlags;
	if (!pvargDest || !pvarSrc)
		return E_INVALIDARG;
	VariantInit(&ind);
	hr = VariantCopyInd(&ind, pvarSrc);
	if (FAILED(hr))
		return hr;
	if (V_VT(&ind) == vt) {
		hr = VariantCopy(pvargDest, &ind);
		VariantClear(&ind);
		return hr;
	}
	VariantInit(&res);
	if (vt == VT_EMPTY || vt == VT_NULL) {
		V_VT(&res) = vt;
		hr = VariantCopy(pvargDest, &res);
		VariantClear(&ind);
		return hr;
	}
	if (vt == VT_BSTR) {
		WCHAR buf[64];
		if (V_VT(&ind) == VT_EMPTY || V_VT(&ind) == VT_NULL) {
			V_VT(&res) = VT_BSTR;
			V_BSTR(&res) = SysAllocString(L"");
		} else if (V_VT(&ind) == VT_BOOL) {
			V_VT(&res) = VT_BSTR;
			V_BSTR(&res) = SysAllocString(V_BOOL(&ind) ? L"True" : L"False");
		} else if (var_to_i64(&ind, &iv)) {
			swprintf(buf, L"%I64d", iv);
			V_VT(&res) = VT_BSTR;
			V_BSTR(&res) = SysAllocString(buf);
		} else {
			VariantClear(&ind);
			return DISP_E_TYPEMISMATCH;
		}
		VariantClear(&ind);
		VariantClear(pvargDest);
		*pvargDest = res;
		return S_OK;
	}
	if (var_to_i64(&ind, &iv)) {
		V_VT(&res) = vt;
		switch (vt) {
		case VT_I1: V_I1(&res) = (CHAR)iv; break;
		case VT_UI1: V_UI1(&res) = (BYTE)iv; break;
		case VT_I2: V_I2(&res) = (SHORT)iv; break;
		case VT_UI2: V_UI2(&res) = (USHORT)iv; break;
		case VT_BOOL: V_BOOL(&res) = iv ? VARIANT_TRUE : VARIANT_FALSE; break;
		case VT_I4: case VT_INT: V_I4(&res) = (LONG)iv; break;
		case VT_UI4: case VT_UINT: V_UI4(&res) = (ULONG)iv; break;
		case VT_I8: V_I8(&res) = iv; break;
		case VT_UI8: V_UI8(&res) = (ULONGLONG)iv; break;
		case VT_R4: V_R4(&res) = (FLOAT)iv; break;
		case VT_R8: case VT_DATE: V_R8(&res) = (DOUBLE)iv; break;
		default:
			VariantClear(&ind);
			return DISP_E_TYPEMISMATCH;
		}
		VariantClear(&ind);
		VariantClear(pvargDest);
		*pvargDest = res;
		return S_OK;
	}
	VariantClear(&ind);
	return DISP_E_TYPEMISMATCH;
}

HRESULT WINAPI VariantChangeType(VARIANTARG *pvargDest, VARIANTARG *pvarSrc, USHORT wFlags, VARTYPE vt)
{
	return VariantChangeTypeEx(pvargDest, pvarSrc, LOCALE_USER_DEFAULT, wFlags, vt);
}

HRESULT WINAPI VarCmp(LPVARIANT pvarLeft, LPVARIANT pvarRight, LCID lcid, ULONG dwFlags)
{
	LONGLONG a, b;
	(void)lcid;
	if (!pvarLeft || !pvarRight)
		return E_INVALIDARG;
	if (V_VT(pvarLeft) == VT_NULL || V_VT(pvarRight) == VT_NULL)
		return VARCMP_NULL;
	if (V_VT(pvarLeft) == VT_BSTR && V_VT(pvarRight) == VT_BSTR) {
		LPCWSTR s1 = V_BSTR(pvarLeft) ? V_BSTR(pvarLeft) : L"";
		LPCWSTR s2 = V_BSTR(pvarRight) ? V_BSTR(pvarRight) : L"";
		int c = (dwFlags & NORM_IGNORECASE) ? lstrcmpiW(s1, s2) : lstrcmpW(s1, s2);
		return c < 0 ? VARCMP_LT : (c > 0 ? VARCMP_GT : VARCMP_EQ);
	}
	if (var_to_i64(pvarLeft, &a) && var_to_i64(pvarRight, &b))
		return a < b ? VARCMP_LT : (a > b ? VARCMP_GT : VARCMP_EQ);
	return VARCMP_EQ;
}

HRESULT WINAPI VarI4FromStr(OLECHAR *strIn, LCID lcid, ULONG dwFlags, LONG *plOut)
{
	(void)lcid; (void)dwFlags;
	if (!plOut) return E_INVALIDARG;
	*plOut = strIn ? wcstol(strIn, NULL, 10) : 0;
	return S_OK;
}

HRESULT WINAPI VarBstrFromUI1(BYTE bVal, LCID lcid, ULONG dwFlags, BSTR *pbstrOut)
{
	WCHAR buf[32]; (void)lcid; (void)dwFlags;
	if (!pbstrOut) return E_INVALIDARG;
	swprintf(buf, L"%u", (unsigned)bVal);
	*pbstrOut = SysAllocString(buf);
	return *pbstrOut ? S_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI VarBstrFromI2(SHORT iVal, LCID lcid, ULONG dwFlags, BSTR *pbstrOut)
{
	WCHAR buf[32]; (void)lcid; (void)dwFlags;
	if (!pbstrOut) return E_INVALIDARG;
	swprintf(buf, L"%d", (int)iVal);
	*pbstrOut = SysAllocString(buf);
	return *pbstrOut ? S_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI VarBstrFromI4(LONG lIn, LCID lcid, ULONG dwFlags, BSTR *pbstrOut)
{
	WCHAR buf[32]; (void)lcid; (void)dwFlags;
	if (!pbstrOut) return E_INVALIDARG;
	swprintf(buf, L"%ld", lIn);
	*pbstrOut = SysAllocString(buf);
	return *pbstrOut ? S_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI VarBstrFromR4(FLOAT fltIn, LCID lcid, ULONG dwFlags, BSTR *pbstrOut)
{
	WCHAR buf[64]; (void)lcid; (void)dwFlags;
	if (!pbstrOut) return E_INVALIDARG;
	swprintf(buf, L"%g", (double)fltIn);
	*pbstrOut = SysAllocString(buf);
	return *pbstrOut ? S_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI VarBstrFromR8(DOUBLE dblIn, LCID lcid, ULONG dwFlags, BSTR *pbstrOut)
{
	WCHAR buf[64]; (void)lcid; (void)dwFlags;
	if (!pbstrOut) return E_INVALIDARG;
	swprintf(buf, L"%g", dblIn);
	*pbstrOut = SysAllocString(buf);
	return *pbstrOut ? S_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI VarBstrFromBool(VARIANT_BOOL boolIn, LCID lcid, ULONG dwFlags, BSTR *pbstrOut)
{
	(void)lcid; (void)dwFlags;
	if (!pbstrOut) return E_INVALIDARG;
	*pbstrOut = SysAllocString(boolIn ? L"True" : L"False");
	return *pbstrOut ? S_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI VarBstrFromDate(DATE dateIn, LCID lcid, ULONG dwFlags, BSTR *pbstrOut)
{
	SYSTEMTIME st;
	WCHAR buf[64];
	(void)lcid; (void)dwFlags;
	if (!pbstrOut) return E_INVALIDARG;
	if (!VariantTimeToSystemTime(dateIn, &st)) {
		*pbstrOut = SysAllocString(L"");
		return S_OK;
	}
	swprintf(buf, L"%04u-%02u-%02u %02u:%02u:%02u",
		st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
	*pbstrOut = SysAllocString(buf);
	return *pbstrOut ? S_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI VarBoolFromStr(OLECHAR *strIn, LCID lcid, ULONG dwFlags, VARIANT_BOOL *pboolOut)
{
	(void)lcid; (void)dwFlags;
	if (!pboolOut) return E_INVALIDARG;
	if (!strIn) { *pboolOut = VARIANT_FALSE; return S_OK; }
	if (lstrcmpiW(strIn, L"true") == 0 || lstrcmpW(strIn, L"1") == 0 || lstrcmpW(strIn, L"-1") == 0) {
		*pboolOut = VARIANT_TRUE;
		return S_OK;
	}
	*pboolOut = VARIANT_FALSE;
	return S_OK;
}

/* ---- VariantTime (days since 1899-12-30) ---- */

static LONG civil_to_days(int y, int m, int d)
{
	LONG era, yoe, doy, doe;
	y -= (m <= 2) ? 1 : 0;
	era = (y >= 0 ? y : y - 399) / 400;
	yoe = (LONG)(y - era * 400);
	doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
	doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
	return era * 146097 + doe - 693900; /* 1899-12-30 = 0 */
}

static void days_to_civil(LONG z, WORD *wy, WORD *wm, WORD *wd)
{
	LONG era, doe, yoe, y, doy, mp, d, m;
	z += 693900;
	era = (z >= 0 ? z : z - 146096) / 146097;
	doe = z - era * 146097;
	yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
	y = yoe + era * 400;
	doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
	mp = (5 * doy + 2) / 153;
	d = doy - (153 * mp + 2) / 5 + 1;
	m = mp + (mp < 10 ? 3 : -9);
	y += (m <= 2) ? 1 : 0;
	*wy = (WORD)y;
	*wm = (WORD)m;
	*wd = (WORD)d;
}

INT WINAPI SystemTimeToVariantTime(LPSYSTEMTIME st, DOUBLE *pvtime)
{
	LONG days;
	DOUBLE frac;
	if (!st || !pvtime) return 0;
	if (st->wYear < 100 || st->wMonth < 1 || st->wMonth > 12 || st->wDay < 1 || st->wDay > 31)
		return 0;
	days = civil_to_days(st->wYear, st->wMonth, st->wDay);
	frac = (st->wHour * 3600.0 + st->wMinute * 60.0 + st->wSecond) / 86400.0;
	*pvtime = (days >= 0) ? ((DOUBLE)days + frac) : ((DOUBLE)days - frac);
	return 1;
}

INT WINAPI VariantTimeToSystemTime(DOUBLE vtime, LPSYSTEMTIME st)
{
	LONG days;
	DOUBLE frac;
	LONG secs;
	if (!st) return 0;
	memset(st, 0, sizeof(*st));
	days = (LONG)vtime;
	frac = vtime - (DOUBLE)days;
	if (frac < 0.0) frac = -frac;
	secs = (LONG)(frac * 86400.0 + 0.5);
	if (secs >= 86400) {
		secs -= 86400;
		days += (vtime >= 0.0) ? 1 : -1;
	}
	days_to_civil(days, &st->wYear, &st->wMonth, &st->wDay);
	st->wHour = (WORD)(secs / 3600);
	st->wMinute = (WORD)((secs % 3600) / 60);
	st->wSecond = (WORD)(secs % 60);
	return 1;
}

INT WINAPI DosDateTimeToVariantTime(USHORT wDOSDate, USHORT wDOSTime, DOUBLE *pvtime)
{
	SYSTEMTIME st;
	memset(&st, 0, sizeof(st));
	st.wYear = (WORD)(((wDOSDate >> 9) & 0x7F) + 1980);
	st.wMonth = (WORD)((wDOSDate >> 5) & 0x0F);
	st.wDay = (WORD)(wDOSDate & 0x1F);
	st.wHour = (WORD)((wDOSTime >> 11) & 0x1F);
	st.wMinute = (WORD)((wDOSTime >> 5) & 0x3F);
	st.wSecond = (WORD)((wDOSTime & 0x1F) * 2);
	return SystemTimeToVariantTime(&st, pvtime);
}

INT WINAPI VariantTimeToDosDateTime(DOUBLE vtime, USHORT *pwDOSDate, USHORT *pwDOSTime)
{
	SYSTEMTIME st;
	if (!VariantTimeToSystemTime(vtime, &st) || st.wYear < 1980)
		return 0;
	if (pwDOSDate)
		*pwDOSDate = (USHORT)(((st.wYear - 1980) << 9) | (st.wMonth << 5) | st.wDay);
	if (pwDOSTime)
		*pwDOSTime = (USHORT)((st.wHour << 11) | (st.wMinute << 5) | (st.wSecond / 2));
	return 1;
}

HRESULT WINAPI VarUdateFromDate(DATE dateIn, ULONG dwFlags, UDATE *pudateOut)
{
	static const WORD month_start[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
	SYSTEMTIME st;
	int leap;
	(void)dwFlags;
	if (!pudateOut)
		return E_INVALIDARG;
	if (!VariantTimeToSystemTime(dateIn, &st))
		return E_INVALIDARG;
	memset(pudateOut, 0, sizeof(*pudateOut));
	pudateOut->st = st;
	leap = (st.wYear % 4 == 0 && (st.wYear % 100 != 0 || st.wYear % 400 == 0));
	if (st.wMonth >= 1 && st.wMonth <= 12) {
		pudateOut->wDayOfYear = (USHORT)(month_start[st.wMonth - 1] + st.wDay + ((leap && st.wMonth > 2) ? 1 : 0));
	}
	return S_OK;
}

/* ---- ErrorInfo & Color ---- */

HRESULT WINAPI SetErrorInfo(ULONG dwReserved, IErrorInfo *perrinfo)
{
	IErrorInfo *old;
	(void)dwReserved;
	if (g_tlsErrInfo == TLS_OUT_OF_INDEXES) return S_OK;
	old = (IErrorInfo *)TlsGetValue(g_tlsErrInfo);
	if (perrinfo) perrinfo->lpVtbl->AddRef(perrinfo);
	if (old) old->lpVtbl->Release(old);
	TlsSetValue(g_tlsErrInfo, perrinfo);
	return S_OK;
}

HRESULT WINAPI GetErrorInfo(ULONG dwReserved, IErrorInfo **pperrinfo)
{
	IErrorInfo *cur;
	(void)dwReserved;
	if (!pperrinfo) return E_INVALIDARG;
	*pperrinfo = NULL;
	if (g_tlsErrInfo == TLS_OUT_OF_INDEXES) return S_FALSE;
	cur = (IErrorInfo *)TlsGetValue(g_tlsErrInfo);
	TlsSetValue(g_tlsErrInfo, NULL);
	*pperrinfo = cur;
	return cur ? S_OK : S_FALSE;
}

HRESULT WINAPI CreateErrorInfo(ICreateErrorInfo **pperrinfo)
{
	if (pperrinfo) *pperrinfo = NULL;
	return E_NOTIMPL;
}

HRESULT WINAPI OleTranslateColor(OLE_COLOR clr, HPALETTE hpal, COLORREF *lpcolorref)
{
	(void)hpal;
	if (!lpcolorref) return E_POINTER;
	if (clr & 0x80000000UL)
		*lpcolorref = GetSysColor((int)(clr & 0xFFFF));
	else
		*lpcolorref = (COLORREF)(clr & 0x00FFFFFFUL);
	return S_OK;
}

/* ---- Remaining stubs ---- */

HRESULT WINAPI VarDiv(LPVARIANT a, LPVARIANT b, LPVARIANT r) { (void)a; (void)b; (void)r; return E_NOTIMPL; }
HRESULT WINAPI VarMul(LPVARIANT a, LPVARIANT b, LPVARIANT r) { (void)a; (void)b; (void)r; return E_NOTIMPL; }
HRESULT WINAPI VarNeg(LPVARIANT a, LPVARIANT r) { (void)a; (void)r; return E_NOTIMPL; }
HRESULT WINAPI VarPow(LPVARIANT a, LPVARIANT b, LPVARIANT r) { (void)a; (void)b; (void)r; return E_NOTIMPL; }
HRESULT WINAPI VarRound(LPVARIANT a, int d, LPVARIANT r) { (void)a; (void)d; (void)r; return E_NOTIMPL; }
HRESULT WINAPI VarDateFromStr(OLECHAR *s, LCID l, ULONG f, DATE *d) { (void)s; (void)l; (void)f; if (d) *d = 0.0; return E_NOTIMPL; }
HRESULT WINAPI VarFormat(LPVARIANT v, LPOLESTR fmt, int fd, int fw, ULONG fl, BSTR *out) { (void)v; (void)fmt; (void)fd; (void)fw; (void)fl; if (out) *out = NULL; return E_NOTIMPL; }
HRESULT WINAPI VarFormatDateTime(LPVARIANT v, int n, ULONG f, BSTR *out) { (void)v; (void)n; (void)f; if (out) *out = NULL; return E_NOTIMPL; }
HRESULT WINAPI VarFormatNumber(LPVARIANT v, int a, int b, int c, int d, ULONG f, BSTR *out) { (void)v; (void)a; (void)b; (void)c; (void)d; (void)f; if (out) *out = NULL; return E_NOTIMPL; }

HRESULT WINAPI DispGetParam(DISPPARAMS *pdispparams, UINT position, VARTYPE vtTarg, VARIANT *pvarResult, UINT *puArgErr)
{
	(void)pdispparams; (void)position; (void)vtTarg; (void)pvarResult; (void)puArgErr;
	return DISP_E_PARAMNOTFOUND;
}
HRESULT WINAPI DispGetIDsOfNames(ITypeInfo *ptinfo, OLECHAR **rgszNames, UINT cNames, DISPID *rgdispid)
{
	(void)ptinfo; (void)rgszNames; (void)cNames; (void)rgdispid;
	return E_NOTIMPL;
}
HRESULT WINAPI DispInvoke(void *_this, ITypeInfo *ptinfo, DISPID dispidMember, WORD wFlags, DISPPARAMS *pparams, VARIANT *pvarResult, EXCEPINFO *pexcepinfo, UINT *puArgErr)
{
	(void)_this; (void)ptinfo; (void)dispidMember; (void)wFlags; (void)pparams; (void)pvarResult; (void)pexcepinfo; (void)puArgErr;
	return E_NOTIMPL;
}
HRESULT WINAPI DispCallFunc(void *pvInstance, ULONG_PTR oVft, CALLCONV cc, VARTYPE vtReturn, UINT cActuals, VARTYPE *prgvt, VARIANTARG **prgpvarg, VARIANT *pvargResult)
{
	(void)pvInstance; (void)oVft; (void)cc; (void)vtReturn; (void)cActuals; (void)prgvt; (void)prgpvarg; (void)pvargResult;
	return E_NOTIMPL;
}
HRESULT WINAPI CreateDispTypeInfo(INTERFACEDATA *pidata, LCID lcid, ITypeInfo **pptinfo) { (void)pidata; (void)lcid; if (pptinfo) *pptinfo = NULL; return E_NOTIMPL; }
HRESULT WINAPI CreateStdDispatch(IUnknown *punkOuter, void *pvThis, ITypeInfo *ptinfo, IUnknown **ppunkStdDisp) { (void)punkOuter; (void)pvThis; (void)ptinfo; if (ppunkStdDisp) *ppunkStdDisp = NULL; return E_NOTIMPL; }
HRESULT WINAPI RegisterActiveObject(IUnknown *punk, REFCLSID rclsid, DWORD dwFlags, DWORD *pdwRegister) { (void)punk; (void)rclsid; (void)dwFlags; if (pdwRegister) *pdwRegister = 0; return E_NOTIMPL; }
HRESULT WINAPI RevokeActiveObject(DWORD dwRegister, void *pvReserved) { (void)dwRegister; (void)pvReserved; return E_NOTIMPL; }
HRESULT WINAPI GetActiveObject(REFCLSID rclsid, void *pvReserved, IUnknown **ppunk) { (void)rclsid; (void)pvReserved; if (ppunk) *ppunk = NULL; return MK_E_UNAVAILABLE; }

HRESULT WINAPI LoadTypeLib(const OLECHAR *szFile, ITypeLib **pptlib) { (void)szFile; if (pptlib) *pptlib = NULL; return TYPE_E_CANTLOADLIBRARY; }
HRESULT WINAPI LoadTypeLibEx(LPCOLESTR szFile, REGKIND regkind, ITypeLib **pptlib) { (void)szFile; (void)regkind; if (pptlib) *pptlib = NULL; return TYPE_E_CANTLOADLIBRARY; }
HRESULT WINAPI LoadRegTypeLib(REFGUID rguid, WORD wVerMajor, WORD wVerMinor, LCID lcid, ITypeLib **pptlib) { (void)rguid; (void)wVerMajor; (void)wVerMinor; (void)lcid; if (pptlib) *pptlib = NULL; return TYPE_E_LIBNOTREGISTERED; }
HRESULT WINAPI RegisterTypeLib(ITypeLib *ptlib, OLECHAR *szFullPath, OLECHAR *szHelpDir) { (void)ptlib; (void)szFullPath; (void)szHelpDir; return E_NOTIMPL; }
HRESULT WINAPI UnRegisterTypeLib(REFGUID libID, WORD wVerMajor, WORD wVerMinor, LCID lcid, SYSKIND syskind) { (void)libID; (void)wVerMajor; (void)wVerMinor; (void)lcid; (void)syskind; return E_NOTIMPL; }
ULONG WINAPI LHashValOfNameSys(SYSKIND syskind, LCID lcid, const OLECHAR *szName) { (void)syskind; (void)lcid; (void)szName; return 0; }
ULONG WINAPI LHashValOfNameSysA(SYSKIND syskind, LCID lcid, LPCSTR szName) { (void)syskind; (void)lcid; (void)szName; return 0; }

HRESULT WINAPI OleCreatePropertyFrame(HWND a, UINT b, UINT c, LPCOLESTR d, ULONG e, LPUNKNOWN *f, ULONG g, LPCLSID h, LCID i, DWORD j, LPVOID k)
{ (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; (void)h; (void)i; (void)j; (void)k; return E_NOTIMPL; }
HRESULT WINAPI OleCreatePropertyFrameIndirect(LPOCPFIPARAMS p) { (void)p; return E_NOTIMPL; }
HRESULT WINAPI OleLoadPicture(LPSTREAM a, LONG b, BOOL c, REFIID d, LPVOID *e) { (void)a; (void)b; (void)c; (void)d; if (e) *e = NULL; return E_NOTIMPL; }
HRESULT WINAPI OleLoadPictureEx(LPSTREAM a, LONG b, BOOL c, REFIID d, DWORD e, DWORD f, DWORD g, LPVOID *h) { (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; if (h) *h = NULL; return E_NOTIMPL; }
HRESULT WINAPI OleLoadPictureFile(VARIANT a, LPDISPATCH *b) { (void)a; if (b) *b = NULL; return E_NOTIMPL; }
HRESULT WINAPI OleLoadPictureFileEx(VARIANT a, DWORD b, DWORD c, DWORD d, LPDISPATCH *e) { (void)a; (void)b; (void)c; (void)d; if (e) *e = NULL; return E_NOTIMPL; }
HRESULT WINAPI OleLoadPicturePath(LPOLESTR a, LPUNKNOWN b, DWORD c, OLE_COLOR d, REFIID e, LPVOID *f) { (void)a; (void)b; (void)c; (void)d; (void)e; if (f) *f = NULL; return E_NOTIMPL; }
HRESULT WINAPI OleCreatePictureIndirect(LPPICTDESC a, REFIID b, BOOL c, LPVOID *d) { (void)a; (void)b; (void)c; if (d) *d = NULL; return E_NOTIMPL; }
HRESULT WINAPI OleCreateFontIndirect(LPFONTDESC a, REFIID b, LPVOID *c) { (void)a; (void)b; if (c) *c = NULL; return E_NOTIMPL; }

ULONG WINAPI BSTR_UserSize(ULONG *a, ULONG b, BSTR *c) { (void)a; (void)c; return b; }
BYTE * WINAPI BSTR_UserMarshal(ULONG *a, BYTE *b, BSTR *c) { (void)a; (void)c; return b; }
BYTE * WINAPI BSTR_UserUnmarshal(ULONG *a, BYTE *b, BSTR *c) { (void)a; (void)c; return b; }
void WINAPI BSTR_UserFree(ULONG *a, BSTR *b) { (void)a; (void)b; }
ULONG WINAPI VARIANT_UserSize(ULONG *a, ULONG b, VARIANT *c) { (void)a; (void)c; return b; }
BYTE * WINAPI VARIANT_UserMarshal(ULONG *a, BYTE *b, VARIANT *c) { (void)a; (void)c; return b; }
BYTE * WINAPI VARIANT_UserUnmarshal(ULONG *a, BYTE *b, VARIANT *c) { (void)a; (void)c; return b; }
void WINAPI VARIANT_UserFree(ULONG *a, VARIANT *b) { (void)a; (void)b; }
ULONG WINAPI LPSAFEARRAY_UserSize(ULONG *a, ULONG b, LPSAFEARRAY *c) { (void)a; (void)c; return b; }
BYTE * WINAPI LPSAFEARRAY_UserMarshal(ULONG *a, BYTE *b, LPSAFEARRAY *c) { (void)a; (void)c; return b; }
BYTE * WINAPI LPSAFEARRAY_UserUnmarshal(ULONG *a, BYTE *b, LPSAFEARRAY *c) { (void)a; (void)c; return b; }
void WINAPI LPSAFEARRAY_UserFree(ULONG *a, LPSAFEARRAY *b) { (void)a; (void)b; }
