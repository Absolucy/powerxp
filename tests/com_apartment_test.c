/* Exercise the standard IStream proxy between XP STA and MTA apartments. */
#define COBJMACROS
#include <windows.h>
#include <objbase.h>
#include <objidl.h>
#include <string.h>

void Log(LPCWSTR message, DWORD value);

static const IID test_iid_unknown = { 0, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static const IID test_iid_stream = { 0x0c, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static const IID test_iid_sequential = {
	0x0c733a30, 0x2a1c, 0x11ce, { 0xad, 0xe5, 0, 0xaa, 0, 0x44, 0x77, 0x3d }
};

typedef struct _TEST_STREAM {
	IStream iface;
	LONG references;
	DWORD owner_thread;
	DWORD last_call_thread;
	BYTE data[64];
	ULONG size;
	ULONG offset;
	LONG writes;
} TEST_STREAM;

static HRESULT WINAPI StreamQuery(IStream *iface, REFIID iid, void **result)
{
	if (!result)
		return E_POINTER;
	*result = NULL;
	if (!IsEqualIID(iid, &test_iid_unknown) && !IsEqualIID(iid, &test_iid_sequential) &&
	    !IsEqualIID(iid, &test_iid_stream))
		return E_NOINTERFACE;
	*result = iface;
	IStream_AddRef(iface);
	return S_OK;
}

static ULONG WINAPI StreamAddRef(IStream *iface)
{
	TEST_STREAM *stream = (TEST_STREAM *)iface;
	return InterlockedIncrement(&stream->references);
}

static ULONG WINAPI StreamRelease(IStream *iface)
{
	TEST_STREAM *stream = (TEST_STREAM *)iface;
	return InterlockedDecrement(&stream->references);
}

static HRESULT WINAPI StreamRead(IStream *iface, void *data, ULONG length, ULONG *read)
{
	TEST_STREAM *stream = (TEST_STREAM *)iface;
	ULONG available = stream->size - stream->offset;
	if (read)
		*read = 0;
	if (!data && length)
		return STG_E_INVALIDPOINTER;
	if (length > available)
		length = available;
	if (length)
		CopyMemory(data, stream->data + stream->offset, length);
	stream->offset += length;
	stream->last_call_thread = GetCurrentThreadId();
	if (read)
		*read = length;
	return length ? S_OK : S_FALSE;
}

static HRESULT WINAPI StreamWrite(IStream *iface, const void *data, ULONG length, ULONG *written)
{
	TEST_STREAM *stream = (TEST_STREAM *)iface;
	if (written)
		*written = 0;
	if (!data && length)
		return STG_E_INVALIDPOINTER;
	if (length > sizeof(stream->data) - stream->offset)
		return STG_E_MEDIUMFULL;
	if (length)
		CopyMemory(stream->data + stream->offset, data, length);
	stream->offset += length;
	if (stream->offset > stream->size)
		stream->size = stream->offset;
	stream->last_call_thread = GetCurrentThreadId();
	InterlockedIncrement(&stream->writes);
	if (written)
		*written = length;
	return S_OK;
}

static HRESULT WINAPI StreamSeek(IStream *iface, LARGE_INTEGER move, DWORD origin,
	                             ULARGE_INTEGER *position)
{
	TEST_STREAM *stream = (TEST_STREAM *)iface;
	LONGLONG base, next;
	if (origin == STREAM_SEEK_SET)
		base = 0;
	else if (origin == STREAM_SEEK_CUR)
		base = stream->offset;
	else if (origin == STREAM_SEEK_END)
		base = stream->size;
	else
		return STG_E_INVALIDFUNCTION;
	next = base + move.QuadPart;
	if (next < 0 || next > sizeof(stream->data))
		return STG_E_INVALIDFUNCTION;
	stream->offset = (ULONG)next;
	stream->last_call_thread = GetCurrentThreadId();
	if (position)
		position->QuadPart = next;
	return S_OK;
}

static HRESULT WINAPI StreamSetSize(IStream *iface, ULARGE_INTEGER size)
{
	TEST_STREAM *stream = (TEST_STREAM *)iface;
	if (size.QuadPart > sizeof(stream->data))
		return STG_E_MEDIUMFULL;
	stream->size = (ULONG)size.QuadPart;
	if (stream->offset > stream->size)
		stream->offset = stream->size;
	return S_OK;
}

static HRESULT WINAPI StreamCopyTo(IStream *iface, IStream *destination, ULARGE_INTEGER count,
	                               ULARGE_INTEGER *read, ULARGE_INTEGER *written)
{
	TEST_STREAM *stream = (TEST_STREAM *)iface;
	ULONG length = stream->size - stream->offset;
	ULONG copied = 0;
	HRESULT hr;
	if (read)
		read->QuadPart = 0;
	if (written)
		written->QuadPart = 0;
	if (!destination)
		return STG_E_INVALIDPOINTER;
	if (count.QuadPart < length)
		length = (ULONG)count.QuadPart;
	hr = IStream_Write(destination, stream->data + stream->offset, length, &copied);
	if (FAILED(hr))
		return hr;
	stream->offset += length;
	stream->last_call_thread = GetCurrentThreadId();
	if (read)
		read->QuadPart = length;
	if (written)
		written->QuadPart = copied;
	return copied == length ? S_OK : STG_E_MEDIUMFULL;
}

static HRESULT WINAPI StreamCommit(IStream *iface, DWORD flags) { return S_OK; }
static HRESULT WINAPI StreamRevert(IStream *iface) { return STG_E_REVERTED; }
static HRESULT WINAPI StreamLock(IStream *iface, ULARGE_INTEGER offset,
	                             ULARGE_INTEGER count, DWORD flags) { return STG_E_INVALIDFUNCTION; }
static HRESULT WINAPI StreamUnlock(IStream *iface, ULARGE_INTEGER offset,
	                               ULARGE_INTEGER count, DWORD flags) { return STG_E_INVALIDFUNCTION; }

static HRESULT WINAPI StreamStat(IStream *iface, STATSTG *stat, DWORD flags)
{
	TEST_STREAM *stream = (TEST_STREAM *)iface;
	if (!stat)
		return STG_E_INVALIDPOINTER;
	ZeroMemory(stat, sizeof(*stat));
	stat->type = STGTY_STREAM;
	stat->cbSize.QuadPart = stream->size;
	return S_OK;
}

static HRESULT WINAPI StreamClone(IStream *iface, IStream **copy)
{
	if (copy)
		*copy = NULL;
	return E_NOTIMPL;
}

static const IStreamVtbl stream_vtable = {
	StreamQuery, StreamAddRef, StreamRelease, StreamRead, StreamWrite, StreamSeek,
	StreamSetSize, StreamCopyTo, StreamCommit, StreamRevert, StreamLock,
	StreamUnlock, StreamStat, StreamClone
};

typedef struct _APARTMENT_TEST {
	TEST_STREAM sta_stream;
	TEST_STREAM mta_stream;
	IStream *sta_marshaled;
	IStream *mta_marshaled;
	HANDLE sta_ready;
	HANDLE mta_ready;
	HANDLE mta_complete;
	HANDLE stop;
	DWORD sta_thread;
	DWORD mta_thread;
	HRESULT sta_result;
	HRESULT mta_result;
	LPCWSTR stage;
} APARTMENT_TEST;

static void InitStream(TEST_STREAM *stream)
{
	ZeroMemory(stream, sizeof(*stream));
	stream->iface.lpVtbl = &stream_vtable;
	stream->references = 1;
	stream->owner_thread = GetCurrentThreadId();
}

static DWORD WINAPI StaThread(void *argument)
{
	APARTMENT_TEST *test = (APARTMENT_TEST *)argument;
	MSG message;
	DWORD result;
	IStream *proxy = NULL;
	LARGE_INTEGER move;
	ULONG written;
	test->sta_thread = GetCurrentThreadId();
	test->sta_result = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	if (FAILED(test->sta_result)) {
		test->stage = L"STA CoInitializeEx";
		SetEvent(test->sta_ready);
		return 1;
	}
	if (CoInitializeEx(NULL, COINIT_MULTITHREADED) != RPC_E_CHANGED_MODE) {
		test->sta_result = E_UNEXPECTED;
		test->stage = L"STA changed mode";
		SetEvent(test->sta_ready);
		CoUninitialize();
		return 1;
	}
	InitStream(&test->sta_stream);
	test->sta_result = CoMarshalInterThreadInterfaceInStream(&test_iid_stream,
		&test->sta_stream.iface, &test->sta_marshaled);
	if (FAILED(test->sta_result)) {
		test->stage = L"STA marshal";
		SetEvent(test->sta_ready);
		CoUninitialize();
		return 1;
	}
	SetEvent(test->sta_ready);
	for (;;) {
		HANDLE events[] = { test->stop, test->mta_ready };
		result = MsgWaitForMultipleObjects(2, events, FALSE, 100, QS_ALLINPUT);
		if (result == WAIT_OBJECT_0)
			break;
		if (result == WAIT_OBJECT_0 + 1) {
			ResetEvent(test->mta_ready);
			test->sta_result = CoGetInterfaceAndReleaseStream(test->mta_marshaled,
				&test_iid_stream, (void **)&proxy);
			test->mta_marshaled = NULL;
			if (SUCCEEDED(test->sta_result)) {
				move.QuadPart = 0;
				test->sta_result = IStream_Seek(proxy, move, STREAM_SEEK_END, NULL);
				if (SUCCEEDED(test->sta_result))
					test->sta_result = IStream_Write(proxy, "STA", 3, &written);
				if (SUCCEEDED(test->sta_result) && written != 3)
					test->sta_result = E_UNEXPECTED;
				IStream_Release(proxy);
			}
			SetEvent(test->mta_complete);
		}
		while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE)) {
			TranslateMessage(&message);
			DispatchMessageW(&message);
		}
	}
	CoUninitialize();
	return FAILED(test->sta_result) ? 1 : 0;
}

static DWORD WINAPI MtaThread(void *argument)
{
	APARTMENT_TEST *test = (APARTMENT_TEST *)argument;
	IStream *proxy = NULL;
	IStream *marshalled = NULL;
	HANDLE ready;
	LARGE_INTEGER move;
	ULARGE_INTEGER position, count, read, written;
	STATSTG stat;
	BYTE buffer[8] = {0};
	ULONG size;
	DWORD index;
	test->mta_thread = GetCurrentThreadId();
	test->mta_result = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (FAILED(test->mta_result)) {
		test->stage = L"MTA CoInitializeEx";
		return 1;
	}
	if (CoInitializeEx(NULL, COINIT_APARTMENTTHREADED) != RPC_E_CHANGED_MODE) {
		test->mta_result = E_UNEXPECTED;
		test->stage = L"MTA changed mode";
		goto done;
	}
	ready = test->sta_ready;
	test->mta_result = CoWaitForMultipleHandles(0, 10000, 1, &ready, &index);
	if (FAILED(test->mta_result) || index != 0) {
		test->stage = L"MTA CoWaitForMultipleHandles";
		goto done;
	}
	if (FAILED(test->sta_result)) {
		test->mta_result = test->sta_result;
		test->stage = L"STA setup";
		goto done;
	}
	test->mta_result = CoGetInterfaceAndReleaseStream(test->sta_marshaled,
		&test_iid_stream, (void **)&proxy);
	test->sta_marshaled = NULL;
	if (FAILED(test->mta_result)) {
		test->stage = L"MTA unmarshal STA stream";
		goto done;
	}
	test->mta_result = IStream_Write(proxy, "PPC", 3, &size);
	if (FAILED(test->mta_result) || size != 3 || test->sta_stream.last_call_thread != test->sta_thread) {
		test->stage = L"MTA to STA Write";
		if (SUCCEEDED(test->mta_result)) test->mta_result = E_UNEXPECTED;
		goto done;
	}
	move.QuadPart = -3;
	test->mta_result = IStream_Seek(proxy, move, STREAM_SEEK_END, &position);
	if (FAILED(test->mta_result) || position.QuadPart != 0) {
		test->stage = L"MTA to STA Seek";
		if (SUCCEEDED(test->mta_result)) test->mta_result = E_UNEXPECTED;
		goto done;
	}
	test->mta_result = IStream_Read(proxy, buffer, 3, &size);
	if (FAILED(test->mta_result) || size != 3 || memcmp(buffer, "PPC", 3)) {
		test->stage = L"MTA to STA Read";
		if (SUCCEEDED(test->mta_result)) test->mta_result = E_UNEXPECTED;
		goto done;
	}
	test->mta_result = IStream_Stat(proxy, &stat, STATFLAG_NONAME);
	if (FAILED(test->mta_result) || stat.type != STGTY_STREAM || stat.cbSize.QuadPart != 3) {
		test->stage = L"MTA to STA Stat";
		if (SUCCEEDED(test->mta_result)) test->mta_result = E_UNEXPECTED;
		goto done;
	}
	{
		IStream *clone = NULL;
		HRESULT hr = IStream_Clone(proxy, &clone);
		if (hr != E_NOTIMPL || clone) {
			if (clone)
				IStream_Release(clone);
			test->stage = L"MTA to STA error return";
			test->mta_result = E_UNEXPECTED;
			goto done;
		}
	}
	InitStream(&test->mta_stream);
	move.QuadPart = 0;
	test->mta_result = IStream_Seek(proxy, move, STREAM_SEEK_SET, NULL);
	count.QuadPart = 3;
	if (SUCCEEDED(test->mta_result))
		test->mta_result = IStream_CopyTo(proxy, &test->mta_stream.iface, count,
			&read, &written);
	if (FAILED(test->mta_result) || read.QuadPart != 3 || written.QuadPart != 3 ||
	    test->mta_stream.writes != 1 || memcmp(test->mta_stream.data, "PPC", 3) ||
	    test->mta_stream.last_call_thread == test->sta_thread) {
		test->stage = L"STA callback into MTA";
		if (SUCCEEDED(test->mta_result)) test->mta_result = E_UNEXPECTED;
		goto done;
	}
	test->mta_result = CoMarshalInterThreadInterfaceInStream(&test_iid_stream,
		&test->mta_stream.iface, &marshalled);
	if (FAILED(test->mta_result)) {
		test->stage = L"MTA marshal";
		goto done;
	}
	test->mta_marshaled = marshalled;
	SetEvent(test->mta_ready);
	if (WaitForSingleObject(test->mta_complete, 10000) != WAIT_OBJECT_0) {
		test->stage = L"STA to MTA timeout";
		test->mta_result = RPC_E_TIMEOUT;
		goto done;
	}
	if (FAILED(test->sta_result) || test->mta_stream.writes != 2 ||
	    test->mta_stream.size != 6 || memcmp(test->mta_stream.data, "PPCSTA", 6) ||
	    test->mta_stream.last_call_thread == test->sta_thread) {
		test->stage = L"STA to MTA Write";
		test->mta_result = FAILED(test->sta_result) ? test->sta_result : E_UNEXPECTED;
		goto done;
	}
	Log(L"COM STA and MTA stream calls OK", test->sta_thread);
	done:
	if (proxy)
		IStream_Release(proxy);
	CoUninitialize();
	return FAILED(test->mta_result) ? 1 : 0;
}

BOOL TestComApartments(void)
{
	APARTMENT_TEST *test = (APARTMENT_TEST *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY,
	                                                 sizeof(*test));
	HANDLE sta = NULL, mta = NULL;
	DWORD sta_exit = 1, mta_exit = 1;
	BOOL joined_sta = FALSE, joined_mta = FALSE;
	BOOL ok = FALSE;
	if (!test) {
		Log(L"COM apartment allocation", GetLastError());
		return FALSE;
	}
	test->sta_result = E_FAIL;
	test->mta_result = E_FAIL;
	test->sta_ready = CreateEventW(NULL, TRUE, FALSE, NULL);
	test->mta_ready = CreateEventW(NULL, TRUE, FALSE, NULL);
	test->mta_complete = CreateEventW(NULL, TRUE, FALSE, NULL);
	test->stop = CreateEventW(NULL, TRUE, FALSE, NULL);
	if (!test->sta_ready || !test->mta_ready || !test->mta_complete || !test->stop)
		goto done;
	sta = CreateThread(NULL, 0, StaThread, test, 0, NULL);
	if (!sta)
		goto done;
	mta = CreateThread(NULL, 0, MtaThread, test, 0, NULL);
	if (!mta)
		goto done;
	if (WaitForSingleObject(mta, 20000) != WAIT_OBJECT_0) {
		test->stage = L"MTA timeout";
		test->mta_result = RPC_E_TIMEOUT;
		goto done;
	}
	joined_mta = TRUE;
	GetExitCodeThread(mta, &mta_exit);
	ok = !mta_exit && SUCCEEDED(test->mta_result) && SUCCEEDED(test->sta_result);
done:
	if (test->stop)
		SetEvent(test->stop);
	if (sta && WaitForSingleObject(sta, 5000) == WAIT_OBJECT_0) {
		joined_sta = TRUE;
		GetExitCodeThread(sta, &sta_exit);
	}
	ok = ok && !sta_exit;
	if (!ok)
		Log(test->stage ? test->stage : L"COM apartment setup", FAILED(test->mta_result) ?
		    test->mta_result : test->sta_result);
	if (sta)
		CloseHandle(sta);
	if (mta)
		CloseHandle(mta);
	/* A timed-out call may still use the shared state. The service test
	 * process exits after failure, so retain it until both threads finish. */
	if ((!sta || joined_sta) && (!mta || joined_mta)) {
		if (test->sta_ready)
			CloseHandle(test->sta_ready);
		if (test->mta_ready)
			CloseHandle(test->mta_ready);
		if (test->mta_complete)
			CloseHandle(test->mta_complete);
		if (test->stop)
			CloseHandle(test->stop);
		HeapFree(GetProcessHeap(), 0, test);
	}
	return ok;
}
