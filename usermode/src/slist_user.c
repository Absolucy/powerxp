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
 * 32-bit PowerPC lacks 64-bit ll/sc, so serialize SLIST_HEADER updates
 * across user threads with a small lwarx/stwcx. spinlock.
 */
static volatile LONG RtlpSListSpinLock = 0;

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
	PSLIST_ENTRY first;

	RtlpAcquireSListLock();
	first = ListHead->Next.Next;
	if (first != NULL) {
		ListHead->Next.Next = first->Next;
		ListHead->Depth--;
		ListHead->Sequence++;
	}
	RtlpReleaseSListLock();
	return first;
}

PSLIST_ENTRY
FASTCALL
RtlpInterlockedPushEntrySList(
	IN PSLIST_HEADER ListHead,
	IN PSLIST_ENTRY ListEntry
	)
{
	PSLIST_ENTRY prev;

	RtlpAcquireSListLock();
	prev = ListHead->Next.Next;
	ListEntry->Next = prev;
	ListHead->Next.Next = ListEntry;
	ListHead->Depth++;
	ListHead->Sequence++;
	RtlpReleaseSListLock();
	return prev;
}

PSLIST_ENTRY
FASTCALL
RtlpInterlockedFlushSList(
	IN PSLIST_HEADER ListHead
	)
{
	PSLIST_ENTRY first;

	RtlpAcquireSListLock();
	first = ListHead->Next.Next;
	ListHead->Next.Next = NULL;
	ListHead->Depth = 0;
	ListHead->Sequence++;
	RtlpReleaseSListLock();
	return first;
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
	PSLIST_ENTRY prev;

	RtlpAcquireSListLock();
	prev = ListHead->Next.Next;
	ListEnd->Next = prev;
	ListHead->Next.Next = List;
	ListHead->Depth = (USHORT)(ListHead->Depth + Count);
	ListHead->Sequence++;
	RtlpReleaseSListLock();
	return prev;
}

LONGLONG
NTAPI
RtlInterlockedCompareExchange64(
	IN OUT LONGLONG volatile *Destination,
	IN LONGLONG Exchange,
	IN LONGLONG Comperand
	)
{
	LONGLONG prev;

	RtlpAcquireSListLock();
	prev = *Destination;
	if (prev == Comperand) {
		*Destination = Exchange;
	}
	RtlpReleaseSListLock();
	return prev;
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
