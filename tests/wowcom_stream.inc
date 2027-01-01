/* Compiled into the x86 and PowerPC test servers with identical behavior. */
static const IID wow_stream_id = { 0xc, 0, 0, { 0xc0, 0, 0, 0, 0, 0, 0, 0x46 } };
static DWORD wow_stream_stage;

typedef struct WOW_STREAM {
    IStream iface;
    volatile LONG refs;
    BYTE data[256];
    ULONG size;
    ULONG position;
} WOW_STREAM;

static BOOL WowGuidEqual(REFIID left, REFIID right)
{
    const BYTE *a = (const BYTE *)left, *b = (const BYTE *)right;
    unsigned i;
    for (i = 0; i < sizeof(GUID); ++i)
        if (a[i] != b[i])
            return FALSE;
    return TRUE;
}

static ULONG WINAPI WowStreamAddRef(IStream *self)
{
    WOW_STREAM *stream = (WOW_STREAM *)self;
    return InterlockedIncrement(&stream->refs);
}

static ULONG WINAPI WowStreamRelease(IStream *self)
{
    WOW_STREAM *stream = (WOW_STREAM *)self;
    LONG count = InterlockedDecrement(&stream->refs);
    if (!count)
        LocalFree(stream);
    return count;
}

static HRESULT WINAPI WowStreamQuery(IStream *self, REFIID iid, void **object)
{
    if (!object)
        return E_POINTER;
    *object = NULL;
    if (!WowGuidEqual(iid, &unknown_id) && !WowGuidEqual(iid, &wow_stream_id))
        return E_NOINTERFACE;
    *object = self;
    WowStreamAddRef(self);
    return S_OK;
}

static HRESULT WINAPI WowStreamRead(IStream *self, void *buffer, ULONG size, ULONG *read)
{
    WOW_STREAM *stream = (WOW_STREAM *)self;
    BYTE *out = (BYTE *)buffer;
    ULONG count, i;
    if (!out || !read)
        return STG_E_INVALIDPOINTER;
    count = stream->size - stream->position;
    if (count > size)
        count = size;
    for (i = 0; i < count; ++i)
        out[i] = stream->data[stream->position + i];
    stream->position += count;
    *read = count;
    return count == size ? S_OK : S_FALSE;
}

static HRESULT WINAPI WowStreamWrite(IStream *self, const void *buffer, ULONG size, ULONG *written)
{
    WOW_STREAM *stream = (WOW_STREAM *)self;
    const BYTE *in = (const BYTE *)buffer;
    ULONG i;
    if (!in || !written)
        return STG_E_INVALIDPOINTER;
    if (size > sizeof(stream->data) - stream->position)
        return STG_E_MEDIUMFULL;
    for (i = 0; i < size; ++i)
        stream->data[stream->position + i] = in[i];
    stream->position += size;
    if (stream->position > stream->size)
        stream->size = stream->position;
    *written = size;
    return S_OK;
}

static HRESULT WINAPI WowStreamSeek(IStream *self, LARGE_INTEGER move, DWORD origin,
    ULARGE_INTEGER *position)
{
    WOW_STREAM *stream = (WOW_STREAM *)self;
    LONGLONG base, target;
    if (origin == STREAM_SEEK_SET)
        base = 0;
    else if (origin == STREAM_SEEK_CUR)
        base = stream->position;
    else if (origin == STREAM_SEEK_END)
        base = stream->size;
    else
        return STG_E_INVALIDFUNCTION;
    target = base + move.QuadPart;
    if (target < 0 || target > sizeof(stream->data))
        return STG_E_INVALIDFUNCTION;
    stream->position = (ULONG)target;
    if (position)
        position->QuadPart = target;
    return S_OK;
}

static HRESULT WINAPI WowStreamSetSize(IStream *self, ULARGE_INTEGER size)
{
    WOW_STREAM *stream = (WOW_STREAM *)self;
    ULONG i;
    if (size.QuadPart > sizeof(stream->data))
        return STG_E_MEDIUMFULL;
    for (i = stream->size; i < size.LowPart; ++i)
        stream->data[i] = 0;
    stream->size = size.LowPart;
    if (stream->position > stream->size)
        stream->position = stream->size;
    return S_OK;
}

static HRESULT WINAPI WowStreamCopyTo(IStream *self, IStream *destination, ULARGE_INTEGER count,
    ULARGE_INTEGER *read, ULARGE_INTEGER *written)
{
    WOW_STREAM *stream = (WOW_STREAM *)self;
    ULONG available, sent = 0;
    HRESULT hr;
    if (!destination || !read || !written)
        return STG_E_INVALIDPOINTER;
    available = stream->size - stream->position;
    if (count.QuadPart < available)
        available = count.LowPart;
    hr = IStream_Write(destination, stream->data + stream->position, available, &sent);
    stream->position += sent;
    read->QuadPart = sent;
    written->QuadPart = sent;
    return hr;
}

static HRESULT WINAPI WowStreamCommit(IStream *self, DWORD flags)
{
    (void)self; (void)flags;
    return S_OK;
}

static HRESULT WINAPI WowStreamRevert(IStream *self)
{
    (void)self;
    return STG_E_REVERTED;
}

static HRESULT WINAPI WowStreamLock(IStream *self, ULARGE_INTEGER offset,
    ULARGE_INTEGER size, DWORD type)
{
    (void)self; (void)offset; (void)size; (void)type;
    return STG_E_INVALIDFUNCTION;
}

static HRESULT WINAPI WowStreamUnlock(IStream *self, ULARGE_INTEGER offset,
    ULARGE_INTEGER size, DWORD type)
{
    (void)self; (void)offset; (void)size; (void)type;
    return STG_E_INVALIDFUNCTION;
}

static HRESULT WINAPI WowStreamStat(IStream *self, STATSTG *stat, DWORD flags)
{
    WOW_STREAM *stream = (WOW_STREAM *)self;
    (void)flags;
    if (!stat)
        return STG_E_INVALIDPOINTER;
    ZeroMemory(stat, sizeof(*stat));
    stat->type = STGTY_STREAM;
    stat->cbSize.QuadPart = stream->size;
    return S_OK;
}

static HRESULT WINAPI WowStreamClone(IStream *self, IStream **clone)
{
    (void)self;
    if (clone)
        *clone = NULL;
    return E_NOTIMPL;
}

static IStreamVtbl wow_stream_vtable = {
    WowStreamQuery, WowStreamAddRef, WowStreamRelease, WowStreamRead, WowStreamWrite,
    WowStreamSeek, WowStreamSetSize, WowStreamCopyTo, WowStreamCommit, WowStreamRevert,
    WowStreamLock, WowStreamUnlock, WowStreamStat, WowStreamClone
};

static HRESULT WowStreamCreate(REFIID iid, void **object)
{
    WOW_STREAM *stream = (WOW_STREAM *)LocalAlloc(LPTR, sizeof(*stream));
    HRESULT hr;
    if (!stream)
        return E_OUTOFMEMORY;
    stream->iface.lpVtbl = &wow_stream_vtable;
    stream->refs = 1;
    hr = WowStreamQuery(&stream->iface, iid, object);
    WowStreamRelease(&stream->iface);
    return hr;
}

static HRESULT WowStreamRoundtrip(REFCLSID clsid)
{
	static const BYTE payload[] = { 0x80, 0, 1, 0xff, 0x55, 0xaa, 0x12, 0x34,
		0x89, 0x67, 0x45, 0x23, 0x10, 0xfe, 0xdc, 0xba };
	BYTE readback[sizeof(payload)];
	IStream *remote = NULL;
	LARGE_INTEGER move;
	ULARGE_INTEGER position;
	STATSTG stat;
	ULONG written = 0, read = 0, i;
	HRESULT hr = CoCreateInstance(clsid, NULL, CLSCTX_LOCAL_SERVER, &wow_stream_id,
		(void **)&remote);
	wow_stream_stage = 1;
	if (FAILED(hr) || !remote)
		return FAILED(hr) ? hr : E_UNEXPECTED;
	wow_stream_stage = 2;
	hr = IStream_Write(remote, payload, sizeof(payload), &written);
	if (FAILED(hr) || written != sizeof(payload))
		goto done;
	move.QuadPart = 0;
	wow_stream_stage = 3;
	hr = IStream_Seek(remote, move, STREAM_SEEK_SET, &position);
	if (FAILED(hr) || position.QuadPart != 0)
		goto done;
	wow_stream_stage = 4;
	hr = IStream_Read(remote, readback, sizeof(readback), &read);
	if (FAILED(hr) || read != sizeof(readback))
		goto done;
	for (i = 0; i < read; ++i)
		if (readback[i] != payload[i]) {
			wow_stream_stage = 6;
			hr = E_UNEXPECTED;
			goto done;
		}
	wow_stream_stage = 5;
	hr = IStream_Stat(remote, &stat, STATFLAG_NONAME);
	if (FAILED(hr) || stat.type != STGTY_STREAM || stat.cbSize.QuadPart != sizeof(payload))
		hr = E_UNEXPECTED;
done:
	IStream_Release(remote);
	return hr;
}
