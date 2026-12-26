/* Clean-room RC4 + thread-safe RC4/RNG helpers for XP SP1 PowerPC rpcrt4.dll. */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <rc4.h>

typedef struct _RC4_SAFE_CTX {
	CRITICAL_SECTION cs;
	struct RC4_KEYSTRUCT key;
	unsigned int bytes_used;
} RC4_SAFE_CTX;

void RSA32API rc4_key(struct RC4_KEYSTRUCT *pKey, unsigned int dwLen, unsigned char *pbKey)
{
	unsigned char t;
	unsigned int i, j = 0;

	for (i = 0; i < 256; i++)
		pKey->S[i] = (unsigned char)i;
	if (dwLen == 0)
		dwLen = 1;
	for (i = 0; i < 256; i++) {
		j = (j + pKey->S[i] + pbKey[i % dwLen]) & 0xff;
		t = pKey->S[i];
		pKey->S[i] = pKey->S[j];
		pKey->S[j] = t;
	}
	pKey->i = 0;
	pKey->j = 0;
}

void RSA32API rc4(struct RC4_KEYSTRUCT *pKey, unsigned int dwLen, unsigned char *pbBuf)
{
	unsigned char i = pKey->i;
	unsigned char j = pKey->j;
	unsigned char t;
	unsigned int k;

	for (k = 0; k < dwLen; k++) {
		i = (unsigned char)(i + 1);
		j = (unsigned char)(j + pKey->S[i]);
		t = pKey->S[i];
		pKey->S[i] = pKey->S[j];
		pKey->S[j] = t;
		pbBuf[k] ^= pKey->S[(unsigned char)(pKey->S[i] + pKey->S[j])];
	}
	pKey->i = i;
	pKey->j = j;
}

static void mix_entropy(unsigned char *buf, unsigned long len)
{
	static volatile LONG seq = 0;
	LARGE_INTEGER qpc, sys_time;
	ULONG pid = GetCurrentProcessId();
	ULONG tid = GetCurrentThreadId();
	ULONG tick = GetTickCount();
	LONG s = InterlockedIncrement(&seq);
	unsigned char seed[32];
	struct RC4_KEYSTRUCT ks;
	ULONG i;

	QueryPerformanceCounter(&qpc);
	NtQuerySystemTime(&sys_time);
	memcpy(seed + 0, &qpc, 8);
	memcpy(seed + 8, &sys_time, 8);
	memcpy(seed + 16, &pid, 4);
	memcpy(seed + 20, &tid, 4);
	memcpy(seed + 24, &tick, 4);
	memcpy(seed + 28, &s, 4);

	rc4_key(&ks, sizeof(seed), seed);
	for (i = 0; i < len; i++)
		buf[i] = (unsigned char)(i * 37 + 13);
	rc4(&ks, len, buf);
}

unsigned int __stdcall NewGenRandom(void **ppCtx, void **ppSeed, unsigned char *pbBuffer, unsigned long dwLength)
{
	(void)ppCtx;
	(void)ppSeed;
	if (!pbBuffer || dwLength == 0)
		return TRUE;
	mix_entropy(pbBuffer, dwLength);
	return TRUE;
}

unsigned int __stdcall rc4_safe_startup(void **ppCtx)
{
	RC4_SAFE_CTX *ctx;
	unsigned char seed[32];

	if (!ppCtx)
		return FALSE;
	ctx = (RC4_SAFE_CTX *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*ctx));
	if (!ctx)
		return FALSE;
	InitializeCriticalSection(&ctx->cs);
	mix_entropy(seed, sizeof(seed));
	rc4_key(&ctx->key, sizeof(seed), seed);
	*ppCtx = ctx;
	return TRUE;
}

void __stdcall rc4_safe_shutdown(void *pCtx)
{
	RC4_SAFE_CTX *ctx = (RC4_SAFE_CTX *)pCtx;
	if (!ctx)
		return;
	DeleteCriticalSection(&ctx->cs);
	HeapFree(GetProcessHeap(), 0, ctx);
}

void __stdcall rc4_safe_select(void *pCtx, unsigned int *pKeyEntry, unsigned int *pBytesUsed)
{
	RC4_SAFE_CTX *ctx = (RC4_SAFE_CTX *)pCtx;
	if (pKeyEntry)
		*pKeyEntry = 0;
	if (pBytesUsed)
		*pBytesUsed = ctx ? ctx->bytes_used : 0;
}

void __stdcall rc4_safe_key(void *pCtx, unsigned int KeyEntry, unsigned int dwLen, unsigned char *pbKey)
{
	RC4_SAFE_CTX *ctx = (RC4_SAFE_CTX *)pCtx;
	(void)KeyEntry;
	if (!ctx)
		return;
	EnterCriticalSection(&ctx->cs);
	rc4_key(&ctx->key, dwLen, pbKey);
	ctx->bytes_used = 0;
	LeaveCriticalSection(&ctx->cs);
}

void __stdcall rc4_safe(void *pCtx, unsigned int KeyEntry, unsigned int dwLen, unsigned char *pbBuf)
{
	RC4_SAFE_CTX *ctx = (RC4_SAFE_CTX *)pCtx;
	(void)KeyEntry;
	if (!ctx)
		return;
	EnterCriticalSection(&ctx->cs);
	rc4(&ctx->key, dwLen, pbBuf);
	ctx->bytes_used += dwLen;
	LeaveCriticalSection(&ctx->cs);
}

void convc_indy(void *h, void *cas_uuid)
{
	(void)h;
	(void)cas_uuid;
}
