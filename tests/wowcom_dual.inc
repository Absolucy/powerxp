/* Dual-interface (PSOAInterface) + VT_RECORD / SAFEARRAY(VT_RECORD) cross-arch test. */
#include <stddef.h>

static const GUID wow_lib_id = WOWCOM_TLB_LIBID;
static const GUID wow_record_id = WOWCOM_RECORD_GUID;
static const IID wow_dual_id = WOWCOM_DUAL_IID;
static const CLSID wow_psoa_clsid = { 0x00020424, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static DWORD wow_dual_stage;

typedef struct WOW_RECORD {
	LONG id;
	double score;
	BSTR name;
	VARIANT extra;
} WOW_RECORD;

typedef char wow_record_size_ok[sizeof(WOW_RECORD) == 40 ? 1 : -1];
typedef char wow_record_score_ok[__builtin_offsetof(WOW_RECORD, score) == 8 ? 1 : -1];
typedef char wow_record_name_ok[__builtin_offsetof(WOW_RECORD, name) == 16 ? 1 : -1];
typedef char wow_record_extra_ok[__builtin_offsetof(WOW_RECORD, extra) == 24 ? 1 : -1];

typedef struct IWowDual IWowDual;
typedef struct IWowDualVtbl {
	HRESULT (WINAPI *QueryInterface)(IWowDual *self, REFIID iid, void **out);
	ULONG (WINAPI *AddRef)(IWowDual *self);
	ULONG (WINAPI *Release)(IWowDual *self);
	HRESULT (WINAPI *GetTypeInfoCount)(IWowDual *self, UINT *pctinfo);
	HRESULT (WINAPI *GetTypeInfo)(IWowDual *self, UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo);
	HRESULT (WINAPI *GetIDsOfNames)(IWowDual *self, REFIID riid, LPOLESTR *rgszNames,
		UINT cNames, LCID lcid, DISPID *rgDispId);
	HRESULT (WINAPI *Invoke)(IWowDual *self, DISPID dispIdMember, REFIID riid, LCID lcid,
		WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr);
	HRESULT (WINAPI *Compute)(IWowDual *self, LONG a, double b, float c, CY cy,
		VARIANT v, BSTR s, double *result);
	HRESULT (WINAPI *EchoRecord)(IWowDual *self, WOW_RECORD *inRec, WOW_RECORD *ioRec, VARIANT *outVar);
	HRESULT (WINAPI *EchoRecordArray)(IWowDual *self, VARIANT inRecVar, VARIANT *ioRecRef,
		SAFEARRAY *inArr, SAFEARRAY **outArr);
} IWowDualVtbl;

struct IWowDual {
	const IWowDualVtbl *lpVtbl;
};

static void WowRecordClear(WOW_RECORD *rec)
{
	if (rec->name) {
		SysFreeString(rec->name);
		rec->name = NULL;
	}
	VariantClear(&rec->extra);
}

static HRESULT WowRecordSet(WOW_RECORD *rec, LONG id, double score, LPCWSTR name,
	VARTYPE extra_vt, LONG extra_i4, double extra_r8, LPCWSTR extra_str)
{
	ZeroMemory(rec, sizeof(*rec));
	VariantInit(&rec->extra);
	rec->id = id;
	rec->score = score;
	if (name) {
		rec->name = SysAllocString(name);
		if (!rec->name)
			return E_OUTOFMEMORY;
	}
	V_VT(&rec->extra) = extra_vt;
	if (extra_vt == VT_I4) {
		V_I4(&rec->extra) = extra_i4;
	} else if (extra_vt == VT_R8) {
		V_R8(&rec->extra) = extra_r8;
	} else if (extra_vt == VT_BSTR) {
		V_BSTR(&rec->extra) = SysAllocString(extra_str);
		if (!V_BSTR(&rec->extra)) {
			WowRecordClear(rec);
			return E_OUTOFMEMORY;
		}
	}
	return S_OK;
}

static BOOL WowRecordCheck(const WOW_RECORD *rec, LONG id, double score, LPCWSTR name,
	VARTYPE extra_vt, LONG extra_i4, double extra_r8, LPCWSTR extra_str)
{
	if (!rec || rec->id != id || rec->score != score || !WowWideEqual(rec->name, name))
		return FALSE;
	if (V_VT(&rec->extra) != extra_vt)
		return FALSE;
	if (extra_vt == VT_I4)
		return V_I4(&rec->extra) == extra_i4;
	if (extra_vt == VT_R8)
		return V_R8(&rec->extra) == extra_r8;
	if (extra_vt == VT_BSTR)
		return WowWideEqual(V_BSTR(&rec->extra), extra_str);
	return TRUE;
}

typedef struct WOW_DUAL {
	IWowDual iface;
	volatile LONG refs;
} WOW_DUAL;

static ULONG WINAPI WowDualAddRef(IWowDual *self)
{
	return InterlockedIncrement(&((WOW_DUAL *)self)->refs);
}

static ULONG WINAPI WowDualRelease(IWowDual *self)
{
	WOW_DUAL *obj = (WOW_DUAL *)self;
	LONG count = InterlockedDecrement(&obj->refs);
	if (!count)
		LocalFree(obj);
	return count;
}

static HRESULT WINAPI WowDualQuery(IWowDual *self, REFIID iid, void **out)
{
	if (!out)
		return E_POINTER;
	*out = NULL;
	if (!WowGuidEqual(iid, &unknown_id) && !WowGuidEqual(iid, &wow_dispatch_id) &&
		!WowGuidEqual(iid, &wow_dual_id))
		return E_NOINTERFACE;
	*out = self;
	WowDualAddRef(self);
	return S_OK;
}

static HRESULT WINAPI WowDualGetTypeInfoCount(IWowDual *self, UINT *pctinfo)
{
	(void)self;
	if (!pctinfo)
		return E_POINTER;
	*pctinfo = 0;
	return S_OK;
}

static HRESULT WINAPI WowDualGetTypeInfo(IWowDual *self, UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo)
{
	(void)self; (void)iTInfo; (void)lcid;
	if (ppTInfo)
		*ppTInfo = NULL;
	return DISP_E_BADINDEX;
}

static HRESULT WINAPI WowDualGetIDsOfNames(IWowDual *self, REFIID riid, LPOLESTR *rgszNames,
	UINT cNames, LCID lcid, DISPID *rgDispId)
{
	UINT i;
	HRESULT hr = S_OK;
	(void)self; (void)lcid;
	if (!WowGuidEqual(riid, &wow_guid_null))
		return DISP_E_UNKNOWNINTERFACE;
	for (i = 0; i < cNames; ++i) {
		if (WowWideEqual(rgszNames[i], L"Compute"))
			rgDispId[i] = 1;
		else if (WowWideEqual(rgszNames[i], L"MutateRecordByRef"))
			rgDispId[i] = 4;
		else {
			rgDispId[i] = DISPID_UNKNOWN;
			hr = DISP_E_UNKNOWNNAME;
		}
	}
	return hr;
}

static HRESULT WINAPI WowDualCompute(IWowDual *self, LONG a, double b, float c, CY cy,
	VARIANT v, BSTR s, double *result)
{
	(void)self;
	if (!result || !s || V_VT(&v) != VT_I4)
		return E_INVALIDARG;
	*result = (double)a + b + (double)c + ((double)cy.int64 / 10000.0) +
		(double)V_I4(&v) + (double)SysStringLen(s);
	return S_OK;
}

static HRESULT WINAPI WowDualEchoRecord(IWowDual *self, WOW_RECORD *inRec, WOW_RECORD *ioRec,
	VARIANT *outVar)
{
	IRecordInfo *ri = NULL;
	WOW_RECORD *out_rec = NULL;
	HRESULT hr;
	(void)self;
	if (!inRec || !ioRec || !outVar)
		return E_POINTER;
	if (!WowRecordCheck(inRec, 10, 1.5, L"in-rec", VT_BSTR, 0, 0.0, L"in-extra"))
		return E_FAIL;
	if (!WowRecordCheck(ioRec, 20, -2.5, L"io-before", VT_I4, 7, 0.0, NULL))
		return E_FAIL;

	WowRecordClear(ioRec);
	hr = WowRecordSet(ioRec, 21, 9.25, L"io-after", VT_BSTR, 0, 0.0, L"io-extra");
	if (FAILED(hr))
		return hr;

	hr = GetRecordInfoFromGuids(&wow_lib_id, 1, 0, 0, &wow_record_id, &ri);
	if (FAILED(hr))
		return hr;
	out_rec = (WOW_RECORD *)IRecordInfo_RecordCreate(ri);
	if (!out_rec) {
		IRecordInfo_Release(ri);
		return E_OUTOFMEMORY;
	}
	hr = WowRecordSet(out_rec, 30, 3.75, L"out-rec", VT_R8, 0, -4.5, NULL);
	if (FAILED(hr)) {
		IRecordInfo_RecordDestroy(ri, out_rec);
		IRecordInfo_Release(ri);
		return hr;
	}
	VariantInit(outVar);
	V_VT(outVar) = VT_RECORD;
	V_RECORD(outVar) = out_rec;
	V_RECORDINFO(outVar) = ri;
	return S_OK;
}

static HRESULT WINAPI WowDualEchoRecordArray(IWowDual *self, VARIANT inRecVar, VARIANT *ioRecRef,
	SAFEARRAY *inArr, SAFEARRAY **outArr)
{
	IRecordInfo *ri = NULL, *in_ri = NULL;
	WOW_RECORD *in_data, *out_data, *ref_rec;
	SAFEARRAY *sa_out = NULL;
	SAFEARRAYBOUND b;
	GUID g;
	HRESULT hr;
	(void)self;
	if (!ioRecRef || !inArr || !outArr)
		return E_POINTER;
	*outArr = NULL;

	if (V_VT(&inRecVar) != VT_RECORD || !V_RECORD(&inRecVar) || !V_RECORDINFO(&inRecVar))
		return E_FAIL;
	if (FAILED(IRecordInfo_GetGuid(V_RECORDINFO(&inRecVar), &g)) || !WowGuidEqual(&g, &wow_record_id))
		return E_FAIL;
	if (!WowRecordCheck((const WOW_RECORD *)V_RECORD(&inRecVar), 40, 4.5, L"var-in", VT_I4, 99, 0.0, NULL))
		return E_FAIL;

	if (V_VT(ioRecRef) != (VT_BYREF | VT_RECORD) || !V_RECORD(ioRecRef) || !V_RECORDINFO(ioRecRef))
		return E_FAIL;
	ref_rec = (WOW_RECORD *)V_RECORD(ioRecRef);
	if (!WowRecordCheck(ref_rec, 50, -5.25, L"ref-before", VT_I4, 1, 0.0, NULL))
		return E_FAIL;

	if (FAILED(SafeArrayGetRecordInfo(inArr, &in_ri)) || !in_ri)
		return E_FAIL;
	hr = IRecordInfo_GetGuid(in_ri, &g);
	IRecordInfo_Release(in_ri);
	if (FAILED(hr) || !WowGuidEqual(&g, &wow_record_id))
		return E_FAIL;
	if (FAILED(SafeArrayAccessData(inArr, (void **)&in_data)))
		return E_FAIL;
	hr = (WowRecordCheck(&in_data[0], 60, 6.25, L"arr-0", VT_BSTR, 0, 0.0, L"e0") &&
		WowRecordCheck(&in_data[1], 61, -6.5, L"arr-1", VT_I4, 610, 0.0, NULL)) ? S_OK : E_FAIL;
	SafeArrayUnaccessData(inArr);
	if (FAILED(hr))
		return hr;

	WowRecordClear(ref_rec);
	hr = WowRecordSet(ref_rec, 51, 5.75, L"ref-after", VT_BSTR, 0, 0.0, L"ref-extra");
	if (FAILED(hr))
		return hr;

	hr = GetRecordInfoFromGuids(&wow_lib_id, 1, 0, 0, &wow_record_id, &ri);
	if (FAILED(hr))
		return hr;
	b.lLbound = 0;
	b.cElements = 2;
	sa_out = SafeArrayCreateEx(VT_RECORD, 1, &b, ri);
	IRecordInfo_Release(ri);
	if (!sa_out)
		return E_OUTOFMEMORY;
	if (FAILED(SafeArrayAccessData(sa_out, (void **)&out_data))) {
		SafeArrayDestroy(sa_out);
		return E_FAIL;
	}
	hr = WowRecordSet(&out_data[0], 70, 7.5, L"out-0", VT_R8, 0, 1.25, NULL);
	if (SUCCEEDED(hr))
		hr = WowRecordSet(&out_data[1], 71, -7.25, L"out-1", VT_BSTR, 0, 0.0, L"o1");
	SafeArrayUnaccessData(sa_out);
	if (FAILED(hr)) {
		SafeArrayDestroy(sa_out);
		return hr;
	}
	*outArr = sa_out;
	return S_OK;
}

static HRESULT WINAPI WowDualInvoke(IWowDual *self, DISPID dispIdMember, REFIID riid, LCID lcid,
	WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr)
{
	(void)lcid; (void)wFlags; (void)pExcepInfo; (void)puArgErr;
	if (!WowGuidEqual(riid, &wow_guid_null))
		return DISP_E_UNKNOWNINTERFACE;
	if (!pDispParams)
		return E_INVALIDARG;
	if (dispIdMember == 1) {
		double out = 0.0;
		HRESULT hr;
		VARIANT *a;
		if (pDispParams->cArgs != 6)
			return DISP_E_BADPARAMCOUNT;
		a = pDispParams->rgvarg;
		if (V_VT(&a[5]) != VT_I4 || V_VT(&a[4]) != VT_R8 || V_VT(&a[3]) != VT_R4 ||
			V_VT(&a[2]) != VT_CY || V_VT(&a[0]) != VT_BSTR)
			return DISP_E_TYPEMISMATCH;
		hr = WowDualCompute(self, V_I4(&a[5]), V_R8(&a[4]), V_R4(&a[3]), V_CY(&a[2]),
			a[1], V_BSTR(&a[0]), &out);
		if (SUCCEEDED(hr) && pVarResult) {
			VariantInit(pVarResult);
			V_VT(pVarResult) = VT_R8;
			V_R8(pVarResult) = out;
		}
		return hr;
	}
	if (dispIdMember == 4) {
		WOW_RECORD *rec;
		if (pDispParams->cArgs != 1)
			return DISP_E_BADPARAMCOUNT;
		if (V_VT(&pDispParams->rgvarg[0]) != (VT_BYREF | VT_RECORD) ||
			!V_RECORD(&pDispParams->rgvarg[0]) || !V_RECORDINFO(&pDispParams->rgvarg[0]))
			return DISP_E_TYPEMISMATCH;
		rec = (WOW_RECORD *)V_RECORD(&pDispParams->rgvarg[0]);
		if (rec->id != 51)
			return E_FAIL;
		rec->id = 52;
		if (rec->name)
			SysFreeString(rec->name);
		rec->name = SysAllocString(L"disp-byref-rec");
		return rec->name ? S_OK : E_OUTOFMEMORY;
	}
	return DISP_E_MEMBERNOTFOUND;
}

static const IWowDualVtbl wow_dual_vtable = {
	WowDualQuery, WowDualAddRef, WowDualRelease,
	WowDualGetTypeInfoCount, WowDualGetTypeInfo,
	WowDualGetIDsOfNames, WowDualInvoke,
	WowDualCompute, WowDualEchoRecord, WowDualEchoRecordArray
};

static HRESULT WowDualCreate(REFIID iid, void **out)
{
	WOW_DUAL *obj = (WOW_DUAL *)LocalAlloc(LPTR, sizeof(*obj));
	HRESULT hr;
	if (!obj)
		return E_OUTOFMEMORY;
	obj->iface.lpVtbl = &wow_dual_vtable;
	obj->refs = 1;
	hr = WowDualQuery(&obj->iface, iid, out);
	WowDualRelease(&obj->iface);
	return hr;
}

static HRESULT WowDualRoundtrip(REFCLSID clsid)
{
	CLSID proxy;
	IRecordInfo *ri = NULL, *out_ri = NULL;
	IWowDual *dual = NULL;
	ULONG rec_size = 0;
	CY cy;
	VARIANT v_arg, out_var, in_rec_var, io_rec_ref, disp_args[6], disp_res;
	BSTR s_arg = NULL;
	double comp_out = 0.0;
	LPOLESTR name;
	DISPID dispid = DISPID_UNKNOWN;
	DISPPARAMS dp;
	WOW_RECORD in_rec, io_rec, *var_in_rec = NULL, ref_rec, *arr_data;
	SAFEARRAY *in_arr = NULL, *out_arr = NULL;
	SAFEARRAYBOUND b;
	GUID g;
	HRESULT hr;
	UINT i;

	ZeroMemory(&in_rec, sizeof(in_rec));
	ZeroMemory(&io_rec, sizeof(io_rec));
	ZeroMemory(&ref_rec, sizeof(ref_rec));
	VariantInit(&v_arg);
	VariantInit(&out_var);
	VariantInit(&in_rec_var);
	VariantInit(&io_rec_ref);
	VariantInit(&disp_res);
	for (i = 0; i < 6; ++i)
		VariantInit(&disp_args[i]);

	wow_dual_stage = 1;
	hr = CoGetPSClsid(&wow_dual_id, &proxy);
	if (FAILED(hr) || !WowGuidEqual(&proxy, &wow_psoa_clsid))
		return FAILED(hr) ? hr : E_UNEXPECTED;

	wow_dual_stage = 2;
	hr = GetRecordInfoFromGuids(&wow_lib_id, 1, 0, 0, &wow_record_id, &ri);
	if (FAILED(hr) || !ri)
		return FAILED(hr) ? hr : E_UNEXPECTED;
	hr = IRecordInfo_GetSize(ri, &rec_size);
	if (FAILED(hr) || rec_size != sizeof(WOW_RECORD)) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}

	wow_dual_stage = 3;
	hr = CoCreateInstance(clsid, NULL, CLSCTX_LOCAL_SERVER, &wow_dual_id, (void **)&dual);
	if (FAILED(hr) || !dual) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}

	/* Stage 4: direct typelib-marshaled dual vtable call with mixed float/double/CY/VARIANT/BSTR. */
	wow_dual_stage = 4;
	cy.int64 = 100000LL;
	V_VT(&v_arg) = VT_I4;
	V_I4(&v_arg) = 33;
	s_arg = SysAllocString(L"dual-ok");
	if (!s_arg) { hr = E_OUTOFMEMORY; goto done; }
	hr = dual->lpVtbl->Compute(dual, -7, 2.5, 1.25f, cy, v_arg, s_arg, &comp_out);
	if (FAILED(hr) || comp_out != 46.75) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}

	/* Stage 5: IDispatch delegation through the dual proxy (CStdProxyBuffer2/CStdStubBuffer2). */
	wow_dual_stage = 5;
	name = (LPOLESTR)L"Compute";
	hr = dual->lpVtbl->GetIDsOfNames(dual, &wow_guid_null, &name, 1, 0, &dispid);
	if (FAILED(hr) || dispid != 1) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}
	V_VT(&disp_args[5]) = VT_I4;   V_I4(&disp_args[5]) = -7;
	V_VT(&disp_args[4]) = VT_R8;   V_R8(&disp_args[4]) = 2.5;
	V_VT(&disp_args[3]) = VT_R4;   V_R4(&disp_args[3]) = 1.25f;
	V_VT(&disp_args[2]) = VT_CY;   V_CY(&disp_args[2]) = cy;
	V_VT(&disp_args[1]) = VT_I4;   V_I4(&disp_args[1]) = 33;
	V_VT(&disp_args[0]) = VT_BSTR; V_BSTR(&disp_args[0]) = s_arg;
	dp.rgvarg = disp_args;
	dp.rgdispidNamedArgs = NULL;
	dp.cArgs = 6;
	dp.cNamedArgs = 0;
	hr = dual->lpVtbl->Invoke(dual, dispid, &wow_guid_null, 0, DISPATCH_METHOD,
		&dp, &disp_res, NULL, NULL);
	V_VT(&disp_args[0]) = VT_EMPTY;
	if (FAILED(hr) || V_VT(&disp_res) != VT_R8 || V_R8(&disp_res) != 46.75) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}

	/* Stage 6: direct UDT pointer parameters + VT_RECORD return value. */
	wow_dual_stage = 6;
	hr = WowRecordSet(&in_rec, 10, 1.5, L"in-rec", VT_BSTR, 0, 0.0, L"in-extra");
	if (SUCCEEDED(hr))
		hr = WowRecordSet(&io_rec, 20, -2.5, L"io-before", VT_I4, 7, 0.0, NULL);
	if (FAILED(hr))
		goto done;
	hr = dual->lpVtbl->EchoRecord(dual, &in_rec, &io_rec, &out_var);
	if (FAILED(hr))
		goto done;
	if (!WowRecordCheck(&io_rec, 21, 9.25, L"io-after", VT_BSTR, 0, 0.0, L"io-extra") ||
		V_VT(&out_var) != VT_RECORD || !V_RECORD(&out_var) || !V_RECORDINFO(&out_var) ||
		FAILED(IRecordInfo_GetGuid(V_RECORDINFO(&out_var), &g)) || !WowGuidEqual(&g, &wow_record_id) ||
		!WowRecordCheck((const WOW_RECORD *)V_RECORD(&out_var), 30, 3.75, L"out-rec", VT_R8, 0, -4.5, NULL)) {
		hr = E_UNEXPECTED;
		goto done;
	}

	/* Stage 7: VARIANT(VT_RECORD), VARIANT(VT_BYREF|VT_RECORD), and SAFEARRAY(VT_RECORD). */
	wow_dual_stage = 7;
	var_in_rec = (WOW_RECORD *)IRecordInfo_RecordCreate(ri);
	if (!var_in_rec) { hr = E_OUTOFMEMORY; goto done; }
	hr = WowRecordSet(var_in_rec, 40, 4.5, L"var-in", VT_I4, 99, 0.0, NULL);
	if (FAILED(hr)) {
		IRecordInfo_RecordDestroy(ri, var_in_rec);
		goto done;
	}
	V_VT(&in_rec_var) = VT_RECORD;
	V_RECORD(&in_rec_var) = var_in_rec;
	V_RECORDINFO(&in_rec_var) = ri;
	IRecordInfo_AddRef(ri);

	hr = WowRecordSet(&ref_rec, 50, -5.25, L"ref-before", VT_I4, 1, 0.0, NULL);
	if (FAILED(hr))
		goto done;
	V_VT(&io_rec_ref) = VT_BYREF | VT_RECORD;
	V_RECORD(&io_rec_ref) = &ref_rec;
	V_RECORDINFO(&io_rec_ref) = ri;
	IRecordInfo_AddRef(ri);

	b.lLbound = 0;
	b.cElements = 2;
	in_arr = SafeArrayCreateEx(VT_RECORD, 1, &b, ri);
	if (!in_arr) { hr = E_OUTOFMEMORY; goto done; }
	if (FAILED(SafeArrayAccessData(in_arr, (void **)&arr_data))) { hr = E_FAIL; goto done; }
	hr = WowRecordSet(&arr_data[0], 60, 6.25, L"arr-0", VT_BSTR, 0, 0.0, L"e0");
	if (SUCCEEDED(hr))
		hr = WowRecordSet(&arr_data[1], 61, -6.5, L"arr-1", VT_I4, 610, 0.0, NULL);
	SafeArrayUnaccessData(in_arr);
	if (FAILED(hr))
		goto done;

	hr = dual->lpVtbl->EchoRecordArray(dual, in_rec_var, &io_rec_ref, in_arr, &out_arr);
	if (FAILED(hr))
		goto done;
	if (!WowRecordCheck(&ref_rec, 51, 5.75, L"ref-after", VT_BSTR, 0, 0.0, L"ref-extra") || !out_arr) {
		hr = E_UNEXPECTED;
		goto done;
	}
	if (FAILED(SafeArrayGetRecordInfo(out_arr, &out_ri)) || !out_ri ||
		FAILED(IRecordInfo_GetGuid(out_ri, &g)) || !WowGuidEqual(&g, &wow_record_id)) {
		hr = E_UNEXPECTED;
		goto done;
	}
	if (FAILED(SafeArrayAccessData(out_arr, (void **)&arr_data))) { hr = E_UNEXPECTED; goto done; }
	if (!WowRecordCheck(&arr_data[0], 70, 7.5, L"out-0", VT_R8, 0, 1.25, NULL) ||
		!WowRecordCheck(&arr_data[1], 71, -7.25, L"out-1", VT_BSTR, 0, 0.0, L"o1"))
		hr = E_UNEXPECTED;
	SafeArrayUnaccessData(out_arr);
	if (FAILED(hr))
		goto done;

	/* Stage 8: VT_BYREF | VT_RECORD through IDispatch::Invoke (rgVarRef path). */
	wow_dual_stage = 8;
	dp.rgvarg = &io_rec_ref;
	dp.rgdispidNamedArgs = NULL;
	dp.cArgs = 1;
	dp.cNamedArgs = 0;
	hr = dual->lpVtbl->Invoke(dual, 4, &wow_guid_null, 0, DISPATCH_METHOD,
		&dp, NULL, NULL, NULL);
	if (SUCCEEDED(hr) && (ref_rec.id != 52 || !WowWideEqual(ref_rec.name, L"disp-byref-rec")))
		hr = E_UNEXPECTED;

done:
	if (V_VT(&io_rec_ref) == (VT_BYREF | VT_RECORD) && V_RECORDINFO(&io_rec_ref))
		IRecordInfo_Release(V_RECORDINFO(&io_rec_ref));
	if (out_ri) IRecordInfo_Release(out_ri);
	if (out_arr) SafeArrayDestroy(out_arr);
	if (in_arr) SafeArrayDestroy(in_arr);
	VariantClear(&in_rec_var);
	VariantClear(&out_var);
	VariantClear(&disp_res);
	WowRecordClear(&ref_rec);
	WowRecordClear(&io_rec);
	WowRecordClear(&in_rec);
	if (s_arg) SysFreeString(s_arg);
	if (dual) dual->lpVtbl->Release(dual);
	if (ri) IRecordInfo_Release(ri);
	return hr;
}
