/* Exercise COM's global interface table, stream marshal lifecycle and ROT. */
#define COBJMACROS
#include <windows.h>
#include <objbase.h>
#include <string.h>

void Log(LPCWSTR message, DWORD value);

static const IID iid_unknown = {0, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
static const IID iid_git = {0x146, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
static const CLSID clsid_git = {0x323, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
static const WCHAR rot_name[] = L"PowerXP COM protocol test";

BOOL TestComProtocolClient(void)
{
	IRunningObjectTable *rot = NULL;
	IMoniker *moniker = NULL;
	IUnknown *found = NULL, *queried = NULL;
	HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	BOOL ok = FALSE;
	if (FAILED(hr)) {
		Log(L"COM ROT client initialize failed", hr);
		return FALSE;
	}
	hr = GetRunningObjectTable(0, &rot);
	if (FAILED(hr)) {
		Log(L"COM ROT client open failed", hr);
		goto done;
	}
	hr = CreateItemMoniker(L"!", rot_name, &moniker);
	if (FAILED(hr)) {
		Log(L"COM ROT client moniker failed", hr);
		goto done;
	}
	hr = IRunningObjectTable_IsRunning(rot, moniker);
	if (hr != S_OK) {
		Log(L"COM ROT client IsRunning failed", hr);
		goto done;
	}
	hr = IRunningObjectTable_GetObject(rot, moniker, &found);
	if (FAILED(hr) || !found) {
		Log(L"COM ROT client GetObject failed", hr);
		goto done;
	}
	hr = IUnknown_QueryInterface(found, &iid_unknown, (void **)&queried);
	if (FAILED(hr) || !queried) {
		Log(L"COM ROT client QueryInterface failed", hr);
		goto done;
	}
	Log(L"COM ROT cross-process lookup OK", GetCurrentProcessId());
	ok = TRUE;
done:
	if (queried)
		IUnknown_Release(queried);
	if (found)
		IUnknown_Release(found);
	if (moniker)
		IMoniker_Release(moniker);
	if (rot)
		IRunningObjectTable_Release(rot);
	CoUninitialize();
	return ok;
}

typedef struct {
	IUnknown iface;
	LONG refs;
	LONG queries;
} TEST_OBJECT;

static HRESULT WINAPI ObjectQuery(IUnknown *self, REFIID iid, void **out)
{
	TEST_OBJECT *object = (TEST_OBJECT *)self;
	if (!out)
		return E_POINTER;
	*out = NULL;
	if (!IsEqualIID(iid, &iid_unknown))
		return E_NOINTERFACE;
	InterlockedIncrement(&object->queries);
	InterlockedIncrement(&object->refs);
	*out = self;
	return S_OK;
}

static ULONG WINAPI ObjectAddRef(IUnknown *self)
{
	return InterlockedIncrement(&((TEST_OBJECT *)self)->refs);
}

static ULONG WINAPI ObjectRelease(IUnknown *self)
{
	return InterlockedDecrement(&((TEST_OBJECT *)self)->refs);
}

static IUnknownVtbl object_vtable = {ObjectQuery, ObjectAddRef, ObjectRelease};

static BOOL TestGit(TEST_OBJECT *object)
{
	IGlobalInterfaceTable *git = NULL;
	IUnknown *retrieved = NULL;
	DWORD cookie = 0;
	DWORD revoked;
	HRESULT hr;
	BOOL ok = FALSE;
	hr = CoCreateInstance(&clsid_git, NULL, CLSCTX_INPROC_SERVER, &iid_git, (void **)&git);
	if (FAILED(hr) || !git) {
		Log(L"COM GIT create failed", hr);
		goto done;
	}
	hr = IGlobalInterfaceTable_RegisterInterfaceInGlobal(git, &object->iface, &iid_unknown, &cookie);
	if (FAILED(hr) || !cookie) {
		Log(L"COM GIT register failed", hr);
		goto done;
	}
	hr = IGlobalInterfaceTable_GetInterfaceFromGlobal(git, cookie, &iid_unknown, (void **)&retrieved);
	if (FAILED(hr) || !retrieved) {
		Log(L"COM GIT lookup failed", hr);
		goto done;
	}
	IUnknown_Release(retrieved);
	retrieved = NULL;
	hr = IGlobalInterfaceTable_RevokeInterfaceFromGlobal(git, cookie);
	if (FAILED(hr)) {
		Log(L"COM GIT revoke failed", hr);
		goto done;
	}
	revoked = cookie;
	cookie = 0;
	hr = IGlobalInterfaceTable_GetInterfaceFromGlobal(git, revoked, &iid_unknown, (void **)&retrieved);
	if (SUCCEEDED(hr) || retrieved) {
		Log(L"COM GIT stale cookie succeeded", hr);
		goto done;
	}
	Log(L"COM GIT register and revoke OK", object->queries);
	ok = TRUE;
done:
	if (retrieved)
		IUnknown_Release(retrieved);
	if (cookie)
		IGlobalInterfaceTable_RevokeInterfaceFromGlobal(git, cookie);
	if (git)
		IGlobalInterfaceTable_Release(git);
	return ok;
}

static BOOL TestMarshalRelease(TEST_OBJECT *object)
{
	IStream *stream = NULL;
	LARGE_INTEGER zero;
	HRESULT hr;
	BOOL ok = FALSE;
	zero.QuadPart = 0;
	hr = CreateStreamOnHGlobal(NULL, TRUE, &stream);
	if (FAILED(hr) || !stream) {
		Log(L"COM stream create failed", hr);
		goto done;
	}
	hr = CoMarshalInterface(stream, &iid_unknown, &object->iface, MSHCTX_LOCAL, NULL, MSHLFLAGS_TABLESTRONG);
	if (FAILED(hr)) {
		Log(L"COM stream marshal failed", hr);
		goto done;
	}
	hr = IStream_Seek(stream, zero, STREAM_SEEK_SET, NULL);
	if (FAILED(hr)) {
		Log(L"COM stream rewind failed", hr);
		goto done;
	}
	hr = CoReleaseMarshalData(stream);
	if (FAILED(hr)) {
		Log(L"COM release marshal data failed", hr);
		goto done;
	}
	Log(L"COM marshal and release OK", object->queries);
	ok = TRUE;
done:
	if (stream)
		IStream_Release(stream);
	return ok;
}

static BOOL TestRot(TEST_OBJECT *object)
{
	IRunningObjectTable *rot = NULL;
	IMoniker *moniker = NULL;
	IUnknown *found = NULL;
	FILETIME change, result;
	DWORD cookie = 0;
	HRESULT hr;
	BOOL ok = FALSE;
	WCHAR path[MAX_PATH];
	WCHAR command[] = L"com-protocol-child --com-protocol-client";
	STARTUPINFOW startup = {sizeof(startup)};
	PROCESS_INFORMATION process;
	DWORD exit_code = 1;
	hr = GetRunningObjectTable(0, &rot);
	if (FAILED(hr) || !rot) {
		Log(L"COM ROT open failed", hr);
		goto done;
	}
	hr = CreateItemMoniker(L"!", rot_name, &moniker);
	if (FAILED(hr) || !moniker) {
		Log(L"COM ROT moniker failed", hr);
		goto done;
	}
	hr = IRunningObjectTable_IsRunning(rot, moniker);
	if (hr != S_FALSE) {
		Log(L"COM ROT preexisting registration", hr);
		goto done;
	}
	hr = IRunningObjectTable_Register(rot, ROTFLAGS_REGISTRATIONKEEPSALIVE,
	                                 &object->iface, moniker, &cookie);
	if (FAILED(hr) || !cookie) {
		Log(L"COM ROT register failed", hr);
		goto done;
	}
	hr = IRunningObjectTable_IsRunning(rot, moniker);
	if (hr != S_OK) {
		Log(L"COM ROT IsRunning failed", hr);
		goto done;
	}
	hr = IRunningObjectTable_GetObject(rot, moniker, &found);
	if (FAILED(hr) || !found) {
		Log(L"COM ROT GetObject failed", hr);
		goto done;
	}
	IUnknown_Release(found);
	found = NULL;
	if (!GetModuleFileNameW(NULL, path, MAX_PATH) ||
	    !CreateProcessW(path, command, NULL, NULL, FALSE, 0, NULL, NULL, &startup, &process)) {
		Log(L"COM ROT client launch failed", GetLastError());
		goto done;
	}
	CloseHandle(process.hThread);
	if (WaitForSingleObject(process.hProcess, 20000) != WAIT_OBJECT_0 ||
	    !GetExitCodeProcess(process.hProcess, &exit_code) || exit_code) {
		Log(L"COM ROT client process failed", exit_code);
		CloseHandle(process.hProcess);
		goto done;
	}
	CloseHandle(process.hProcess);
	GetSystemTimeAsFileTime(&change);
	hr = IRunningObjectTable_NoteChangeTime(rot, cookie, &change);
	if (FAILED(hr)) {
		Log(L"COM ROT NoteChangeTime failed", hr);
		goto done;
	}
	hr = IRunningObjectTable_GetTimeOfLastChange(rot, moniker, &result);
	if (FAILED(hr) || memcmp(&change, &result, sizeof(change))) {
		Log(L"COM ROT GetTimeOfLastChange failed", hr);
		goto done;
	}
	hr = IRunningObjectTable_Revoke(rot, cookie);
	if (FAILED(hr)) {
		Log(L"COM ROT revoke failed", hr);
		goto done;
	}
	cookie = 0;
	hr = IRunningObjectTable_IsRunning(rot, moniker);
	if (hr != S_FALSE) {
		Log(L"COM ROT stale registration", hr);
		goto done;
	}
	Log(L"COM ROT lifecycle OK", object->queries);
	ok = TRUE;
done:
	if (found)
		IUnknown_Release(found);
	if (cookie)
		IRunningObjectTable_Revoke(rot, cookie);
	if (moniker)
		IMoniker_Release(moniker);
	if (rot)
		IRunningObjectTable_Release(rot);
	return ok;
}

BOOL TestComProtocol(void)
{
	TEST_OBJECT object = {{&object_vtable}, 1, 0};
	HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	BOOL ok;
	if (FAILED(hr)) {
		Log(L"COM protocol initialize failed", hr);
		return FALSE;
	}
	ok = TestGit(&object);
	if (!TestMarshalRelease(&object))
		ok = FALSE;
	if (!TestRot(&object))
		ok = FALSE;
	if (object.refs != 1) {
		Log(L"COM protocol leaked object refs", object.refs);
		ok = FALSE;
	}
	CoUninitialize();
	return ok;
}
