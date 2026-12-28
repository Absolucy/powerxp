//++
//
// Module Name:
//
//    hifreqlk.s
//
// Abstract:
//
//    Cache-line separated storage for high-frequency spinlocks and hot
//    scheduler, timer, and memory-manager kernel globals on PowerPC.
//
// Environment:
//
//    Kernel mode.
//
//--

#include "ksppc.h"

#if defined(NT_UP)
#define ALIGN .align 2
#else
#define ALIGN .align 6
#endif

        .data

        .globl  AfdWorkQueueSpinLock
        ALIGN
AfdWorkQueueSpinLock:
        .long   0

        .globl  CcBcbSpinLock
        ALIGN
CcBcbSpinLock:
        .long   0

        .globl  CcMasterSpinLock
        ALIGN
CcMasterSpinLock:
        .long   0

        .globl  CcVacbSpinLock
        ALIGN
CcVacbSpinLock:
        .long   0

        .globl  ExpResourceSpinLock
        ALIGN
ExpResourceSpinLock:
        .long   0

        .globl  IopCancelSpinLock
        ALIGN
IopCancelSpinLock:
        .long   0

        .globl  IopCompletionLock
        ALIGN
IopCompletionLock:
        .long   0

        .globl  IopDatabaseLock
        ALIGN
IopDatabaseLock:
        .long   0

        .globl  IopFastLockSpinLock
        ALIGN
IopFastLockSpinLock:
        .long   0

        .globl  IopVpbSpinLock
        ALIGN
IopVpbSpinLock:
        .long   0

        .globl  IoStatisticsLock
        ALIGN
IoStatisticsLock:
        .long   0

        .globl  KiContextSwapLock
        ALIGN
KiContextSwapLock:
        .long   0

        .globl  KiDispatcherLock
        ALIGN
KiDispatcherLock:
        .long   0

        .globl  MmChargeCommitmentLock
        ALIGN
MmChargeCommitmentLock:
        .long   0

        .globl  MmPfnLock
        ALIGN
MmPfnLock:
        .long   0

        .globl  NonPagedPoolLock
        ALIGN
NonPagedPoolLock:
        .long   0

        .globl  NtfsStructLock
        ALIGN
NtfsStructLock:
        .long   0

//
// Reserved 8-byte slot for KiHardwareTrigger because ke/bugcheck.c uses
// InterlockedIncrement64 on non-x86 builds.
//

        .globl  KiHardwareTrigger
        ALIGN
KiHardwareTrigger:
        .long   0, 0

        .globl  IopLookasideIrpFloat
        ALIGN
IopLookasideIrpFloat:
        .long   0

        .globl  IopLookasideIrpLimit
IopLookasideIrpLimit:
        .long   0

        .align  6
        .globl  KeTickCount
KeTickCount:
        .long   0, 0, 0

        .globl  KeMaximumIncrement
KeMaximumIncrement:
        .long   0

        .globl  KeTimeAdjustment
KeTimeAdjustment:
        .long   0

        .globl  KiTickOffset
KiTickOffset:
        .long   0

        ALIGN
        .globl  KiMaximumDpcQueueDepth
KiMaximumDpcQueueDepth:
        .long   4

        .globl  KiMinimumDpcRate
KiMinimumDpcRate:
        .long   3

        .globl  KiAdjustDpcThreshold
KiAdjustDpcThreshold:
        .long   20

        .globl  KiIdealDpcRate
KiIdealDpcRate:
        .long   20

        ALIGN
        .globl  KiTbFlushTimeStamp
KiTbFlushTimeStamp:
        .long   0

//
// Dispatcher-lock protected scheduling summaries in one cache line.
//

        ALIGN
        .globl  KiIdleSummary
KiIdleSummary:
        .long   0

        .globl  KiIdleSMTSummary
KiIdleSMTSummary:
        .long   0

        .globl  KiReadySummary
KiReadySummary:
        .long   0

        .globl  PoSleepingSummary
PoSleepingSummary:
        .long   0

//
// Deferred PFN dereference SLIST_HEADER (8 bytes, 8-byte aligned).
//

        .align  6
        .globl  MmPfnDereferenceSListHead
MmPfnDereferenceSListHead:
        .long   0, 0

        ALIGN
        .globl  MmPfnDeferredList
MmPfnDeferredList:
        .long   0

        ALIGN
        .globl  MmSystemLockPagesCount
MmSystemLockPagesCount:
        .long   0
