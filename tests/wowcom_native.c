/* Cross-architecture COM calls through retail x86 OLE32 and native RpcSs. */
#define COBJMACROS
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <objbase.h>
#include "wowcom_shared.h"

void Log(LPCWSTR message, DWORD value);

static const CLSID ppc_class = WOWCOM_PPC_CLSID;
static const CLSID x86_class = WOWCOM_X86_CLSID;
static const IID unknown_id = { 0, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static const IID factory_id = { 1, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static LONG ppc_creates;
static LONG ppc_factory_refs = 1;

#include "wowcom_stream.inc"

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

static HRESULT WINAPI Lock(IClassFactory *self, BOOL lock)
{
	(void)self;
	(void)lock;
	return S_OK;
}

static IClassFactoryVtbl factory_vtable = { Query, AddRef, Release, Create, Lock };
static IClassFactory ppc_factory = { &factory_vtable };

static BOOL TestX86Client(void)
{
	static const WCHAR path[] = L"C:\\WINDOWS\\SysWOW32\\wowcom_x86.exe";
	WCHAR command[] = L"wowcom_x86.exe client";
	STARTUPINFOW startup = { sizeof(startup) };
	PROCESS_INFORMATION process;
	DWORD code = 1;
	DWORD cookie;
	HRESULT hr;
	BOOL ok = FALSE;

	InterlockedExchange(&ppc_creates, 0);
	hr = CoRegisterClassObject(&ppc_class, (IUnknown *)&ppc_factory,
		CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE, &cookie);
	if (FAILED(hr)) {
		Log(L"WOWPPC PPC factory registration failed", hr);
		return FALSE;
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
	} else if (InterlockedCompareExchange(&ppc_creates, 0, 0) != 3) {
		Log(L"WOWPPC PPC factory call count", ppc_creates);
	} else {
		Log(L"WOWPPC x86-to-PPC stream OK", ppc_creates);
		Log(L"WOWPPC x86-to-PPC COM OK", process.dwProcessId);
		ok = TRUE;
	}
	CloseHandle(process.hProcess);
done:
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
	state->expected_creates = 3;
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

BOOL TestWowCom(void)
{
	HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	BOOL client_ok, server_ok;
	if (FAILED(hr)) {
		Log(L"WOWPPC native COM initialization failed", hr);
		return FALSE;
	}
	client_ok = TestX86Client();
	server_ok = TestX86Server();
	CoUninitialize();
	return client_ok && server_ok;
}
