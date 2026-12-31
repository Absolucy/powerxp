//++
//
// Module Name:
//
//    clock.s
//
// Abstract:
//
//    This module implements interval and profile clock interrupt handling
//    for PowerPC on Windows XP (NT 5.1).
//
// Environment:
//
//    Kernel mode only.
//
//--

        .file   "clock.s"

#include "ksppc.h"

        .extern KeTickCount
        .extern KeTimeAdjustment
        .extern KiAdjustDpcThreshold
        .extern KiIdealDpcRate
        .extern KiMaximumDpcQueueDepth
        .extern KiProfileListHead
        .extern KiProfileLock
        .extern KiTimerTableListHead
        .extern KiTimerExpireDpc
        .extern KiTickOffset
        .extern KeMaximumIncrement

//++
//
// VOID
// KeUpdateSystemTime (
//    IN PKTRAP_FRAME TrapFrame,
//    IN ULONG TimeIncrement
//    )
//
//--

        .set    cr.5.gt, 21
        .set    cr.0.gt, 1

        LEAF_ENTRY(KeUpdateSystemTime)

        lwz     r.5,  [toc]KiTickOffset(r.toc)
        lwz     r.12, [toc]KeMaximumIncrement(r.toc)
        lwz     r.7,  KiPcr2 + Pc2InterruptTime + 0(r.0)
        lwz     r.8,  KiPcr2 + Pc2InterruptTime + 4(r.0)
        lwz     r.10, [toc]KeTickCount(r.toc)
        lwz     r.11, [toc]KiTimerTableListHead(r.toc)

        lwz     r.9,  0(r.5)                    // get tick offset value
        lwz     r.12, 0(r.12)                   // get maximum increment value
        addc    r.7,  r.7, r.4                  // add time increment value
        addze   r.8,  r.8                       // increment high interrupt time

        stw     r.8,  KiPcr2 + Pc2InterruptTime + 8(r.0)
        stw     r.7,  KiPcr2 + Pc2InterruptTime + 0(r.0)
        stw     r.8,  KiPcr2 + Pc2InterruptTime + 4(r.0)

        sub.    r.9,  r.9, r.4                  // subtract time increment
        lwz     r.4,  [toc]KeTimeAdjustment(r.toc)
        stw     r.9,  0(r.5)                    // store tick offset value
        add     r.9,  r.12, r.9                 // add maximum inc to residue
        crmove  cr.5.gt, cr.0.gt                // save cr.0 gt for later
        lwz     r.6,  0(r.10)                   // get low tick count
        bgt     check_timer                     // jif tick not completed

        stw     r.9,  0(r.5)                    // store next tick offset value
        lwz     r.4,  0(r.4)                    // get time adjustment value

        lwz     r.0,  KiPcr2 + Pc2SystemTime + 0(r.0)
        lwz     r.9,  KiPcr2 + Pc2SystemTime + 4(r.0)
        addc    r.0,  r.4, r.0
        lwz     r.4,  4(r.10)                   // get high tick count
        addze   r.9,  r.9

        stw     r.9,  KiPcr2 + Pc2SystemTime + 8(r.0)
        stw     r.0,  KiPcr2 + Pc2SystemTime + 0(r.0)
        stw     r.9,  KiPcr2 + Pc2SystemTime + 4(r.0)

        addic   r.9,  r.6, 1                    // increment tick count
        addze   r.4,  r.4                       // increment high word
        stw     r.9,  KiPcr2 + Pc2TickCountLow(r.0)
        stw     r.4,  8(r.10)                   // store high 2 tick count
        stw     r.9,  0(r.10)                   // store low tick count
        stw     r.4,  4(r.10)                   // store high 1 tick count

        // Check timer expiration at old hand value
        rlwinm  r.10, r.6, 3, (TIMER_TABLE_SIZE - 1) << 3
        add     r.10, r.11, r.10
        lwz     r.9,  LsFlink(r.10)
        cmplw   cr.7, r.9, r.10
        lwz     r.4,  TiDueTime + TmHighTime - TiTimerListEntry(r.9)
        lwz     r.5,  TiDueTime + TmLowTime  - TiTimerListEntry(r.9)
        beq     cr.7, check_next_hand

        cmplw   cr.6, r.4, r.8
        cmplw   cr.7, r.5, r.7
        bgt     cr.6, check_next_hand
        blt     cr.6, expire
        ble     cr.7, expire

check_next_hand:
        addi    r.6,  r.6, 1
check_timer:
        rlwinm  r.10, r.6, 3, (TIMER_TABLE_SIZE - 1) << 3
        add     r.10, r.11, r.10
        lwz     r.9,  LsFlink(r.10)
        cmplw   cr.7, r.9, r.10
        lwz     r.5,  TiDueTime + TmLowTime - TiTimerListEntry(r.9)
        beq     cr.7, kust_exit

        lwz     r.4,  TiDueTime + TmHighTime - TiTimerListEntry(r.9)
        cmplw   cr.6, r.4, r.8
        cmplw   cr.7, r.5, r.7
        bgt     cr.6, kust_exit
        blt     cr.6, expire
        bgt     cr.7, kust_exit

expire:
        lwz     r.9,  KiPcr+PcPrcb(r.0)
        lwz     r.10, [toc]KiTimerExpireDpc(r.toc)
        addi    r.11, r.9, PbDpcListHead
        addi    r.7,  r.9, PbDpcLock

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.7, r.11, r.0, expire_lock, expire_lock_spin)
#endif

        lwz     r.8,  DpLock(r.10)
        addi    r.5,  r.10, DpDpcListEntry
        lwz     r.12, LsBlink(r.11)
        cmplwi  r.8,  0
        bne     queued
        lwz     r.8,  PbDpcQueueDepth(r.9)
        stw     r.7,  DpLock(r.10)
        stw     r.6,  DpSystemArgument1(r.10)

        stw     r.5,  LsBlink(r.11)
        stw     r.5,  LsFlink(r.12)
        stw     r.11, LsFlink(r.5)
        stw     r.12, LsBlink(r.5)

        addi    r.8, r.8, 1
        stw     r.8, PbDpcQueueDepth(r.9)

        SOFTWARE_INTERRUPT(DISPATCH_LEVEL, r.4)

queued:

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.7, r.0)
#endif

kust_exit:
        ble     cr.5, ..KeUpdateRunTime         // if lez, full tick
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.7, r.0, expire_lock, expire_lock_spin)
#endif

        DUMMY_EXIT(KeUpdateSystemTime)

//++
//
// VOID
// KeUpdateRunTime (
//    IN PKTRAP_FRAME TrapFrame
//    )
//
//--

        LEAF_ENTRY(KeUpdateRunTime)

        lwz     r.9,  KiPcr+PcPrcb(r.0)         // get current processor block
        lwz     r.5,  PbSkipTick(r.9)           // XP skip-tick check
        cmpwi   r.5,  0
        beq+    kurt_no_skip
        li      r.5,  0
        stw     r.5,  PbSkipTick(r.9)
        blr

kurt_no_skip:
        lwz     r.7,  TrMsr(r.3)                // get saved machine status
        lbz     r.10, TrOldIrql(r.3)            // get previous IRQL
        lwz     r.4,  KiPcr+PcCurrentThread(r.0)
        lwz     r.8,  ThUserTime(r.4)
        lwz     r.11, PbDpcRoutineActive(r.9)
        extrwi. r.7,  r.7, 1, MSR_PR            // test previous mode
        lwz     r.6,  ThApcState + AsProcess(r.4)
        cmpwi   cr.1, r.11, 0                   // DPC active?
        bne     user                            // jif previous mode was user

        lwz     r.11, ThKernelTime(r.4)
        cmpwi   r.10, DISPATCH_LEVEL
        addi    r.7,  r.9, PbInterruptTime
        blt     kernel
        bgt     intrpt
        addi    r.7,  r.9, PbDpcTime
        beq     cr.1, kernel

intrpt:
        lwz     r.8,  0(r.7)
        addi    r.5,  r.9, PbKernelTime
        addi    r.8,  r.8, 1
        stw     r.8,  0(r.7)
        b       processor

kernel:
        addi    r.6,  r.6, PrKernelTime
        addi    r.5,  r.9, PbKernelTime
        addi    r.11, r.11, 1
        stw     r.11, ThKernelTime(r.4)
        b       continue

user:
        addi    r.6,  r.6, PrUserTime
        addi    r.5,  r.9, PbUserTime
        addi    r.8,  r.8, 1
        stw     r.8,  ThUserTime(r.4)

continue:
        lwarx   r.10, 0, r.6
        addi    r.10, r.10, 1
        stwcx.  r.10, 0, r.6
        bne-    continue

processor:
        lwz     r.10, 0(r.5)
        lwz     r.8,  PbDpcQueueDepth(r.9)
        lwz     r.6,  PbDpcLastCount(r.9)
        lwz     r.7,  PbDpcRequestRate(r.9)
        lwz     r.0,  PbDpcInterruptRequested(r.9)
        addi    r.10, r.10, 1
        stw     r.10, 0(r.5)
        lwz     r.5,  PbDpcCount(r.9)
        cmpwi   cr.0, r.8, 0
        lwz     r.8,  [toc]KiAdjustDpcThreshold(r.toc)
        stw     r.5,  PbDpcLastCount(r.9)
        sub     r.5,  r.5, r.6
        cmpwi   cr.7, r.0, 0
        add     r.5,  r.5, r.7
        srwi    r.5,  r.5, 1
        stw     r.5,  PbDpcRequestRate(r.9)
        lwz     r.0,  0(r.8)
        lwz     r.7,  PbMaximumDpcQueueDepth(r.9)

        bne     cr.1, nodpc
        beq     cr.0, nodpc
        bne     cr.7, nodpc

        lwz     r.6,  [toc]KiIdealDpcRate(r.toc)
        stw     r.0,  PbAdjustDpcThreshold(r.9)
        lwz     r.6,  0(r.6)
        li      r.0,  1
        stb     r.0,  KiPcr+PcDispatchInterrupt(r.0)
        cmpw    cr.6, r.5, r.6
        subic.  r.7,  r.7, 1
        bge     cr.6, ..KiDecrementQuantum
        beq     ..KiDecrementQuantum
        stw     r.7,  PbMaximumDpcQueueDepth(r.9)
        b       ..KiDecrementQuantum

nodpc:
        lwz     r.5,  [toc]KiMaximumDpcQueueDepth(r.toc)
        lwz     r.6,  PbAdjustDpcThreshold(r.9)
        lwz     r.5,  0(r.5)
        subic.  r.6,  r.6, 1
        stw     r.6,  PbAdjustDpcThreshold(r.9)
        bne     ..KiDecrementQuantum
        cmpw    cr.6, r.5, r.7
        stw     r.0,  PbAdjustDpcThreshold(r.9)
        beq     cr.6, ..KiDecrementQuantum
        addi    r.7,  r.7, 1
        stw     r.7,  PbMaximumDpcQueueDepth(r.9)

        ALTERNATE_ENTRY(KiDecrementQuantum)

        lbz     r.5,  ThQuantum(r.4)
        extsb   r.5,  r.5
        subic.  r.5,  r.5, CLOCK_QUANTUM_DECREMENT
        stb     r.5,  ThQuantum(r.4)
        bgtlr+

        lwz     r.5,  PbIdleThread(r.9)
        cmpw    r.5,  r.4
        beqlr-

        stw     r.sp, PbQuantumEnd(r.9)         // set XP PRCB quantum end flag

        SOFTWARE_INTERRUPT(DISPATCH_LEVEL, r.8)

        LEAF_EXIT(KeUpdateRunTime)

//++
//
// VOID
// KeProfileInterrupt (
//    IN PKTRAP_FRAME TrapFrame
//    )
//
// VOID
// KeProfileInterruptWithSource (
//    IN PKTRAP_FRAME TrapFrame,
//    IN KPROFILE_SOURCE ProfileSource
//    )
//
//--

        .struct 0
        .space  StackFrameHeaderLength
piLR:   .space  4
        .align  3
piFrameLength:

        SPECIAL_ENTRY(KeProfileInterrupt)

        li      r.4, 0                          // ProfileTime

        ALTERNATE_ENTRY(KeProfileInterruptWithSource)

        mflr    r.0
        stwu    r.sp, -piFrameLength(r.sp)
        stw     r.0,  piLR(r.sp)

        PROLOGUE_END(KeProfileInterrupt)

#if !defined(NT_UP)
        lwz     r.11, [toc]KiProfileLock(r.toc)
        ACQUIRE_SPIN_LOCK(r.11, r.3, r.10, profile_lock, profile_lock_spin)
#endif

        lwz     r.5,  KiPcr+PcCurrentThread(r.0)
        lwz     r.5,  ThApcState + AsProcess(r.5)
        addi    r.5,  r.5, PrProfileListHead
        bl      ..KiProcessProfileList
        lwz     r.5,  [toc]KiProfileListHead(r.toc)
        bl      ..KiProcessProfileList

        lwz     r.0,  piLR(r.sp)

#if !defined(NT_UP)
        lwz     r.11, [toc]KiProfileLock(r.toc)
        li      r.10, 0
        RELEASE_SPIN_LOCK(r.11, r.10)
#endif

        mtlr    r.0
        addi    r.sp, r.sp, piFrameLength
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.11, r.10, profile_lock, profile_lock_spin)
#endif

        DUMMY_EXIT(KeProfileInterrupt)

//++
//
// VOID
// KiProcessProfileList (
//    IN PKTRAP_FRAME TrapFrame,
//    IN KPROFILE_SOURCE Source,
//    IN PLIST_ENTRY ListHead
//    )
//
//--

        LEAF_ENTRY(KiProcessProfileList)

        lwz     r.6,  LsFlink(r.5)
        cmplw   r.5,  r.6
        beqlr
        lwz     r.12, KiPcr+PcPrcb(r.0)
        lwz     r.7,  TrIar(r.3)
        lwz     r.12, PbSetMember(r.12)

l.10:   lhz     r.0,  PfSource - PfProfileListEntry(r.6)
        lwz     r.8,  PfRangeBase - PfProfileListEntry(r.6)
        cmplw   cr.6, r.0, r.4
        lwz     r.9,  PfRangeLimit - PfProfileListEntry(r.6)
        lwz     r.11, PfAffinity - PfProfileListEntry(r.6)
        bne     cr.6, l.20
        cmplw   cr.7, r.7, r.8
        cmplw   cr.1, r.7, r.9
        and.    r.11, r.11, r.12
        blt     cr.7, l.20
        bge     cr.1, l.20                  // RangeLimit is exclusive
        beq     cr.0, l.20
        sub     r.8,  r.7, r.8
        lwz     r.9,  PfBucketShift - PfProfileListEntry(r.6)
        lwz     r.10, PfBuffer - PfProfileListEntry(r.6)
        srw     r.8,  r.8, r.9
        rlwinm  r.8,  r.8, 0, 0xfffffffc
        lwzx    r.9,  r.8, r.10                 // keep interrupted IAR for next profile
        addi    r.9,  r.9, 1
        stwx    r.9,  r.8, r.10
l.20:   lwz     r.6,  LsFlink(r.6)
        cmplw   r.5,  r.6
        bne     l.10

        LEAF_EXIT(KiProcessProfileList)
