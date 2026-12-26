//++
//
// Module Name:
//
//    intsup.s
//
// Abstract:
//
//    This module implements the PowerPC machine dependent code for
//    interrupt handling and synchronization.
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

        .extern __imp_KeLowerIrql
        .extern __imp_KeRaiseIrql

//++
//
// BOOLEAN
// KeSynchronizeExecution (
//    IN PKINTERRUPT Interrupt,
//    IN PKSYNCHRONIZE_ROUTINE SynchronizeRoutine,
//    IN PVOID SynchronizeContext
//    )
//
//--

                .struct 0
                .space  StackFrameHeaderLength
kseLR:          .space  4
kseR31:         .space  4
kseR4:          .space  4
kseR5:          .space  4
kseIrql:        .space  4
kseToc:         .space  4
                .align  3
kseFrameLength:

        SPECIAL_ENTRY_S(KeSynchronizeExecution, _TEXT$00)

        mflr    r.0
        stwu    r.sp, -kseFrameLength(r.sp)
        stw     r.31, kseR31(r.sp)
        stw     r.0,  kseLR(r.sp)

        PROLOGUE_END(KeSynchronizeExecution)

        stw     r.4, kseR4(r.sp)
        lwz     r.6, [toc]__imp_KeRaiseIrql(r.toc)
        stw     r.5, kseR5(r.sp)
        lwz     r.6, 0(r.6)
        stw     r.toc, kseToc(r.sp)
        lwz     r.5, 0(r.6)

#if !defined(NT_UP)
        lwz     r.31, InActualLock(r.3)
#endif

        lwz     r.toc, 4(r.6)
        lbz     r.3, InSynchronizeIrql(r.3)
        mtctr   r.5
        addi    r.4, r.sp, kseIrql
        bctrl

        lwz     r.4, kseR4(r.sp)

#if !defined(NT_UP)
        ACQUIRE_SPIN_LOCK(r.31, r.31, r.5, kse_lock, kse_lock_spin)
#endif

        lwz     r.5, 0(r.4)
        lwz     r.toc, 4(r.4)
        mtctr   r.5
        lwz     r.3, kseR5(r.sp)
        bctrl

        lwz     r.toc, kseToc(r.sp)
#if !defined(NT_UP)
        li      r.5, 0
#endif
        lwz     r.6, [toc]__imp_KeLowerIrql(r.toc)
#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.31, r.5)
#endif
        lwz     r.6, 0(r.6)
        ori     r.31, r.3, 0
        lwz     r.5, 0(r.6)

        lbz     r.3, kseIrql(r.sp)
        mtctr   r.5
        lwz     r.toc, 4(r.6)
        bctrl
        lwz     r.toc, kseToc(r.sp)

        ori     r.3, r.31, 0

        lwz     r.0,  kseLR(r.sp)
        lwz     r.31, kseR31(r.sp)
        mtlr    r.0
        addi    r.sp, r.sp, kseFrameLength
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.31, r.5, kse_lock, kse_lock_spin)
#endif

        DUMMY_EXIT(KeSynchronizeExecution)

//++
//
// VOID
// KiChainedDispatch (
//    IN PKINTERRUPT Interrupt,
//    IN PVOID ServiceContext,
//    IN PVOID TrapFrame
//    )
//
//--

                .struct 0
                .space  StackFrameHeaderLength
kcdLR:          .space  4
#if !defined(NT_UP)
kcdR24:         .space  4
#endif
kcdR25:         .space  4
kcdR26:         .space  4
kcdR27:         .space  4
kcdR28:         .space  4
kcdR29:         .space  4
kcdR30:         .space  4
kcdR31:         .space  4
kcdIrql:        .space  4
kcdToc:         .space  4
                .align  3
kcdFrameLength:

        SPECIAL_ENTRY(KiChainedDispatch)

        mflr    r.0
        stwu    r.sp, -kcdFrameLength(r.sp)
#if !defined(NT_UP)
        stw     r.24, kcdR24(r.sp)
#endif
        stw     r.25, kcdR25(r.sp)
        stw     r.26, kcdR26(r.sp)
        stw     r.27, kcdR27(r.sp)
        stw     r.28, kcdR28(r.sp)
        stw     r.29, kcdR29(r.sp)
        stw     r.30, kcdR30(r.sp)
        stw     r.31, kcdR31(r.sp)
        stw     r.0,  kcdLR(r.sp)

        PROLOGUE_END(KiChainedDispatch)

        ori     r.25, r.5, 0
        stw     r.toc, kcdToc(r.sp)

        addi    r.31, r.3, InInterruptListEntry
        ori     r.30, r.31, 0
        li      r.29, 0
        lbz     r.28, InMode(r.3)
        lbz     r.27, InIrql(r.3)

kcd10:
        lbz     r.8, InFloatingSave(r.3)
        cmpwi   r.29, 0
        cmpwi   cr.7, r.8, 0
        bne     kcd20
        beq     cr.7, kcd20

        li      r.29, 1
        SAVE_VOLATILE_FLOAT_STATE(r.25)

kcd20:
        lbz     r.26, InSynchronizeIrql(r.3)
        cmpw    r.27, r.26
        beq     kcd25

        lwz     r.6, [toc]__imp_KeRaiseIrql(r.toc)
        ori     r.3, r.26, 0
        lwz     r.6, 0(r.6)
        addi    r.4, r.sp, kcdIrql
        lwz     r.5, 0(r.6)
        lwz     r.toc, 4(r.6)
        mtctr   r.5
        bctrl

        subi    r.3, r.30, InInterruptListEntry

kcd25:
        lwz     r.5, InServiceRoutine(r.3)

#if !defined(NT_UP)
        lwz     r.24, InActualLock(r.3)
        ACQUIRE_SPIN_LOCK(r.24, r.24, r.7, kcd_lock, kcd_lock_spin)
#endif

        lwz     r.6, 0(r.5)
        lwz     r.toc, 4(r.5)
        mtctr   r.6
        lwz     r.4, InServiceContext(r.3)
        ori     r.5, r.25, 0
        bctrl

        lwz     r.toc, kcdToc(r.sp)
#if !defined(NT_UP)
        li      r.4, 0
#endif
        cmpw    r.27, r.26
#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.24, r.4)
#endif
        ori     r.26, r.3, 0
        beq     kcd35

        lwz     r.6, [toc]__imp_KeLowerIrql(r.toc)
        ori     r.3, r.27, 0
        lwz     r.6, 0(r.6)
        lwz     r.5, 0(r.6)
        lwz     r.toc, 4(r.6)
        mtctr   r.5
        bctrl
        lwz     r.toc, kcdToc(r.sp)

kcd35:
        lwz     r.30, LsFlink(r.30)
        cmpwi   r.26, 0
        cmpwi   cr.7, r.28, 0
        cmpw    cr.6, r.30, r.31
        beq     kcd40
        beq     cr.7, kcd50
kcd40:
        subi    r.3, r.30, InInterruptListEntry
        bne     cr.6, kcd10
kcd50:
        cmpwi   r.29, 0
        beq     kcd60

        RESTORE_VOLATILE_FLOAT_STATE(r.25)

kcd60:
        lwz     r.0,  kcdLR(r.sp)
        lwz     r.31, kcdR31(r.sp)
        lwz     r.30, kcdR30(r.sp)
        lwz     r.29, kcdR29(r.sp)
        lwz     r.28, kcdR28(r.sp)
        lwz     r.27, kcdR27(r.sp)
        lwz     r.26, kcdR26(r.sp)
        lwz     r.25, kcdR25(r.sp)
#if !defined(NT_UP)
        lwz     r.24, kcdR24(r.sp)
#endif
        mtlr    r.0
        addi    r.sp, r.sp, kcdFrameLength
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.24, r.7, kcd_lock, kcd_lock_spin)
#endif

        DUMMY_EXIT(KiChainedDispatch)

//++
//
// VOID
// KiFloatingDispatch (
//    IN PKINTERRUPT Interrupt,
//    IN PVOID ServiceContext,
//    IN PVOID TrapFrame
//    )
//
//--

                .struct 0
                .space  StackFrameHeaderLength
kfdLR:          .space  4
#if !defined(NT_UP)
kfdR29:         .space  4
#endif
kfdR30:         .space  4
kfdR31:         .space  4
kfdIrql:        .space  4
kfdToc:         .space  4
                .align  3
kfdFrameLength:

        SPECIAL_ENTRY(KiFloatingDispatch)

        mflr    r.0
        stwu    r.sp, -kfdFrameLength(r.sp)
#if !defined(NT_UP)
        stw     r.29, kfdR29(r.sp)
#endif
        stw     r.30, kfdR30(r.sp)
        stw     r.31, kfdR31(r.sp)
        stw     r.0,  kfdLR(r.sp)

        PROLOGUE_END(KiFloatingDispatch)

        ori     r.30, r.5, 0
        stw     r.toc, kfdToc(r.sp)

        SAVE_VOLATILE_FLOAT_STATE(r.5)

        ori     r.31, r.3, 0
        lbz     r.4, InIrql(r.3)
        lbz     r.8, InSynchronizeIrql(r.3)
        cmpw    r.8, r.4
        beq     kfd10

        lwz     r.6, [toc]__imp_KeRaiseIrql(r.toc)
        ori     r.3, r.8, 0
        lwz     r.6, 0(r.6)
        addi    r.4, r.sp, kfdIrql
        lwz     r.8, 0(r.6)
        lwz     r.toc, 4(r.6)
        mtctr   r.8
        bctrl

        ori     r.3, r.31, 0

kfd10:
        lwz     r.8, InServiceRoutine(r.31)

#if !defined(NT_UP)
        lwz     r.29, InActualLock(r.31)
        ACQUIRE_SPIN_LOCK(r.29, r.29, r.7, kfd_lock, kfd_lock_spin)
#endif

        lwz     r.6, 0(r.8)
        lwz     r.toc, 4(r.8)
        mtctr   r.6
        lwz     r.4, InServiceContext(r.31)
        bctrl

        lwz     r.toc, kfdToc(r.sp)
#if !defined(NT_UP)
        li      r.6, 0
#endif
        lbz     r.3, InIrql(r.31)
        lbz     r.4, InSynchronizeIrql(r.31)
#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.29, r.6)
#endif
        cmpw    r.3, r.4
        beq     kfd30

        lwz     r.6, [toc]__imp_KeLowerIrql(r.toc)
        lwz     r.6, 0(r.6)
        lwz     r.5, 0(r.6)
        lwz     r.toc, 4(r.6)
        mtctr   r.5
        bctrl

kfd30:
        RESTORE_VOLATILE_FLOAT_STATE(r.30)

        lwz     r.0,  kfdLR(r.sp)
#if !defined(NT_UP)
        lwz     r.29, kfdR29(r.sp)
#endif
        lwz     r.30, kfdR30(r.sp)
        lwz     r.31, kfdR31(r.sp)
        mtlr    r.0
        addi    r.sp, r.sp, kfdFrameLength
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.29, r.7, kfd_lock, kfd_lock_spin)
#endif

        DUMMY_EXIT(KiFloatingDispatch)

//++
//
// VOID
// KiInterruptDispatchRaise (
//    IN PKINTERRUPT Interrupt,
//    IN PVOID ServiceContext,
//    IN PVOID TrapFrame
//    )
//
//--

                .struct 0
                .space  StackFrameHeaderLength
kidrLR:         .space  4
kidrR31:        .space  4
kidrIrql:       .space  4
kidrToc:        .space  4
                .align  3
kidrFrameLength:

        SPECIAL_ENTRY(KiInterruptDispatchRaise)

        mflr    r.0
        stwu    r.sp, -kidrFrameLength(r.sp)
        stw     r.31, kidrR31(r.sp)
        lwz     r.6, [toc]__imp_KeRaiseIrql(r.toc)
        stw     r.0,  kidrLR(r.sp)

        PROLOGUE_END(KiInterruptDispatchRaise)

        lwz     r.6, 0(r.6)
        stw     r.toc, kidrToc(r.sp)

        lwz     r.8, 0(r.6)
        ori     r.31, r.3, 0
        lwz     r.toc, 4(r.6)
        lbz     r.3, InSynchronizeIrql(r.3)
        mtctr   r.8
        addi    r.4, r.sp, kidrIrql
        bctrl

        lwz     r.8, InServiceRoutine(r.31)
        ori     r.3, r.31, 0
        lwz     r.4, InServiceContext(r.31)

        lwz     r.6, 0(r.8)

#if !defined(NT_UP)
        lwz     r.31, InActualLock(r.31)
        ACQUIRE_SPIN_LOCK(r.31, r.31, r.7, kidr_lock, kidr_lock_spin)
#endif

        mtctr   r.6
        lwz     r.toc, 4(r.8)
        bctrl

        lwz     r.toc, kidrToc(r.sp)
#if !defined(NT_UP)
        li      r.4, 0
#endif
        lwz     r.6, [toc]__imp_KeLowerIrql(r.toc)
#if !defined(NT_UP)
        RELEASE_SPIN_LOCK(r.31, r.4)
#endif
        lwz     r.6, 0(r.6)
        lwz     r.8, 0(r.6)
        lwz     r.toc, 4(r.6)
        mtctr   r.8
        lbz     r.3, kidrIrql(r.sp)
        bctrl

        lwz     r.0,  kidrLR(r.sp)
        lwz     r.31, kidrR31(r.sp)
        mtlr    r.0
        addi    r.sp, r.sp, kidrFrameLength
        blr

#if !defined(NT_UP)
        SPIN_ON_SPIN_LOCK(r.31, r.7, kidr_lock, kidr_lock_spin)
#endif

        DUMMY_EXIT(KiInterruptDispatchRaise)

//++
//
// VOID
// KiInterruptDispatchSame (
//    IN PKINTERRUPT Interrupt,
//    IN PVOID ServiceContext,
//    IN PVOID TrapFrame
//    )
//
//--

                .struct 0
                .space  StackFrameHeaderLength
kidsLR:         .space  4
kidsR31:        .space  4
                .align  3
kidsFrameLength:

#if defined(NT_UP)

        LEAF_ENTRY(KiInterruptDispatchSame)

        lwz     r.8, InServiceRoutine(r.3)
        lwz     r.6, 0(r.8)
        lwz     r.toc, 4(r.8)
        mtctr   r.6
        lwz     r.4, InServiceContext(r.3)
        bctr

        DUMMY_EXIT(KiInterruptDispatchSame)

#else

        SPECIAL_ENTRY(KiInterruptDispatchSame)

        mflr    r.0
        stwu    r.sp, -kidsFrameLength(r.sp)
        stw     r.31, kidsR31(r.sp)
        stw     r.0,  kidsLR(r.sp)

        PROLOGUE_END(KiInterruptDispatchSame)

        lwz     r.8, InServiceRoutine(r.3)

        lwz     r.31, InActualLock(r.3)
        lwz     r.6, 0(r.8)
        ACQUIRE_SPIN_LOCK(r.31, r.31, r.7, kids_lock, kids_lock_spin)

        lwz     r.toc, 4(r.8)
        mtctr   r.6
        lwz     r.4, InServiceContext(r.3)
        bctrl

        li      r.4, 0
        lwz     r.0,  kidsLR(r.sp)
        RELEASE_SPIN_LOCK(r.31, r.4)
        lwz     r.31, kidsR31(r.sp)
        mtlr    r.0
        addi    r.sp, r.sp, kidsFrameLength
        blr

        SPIN_ON_SPIN_LOCK(r.31, r.7, kids_lock, kids_lock_spin)

        DUMMY_EXIT(KiInterruptDispatchSame)

#endif

//++
//
// VOID
// KiUnexpectedInterrupt (
//    IN PKINTERRUPT Interrupt,
//    IN PVOID ServiceContext,
//    IN PVOID TrapFrame
//    )
//
//--

        LEAF_ENTRY(KiUnexpectedInterrupt)

        LEAF_EXIT(KiUnexpectedInterrupt)
