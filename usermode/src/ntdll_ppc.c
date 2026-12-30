#include <ntos.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <ntldr.h>
#include <md5.h>
#include "ldrp.h"

/*
 * PowerPC user-mode support glue for real Windows XP SP1 ntdll.dll.
 */

/*
 * WOWPPC hooks for running 32-bit x86 Windows XP binaries via wowppc.dll.
 */
ULONG UseWowPpc = 0;
PVOID WowPpcHandle = NULL;
VOID (*WowPpcLdrpInitialize)(IN PCONTEXT Context) = NULL;
BOOLEAN (*WowPpcPrepareForException)(IN PEXCEPTION_RECORD ExceptionRecord, IN PCONTEXT ContextRecord) = NULL;
NTSTATUS (*WowPpcUserCallback)(IN ULONG ApiNumber, IN PVOID InputBuffer, IN ULONG InputLength) = NULL;
VOID (*WowPpcUserApc)(IN PVOID NormalContext, IN PVOID SystemArgument1, IN PVOID SystemArgument2, IN PVOID NormalRoutine) = NULL;

NTSTATUS
LdrpLoadWowPpc(
	VOID
	)
{
	static UNICODE_STRING WowPpcDllName = RTL_CONSTANT_STRING(L"wowppc.dll");
	static const ANSI_STRING InitName = RTL_CONSTANT_STRING("WowPpcLdrpInitialize");
	static const ANSI_STRING ExName = RTL_CONSTANT_STRING("WowPpcPrepareForException");
	static const ANSI_STRING CbName = RTL_CONSTANT_STRING("WowPpcUserCallback");
	static const ANSI_STRING ApcName = RTL_CONSTANT_STRING("WowPpcUserApc");
	NTSTATUS st;

	st = LdrLoadDll(NULL, NULL, &WowPpcDllName, &WowPpcHandle);
	if (!NT_SUCCESS(st)) {
		DbgPrint("LDR: wowppc.dll not found. Status=%08lx\n", st);
		return st;
	}

	st = LdrGetProcedureAddress(WowPpcHandle, (PANSI_STRING)&InitName, 0, (PVOID *)&WowPpcLdrpInitialize);
	if (!NT_SUCCESS(st)) {
		DbgPrint("LDR: WowPpcLdrpInitialize not found. Status=%08lx\n", st);
		return st;
	}

	/* Optional until Stage 2 wires exception and GUI callback dispatch. */
	LdrGetProcedureAddress(WowPpcHandle, (PANSI_STRING)&ExName, 0, (PVOID *)&WowPpcPrepareForException);
	LdrGetProcedureAddress(WowPpcHandle, (PANSI_STRING)&CbName, 0, (PVOID *)&WowPpcUserCallback);
	LdrGetProcedureAddress(WowPpcHandle, (PANSI_STRING)&ApcName, 0, (PVOID *)&WowPpcUserApc);

	return STATUS_SUCCESS;
}

extern VOID NTAPI LdrInitializeThunk(
	IN PVOID NormalContext,
	IN PVOID SystemArgument1,
	IN PVOID SystemArgument2
	);

VOID
LdrpWowPpcUserApc(
	IN PVOID NormalContext,
	IN PVOID SystemArgument1,
	IN PVOID SystemArgument2,
	IN PVOID NormalRoutine
	)
{
	if (UseWowPpc && WowPpcUserApc != NULL &&
		NormalRoutine != (PVOID)LdrInitializeThunk &&
		NtCurrentTeb()->Vdm != NULL) {
		(*WowPpcUserApc)(NormalContext, SystemArgument1, SystemArgument2, NormalRoutine);
		return;
	}
	((PKNORMAL_ROUTINE)NormalRoutine)(NormalContext, SystemArgument1, SystemArgument2);
}

typedef NTSTATUS (*PUSER_CALLBACK_ROUTINE)(PVOID InputBuffer, ULONG InputLength);

NTSTATUS
LdrpWowPpcUserCallback(
	IN ULONG ApiNumber,
	IN PVOID InputBuffer,
	IN ULONG InputLength
	)
{
	PUSER_CALLBACK_ROUTINE *Table;

	if (UseWowPpc && WowPpcUserCallback != NULL) {
		return (*WowPpcUserCallback)(ApiNumber, InputBuffer, InputLength);
	}
	Table = (PUSER_CALLBACK_ROUTINE *)NtCurrentPeb()->KernelCallbackTable;
	return (*Table[ApiNumber])(InputBuffer, InputLength);
}

BOOLEAN
LdrpWowPpcDispatchException(
	IN PEXCEPTION_RECORD ExceptionRecord,
	IN PCONTEXT ContextRecord
	)
{
	if (UseWowPpc && WowPpcPrepareForException != NULL) {
		if ((*WowPpcPrepareForException)(ExceptionRecord, ContextRecord)) {
			return TRUE;
		}
	}
	return RtlDispatchException(ExceptionRecord, ContextRecord);
}

VOID
LdrpRelocateStartContext(
	IN PCONTEXT Context,
	IN LONG_PTR Diff
	)
{
	Context->Iar += (ULONG)Diff;
}

VOID
LdrpCorReplaceStartContext(
	IN PCONTEXT Context
	)
{
	Context->Iar = (ULONG)(ULONG_PTR)CorExeMain;
}

/*
 * Standard COM GUIDs referenced by base/ntdll/{filestm,memstm}.c.
 */
const GUID GUID_NULL = { 0x00000000, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } };
const GUID IID_IUnknown = { 0x00000000, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
const GUID IID_ISequentialStream = { 0x0C733A30, 0x2A1C, 0x11CE, { 0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D } };
const GUID IID_IStream = { 0x0000000C, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };

/*
 * Inactive WMI/ETW tracing state & hooks referenced by ldrinit.c, heap.c, resource.c.
 */
PVOID WmipProcessHeap = NULL;
ULONG GlobalCounter = 0;
LONG TraceLevel = 0;
PVOID NtdllTraceHandles = NULL;
RTL_CRITICAL_SECTION UMLogCritSect;
RTL_CRITICAL_SECTION PMCritSect;

ULONG
WmipInitializeDll(
	VOID
	)
{
	return 0;
}

VOID
WmipDeinitializeDll(
	VOID
	)
{
}

VOID
ShutDownWmiHandles(
	VOID
	)
{
}

VOID
CleanOnThreadExit(
	VOID
	)
{
}

VOID
AcquireBufferLocation(
	PVOID *ppEvent,
	PVOID *ppThreadLocalData,
	PUSHORT ReqSize
	)
{
	UNREFERENCED_PARAMETER(ReqSize);
	if (ppEvent != NULL) {
		*ppEvent = NULL;
	}
	if (ppThreadLocalData != NULL) {
		*ppThreadLocalData = NULL;
	}
}

VOID
ReleaseBufferLocation(
	PVOID pThreadLocalData
	)
{
	UNREFERENCED_PARAMETER(pThreadLocalData);
}

ULONG
WmipProcessEvent(
	PVOID Event
	)
{
	UNREFERENCED_PARAMETER(Event);
	return 0;
}

VOID
NTAPI
RtlpTraceCritSec(
	PVOID CriticalSection,
	ULONG Flags
	)
{
	UNREFERENCED_PARAMETER(CriticalSection);
	UNREFERENCED_PARAMETER(Flags);
}

/*
 * Standard RFC 1321 MD5 implementation for LdrpCalcResourceChecksum (base/ntos/rtl/ldrrsrc.c).
 */
static const ULONG Md5K[64] = {
	0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
	0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
	0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
	0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
	0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
	0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
	0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
	0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
	0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
	0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
	0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
	0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
	0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
	0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
	0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
	0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391,
};

static const UCHAR Md5Shift[64] = {
	7, 12, 17, 22,  7, 12, 17, 22,  7, 12, 17, 22,  7, 12, 17, 22,
	5,  9, 14, 20,  5,  9, 14, 20,  5,  9, 14, 20,  5,  9, 14, 20,
	4, 11, 16, 23,  4, 11, 16, 23,  4, 11, 16, 23,  4, 11, 16, 23,
	6, 10, 15, 21,  6, 10, 15, 21,  6, 10, 15, 21,  6, 10, 15, 21,
};

static VOID
Md5Transform(
	ULONG state[4],
	const UCHAR block[64]
	)
{
	ULONG a = state[0], b = state[1], c = state[2], d = state[3];
	ULONG m[16];
	ULONG i;

	for (i = 0; i < 16; i++) {
		m[i] = ((ULONG)block[i * 4]) |
			((ULONG)block[i * 4 + 1] << 8) |
			((ULONG)block[i * 4 + 2] << 16) |
			((ULONG)block[i * 4 + 3] << 24);
	}

	for (i = 0; i < 64; i++) {
		ULONG f, g, tmp;
		if (i < 16) {
			f = (b & c) | ((~b) & d);
			g = i;
		} else if (i < 32) {
			f = (d & b) | ((~d) & c);
			g = (5 * i + 1) & 15;
		} else if (i < 48) {
			f = b ^ c ^ d;
			g = (3 * i + 5) & 15;
		} else {
			f = c ^ (b | (~d));
			g = (7 * i) & 15;
		}
		tmp = d;
		d = c;
		c = b;
		f = f + a + Md5K[i] + m[g];
		b = b + ((f << Md5Shift[i]) | (f >> (32 - Md5Shift[i])));
		a = tmp;
	}

	state[0] += a;
	state[1] += b;
	state[2] += c;
	state[3] += d;
}

void RSA32API
MD5Init(
	MD5_CTX *ctx
	)
{
	ctx->i[0] = 0;
	ctx->i[1] = 0;
	ctx->buf[0] = 0x67452301UL;
	ctx->buf[1] = 0xefcdab89UL;
	ctx->buf[2] = 0x98badcfeUL;
	ctx->buf[3] = 0x10325476UL;
	ctx->FinishFlag = 0;
}

void RSA32API
MD5Update(
	MD5_CTX *ctx,
	const unsigned char *input,
	unsigned int inlen
	)
{
	ULONG idx = (ctx->i[0] >> 3) & 63;
	ULONG bits_lo = ctx->i[0] + ((ULONG)inlen << 3);

	if (bits_lo < ctx->i[0]) {
		ctx->i[1]++;
	}
	ctx->i[0] = bits_lo;
	ctx->i[1] += (ULONG)inlen >> 29;

	while (inlen > 0) {
		ULONG take = 64 - idx;
		if (take > inlen) {
			take = inlen;
		}
		RtlCopyMemory(ctx->in + idx, input, take);
		idx += take;
		input += take;
		inlen -= take;
		if (idx == 64) {
			Md5Transform(ctx->buf, ctx->in);
			idx = 0;
		}
	}
}

void RSA32API
MD5Final(
	MD5_CTX *ctx
	)
{
	UCHAR pad[64];
	UCHAR bits[8];
	ULONG idx, padlen, i;

	for (i = 0; i < 4; i++) {
		bits[i] = (UCHAR)(ctx->i[0] >> (i * 8));
		bits[i + 4] = (UCHAR)(ctx->i[1] >> (i * 8));
	}
	idx = (ctx->i[0] >> 3) & 63;
	padlen = (idx < 56) ? (56 - idx) : (120 - idx);
	RtlZeroMemory(pad, sizeof(pad));
	pad[0] = 0x80;
	MD5Update(ctx, pad, padlen);
	MD5Update(ctx, bits, 8);

	for (i = 0; i < 4; i++) {
		ctx->digest[i * 4 + 0] = (UCHAR)(ctx->buf[i] & 0xFF);
		ctx->digest[i * 4 + 1] = (UCHAR)((ctx->buf[i] >> 8) & 0xFF);
		ctx->digest[i * 4 + 2] = (UCHAR)((ctx->buf[i] >> 16) & 0xFF);
		ctx->digest[i * 4 + 3] = (UCHAR)((ctx->buf[i] >> 24) & 0xFF);
	}
	ctx->FinishFlag = 1;
}
