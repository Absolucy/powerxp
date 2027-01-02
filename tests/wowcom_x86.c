/* Original x86 COM client and server for the PowerXP WOWPPC guest test. */
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <objbase.h>
#include <oleauto.h>
#include "wowcom_shared.h"

static const CLSID ppc_class = WOWCOM_PPC_CLSID;
static const CLSID ppc_disp_class = WOWCOM_PPC_DISP_CLSID;
static const CLSID ppc_dual_class = WOWCOM_PPC_DUAL_CLSID;
static const CLSID x86_class = WOWCOM_X86_CLSID;
static const CLSID x86_disp_class = WOWCOM_X86_DISP_CLSID;
static const CLSID x86_dual_class = WOWCOM_X86_DUAL_CLSID;
static const IID unknown_id = { 0, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static const IID factory_id = { 1, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static WOWCOM_STATE *state;
static IClassFactory factory;
static IClassFactory disp_factory;
static IClassFactory dual_factory;
static LONG factory_refs = 1;

#include "wowcom_stream.inc"
#include "wowcom_dispatch.inc"
#include "wowcom_dual.inc"

static ULONG STDMETHODCALLTYPE FactoryAddRef(IClassFactory *self);

static BOOL GuidEqual(REFIID left, REFIID right)
{
	const BYTE *a = (const BYTE *)left, *b = (const BYTE *)right;
	unsigned i;
	for (i = 0; i < sizeof(GUID); ++i)
		if (a[i] != b[i])
			return FALSE;
	return TRUE;
}

static HRESULT STDMETHODCALLTYPE FactoryQuery(IClassFactory *self, REFIID iid, void **object)
{
	if (!object)
		return E_POINTER;
	*object = NULL;
	if (!GuidEqual(iid, &unknown_id) && !GuidEqual(iid, &factory_id))
		return E_NOINTERFACE;
	*object = self;
	FactoryAddRef(self);
	return S_OK;
}

static ULONG STDMETHODCALLTYPE FactoryAddRef(IClassFactory *self)
{
	(void)self;
	return InterlockedIncrement(&factory_refs);
}

static ULONG STDMETHODCALLTYPE FactoryRelease(IClassFactory *self)
{
	(void)self;
	return InterlockedDecrement(&factory_refs);
}

static HRESULT STDMETHODCALLTYPE FactoryCreate(IClassFactory *self, IUnknown *outer,
	REFIID iid, void **object)
{
	if (outer)
		return CLASS_E_NOAGGREGATION;
	if (state)
		InterlockedIncrement(&state->server_creates);
	if (GuidEqual(iid, &unknown_id) || GuidEqual(iid, &wow_stream_id))
		return WowStreamCreate(iid, object);
	return FactoryQuery(self, iid, object);
}

static HRESULT STDMETHODCALLTYPE FactoryCreateDispatch(IClassFactory *self, IUnknown *outer,
	REFIID iid, void **object)
{
	if (outer)
		return CLASS_E_NOAGGREGATION;
	if (state)
		InterlockedIncrement(&state->server_creates);
	if (GuidEqual(iid, &unknown_id) || GuidEqual(iid, &wow_dispatch_id))
		return WowDispatchCreate(iid, object);
	return FactoryQuery(self, iid, object);
}

static HRESULT STDMETHODCALLTYPE FactoryCreateDual(IClassFactory *self, IUnknown *outer,
	REFIID iid, void **object)
{
	if (outer)
		return CLASS_E_NOAGGREGATION;
	if (state)
		InterlockedIncrement(&state->server_creates);
	if (GuidEqual(iid, &unknown_id) || GuidEqual(iid, &wow_dispatch_id) ||
		GuidEqual(iid, &wow_dual_id))
		return WowDualCreate(iid, object);
	return FactoryQuery(self, iid, object);
}

static HRESULT STDMETHODCALLTYPE FactoryLock(IClassFactory *self, BOOL lock)
{
	(void)self;
	(void)lock;
	return S_OK;
}

static IClassFactoryVtbl factory_vtable = {
	FactoryQuery, FactoryAddRef, FactoryRelease, FactoryCreate, FactoryLock
};
static IClassFactoryVtbl disp_factory_vtable = {
	FactoryQuery, FactoryAddRef, FactoryRelease, FactoryCreateDispatch, FactoryLock
};
static IClassFactoryVtbl dual_factory_vtable = {
	FactoryQuery, FactoryAddRef, FactoryRelease, FactoryCreateDual, FactoryLock
};

static int RunClient(void)
{
	IUnknown *unknown = NULL;
	IClassFactory *remote_factory = NULL;
	CLSID proxy;
	HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (FAILED(hr))
		return (int)hr;
	hr = CoGetPSClsid(&factory_id, &proxy);
	if (FAILED(hr))
		return (int)hr;
	hr = CoGetPSClsid(&wow_stream_id, &proxy);
	if (FAILED(hr))
		return (int)hr;
	hr = CoCreateInstance(&ppc_class, NULL, CLSCTX_LOCAL_SERVER, &unknown_id,
		(void **)&unknown);
	if (FAILED(hr) || !unknown)
		return FAILED(hr) ? (int)hr : (int)E_UNEXPECTED;
	IUnknown_Release(unknown);
	unknown = NULL;
	hr = CoGetClassObject(&ppc_class, CLSCTX_LOCAL_SERVER, NULL, &factory_id,
		(void **)&remote_factory);
	if (FAILED(hr) || !remote_factory)
		return FAILED(hr) ? (int)hr : (int)E_UNEXPECTED;
	hr = IClassFactory_CreateInstance(remote_factory, NULL, &unknown_id,
		(void **)&unknown);
	if (FAILED(hr) || !unknown)
		return FAILED(hr) ? (int)hr : (int)E_UNEXPECTED;
	IUnknown_Release(unknown);
	IClassFactory_Release(remote_factory);
	hr = WowStreamRoundtrip(&ppc_class);
	if (FAILED(hr))
		return 50 + wow_stream_stage;
	hr = WowDispatchRoundtrip(&ppc_disp_class);
	if (FAILED(hr))
		return 100 + wow_dispatch_stage;
	hr = WowDualRoundtrip(&ppc_dual_class);
	if (FAILED(hr))
		return (int)((wow_dual_stage << 16) | (hr & 0xffff));
	CoUninitialize();
	return 0;
}

static int RunServer(void)
{
	HANDLE section = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, WOWCOM_SECTION);
	HANDLE release = OpenEventW(SYNCHRONIZE, FALSE, WOWCOM_RELEASE);
	HANDLE stopped = OpenEventW(EVENT_MODIFY_STATE, FALSE, WOWCOM_STOPPED);
	DWORD cookie = 0, disp_cookie = 0, dual_cookie = 0;
	int result = 21;
	HRESULT hr;
	if (!section || !release || !stopped)
		goto done;
	state = (WOWCOM_STATE *)MapViewOfFile(section, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(*state));
	if (!state)
		goto done;
	hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (FAILED(hr)) {
		result = 22;
		goto done;
	}
	dual_factory.lpVtbl = &dual_factory_vtable;
	hr = CoRegisterClassObject(&x86_dual_class, (IUnknown *)&dual_factory, CLSCTX_LOCAL_SERVER,
		REGCLS_MULTIPLEUSE, &dual_cookie);
	if (FAILED(hr)) {
		result = 26;
		goto uninit;
	}
	disp_factory.lpVtbl = &disp_factory_vtable;
	hr = CoRegisterClassObject(&x86_disp_class, (IUnknown *)&disp_factory, CLSCTX_LOCAL_SERVER,
		REGCLS_MULTIPLEUSE, &disp_cookie);
	if (FAILED(hr)) {
		CoRevokeClassObject(dual_cookie);
		result = 25;
		goto uninit;
	}
	factory.lpVtbl = &factory_vtable;
	hr = CoRegisterClassObject(&x86_class, (IUnknown *)&factory, CLSCTX_LOCAL_SERVER,
		REGCLS_MULTIPLEUSE, &cookie);
	if (FAILED(hr)) {
		CoRevokeClassObject(disp_cookie);
		CoRevokeClassObject(dual_cookie);
		result = 23;
		goto uninit;
	}
	InterlockedExchange(&state->server_pid, (LONG)GetCurrentProcessId());
	result = WaitForSingleObject(release, 20000) == WAIT_OBJECT_0 &&
		InterlockedCompareExchange(&state->server_creates, 0, 0) == state->expected_creates ? 0 : 24;
	CoRevokeClassObject(cookie);
	CoRevokeClassObject(disp_cookie);
	CoRevokeClassObject(dual_cookie);
	SetEvent(stopped);
uninit:
	CoUninitialize();
done:
	if (state)
		UnmapViewOfFile(state);
	if (stopped)
		CloseHandle(stopped);
	if (release)
		CloseHandle(release);
	if (section)
		CloseHandle(section);
	return result;
}

static BOOL HasWord(LPCWSTR command, LPCWSTR word)
{
	for (; *command; ++command) {
		LPCWSTR a = command, b = word;
		while (*a && *b && *a == *b) {
			++a;
			++b;
		}
		if (!*b && (!*a || *a == L' ' || *a == L'\t'))
			return TRUE;
	}
	return FALSE;
}

void WINAPI WinMainCRTStartup(void)
{
	LPCWSTR command = GetCommandLineW();
	if (HasWord(command, L"client"))
		ExitProcess(RunClient());
	if (HasWord(command, L"server"))
		ExitProcess(RunServer());
	ExitProcess(2);
}
