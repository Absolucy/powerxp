#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>

#ifndef PAGE_SIZE
#define PAGE_SIZE 0x1000UL
#endif

#define UHEAP_MAGIC        0x50414548UL /* 'HEAP' */
#define UBLOCK_MAGIC       0x4B4C4255UL /* 'UBLK' */
#define UBLOCK_FLAG_BUSY   0x00000001UL
#define UBLOCK_FLAG_LARGE  0x00000002UL
#define UHEAP_ALIGN        8UL
#define UHEAP_LARGE_THRESH (256UL * 1024UL)
#define UHEAP_DEFAULT_SEG  (256UL * 1024UL)

typedef struct _UHEAP_BLOCK {
	ULONG Magic;
	ULONG Flags;
	SIZE_T Size; /* usable payload size in bytes */
	SIZE_T RequestedSize;
	struct _UHEAP_BLOCK *Next;
	struct _UHEAP_BLOCK *Prev;
	ULONG_PTR UserValue;
	ULONG UserFlags;
} UHEAP_BLOCK, *PUHEAP_BLOCK;

typedef struct _UHEAP_SEGMENT {
	struct _UHEAP_SEGMENT *Next;
	PVOID Base;
	SIZE_T Size;
	PUHEAP_BLOCK FirstBlock;
} UHEAP_SEGMENT, *PUHEAP_SEGMENT;

typedef struct _UHEAP {
	ULONG Magic;
	ULONG Flags;
	RTL_CRITICAL_SECTION Lock;
	BOOLEAN HasLock;
	PUHEAP_SEGMENT Segments;
	PUHEAP_BLOCK LargeBlocks;
	LIST_ENTRY ProcessHeapsLink;
} UHEAP, *PUHEAP;

static LIST_ENTRY RtlpHeapListHead;
static RTL_CRITICAL_SECTION RtlpHeapListLock;
static BOOLEAN RtlpHeapManagerInitialized = FALSE;

static SIZE_T
AlignUp(SIZE_T v, SIZE_T a)
{
	return (v + (a - 1)) & ~(a - 1);
}

static PUHEAP_SEGMENT
UHeapGrowSegment(PUHEAP Heap, SIZE_T MinPayload)
{
	SIZE_T needed;
	SIZE_T allocSize;
	PVOID base = NULL;
	NTSTATUS st;
	PUHEAP_SEGMENT seg;
	PUHEAP_BLOCK blk;

	needed = AlignUp(sizeof(UHEAP_SEGMENT), UHEAP_ALIGN) +
	         AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN) +
	         AlignUp(MinPayload, UHEAP_ALIGN);
	allocSize = AlignUp(needed < UHEAP_DEFAULT_SEG ? UHEAP_DEFAULT_SEG : needed, PAGE_SIZE);

	st = NtAllocateVirtualMemory(
		NtCurrentProcess(),
		&base,
		0,
		&allocSize,
		MEM_RESERVE | MEM_COMMIT,
		PAGE_READWRITE
	);
	if (!NT_SUCCESS(st)) {
		return NULL;
	}

	seg = (PUHEAP_SEGMENT)base;
	seg->Base = base;
	seg->Size = allocSize;
	seg->Next = Heap->Segments;

	blk = (PUHEAP_BLOCK)((PUCHAR)base + AlignUp(sizeof(UHEAP_SEGMENT), UHEAP_ALIGN));
	blk->Magic = UBLOCK_MAGIC;
	blk->Flags = 0;
	blk->Size = allocSize - AlignUp(sizeof(UHEAP_SEGMENT), UHEAP_ALIGN) - AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN);
	blk->RequestedSize = 0;
	blk->Next = NULL;
	blk->Prev = NULL;
	blk->UserValue = 0;
	blk->UserFlags = 0;

	seg->FirstBlock = blk;
	Heap->Segments = seg;
	return seg;
}

NTSTATUS
NTAPI
RtlInitializeHeapManager(VOID)
{
	if (RtlpHeapManagerInitialized) {
		return STATUS_SUCCESS;
	}
	InitializeListHead(&RtlpHeapListHead);
	RtlInitializeCriticalSection(&RtlpHeapListLock);
	RtlpHeapManagerInitialized = TRUE;
	return STATUS_SUCCESS;
}

PVOID
NTAPI
RtlCreateHeap(
	IN ULONG Flags,
	IN PVOID HeapBase OPTIONAL,
	IN SIZE_T ReserveSize OPTIONAL,
	IN SIZE_T CommitSize OPTIONAL,
	IN PVOID Lock OPTIONAL,
	IN PRTL_HEAP_PARAMETERS Parameters OPTIONAL
	)
{
	PVOID base = NULL;
	SIZE_T size = AlignUp(sizeof(UHEAP), PAGE_SIZE);
	NTSTATUS st;
	PUHEAP heap;

	(void)HeapBase;
	(void)ReserveSize;
	(void)Lock;
	(void)Parameters;

	if (!RtlpHeapManagerInitialized) {
		RtlInitializeHeapManager();
	}

	st = NtAllocateVirtualMemory(
		NtCurrentProcess(),
		&base,
		0,
		&size,
		MEM_RESERVE | MEM_COMMIT,
		PAGE_READWRITE
	);
	if (!NT_SUCCESS(st)) {
		return NULL;
	}

	heap = (PUHEAP)base;
	RtlZeroMemory(heap, sizeof(*heap));
	heap->Magic = UHEAP_MAGIC;
	heap->Flags = Flags;
	if (!(Flags & HEAP_NO_SERIALIZE)) {
		RtlInitializeCriticalSection(&heap->Lock);
		heap->HasLock = TRUE;
	}

	UHeapGrowSegment(heap, CommitSize > UHEAP_DEFAULT_SEG ? CommitSize : UHEAP_DEFAULT_SEG);

	RtlEnterCriticalSection(&RtlpHeapListLock);
	InsertTailList(&RtlpHeapListHead, &heap->ProcessHeapsLink);
	RtlLeaveCriticalSection(&RtlpHeapListLock);

	return heap;
}

PVOID
NTAPI
RtlDestroyHeap(
	IN PVOID HeapHandle
	)
{
	PUHEAP heap = (PUHEAP)HeapHandle;
	PUHEAP_SEGMENT seg, nextSeg;
	PUHEAP_BLOCK blk, nextBlk;
	SIZE_T regionSize;

	if (heap == NULL || heap->Magic != UHEAP_MAGIC) {
		return HeapHandle;
	}

	RtlEnterCriticalSection(&RtlpHeapListLock);
	RemoveEntryList(&heap->ProcessHeapsLink);
	RtlLeaveCriticalSection(&RtlpHeapListLock);

	if (heap->HasLock) {
		RtlDeleteCriticalSection(&heap->Lock);
	}

	for (blk = heap->LargeBlocks; blk != NULL; blk = nextBlk) {
		PVOID addr = blk;
		nextBlk = blk->Next;
		regionSize = 0;
		NtFreeVirtualMemory(NtCurrentProcess(), &addr, &regionSize, MEM_RELEASE);
	}

	for (seg = heap->Segments; seg != NULL; seg = nextSeg) {
		PVOID addr = seg->Base;
		nextSeg = seg->Next;
		regionSize = 0;
		NtFreeVirtualMemory(NtCurrentProcess(), &addr, &regionSize, MEM_RELEASE);
	}

	heap->Magic = 0;
	regionSize = 0;
	NtFreeVirtualMemory(NtCurrentProcess(), &HeapHandle, &regionSize, MEM_RELEASE);
	return NULL;
}

PVOID
NTAPI
RtlAllocateHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags,
	IN SIZE_T Size
	)
{
	PUHEAP heap = (PUHEAP)HeapHandle;
	ULONG effFlags;
	SIZE_T alignedSize;
	SIZE_T hdrSize = AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN);
	PUHEAP_SEGMENT seg;
	PUHEAP_BLOCK blk;
	PVOID ptr = NULL;

	if (heap == NULL || heap->Magic != UHEAP_MAGIC) {
		return NULL;
	}

	effFlags = heap->Flags | Flags;
	alignedSize = AlignUp(Size == 0 ? UHEAP_ALIGN : Size, UHEAP_ALIGN);

	if (heap->HasLock && !(effFlags & HEAP_NO_SERIALIZE)) {
		RtlEnterCriticalSection(&heap->Lock);
	}

	if (alignedSize >= UHEAP_LARGE_THRESH) {
		PVOID base = NULL;
		SIZE_T allocSize = AlignUp(hdrSize + alignedSize, PAGE_SIZE);
		NTSTATUS st = NtAllocateVirtualMemory(
			NtCurrentProcess(),
			&base,
			0,
			&allocSize,
			MEM_RESERVE | MEM_COMMIT,
			PAGE_READWRITE
		);
		if (NT_SUCCESS(st)) {
			blk = (PUHEAP_BLOCK)base;
			blk->Magic = UBLOCK_MAGIC;
			blk->Flags = UBLOCK_FLAG_BUSY | UBLOCK_FLAG_LARGE;
			blk->Size = allocSize - hdrSize;
			blk->RequestedSize = Size;
			blk->Prev = NULL;
			blk->Next = heap->LargeBlocks;
			if (heap->LargeBlocks != NULL) {
				heap->LargeBlocks->Prev = blk;
			}
			heap->LargeBlocks = blk;
			blk->UserValue = 0;
			blk->UserFlags = 0;
			ptr = (PUCHAR)blk + hdrSize;
		}
		goto done;
	}

	for (;;) {
		for (seg = heap->Segments; seg != NULL; seg = seg->Next) {
			for (blk = seg->FirstBlock; blk != NULL; blk = blk->Next) {
				if ((blk->Flags & UBLOCK_FLAG_BUSY) == 0 && blk->Size >= alignedSize) {
					if (blk->Size >= alignedSize + hdrSize + UHEAP_ALIGN) {
						PUHEAP_BLOCK split = (PUHEAP_BLOCK)((PUCHAR)blk + hdrSize + alignedSize);
						split->Magic = UBLOCK_MAGIC;
						split->Flags = 0;
						split->Size = blk->Size - alignedSize - hdrSize;
						split->RequestedSize = 0;
						split->Prev = blk;
						split->Next = blk->Next;
						split->UserValue = 0;
						split->UserFlags = 0;
						if (blk->Next != NULL) {
							blk->Next->Prev = split;
						}
						blk->Next = split;
						blk->Size = alignedSize;
					}
					blk->Flags = UBLOCK_FLAG_BUSY;
					blk->RequestedSize = Size;
					blk->UserValue = 0;
					blk->UserFlags = 0;
					ptr = (PUCHAR)blk + hdrSize;
					if (effFlags & HEAP_ZERO_MEMORY) {
						RtlZeroMemory(ptr, Size);
					}
					goto done;
				}
			}
		}

		if (UHeapGrowSegment(heap, alignedSize) == NULL) {
			break;
		}
	}

done:
	if (heap->HasLock && !(effFlags & HEAP_NO_SERIALIZE)) {
		RtlLeaveCriticalSection(&heap->Lock);
	}
	if (ptr == NULL && (effFlags & HEAP_GENERATE_EXCEPTIONS)) {
		RtlRaiseStatus(STATUS_NO_MEMORY);
	}
	return ptr;
}

BOOLEAN
NTAPI
RtlFreeHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags,
	IN PVOID BaseAddress
	)
{
	PUHEAP heap = (PUHEAP)HeapHandle;
	ULONG effFlags;
	SIZE_T hdrSize = AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN);
	PUHEAP_BLOCK blk;

	if (BaseAddress == NULL) {
		return TRUE;
	}
	if (heap == NULL || heap->Magic != UHEAP_MAGIC) {
		return FALSE;
	}

	effFlags = heap->Flags | Flags;
	blk = (PUHEAP_BLOCK)((PUCHAR)BaseAddress - hdrSize);
	if (blk->Magic != UBLOCK_MAGIC || !(blk->Flags & UBLOCK_FLAG_BUSY)) {
		return FALSE;
	}

	if (heap->HasLock && !(effFlags & HEAP_NO_SERIALIZE)) {
		RtlEnterCriticalSection(&heap->Lock);
	}

	if (blk->Flags & UBLOCK_FLAG_LARGE) {
		PVOID addr = blk;
		SIZE_T regionSize = 0;
		if (blk->Prev != NULL) {
			blk->Prev->Next = blk->Next;
		} else {
			heap->LargeBlocks = blk->Next;
		}
		if (blk->Next != NULL) {
			blk->Next->Prev = blk->Prev;
		}
		blk->Magic = 0;
		NtFreeVirtualMemory(NtCurrentProcess(), &addr, &regionSize, MEM_RELEASE);
	} else {
		blk->Flags &= ~UBLOCK_FLAG_BUSY;
		blk->RequestedSize = 0;

		if (blk->Next != NULL && (blk->Next->Flags & UBLOCK_FLAG_BUSY) == 0) {
			PUHEAP_BLOCK next = blk->Next;
			blk->Size += hdrSize + next->Size;
			blk->Next = next->Next;
			if (next->Next != NULL) {
				next->Next->Prev = blk;
			}
			next->Magic = 0;
		}

		if (blk->Prev != NULL && (blk->Prev->Flags & UBLOCK_FLAG_BUSY) == 0) {
			PUHEAP_BLOCK prev = blk->Prev;
			prev->Size += hdrSize + blk->Size;
			prev->Next = blk->Next;
			if (blk->Next != NULL) {
				blk->Next->Prev = prev;
			}
			blk->Magic = 0;
		}
	}

	if (heap->HasLock && !(effFlags & HEAP_NO_SERIALIZE)) {
		RtlLeaveCriticalSection(&heap->Lock);
	}
	return TRUE;
}

SIZE_T
NTAPI
RtlSizeHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags,
	IN PVOID BaseAddress
	)
{
	PUHEAP heap = (PUHEAP)HeapHandle;
	SIZE_T hdrSize = AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN);
	PUHEAP_BLOCK blk;

	(void)Flags;
	if (heap == NULL || heap->Magic != UHEAP_MAGIC || BaseAddress == NULL) {
		return (SIZE_T)-1;
	}
	blk = (PUHEAP_BLOCK)((PUCHAR)BaseAddress - hdrSize);
	if (blk->Magic != UBLOCK_MAGIC || !(blk->Flags & UBLOCK_FLAG_BUSY)) {
		return (SIZE_T)-1;
	}
	return blk->RequestedSize;
}

PVOID
NTAPI
RtlReAllocateHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags,
	IN PVOID BaseAddress,
	IN SIZE_T Size
	)
{
	SIZE_T oldSize;
	PVOID newPtr;
	SIZE_T copySize;

	if (BaseAddress == NULL) {
		return RtlAllocateHeap(HeapHandle, Flags, Size);
	}
	oldSize = RtlSizeHeap(HeapHandle, Flags, BaseAddress);
	if (oldSize == (SIZE_T)-1) {
		return NULL;
	}
	if (Flags & HEAP_REALLOC_IN_PLACE_ONLY) {
		SIZE_T hdrSize = AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN);
		PUHEAP_BLOCK blk = (PUHEAP_BLOCK)((PUCHAR)BaseAddress - hdrSize);
		if (Size <= blk->Size) {
			if ((Flags & HEAP_ZERO_MEMORY) && Size > oldSize) {
				RtlZeroMemory((PUCHAR)BaseAddress + oldSize, Size - oldSize);
			}
			blk->RequestedSize = Size;
			return BaseAddress;
		}
		return NULL;
	}

	newPtr = RtlAllocateHeap(HeapHandle, Flags, Size);
	if (newPtr == NULL) {
		return NULL;
	}
	copySize = oldSize < Size ? oldSize : Size;
	if (copySize > 0) {
		RtlCopyMemory(newPtr, BaseAddress, copySize);
	}
	RtlFreeHeap(HeapHandle, Flags, BaseAddress);
	return newPtr;
}

BOOLEAN
NTAPI
RtlLockHeap(
	IN PVOID HeapHandle
	)
{
	PUHEAP heap = (PUHEAP)HeapHandle;
	if (heap == NULL || heap->Magic != UHEAP_MAGIC) {
		return FALSE;
	}
	if (heap->HasLock) {
		RtlEnterCriticalSection(&heap->Lock);
	}
	return TRUE;
}

BOOLEAN
NTAPI
RtlUnlockHeap(
	IN PVOID HeapHandle
	)
{
	PUHEAP heap = (PUHEAP)HeapHandle;
	if (heap == NULL || heap->Magic != UHEAP_MAGIC) {
		return FALSE;
	}
	if (heap->HasLock) {
		RtlLeaveCriticalSection(&heap->Lock);
	}
	return TRUE;
}

SIZE_T
NTAPI
RtlCompactHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags
	)
{
	(void)HeapHandle;
	(void)Flags;
	return 0;
}

BOOLEAN
NTAPI
RtlValidateHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags,
	IN PVOID BaseAddress OPTIONAL
	)
{
	PUHEAP heap = (PUHEAP)HeapHandle;
	(void)Flags;
	if (heap == NULL || heap->Magic != UHEAP_MAGIC) {
		return FALSE;
	}
	if (BaseAddress != NULL) {
		SIZE_T hdrSize = AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN);
		PUHEAP_BLOCK blk = (PUHEAP_BLOCK)((PUCHAR)BaseAddress - hdrSize);
		return (blk->Magic == UBLOCK_MAGIC && (blk->Flags & UBLOCK_FLAG_BUSY)) ? TRUE : FALSE;
	}
	return TRUE;
}

NTSTATUS
NTAPI
RtlZeroHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags
	)
{
	(void)HeapHandle;
	(void)Flags;
	return STATUS_SUCCESS;
}

VOID
NTAPI
RtlProtectHeap(
	IN PVOID HeapHandle,
	IN BOOLEAN MakeReadOnly
	)
{
	(void)HeapHandle;
	(void)MakeReadOnly;
}

ULONG
NTAPI
RtlGetProcessHeaps(
	IN ULONG NumberOfHeaps,
	OUT PVOID *ProcessHeaps
	)
{
	ULONG count = 0;
	PLIST_ENTRY link;

	if (!RtlpHeapManagerInitialized) {
		return 0;
	}
	RtlEnterCriticalSection(&RtlpHeapListLock);
	for (link = RtlpHeapListHead.Flink; link != &RtlpHeapListHead; link = link->Flink) {
		PUHEAP h = CONTAINING_RECORD(link, UHEAP, ProcessHeapsLink);
		if (count < NumberOfHeaps && ProcessHeaps != NULL) {
			ProcessHeaps[count] = h;
		}
		count++;
	}
	RtlLeaveCriticalSection(&RtlpHeapListLock);
	return count;
}

NTSTATUS
NTAPI
RtlEnumProcessHeaps(
	IN PRTL_ENUM_HEAPS_ROUTINE EnumRoutine,
	IN PVOID Parameter
	)
{
	PLIST_ENTRY link;
	NTSTATUS st = STATUS_SUCCESS;

	if (!RtlpHeapManagerInitialized) {
		return STATUS_SUCCESS;
	}
	RtlEnterCriticalSection(&RtlpHeapListLock);
	for (link = RtlpHeapListHead.Flink; link != &RtlpHeapListHead; link = link->Flink) {
		PUHEAP h = CONTAINING_RECORD(link, UHEAP, ProcessHeapsLink);
		st = EnumRoutine(h, Parameter);
		if (!NT_SUCCESS(st)) {
			break;
		}
	}
	RtlLeaveCriticalSection(&RtlpHeapListLock);
	return st;
}

BOOLEAN
NTAPI
RtlGetUserInfoHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags,
	IN PVOID BaseAddress,
	OUT PVOID *UserValue OPTIONAL,
	OUT PULONG UserFlags OPTIONAL
	)
{
	SIZE_T hdrSize = AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN);
	PUHEAP_BLOCK blk;

	(void)HeapHandle;
	(void)Flags;
	if (BaseAddress == NULL) {
		return FALSE;
	}
	blk = (PUHEAP_BLOCK)((PUCHAR)BaseAddress - hdrSize);
	if (blk->Magic != UBLOCK_MAGIC) {
		return FALSE;
	}
	if (UserValue != NULL) {
		*UserValue = (PVOID)blk->UserValue;
	}
	if (UserFlags != NULL) {
		*UserFlags = blk->UserFlags;
	}
	return TRUE;
}

BOOLEAN
NTAPI
RtlSetUserValueHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags,
	IN PVOID BaseAddress,
	IN PVOID UserValue
	)
{
	SIZE_T hdrSize = AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN);
	PUHEAP_BLOCK blk;

	(void)HeapHandle;
	(void)Flags;
	if (BaseAddress == NULL) {
		return FALSE;
	}
	blk = (PUHEAP_BLOCK)((PUCHAR)BaseAddress - hdrSize);
	if (blk->Magic != UBLOCK_MAGIC) {
		return FALSE;
	}
	blk->UserValue = (ULONG_PTR)UserValue;
	return TRUE;
}

BOOLEAN
NTAPI
RtlSetUserFlagsHeap(
	IN PVOID HeapHandle,
	IN ULONG Flags,
	IN PVOID BaseAddress,
	IN ULONG UserFlagsReset,
	IN ULONG UserFlagsSet
	)
{
	SIZE_T hdrSize = AlignUp(sizeof(UHEAP_BLOCK), UHEAP_ALIGN);
	PUHEAP_BLOCK blk;

	(void)HeapHandle;
	(void)Flags;
	if (BaseAddress == NULL) {
		return FALSE;
	}
	blk = (PUHEAP_BLOCK)((PUCHAR)BaseAddress - hdrSize);
	if (blk->Magic != UBLOCK_MAGIC) {
		return FALSE;
	}
	blk->UserFlags = (blk->UserFlags & ~UserFlagsReset) | UserFlagsSet;
	return TRUE;
}
