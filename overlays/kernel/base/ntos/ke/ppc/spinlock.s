//++
//
// Module Name:
//
//    spinlock.s
//
// Abstract:
//
//    This module implements the PowerPC kernel routines for acquiring,
//    releasing, and testing spin locks for Windows XP (NT 5.1).
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

        .extern ..KxReleaseSpinLock
        .extern ..KxLowerIrqlHal
        .extern __imp_KeRaiseIrql

//++
//
// VOID
// KeInitializeSpinLock (
//    IN PKSPIN_LOCK SpinLock
//    )
//
//--

        LEAF_ENTRY(KeInitializeSpinLock)

        li      r.0, 0
        stw     r.0, 0(r.3)

        LEAF_EXIT(KeInitializeSpinLock)

//++
//
// VOID
// KeAcquireSpinLock (
//    IN PKSPIN_LOCK SpinLock,
//    OUT PKIRQL OldIrql
//    )
//
//--

        LEAF_ENTRY_S(KeAcquireSpinLock, _TEXT$01)

#if !defined(NT_UP)

        DISABLE_INTERRUPTS(r.5, r.6)

        lwz     r.12, KiPcr+PcCurrentThread(r.0)

        ACQUIRE_SPIN_LOCK(r.3, r.12, r.11, kas.10, kas.15)

#endif

        li      r.0, DISPATCH_LEVEL             // new IRQL = DISPATCH_LEVEL
        lbz     r.10, KiPcr+PcCurrentIrql(r.0)  // get current IRQL
        stb     r.0, KiPcr+PcCurrentIrql(r.0)   // set new IRQL

#if !defined(NT_UP)
        ENABLE_INTERRUPTS(r.5)
#endif

        stb     r.10, 0(r.4)                    // return old IRQL
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.3, r.11, kas.10, kas.15, kas.17, r.5, r.6)
#endif

        DUMMY_EXIT(KeAcquireSpinLock)

//++
//
// KIRQL
// KeAcquireSpinLockRaiseToDpc (
//    IN PKSPIN_LOCK SpinLock
//    )
//
//--

        LEAF_ENTRY_S(KeAcquireSpinLockRaiseToDpc, _TEXT$01)

#if defined(NT_UP)
        ALTERNATE_ENTRY(KeAcquireSpinLockRaiseToSynch)
#endif

#if !defined(NT_UP)

        DISABLE_INTERRUPTS(r.5, r.6)

        lwz     r.12, KiPcr+PcCurrentThread(r.0)

        ACQUIRE_SPIN_LOCK(r.3, r.12, r.11, kasrtd.10, kasrtd.15)

#endif

        li      r.0, DISPATCH_LEVEL             // new IRQL = DISPATCH_LEVEL
        lbz     r.10, KiPcr+PcCurrentIrql(r.0)  // get current IRQL
        stb     r.0, KiPcr+PcCurrentIrql(r.0)   // set new IRQL

#if !defined(NT_UP)
        ENABLE_INTERRUPTS(r.5)
#endif

        ori     r.3, r.10, 0                    // return old IRQL
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK_ENABLED(r.3, r.11, kasrtd.10, kasrtd.15, kasrtd.20, r.5, r.6)
#endif

        DUMMY_EXIT(KeAcquireSpinLockRaiseToDpc)

//++
//
// KIRQL
// KeAcquireSpinLockRaiseToSynch (
//    IN PKSPIN_LOCK SpinLock
//    )
//
// Routine Description:
//
//    On MP systems, SYNCH_LEVEL (IPI_LEVEL - 1) is above DISPATCH_LEVEL,
//    so this routine raises IRQL through the HAL before acquiring the lock.
//
//--

#if !defined(NT_UP)

        .struct 0
        .space  StackFrameHeaderLength
kasrsLR:  .space 4
kasrsR31: .space 4
kasrsToc: .space 4
kasrsOld: .space 4
        .align  3
kasrsFrameLength:

        SPECIAL_ENTRY_S(KeAcquireSpinLockRaiseToSynch, _TEXT$01)

        mflr    r.0
        stwu    r.sp, -kasrsFrameLength(r.sp)
        stw     r.31, kasrsR31(r.sp)
        stw     r.0, kasrsLR(r.sp)
        stw     r.toc, kasrsToc(r.sp)

        PROLOGUE_END(KeAcquireSpinLockRaiseToSynch)

        ori     r.31, r.3, 0                    // save SpinLock pointer
        lwz     r.6, [toc]__imp_KeRaiseIrql(r.toc)
        li      r.3, SYNCH_LEVEL
        addi    r.4, r.sp, kasrsOld
        lwz     r.6, 0(r.6)
        lwz     r.5, 0(r.6)
        lwz     r.toc, 4(r.6)
        mtctr   r.5
        bctrl                                   // HalRaiseIrql(SYNCH_LEVEL, &OldIrql)

        lwz     r.toc, kasrsToc(r.sp)           // restore kernel TOC
        lwz     r.12, KiPcr+PcCurrentThread(r.0)

        ACQUIRE_SPIN_LOCK(r.31, r.12, r.11, kasrs.10, kasrs.15)

        lbz     r.3, kasrsOld(r.sp)             // return OldIrql
        lwz     r.0, kasrsLR(r.sp)
        lwz     r.31, kasrsR31(r.sp)
        mtlr    r.0
        addi    r.sp, r.sp, kasrsFrameLength
        blr

        SPIN_ON_SPIN_LOCK(r.31, r.11, kasrs.10, kasrs.15)

        DUMMY_EXIT(KeAcquireSpinLockRaiseToSynch)

#endif

//++
//
// VOID
// KeReleaseSpinLock (
//    IN PKSPIN_LOCK SpinLock,
//    IN KIRQL OldIrql
//    )
//
// Routine Description:
//
//    Releases an executive spin lock and lowers IRQL to OldIrql.
//    On MP systems, if CurrentIrql is above DISPATCH_LEVEL (e.g. acquired
//    at SYNCH_LEVEL), IRQL is lowered via the HAL so the hardware interrupt
//    mask is updated.
//
//--

        LEAF_ENTRY_S(KeReleaseSpinLock, _TEXT$01)

#if !defined(NT_UP)
        li      r.0, 0
        lbz     r.6, KiPcr+PcCurrentIrql(r.0)   // read current IRQL
        RELEASE_SPIN_LOCK(r.3, r.0)
        cmplwi  r.6, DISPATCH_LEVEL             // acquired above DISPATCH_LEVEL?
        bgt-    krs_hal_lower
#endif

        cmpwi   r.4, DISPATCH_LEVEL             // check if new IRQL < DISPATCH
        bgelr                                   // if target IRQL >= DISPATCH, return

        DISABLE_INTERRUPTS(r.7, r.10)
        lhz     r.10, KiPcr+PcSoftwareInterrupt(r.0) // s/w interrupt pending?
        stb     r.4, KiPcr+PcCurrentIrql(r.0)   // set target IRQL
        cmpw    cr.6, r.10, r.4
        srwi.   r.5, r.10, 8                    // isolate DPC pending
        cmpwi   cr.7, r.4, APC_LEVEL            // compare IRQL to APC_LEVEL

        addi    r.4, r.5, APC_LEVEL             // calculate new IRQL

        ble     cr.6, Enable                    // jif no valid interrupt

        b       ..KxReleaseSpinLock

Enable:
        ENABLE_INTERRUPTS(r.7)
        blr

#if !defined(NT_UP)
krs_hal_lower:
        cmpw    r.6, r.4                        // already at target IRQL?
        beqlr
        mr      r.3, r.4                        // NewIrql in r.3
        b       ..KxLowerIrqlHal
#endif

        DUMMY_EXIT(KeReleaseSpinLock)

//++
//
// BOOLEAN
// KeTryToAcquireSpinLock (
//    IN PKSPIN_LOCK SpinLock,
//    OUT PKIRQL OldIrql
//    )
//
//--

        LEAF_ENTRY_S(KeTryToAcquireSpinLock, _TEXT$01)

#if !defined(NT_UP)

        DISABLE_INTERRUPTS(r.9, r.8)

        lwz     r.12, KiPcr+PcCurrentThread(r.0)

        TRY_TO_ACQUIRE_SPIN_LOCK(r.3, r.12, r.11, ktas.10, ktas.20)

#endif

        lbz     r.10, KiPcr+PcCurrentIrql(r.0)  // get current IRQL
        li      r.0, DISPATCH_LEVEL             // new IRQL = DISPATCH_LEVEL
        li      r.3, TRUE                       // set return value (success)
        stb     r.10, 0(r.4)                    // return old IRQL
        stb     r.0, KiPcr+PcCurrentIrql(r.0)   // set new IRQL

#if !defined(NT_UP)

        ENABLE_INTERRUPTS(r.9)

        blr

ktas.20:
        ENABLE_INTERRUPTS(r.9)

        li      r.3, FALSE                      // set return value (failure)

#endif

        LEAF_EXIT(KeTryToAcquireSpinLock)

//++
//
// VOID
// KiAcquireSpinLock (
//    IN PKSPIN_LOCK SpinLock
//    )
//
//--

        LEAF_ENTRY_S(KiAcquireSpinLock, _TEXT$01)

        ALTERNATE_ENTRY(KeAcquireSpinLockAtDpcLevel)

#if !defined(NT_UP)
        lwz     r.12, KiPcr+PcCurrentThread(r.0)

        ACQUIRE_SPIN_LOCK(r.3, r.12, r.11, kas.20, kas.30)
#endif

        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.3, r.11, kas.20, kas.30)
#endif

        DUMMY_EXIT(KiAcquireSpinLock)

//++
//
// VOID
// KiReleaseSpinLock (
//    IN PKSPIN_LOCK SpinLock
//    )
//
//--

        LEAF_ENTRY_S(KiReleaseSpinLock, _TEXT$01)

        ALTERNATE_ENTRY(KeReleaseSpinLockFromDpcLevel)

#if !defined(NT_UP)
        li      r.0, 0
        RELEASE_SPIN_LOCK(r.3, r.0)
#endif

        LEAF_EXIT(KiReleaseSpinLock)

//++
//
// BOOLEAN
// KiTryToAcquireSpinLock (
//    IN PKSPIN_LOCK SpinLock
//    )
//
//--

        LEAF_ENTRY_S(KiTryToAcquireSpinLock, _TEXT$01)

        ALTERNATE_ENTRY(KeTryToAcquireSpinLockAtDpcLevel)

#if defined(NT_UP)

        li      r.3, TRUE

#else

        lwz     r.12, KiPcr+PcCurrentThread(r.0)

        TRY_TO_ACQUIRE_SPIN_LOCK(r.3, r.12, r.11, kitas.10, kitas.20)
        li      r.3, TRUE

        blr

kitas.20:
        li      r.3, FALSE
#endif

        LEAF_EXIT(KiTryToAcquireSpinLock)

//++
//
// BOOLEAN
// KeTestSpinLock (
//    IN PKSPIN_LOCK SpinLock
//    )
//
// Routine Description:
//
//    Tests whether the specified spin lock appears free without attempting
//    to acquire it.
//
//--

        LEAF_ENTRY_S(KeTestSpinLock, _TEXT$01)

#if defined(NT_UP)

        li      r.3, TRUE

#else

        lwz     r.4, 0(r.3)
        li      r.3, TRUE
        cmpwi   r.4, 0
        beqlr+
        li      r.3, FALSE

#endif

        LEAF_EXIT(KeTestSpinLock)
