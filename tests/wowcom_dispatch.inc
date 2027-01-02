/* Compiled into both x86 and PowerPC test binaries to exercise cross-arch Automation. */
static const IID wow_dispatch_id = { 0x00020400, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static const IID wow_enum_variant_id = { 0x00020404, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static const IID wow_guid_null = { 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } };
static DWORD wow_dispatch_stage;

enum {
	WOW_DISPID_SCALARS = 1,
	WOW_DISPID_BSTR = 2,
	WOW_DISPID_SAFEARRAY = 3,
	WOW_DISPID_BYREF = 4,
	WOW_DISPID_PROP = 5,
	WOW_DISPID_NULL_OUTS = 6,
	WOW_DISPID_THROW = 7,
	WOW_DISPID_ARGERR = 8,
	WOW_DISPID_GET_TAG = 9
};

static BOOL WowWideEqual(LPCWSTR a, LPCWSTR b)
{
	if (!a || !b)
		return a == b;
	while (*a && *a == *b) {
		++a;
		++b;
	}
	return *a == *b;
}

static BOOL WowBytesEqual(const BYTE *a, const BYTE *b, ULONG n)
{
	ULONG i;
	for (i = 0; i < n; ++i)
		if (a[i] != b[i])
			return FALSE;
	return TRUE;
}

static void WowSetDecimal(VARIANT *v, BYTE scale, BYTE sign, ULONG hi, ULONGLONG lo)
{
	VariantInit(v);
	V_VT(v) = VT_DECIMAL;
	V_DECIMAL(v).scale = scale;
	V_DECIMAL(v).sign = sign;
	V_DECIMAL(v).Hi32 = hi;
	V_DECIMAL(v).Lo64 = lo;
}

static BOOL WowCheckDecimal(const DECIMAL *d, BYTE scale, BYTE sign, ULONG hi, ULONGLONG lo)
{
	return d->scale == scale && d->sign == sign && d->Hi32 == hi && d->Lo64 == lo;
}

typedef struct WOW_ENUM_VARIANT {
	IEnumVARIANT iface;
	volatile LONG refs;
	ULONG index;
} WOW_ENUM_VARIANT;

static HRESULT WowEnumCreate(ULONG start_index, REFIID iid, void **out);

static ULONG WINAPI WowEnumAddRef(IEnumVARIANT *self)
{
	return InterlockedIncrement(&((WOW_ENUM_VARIANT *)self)->refs);
}

static ULONG WINAPI WowEnumRelease(IEnumVARIANT *self)
{
	WOW_ENUM_VARIANT *ev = (WOW_ENUM_VARIANT *)self;
	LONG count = InterlockedDecrement(&ev->refs);
	if (!count)
		LocalFree(ev);
	return count;
}

static HRESULT WINAPI WowEnumQuery(IEnumVARIANT *self, REFIID iid, void **out)
{
	if (!out)
		return E_POINTER;
	*out = NULL;
	if (!WowGuidEqual(iid, &unknown_id) && !WowGuidEqual(iid, &wow_enum_variant_id))
		return E_NOINTERFACE;
	*out = self;
	WowEnumAddRef(self);
	return S_OK;
}

static HRESULT WINAPI WowEnumNext(IEnumVARIANT *self, ULONG celt, VARIANT *rgVar, ULONG *pCeltFetched)
{
	WOW_ENUM_VARIANT *ev = (WOW_ENUM_VARIANT *)self;
	ULONG fetched = 0;
	if (!rgVar && celt)
		return E_POINTER;
	if (pCeltFetched)
		*pCeltFetched = 0;
	while (fetched < celt && ev->index < 3) {
		VARIANT *dst = &rgVar[fetched];
		VariantInit(dst);
		if (ev->index == 0) {
			V_VT(dst) = VT_I4;
			V_I4(dst) = 101;
		} else if (ev->index == 1) {
			V_VT(dst) = VT_BSTR;
			V_BSTR(dst) = SysAllocString(L"enum-mid");
			if (!V_BSTR(dst))
				return E_OUTOFMEMORY;
		} else {
			V_VT(dst) = VT_R8;
			V_R8(dst) = 2.5;
		}
		ev->index++;
		fetched++;
	}
	if (pCeltFetched)
		*pCeltFetched = fetched;
	return fetched == celt ? S_OK : S_FALSE;
}

static HRESULT WINAPI WowEnumSkip(IEnumVARIANT *self, ULONG celt)
{
	WOW_ENUM_VARIANT *ev = (WOW_ENUM_VARIANT *)self;
	if (celt > 3 - ev->index) {
		ev->index = 3;
		return S_FALSE;
	}
	ev->index += celt;
	return S_OK;
}

static HRESULT WINAPI WowEnumReset(IEnumVARIANT *self)
{
	((WOW_ENUM_VARIANT *)self)->index = 0;
	return S_OK;
}

static HRESULT WINAPI WowEnumClone(IEnumVARIANT *self, IEnumVARIANT **ppEnum)
{
	WOW_ENUM_VARIANT *ev = (WOW_ENUM_VARIANT *)self;
	if (!ppEnum)
		return E_POINTER;
	return WowEnumCreate(ev->index, &wow_enum_variant_id, (void **)ppEnum);
}

static IEnumVARIANTVtbl wow_enum_vtable = {
	WowEnumQuery, WowEnumAddRef, WowEnumRelease,
	WowEnumNext, WowEnumSkip, WowEnumReset, WowEnumClone
};

static HRESULT WowEnumCreate(ULONG start_index, REFIID iid, void **out)
{
	WOW_ENUM_VARIANT *ev = (WOW_ENUM_VARIANT *)LocalAlloc(LPTR, sizeof(*ev));
	HRESULT hr;
	if (!ev)
		return E_OUTOFMEMORY;
	ev->iface.lpVtbl = &wow_enum_vtable;
	ev->refs = 1;
	ev->index = start_index;
	hr = WowEnumQuery(&ev->iface, iid, out);
	WowEnumRelease(&ev->iface);
	return hr;
}

typedef struct WOW_DISPATCH {
	IDispatch iface;
	volatile LONG refs;
	LONG tag;
	BSTR prop_text;
	LONG null_outs_seen;
} WOW_DISPATCH;

static HRESULT WowDispatchCreateTag(LONG tag, REFIID iid, void **out);

static HRESULT WINAPI WowDeferredFillIn(EXCEPINFO *ex)
{
	ex->wCode = 1001;
	ex->bstrSource = SysAllocString(L"WowSource");
	ex->bstrDescription = SysAllocString(L"Deferred exception text");
	ex->bstrHelpFile = SysAllocString(L"wow.hlp");
	ex->dwHelpContext = 0x4242;
	ex->scode = E_INVALIDARG;
	return S_OK;
}

static HRESULT WowInvokeGetTag(IDispatch *disp, LONG *tag_out)
{
	DISPPARAMS dp;
	VARIANT res;
	HRESULT hr;
	ZeroMemory(&dp, sizeof(dp));
	VariantInit(&res);
	hr = IDispatch_Invoke(disp, WOW_DISPID_GET_TAG, &wow_guid_null, 0,
		DISPATCH_METHOD, &dp, &res, NULL, NULL);
	if (FAILED(hr))
		return hr;
	if (V_VT(&res) != VT_I4) {
		VariantClear(&res);
		return E_UNEXPECTED;
	}
	*tag_out = V_I4(&res);
	return S_OK;
}

static ULONG WINAPI WowDispatchAddRef(IDispatch *self)
{
	return InterlockedIncrement(&((WOW_DISPATCH *)self)->refs);
}

static ULONG WINAPI WowDispatchRelease(IDispatch *self)
{
	WOW_DISPATCH *obj = (WOW_DISPATCH *)self;
	LONG count = InterlockedDecrement(&obj->refs);
	if (!count) {
		if (obj->prop_text)
			SysFreeString(obj->prop_text);
		LocalFree(obj);
	}
	return count;
}

static HRESULT WINAPI WowDispatchQuery(IDispatch *self, REFIID iid, void **out)
{
	if (!out)
		return E_POINTER;
	*out = NULL;
	if (!WowGuidEqual(iid, &unknown_id) && !WowGuidEqual(iid, &wow_dispatch_id))
		return E_NOINTERFACE;
	*out = self;
	WowDispatchAddRef(self);
	return S_OK;
}

static HRESULT WINAPI WowDispatchGetTypeInfoCount(IDispatch *self, UINT *pctinfo)
{
	(void)self;
	if (!pctinfo)
		return E_POINTER;
	*pctinfo = 0;
	return S_OK;
}

static HRESULT WINAPI WowDispatchGetTypeInfo(IDispatch *self, UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo)
{
	(void)self; (void)iTInfo; (void)lcid;
	if (ppTInfo)
		*ppTInfo = NULL;
	return DISP_E_BADINDEX;
}

static HRESULT WINAPI WowDispatchGetIDsOfNames(IDispatch *self, REFIID riid, LPOLESTR *rgszNames,
	UINT cNames, LCID lcid, DISPID *rgDispId)
{
	static const struct { LPCWSTR name; DISPID id; } table[] = {
		{ L"CheckScalars", WOW_DISPID_SCALARS },
		{ L"CheckBstr", WOW_DISPID_BSTR },
		{ L"CheckSafeArray", WOW_DISPID_SAFEARRAY },
		{ L"MutateByRef", WOW_DISPID_BYREF },
		{ L"TextProp", WOW_DISPID_PROP },
		{ L"NullOuts", WOW_DISPID_NULL_OUTS },
		{ L"ThrowDeferred", WOW_DISPID_THROW },
		{ L"BadArg", WOW_DISPID_ARGERR },
		{ L"GetTag", WOW_DISPID_GET_TAG }
	};
	UINT i, j;
	HRESULT hr = S_OK;
	(void)self; (void)lcid;
	if (!WowGuidEqual(riid, &wow_guid_null))
		return DISP_E_UNKNOWNINTERFACE;
	for (i = 0; i < cNames; ++i) {
		rgDispId[i] = DISPID_UNKNOWN;
		for (j = 0; j < sizeof(table) / sizeof(table[0]); ++j) {
			if (WowWideEqual(rgszNames[i], table[j].name)) {
				rgDispId[i] = table[j].id;
				break;
			}
		}
		if (rgDispId[i] == DISPID_UNKNOWN)
			hr = DISP_E_UNKNOWNNAME;
	}
	return hr;
}

static HRESULT WowServerCheckScalars(DISPPARAMS *dp, VARIANT *res)
{
	VARIANT *a;
	if (dp->cArgs != 18)
		return DISP_E_BADPARAMCOUNT;
	/* Automation stores positional arguments in reverse order. */
	a = dp->rgvarg;
	if (V_VT(&a[17]) != VT_I1 || V_I1(&a[17]) != -42) return E_FAIL;
	if (V_VT(&a[16]) != VT_UI1 || V_UI1(&a[16]) != 0xfe) return E_FAIL;
	if (V_VT(&a[15]) != VT_I2 || V_I2(&a[15]) != -12345) return E_FAIL;
	if (V_VT(&a[14]) != VT_UI2 || V_UI2(&a[14]) != 54321) return E_FAIL;
	if (V_VT(&a[13]) != VT_I4 || V_I4(&a[13]) != -0x12345678L) return E_FAIL;
	if (V_VT(&a[12]) != VT_UI4 || V_UI4(&a[12]) != 0xfedcba98UL) return E_FAIL;
	if (V_VT(&a[11]) != VT_I8 || V_I8(&a[11]) != -0x1122334455667788LL) return E_FAIL;
	if (V_VT(&a[10]) != VT_UI8 || V_UI8(&a[10]) != 0xf0e1d2c3b4a59687ULL) return E_FAIL;
	if (V_VT(&a[9]) != VT_R4 || V_R4(&a[9]) != -3.25f) return E_FAIL;
	if (V_VT(&a[8]) != VT_R8 || V_R8(&a[8]) != 3.141592653589793) return E_FAIL;
	if (V_VT(&a[7]) != VT_CY || V_CY(&a[7]).int64 != -12345678901234LL) return E_FAIL;
	if (V_VT(&a[6]) != VT_DATE || V_DATE(&a[6]) != 37500.75) return E_FAIL;
	if (V_VT(&a[5]) != VT_BOOL || V_BOOL(&a[5]) != VARIANT_TRUE) return E_FAIL;
	if (V_VT(&a[4]) != VT_BOOL || V_BOOL(&a[4]) != VARIANT_FALSE) return E_FAIL;
	if (V_VT(&a[3]) != VT_ERROR || V_ERROR(&a[3]) != DISP_E_PARAMNOTFOUND) return E_FAIL;
	if (V_VT(&a[2]) != VT_EMPTY) return E_FAIL;
	if (V_VT(&a[1]) != VT_NULL) return E_FAIL;
	if (V_VT(&a[0]) != VT_DECIMAL ||
		!WowCheckDecimal(&V_DECIMAL(&a[0]), 4, DECIMAL_NEG, 0x12345678UL, 0x9abcdef012345678ULL))
		return E_FAIL;
	if (res)
		WowSetDecimal(res, 5, DECIMAL_NEG, 0x0badc0deUL, 0x0102030405060708ULL);
	return S_OK;
}

static HRESULT WowServerCheckBstr(DISPPARAMS *dp, VARIANT *res)
{
	static const WCHAR want_uni[] = { L'P', L'o', L'w', L'e', L'r', L'X', L'P', L'-', 0x03a9, L'-', 0x2605, 0 };
	static const BYTE want_bin[5] = { 0x01, 0x00, 0x02, 0x03, 0x7f };
	static const BYTE reply_bin[7] = { 0xde, 0xad, 0x00, 0xbe, 0xef, 0x42, 0x99 };
	VARIANT *a;
	if (dp->cArgs != 5)
		return DISP_E_BADPARAMCOUNT;
	a = dp->rgvarg;
	if (V_VT(&a[4]) != VT_BSTR || !V_BSTR(&a[4]) || !WowWideEqual(V_BSTR(&a[4]), want_uni))
		return E_FAIL;
	if (V_VT(&a[3]) != VT_BSTR || !V_BSTR(&a[3]) || SysStringLen(V_BSTR(&a[3])) != 0)
		return E_FAIL;
	if (V_VT(&a[2]) != VT_BSTR || V_BSTR(&a[2]) != NULL)
		return E_FAIL;
	if (V_VT(&a[1]) != VT_BSTR || !V_BSTR(&a[1]) || SysStringByteLen(V_BSTR(&a[1])) != 5 ||
		!WowBytesEqual((const BYTE *)V_BSTR(&a[1]), want_bin, 5))
		return E_FAIL;
	if (V_VT(&a[0]) != VT_I4 || V_I4(&a[0]) != 0x5a5aa5a5L)
		return E_FAIL;
	if (res) {
		VariantInit(res);
		V_VT(res) = VT_BSTR;
		V_BSTR(res) = SysAllocStringByteLen((LPCSTR)reply_bin, sizeof(reply_bin));
		if (!V_BSTR(res))
			return E_OUTOFMEMORY;
	}
	return S_OK;
}

static HRESULT WowVerify2DI4Array(SAFEARRAY *sa, LONG lb1, LONG ub1, LONG lb2, LONG ub2)
{
	LONG l1, u1, l2, u2, idx[2], val;
	VARTYPE vt;
	if (!sa || SafeArrayGetDim(sa) != 2)
		return E_FAIL;
	if (FAILED(SafeArrayGetVartype(sa, &vt)) || vt != VT_I4)
		return E_FAIL;
	if (FAILED(SafeArrayGetLBound(sa, 1, &l1)) || FAILED(SafeArrayGetUBound(sa, 1, &u1)))
		return E_FAIL;
	if (FAILED(SafeArrayGetLBound(sa, 2, &l2)) || FAILED(SafeArrayGetUBound(sa, 2, &u2)))
		return E_FAIL;
	if (l1 != lb1 || u1 != ub1 || l2 != lb2 || u2 != ub2)
		return E_FAIL;
	for (idx[0] = l1; idx[0] <= u1; ++idx[0]) {
		for (idx[1] = l2; idx[1] <= u2; ++idx[1]) {
			if (FAILED(SafeArrayGetElement(sa, idx, &val)))
				return E_FAIL;
			if (val != idx[0] * 100 + idx[1])
				return E_FAIL;
		}
	}
	return S_OK;
}

static SAFEARRAY *WowMake2DI4Array(LONG lb1, ULONG c1, LONG lb2, ULONG c2)
{
	SAFEARRAYBOUND bounds[2];
	SAFEARRAY *sa;
	LONG idx[2], val;
	bounds[0].lLbound = lb1;
	bounds[0].cElements = c1;
	bounds[1].lLbound = lb2;
	bounds[1].cElements = c2;
	sa = SafeArrayCreate(VT_I4, 2, bounds);
	if (!sa)
		return NULL;
	for (idx[0] = lb1; idx[0] < lb1 + (LONG)c1; ++idx[0]) {
		for (idx[1] = lb2; idx[1] < lb2 + (LONG)c2; ++idx[1]) {
			val = idx[0] * 100 + idx[1];
			if (FAILED(SafeArrayPutElement(sa, idx, &val))) {
				SafeArrayDestroy(sa);
				return NULL;
			}
		}
	}
	return sa;
}

static HRESULT WowServerCheckSafeArray(DISPPARAMS *dp, VARIANT *res)
{
	static const double want_r8[3] = { -1.5, 0.25, 123456.75 };
	static const BYTE want_u1[7] = { 0x10, 0x21, 0x32, 0x43, 0x54, 0x65, 0x76 };
	VARIANT *a, *var_data;
	double *r8_data;
	BYTE *u1_data;
	SCODE *err_data;
	BSTR *bstr_data;
	IDispatch **disp_data;
	SHORT *i2_data;
	SAFEARRAY *sa, *nested, *out_sa, *out_2d, *out_bstrs;
	SAFEARRAYBOUND b;
	LONG tag = 0;
	VARTYPE vt;
	HRESULT hr;
	if (dp->cArgs != 9)
		return DISP_E_BADPARAMCOUNT;
	a = dp->rgvarg;

	/* arg 0 (a[8]): 2D VT_I4 [-2..0] x [1..4] */
	if (V_VT(&a[8]) != (VT_ARRAY | VT_I4) || FAILED(WowVerify2DI4Array(V_ARRAY(&a[8]), -2, 0, 1, 4)))
		return E_FAIL;

	/* arg 1 (a[7]): 1D VT_R8 */
	if (V_VT(&a[7]) != (VT_ARRAY | VT_R8) || !V_ARRAY(&a[7]))
		return E_FAIL;
	sa = V_ARRAY(&a[7]);
	if (FAILED(SafeArrayAccessData(sa, (void **)&r8_data)))
		return E_FAIL;
	hr = (r8_data[0] == want_r8[0] && r8_data[1] == want_r8[1] && r8_data[2] == want_r8[2]) ? S_OK : E_FAIL;
	SafeArrayUnaccessData(sa);
	if (FAILED(hr))
		return hr;

	/* arg 2 (a[6]): 1D odd-length VT_UI1 */
	if (V_VT(&a[6]) != (VT_ARRAY | VT_UI1) || !V_ARRAY(&a[6]))
		return E_FAIL;
	sa = V_ARRAY(&a[6]);
	if (FAILED(SafeArrayAccessData(sa, (void **)&u1_data)))
		return E_FAIL;
	hr = WowBytesEqual(u1_data, want_u1, 7) ? S_OK : E_FAIL;
	SafeArrayUnaccessData(sa);
	if (FAILED(hr))
		return hr;

	/* arg 3 (a[5]): 1D VT_ERROR */
	if (V_VT(&a[5]) != (VT_ARRAY | VT_ERROR) || !V_ARRAY(&a[5]))
		return E_FAIL;
	sa = V_ARRAY(&a[5]);
	if (FAILED(SafeArrayGetVartype(sa, &vt)) || vt != VT_ERROR)
		return E_FAIL;
	if (FAILED(SafeArrayAccessData(sa, (void **)&err_data)))
		return E_FAIL;
	hr = (err_data[0] == DISP_E_PARAMNOTFOUND && err_data[1] == E_ABORT) ? S_OK : E_FAIL;
	SafeArrayUnaccessData(sa);
	if (FAILED(hr))
		return hr;

	/* arg 4 (a[4]): 1D VT_BSTR [alpha, NULL, "", omega] */
	if (V_VT(&a[4]) != (VT_ARRAY | VT_BSTR) || !V_ARRAY(&a[4]))
		return E_FAIL;
	sa = V_ARRAY(&a[4]);
	if (FAILED(SafeArrayAccessData(sa, (void **)&bstr_data)))
		return E_FAIL;
	hr = (bstr_data[0] && WowWideEqual(bstr_data[0], L"alpha") &&
		bstr_data[1] == NULL &&
		bstr_data[2] != NULL && SysStringLen(bstr_data[2]) == 0 &&
		bstr_data[3] && WowWideEqual(bstr_data[3], L"omega")) ? S_OK : E_FAIL;
	SafeArrayUnaccessData(sa);
	if (FAILED(hr))
		return hr;

	/* arg 5 (a[3]): 1D VT_VARIANT with mixed types + nested SAFEARRAY */
	if (V_VT(&a[3]) != (VT_ARRAY | VT_VARIANT) || !V_ARRAY(&a[3]))
		return E_FAIL;
	sa = V_ARRAY(&a[3]);
	if (FAILED(SafeArrayAccessData(sa, (void **)&var_data)))
		return E_FAIL;
	hr = S_OK;
	if (V_VT(&var_data[0]) != VT_I4 || V_I4(&var_data[0]) != 77) hr = E_FAIL;
	if (V_VT(&var_data[1]) != VT_R8 || V_R8(&var_data[1]) != -6.25) hr = E_FAIL;
	if (V_VT(&var_data[2]) != VT_BSTR || !WowWideEqual(V_BSTR(&var_data[2]), L"nested")) hr = E_FAIL;
	if (V_VT(&var_data[3]) != VT_DECIMAL ||
		!WowCheckDecimal(&V_DECIMAL(&var_data[3]), 2, 0, 0x00000003UL, 0x0000000000012345ULL)) hr = E_FAIL;
	if (V_VT(&var_data[4]) != VT_EMPTY) hr = E_FAIL;
	if (V_VT(&var_data[5]) != (VT_ARRAY | VT_I2) || !V_ARRAY(&var_data[5])) hr = E_FAIL;
	if (SUCCEEDED(hr)) {
		nested = V_ARRAY(&var_data[5]);
		if (FAILED(SafeArrayAccessData(nested, (void **)&i2_data)))
			hr = E_FAIL;
		else {
			if (i2_data[0] != 11 || i2_data[1] != -22 || i2_data[2] != 33)
				hr = E_FAIL;
			SafeArrayUnaccessData(nested);
		}
	}
	SafeArrayUnaccessData(sa);
	if (FAILED(hr))
		return hr;

	/* arg 6 (a[2]): 1D VT_DISPATCH [tag 71, NULL, tag 72] */
	if (V_VT(&a[2]) != (VT_ARRAY | VT_DISPATCH) || !V_ARRAY(&a[2]))
		return E_FAIL;
	sa = V_ARRAY(&a[2]);
	if (FAILED(SafeArrayAccessData(sa, (void **)&disp_data)))
		return E_FAIL;
	hr = S_OK;
	if (!disp_data[0] || disp_data[1] != NULL || !disp_data[2])
		hr = E_FAIL;
	if (SUCCEEDED(hr) && (FAILED(WowInvokeGetTag(disp_data[0], &tag)) || tag != 71))
		hr = E_FAIL;
	if (SUCCEEDED(hr) && (FAILED(WowInvokeGetTag(disp_data[2], &tag)) || tag != 72))
		hr = E_FAIL;
	SafeArrayUnaccessData(sa);
	if (FAILED(hr))
		return hr;

	/* arg 7 (a[1]): NULL SAFEARRAY* + arg 8 (a[0]): trailing sentinel */
	if (V_VT(&a[1]) != (VT_ARRAY | VT_I4) || V_ARRAY(&a[1]) != NULL)
		return E_FAIL;
	if (V_VT(&a[0]) != VT_I4 || V_I4(&a[0]) != 0x13572468L)
		return E_FAIL;

	if (!res)
		return S_OK;

	b.lLbound = 0;
	b.cElements = 3;
	out_sa = SafeArrayCreate(VT_VARIANT, 1, &b);
	if (!out_sa)
		return E_OUTOFMEMORY;
	out_2d = WowMake2DI4Array(0, 2, -1, 3);
	b.lLbound = 0;
	b.cElements = 3;
	out_bstrs = SafeArrayCreate(VT_BSTR, 1, &b);
	if (!out_2d || !out_bstrs) {
		if (out_2d) SafeArrayDestroy(out_2d);
		if (out_bstrs) SafeArrayDestroy(out_bstrs);
		SafeArrayDestroy(out_sa);
		return E_OUTOFMEMORY;
	}
	if (SUCCEEDED(SafeArrayAccessData(out_bstrs, (void **)&bstr_data))) {
		bstr_data[0] = NULL;
		bstr_data[1] = SysAllocString(L"");
		bstr_data[2] = SysAllocString(L"reply-sa");
		SafeArrayUnaccessData(out_bstrs);
	}
	if (FAILED(SafeArrayAccessData(out_sa, (void **)&var_data))) {
		SafeArrayDestroy(out_2d);
		SafeArrayDestroy(out_bstrs);
		SafeArrayDestroy(out_sa);
		return E_FAIL;
	}
	VariantInit(&var_data[0]);
	V_VT(&var_data[0]) = VT_ARRAY | VT_I4;
	V_ARRAY(&var_data[0]) = out_2d;
	VariantInit(&var_data[1]);
	V_VT(&var_data[1]) = VT_ARRAY | VT_BSTR;
	V_ARRAY(&var_data[1]) = out_bstrs;
	VariantInit(&var_data[2]);
	V_VT(&var_data[2]) = VT_DISPATCH;
	hr = WowDispatchCreateTag(88, &wow_dispatch_id, (void **)&V_DISPATCH(&var_data[2]));
	SafeArrayUnaccessData(out_sa);
	if (FAILED(hr)) {
		SafeArrayDestroy(out_sa);
		return hr;
	}
	VariantInit(res);
	V_VT(res) = VT_ARRAY | VT_VARIANT;
	V_ARRAY(res) = out_sa;
	return S_OK;
}

static HRESULT WowServerMutateByRef(DISPPARAMS *dp, VARIANT *res)
{
	VARIANT *a;
	SAFEARRAY *sa;
	SAFEARRAYBOUND redim;
	LONG idx[2], val;
	HRESULT hr;
	if (dp->cArgs != 9)
		return DISP_E_BADPARAMCOUNT;
	a = dp->rgvarg;

	if (V_VT(&a[8]) != (VT_BYREF | VT_I4) || *V_I4REF(&a[8]) != 10) return E_FAIL;
	*V_I4REF(&a[8]) = 42;

	if (V_VT(&a[7]) != (VT_BYREF | VT_R8) || *V_R8REF(&a[7]) != 1.25) return E_FAIL;
	*V_R8REF(&a[7]) = -9.5;

	if (V_VT(&a[6]) != (VT_BYREF | VT_DECIMAL) ||
		!WowCheckDecimal(V_DECIMALREF(&a[6]), 2, 0, 0, 12345ULL)) return E_FAIL;
	V_DECIMALREF(&a[6])->scale = 3;
	V_DECIMALREF(&a[6])->sign = DECIMAL_NEG;
	V_DECIMALREF(&a[6])->Hi32 = 7;
	V_DECIMALREF(&a[6])->Lo64 = 987654321ULL;

	if (V_VT(&a[5]) != (VT_BYREF | VT_BSTR) || !*V_BSTRREF(&a[5]) ||
		!WowWideEqual(*V_BSTRREF(&a[5]), L"before")) return E_FAIL;
	SysFreeString(*V_BSTRREF(&a[5]));
	*V_BSTRREF(&a[5]) = SysAllocString(L"after-byref");
	if (!*V_BSTRREF(&a[5])) return E_OUTOFMEMORY;

	if (V_VT(&a[4]) != (VT_BYREF | VT_BSTR) || !*V_BSTRREF(&a[4]) ||
		!WowWideEqual(*V_BSTRREF(&a[4]), L"clear-me")) return E_FAIL;
	SysFreeString(*V_BSTRREF(&a[4]));
	*V_BSTRREF(&a[4]) = NULL;

	if (V_VT(&a[3]) != (VT_BYREF | VT_BSTR) || *V_BSTRREF(&a[3]) != NULL) return E_FAIL;
	*V_BSTRREF(&a[3]) = SysAllocString(L"from-null");
	if (!*V_BSTRREF(&a[3])) return E_OUTOFMEMORY;

	if (V_VT(&a[2]) != (VT_BYREF | VT_VARIANT) ||
		V_VT(V_VARIANTREF(&a[2])) != VT_I4 || V_I4(V_VARIANTREF(&a[2])) != 5) return E_FAIL;
	VariantClear(V_VARIANTREF(&a[2]));
	V_VT(V_VARIANTREF(&a[2])) = VT_BSTR;
	V_BSTR(V_VARIANTREF(&a[2])) = SysAllocString(L"var-became-bstr");
	if (!V_BSTR(V_VARIANTREF(&a[2]))) return E_OUTOFMEMORY;

	if (V_VT(&a[1]) != (VT_BYREF | VT_ARRAY | VT_I4) || !*V_ARRAYREF(&a[1])) return E_FAIL;
	sa = *V_ARRAYREF(&a[1]);
	if (FAILED(WowVerify2DI4Array(sa, -1, 0, 5, 6))) return E_FAIL;
	redim.lLbound = 5;
	redim.cElements = 3;
	hr = SafeArrayRedim(sa, &redim);
	if (FAILED(hr)) return hr;
	for (idx[0] = -1; idx[0] <= 0; ++idx[0]) {
		idx[1] = 7;
		val = idx[0] * 100 + idx[1];
		if (FAILED(SafeArrayPutElement(sa, idx, &val))) return E_FAIL;
	}

	if (V_VT(&a[0]) != (VT_BYREF | VT_DISPATCH) || *V_DISPATCHREF(&a[0]) != NULL) return E_FAIL;
	hr = WowDispatchCreateTag(99, &wow_dispatch_id, (void **)V_DISPATCHREF(&a[0]));
	if (FAILED(hr)) return hr;

	if (res) {
		VariantInit(res);
		V_VT(res) = VT_BOOL;
		V_BOOL(res) = VARIANT_TRUE;
	}
	return S_OK;
}

static HRESULT WINAPI WowDispatchInvoke(IDispatch *self, DISPID dispIdMember, REFIID riid,
	LCID lcid, WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult,
	EXCEPINFO *pExcepInfo, UINT *puArgErr)
{
	WOW_DISPATCH *obj = (WOW_DISPATCH *)self;
	(void)lcid;
	if (!WowGuidEqual(riid, &wow_guid_null))
		return DISP_E_UNKNOWNINTERFACE;
	if (!pDispParams)
		return E_INVALIDARG;

	switch (dispIdMember) {
	case WOW_DISPID_SCALARS:
		return WowServerCheckScalars(pDispParams, pVarResult);
	case WOW_DISPID_BSTR:
		return WowServerCheckBstr(pDispParams, pVarResult);
	case WOW_DISPID_SAFEARRAY:
		return WowServerCheckSafeArray(pDispParams, pVarResult);
	case WOW_DISPID_BYREF:
		return WowServerMutateByRef(pDispParams, pVarResult);
	case WOW_DISPID_PROP:
		if (wFlags & DISPATCH_PROPERTYPUT) {
			if (pVarResult != NULL)
				return E_UNEXPECTED;
			if (pDispParams->cArgs != 1 || pDispParams->cNamedArgs != 1 ||
				pDispParams->rgdispidNamedArgs[0] != DISPID_PROPERTYPUT ||
				V_VT(&pDispParams->rgvarg[0]) != VT_BSTR)
				return DISP_E_TYPEMISMATCH;
			if (obj->prop_text)
				SysFreeString(obj->prop_text);
			obj->prop_text = SysAllocStringLen(V_BSTR(&pDispParams->rgvarg[0]),
				SysStringLen(V_BSTR(&pDispParams->rgvarg[0])));
			return obj->prop_text ? S_OK : E_OUTOFMEMORY;
		}
		if (wFlags & DISPATCH_PROPERTYGET) {
			if (!pVarResult)
				return E_INVALIDARG;
			VariantInit(pVarResult);
			V_VT(pVarResult) = VT_BSTR;
			V_BSTR(pVarResult) = obj->prop_text ?
				SysAllocStringLen(obj->prop_text, SysStringLen(obj->prop_text)) : NULL;
			return S_OK;
		}
		return DISP_E_MEMBERNOTFOUND;
	case WOW_DISPID_NULL_OUTS:
		if (pVarResult != NULL || pExcepInfo != NULL || puArgErr != NULL)
			return E_UNEXPECTED;
		InterlockedIncrement(&obj->null_outs_seen);
		return S_OK;
	case WOW_DISPID_THROW:
		if (!pExcepInfo)
			return E_INVALIDARG;
		ZeroMemory(pExcepInfo, sizeof(*pExcepInfo));
		pExcepInfo->pfnDeferredFillIn = WowDeferredFillIn;
		return DISP_E_EXCEPTION;
	case WOW_DISPID_ARGERR:
		if (puArgErr)
			*puArgErr = 2;
		return DISP_E_TYPEMISMATCH;
	case WOW_DISPID_GET_TAG:
		if (!pVarResult)
			return E_INVALIDARG;
		VariantInit(pVarResult);
		V_VT(pVarResult) = VT_I4;
		V_I4(pVarResult) = obj->tag;
		return S_OK;
	case DISPID_NEWENUM:
		if (!pVarResult)
			return E_INVALIDARG;
		VariantInit(pVarResult);
		V_VT(pVarResult) = VT_UNKNOWN;
		return WowEnumCreate(0, &unknown_id, (void **)&V_UNKNOWN(pVarResult));
	default:
		return DISP_E_MEMBERNOTFOUND;
	}
}

static IDispatchVtbl wow_dispatch_vtable = {
	WowDispatchQuery, WowDispatchAddRef, WowDispatchRelease,
	WowDispatchGetTypeInfoCount, WowDispatchGetTypeInfo,
	WowDispatchGetIDsOfNames, WowDispatchInvoke
};

static HRESULT WowDispatchCreateTag(LONG tag, REFIID iid, void **out)
{
	WOW_DISPATCH *obj = (WOW_DISPATCH *)LocalAlloc(LPTR, sizeof(*obj));
	HRESULT hr;
	if (!obj)
		return E_OUTOFMEMORY;
	obj->iface.lpVtbl = &wow_dispatch_vtable;
	obj->refs = 1;
	obj->tag = tag;
	hr = WowDispatchQuery(&obj->iface, iid, out);
	WowDispatchRelease(&obj->iface);
	return hr;
}

static HRESULT WowDispatchCreate(REFIID iid, void **out)
{
	return WowDispatchCreateTag(1, iid, out);
}

static HRESULT WowClientScalars(IDispatch *disp)
{
	VARIANT args[18], res;
	DISPPARAMS dp;
	HRESULT hr;
	UINT i;
	for (i = 0; i < 18; ++i)
		VariantInit(&args[i]);
	V_VT(&args[17]) = VT_I1; V_I1(&args[17]) = -42;
	V_VT(&args[16]) = VT_UI1; V_UI1(&args[16]) = 0xfe;
	V_VT(&args[15]) = VT_I2; V_I2(&args[15]) = -12345;
	V_VT(&args[14]) = VT_UI2; V_UI2(&args[14]) = 54321;
	V_VT(&args[13]) = VT_I4; V_I4(&args[13]) = -0x12345678L;
	V_VT(&args[12]) = VT_UI4; V_UI4(&args[12]) = 0xfedcba98UL;
	V_VT(&args[11]) = VT_I8; V_I8(&args[11]) = -0x1122334455667788LL;
	V_VT(&args[10]) = VT_UI8; V_UI8(&args[10]) = 0xf0e1d2c3b4a59687ULL;
	V_VT(&args[9]) = VT_R4; V_R4(&args[9]) = -3.25f;
	V_VT(&args[8]) = VT_R8; V_R8(&args[8]) = 3.141592653589793;
	V_VT(&args[7]) = VT_CY; V_CY(&args[7]).int64 = -12345678901234LL;
	V_VT(&args[6]) = VT_DATE; V_DATE(&args[6]) = 37500.75;
	V_VT(&args[5]) = VT_BOOL; V_BOOL(&args[5]) = VARIANT_TRUE;
	V_VT(&args[4]) = VT_BOOL; V_BOOL(&args[4]) = VARIANT_FALSE;
	V_VT(&args[3]) = VT_ERROR; V_ERROR(&args[3]) = DISP_E_PARAMNOTFOUND;
	V_VT(&args[2]) = VT_EMPTY;
	V_VT(&args[1]) = VT_NULL;
	WowSetDecimal(&args[0], 4, DECIMAL_NEG, 0x12345678UL, 0x9abcdef012345678ULL);

	dp.rgvarg = args;
	dp.rgdispidNamedArgs = NULL;
	dp.cArgs = 18;
	dp.cNamedArgs = 0;
	VariantInit(&res);
	hr = IDispatch_Invoke(disp, WOW_DISPID_SCALARS, &wow_guid_null, 0,
		DISPATCH_METHOD, &dp, &res, NULL, NULL);
	if (SUCCEEDED(hr) && (V_VT(&res) != VT_DECIMAL ||
		!WowCheckDecimal(&V_DECIMAL(&res), 5, DECIMAL_NEG, 0x0badc0deUL, 0x0102030405060708ULL)))
		hr = E_UNEXPECTED;
	VariantClear(&res);
	return hr;
}

static HRESULT WowClientBstr(IDispatch *disp)
{
	static const WCHAR uni[] = { L'P', L'o', L'w', L'e', L'r', L'X', L'P', L'-', 0x03a9, L'-', 0x2605, 0 };
	static const BYTE bin_in[5] = { 0x01, 0x00, 0x02, 0x03, 0x7f };
	static const BYTE want_out[7] = { 0xde, 0xad, 0x00, 0xbe, 0xef, 0x42, 0x99 };
	VARIANT args[5], res;
	DISPPARAMS dp;
	HRESULT hr;
	UINT i;
	for (i = 0; i < 5; ++i)
		VariantInit(&args[i]);
	V_VT(&args[4]) = VT_BSTR; V_BSTR(&args[4]) = SysAllocString(uni);
	V_VT(&args[3]) = VT_BSTR; V_BSTR(&args[3]) = SysAllocString(L"");
	V_VT(&args[2]) = VT_BSTR; V_BSTR(&args[2]) = NULL;
	V_VT(&args[1]) = VT_BSTR; V_BSTR(&args[1]) = SysAllocStringByteLen((LPCSTR)bin_in, sizeof(bin_in));
	V_VT(&args[0]) = VT_I4;   V_I4(&args[0]) = 0x5a5aa5a5L;
	dp.rgvarg = args;
	dp.rgdispidNamedArgs = NULL;
	dp.cArgs = 5;
	dp.cNamedArgs = 0;
	VariantInit(&res);
	hr = IDispatch_Invoke(disp, WOW_DISPID_BSTR, &wow_guid_null, 0,
		DISPATCH_METHOD, &dp, &res, NULL, NULL);
	if (SUCCEEDED(hr)) {
		if (V_VT(&res) != VT_BSTR || !V_BSTR(&res) ||
			SysStringByteLen(V_BSTR(&res)) != sizeof(want_out) ||
			!WowBytesEqual((const BYTE *)V_BSTR(&res), want_out, sizeof(want_out)))
			hr = E_UNEXPECTED;
	}
	VariantClear(&res);
	for (i = 0; i < 5; ++i)
		VariantClear(&args[i]);
	return hr;
}

static HRESULT WowClientSafeArray(IDispatch *disp)
{
	static const double in_r8[3] = { -1.5, 0.25, 123456.75 };
	static const BYTE in_u1[7] = { 0x10, 0x21, 0x32, 0x43, 0x54, 0x65, 0x76 };
	VARIANT args[9], res, *var_data;
	DISPPARAMS dp;
	SAFEARRAY *sa_2d = NULL, *sa_r8 = NULL, *sa_u1 = NULL, *sa_err = NULL;
	SAFEARRAY *sa_bstr = NULL, *sa_var = NULL, *sa_nested = NULL, *sa_disp = NULL;
	SAFEARRAYBOUND b;
	double *r8_data;
	BYTE *u1_data;
	SCODE *err_data;
	BSTR *bstr_data;
	SHORT *i2_data;
	IDispatch **disp_data;
	HRESULT hr = E_OUTOFMEMORY;
	LONG tag = 0;
	UINT i;

	for (i = 0; i < 9; ++i)
		VariantInit(&args[i]);
	VariantInit(&res);

	sa_2d = WowMake2DI4Array(-2, 3, 1, 4);
	b.lLbound = 0; b.cElements = 3;
	sa_r8 = SafeArrayCreate(VT_R8, 1, &b);
	b.cElements = 7;
	sa_u1 = SafeArrayCreate(VT_UI1, 1, &b);
	b.cElements = 2;
	sa_err = SafeArrayCreate(VT_ERROR, 1, &b);
	b.cElements = 4;
	sa_bstr = SafeArrayCreate(VT_BSTR, 1, &b);
	b.cElements = 6;
	sa_var = SafeArrayCreate(VT_VARIANT, 1, &b);
	b.cElements = 3;
	sa_nested = SafeArrayCreate(VT_I2, 1, &b);
	sa_disp = SafeArrayCreate(VT_DISPATCH, 1, &b);
	if (!sa_2d || !sa_r8 || !sa_u1 || !sa_err || !sa_bstr || !sa_var || !sa_nested || !sa_disp)
		goto cleanup;

	SafeArrayAccessData(sa_r8, (void **)&r8_data);
	for (i = 0; i < 3; ++i) r8_data[i] = in_r8[i];
	SafeArrayUnaccessData(sa_r8);

	SafeArrayAccessData(sa_u1, (void **)&u1_data);
	for (i = 0; i < 7; ++i) u1_data[i] = in_u1[i];
	SafeArrayUnaccessData(sa_u1);

	SafeArrayAccessData(sa_err, (void **)&err_data);
	err_data[0] = DISP_E_PARAMNOTFOUND;
	err_data[1] = E_ABORT;
	SafeArrayUnaccessData(sa_err);

	SafeArrayAccessData(sa_bstr, (void **)&bstr_data);
	bstr_data[0] = SysAllocString(L"alpha");
	bstr_data[1] = NULL;
	bstr_data[2] = SysAllocString(L"");
	bstr_data[3] = SysAllocString(L"omega");
	SafeArrayUnaccessData(sa_bstr);

	SafeArrayAccessData(sa_nested, (void **)&i2_data);
	i2_data[0] = 11; i2_data[1] = -22; i2_data[2] = 33;
	SafeArrayUnaccessData(sa_nested);

	SafeArrayAccessData(sa_var, (void **)&var_data);
	V_VT(&var_data[0]) = VT_I4; V_I4(&var_data[0]) = 77;
	V_VT(&var_data[1]) = VT_R8; V_R8(&var_data[1]) = -6.25;
	V_VT(&var_data[2]) = VT_BSTR; V_BSTR(&var_data[2]) = SysAllocString(L"nested");
	WowSetDecimal(&var_data[3], 2, 0, 3, 0x12345ULL);
	V_VT(&var_data[4]) = VT_EMPTY;
	V_VT(&var_data[5]) = VT_ARRAY | VT_I2; V_ARRAY(&var_data[5]) = sa_nested;
	sa_nested = NULL;
	SafeArrayUnaccessData(sa_var);

	SafeArrayAccessData(sa_disp, (void **)&disp_data);
	hr = WowDispatchCreateTag(71, &wow_dispatch_id, (void **)&disp_data[0]);
	disp_data[1] = NULL;
	if (SUCCEEDED(hr))
		hr = WowDispatchCreateTag(72, &wow_dispatch_id, (void **)&disp_data[2]);
	SafeArrayUnaccessData(sa_disp);
	if (FAILED(hr))
		goto cleanup;

	V_VT(&args[8]) = VT_ARRAY | VT_I4;      V_ARRAY(&args[8]) = sa_2d;   sa_2d = NULL;
	V_VT(&args[7]) = VT_ARRAY | VT_R8;      V_ARRAY(&args[7]) = sa_r8;   sa_r8 = NULL;
	V_VT(&args[6]) = VT_ARRAY | VT_UI1;     V_ARRAY(&args[6]) = sa_u1;   sa_u1 = NULL;
	V_VT(&args[5]) = VT_ARRAY | VT_ERROR;   V_ARRAY(&args[5]) = sa_err;  sa_err = NULL;
	V_VT(&args[4]) = VT_ARRAY | VT_BSTR;    V_ARRAY(&args[4]) = sa_bstr; sa_bstr = NULL;
	V_VT(&args[3]) = VT_ARRAY | VT_VARIANT; V_ARRAY(&args[3]) = sa_var;  sa_var = NULL;
	V_VT(&args[2]) = VT_ARRAY | VT_DISPATCH; V_ARRAY(&args[2]) = sa_disp; sa_disp = NULL;
	V_VT(&args[1]) = VT_ARRAY | VT_I4;      V_ARRAY(&args[1]) = NULL;
	V_VT(&args[0]) = VT_I4;                 V_I4(&args[0]) = 0x13572468L;

	dp.rgvarg = args;
	dp.rgdispidNamedArgs = NULL;
	dp.cArgs = 9;
	dp.cNamedArgs = 0;
	hr = IDispatch_Invoke(disp, WOW_DISPID_SAFEARRAY, &wow_guid_null, 0,
		DISPATCH_METHOD, &dp, &res, NULL, NULL);
	if (SUCCEEDED(hr)) {
		if (V_VT(&res) != (VT_ARRAY | VT_VARIANT) || !V_ARRAY(&res)) {
			hr = E_UNEXPECTED;
		} else if (SUCCEEDED(SafeArrayAccessData(V_ARRAY(&res), (void **)&var_data))) {
			if (V_VT(&var_data[0]) != (VT_ARRAY | VT_I4) ||
				FAILED(WowVerify2DI4Array(V_ARRAY(&var_data[0]), 0, 1, -1, 1)))
				hr = E_UNEXPECTED;
			if (SUCCEEDED(hr) && (V_VT(&var_data[1]) != (VT_ARRAY | VT_BSTR) || !V_ARRAY(&var_data[1])))
				hr = E_UNEXPECTED;
			if (SUCCEEDED(hr) && SUCCEEDED(SafeArrayAccessData(V_ARRAY(&var_data[1]), (void **)&bstr_data))) {
				if (bstr_data[0] != NULL || !bstr_data[1] || SysStringLen(bstr_data[1]) != 0 ||
					!bstr_data[2] || !WowWideEqual(bstr_data[2], L"reply-sa"))
					hr = E_UNEXPECTED;
				SafeArrayUnaccessData(V_ARRAY(&var_data[1]));
			}
			if (SUCCEEDED(hr) && (V_VT(&var_data[2]) != VT_DISPATCH || !V_DISPATCH(&var_data[2]) ||
				FAILED(WowInvokeGetTag(V_DISPATCH(&var_data[2]), &tag)) || tag != 88))
				hr = E_UNEXPECTED;
			SafeArrayUnaccessData(V_ARRAY(&res));
		} else {
			hr = E_UNEXPECTED;
		}
	}

cleanup:
	VariantClear(&res);
	for (i = 0; i < 9; ++i)
		VariantClear(&args[i]);
	if (sa_2d) SafeArrayDestroy(sa_2d);
	if (sa_r8) SafeArrayDestroy(sa_r8);
	if (sa_u1) SafeArrayDestroy(sa_u1);
	if (sa_err) SafeArrayDestroy(sa_err);
	if (sa_bstr) SafeArrayDestroy(sa_bstr);
	if (sa_var) SafeArrayDestroy(sa_var);
	if (sa_nested) SafeArrayDestroy(sa_nested);
	if (sa_disp) SafeArrayDestroy(sa_disp);
	return hr;
}

static HRESULT WowClientByRef(IDispatch *disp)
{
	LONG i4_val = 10;
	double r8_val = 1.25;
	DECIMAL dec_val;
	BSTR bstr_mut = SysAllocString(L"before");
	BSTR bstr_clr = SysAllocString(L"clear-me");
	BSTR bstr_nil = NULL;
	VARIANT inner_var;
	SAFEARRAY *sa_ref = WowMake2DI4Array(-1, 2, 5, 2);
	IDispatch *disp_ref = NULL;
	VARIANT args[9], res;
	DISPPARAMS dp;
	HRESULT hr;
	LONG tag = 0;
	UINT i;

	ZeroMemory(&dec_val, sizeof(dec_val));
	dec_val.scale = 2;
	dec_val.Lo64 = 12345ULL;
	VariantInit(&inner_var);
	V_VT(&inner_var) = VT_I4;
	V_I4(&inner_var) = 5;
	VariantInit(&res);
	for (i = 0; i < 9; ++i)
		VariantInit(&args[i]);

	if (!bstr_mut || !bstr_clr || !sa_ref) {
		hr = E_OUTOFMEMORY;
		goto cleanup;
	}

	V_VT(&args[8]) = VT_BYREF | VT_I4;          V_I4REF(&args[8]) = &i4_val;
	V_VT(&args[7]) = VT_BYREF | VT_R8;          V_R8REF(&args[7]) = &r8_val;
	V_VT(&args[6]) = VT_BYREF | VT_DECIMAL;     V_DECIMALREF(&args[6]) = &dec_val;
	V_VT(&args[5]) = VT_BYREF | VT_BSTR;        V_BSTRREF(&args[5]) = &bstr_mut;
	V_VT(&args[4]) = VT_BYREF | VT_BSTR;        V_BSTRREF(&args[4]) = &bstr_clr;
	V_VT(&args[3]) = VT_BYREF | VT_BSTR;        V_BSTRREF(&args[3]) = &bstr_nil;
	V_VT(&args[2]) = VT_BYREF | VT_VARIANT;     V_VARIANTREF(&args[2]) = &inner_var;
	V_VT(&args[1]) = VT_BYREF | VT_ARRAY | VT_I4; V_ARRAYREF(&args[1]) = &sa_ref;
	V_VT(&args[0]) = VT_BYREF | VT_DISPATCH;    V_DISPATCHREF(&args[0]) = &disp_ref;

	dp.rgvarg = args;
	dp.rgdispidNamedArgs = NULL;
	dp.cArgs = 9;
	dp.cNamedArgs = 0;
	hr = IDispatch_Invoke(disp, WOW_DISPID_BYREF, &wow_guid_null, 0,
		DISPATCH_METHOD, &dp, &res, NULL, NULL);
	if (SUCCEEDED(hr)) {
		if (V_VT(&res) != VT_BOOL || V_BOOL(&res) != VARIANT_TRUE ||
			i4_val != 42 || r8_val != -9.5 ||
			!WowCheckDecimal(&dec_val, 3, DECIMAL_NEG, 7, 987654321ULL) ||
			!bstr_mut || !WowWideEqual(bstr_mut, L"after-byref") ||
			bstr_clr != NULL ||
			!bstr_nil || !WowWideEqual(bstr_nil, L"from-null") ||
			V_VT(&inner_var) != VT_BSTR || !WowWideEqual(V_BSTR(&inner_var), L"var-became-bstr") ||
			FAILED(WowVerify2DI4Array(sa_ref, -1, 0, 5, 7)) ||
			!disp_ref || FAILED(WowInvokeGetTag(disp_ref, &tag)) || tag != 99)
			hr = E_UNEXPECTED;
	}

cleanup:
	VariantClear(&res);
	VariantClear(&inner_var);
	if (bstr_mut) SysFreeString(bstr_mut);
	if (bstr_clr) SysFreeString(bstr_clr);
	if (bstr_nil) SysFreeString(bstr_nil);
	if (sa_ref) SafeArrayDestroy(sa_ref);
	if (disp_ref) IDispatch_Release(disp_ref);
	return hr;
}

static HRESULT WowClientEnumVariant(IDispatch *disp)
{
	DISPPARAMS dp;
	VARIANT res, items[3];
	IEnumVARIANT *ev = NULL, *clone = NULL;
	ULONG fetched = 0;
	HRESULT hr;
	UINT i;

	ZeroMemory(&dp, sizeof(dp));
	VariantInit(&res);
	for (i = 0; i < 3; ++i)
		VariantInit(&items[i]);

	hr = IDispatch_Invoke(disp, DISPID_NEWENUM, &wow_guid_null, 0,
		DISPATCH_PROPERTYGET | DISPATCH_METHOD, &dp, &res, NULL, NULL);
	if (FAILED(hr))
		return hr;
	if (V_VT(&res) != VT_UNKNOWN || !V_UNKNOWN(&res)) {
		VariantClear(&res);
		return E_UNEXPECTED;
	}
	hr = IUnknown_QueryInterface(V_UNKNOWN(&res), &wow_enum_variant_id, (void **)&ev);
	VariantClear(&res);
	if (FAILED(hr) || !ev)
		return FAILED(hr) ? hr : E_UNEXPECTED;

	hr = IEnumVARIANT_Next(ev, 2, items, &fetched);
	if (hr != S_OK || fetched != 2 ||
		V_VT(&items[0]) != VT_I4 || V_I4(&items[0]) != 101 ||
		V_VT(&items[1]) != VT_BSTR || !WowWideEqual(V_BSTR(&items[1]), L"enum-mid")) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}
	VariantClear(&items[0]);
	VariantClear(&items[1]);

	hr = IEnumVARIANT_Clone(ev, &clone);
	if (FAILED(hr) || !clone) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}
	hr = IEnumVARIANT_Next(clone, 2, items, &fetched);
	if (hr != S_FALSE || fetched != 1 || V_VT(&items[0]) != VT_R8 || V_R8(&items[0]) != 2.5) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}
	VariantClear(&items[0]);

	hr = IEnumVARIANT_Reset(ev);
	if (FAILED(hr))
		goto done;
	hr = IEnumVARIANT_Skip(ev, 2);
	if (hr != S_OK) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}
	hr = IEnumVARIANT_Next(ev, 1, items, &fetched);
	if (hr != S_OK || fetched != 1 || V_VT(&items[0]) != VT_R8 || V_R8(&items[0]) != 2.5)
		hr = FAILED(hr) ? hr : E_UNEXPECTED;

done:
	for (i = 0; i < 3; ++i)
		VariantClear(&items[i]);
	if (clone) IEnumVARIANT_Release(clone);
	if (ev) IEnumVARIANT_Release(ev);
	return hr;
}

static HRESULT WowDispatchRoundtrip(REFCLSID clsid)
{
	IDispatch *remote = NULL;
	CLSID proxy;
	UINT ctinfo = 99;
	LPOLESTR names[3];
	DISPID dispids[3];
	DISPPARAMS dp;
	DISPID prop_put_id = DISPID_PROPERTYPUT;
	VARIANT arg, res;
	EXCEPINFO ex;
	UINT arg_err = 0;
	HRESULT hr;

	wow_dispatch_stage = 1;
	hr = CoGetPSClsid(&wow_dispatch_id, &proxy);
	if (FAILED(hr))
		return hr;
	hr = CoGetPSClsid(&wow_enum_variant_id, &proxy);
	if (FAILED(hr))
		return hr;

	wow_dispatch_stage = 2;
	hr = CoCreateInstance(clsid, NULL, CLSCTX_LOCAL_SERVER, &wow_dispatch_id, (void **)&remote);
	if (FAILED(hr) || !remote)
		return FAILED(hr) ? hr : E_UNEXPECTED;

	wow_dispatch_stage = 3;
	hr = IDispatch_GetTypeInfoCount(remote, &ctinfo);
	if (FAILED(hr) || ctinfo != 0) {
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}

	wow_dispatch_stage = 4;
	names[0] = (LPOLESTR)L"CheckScalars";
	names[1] = (LPOLESTR)L"CheckSafeArray";
	names[2] = (LPOLESTR)L"NoSuchMember";
	hr = IDispatch_GetIDsOfNames(remote, &wow_guid_null, names, 3, 0, dispids);
	if (hr != DISP_E_UNKNOWNNAME || dispids[0] != WOW_DISPID_SCALARS ||
		dispids[1] != WOW_DISPID_SAFEARRAY || dispids[2] != DISPID_UNKNOWN) {
		hr = E_UNEXPECTED;
		goto done;
	}

	wow_dispatch_stage = 5;
	hr = WowClientScalars(remote);
	if (FAILED(hr))
		goto done;

	wow_dispatch_stage = 6;
	hr = WowClientBstr(remote);
	if (FAILED(hr))
		goto done;

	wow_dispatch_stage = 7;
	hr = WowClientSafeArray(remote);
	if (FAILED(hr))
		goto done;

	wow_dispatch_stage = 8;
	hr = WowClientByRef(remote);
	if (FAILED(hr))
		goto done;

	/* Named PROPERTYPUT + PROPERTYGET */
	wow_dispatch_stage = 9;
	VariantInit(&arg);
	VariantInit(&res);
	V_VT(&arg) = VT_BSTR;
	V_BSTR(&arg) = SysAllocString(L"hello-prop");
	dp.rgvarg = &arg;
	dp.rgdispidNamedArgs = &prop_put_id;
	dp.cArgs = 1;
	dp.cNamedArgs = 1;
	hr = IDispatch_Invoke(remote, WOW_DISPID_PROP, &wow_guid_null, 0,
		DISPATCH_PROPERTYPUT, &dp, NULL, NULL, NULL);
	VariantClear(&arg);
	if (FAILED(hr))
		goto done;
	ZeroMemory(&dp, sizeof(dp));
	hr = IDispatch_Invoke(remote, WOW_DISPID_PROP, &wow_guid_null, 0,
		DISPATCH_PROPERTYGET, &dp, &res, NULL, NULL);
	if (FAILED(hr) || V_VT(&res) != VT_BSTR || !WowWideEqual(V_BSTR(&res), L"hello-prop")) {
		VariantClear(&res);
		hr = FAILED(hr) ? hr : E_UNEXPECTED;
		goto done;
	}
	VariantClear(&res);

	/* NULL out pointers (tests 0x20000 / 0x40000 / 0x80000 dwFlags protocol) */
	wow_dispatch_stage = 10;
	ZeroMemory(&dp, sizeof(dp));
	hr = IDispatch_Invoke(remote, WOW_DISPID_NULL_OUTS, &wow_guid_null, 0,
		DISPATCH_METHOD, &dp, NULL, NULL, NULL);
	if (FAILED(hr))
		goto done;

	/* Deferred EXCEPINFO fill-in + puArgErr */
	wow_dispatch_stage = 11;
	ZeroMemory(&ex, sizeof(ex));
	hr = IDispatch_Invoke(remote, WOW_DISPID_THROW, &wow_guid_null, 0,
		DISPATCH_METHOD, &dp, NULL, &ex, NULL);
	if (hr != DISP_E_EXCEPTION || ex.pfnDeferredFillIn != NULL ||
		ex.wCode != 1001 || ex.scode != E_INVALIDARG || ex.dwHelpContext != 0x4242 ||
		!WowWideEqual(ex.bstrSource, L"WowSource") ||
		!WowWideEqual(ex.bstrDescription, L"Deferred exception text") ||
		!WowWideEqual(ex.bstrHelpFile, L"wow.hlp")) {
		if (ex.bstrSource) SysFreeString(ex.bstrSource);
		if (ex.bstrDescription) SysFreeString(ex.bstrDescription);
		if (ex.bstrHelpFile) SysFreeString(ex.bstrHelpFile);
		hr = E_UNEXPECTED;
		goto done;
	}
	SysFreeString(ex.bstrSource);
	SysFreeString(ex.bstrDescription);
	SysFreeString(ex.bstrHelpFile);

	wow_dispatch_stage = 12;
	arg_err = 99;
	hr = IDispatch_Invoke(remote, WOW_DISPID_ARGERR, &wow_guid_null, 0,
		DISPATCH_METHOD, &dp, NULL, NULL, &arg_err);
	if (hr != DISP_E_TYPEMISMATCH || arg_err != 2) {
		hr = E_UNEXPECTED;
		goto done;
	}

	/* IEnumVARIANT via DISPID_NEWENUM */
	wow_dispatch_stage = 13;
	hr = WowClientEnumVariant(remote);

done:
	IDispatch_Release(remote);
	return hr;
}
