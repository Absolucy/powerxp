/* Exercise the local endpoint mapper and the COM activation service in RpcSs. */
#define COBJMACROS
#include <windows.h>
#include <objbase.h>
#include <rpc.h>
#include <rpcdcep.h>

void Log(LPCWSTR message, DWORD value);

static const CLSID testClass = { 0xd4e7f140, 0x752e, 0x4190, {0xa5,0x83,0x48,0xec,0x38,0x3c,0x28,0x73} };
static const IID unknownId = { 0, 0, 0, {0xc0,0,0,0,0,0,0,0x46} };
static const IID factoryId = { 1, 0, 0, {0xc0,0,0,0,0,0,0,0x46} };
static LONG creations;

static BOOL TestEndpoints(void)
{
	RPC_SERVER_INTERFACE server = {
		sizeof(server), { {0}, {1,0} },
		{ {0x8a885d04,0x1ceb,0x11c9,{0x9f,0xe8,0x08,0x00,0x2b,0x10,0x48,0x60}}, {2,0} }
	};
	RPC_CLIENT_INTERFACE client = { sizeof(client) };
	RPC_BINDING_VECTOR *bindings = NULL;
	RPC_BINDING_HANDLE query = NULL;
	LPWSTR binding = NULL, actual = NULL, expected = NULL;
	RPC_STATUS err, cleanup;
	BOOL registered = FALSE;
	LPCWSTR stage = L"RpcServerUseProtseqW";

	server.InterfaceId.SyntaxGUID = testClass;
	client.InterfaceId = server.InterfaceId;
	client.TransferSyntax = server.TransferSyntax;
	err = RpcServerUseProtseqW(L"ncalrpc", RPC_C_PROTSEQ_MAX_REQS_DEFAULT, NULL);
	if (err)
		goto done;
	stage = L"RpcServerInqBindings";
	err = RpcServerInqBindings(&bindings);
	if (err)
		goto done;
	if (bindings->Count != 1) {
		err = ERROR_INVALID_DATA;
		goto done;
	}
	stage = L"RpcEpRegisterW";
	err = RpcEpRegisterW(&server, bindings, NULL, L"PowerXP endpoint test");
	if (err)
		goto done;
	registered = TRUE;
	stage = L"RpcBindingFromStringBindingW";
	err = RpcBindingFromStringBindingW(L"ncalrpc:", &query);
	if (err)
		goto done;
	stage = L"RpcEpResolveBinding";
	err = RpcEpResolveBinding(query, &client);
	if (err)
		goto done;
	stage = L"RPC resolved endpoint mismatch";
	/* A dynamic server binding omits its endpoint from the printable form. */
	err = I_RpcBindingInqDynamicEndpointW(bindings->BindingH[0], &expected);
	if (!err)
		err = RpcBindingToStringBindingW(query, &binding);
	if (!err)
		err = RpcStringBindingParseW(binding, NULL, NULL, NULL, &actual, NULL);
	if (!err && (!expected || !actual || !*expected || lstrcmpiW(expected, actual)))
		err = ERROR_INVALID_DATA;
done:
	if (binding)
		RpcStringFreeW(&binding);
	if (actual)
		RpcStringFreeW(&actual);
	if (expected)
		RpcStringFreeW(&expected);
	if (query)
		RpcBindingFree(&query);
	if (registered) {
		cleanup = RpcEpUnregister(&server, bindings, NULL);
		if (!err && cleanup) {
			stage = L"RpcEpUnregister";
			err = cleanup;
		}
	}
	if (bindings)
		RpcBindingVectorFree(&bindings);
	Log(err ? stage : L"RPC endpoint roundtrip OK", err);
	return !err;
}

/* Static lifetime. The factory doubles as the IUnknown returned to the client. */
static ULONG WINAPI AddRef(IClassFactory *self) { return 2; }
static ULONG WINAPI Release(IClassFactory *self) { return 1; }

static HRESULT WINAPI Query(IClassFactory *self, REFIID iid, void **result)
{
	*result = NULL;
	if (!IsEqualIID(iid, &unknownId) && !IsEqualIID(iid, &factoryId))
		return E_NOINTERFACE;
	*result = self;
	AddRef(self);
	return S_OK;
}

static HRESULT WINAPI Create(IClassFactory *self, IUnknown *outer, REFIID iid, void **result)
{
	if (outer)
		return CLASS_E_NOAGGREGATION;
	InterlockedIncrement(&creations);
	return Query(self, iid, result);
}

static HRESULT WINAPI Lock(IClassFactory *self, BOOL lock) { return S_OK; }

static BOOL RunComClient(REFCLSID clsid)
{
	IUnknown *object = NULL;
	IClassFactory *factory = NULL;
	HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (FAILED(hr)) {
		Log(L"COM client initialize failed", hr);
		return FALSE;
	}

	/* The combined activation path and the marshalled class factory use
	 * different RPC interfaces. Exercise both from outside the server. */
	hr = CoCreateInstance(clsid, NULL, CLSCTX_LOCAL_SERVER, &unknownId, (void **)&object);
	if (SUCCEEDED(hr) && object) {
		IUnknown_Release(object);
		object = NULL;
		hr = CoGetClassObject(clsid, CLSCTX_LOCAL_SERVER, NULL, &factoryId, (void **)&factory);
		if (SUCCEEDED(hr) && factory) {
			hr = IClassFactory_CreateInstance(factory, NULL, &unknownId, (void **)&object);
			IClassFactory_Release(factory);
		}
	}
	if (SUCCEEDED(hr) && object)
		IUnknown_Release(object);
	else if (SUCCEEDED(hr))
		hr = E_UNEXPECTED;
	CoUninitialize();
	if (FAILED(hr))
		Log(L"COM client failed", hr);
	return SUCCEEDED(hr);
}

static IClassFactoryVtbl vtable = { Query, AddRef, Release, Create, Lock };
static IClassFactory factory = { &vtable };
static const CLSID demandClass = { 0x0c152ff6, 0xfa55, 0x47ff, {0xab,0x21,0x15,0x10,0x8a,0x25,0x70,0x69} };
static const WCHAR doneEvent[] = L"PowerXpTest.ComRelease";
static const WCHAR stoppedEvent[] = L"PowerXpTest.ComStopped";

BOOL TestComClient(void)
{
	return RunComClient(&testClass);
}

/* This process is launched by RpcSs through the LocalServer32 registration. */
BOOL TestComServer(void)
{
	HANDLE done = OpenEventW(SYNCHRONIZE, FALSE, doneEvent);
	HANDLE stopped = OpenEventW(EVENT_MODIFY_STATE, FALSE, stoppedEvent);
	DWORD cookie;
	BOOL ok = FALSE;
	if (done && stopped && SUCCEEDED(CoInitializeEx(NULL, COINIT_MULTITHREADED))) {
		HRESULT hr = CoRegisterClassObject(&demandClass, (IUnknown *)&factory, CLSCTX_LOCAL_SERVER,
		                                   REGCLS_MULTIPLEUSE, &cookie);
		if (SUCCEEDED(hr)) {
			ok = WaitForSingleObject(done, 20000) == WAIT_OBJECT_0 &&
			     InterlockedCompareExchange(&creations, 0, 0) == 2;
			if (FAILED(CoRevokeClassObject(cookie)))
				ok = FALSE;
		}
		CoUninitialize();
		if (ok) {
			Log(L"COM LocalServer32 OK", GetCurrentProcessId());
			SetEvent(stopped);
		}
	}
	if (done)
		CloseHandle(done);
	if (stopped)
		CloseHandle(stopped);
	return ok;
}

static BOOL TestDemandActivation(void)
{
	WCHAR path[64] = L"CLSID\\", command[MAX_PATH + 32] = L"\"";
	HKEY cls = NULL, server = NULL;
	HANDLE done = NULL, stopped = NULL;
	DWORD length, disposition, err = ERROR_GEN_FAILURE;
	BOOL ok = FALSE;

	length = GetModuleFileNameW(NULL, command + 1, MAX_PATH);
	if (!length || length >= MAX_PATH || !StringFromGUID2(&demandClass, path + 6, 58))
		return FALSE;
	lstrcatW(command, L"\" --com-server");
	done = CreateEventW(NULL, TRUE, FALSE, doneEvent);
	if (!done || GetLastError() == ERROR_ALREADY_EXISTS)
		goto cleanup;
	stopped = CreateEventW(NULL, TRUE, FALSE, stoppedEvent);
	if (!stopped || GetLastError() == ERROR_ALREADY_EXISTS)
		goto cleanup;
	err = RegCreateKeyExW(HKEY_CLASSES_ROOT, path, 0, NULL, REG_OPTION_VOLATILE,
	                      KEY_ALL_ACCESS, NULL, &cls, &disposition);
	if (err || disposition != REG_CREATED_NEW_KEY)
		goto cleanup;

	err = RegCreateKeyExW(cls, L"LocalServer32", 0, NULL, REG_OPTION_VOLATILE,
	                      KEY_SET_VALUE, NULL, &server, NULL);
	if (!err) {
		err = RegSetValueExW(server, NULL, 0, REG_SZ, (BYTE *)command,
		                     (lstrlenW(command) + 1) * sizeof(WCHAR));
		RegCloseKey(server);
		if (!err) {
			ok = RunComClient(&demandClass);
			SetEvent(done);
			if (ok && WaitForSingleObject(stopped, 10000) != WAIT_OBJECT_0)
				ok = FALSE;
		}
		if (RegDeleteKeyW(cls, L"LocalServer32") != ERROR_SUCCESS)
			ok = FALSE;
	}
	if (RegDeleteKeyW(HKEY_CLASSES_ROOT, path) != ERROR_SUCCESS)
		ok = FALSE;
cleanup:
	if (cls)
		RegCloseKey(cls);
	if (done)
		CloseHandle(done);
	if (stopped)
		CloseHandle(stopped);
	if (!ok)
		Log(L"COM LocalServer32 failed", err);
	return ok;
}

BOOL TestRpcSs(void)
{
	STARTUPINFOW si = { sizeof(si) };
	PROCESS_INFORMATION pi;
	WCHAR path[MAX_PATH], command[] = L"svctest.exe --com-client";
	HANDLE token = NULL;
	DWORD cookie, exitCode = 1;
	HRESULT hr;
	BOOL ok = FALSE;

	HANDLE ready = OpenEventW(SYNCHRONIZE, FALSE, L"Global\\ScmCreatedEvent");
	if (!ready || WaitForSingleObject(ready, 0) != WAIT_OBJECT_0) {
		Log(L"COM readiness event missing", GetLastError());
		if (ready) CloseHandle(ready);
		return FALSE;
	}
	CloseHandle(ready);
	if (!TestEndpoints())
		return FALSE;
	hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (FAILED(hr)) {
		Log(L"COM server initialize failed", hr);
		return FALSE;
	}
	hr = CoRegisterClassObject(&testClass, (IUnknown *)&factory, CLSCTX_LOCAL_SERVER,
	                           REGCLS_MULTIPLEUSE, &cookie);
	if (FAILED(hr)) {
		Log(L"CoRegisterClassObject failed", hr);
		CoUninitialize();
		return FALSE;
	}
	if (!GetModuleFileNameW(NULL, path, MAX_PATH) ||
	    !OpenProcessToken(GetCurrentProcess(), TOKEN_DUPLICATE | TOKEN_ASSIGN_PRIMARY | TOKEN_QUERY, &token) ||
	    !CreateProcessAsUserW(token, path, command, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
		Log(L"COM client launch failed", GetLastError());
	} else {
		CloseHandle(pi.hThread);
		if (WaitForSingleObject(pi.hProcess, 20000) != WAIT_OBJECT_0) {
			Log(L"COM client timeout", pi.dwProcessId);
			TerminateProcess(pi.hProcess, 1);
		} else if (!GetExitCodeProcess(pi.hProcess, &exitCode) || exitCode)
			Log(L"COM client exit", exitCode);
		else if (InterlockedCompareExchange(&creations, 0, 0) != 2)
			Log(L"COM server calls", creations);
		else
			ok = TRUE;
		CloseHandle(pi.hProcess);
	}
	if (token)
		CloseHandle(token);
	hr = CoRevokeClassObject(cookie);
	CoUninitialize();
	if (FAILED(hr)) {
		Log(L"CoRevokeClassObject failed", hr);
		return FALSE;
	}
	if (ok)
		Log(L"COM activation OK", pi.dwProcessId);
	return ok && TestDemandActivation();
}
