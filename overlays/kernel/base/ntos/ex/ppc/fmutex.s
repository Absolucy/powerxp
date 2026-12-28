//++
//
// Module Name:
//
//    fmutex.s
//
// Abstract:
//
//    PowerPC fast mutex acquire and release routines.
//
// Environment:
//
//    Kernel mode only.
//
//--

        .extern ..DbgBreakPoint
        .extern ..KeWaitForSingleObject
        .extern ..KeSetEventBoostPriority
        .extern ..KiDispatchSoftwareInterrupt

#include "ksppc.h"

        .struct 0
        .space  StackFrameHeaderLength
FmAddr: .space  4
FmIrql: .space  4
Fm31:   .space  4
FmThr:  .space  4
        .align  3
FastMutexFrameLength:

//++
//
// VOID
// ExAcquireFastMutex (
//    IN PFAST_MUTEX FastMutex
//    )
//
//--

        LEAF_ENTRY(ExAcquireFastMutex)

        li      r.4, APC_LEVEL
        lbz     r.5, KiPcr+PcCurrentIrql(r.0)
        stb     r.4, KiPcr+PcCurrentIrql(r.0)

        lwz     r.6, KiPcr+PcCurrentThread(r.0)
        addi    r.7, r.3, FmCount

afmDec:
        lwarx   r.8, 0, r.7
        subi    r.9, r.8, 1
        stwcx.  r.9, 0, r.7
        bne-    afmDec
        isync
        cmpwi   r.8, 0
        ble     ..ExxAcquireFastMutex
        stb     r.5, FmOldIrql(r.3)
        stw     r.6, FmOwner(r.3)

        LEAF_EXIT(ExAcquireFastMutex)

        SPECIAL_ENTRY(ExxAcquireFastMutex)

        lwz     r.8, FmContention(r.3)
        li      r.4, Executive
        stwu    r.sp, -FastMutexFrameLength(r.sp)
        stw     r.31, Fm31(r.sp)
        li      r.7, 0
        mflr    r.31

        PROLOGUE_END(ExxAcquireFastMutex)

        stb     r.5, FmIrql(r.sp)
        stw     r.3, FmAddr(r.sp)
        li      r.5, KernelMode
        addi    r.8, r.8, 1
        stw     r.6, FmThr(r.sp)
        stw     r.8, FmContention(r.3)

#if DBG
        lwz     r.8, FmOwner(r.3)
        cmpw    r.8, r.6
        bne     afmWait
        bl      ..DbgBreakPoint
afmWait:
#endif

        li      r.6, FALSE
        addi    r.3, r.3, FmEvent
        bl      ..KeWaitForSingleObject
        lwz     r.3, FmAddr(r.sp)
        lbz     r.5, FmIrql(r.sp)
        lwz     r.6, FmThr(r.sp)
        mtlr    r.31
        lwz     r.31, Fm31(r.sp)
        stb     r.5, FmOldIrql(r.3)
        stw     r.6, FmOwner(r.3)

        addi    r.sp, r.sp, FastMutexFrameLength

        SPECIAL_EXIT(ExxAcquireFastMutex)

//++
//
// VOID
// ExReleaseFastMutex (
//    IN PFAST_MUTEX FastMutex
//    )
//
//--

        LEAF_ENTRY(ExReleaseFastMutex)

        lbz     r.4, FmOldIrql(r.3)
        li      r.0, 0
        stw     r.0, FmOwner(r.3)
        addi    r.5, r.3, FmCount
        sync
afmInc:
        lwarx   r.8, 0, r.5
        addi    r.9, r.8, 1
        stwcx.  r.9, 0, r.5
        bne-    afmInc
        cmpwi   r.8, 0
        bne     ..ExxReleaseFastMutex

        DISABLE_INTERRUPTS(r.8, r.9)

        lhz     r.7, KiPcr+PcSoftwareInterrupt(r.0)
        stb     r.4, KiPcr+PcCurrentIrql(r.0)

        ENABLE_INTERRUPTS(r.8)

        cmpw    r.4, r.7
        bgelr+
        b       ..KiDispatchSoftwareInterrupt

        DUMMY_EXIT(ExReleaseFastMutex)

        SPECIAL_ENTRY(ExxReleaseFastMutex)

        stwu    r.sp, -FastMutexFrameLength(r.sp)
        stw     r.31, Fm31(r.sp)
        mflr    r.31

        PROLOGUE_END(ExxReleaseFastMutex)

        stw     r.3, FmAddr(r.sp)
        stb     r.4, FmIrql(r.sp)
        addi    r.4, r.3, FmOwner
        addi    r.3, r.3, FmEvent
        bl      ..KeSetEventBoostPriority
        lbz     r.4, FmIrql(r.sp)

        DISABLE_INTERRUPTS(r.8, r.9)

        cmpwi   cr.1, r.4, APC_LEVEL
        lhz     r.7, KiPcr+PcSoftwareInterrupt(r.0)
        stb     r.4, KiPcr+PcCurrentIrql(r.0)

        ENABLE_INTERRUPTS(r.8)

        cmpw    r.4, r.7
        bge+    rfmexit

        bl      ..KiDispatchSoftwareInterrupt

rfmexit:
        mtlr    r.31
        lwz     r.31, Fm31(r.sp)
        addi    r.sp, r.sp, FastMutexFrameLength

        SPECIAL_EXIT(ExxReleaseFastMutex)

//++
//
// BOOLEAN
// ExTryToAcquireFastMutex (
//    IN PFAST_MUTEX FastMutex
//    )
//
//--

        LEAF_ENTRY(ExTryToAcquireFastMutex)

        DISABLE_INTERRUPTS(r.11, r.5)

        li      r.4, APC_LEVEL
        lbz     r.7, KiPcr+PcCurrentIrql(r.0)

        addi    r.5, r.3, FmCount
        lwz     r.6, KiPcr+PcCurrentThread(r.0)

afmTry:
        lwarx   r.8, 0, r.5
        subic.  r.9, r.8, 1
        blt     afmFailed
        stwcx.  r.9, 0, r.5
        bne-    afmTry
        isync
        stb     r.4, KiPcr+PcCurrentIrql(r.0)

        ENABLE_INTERRUPTS(r.11)

        stb     r.7, FmOldIrql(r.3)
        stw     r.6, FmOwner(r.3)
        li      r.3, TRUE
        blr

afmFailed:
        ENABLE_INTERRUPTS(r.11)

        li      r.3, FALSE

        LEAF_EXIT(ExTryToAcquireFastMutex)

//++
//
// VOID
// ExAcquireFastMutexUnsafe (
//    IN PFAST_MUTEX FastMutex
//    )
//
//--

        LEAF_ENTRY(ExAcquireFastMutexUnsafe)

        addi    r.7, r.3, FmCount
        lwz     r.6, KiPcr+PcCurrentThread(r.0)

afmDecUnsafe:
        lwarx   r.8, 0, r.7
        subi    r.9, r.8, 1
        stwcx.  r.9, 0, r.7
        bne-    afmDecUnsafe
        isync
        cmpwi   r.8, 0
        ble     ..ExxAcquireFastMutexUnsafe
        stw     r.6, FmOwner(r.3)

        LEAF_EXIT(ExAcquireFastMutexUnsafe)

        SPECIAL_ENTRY(ExxAcquireFastMutexUnsafe)

        lwz     r.8, FmContention(r.3)
        li      r.7, 0
        li      r.4, Executive
        stwu    r.sp, -FastMutexFrameLength(r.sp)
        li      r.5, KernelMode
        stw     r.31, Fm31(r.sp)
        mflr    r.31

        PROLOGUE_END(ExxAcquireFastMutexUnsafe)

        stw     r.6, FmThr(r.sp)
        addi    r.8, r.8, 1
        stw     r.3, FmAddr(r.sp)
        stw     r.8, FmContention(r.3)

#if DBG
        lwz     r.8, FmOwner(r.3)
        cmpw    r.8, r.6
        bne     afmWaitUnsafe
        bl      ..DbgBreakPoint
afmWaitUnsafe:
#endif

        li      r.6, FALSE
        addi    r.3, r.3, FmEvent
        bl      ..KeWaitForSingleObject
        lwz     r.3, FmAddr(r.sp)
        lwz     r.6, FmThr(r.sp)
        mtlr    r.31
        lwz     r.31, Fm31(r.sp)
        stw     r.6, FmOwner(r.3)

        addi    r.sp, r.sp, FastMutexFrameLength

        SPECIAL_EXIT(ExxAcquireFastMutexUnsafe)

//++
//
// VOID
// ExReleaseFastMutexUnsafe (
//    IN PFAST_MUTEX FastMutex
//    )
//
//--

        LEAF_ENTRY(ExReleaseFastMutexUnsafe)

        li      r.0, 0
        stw     r.0, FmOwner(r.3)
        addi    r.5, r.3, FmCount
        sync
afmIncUnsafe:
        lwarx   r.8, 0, r.5
        addi    r.9, r.8, 1
        stwcx.  r.9, 0, r.5
        bne-    afmIncUnsafe
        cmpwi   r.8, 0
        beqlr+

        addi    r.4, r.3, FmOwner
        addi    r.3, r.3, FmEvent
        b       ..KeSetEventBoostPriority

        DUMMY_EXIT(ExReleaseFastMutexUnsafe)
