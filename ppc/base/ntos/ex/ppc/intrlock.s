//++
//
// Module Name:
//
//    intrlock.s
//
// Abstract:
//
//    PowerPC interlocked arithmetic, list, sequenced SList, and 64-bit
//    atomic operations for NT 5.1 (32-bit little-endian PowerPC).
//
//    32-bit PowerPC lacks a 64-bit LL/SC or cmpxchg8b instruction, so
//    lockless-API SList operations and 64-bit interlocked operations
//    synchronize across CPUs and interrupts using cache-line-spaced
//    striped internal spinlock tables indexed by address.
//
// Environment:
//
//    Kernel mode.
//
//--

#include "ksppc.h"

#if !defined(NT_UP)
        .data
        .align  5
        .globl  ExpSListSpinLocks
ExpSListSpinLocks:
        .space  16 * 32

        .align  5
        .globl  ExpInterlocked64SpinLocks
ExpInterlocked64SpinLocks:
        .space  16 * 32
#endif

//++
//
// LARGE_INTEGER
// ExInterlockedAddLargeInteger (
//    IN PLARGE_INTEGER Addend,
//    IN LARGE_INTEGER Increment,
//    IN PKSPIN_LOCK Lock
//    )
//
// ABI: r.3 = hidden return ptr, r.4 = Addend, r.5/r.6 = Increment, r.7 = Lock
//
//--

        LEAF_ENTRY(ExInterlockedAddLargeInteger)
        ALTERNATE_ENTRY(ExInterlockedExchangeAddLargeInteger)

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.7, r.7, r.9, addli, addliw)
#endif

        lwz     r.10, 0(r.4)
        lwz     r.11, 4(r.4)
        addc    r.5, r.10, r.5
        adde    r.6, r.11, r.6
        stw     r.5, 0(r.4)
        stw     r.6, 4(r.4)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.7, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)

        stw     r.10, 0(r.3)
        stw     r.11, 4(r.3)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.7, r.9, addli, addliw, addlix, r.8, r.12)
#endif

        DUMMY_EXIT(ExInterlockedAddLargeInteger)

//++
//
// VOID
// ExInterlockedAddLargeStatistic (
//    IN PLARGE_INTEGER Addend,
//    IN ULONG Increment
//    )
//
//--

        LEAF_ENTRY(ExInterlockedAddLargeStatistic)

storelsfailed:
        lwarx   r.8, 0, r.3
        addc    r.9, r.8, r.4
        stwcx.  r.9, 0, r.3
        bne-    storelsfailed

        subfe.  r.0, r.0, r.0
        bnelr+

        li      r.10, 4

storels2failed:
        lwarx   r.8, r.10, r.3
        addi    r.8, r.8, 1
        stwcx.  r.8, r.10, r.3
        bne-    storels2failed

        LEAF_EXIT(ExInterlockedAddLargeStatistic)

//++
//
// ULONG
// ExInterlockedAddUlong (
//    IN PULONG Addend,
//    IN ULONG Increment,
//    IN PKSPIN_LOCK Lock
//    )
//
//--

        LEAF_ENTRY(ExInterlockedAddUlong)

        mr      r.6, r.3

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.5, r.5, r.9, addul, addulw)
#endif

        lwz     r.3, 0(r.6)
        add     r.4, r.3, r.4
        stw     r.4, 0(r.6)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.5, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.5, r.9, addul, addulw, addulx, r.8, r.12)
#endif

        DUMMY_EXIT(ExInterlockedAddUlong)

//++
//
// ULONG
// ExInterlockedExchangeUlong (
//    IN PULONG Source,
//    IN ULONG Value,
//    IN PKSPIN_LOCK Lock
//    )
//
//--

        LEAF_ENTRY(ExInterlockedExchangeUlong)
        ALTERNATE_ENTRY(ExPpcInterlockedExchangeUlong)
        ALTERNATE_ENTRY(InterlockedExchange)

        sync
exchgfailed:
        lwarx   r.5, 0, r.3
        stwcx.  r.4, 0, r.3
        bne-    exchgfailed
        isync

        mr      r.3, r.5

        LEAF_EXIT(ExInterlockedExchangeUlong)

//++
//
// INTERLOCKED_RESULT
// ExInterlockedDecrementLong (
//    IN PLONG Addend,
//    IN PKSPIN_LOCK Lock
//    )
//
//--

        LEAF_ENTRY(ExInterlockedDecrementLong)
        ALTERNATE_ENTRY(ExPpcInterlockedDecrementLong)

        sync
decfailed:
        lwarx   r.5, 0, r.3
        subi    r.4, r.5, 1
        stwcx.  r.4, 0, r.3
        bne-    decfailed
        isync

        addic.  r.5, r.5, -1
        mfcr    r.3
        rlwinm  r.3, r.3, 2, 30, 31
        neg     r.3, r.3

        LEAF_EXIT(ExInterlockedDecrementLong)

//++
//
// LONG
// InterlockedDecrement (
//    IN PLONG Addend
//    )
//
//--

        LEAF_ENTRY(InterlockedDecrement)

        sync
dec2failed:
        lwarx   r.5, 0, r.3
        subi    r.4, r.5, 1
        stwcx.  r.4, 0, r.3
        bne-    dec2failed
        isync

        mr      r.3, r.4

        LEAF_EXIT(InterlockedDecrement)

//++
//
// INTERLOCKED_RESULT
// ExInterlockedIncrementLong (
//    IN PLONG Addend,
//    IN PKSPIN_LOCK Lock
//    )
//
//--

        LEAF_ENTRY(ExInterlockedIncrementLong)
        ALTERNATE_ENTRY(ExPpcInterlockedIncrementLong)

        sync
incfailed:
        lwarx   r.5, 0, r.3
        addi    r.4, r.5, 1
        stwcx.  r.4, 0, r.3
        bne-    incfailed
        isync

        addic.  r.5, r.5, 1
        mfcr    r.3
        rlwinm  r.3, r.3, 2, 30, 31
        neg     r.3, r.3

        LEAF_EXIT(ExInterlockedIncrementLong)

//++
//
// LONG
// InterlockedIncrement (
//    IN PLONG Addend
//    )
//
//--

        LEAF_ENTRY(InterlockedIncrement)

        sync
inc2failed:
        lwarx   r.5, 0, r.3
        addi    r.4, r.5, 1
        stwcx.  r.4, 0, r.3
        bne-    inc2failed
        isync

        mr      r.3, r.4

        LEAF_EXIT(InterlockedIncrement)

//++
//
// LONG
// InterlockedCompareExchange (
//    IN OUT PLONG Destination,
//    IN LONG Exchange,
//    IN LONG Comperand
//    )
//
//--

        LEAF_ENTRY(InterlockedCompareExchange)

        sync
Icmp10:
        lwarx   r.6, 0, r.3
        cmpw    r.6, r.5
        bne-    Icmp20
        stwcx.  r.4, 0, r.3
        bne-    Icmp10
        isync
Icmp20:
        mr      r.3, r.6

        LEAF_EXIT(InterlockedCompareExchange)

//++
//
// LONG
// InterlockedExchangeAdd (
//    IN OUT PLONG Addend,
//    IN LONG Increment
//    )
//
//--

        LEAF_ENTRY(InterlockedExchangeAdd)

        sync
add1failed:
        lwarx   r.5, 0, r.3
        add     r.6, r.5, r.4
        stwcx.  r.6, 0, r.3
        bne-    add1failed
        isync

        mr      r.3, r.5

        LEAF_EXIT(InterlockedExchangeAdd)

//++
//
// PLIST_ENTRY
// ExInterlockedInsertHeadList (
//    IN PLIST_ENTRY ListHead,
//    IN PLIST_ENTRY ListEntry,
//    IN PKSPIN_LOCK Lock
//    )
//
//--

        LEAF_ENTRY(ExInterlockedInsertHeadList)

        mr      r.6, r.3

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.5, r.5, r.9, inshl, inshlw)
#endif

        lwz     r.7, LsFlink(r.6)
        stw     r.6, LsBlink(r.4)
        stw     r.7, LsFlink(r.4)
        xor.    r.3, r.7, r.6
        stw     r.4, LsBlink(r.7)
        stw     r.4, LsFlink(r.6)
        beq     nullhlist
        mr      r.3, r.7
nullhlist:

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.5, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.5, r.9, inshl, inshlw, inshlx, r.8, r.12)
#endif

        DUMMY_EXIT(ExInterlockedInsertHeadList)

//++
//
// PLIST_ENTRY
// ExInterlockedInsertTailList (
//    IN PLIST_ENTRY ListHead,
//    IN PLIST_ENTRY ListEntry,
//    IN PKSPIN_LOCK Lock
//    )
//
//--

        LEAF_ENTRY(ExInterlockedInsertTailList)

        mr      r.6, r.3

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.5, r.5, r.9, instl, instlw)
#endif

        lwz     r.7, LsBlink(r.6)
        stw     r.6, LsFlink(r.4)
        stw     r.7, LsBlink(r.4)
        xor.    r.3, r.7, r.6
        stw     r.4, LsBlink(r.6)
        stw     r.4, LsFlink(r.7)
        beq     nulltlist
        mr      r.3, r.7
nulltlist:

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.5, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.5, r.9, instl, instlw, instlx, r.8, r.12)
#endif

        DUMMY_EXIT(ExInterlockedInsertTailList)

//++
//
// PLIST_ENTRY
// ExInterlockedRemoveHeadList (
//    IN PLIST_ENTRY ListHead,
//    IN PKSPIN_LOCK Lock
//    )
//
//--

        LEAF_ENTRY(ExInterlockedRemoveHeadList)

        mr      r.6, r.3

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.4, r.4, r.9, remhl, remhlw)
#endif

        lwz     r.7, LsFlink(r.6)
        xor.    r.3, r.7, r.6
        beq     nullrlist
        lwz     r.10, LsFlink(r.7)
        mr      r.3, r.7
        stw     r.10, LsFlink(r.6)
        stw     r.6, LsBlink(r.10)
nullrlist:

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.4, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.4, r.9, remhl, remhlw, remhlx, r.8, r.12)
#endif

        DUMMY_EXIT(ExInterlockedRemoveHeadList)

//++
//
// PSINGLE_LIST_ENTRY
// ExInterlockedPopEntryList (
//    IN PSINGLE_LIST_ENTRY ListHead,
//    IN PKSPIN_LOCK Lock
//    )
//
//--

        LEAF_ENTRY(ExInterlockedPopEntryList)

        mr      r.6, r.3

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.4, r.4, r.9, popel, popelw)
#endif

        lwz     r.3, 0(r.6)
        cmpwi   r.3, 0
        beq     nullplist
        lwz     r.5, 0(r.3)
        stw     r.5, 0(r.6)
nullplist:

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.4, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.4, r.9, popel, popelw, popelx, r.8, r.12)
#endif

        DUMMY_EXIT(ExInterlockedPopEntryList)

//++
//
// PSINGLE_LIST_ENTRY
// ExInterlockedPushEntryList (
//    IN PSINGLE_LIST_ENTRY ListHead,
//    IN PSINGLE_LIST_ENTRY ListEntry,
//    IN PKSPIN_LOCK Lock
//    )
//
//--

        LEAF_ENTRY(ExInterlockedPushEntryList)

        mr      r.6, r.3

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.5, r.5, r.9, pushel, pushelw)
#endif

        lwz     r.3, 0(r.6)
        stw     r.4, 0(r.6)
        stw     r.3, 0(r.4)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.5, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.5, r.9, pushel, pushelw, pushelx, r.8, r.12)
#endif

        DUMMY_EXIT(ExInterlockedPushEntryList)

//++
//
// PSLIST_ENTRY
// InterlockedPopEntrySList (
//    IN PSLIST_HEADER ListHead
//    )
//
// Also aliased as ExInterlockedPopEntrySList(ListHead, Lock) and
// ExpInterlockedPopEntrySList(ListHead).
//
// FirstEntry->Next is dereferenced with interrupts enabled and no spinlock
// held so paged lookaside entries can fault in safely and APC/fault
// rewinding to ExpInterlockedPopEntrySListResume never deadlocks.
//
//--

        LEAF_ENTRY(InterlockedPopEntrySList)
        ALTERNATE_ENTRY(ExInterlockedPopEntrySList)
        ALTERNATE_ENTRY(ExpInterlockedPopEntrySList)

        START_REGION(ExpInterlockedPopEntrySListResume)
        lwz     r.7, 4(r.3)
        isync
        lwz     r.4, 0(r.3)
        cmpwi   r.4, 0
        beq     popsl_empty

        START_REGION(ExpInterlockedPopEntrySListFault)
        lwz     r.5, 0(r.4)

        END_REGION(ExpInterlockedPopEntrySListEnd)
        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        lwz     r.6, [toc]ExpSListSpinLocks(r.2)
        rlwinm  r.10, r.3, 2, 0x1e0
        add     r.6, r.6, r.10
        ACQUIRE_SPIN_LOCK(r.6, r.6, r.9, popsl_lk, popsl_lkw)
#endif

        lwz     r.10, 0(r.3)
        lwz     r.11, 4(r.3)
        cmpw    cr.0, r.10, r.4
        cmpw    cr.1, r.11, r.7
        bne     cr.0, popsl_retry
        bne     cr.1, popsl_retry

        addi    r.11, r.7, -1
        stw     r.5, 0(r.3)
        stw     r.11, 4(r.3)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.6, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        mr      r.3, r.4
        blr

popsl_retry:
#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.6, r.9)
#endif
        ENABLE_INTERRUPTS(r.8)
        b       ExpInterlockedPopEntrySListResume

popsl_empty:
        li      r.3, 0
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.6, r.9, popsl_lk, popsl_lkw, popsl_lkx, r.8, r.12)
#endif

        DUMMY_EXIT(InterlockedPopEntrySList)

//++
//
// PSLIST_ENTRY
// InterlockedPushEntrySList (
//    IN PSLIST_HEADER ListHead,
//    IN PSLIST_ENTRY ListEntry
//    )
//
// Also aliased as ExInterlockedPushEntrySList(ListHead, ListEntry, Lock)
// and ExpInterlockedPushEntrySList(ListHead, ListEntry).
//
//--

        LEAF_ENTRY(InterlockedPushEntrySList)
        ALTERNATE_ENTRY(ExInterlockedPushEntrySList)
        ALTERNATE_ENTRY(ExpInterlockedPushEntrySList)

        mr      r.6, r.3

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        lwz     r.5, [toc]ExpSListSpinLocks(r.2)
        rlwinm  r.10, r.6, 2, 0x1e0
        add     r.5, r.5, r.10
        ACQUIRE_SPIN_LOCK(r.5, r.5, r.9, pushsl_lk, pushsl_lkw)
#endif

        lwz     r.7, 4(r.6)
        lwz     r.3, 0(r.6)
        addi    r.7, r.7, 1
        stw     r.4, 0(r.6)
        addis   r.7, r.7, 1
        stw     r.3, 0(r.4)
        stw     r.7, 4(r.6)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.5, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.5, r.9, pushsl_lk, pushsl_lkw, pushsl_lkx, r.8, r.12)
#endif

        DUMMY_EXIT(InterlockedPushEntrySList)

//++
//
// PSLIST_ENTRY
// InterlockedPushListSList (
//    IN PSLIST_HEADER ListHead,
//    IN PSLIST_ENTRY List,
//    IN PSLIST_ENTRY ListEnd,
//    IN ULONG Count
//    )
//
//--

        LEAF_ENTRY(InterlockedPushListSList)

        mr      r.11, r.3

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        lwz     r.7, [toc]ExpSListSpinLocks(r.2)
        rlwinm  r.10, r.11, 2, 0x1e0
        add     r.7, r.7, r.10
        ACQUIRE_SPIN_LOCK(r.7, r.7, r.9, pushlsl_lk, pushlsl_lkw)
#endif

        lwz     r.3, 0(r.11)
        lwz     r.10, 4(r.11)
        stw     r.3, 0(r.5)
        stw     r.4, 0(r.11)
        addis   r.10, r.10, 1
        add     r.10, r.10, r.6
        stw     r.10, 4(r.11)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.7, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.7, r.9, pushlsl_lk, pushlsl_lkw, pushlsl_lkx, r.8, r.12)
#endif

        DUMMY_EXIT(InterlockedPushListSList)

//++
//
// PSLIST_ENTRY
// ExInterlockedFlushSList (
//    IN PSLIST_HEADER ListHead
//    )
//
// Also aliased as ExpInterlockedFlushSList.
//
//--

        LEAF_ENTRY(ExInterlockedFlushSList)
        ALTERNATE_ENTRY(ExpInterlockedFlushSList)

        mr      r.6, r.3

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        lwz     r.5, [toc]ExpSListSpinLocks(r.2)
        rlwinm  r.10, r.6, 2, 0x1e0
        add     r.5, r.5, r.10
        ACQUIRE_SPIN_LOCK(r.5, r.5, r.9, flushsl_lk, flushsl_lkw)
#endif

        lwz     r.3, 0(r.6)
        cmpwi   r.3, 0
        beq     flushsl_empty
        lwz     r.7, 4(r.6)
        li      r.0, 0
        rlwinm  r.7, r.7, 0, 0xffff0000
        stw     r.0, 0(r.6)
        stw     r.7, 4(r.6)

flushsl_empty:
#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.5, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.5, r.9, flushsl_lk, flushsl_lkw, flushsl_lkx, r.8, r.12)
#endif

        DUMMY_EXIT(ExInterlockedFlushSList)

//++
//
// LONGLONG
// ExfInterlockedCompareExchange64 (
//    IN OUT PLONGLONG Destination,
//    IN PLONGLONG Exchange,
//    IN PLONGLONG Comperand
//    )
//
// Also aliased as ExInterlockedCompareExchange64(Dest, Exch, Comp, Lock).
// Returns previous 64-bit value in r.3 (low) and r.4 (high).
//
//--

        LEAF_ENTRY(ExfInterlockedCompareExchange64)
        ALTERNATE_ENTRY(ExInterlockedCompareExchange64)

        lwz     r.0, 0(r.5)
        lwz     r.5, 4(r.5)
        lwz     r.7, 0(r.4)
        lwz     r.4, 4(r.4)

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        lwz     r.6, [toc]ExpInterlocked64SpinLocks(r.2)
        rlwinm  r.10, r.3, 2, 0x1e0
        add     r.6, r.6, r.10
        ACQUIRE_SPIN_LOCK(r.6, r.6, r.9, fcmpx64_lk, fcmpx64_lkw)
#endif

        lwz     r.10, 0(r.3)
        lwz     r.11, 4(r.3)
        cmpw    cr.0, r.0, r.10
        cmpw    cr.1, r.5, r.11
        bne     cr.0, fcmpx64_no
        bne     cr.1, fcmpx64_no

        stw     r.7, 0(r.3)
        stw     r.4, 4(r.3)

fcmpx64_no:
#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.6, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)

        mr      r.3, r.10
        mr      r.4, r.11
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.6, r.9, fcmpx64_lk, fcmpx64_lkw, fcmpx64_lkx, r.8, r.12)
#endif

        DUMMY_EXIT(ExfInterlockedCompareExchange64)

//++
//
// LONGLONG
// InterlockedCompareExchange64 (
//    IN OUT LONGLONG volatile *Destination,
//    IN LONGLONG Exchange,
//    IN LONGLONG Comperand
//    )
//
// ABI: r.3 = Dest, r.5/r.6 = Exchange (lo/hi), r.7/r.8 = Comperand (lo/hi).
// Returns previous 64-bit value in r.3 (low) and r.4 (high).
//
//--

        LEAF_ENTRY(InterlockedCompareExchange64)

        DISABLE_INTERRUPTS(r.0, r.12)

#if !defined(NT_UP)
        lwz     r.4, [toc]ExpInterlocked64SpinLocks(r.2)
        rlwinm  r.10, r.3, 2, 0x1e0
        add     r.4, r.4, r.10
        ACQUIRE_SPIN_LOCK(r.4, r.4, r.9, cmpx64_lk, cmpx64_lkw)
#endif

        lwz     r.10, 0(r.3)
        lwz     r.11, 4(r.3)
        cmpw    cr.0, r.7, r.10
        cmpw    cr.1, r.8, r.11
        bne     cr.0, cmpx64_no
        bne     cr.1, cmpx64_no

        stw     r.5, 0(r.3)
        stw     r.6, 4(r.3)

cmpx64_no:
#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.4, r.9)
#endif

        ENABLE_INTERRUPTS(r.0)

        mr      r.3, r.10
        mr      r.4, r.11
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.4, r.9, cmpx64_lk, cmpx64_lkw, cmpx64_lkx, r.0, r.12)
#endif

        DUMMY_EXIT(InterlockedCompareExchange64)

//++
//
// LONGLONG
// InterlockedIncrement64 (
//    IN OUT LONGLONG volatile *Addend
//    )
//
// Returns incremented 64-bit value in r.3 (low) and r.4 (high).
//
//--

        LEAF_ENTRY(InterlockedIncrement64)

        DISABLE_INTERRUPTS(r.8, r.12)

#if !defined(NT_UP)
        lwz     r.4, [toc]ExpInterlocked64SpinLocks(r.2)
        rlwinm  r.10, r.3, 2, 0x1e0
        add     r.4, r.4, r.10
        ACQUIRE_SPIN_LOCK(r.4, r.4, r.9, inc64_lk, inc64_lkw)
#endif

        lwz     r.10, 0(r.3)
        lwz     r.11, 4(r.3)
        addic   r.10, r.10, 1
        addze   r.11, r.11
        stw     r.10, 0(r.3)
        stw     r.11, 4(r.3)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.4, r.9)
#endif

        ENABLE_INTERRUPTS(r.8)

        mr      r.3, r.10
        mr      r.4, r.11
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.4, r.9, inc64_lk, inc64_lkw, inc64_lkx, r.8, r.12)
#endif

        DUMMY_EXIT(InterlockedIncrement64)
