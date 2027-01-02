/* Cross-architecture COM calls through retail x86 OLE32 and native RpcSs. */
#define COBJMACROS
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <objbase.h>
#include <oleauto.h>
#include "wowcom_shared.h"

void Log(LPCWSTR message, DWORD value);

static const CLSID ppc_class = WOWCOM_PPC_CLSID;
static const CLSID ppc_disp_class = WOWCOM_PPC_DISP_CLSID;
static const CLSID ppc_dual_class = WOWCOM_PPC_DUAL_CLSID;
static const CLSID x86_class = WOWCOM_X86_CLSID;
static const CLSID x86_disp_class = WOWCOM_X86_DISP_CLSID;
static const CLSID x86_dual_class = WOWCOM_X86_DUAL_CLSID;
static const IID unknown_id = { 0, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static const IID factory_id = { 1, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static LONG ppc_creates;
static LONG ppc_factory_refs = 1;

#include "wowcom_stream.inc"
#include "wowcom_dispatch.inc"
#include "wowcom_dual.inc"

static ULONG WINAPI AddRef(IClassFactory *self)
{
	(void)self;
	return InterlockedIncrement(&ppc_factory_refs);
}

static ULONG WINAPI Release(IClassFactory *self)
{
	(void)self;
	return InterlockedDecrement(&ppc_factory_refs);
}

static HRESULT WINAPI Query(IClassFactory *self, REFIID iid, void **result)
{
	if (!result)
		return E_POINTER;
	*result = NULL;
	if (!WowGuidEqual(iid, &unknown_id) && !WowGuidEqual(iid, &factory_id))
		return E_NOINTERFACE;
	*result = self;
	AddRef(self);
	return S_OK;
}

static HRESULT WINAPI Create(IClassFactory *self, IUnknown *outer, REFIID iid, void **result)
{
	if (outer)
		return CLASS_E_NOAGGREGATION;
	InterlockedIncrement(&ppc_creates);
	if (WowGuidEqual(iid, &unknown_id) || WowGuidEqual(iid, &wow_stream_id))
		return WowStreamCreate(iid, result);
	return Query(self, iid, result);
}

static HRESULT WINAPI CreateDispatch(IClassFactory *self, IUnknown *outer, REFIID iid, void **result)
{
	if (outer)
		return CLASS_E_NOAGGREGATION;
	InterlockedIncrement(&ppc_creates);
	if (WowGuidEqual(iid, &unknown_id) || WowGuidEqual(iid, &wow_dispatch_id))
		return WowDispatchCreate(iid, result);
	return Query(self, iid, result);
}

static HRESULT WINAPI CreateDual(IClassFactory *self, IUnknown *outer, REFIID iid, void **result)
{
	if (outer)
		return CLASS_E_NOAGGREGATION;
	InterlockedIncrement(&ppc_creates);
	if (WowGuidEqual(iid, &unknown_id) || WowGuidEqual(iid, &wow_dispatch_id) ||
		WowGuidEqual(iid, &wow_dual_id))
		return WowDualCreate(iid, result);
	return Query(self, iid, result);
}

static HRESULT WINAPI Lock(IClassFactory *self, BOOL lock)
{
	(void)self;
	(void)lock;
	return S_OK;
}

static IClassFactoryVtbl factory_vtable = { Query, AddRef, Release, Create, Lock };
static IClassFactoryVtbl disp_factory_vtable = { Query, AddRef, Release, CreateDispatch, Lock };
static IClassFactoryVtbl dual_factory_vtable = { Query, AddRef, Release, CreateDual, Lock };
static IClassFactory ppc_factory = { &factory_vtable };
static IClassFactory ppc_disp_factory = { &disp_factory_vtable };
static IClassFactory ppc_dual_factory = { &dual_factory_vtable };

static BOOL TestX86Client(void)
{
	static const WCHAR path[] = L"C:\\WINDOWS\\SysWOW32\\wowcom_x86.exe";
	WCHAR command[] = L"wowcom_x86.exe client";
	STARTUPINFOW startup = { sizeof(startup) };
	PROCESS_INFORMATION process;
	DWORD code = 1;
	DWORD cookie = 0, disp_cookie = 0, dual_cookie = 0;
	HRESULT hr;
	BOOL ok = FALSE;

	InterlockedExchange(&ppc_creates, 0);
	hr = CoRegisterClassObject(&ppc_class, (IUnknown *)&ppc_factory,
		CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE, &cookie);
	if (FAILED(hr)) {
		Log(L"WOWPPC PPC factory registration failed", hr);
		return FALSE;
	}
	hr = CoRegisterClassObject(&ppc_disp_class, (IUnknown *)&ppc_disp_factory,
		CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE, &disp_cookie);
	if (FAILED(hr)) {
		Log(L"WOWPPC PPC dispatch factory registration failed", hr);
		goto done;
	}
	hr = CoRegisterClassObject(&ppc_dual_class, (IUnknown *)&ppc_dual_factory,
		CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE, &dual_cookie);
	if (FAILED(hr)) {
		Log(L"WOWPPC PPC dual factory registration failed", hr);
		goto done;
	}
	if (!CreateProcessW(path, command, NULL, NULL, FALSE, 0, NULL, NULL, &startup, &process)) {
		Log(L"WOWPPC x86 COM client launch failed", GetLastError());
		goto done;
	}
	CloseHandle(process.hThread);
	if (WaitForSingleObject(process.hProcess, 30000) != WAIT_OBJECT_0) {
		Log(L"WOWPPC x86 COM client timeout", process.dwProcessId);
		TerminateProcess(process.hProcess, 1);
	} else if (!GetExitCodeProcess(process.hProcess, &code) || code != 0) {
		Log(L"WOWPPC x86 COM client failed", code);
		Log(L"WOWPPC PPC factory calls before failure", ppc_creates);
	} else if (InterlockedCompareExchange(&ppc_creates, 0, 0) != 5) {
		Log(L"WOWPPC PPC factory call count", ppc_creates);
	} else {
		Log(L"WOWPPC x86-to-PPC stream OK", ppc_creates);
		Log(L"WOWPPC x86-to-PPC dispatch OK", ppc_creates);
		Log(L"WOWPPC x86-to-PPC dual+record OK", ppc_creates);
		Log(L"WOWPPC x86-to-PPC COM OK", process.dwProcessId);
		ok = TRUE;
	}
	CloseHandle(process.hProcess);
done:
	if (dual_cookie) {
		hr = CoRevokeClassObject(dual_cookie);
		if (FAILED(hr)) {
			Log(L"WOWPPC PPC dual factory revoke failed", hr);
			ok = FALSE;
		}
	}
	if (disp_cookie) {
		hr = CoRevokeClassObject(disp_cookie);
		if (FAILED(hr)) {
			Log(L"WOWPPC PPC dispatch factory revoke failed", hr);
			ok = FALSE;
		}
	}
	hr = CoRevokeClassObject(cookie);
	if (FAILED(hr)) {
		Log(L"WOWPPC PPC factory revoke failed", hr);
		ok = FALSE;
	}
	return ok;
}

static BOOL CallX86Factory(void)
{
	IUnknown *object = NULL;
	IClassFactory *factory = NULL;
	HRESULT hr = CoCreateInstance(&x86_class, NULL, CLSCTX_LOCAL_SERVER,
		&unknown_id, (void **)&object);
	if (FAILED(hr) || !object) {
		Log(L"WOWPPC PPC CoCreateInstance x86 failed", hr);
		return FALSE;
	}
	IUnknown_Release(object);
	hr = CoGetClassObject(&x86_class, CLSCTX_LOCAL_SERVER, NULL,
		&factory_id, (void **)&factory);
	if (FAILED(hr) || !factory) {
		Log(L"WOWPPC PPC CoGetClassObject x86 failed", hr);
		return FALSE;
	}
	object = NULL;
	hr = IClassFactory_CreateInstance(factory, NULL, &unknown_id, (void **)&object);
	IClassFactory_Release(factory);
	if (FAILED(hr) || !object) {
		Log(L"WOWPPC PPC factory call x86 failed", hr);
		return FALSE;
	}
	IUnknown_Release(object);
	hr = WowStreamRoundtrip(&x86_class);
	if (FAILED(hr)) {
		Log(L"WOWPPC PPC IStream roundtrip failed", hr);
		Log(L"WOWPPC PPC IStream failed stage", wow_stream_stage);
		return FALSE;
	}
	Log(L"WOWPPC PPC-to-x86 stream OK", 1);
	hr = WowDispatchRoundtrip(&x86_disp_class);
	if (FAILED(hr)) {
		Log(L"WOWPPC PPC IDispatch roundtrip failed", hr);
		Log(L"WOWPPC PPC IDispatch failed stage", wow_dispatch_stage);
		return FALSE;
	}
	Log(L"WOWPPC PPC-to-x86 dispatch OK", 1);
	hr = WowDualRoundtrip(&x86_dual_class);
	if (FAILED(hr)) {
		Log(L"WOWPPC PPC dual+record roundtrip failed", hr);
		Log(L"WOWPPC PPC dual+record failed stage", wow_dual_stage);
		return FALSE;
	}
	Log(L"WOWPPC PPC-to-x86 dual+record OK", 1);
	return TRUE;
}

static BOOL TestX86Server(void)
{
	WCHAR key_path[64] = L"CLSID\\";
	WCHAR command[] = L"\"C:\\WINDOWS\\SysWOW32\\wowcom_x86.exe\" server";
	HANDLE section = NULL, release = NULL, stopped = NULL;
	WOWCOM_STATE *state = NULL;
	HKEY cls = NULL, server = NULL;
	DWORD disposition, error;
	BOOL ok = FALSE;

	if (!StringFromGUID2(&x86_class, key_path + 6, 58)) {
		Log(L"WOWPPC x86 class GUID formatting failed", 0);
		return FALSE;
	}
	section = CreateFileMappingW(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0,
		sizeof(WOWCOM_STATE), WOWCOM_SECTION);
	if (!section || GetLastError() == ERROR_ALREADY_EXISTS)
		goto done;
	release = CreateEventW(NULL, TRUE, FALSE, WOWCOM_RELEASE);
	if (!release || GetLastError() == ERROR_ALREADY_EXISTS)
		goto done;
	stopped = CreateEventW(NULL, TRUE, FALSE, WOWCOM_STOPPED);
	if (!stopped || GetLastError() == ERROR_ALREADY_EXISTS)
		goto done;
	state = (WOWCOM_STATE *)MapViewOfFile(section, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(*state));
	if (!state)
		goto done;
	ZeroMemory(state, sizeof(*state));
	state->expected_creates = 5;
	error = RegCreateKeyExW(HKEY_CLASSES_ROOT, key_path, 0, NULL, REG_OPTION_VOLATILE,
		KEY_ALL_ACCESS, NULL, &cls, &disposition);
	if (error || disposition != REG_CREATED_NEW_KEY)
		goto done;
	error = RegCreateKeyExW(cls, L"LocalServer32", 0, NULL, REG_OPTION_VOLATILE,
		KEY_SET_VALUE, NULL, &server, NULL);
	if (error)
		goto done;
	error = RegSetValueExW(server, NULL, 0, REG_SZ, (const BYTE *)command, sizeof(command));
	if (error)
		goto done;
	if (!CallX86Factory())
		goto done;
	if (!state->server_pid || state->server_pid == (LONG)GetCurrentProcessId() ||
		state->server_creates != state->expected_creates) {
		Log(L"WOWPPC x86 factory state invalid", state->server_creates);
		goto done;
	}
	Log(L"WOWPPC PPC-to-x86 COM OK", state->server_pid);
	ok = TRUE;
done:
	if (release)
		SetEvent(release);
	if (stopped && state && state->server_pid && WaitForSingleObject(stopped, 10000) != WAIT_OBJECT_0) {
		Log(L"WOWPPC x86 server stop timeout", state->server_pid);
		ok = FALSE;
	}
	if (server)
		RegCloseKey(server);
	if (cls) {
		if (RegDeleteKeyW(cls, L"LocalServer32") != ERROR_SUCCESS)
			ok = FALSE;
		RegCloseKey(cls);
		if (RegDeleteKeyW(HKEY_CLASSES_ROOT, key_path) != ERROR_SUCCESS)
			ok = FALSE;
	}
	if (state)
		UnmapViewOfFile(state);
	if (stopped)
		CloseHandle(stopped);
	if (release)
		CloseHandle(release);
	if (section)
		CloseHandle(section);
	if (!ok)
		Log(L"WOWPPC x86 COM server test failed", GetLastError());
	return ok;
}

static double WINAPI DispCallTargetR8(LONG a, float b, double c, LONGLONG d,
	VARIANT v, DECIMAL dec, LONG extra1, LONG extra2)
{
	if (a != -7 || b != 2.5f || d != 0x100000002LL ||
		V_VT(&v) != VT_I4 || V_I4(&v) != 33 ||
		!WowCheckDecimal(&dec, 2, DECIMAL_NEG, 1, 555ULL) ||
		extra1 != 100 || extra2 != 200)
		return -1.0;
	return c + (double)b + (double)extra1 + (double)extra2;
}

static VARIANT WINAPI DispCallTargetVariant(LONG a, double b)
{
	VARIANT out;
	VariantInit(&out);
	V_VT(&out) = VT_R8;
	V_R8(&out) = (double)a + b;
	return out;
}

static BOOL TestDispCallFunc(void)
{
	VARIANT args[8], res;
	VARIANTARG *ptrs[8];
	VARTYPE types[8] = {
		VT_I4, VT_R4, VT_R8, VT_I8, VT_VARIANT, VT_DECIMAL, VT_I4, VT_I4
	};
	HRESULT hr;
	UINT i;

	for (i = 0; i < 8; ++i) {
		VariantInit(&args[i]);
		ptrs[i] = &args[i];
	}
	V_VT(&args[0]) = VT_I4; V_I4(&args[0]) = -7;
	V_VT(&args[1]) = VT_R4; V_R4(&args[1]) = 2.5f;
	V_VT(&args[2]) = VT_R8; V_R8(&args[2]) = 1.25;
	V_VT(&args[3]) = VT_I8; V_I8(&args[3]) = 0x100000002LL;
	V_VT(&args[4]) = VT_I4; V_I4(&args[4]) = 33;
	WowSetDecimal(&args[5], 2, DECIMAL_NEG, 1, 555ULL);
	V_VT(&args[6]) = VT_I4; V_I4(&args[6]) = 100;
	V_VT(&args[7]) = VT_I4; V_I4(&args[7]) = 200;

	VariantInit(&res);
	hr = DispCallFunc(NULL, (ULONG_PTR)DispCallTargetR8, CC_STDCALL, VT_R8,
		8, types, ptrs, &res);
	if (FAILED(hr) || V_VT(&res) != VT_R8 || V_R8(&res) != 303.75) {
		Log(L"WOWPPC DispCallFunc R8 failed", FAILED(hr) ? (DWORD)hr : V_VT(&res));
		return FALSE;
	}

	types[0] = VT_I4;
	types[1] = VT_R8;
	V_VT(&args[0]) = VT_I4; V_I4(&args[0]) = 10;
	V_VT(&args[1]) = VT_R8; V_R8(&args[1]) = 4.5;
	VariantInit(&res);
	hr = DispCallFunc(NULL, (ULONG_PTR)DispCallTargetVariant, CC_STDCALL, VT_VARIANT,
		2, types, ptrs, &res);
	if (FAILED(hr) || V_VT(&res) != VT_R8 || V_R8(&res) != 14.5) {
		Log(L"WOWPPC DispCallFunc VARIANT failed", FAILED(hr) ? (DWORD)hr : V_VT(&res));
		return FALSE;
	}
	Log(L"WOWPPC native DispCallFunc OK", 1);
	return TRUE;
}

BOOL TestWowCom(void)
{
	HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	ITypeLib *tlb = NULL;
	BOOL dispcall_ok, client_ok, server_ok;
	if (FAILED(hr)) {
		Log(L"WOWPPC native COM initialization failed", hr);
		return FALSE;
	}
	hr = LoadTypeLibEx(L"C:\\WINDOWS\\system32\\wowcom.tlb", REGKIND_REGISTER, &tlb);
	if (FAILED(hr) || !tlb) {
		Log(L"WOWPPC TypeLib register failed", hr);
		CoUninitialize();
		return FALSE;
	}
	dispcall_ok = TestDispCallFunc();
	client_ok = TestX86Client();
	server_ok = TestX86Server();
	UnRegisterTypeLib(&wow_lib_id, 1, 0, 0, SYS_WIN32);
	ITypeLib_Release(tlb);
	CoUninitialize();
	return dispcall_ok && client_ok && server_ok;
}
