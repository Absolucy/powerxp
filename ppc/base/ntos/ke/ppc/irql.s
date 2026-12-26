//++
//
// Module Name:
//
//    irql.s
//
// Abstract:
//
//    This module implements the PowerPC kernel-side IRQL manipulation
//    routines for Windows XP (NT 5.1). Hardware IRQL levels above
//    DISPATCH_LEVEL are managed in the HAL.
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

        .extern __imp_KeRaiseIrql
        .extern __imp_KeLowerIrql

//++
//
// KIRQL
// KeRaiseIrqlToDpcLevel (
//    VOID
//    )
//
// Routine Description:
//
//    This function raises the current IRQL to DISPATCH_LEVEL and returns
//    the previous IRQL value.
//
// Arguments:
//
//    None.
//
// Return Value:
//
//    The previous IRQL is returned as the function value.
//
//--

        LEAF_ENTRY(KeRaiseIrqlToDpcLevel)

        li      r.4, DISPATCH_LEVEL             // set new IRQL value
        lbz     r.3, KiPcr+PcCurrentIrql(r.0)   // get current IRQL
        stb     r.4, KiPcr+PcCurrentIrql(r.0)   // set new IRQL

        LEAF_EXIT(KeRaiseIrqlToDpcLevel)

//++
//
// KIRQL
// KfRaiseIrql (
//    IN KIRQL NewIrql
//    )
//
// Routine Description:
//
//    This function raises the current IRQL to the specified value and
//    returns the previous IRQL value.
//
// Arguments:
//
//    NewIrql (r.3) - Supplies the new IRQL value.
//
// Return Value:
//
//    The previous IRQL is returned as the function value.
//
//--

        LEAF_ENTRY(KfRaiseIrql)

        cmplwi  r.3, DISPATCH_LEVEL             // software-only IRQL?
        bgt-    ..KxRaiseIrqlHal                // if gt, delegate to HAL
        lbz     r.4, KiPcr+PcCurrentIrql(r.0)   // get current IRQL
        stb     r.3, KiPcr+PcCurrentIrql(r.0)   // set new IRQL
        mr      r.3, r.4                        // return previous IRQL

        LEAF_EXIT(KfRaiseIrql)

//++
//
// KIRQL
// KeRaiseIrqlToSynchLevel (
//    VOID
//    )
//
// Routine Description:
//
//    This function raises the current IRQL to SYNCH_LEVEL and returns
//    the previous IRQL value. On MP systems SYNCH_LEVEL is above
//    DISPATCH_LEVEL and requires HAL interrupt mask updates.
//
// Arguments:
//
//    None.
//
// Return Value:
//
//    The previous IRQL is returned as the function value.
//
//--

        LEAF_ENTRY(KeRaiseIrqlToSynchLevel)

#if defined(NT_UP)

        li      r.4, SYNCH_LEVEL                // set new IRQL value (DISPATCH_LEVEL)
        lbz     r.3, KiPcr+PcCurrentIrql(r.0)   // get current IRQL
        stb     r.4, KiPcr+PcCurrentIrql(r.0)   // set new IRQL
        blr

#else

        li      r.3, SYNCH_LEVEL                // MP SYNCH_LEVEL > DISPATCH_LEVEL
        b       ..KxRaiseIrqlHal                // raise through HAL

#endif

        DUMMY_EXIT(KeRaiseIrqlToSynchLevel)

//++
//
// KIRQL
// KxRaiseIrqlHal (
//    IN KIRQL NewIrql
//    )
//
// Routine Description:
//
//    Helper that calls HAL KeRaiseIrql(NewIrql, &OldIrql) and returns
//    OldIrql in r.3 while preserving the kernel TOC.
//
//--

        .struct 0
        .space  StackFrameHeaderLength
kriLR:  .space  4
kriToc: .space  4
kriOld: .space  4
        .align  3
kriFrameLength:

        SPECIAL_ENTRY(KxRaiseIrqlHal)

        mflr    r.0                             // get return address
        stwu    r.sp, -kriFrameLength(r.sp)     // allocate stack frame
        stw     r.0, kriLR(r.sp)                // save return address
        stw     r.toc, kriToc(r.sp)             // save kernel TOC

        PROLOGUE_END(KxRaiseIrqlHal)

        lwz     r.6, [toc]__imp_KeRaiseIrql(r.toc) // &&fd(KeRaiseIrql)
        addi    r.4, r.sp, kriOld               // &OldIrql
        lwz     r.6, 0(r.6)                     // &fd(KeRaiseIrql)
        lwz     r.5, 0(r.6)                     // &KeRaiseIrql
        lwz     r.toc, 4(r.6)                   // HAL TOC
        mtctr   r.5
        bctrl

        lwz     r.toc, kriToc(r.sp)             // restore kernel TOC
        lwz     r.0, kriLR(r.sp)                // restore return address
        lbz     r.3, kriOld(r.sp)               // return OldIrql
        mtlr    r.0
        addi    r.sp, r.sp, kriFrameLength

        SPECIAL_EXIT(KxRaiseIrqlHal)

//++
//
// VOID
// KxLowerIrqlHal (
//    IN KIRQL NewIrql
//    )
//
// Routine Description:
//
//    Helper that calls HAL KeLowerIrql(NewIrql) while preserving the
//    kernel TOC. Used by MP spinlock/dispatcher release paths when
//    lowering from an IRQL above DISPATCH_LEVEL.
//
//--

        .struct 0
        .space  StackFrameHeaderLength
kliLR:  .space  4
kliToc: .space  4
        .align  3
kliFrameLength:

        SPECIAL_ENTRY(KxLowerIrqlHal)

        mflr    r.0                             // get return address
        stwu    r.sp, -kliFrameLength(r.sp)     // allocate stack frame
        stw     r.0, kliLR(r.sp)                // save return address
        stw     r.toc, kliToc(r.sp)             // save kernel TOC

        PROLOGUE_END(KxLowerIrqlHal)

        lwz     r.6, [toc]__imp_KeLowerIrql(r.toc) // &&fd(KeLowerIrql)
        lwz     r.6, 0(r.6)                     // &fd(KeLowerIrql)
        lwz     r.5, 0(r.6)                     // &KeLowerIrql
        lwz     r.toc, 4(r.6)                   // HAL TOC
        mtctr   r.5
        bctrl

        lwz     r.toc, kliToc(r.sp)             // restore kernel TOC
        lwz     r.0, kliLR(r.sp)                // restore return address
        mtlr    r.0
        addi    r.sp, r.sp, kliFrameLength

        SPECIAL_EXIT(KxLowerIrqlHal)
