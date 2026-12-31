#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>

VOID
DebugLoadImageSymbols(
	IN PSTRING FileName,
	IN PVOID SymbolInfo
	);

VOID
DebugUnLoadImageSymbols(
	IN PSTRING FileName,
	IN PVOID SymbolInfo
	);

VOID
DebugCommandString(
	IN PSTRING Name,
	IN PSTRING Command
	);

VOID
DebugService2(
	IN PVOID Arg1,
	IN PVOID Arg2,
	IN ULONG ServiceClass
	)
{
	switch (ServiceClass) {
	case BREAKPOINT_COMMAND_STRING:
		DebugCommandString((PSTRING)Arg1, (PSTRING)Arg2);
		return;

	case BREAKPOINT_LOAD_SYMBOLS:
		DebugLoadImageSymbols((PSTRING)Arg1, Arg2);
		return;

	case BREAKPOINT_UNLOAD_SYMBOLS:
		DebugUnLoadImageSymbols((PSTRING)Arg1, Arg2);
		return;

	default:
		return;
	}
}

/*
 * PowerXP user-mode 64-bit CAS helper header mapped in KIPCR2 (0xFFFFEC00).
 * When present, SLIST and RtlInterlockedCompareExchange64 use the kernel-owned
 * user helper at 0xFFFFEC40 (lock-free UP RAS for 8-byte aligned targets,
 * transparent Table 3 syscall 0x3000 for unaligned/page-crossing/SMP calls).
 * On older kernels without the header, fall back to a process-local spinlock.
 */
#define POWERXP_USER_HELPER_VA     0xFFFFEC00UL
#define POWERXP_USER_HELPER_MAGIC  0x50585048UL

typedef struct _POWERXP_USER_HELPER_HEADER {
	ULONG Magic;
	ULONG Version;
	ULONG HeaderSize;
	ULONG Features;
	ULONG Cmpxchg64Entry;
	ULONG Cmpxchg64Syscall;
	ULONG RasStart;
	ULONG RasCommit;
	ULONG HelperEnd;
	ULONG Cmpxchg64SyscallEntry;
	ULONG Reserved[6];
} POWERXP_USER_HELPER_HEADER;

/*
 * Standard WinNT PowerPC prologue with a .pdata entry so hardware faults
 * inside the leaf helper at 0xFFFFEC40 unwind cleanly through SEH (e.g.
 * RtlInterlockedPopEntrySList's __try/__except in lookasid.c).
 *
 * Frame layout (80 bytes, 16-byte aligned):
 *   [r1 + 0..23]   linkage area
 *   [r1 + 24..55]  parameter save area ([r1+24..39] used by 0xFFFFEC40)
 *   [r1 + 64]      saved r9  (ObservedLo pointer)
 *   [r1 + 68]      saved r10 (ObservedHi pointer)
 *   [r1 + 72]      saved LR  (caller_sp - 8)
 */
__asm__(
	".section .rdata,\"dr\"\n"
	".p2align 2\n"
	".globl RtlpCallPowerXpCas64\n"
	"RtlpCallPowerXpCas64:\n"
	".long ..RtlpCallPowerXpCas64\n"
	".long .toc\n"
	".section .pdata,\"dr\"\n"
	".p2align 2\n"
	".long ..RtlpCallPowerXpCas64\n"
	".long ..RtlpCallPowerXpCas64.end\n"
	".long 0\n"
	".long 0\n"
	".long ..RtlpCallPowerXpCas64.prolog\n"
	".text\n"
	".p2align 2\n"
	".globl ..RtlpCallPowerXpCas64\n"
	"..RtlpCallPowerXpCas64:\n"
	"mflr  0\n"
	"stw   0, -8(1)\n"
	"stwu  1, -80(1)\n"
	"..RtlpCallPowerXpCas64.prolog:\n"
	"stw   9, 64(1)\n"
	"stw   10, 68(1)\n"
	"mtctr 3\n"
	"mr    3, 4\n"
	"mr    4, 5\n"
	"mr    5, 6\n"
	"mr    6, 7\n"
	"mr    7, 8\n"
	"bctrl\n"
	"lwz   9, 64(1)\n"
	"lwz   10, 68(1)\n"
	"stw   3, 0(9)\n"
	"stw   4, 0(10)\n"
	"mr    3, 5\n"
	"lwz   0, 72(1)\n"
	"addi  1, 1, 80\n"
	"mtlr  0\n"
	"blr\n"
	"..RtlpCallPowerXpCas64.end:\n"
);

extern ULONG
RtlpCallPowerXpCas64(
	IN ULONG Entry,
	IN OUT PVOID Destination,
	IN ULONG ExpectedLo,
	IN ULONG ExpectedHi,
	IN ULONG DesiredLo,
	IN ULONG DesiredHi,
	OUT PULONG ObservedLo,
	OUT PULONG ObservedHi
	);

static volatile ULONG RtlpPowerXpCas64Entry = 0;
static volatile LONG RtlpSListSpinLock = 0;

static ULONG
RtlpGetPowerXpCas64Entry(VOID)
{
	ULONG entry = RtlpPowerXpCas64Entry;

	if (entry == 0) {
		const volatile POWERXP_USER_HELPER_HEADER *hdr =
			(const volatile POWERXP_USER_HELPER_HEADER *)POWERXP_USER_HELPER_VA;
		if ((hdr->Magic == POWERXP_USER_HELPER_MAGIC) &&
		    (hdr->Version >= 1UL) &&
		    (hdr->HeaderSize >= sizeof(*hdr)) &&
		    (hdr->Cmpxchg64Entry != 0UL)) {
			entry = hdr->Cmpxchg64Entry;
		} else {
			entry = 1UL;
		}
		RtlpPowerXpCas64Entry = entry;
	}
	return entry;
}

static VOID
RtlpAcquireSListLock(VOID)
{
	LONG oldval;

	for (;;) {
		__asm__ volatile(
			"1:\n\t"
			"lwarx  %0, 0, %1\n\t"
			"cmpwi  %0, 0\n\t"
			"bne-   2f\n\t"
			"stwcx. %2, 0, %1\n\t"
			"bne-   1b\n\t"
			"isync\n\t"
			"2:\n\t"
			: "=&r"(oldval)
			: "r"(&RtlpSListSpinLock), "r"(1)
			: "cr0", "memory"
		);
		if (oldval == 0) {
			return;
		}
		NtYieldExecution();
	}
}

static VOID
RtlpReleaseSListLock(VOID)
{
	__asm__ volatile("sync" ::: "memory");
	RtlpSListSpinLock = 0;
}

static ULONG
RtlpCas64(
	IN OUT PVOID Destination,
	IN ULONG ExpectedLo,
	IN ULONG ExpectedHi,
	IN ULONG DesiredLo,
	IN ULONG DesiredHi,
	OUT PULONG ObservedLo,
	OUT PULONG ObservedHi
	)
{
	ULONG entry = RtlpGetPowerXpCas64Entry();
	ULONG lo;
	ULONG hi;
	ULONG exchanged = 0;

	if (entry > 1UL) {
		return RtlpCallPowerXpCas64(
			entry,
			Destination,
			ExpectedLo,
			ExpectedHi,
			DesiredLo,
			DesiredHi,
			ObservedLo,
			ObservedHi
		);
	}

	/* Fallback for older kernels without the PowerXP helper header. */
	RtlpAcquireSListLock();
	if ((((ULONG_PTR)Destination) & 3UL) == 0UL) {
		volatile ULONG *w = (volatile ULONG *)Destination;
		lo = w[0];
		hi = w[1];
		if ((lo == ExpectedLo) && (hi == ExpectedHi)) {
			w[0] = DesiredLo;
			w[1] = DesiredHi;
			exchanged = 1;
		}
	} else {
		ULONG tmp[2];
		RtlCopyMemory(tmp, Destination, sizeof(tmp));
		lo = tmp[0];
		hi = tmp[1];
		if ((lo == ExpectedLo) && (hi == ExpectedHi)) {
			tmp[0] = DesiredLo;
			tmp[1] = DesiredHi;
			RtlCopyMemory(Destination, tmp, sizeof(tmp));
			exchanged = 1;
		}
	}
	RtlpReleaseSListLock();
	*ObservedLo = lo;
	*ObservedHi = hi;
	return exchanged;
}

PSLIST_ENTRY
FirstEntrySList(
	IN const SLIST_HEADER *ListHead
	)
{
	return ListHead->Next.Next;
}

PSLIST_ENTRY
RtlFirstEntrySList(
	IN const SLIST_HEADER *ListHead
	)
{
	return ListHead->Next.Next;
}

PSLIST_ENTRY
FASTCALL
RtlpInterlockedPopEntrySList(
	IN PSLIST_HEADER ListHead
	)
{
	volatile ULONG *head = (volatile ULONG *)ListHead;
	ULONG hi;
	ULONG lo;

	/* Read Sequence:Depth before Next.Next (matching NT's i386/PPC SLIST). */
	hi = head[1];
	__asm__ volatile("isync" ::: "memory");
	lo = head[0];

	for (;;) {
		PSLIST_ENTRY first = (PSLIST_ENTRY)(ULONG_PTR)lo;
		ULONG next_lo;
		ULONG new_hi;
		ULONG obs_lo;
		ULONG obs_hi;

		if (first == NULL) {
			return NULL;
		}

		next_lo = (ULONG)(ULONG_PTR)first->Next;
		new_hi = (hi & 0xFFFF0000UL) | ((hi - 1UL) & 0xFFFFUL);

		if (RtlpCas64(ListHead, lo, hi, next_lo, new_hi, &obs_lo, &obs_hi)) {
			return first;
		}

		lo = obs_lo;
		hi = obs_hi;
	}
}

PSLIST_ENTRY
FASTCALL
RtlpInterlockedPushEntrySList(
	IN PSLIST_HEADER ListHead,
	IN PSLIST_ENTRY ListEntry
	)
{
	volatile ULONG *head = (volatile ULONG *)ListHead;
	ULONG hi;
	ULONG lo;

	hi = head[1];
	__asm__ volatile("isync" ::: "memory");
	lo = head[0];

	for (;;) {
		ULONG new_hi = ((hi + 0x00010000UL) & 0xFFFF0000UL) | ((hi + 1UL) & 0xFFFFUL);
		ULONG obs_lo;
		ULONG obs_hi;

		ListEntry->Next = (PSLIST_ENTRY)(ULONG_PTR)lo;

		if (RtlpCas64(ListHead, lo, hi, (ULONG)(ULONG_PTR)ListEntry, new_hi, &obs_lo, &obs_hi)) {
			return (PSLIST_ENTRY)(ULONG_PTR)lo;
		}

		lo = obs_lo;
		hi = obs_hi;
	}
}

PSLIST_ENTRY
FASTCALL
RtlpInterlockedFlushSList(
	IN PSLIST_HEADER ListHead
	)
{
	volatile ULONG *head = (volatile ULONG *)ListHead;
	ULONG hi;
	ULONG lo;

	hi = head[1];
	__asm__ volatile("isync" ::: "memory");
	lo = head[0];

	for (;;) {
		ULONG new_hi;
		ULONG obs_lo;
		ULONG obs_hi;

		if (lo == 0) {
			return NULL;
		}

		new_hi = hi & 0xFFFF0000UL;

		if (RtlpCas64(ListHead, lo, hi, 0UL, new_hi, &obs_lo, &obs_hi)) {
			return (PSLIST_ENTRY)(ULONG_PTR)lo;
		}

		lo = obs_lo;
		hi = obs_hi;
	}
}

PSLIST_ENTRY
NTAPI
RtlInterlockedPushListSList(
	IN PSLIST_HEADER ListHead,
	IN PSLIST_ENTRY List,
	IN PSLIST_ENTRY ListEnd,
	IN ULONG Count
	)
{
	volatile ULONG *head = (volatile ULONG *)ListHead;
	ULONG hi;
	ULONG lo;

	hi = head[1];
	__asm__ volatile("isync" ::: "memory");
	lo = head[0];

	for (;;) {
		ULONG new_hi = ((hi + 0x00010000UL) & 0xFFFF0000UL) | ((hi + Count) & 0xFFFFUL);
		ULONG obs_lo;
		ULONG obs_hi;

		ListEnd->Next = (PSLIST_ENTRY)(ULONG_PTR)lo;

		if (RtlpCas64(ListHead, lo, hi, (ULONG)(ULONG_PTR)List, new_hi, &obs_lo, &obs_hi)) {
			return (PSLIST_ENTRY)(ULONG_PTR)lo;
		}

		lo = obs_lo;
		hi = obs_hi;
	}
}

/*
 * Matches XP SP1 heaplowf.c and i386/slist.asm: Exchange and Comperand are
 * pointers to 64-bit values, not passed by value.
 */
LONGLONG
FASTCALL
RtlInterlockedCompareExchange64(
	IN OUT PLONGLONG Destination,
	IN PLONGLONG Exchange,
	IN PLONGLONG Comperand
	)
{
	ULONGLONG des = (ULONGLONG)(*Exchange);
	ULONGLONG exp = (ULONGLONG)(*Comperand);
	ULONG obs_lo = 0;
	ULONG obs_hi = 0;

	RtlpCas64(
		Destination,
		(ULONG)exp,
		(ULONG)(exp >> 32),
		(ULONG)des,
		(ULONG)(des >> 32),
		&obs_lo,
		&obs_hi
	);
	return (LONGLONG)(((ULONGLONG)obs_hi << 32) | (ULONGLONG)obs_lo);
}

PVOID
NTAPI
RtlEncodePointer(
	IN PVOID Ptr
	)
{
	ULONG cookie = (ULONG)(ULONG_PTR)NtCurrentPeb() ^ 0x5A3C96A5UL;
	return (PVOID)((ULONG_PTR)Ptr ^ cookie);
}

PVOID
NTAPI
RtlDecodePointer(
	IN PVOID Ptr
	)
{
	ULONG cookie = (ULONG)(ULONG_PTR)NtCurrentPeb() ^ 0x5A3C96A5UL;
	return (PVOID)((ULONG_PTR)Ptr ^ cookie);
}

PVOID
NTAPI
RtlEncodeSystemPointer(
	IN PVOID Ptr
	)
{
	return (PVOID)((ULONG_PTR)Ptr ^ 0xA5963C5AUL);
}

PVOID
NTAPI
RtlDecodeSystemPointer(
	IN PVOID Ptr
	)
{
	return (PVOID)((ULONG_PTR)Ptr ^ 0xA5963C5AUL);
}
