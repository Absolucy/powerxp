//++
//
// Module Name:
//
//    ctxswap.s
//
// Abstract:
//
//    This module implements the PowerPC machine dependent code necessary to
//    field dispatch and software interrupts, unlock the dispatcher database,
//    run the idle loop, and perform kernel-initiated context and process
//    switches for Windows XP (NT 5.1).
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

#define rPrcb           r.29
#define OTH             r.30
#define NTH             r.31

        .extern ..KdPollBreakIn
        .extern ..KeFlushCurrentTb
        .extern ..KiDeliverApc
        .extern ..KiQuantumEnd
        .extern ..KiReadyThread
        .extern ..KxRaiseIrqlHal
        .extern ..KxLowerIrqlHal

        .extern KdDebuggerEnabled
        .extern KeTickCount
        .extern __imp_HalProcessorIdle
        .extern __imp_KeLowerIrql
#if DBG
        .extern ..DbgBreakPoint
        .extern ..DbgBreakPointWithStatus
#endif
#if !defined(NT_UP)
        .extern KiBarrierWait
        .extern KiContextSwapLock
        .extern KiDispatcherLock
#endif
        .globl  KiScheduleCount
        .globl  KiMasterPid
        .globl  KiMasterSequence
        .data
KiScheduleCount:
        .long   0
KiMasterPid:
        .long   0
KiMasterSequence:
        .long   1

//
// ThreadSwitchFrame
//
// Layout of the beginning of the stack frame established by callers of
// SwapContext. Callers save r.14 and r.26-r.31; SwapContext saves/restores
// r.15-r.25, f.14-f.31, CR, and SwSwapReturn.
//
// WARNING: KiInitializeContextThread() knows this layout.
//

        .struct 0
        .space  StackFrameHeaderLength
swFrame:.space  SwapFrameLength
swFrameLength:

        .struct 0
        .space  swFrameLength
kscLR:  .space  4
        .align  3
kscFrameLength:

//++
//
// VOID
// KiDispatchSoftwareInterrupt (VOID)
//
//--

        .text
        .align  5

        LEAF_ENTRY_S(KiDispatchSoftwareInterrupt, _TEXT$00)

        li      r.3, 1                          // enable interrupts when returning to IRQL 0
        DISABLE_INTERRUPTS(r.7, r.4)

        ALTERNATE_ENTRY(KiDispatchSoftwareIntDisabled)
        stw     r.3, -8(r.sp)                   // flag for dispatch routines

        lhz     r.9, KiPcr+PcSoftwareInterrupt(r.0)
        lbz     r.3, KiPcr+PcCurrentIrql(r.0)
        srwi.   r.4, r.9, 8                     // isolate DPC pending
        cmpw    cr.6, r.9, r.3                  // any valid s/w interrupt?
        cmpwi   cr.7, r.3, APC_LEVEL            // compare IRQL to APC_LEVEL

        addi    r.4, r.4, APC_LEVEL             // target IRQL for pending interrupt

        ble     cr.6, ExitEnabled               // return if no valid interrupt

..DispatchSoftwareInterrupt:

        stb     r.4, KiPcr+PcCurrentIrql(r.0)   // set IRQL
        ENABLE_INTERRUPTS(r.7)

        beq     cr.0, ..KiDispatchApc           // jif not DPC interrupt
        beq     cr.7, ..KiDispatchDpcOnly       // jif DPC and old IRQL == APC_LEVEL
        b       ..KiDispatchDpc                 // DPC int, old IRQL < APC_LEVEL

ExitEnabled:
        ENABLE_INTERRUPTS(r.7)
        blr

        DUMMY_EXIT(KiDispatchSoftwareInterrupt)

//++
//
// VOID
// KiUnlockDispatcherDatabase (
//    IN KIRQL OldIrql
//    )
//
// Routine Description:
//
//    Entered at SYNCH_LEVEL with the dispatcher database locked. Unlocks the
//    dispatcher database and either returns at OldIrql or switches to the
//    selected NextThread if OldIrql < DISPATCH_LEVEL.
//
//    On MP systems SYNCH_LEVEL (28) > DISPATCH_LEVEL (2), so lowering from
//    SYNCH_LEVEL always delegates to HAL KeLowerIrql via KxLowerIrqlHal.
//
//--

        LEAF_ENTRY_S(KiUnlockDispatcherDatabase, _TEXT$00)

        cmpwi   cr.1, r.3, APC_LEVEL            // check if OldIrql < DISPATCH_LEVEL
        lwz     r.7, KiPcr+PcPrcb(r.0)          // get address of PRCB
        lhz     r.9, KiPcr+PcSoftwareInterrupt(r.0)
        lwz     r.8, PbNextThread(r.7)          // get next thread address
        cmpw    cr.7, r.9, r.3
        cmpwi   r.8, 0                          // next thread selected?
        bne     uddSwitch                       // jif new thread selected

#if !defined(NT_UP)

        lwz     r.5, [toc]KiDispatcherLock(r.toc)
        li      r.6, 0
        RELEASE_SPIN_LOCK(r.5, r.6)
        cmplwi  r.3, SYNCH_LEVEL                // staying at SYNCH_LEVEL?
        beqlr
        b       ..KxLowerIrqlHal                // lower IRQL via HAL (also dispatches DPC/APC)

#else

        bgtlr   cr.1                            // return if OldIrql >= DISPATCH_LEVEL
        bgt     cr.7, uddIntPending             // jif pending software interrupt
        stb     r.3, KiPcr+PcCurrentIrql(r.0)   // set new IRQL
        blr

#endif

uddCantSwitch:

#if !defined(NT_UP)
        lwz     r.5, [toc]KiDispatcherLock(r.toc)
        li      r.6, 0
        RELEASE_SPIN_LOCK(r.5, r.6)
#endif

        lwz     r.6, PbDpcRoutineActive(r.7)
        li      r.9, 1
        cmplwi  r.6, 0
        bne     uddCantSwitchLower              // skip request if DPC active

        lwz     r.5, [toc]KiScheduleCount(r.toc)
        stb     r.9, KiPcr+PcDispatchInterrupt(r.0)
        lwz     r.6, 0(r.5)
        addi    r.6, r.6, 1
        stw     r.6, 0(r.5)

uddCantSwitchLower:
#if !defined(NT_UP)
        cmplwi  r.3, SYNCH_LEVEL                // staying at SYNCH_LEVEL?
        beqlr
        b       ..KxLowerIrqlHal                // lower from SYNCH_LEVEL to OldIrql
#else
        blr
#endif

#if defined(NT_UP)
uddIntPending:
        stw     r.9, -8(r.sp)
        beq     cr.1, ..KiDispatchDpcOnly

        srwi.   r.3, r.9, 8
        addi    r.3, r.3, APC_LEVEL
        stb     r.3, KiPcr+PcCurrentIrql(r.0)
        bne     ..KiDispatchDpc

        lbz     r.4, KiPcr+PcDispatchInterrupt(r.0)
        cmpwi   r.4, 0
        beq     ..KiDispatchApc

        li      r.3, DISPATCH_LEVEL
        stb     r.3, KiPcr+PcCurrentIrql(r.0)
        b       ..KiDispatchDpc
#endif

        DUMMY_EXIT(KiUnlockDispatcherDatabase)

uddSwitch:
        bgt     cr.1, uddCantSwitch             // jif OldIrql >= DISPATCH_LEVEL

        SPECIAL_ENTRY_S(KxUnlockDispatcherDatabase, _TEXT$00)

        mflr    r.0
        stwu    r.sp, -kscFrameLength(r.sp)
        stw     r.29, swFrame + ExGpr29(r.sp)
        stw     r.30, swFrame + ExGpr30(r.sp)
        ori     rPrcb, r.7, 0                   // PRCB address
        stw     r.31, swFrame + ExGpr31(r.sp)
        lwz     OTH, KiPcr+PcCurrentThread(r.0) // old (current) thread
        stw     r.27, swFrame + ExGpr27(r.sp)
        ori     NTH, r.8, 0                     // new thread
        stw     r.14, swFrame + ExGpr14(r.sp)
        li      r.11, 0
        stw     r.28, swFrame + ExGpr28(r.sp)
        stw     r.26, swFrame + ExGpr26(r.sp)
        stw     r.0,  kscLR(r.sp)

        PROLOGUE_END(KxUnlockDispatcherDatabase)

        stw     r.11, PbNextThread(rPrcb)       // clear next thread
        stb     r.3, ThWaitIrql(OTH)            // save previous IRQL
        li      r.10, 1
        stb     r.10, ThIdleSwapBlock(OTH)      // block stack swap until off stack

        ori     r.3, OTH, 0
        stw     NTH, PbCurrentThread(rPrcb)     // set new thread current

#if !defined(NT_UP)
        lwz     r.27, [toc]KiContextSwapLock(r.2)
        lwz     r.28, [toc]KiDispatcherLock(r.2)
#endif

        bl      ..KiReadyThread                 // re-ready old thread
        bl      ..SwapContext                   // swap context (returns ApcPending in r.3)

        //
        // Returned on resumed thread's stack at SYNCH_LEVEL with dispatcher
        // lock released. NTH (r.31) is the resumed current thread.
        //

        lbz     r.26, ThWaitIrql(NTH)           // original wait IRQL
        cmpwi   r.3, 0                          // kernel APC pending?
        beq+    kudd_lower
        cmpwi   r.26, 0                         // WaitIrql == PASSIVE_LEVEL?
        bne     kudd_lower

        li      r.4, 0
        stb     r.4, KiPcr+PcApcInterrupt(r.0)  // clear pending APC software flag
        li      r.3, APC_LEVEL
        bl      ..KxLowerIrqlHal                // lower to APC_LEVEL
        li      r.3, 0                          // KernelMode
        li      r.4, 0                          // ExceptionFrame = NULL
        li      r.5, 0                          // TrapFrame = NULL
        bl      ..KiDeliverApc
        li      r.26, 0                         // final target IRQL = 0

kudd_lower:
        ori     r.3, r.26, 0
        bl      ..KxLowerIrqlHal                // lower from SYNCH_LEVEL to WaitIrql

        lwz     r.0,  kscLR(r.sp)
        lwz     r.26, swFrame + ExGpr26(r.sp)
        lwz     r.27, swFrame + ExGpr27(r.sp)
        lwz     r.28, swFrame + ExGpr28(r.sp)
        lwz     r.29, swFrame + ExGpr29(r.sp)
        lwz     r.30, swFrame + ExGpr30(r.sp)
        mtlr    r.0
        lwz     r.31, swFrame + ExGpr31(r.sp)
        lwz     r.14, swFrame + ExGpr14(r.sp)
        addi    r.sp, r.sp, kscFrameLength

        SPECIAL_EXIT(KxUnlockDispatcherDatabase)

//++
//
// BOOLEAN
// FASTCALL
// KiSwapContext (
//    IN PKTHREAD Thread
//    )
//
// Routine Description:
//
//    XP context switch wrapper called by portable KiSwapThread (thredsup.c)
//    with the dispatcher database locked at SYNCH_LEVEL. Saves caller-side
//    non-volatile registers, updates Prcb->CurrentThread, calls SwapContext,
//    and returns TRUE iff a kernel APC is pending and the resumed thread's
//    WaitIrql == 0. Does not lower IRQL (caller does).
//
// Arguments:
//
//    Thread (r.3) - Supplies the address of the new thread to run.
//
// Return Value:
//
//    TRUE (1) if a kernel APC should be delivered immediately; FALSE (0) otherwise.
//
//--

        .align  5

        SPECIAL_ENTRY_S(KiSwapContext, _TEXT$00)

        mflr    r.0
        stwu    r.sp, -kscFrameLength(r.sp)
        stw     r.29, swFrame + ExGpr29(r.sp)
        stw     r.30, swFrame + ExGpr30(r.sp)
        stw     r.31, swFrame + ExGpr31(r.sp)
        lwz     OTH, KiPcr+PcCurrentThread(r.0)
        lwz     rPrcb, KiPcr+PcPrcb(r.0)
        stw     r.27, swFrame + ExGpr27(r.sp)
        stw     r.28, swFrame + ExGpr28(r.sp)
        stw     r.26, swFrame + ExGpr26(r.sp)
        stw     r.14, swFrame + ExGpr14(r.sp)
        stw     r.0,  kscLR(r.sp)

        PROLOGUE_END(KiSwapContext)

        ori     NTH, r.3, 0                     // new thread
        stw     NTH, PbCurrentThread(rPrcb)     // set new thread current

#if !defined(NT_UP)
        lwz     r.27, [toc]KiContextSwapLock(r.2)
        lwz     r.28, [toc]KiDispatcherLock(r.2)
#endif

        bl      ..SwapContext                   // returns KernelApcPending in r.3

        //
        // On return NTH (r.31) is the resumed current thread.
        // Force return value to FALSE if WaitIrql != 0 (APC cannot run yet).
        //

        cmpwi   r.3, 0
        beq+    ksc_ret
        lbz     r.4, ThWaitIrql(NTH)
        cmpwi   r.4, 0
        bne     ksc_no_apc
        li      r.4, 0
        stb     r.4, KiPcr+PcApcInterrupt(r.0)  // thredsup.c will call KiDeliverApc
        b       ksc_ret

ksc_no_apc:
        li      r.3, 0

ksc_ret:
        lwz     r.0,  kscLR(r.sp)
        lwz     r.26, swFrame + ExGpr26(r.sp)
        lwz     r.27, swFrame + ExGpr27(r.sp)
        lwz     r.28, swFrame + ExGpr28(r.sp)
        lwz     r.29, swFrame + ExGpr29(r.sp)
        lwz     r.30, swFrame + ExGpr30(r.sp)
        mtlr    r.0
        lwz     r.31, swFrame + ExGpr31(r.sp)
        lwz     r.14, swFrame + ExGpr14(r.sp)
        addi    r.sp, r.sp, kscFrameLength

        SPECIAL_EXIT(KiSwapContext)

//++
//
// VOID
// KxReleaseSpinLock (VOID)
//
//--

        .struct 0
        .space  StackFrameHeaderLength
sp31:   .space  4
        .align  3
spLength:

        SPECIAL_ENTRY_S(KxReleaseSpinLock, _TEXT$01)

        stw     r.31, sp31-spLength(r.sp)
        mflr    r.31
        stwu    r.sp, -spLength(r.sp)

        PROLOGUE_END(KxReleaseSpinLock)

        li      r.3, 1
        stw     r.3, -8(r.sp)
        bl      ..DispatchSoftwareInterrupt

        mtlr    r.31
        lwz     r.31, sp31(r.sp)
        addi    r.sp, r.sp, spLength

        SPECIAL_EXIT(KxReleaseSpinLock)

//++
//
// VOID
// KiDispatchDpcOnly (VOID)
//
//--

        .set    kdsiFrameLength, STK_MIN_FRAME + 8

        NESTED_ENTRY_S(KiDispatchDpcOnly, kdsiFrameLength, 0, 0, _TEXT$00)
        PROLOGUE_END(KiDispatchDpcOnly)

kddo10: bl      ..KiDispatchInterrupt

        li      r.3, APC_LEVEL

        DISABLE_INTERRUPTS(r.8, r.4)

        lbz     r.4, KiPcr+PcDispatchInterrupt(r.0)
        lwz     r.5, KiPcr+PcPrcb(r.0)
        cmpwi   r.4, 0
        lwz     r.6, PbInterruptCount(r.5)
        addi    r.4, r.4, APC_LEVEL
        addi    r.6, r.6, 1
        stw     r.6, PbInterruptCount(r.5)
        lwz     r.6, STK_MIN_FRAME(r.sp)
        stb     r.4, KiPcr+PcCurrentIrql(r.0)
        beq+    kddo20

        ENABLE_INTERRUPTS(r.8)
        b       kddo10

kddo20: cmpwi   r.6, 0
        beq     kddo25
        ENABLE_INTERRUPTS(r.8)

kddo25:
        NESTED_EXIT(KiDispatchDpcOnly, kdsiFrameLength, 0, 0)

//++
//
// VOID
// KiDispatchDpc (VOID)
//
//--

        NESTED_ENTRY_S(KiDispatchDpc, kdsiFrameLength, 0, 0, _TEXT$00)
        PROLOGUE_END(KiDispatchDpc)

kdd10:  bl      ..KiDispatchInterrupt

        DISABLE_INTERRUPTS(r.8, r.4)

        lwz     r.5, KiPcr+PcPrcb(r.0)
        lhz     r.4, KiPcr+PcSoftwareInterrupt(r.0)
        lwz     r.6, PbInterruptCount(r.5)
        cmpwi   r.4, APC_LEVEL
        addi    r.6, r.6, 1
        stw     r.6, PbInterruptCount(r.5)
        bgt-    kdd20
        lwz     r.6, STK_MIN_FRAME(r.sp)
        stb     r.4, KiPcr+PcCurrentIrql(r.0)
        blt     kdd30

        ENABLE_INTERRUPTS(r.8)
        b       kda10

kdd20:  ENABLE_INTERRUPTS(r.8)
        b       kdd10

kdd30:  cmpwi   r.6, 0
        beq-    kdd35
        ENABLE_INTERRUPTS(r.8)

kdd35:
        NESTED_EXIT(KiDispatchDpc, kdsiFrameLength, 0, 0)

//++
//
// VOID
// KiDispatchApc (VOID)
//
//--

        NESTED_ENTRY_S(KiDispatchApc, kdsiFrameLength, 0, 0, _TEXT$00)
        PROLOGUE_END(KiDispatchApc)

kda10:
        lwz     r.6, KiPcr+PcPrcb(r.0)
        li      r.3, 0
        lwz     r.7, PbApcBypassCount(r.6)
        li      r.4, 0
        li      r.5, 0
        addi    r.7, r.7, 1
        stb     r.3, KiPcr+PcApcInterrupt(r.0)
        stw     r.7, PbApcBypassCount(r.6)
        bl      ..KiDeliverApc

        li      r.3, 0

#if !defined(NT_UP)
        DISABLE_INTERRUPTS(r.8, r.4)
#else
        stb     r.3, KiPcr+PcCurrentIrql(r.0)
        sync
#endif

        lwz     r.5, KiPcr+PcPrcb(r.0)
        lbz     r.4, KiPcr+PcApcInterrupt(r.0)
        lwz     r.6, PbInterruptCount(r.5)
        cmpwi   r.4, 0
        addi    r.6, r.6, 1
        stw     r.6, PbInterruptCount(r.5)
        stb     r.4, KiPcr+PcCurrentIrql(r.0)

#if !defined(NT_UP)
        ENABLE_INTERRUPTS(r.8)
#endif

        bne-    kda10

        NESTED_EXIT(KiDispatchApc, kdsiFrameLength, 0, 0)

//++
//
// SwapContext
//
// Routine Description:
//
//    Core context switch routine. Entered at SYNCH_LEVEL with the dispatcher
//    database lock held (on MP).
//
// Arguments:
//
//    r.sp   - Pointer to { StackFrameHeader, SwapFrame }
//    r.31   - NTH (New thread)
//    r.30   - OTH (Old thread)
//    r.29   - rPrcb
//    r.28   - &KiDispatcherLock (MP)
//    r.27   - &KiContextSwapLock (MP)
//
// Return Value:
//
//    r.3    - New thread's KernelApcPending flag (0 or 1)
//    r.31   - NTH (current resumed thread)
//    r.29   - rPrcb
//
//--

        SPECIAL_ENTRY_S(SwapContext, _TEXT$00)

        mfcr    r.3                             // save CR

#if !defined(NT_UP)
        b       LkCtxSw

        SPIN_ON_SPIN_LOCK(r.27, r.4, LkCtxSw, LkCtxSwSpin)

        ACQUIRE_SPIN_LOCK(r.27, r.31, r.4, LkCtxSw, LkCtxSwSpin)
#endif

        li      r.8, Running                    // set new thread state = Running
        stb     r.8, ThState(NTH)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.28, r.4)            // release KiDispatcherLock
#endif

        mflr    r.0

        stw     r.15, swFrame + ExGpr15(r.sp)
        stw     r.16, swFrame + ExGpr16(r.sp)
        stw     r.17, swFrame + ExGpr17(r.sp)
        stw     r.18, swFrame + ExGpr18(r.sp)
        stw     r.19, swFrame + ExGpr19(r.sp)
        stw     r.20, swFrame + ExGpr20(r.sp)
        stw     r.21, swFrame + ExGpr21(r.sp)
        stw     r.22, swFrame + ExGpr22(r.sp)
        stw     r.23, swFrame + ExGpr23(r.sp)
        stw     r.24, swFrame + ExGpr24(r.sp)
        stw     r.25, swFrame + ExGpr25(r.sp)

        stfd    f.14, swFrame + ExFpr14(r.sp)
        stfd    f.15, swFrame + ExFpr15(r.sp)
        stfd    f.16, swFrame + ExFpr16(r.sp)
        stfd    f.17, swFrame + ExFpr17(r.sp)
        stfd    f.18, swFrame + ExFpr18(r.sp)
        stfd    f.19, swFrame + ExFpr19(r.sp)
        stfd    f.20, swFrame + ExFpr20(r.sp)
        stfd    f.21, swFrame + ExFpr21(r.sp)
        stfd    f.22, swFrame + ExFpr22(r.sp)
        stfd    f.23, swFrame + ExFpr23(r.sp)
        stfd    f.24, swFrame + ExFpr24(r.sp)
        stfd    f.25, swFrame + ExFpr25(r.sp)
        stfd    f.26, swFrame + ExFpr26(r.sp)
        stfd    f.27, swFrame + ExFpr27(r.sp)
        stfd    f.28, swFrame + ExFpr28(r.sp)
        stfd    f.29, swFrame + ExFpr29(r.sp)
        stfd    f.30, swFrame + ExFpr30(r.sp)
        stfd    f.31, swFrame + ExFpr31(r.sp)

        stw     r.3, swFrame + SwConditionRegister(r.sp)
        stw     r.0, swFrame + SwSwapReturn(r.sp)

        PROLOGUE_END(SwapContext)

..SwapFromIdle:

#if DBG
        cmpw    NTH, OTH
        bne     th_ok
        twi     31, 0, 0x16
th_ok:
#endif

        stw     NTH, KiPcr+PcCurrentThread(r.0)

#define NPROC   r.3
#define OPROC   r.4

        lwz     NPROC, ThApcState + AsProcess(NTH)
        lwz     OPROC, ThApcState + AsProcess(OTH)

        DISABLE_INTERRUPTS(r.15, r.6)

        lbz     r.5, ThNpxState(OTH)            // outgoing thread has AltiVec state?
        cmpwi   r.5, 0
        beq+    ksc_no_save_vmx
        lwz     r.6, ThKernelAltivecSave(OTH)   // active kernel save frame?
        cmpwi   r.6, 0
        beq+    ksc_save_user_vmx
        lwz     r.7, AvsFlags(r.6)
        rlwinm  r.7, r.7, 0, ~KALTIVEC_SAVE_SWAP_VEC
        andis.  r.8, r.15, 0x0200               // voluntary wait with MSR[VEC]=1?
        beq     ksc_save_kflags
        ori     r.7, r.7, KALTIVEC_SAVE_SWAP_VEC
        rlwinm  r.15, r.15, 0, 7, 5             // clear MSR[VEC] before switching
ksc_save_kflags:
        stw     r.7, AvsFlags(r.6)
        lwz     r.5, AvsState(r.6)
        b       ksc_do_save_vmx
ksc_save_user_vmx:
        lwz     r.5, ThAltivecState(OTH)
ksc_do_save_vmx:
        bl      ..KiSaveAltivecRegsR5
ksc_no_save_vmx:

        lwz     r.13, ThTeb(NTH)
        lwz     r.24, ThStackLimit(NTH)
        lwz     r.23, ThInitialStack(NTH)
        lwz     r.22, ThKernelStack(NTH)
        cmpw    cr.0, NPROC, OPROC

        stw     r.sp, ThKernelStack(OTH)
        stw     r.13, KiPcr+PcTeb(r.0)

        stw     r.24, KiPcr+PcStackLimit(r.0)
        stw     r.23, KiPcr+PcInitialStack(r.0)
        .globl  KepSwappingContext
KepSwappingContext:
        ori     r.sp, r.22, 0                   // switch kernel stacks

        // Old thread's kernel stack is now saved and no longer active.
        li      r.16, 0
        stb     r.16, ThIdleSwapBlock(OTH)

#if !defined(NT_UP)

        eieio
        bne     cr.0, ksc10
        stw     r.16, 0(r.27)                   // release KiContextSwapLock
        b       ksc20

ksc10:

#else

        beq     cr.0, ksc20

#endif

        lwz     r.10, [toc]KiMasterSequence(r.toc)
        lwz     r.9,  PrProcessSequence(NPROC)
        lwz     r.11, 0(r.10)
        lwz     r.7,  PrProcessPid(NPROC)
        cmpw    r.11, r.9
        bne     ksc15

#if !defined(NT_UP)
        stw     r.16, 0(r.27)                   // release KiContextSwapLock
#endif

        lwz     r.5,  PrDirectoryTableBase(r.3)
        lwz     r.10, PrSessionPid(r.3)         // XP session space VSID base
        ori     r.10, r.10, 11                  // SR11 VSID = SessionPid | 11

        mtsr    0, r.7
        addi    r.7, r.7, 1
        mtsr    1, r.7
        addi    r.7, r.7, 1
        mtsr    2, r.7
        addi    r.7, r.7, 1
        mtsr    3, r.7
        addi    r.7, r.7, 1
        mtsr    4, r.7
        addi    r.7, r.7, 1
        mtsr    5, r.7
        addi    r.7, r.7, 1
        mtsr    6, r.7
        addi    r.7, r.7, 1
        mtsr    7, r.7
        mtsr    11, r.10                        // SR11 = session space (0xB0000000..0xBFFFFFFF)
        addi    r.7, r.7, 12-7
        mtsr    12, r.7
        isync
        stw     r.5, KiPcr+PcPgDirRa(r.0)

        b       ksc20

ksc15:
        bl      SwapProcessSlow

ksc20:
        lbz     r.3,  ThApcState + AsKernelApcPending(NTH)
        lbz     r.16, ThDebugActive(NTH)
        stb     r.3,  KiPcr+PcApcInterrupt(r.0)
        stb     r.16, KiPcr+PcDebugActive(r.0)

        lwz     r.5,  PbContextSwitches(rPrcb)
        lwz     r.7,  ThContextSwitches(NTH)
        addi    r.5,  r.5, 1
        stw     r.5,  PbContextSwitches(rPrcb)
        addi    r.7,  r.7, 1
        stw     r.7,  ThContextSwitches(NTH)

        lbz     r.5, ThNpxState(NTH)            // incoming thread has AltiVec state?
        cmpwi   r.5, 0
        beq+    ksc_no_restore_vmx
        lwz     r.6, ThKernelAltivecSave(NTH)   // active kernel save frame?
        cmpwi   r.6, 0
        beq+    ksc_restore_user_vmx
        lwz     r.7, AvsFlags(r.6)
        andi.   r.8, r.7, KALTIVEC_SAVE_SWAP_VEC
        beq     ksc_restore_kstate
        oris    r.15, r.15, 0x0200              // restore MSR[VEC]=1 for voluntary wait
ksc_restore_kstate:
        lwz     r.5, AvsState(r.6)
        b       ksc_do_restore_vmx
ksc_restore_user_vmx:
        lwz     r.5, ThAltivecState(NTH)
ksc_do_restore_vmx:
        bl      ..KiRestoreAltivecRegsR5
ksc_no_restore_vmx:

        ENABLE_INTERRUPTS(r.15)
        isync

        lwz     r.0,  swFrame + SwSwapReturn(r.sp)
        lwz     r.5,  swFrame + SwConditionRegister(r.sp)

        lwz     r.15, swFrame + ExGpr15(r.sp)
        lwz     r.16, swFrame + ExGpr16(r.sp)
        lwz     r.17, swFrame + ExGpr17(r.sp)
        lwz     r.18, swFrame + ExGpr18(r.sp)
        lwz     r.19, swFrame + ExGpr19(r.sp)
        lwz     r.20, swFrame + ExGpr20(r.sp)
        lwz     r.21, swFrame + ExGpr21(r.sp)
        lwz     r.22, swFrame + ExGpr22(r.sp)
        lwz     r.23, swFrame + ExGpr23(r.sp)
        lwz     r.24, swFrame + ExGpr24(r.sp)
        lwz     r.25, swFrame + ExGpr25(r.sp)

        lfd     f.14, swFrame + ExFpr14(r.sp)
        lfd     f.15, swFrame + ExFpr15(r.sp)
        lfd     f.16, swFrame + ExFpr16(r.sp)
        lfd     f.17, swFrame + ExFpr17(r.sp)
        lfd     f.18, swFrame + ExFpr18(r.sp)
        lfd     f.19, swFrame + ExFpr19(r.sp)
        lfd     f.20, swFrame + ExFpr20(r.sp)
        lfd     f.21, swFrame + ExFpr21(r.sp)
        lfd     f.22, swFrame + ExFpr22(r.sp)
        lfd     f.23, swFrame + ExFpr23(r.sp)
        lfd     f.24, swFrame + ExFpr24(r.sp)
        lfd     f.25, swFrame + ExFpr25(r.sp)
        lfd     f.26, swFrame + ExFpr26(r.sp)
        lfd     f.27, swFrame + ExFpr27(r.sp)
        mtlr    r.0
        mtcrf   0xff, r.5
        lfd     f.28, swFrame + ExFpr28(r.sp)
        lfd     f.29, swFrame + ExFpr29(r.sp)
        lfd     f.30, swFrame + ExFpr30(r.sp)
        lfd     f.31, swFrame + ExFpr31(r.sp)

        SPECIAL_EXIT(SwapContext)

#undef  NTH
#undef  OTH
#undef  NPROC
#undef  OPROC

//++
//
// BOOLEAN
// KiSwapProcess (
//    IN PKPROCESS NewProcess,
//    IN PKPROCESS OldProcess
//    )
//
// Routine Description:
//
//    Swaps address space from OldProcess to NewProcess, loading SR0-SR7,
//    SR11 (XP session space), SR12, and PCR->PgDirRa.
//
//--

        LEAF_ENTRY_S(KiSwapProcess, _TEXT$00)

#if !defined(NT_UP)
        lwz     r.6, [toc]KiContextSwapLock(r.2)
        ACQUIRE_SPIN_LOCK(r.6, r.3, r.5, LkCtxSw2, LkCtxSw2Spin)
#endif

        lwz     r.10, [toc]KiMasterSequence(r.toc)
        lwz     r.9,  PrProcessSequence(r.3)
        lwz     r.11, 0(r.10)
        lwz     r.7,  PrProcessPid(r.3)
        cmpw    r.11, r.9
        bne     SwapProcessSlow

spup:   lwz     r.5,  PrDirectoryTableBase(r.3)
        lwz     r.9,  PrSessionPid(r.3)         // XP session space VSID base
        ori     r.9,  r.9, 11                   // SR11 VSID = SessionPid | 11

        DISABLE_INTERRUPTS(r.8, r.0)

#if !defined(NT_UP)
        sync
        li      r.10, 0
        stw     r.10, 0(r.6)                    // release KiContextSwapLock
#endif

        stw     r.5, KiPcr+PcPgDirRa(r.0)
        mtsr    0, r.7
        addi    r.7, r.7, 1
        mtsr    1, r.7
        addi    r.7, r.7, 1
        mtsr    2, r.7
        addi    r.7, r.7, 1
        mtsr    3, r.7
        addi    r.7, r.7, 1
        mtsr    4, r.7
        addi    r.7, r.7, 1
        mtsr    5, r.7
        addi    r.7, r.7, 1
        mtsr    6, r.7
        addi    r.7, r.7, 1
        mtsr    7, r.7
        mtsr    11, r.9                         // SR11 = session space
        addi    r.7, r.7, 12-7
        mtsr    12, r.7
        isync

        ENABLE_INTERRUPTS(r.8)

        li      r.3, TRUE                       // return TRUE

        ALTERNATE_EXIT(KiSwapProcess)

SwapProcessSlow:
        lwz     r.8, [toc]KiMasterPid(r.toc)
        lwz     r.7, 0(r.8)
        addi    r.7, r.7, 16
        rlwinm. r.7, r.7, 0, 0x007ffff0
        beq     ..KxSwapProcess

        stw     r.11, PrProcessSequence(r.3)

spnp:
#if !defined(NT_UP)
        lwz     r.6, [toc]KiContextSwapLock(r.2)
#endif
        stw     r.7, 0(r.8)
        stw     r.7, PrProcessPid(r.3)
        b       spup

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.6, r.5, LkCtxSw2, LkCtxSw2Spin)
#endif

        DUMMY_EXIT(KiSwapProcess)

//++
//
// VOID
// KxSwapProcess (
//    IN PKPROCESS NewProcess
//    )
//
//--

        .struct 0
        .space  StackFrameHeaderLength
spLR:   .space  4
spR3:   .space  4
        .align  3
spFrameLength:

        SPECIAL_ENTRY_S(KxSwapProcess, _TEXT$00)

        mflr    r.0
        stwu    r.sp, -spFrameLength(r.sp)
        stw     r.3, spR3(r.sp)
        stw     r.0, spLR(r.sp)

        PROLOGUE_END(KxSwapProcess)

        addic.  r.11, r.11, 1
        bne+    spnsw
        li      r.11, 2

spnsw:  stw     r.11, 0(r.10)
        stw     r.11, PrProcessSequence(r.3)

        bl      ..KeFlushCurrentTb

        lwz     r.0, spLR(r.sp)
        lwz     r.3, spR3(r.sp)
        lwz     r.8, [toc]KiMasterPid(r.toc)
        addi    r.sp, r.sp, spFrameLength
        li      r.7, 16
        mtlr    r.0
        b       spnp

        DUMMY_EXIT(KxSwapProcess)

//++
//
// VOID
// KiIdleLoop (VOID)
//
//--

#define rDbg            r.15
#define rKTOC           r.16
#define rIntOff         r.17
#define rIntOn          r.18
#define rHalIdle        r.19
#define rHalToc         r.20
#define rDbgCount       r.21
#define rTickP          r.22
#define rZero           r.23
#define rDispLkSave     r.24
#define rDPCHEAD        r.25

#define rDispLk         r.28
#define rPrcb           r.29

        SPECIAL_ENTRY_S(KiIdleLoop, _TEXT$00)

        mflr    r.0
        stwu    r.sp, -kscFrameLength(r.sp)
        stw     r.0,  kscLR(r.sp)

        PROLOGUE_END(KiIdleLoop)

        ori     rKTOC, r.toc, 0
        lwz     rPrcb,  KiPcr+PcPrcb(r.0)
        lwz     rTickP, [toc]KeTickCount(r.toc)
        lwz     rDbg,   [toc]KdDebuggerEnabled(r.toc)
        lwz     rHalToc,[toc]__imp_HalProcessorIdle(r.toc)
        lwz     rHalToc, 0(rHalToc)
        lwz     rHalIdle, 0(rHalToc)
        lwz     rHalToc, 4(rHalToc)
        li      rZero, 0
        mfmsr   rIntOff
        rlwinm  rIntOff, rIntOff, 0, 0xffff7fff
        ori     rIntOn,  rIntOff,    0x00008000

#if !defined(NT_UP)
        lwz     rDispLk, [toc]KiDispatcherLock(r.toc)
        lwz     r.27,    [toc]KiContextSwapLock(r.toc)
#endif

        addi    rDPCHEAD, rPrcb, PbDpcListHead
        li      rDbgCount, 0

#if !defined(NT_UP)
        ori     rDispLkSave, rDispLk, 0
#endif

        lwz     r.4, [toc]__imp_KeLowerIrql(r.toc)
        stw     r.15, swFrame + ExGpr15(r.sp)
        stw     r.16, swFrame + ExGpr16(r.sp)
        stw     r.17, swFrame + ExGpr17(r.sp)
        lwz     r.4, 0(r.4)
        stw     r.18, swFrame + ExGpr18(r.sp)
        stw     r.19, swFrame + ExGpr19(r.sp)
        stw     r.20, swFrame + ExGpr20(r.sp)
        lwz     r.5, 0(r.4)
        stw     r.21, swFrame + ExGpr21(r.sp)
        stw     r.22, swFrame + ExGpr22(r.sp)
        stw     r.23, swFrame + ExGpr23(r.sp)
        stw     r.24, swFrame + ExGpr24(r.sp)
        stw     r.25, swFrame + ExGpr25(r.sp)

        // Lower IRQL from HIGH_LEVEL to DISPATCH_LEVEL
        mtctr   r.5
        lwz     r.toc, 4(r.4)
        lwz     r.11, KiPcr+PcCurrentThread(r.0)
        li      r.3, DISPATCH_LEVEL
        stb     r.3, ThWaitIrql(r.11)
        bctrl
        ori     r.toc, rKTOC, 0

#if !defined(NT_UP)
        lwz     r.4, [toc]KiBarrierWait(r.toc)

BarrierWait:
        lwz     r.3, 0(r.4)
        cmpwi   r.3, 0
        bne     BarrierWait

        lbz     r.3, PbNumber(rPrcb)
        cmpwi   cr.4, r.3, 0
#endif

        mfcr    r.3
        stw     r.3, swFrame + SwConditionRegister(r.sp)

        bl      FindIdleReturn
FindIdleReturn:
        mflr    r.3
        addi    r.3, r.3, KiIdleReturn - FindIdleReturn
        stw     r.3, swFrame + SwSwapReturn(r.sp)

IdleLoop:

#if DBG
#if !defined(NT_UP)
        bne     cr.4, CheckDpcList
#endif
        subic.  rDbgCount, rDbgCount, 1
        bge+    CheckDpcList
        lbz     r.3, 0(rDbg)
        li      rDbgCount, 20 * 1000
        cmpwi   r.3, 0
        beq+    CheckDpcList
        bl      ..KdPollBreakIn
        cmpwi   r.3, 0
        beq+    CheckDpcList
        li      r.3, DBG_STATUS_CONTROL_C
        bl      ..DbgBreakPointWithStatus
#endif

CheckDpcList:

        mtmsr   rIntOn
        isync
        mtmsr   rIntOff
        cror    0, 0, 0                         // 603e/ev Errata 15

        lwz     r.3, LsFlink(rDPCHEAD)
        cmpw    r.3, rDPCHEAD
        beq     CheckNextThread

        ori     r.31, rDPCHEAD, 0
        bl      ..KiProcessDpcList

        stb     rZero, KiPcr+PcDispatchInterrupt(r.0)

#if DBG
        li      rDbgCount, 0
#endif

CheckNextThread:
        lwz     r.31, PbNextThread(rPrcb)
        cmpwi   r.31, 0
        beq     Idle

        mtmsr   rIntOn
        cror    0, 0, 0                         // 603e/ev Errata 15

#if !defined(NT_UP)
        // Raise to SYNCH_LEVEL before acquiring KiDispatcherLock
        li      r.3, SYNCH_LEVEL
        bl      ..KxRaiseIrqlHal

        TRY_TO_ACQUIRE_SPIN_LOCK(rDispLk, rDispLk, r.11, LkDisp, IdleDispFailed)

        lwz     r.31, PbNextThread(rPrcb)
        cmpwi   r.31, 0
        beq     IdleNextGone
#endif

        lwz     r.30, PbCurrentThread(rPrcb)
        stw     rZero, PbNextThread(rPrcb)
        stw     r.31, PbCurrentThread(rPrcb)

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.27, r.31, r.3, LkCtxSw1, LkCtxSw1Spin)
#endif

        li      r.3, Running
        stb     r.3, ThState(r.31)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.28, rZero)
#endif

        bl      ..SwapFromIdle

KiIdleReturn:

#if !defined(NT_UP)
        ori     rDispLk, rDispLkSave, 0
        lwz     r.27, [toc]KiContextSwapLock(r.toc)
        // SwapContext returned at SYNCH_LEVEL; lower back to DISPATCH_LEVEL
        li      r.3, DISPATCH_LEVEL
        bl      ..KxLowerIrqlHal
#endif

        b       IdleLoop

#if !defined(NT_UP)
IdleNextGone:
        RELEASE_SPIN_LOCK(rDispLk, rZero)
IdleDispFailed:
        li      r.3, DISPATCH_LEVEL
        bl      ..KxLowerIrqlHal
        b       CheckDpcList
#endif

Idle:
        mtctr   rHalIdle
        ori     r.toc, rHalToc, 0
        bctrl
        isync
        ori     r.toc, rKTOC, 0

        b       IdleLoop

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.27, r.3, LkCtxSw1, LkCtxSw1Spin)
#endif

        DUMMY_EXIT(KiIdleLoop)

#undef rDPCHEAD

//++
//
// VOID
// KiProcessDpcList (VOID)
//
//--

        .struct 0
        .space  StackFrameHeaderLength
dp.lr:  .space  4
dp.toc: .space  4
#if DBG
dp.func:.space  4
dp.strt:.space  4
dp.cnt: .space  4
dp.time:.space  4
#endif
        .align  3
dp.framelen:

        .text

#if DBG
#  define       rDpStart        r.22
#  define       rDpCount        r.23
#  define       rDpTime         r.24
#endif

        SPECIAL_ENTRY_S(KiProcessDpcList, _TEXT$00)

        stwu    r.sp, -dp.framelen(r.sp)
        ori     r.9, rIntOn, 0
#if defined(NT_UP)
        li      r.0, 0
#endif

..KiProcessDpcList.alt:

        mflr    r.7
        stw     r.toc, dp.toc(r.sp)
#if DBG
        stw     rDpTime,  dp.time(r.sp)
        stw     rDpCount, dp.cnt(r.sp)
        stw     rDpStart, dp.strt(r.sp)
#endif
        stw     r.7, dp.lr(r.sp)

        PROLOGUE_END(KiProcessDpcList)

DpcCallRestart:

        stw     r.sp, PbDpcRoutineActive(rPrcb)

DpcCall:

#if !defined(NT_UP)
        addi    r.7, rPrcb, PbDpcLock
        ACQUIRE_SPIN_LOCK(r.7, r.7, r.0, spinlk2, spinlk2spin)
#endif

        lwz     r.3, LsFlink(r.31)
        lwz     r.12, LsFlink(r.3)
        cmpw    r.3, r.31
        subi    r.3, r.3, DpDpcListEntry
        beq-    UnlkDpc0

        lwz     r.11, DpDeferredRoutine(r.3)
        lwz     r.8, PbDpcQueueDepth(rPrcb)

        stw     r.12, LsFlink(r.31)
        stw     r.31, LsBlink(r.12)

        lwz     r.10, 0(r.11)

        lwz     r.4, DpDeferredContext(r.3)
        lwz     r.5, DpSystemArgument1(r.3)
        lwz     r.6, DpSystemArgument2(r.3)

        subi    r.8, r.8, 1
        stw     r.8, PbDpcQueueDepth(rPrcb)
        stw     r.0, DpLock(r.3)

#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.7, r.0)
#endif

        mtctr   r.10
        ENABLE_INTERRUPTS(r.9)
        lwz     r.toc, 4(r.11)

#if DBG
        lwz     rDpStart, KiPcr2 + Pc2TickCountLow(r.0)
        lwz     rDpCount, PbInterruptCount(rPrcb)
        lwz     rDpTime,  PbInterruptTime(rPrcb)
        stw     r.10, dp.func(r.sp)
#endif

        bctrl

        li      r.0, 0

#if DBG
        lbz     r.10, KiPcr+PcCurrentIrql(r.0)
        cmplwi  r.10, DISPATCH_LEVEL
        blt     DpcBadIrql

DpcIrqlOk:
        lwz     r.12, KiPcr2 + Pc2TickCountLow(r.0)
        sub     r.12, r.12, rDpStart
        cmpwi   r.12, 100
        bge     DpcTookTooLong
DpcTimeOk:
#endif

        DISABLE_INTERRUPTS(r.9, r.10)

        lwz     r.3, LsFlink(r.31)
        cmpw    r.3, r.31
        bne-    DpcCall

        stw     r.0, PbDpcRoutineActive(rPrcb)
        stw     r.0, PbDpcInterruptRequested(rPrcb)
        eieio

        lwz     r.3, LsFlink(r.31)
        cmpw    r.3, r.31
        bne-    DpcCallRestart

DpcDone:
        lwz     r.10, dp.lr(r.sp)
#if DBG
        lwz     rDpTime,  dp.time(r.sp)
        lwz     rDpCount, dp.cnt(r.sp)
        lwz     rDpStart, dp.strt(r.sp)
#endif
        lwz     r.toc, dp.toc(r.sp)
        mtlr    r.10
        lwz     r.sp, 0(r.sp)
        blr

UnlkDpc0:
        stw     r.0, PbDpcRoutineActive(rPrcb)
#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.7, r.0)
#endif
        b       DpcDone

#if DBG
DpcTookTooLong:
        lwz     r.toc, dp.toc(r.sp)
        lwz     r.11, PbInterruptCount(rPrcb)
        lwz     r.10, PbInterruptTime(rPrcb)
        sub     r.11, r.11, rDpCount
        sub     r.10, r.10, rDpTime
        bl      ..DbgBreakPoint
        b       DpcTimeOk

DpcBadIrql:
        lwz     r.toc, dp.toc(r.sp)
        bl      ..DbgBreakPoint
        b       DpcIrqlOk
#endif

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.7, r.11, spinlk2, spinlk2spin)
#endif

        DUMMY_EXIT(KiProcessDpcList)

//++
//
// VOID
// KiDispatchInterrupt (VOID)
//
//--

#define rDPCHEAD        r.31

        .struct 0
        .space  StackFrameHeaderLength
di.lr:  .space  4
di.28:  .space  4
di.29:  .space  4
di.30:  .space  4
di.31:  .space  4
        .align  3
di.framelen:

        SPECIAL_ENTRY_S(KiDispatchInterrupt, _TEXT$00)

        mflr    r.0
        stwu    r.sp, -di.framelen(r.sp)
        stw     r.29, di.29(r.sp)
        lwz     rPrcb, KiPcr+PcPrcb(r.0)
        stw     r.30, di.30(r.sp)
        stw     r.31, di.31(r.sp)
        stw     r.0,  di.lr(r.sp)
        stw     r.28, di.28(r.sp)

        PROLOGUE_END(KiDispatchInterrupt)

        lwz     r.3, PbDpcBypassCount(rPrcb)
        li      r.0, 0
        addi    rDPCHEAD, rPrcb, PbDpcListHead
        addi    r.3, r.3, 1
        stw     r.3, PbDpcBypassCount(rPrcb)

PollDpcList:

        DISABLE_INTERRUPTS(r.9, r.8)
        lwz     r.3, LsFlink(rDPCHEAD)
        stb     r.0, KiPcr+PcDispatchInterrupt(r.0)
        cmpw    r.3, rDPCHEAD
        beq-    di.empty

        lwz     r.6,  KiPcr+PcInterruptStack(r.0)
        lwz     r.28, KiPcr+PcInitialStack(r.0)
        lwz     r.30, KiPcr+PcStackLimit(r.0)
        subi    r.4,  r.6, KERNEL_STACK_SIZE
        stw     r.sp, KiPcr+PcOnInterruptStack(r.0)
        stw     r.sp, -dp.framelen(r.6)

        stw     r.4,  KiPcr+PcStackLimit(r.0)
        stw     r.6,  KiPcr+PcInitialStack(r.0)
        subi    r.sp, r.6, dp.framelen

        bl      ..KiProcessDpcList.alt

        stw     r.30, KiPcr+PcStackLimit(r.0)
        stw     r.28, KiPcr+PcInitialStack(r.0)
        stw     r.0,  KiPcr+PcOnInterruptStack(r.0)

di.empty:

        ENABLE_INTERRUPTS(r.9)

        // Check XP PRCB quantum end flag
        lwz     r.3, PbQuantumEnd(rPrcb)
        cmpwi   r.3, 0
        beq     di.CheckForNewThread
        stw     r.0, PbQuantumEnd(rPrcb)

        bl      ..KiQuantumEnd                  // if non-NULL, returns locked at SYNCH_LEVEL
        cmpwi   r.3, 0
        li      r.0, 0
        beq+    di.exit

#if !defined(NT_UP)
        lwz     r.28, [toc]KiDispatcherLock(r.toc)
#endif
        b       di.Switch

di.CheckForNewThread:
        lwz     r.3, PbNextThread(rPrcb)
        cmpwi   r.3, 0
        beq     di.exit

#if !defined(NT_UP)
        // Raise to SYNCH_LEVEL before trying to acquire KiDispatcherLock
        li      r.3, SYNCH_LEVEL
        bl      ..KxRaiseIrqlHal

        lwz     r.28, [toc]KiDispatcherLock(r.toc)
        TRY_TO_ACQUIRE_SPIN_LOCK(r.28, r.28, r.11, di.spinlk, di.LockFailed)

        lwz     r.31, PbNextThread(rPrcb)
        li      r.0, 0
        cmpwi   r.31, 0
        beq     di.NextGone
        b       di.SwitchHaveNext

di.NextGone:
        RELEASE_SPIN_LOCK(r.28, r.0)
di.LockFailed:
        li      r.3, DISPATCH_LEVEL
        bl      ..KxLowerIrqlHal
        li      r.0, 0
        b       PollDpcList
#endif

di.Switch:
        lwz     r.31, PbNextThread(rPrcb)
di.SwitchHaveNext:
        stw     r.0,  PbNextThread(rPrcb)

        bl      ..KiDispIntSwapContext

di.exit:
        lwz     r.0,  di.lr(r.sp)
        lwz     r.31, di.31(r.sp)
        lwz     r.30, di.30(r.sp)
        mtlr    r.0
        lwz     r.29, di.29(r.sp)
        lwz     r.28, di.28(r.sp)
        addi    r.sp, r.sp, di.framelen

        SPECIAL_EXIT(KiDispatchInterrupt)

//++
//
// VOID
// KiDispIntSwapContext (VOID)
//
// Entered at SYNCH_LEVEL with KiDispatcherLock held (MP).
// Returns at DISPATCH_LEVEL with KiDispatcherLock released.
//
//--

        .struct 0
        .space  swFrameLength
kdiscLR:.space  4
        .align  3
kdiscFrameLength:

        .align  6

        SPECIAL_ENTRY_S(KiDispIntSwapContext, _TEXT$00)

        mflr    r.0
        lwz     r.30, KiPcr+PcCurrentThread(r.0)
        stwu    r.sp, -kdiscFrameLength(r.sp)
        stw     r.14, swFrame + ExGpr14(r.sp)
        stw     r.26, swFrame + ExGpr26(r.sp)
        stw     r.27, swFrame + ExGpr27(r.sp)
        stw     r.0,  kdiscLR(r.sp)

        PROLOGUE_END(KiDispIntSwapContext)

        stw     r.31, PbCurrentThread(rPrcb)
        li      r.10, 1
        stb     r.10, ThIdleSwapBlock(r.30)     // block stack swap until off stack

        ori     r.3, r.30, 0

#if !defined(NT_UP)
        lwz     r.27, [toc]KiContextSwapLock(r.2)
#endif

        bl      ..KiReadyThread
        bl      ..SwapContext                   // returns at SYNCH_LEVEL, lock released

#if !defined(NT_UP)
        // Lower IRQL back from SYNCH_LEVEL to DISPATCH_LEVEL
        li      r.3, DISPATCH_LEVEL
        bl      ..KxLowerIrqlHal
#endif

        lwz     r.0,  kdiscLR(r.sp)
        lwz     r.26, swFrame + ExGpr26(r.sp)
        mtlr    r.0
        lwz     r.27, swFrame + ExGpr27(r.sp)
        lwz     r.14, swFrame + ExGpr14(r.sp)
        addi    r.sp, r.sp, kdiscFrameLength

        SPECIAL_EXIT(KiDispIntSwapContext)

//++
//
// VOID
// KiRequestSoftwareInterrupt (
//    IN KIRQL RequestIrql
//    )
//
//--

        LEAF_ENTRY(KiRequestSoftwareInterrupt)

        lbz     r.6, KiPcr+PcCurrentIrql(r.0)
        rlwinm  r.4, r.3, 31, 0x1
        li      r.5, 1
        cmpw    r.6, r.3
        stb     r.5, KiPcr+PcSoftwareInterrupt(r.4)
        blt     ..KiDispatchSoftwareInterrupt

        LEAF_EXIT(KiRequestSoftwareInterrupt)

//
// AltiVec register save/restore/init helpers. Kept at the end of the file so
// .machine altivec does not affect any 603/G3 code above.
//
        .machine altivec

// C-callable KiSaveAltivecRegs(PKALTIVEC_STATE State) (r.3) and SwapContext
// internal entry KiSaveAltivecRegsR5 (r.5). Must be called with interrupts
// disabled. Preserves r.3, r.4, r.15, r.27-r.31, and all CR fields.
        LEAF_ENTRY(KiSaveAltivecRegs)
        ori     r.5, r.3, 0
        ALTERNATE_ENTRY(KiSaveAltivecRegsR5)

        mfmsr   r.9
        oris    r.10, r.9, 0x0200               // enable MSR[VEC]
        mtmsr   r.10
        isync
        dssall                                  // stop active data stream prefetches
        sync
        li      r.6, 16
        li      r.7, 32
        li      r.8, 48
        stvx    0, 0, r.5
        stvx    1, r.6, r.5
        stvx    2, r.7, r.5
        stvx    3, r.8, r.5
        addi    r.5, r.5, 64
        stvx    4, 0, r.5
        stvx    5, r.6, r.5
        stvx    6, r.7, r.5
        stvx    7, r.8, r.5
        addi    r.5, r.5, 64
        stvx    8, 0, r.5
        stvx    9, r.6, r.5
        stvx    10, r.7, r.5
        stvx    11, r.8, r.5
        addi    r.5, r.5, 64
        stvx    12, 0, r.5
        stvx    13, r.6, r.5
        stvx    14, r.7, r.5
        stvx    15, r.8, r.5
        addi    r.5, r.5, 64
        stvx    16, 0, r.5
        stvx    17, r.6, r.5
        stvx    18, r.7, r.5
        stvx    19, r.8, r.5
        addi    r.5, r.5, 64
        stvx    20, 0, r.5
        stvx    21, r.6, r.5
        stvx    22, r.7, r.5
        stvx    23, r.8, r.5
        addi    r.5, r.5, 64
        stvx    24, 0, r.5
        stvx    25, r.6, r.5
        stvx    26, r.7, r.5
        stvx    27, r.8, r.5
        addi    r.5, r.5, 64
        stvx    28, 0, r.5
        stvx    29, r.6, r.5
        stvx    30, r.7, r.5
        stvx    31, r.8, r.5
        addi    r.5, r.5, 64                    // r.5 = &State->Vscr (+0x200)
        mfvscr  0
        stvx    0, 0, r.5
        mfspr   r.6, 256                        // VRSAVE
        stw     r.6, 16(r.5)                    // +0x210
        li      r.6, 0
        mtspr   256, r.6                        // clear VRSAVE for next non-VMX thread
        mtmsr   r.9                             // restore caller MSR
        isync

        LEAF_EXIT(KiSaveAltivecRegs)

// C-callable KiRestoreAltivecRegs(PKALTIVEC_STATE State) (r.3) and SwapContext
// internal entry KiRestoreAltivecRegsR5 (r.5). Must be called with interrupts
// disabled. Preserves r.3, r.4, r.15, r.27-r.31, and all CR fields.
        LEAF_ENTRY(KiRestoreAltivecRegs)
        ori     r.5, r.3, 0
        ALTERNATE_ENTRY(KiRestoreAltivecRegsR5)

        mfmsr   r.9
        oris    r.10, r.9, 0x0200               // enable MSR[VEC]
        mtmsr   r.10
        isync
        dssall                                  // cancel any active prefetch streams
        sync
        lwz     r.6, 0x210(r.5)
        mtspr   256, r.6                        // VRSAVE
        li      r.6, 0x200
        lvx     0, r.6, r.5                     // Vscr
        mtvscr  0
        li      r.6, 16
        li      r.7, 32
        li      r.8, 48
        lvx     0, 0, r.5
        lvx     1, r.6, r.5
        lvx     2, r.7, r.5
        lvx     3, r.8, r.5
        addi    r.5, r.5, 64
        lvx     4, 0, r.5
        lvx     5, r.6, r.5
        lvx     6, r.7, r.5
        lvx     7, r.8, r.5
        addi    r.5, r.5, 64
        lvx     8, 0, r.5
        lvx     9, r.6, r.5
        lvx     10, r.7, r.5
        lvx     11, r.8, r.5
        addi    r.5, r.5, 64
        lvx     12, 0, r.5
        lvx     13, r.6, r.5
        lvx     14, r.7, r.5
        lvx     15, r.8, r.5
        addi    r.5, r.5, 64
        lvx     16, 0, r.5
        lvx     17, r.6, r.5
        lvx     18, r.7, r.5
        lvx     19, r.8, r.5
        addi    r.5, r.5, 64
        lvx     20, 0, r.5
        lvx     21, r.6, r.5
        lvx     22, r.7, r.5
        lvx     23, r.8, r.5
        addi    r.5, r.5, 64
        lvx     24, 0, r.5
        lvx     25, r.6, r.5
        lvx     26, r.7, r.5
        lvx     27, r.8, r.5
        addi    r.5, r.5, 64
        lvx     28, 0, r.5
        lvx     29, r.6, r.5
        lvx     30, r.7, r.5
        lvx     31, r.8, r.5
        mtmsr   r.9                             // restore caller MSR
        isync

        LEAF_EXIT(KiRestoreAltivecRegs)

// C-callable: stops streams and initializes VSCR (NJ=1), VRSAVE=0, v0-v31=0.
// KiInitAltivecRegsUser preserves VRSAVE because mtspr VRSAVE does not trap
// 0x0F20 and a user prologue may set VRSAVE before its first vector op.
        LEAF_ENTRY(KiInitAltivecRegs)

        mfmsr   r.9
        rlwinm  r.10, r.9, 0, ~MASK_SPR(MSR_EE,1)
        oris    r.10, r.10, 0x0200              // EE=0, VEC=1
        mtmsr   r.10
        isync
        dssall
        sync
        li      r.6, 0
        mtspr   256, r.6                        // VRSAVE = 0
        b       kiar_common

        ALTERNATE_ENTRY(KiInitAltivecRegsUser)

        mfmsr   r.9
        rlwinm  r.10, r.9, 0, ~MASK_SPR(MSR_EE,1)
        oris    r.10, r.10, 0x0200              // EE=0, VEC=1
        mtmsr   r.10
        isync
        dssall
        sync

kiar_common:
        vspltisw 0, 1
        vspltisw 1, 8
        vadduwm 1, 1, 1                         // 16 in all 4 words
        vslw    0, 0, 1                         // 0x00010000 (NJ=1) in all 4 words
        mtvscr  0
        vxor    0, 0, 0
        vxor    1, 1, 1
        vxor    2, 2, 2
        vxor    3, 3, 3
        vxor    4, 4, 4
        vxor    5, 5, 5
        vxor    6, 6, 6
        vxor    7, 7, 7
        vxor    8, 8, 8
        vxor    9, 9, 9
        vxor    10, 10, 10
        vxor    11, 11, 11
        vxor    12, 12, 12
        vxor    13, 13, 13
        vxor    14, 14, 14
        vxor    15, 15, 15
        vxor    16, 16, 16
        vxor    17, 17, 17
        vxor    18, 18, 18
        vxor    19, 19, 19
        vxor    20, 20, 20
        vxor    21, 21, 21
        vxor    22, 22, 22
        vxor    23, 23, 23
        vxor    24, 24, 24
        vxor    25, 25, 25
        vxor    26, 26, 26
        vxor    27, 27, 27
        vxor    28, 28, 28
        vxor    29, 29, 29
        vxor    30, 30, 30
        vxor    31, 31, 31
        mtmsr   r.9                             // restore caller MSR
        isync

        LEAF_EXIT(KiInitAltivecRegs)

// C-callable: stops any active AltiVec prefetch streams on thread rundown.
        LEAF_ENTRY(KiStopAltivecStreams)

        mfmsr   r.9
        rlwinm  r.10, r.9, 0, ~MASK_SPR(MSR_EE,1)
        oris    r.10, r.10, 0x0200              // EE=0, VEC=1
        mtmsr   r.10
        isync
        dssall
        sync
        mtmsr   r.9
        isync

        LEAF_EXIT(KiStopAltivecStreams)
