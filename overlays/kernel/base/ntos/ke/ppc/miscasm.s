//++
//
// Module Name:
//
//    miscasm.s
//
// Abstract:
//
//    This module implements machine dependent miscellaneous kernel functions
//    for PowerPC on Windows XP (NT 5.1).
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

        .extern ..KiContinue
        .extern ..KeTestAlertThread
        .extern ..KiExceptionExit
        .extern ..KiRaiseException
        .extern ExpInterlockedPopEntrySListFault

//++
//
// KPCR *
// KiGetPcr (VOID)
//
//--

        LEAF_ENTRY(KiGetPcr)
        ALTERNATE_ENTRY(KeGetPcr)

        KIPCR(r.3)

        LEAF_EXIT(KiGetPcr)

//++
//
// VOID
// KiSetDbat (
//    IN ULONG Number,
//    IN ULONG PhysicalAddress,
//    IN ULONG VirtualAddress,
//    IN ULONG Length,
//    IN ULONG Coherence
//    )
//
//--

        LEAF_ENTRY(KiSetDbat)

        mfpvr   r.9                     // different format for 601 vs 6xx
        cmpwi   cr.5, r.3, 1
        cmpwi   cr.6, r.3, 2
        cmpwi   cr.7, r.3, 3

        rlwinm. r.10, r.9, 0, 0xfffe0000 // Check for 601

        // mask = (1 << (15 - cntlzw(Length - 1))) - 1
        addi    r.6, r.6, -1
        oris    r.6, r.6, 1             // ensure min length 128KB
        ori     r.6, r.6, 0xffff
        cntlzw  r.6, r.6
        subfic  r.6, r.6, 15
        li      r.10, 1
        slw     r.6, r.10, r.6
        addi    r.6, r.6, -1

        beq     cr.0, KiSetDbat601

        // processor is not a 601
        rlwinm  r.7, r.7, 3, 0x38       // position WIM (G = 0)
        rlwinm  r.6, r.6, 2, 0x1ffc     // restrict BAT maximum (non-601)

        // if caching is inhibited, set the Guard bit as well
        rlwimi  r.7, r.7, 30, 0x8       // copy G bit from I bit
        ori     r.6, r.6, 0x2           // Valid in supervisor state only
        ori     r.7, r.7, 2             // PP = 0x2
        or      r.5, r.5, r.6           // Virt addr | BL | Vs | Vp
        or      r.4, r.4, r.7           // Phys addr | WIMG | 0 | PP

        beq     cr.5, KiSetDbat1
        beq     cr.6, KiSetDbat2
        beq     cr.7, KiSetDbat3

KiSetDbat0:
        mtdbatl 0, r.4
        mtdbatu 0, r.5
        b       KiSetDbatExit

KiSetDbat1:
        mtdbatl 1, r.4
        mtdbatu 1, r.5
        b       KiSetDbatExit

KiSetDbat2:
        mtdbatl 2, r.4
        mtdbatu 2, r.5
        b       KiSetDbatExit

KiSetDbat3:
        mtdbatl 3, r.4
        mtdbatu 3, r.5
        b       KiSetDbatExit

KiSetDbat601:
        rlwinm  r.7, r.7, 3, 0x70       // position WIM (601 has no G bit)
        rlwinm  r.6, r.6, 0, 0x3f       // restrict BAT maximum (601 = 8MB)
        ori     r.6, r.6, 0x40          // Valid bit
        ori     r.7, r.7, 4             // Ks = 0 | Ku = 1 | PP = 0b00
        or      r.4, r.4, r.6           // Phys addr | Valid | BL
        or      r.5, r.5, r.7           // Virt addr | WIM | Ks | Ku | PP

        beq     cr.5, KiSet601Bat1
        beq     cr.6, KiSet601Bat2
        beq     cr.7, KiSet601Bat3

KiSet601Bat0:
        mtibatl 0, r.4
        mtibatu 0, r.5
        b       KiSetDbatExit

KiSet601Bat1:
        mtibatl 1, r.4
        mtibatu 1, r.5
        b       KiSetDbatExit

KiSet601Bat2:
        mtibatl 2, r.4
        mtibatu 2, r.5
        b       KiSetDbatExit

KiSet601Bat3:
        mtibatl 3, r.4
        mtibatu 3, r.5

KiSetDbatExit:
        isync
        LEAF_EXIT(KiSetDbat)

//++
//
// VOID
// KiSetDbatInvalid (
//    IN ULONG Number
//    )
//
//--

        LEAF_ENTRY(KiSetDbatInvalid)

        mfpvr   r.9                     // different format for 601 vs 6xx
        cmpwi   cr.5, r.3, 1
        cmpwi   cr.6, r.3, 2
        cmpwi   cr.7, r.3, 3

        rlwinm. r.10, r.9, 0, 0xfffe0000 // Check for 601

        li      r.0, 0                  // no valid bit

        beq     cr.0, KiInvalidateBat601

        beq     cr.5, KiInvalidateDbat1
        beq     cr.6, KiInvalidateDbat2
        beq     cr.7, KiInvalidateDbat3

KiInvalidateDbat0:
        mtdbatu 0, r.0
        b       KiSetDbatInvalidExit

KiInvalidateDbat1:
        mtdbatu 1, r.0
        b       KiSetDbatInvalidExit

KiInvalidateDbat2:
        mtdbatu 2, r.0
        b       KiSetDbatInvalidExit

KiInvalidateDbat3:
        mtdbatu 3, r.0
        b       KiSetDbatInvalidExit

KiInvalidateBat601:
        beq     cr.5, KiInvalidate601Bat1
        beq     cr.6, KiInvalidate601Bat2
        beq     cr.7, KiInvalidate601Bat3

KiInvalidate601Bat0:
        mtibatl 0, r.0
        b       KiSetDbatInvalidExit

KiInvalidate601Bat1:
        mtibatl 1, r.0
        b       KiSetDbatInvalidExit

KiInvalidate601Bat2:
        mtibatl 2, r.0
        b       KiSetDbatInvalidExit

KiInvalidate601Bat3:
        mtibatl 3, r.0

KiSetDbatInvalidExit:
        isync
        LEAF_EXIT(KiSetDbatInvalid)

//++
//
// ULONG
// KiGetPvr (VOID)
//
//--

        LEAF_ENTRY(KiGetPvr)

        mfpvr   r.3

        LEAF_EXIT(KiGetPvr)

//++
//
// BOOLEAN
// KiDisableInterrupts (VOID)
//
//--

        LEAF_ENTRY(KiDisableInterrupts)
        ALTERNATE_ENTRY(KeDisableInterrupts)

        DISABLE_INTERRUPTS(r.3, r.4)
        extrwi  r.3, r.3, 1, MSR_EE

        LEAF_EXIT(KiDisableInterrupts)

//++
//
// VOID
// KiRestoreInterrupts (
//    IN BOOLEAN Enable
//    )
//
//--

        LEAF_ENTRY(KiRestoreInterrupts)

        mfmsr   r.4
        insrwi  r.4, r.3, 1, MSR_EE
        mtmsr   r.4
        cror    0, 0, 0                 // 603e/ev Errata 15

        LEAF_EXIT(KiRestoreInterrupts)

//++
//
// NTSTATUS
// NtContinue (
//    IN PCONTEXT ContextRecord,
//    IN BOOLEAN TestAlert
//    )
//
//--

                .struct 0
con_cr_hdr:     .space  StackFrameHeaderLength
con_ex_frame:   .space  ExceptionFrameLength
con_tr_frame:   .space  4
con_test_alert: .space  4
con_saved_lr:   .space  4
                .align  3
con_cr_length:

        NESTED_ENTRY(NtContinue, con_cr_length, 0, 0)
        PROLOGUE_END(NtContinue)

        stw     r.4, con_test_alert(r.sp)       // save test alert argument
        stw     r.12, con_tr_frame(r.sp)        // save trap frame address

        la      r.4, con_ex_frame(r.sp)         // r.4 = &ExceptionFrame
        ori     r.5, r.12, 0                    // r.5 = &TrapFrame
        bl      ..KiContinue

        cmpwi   r.3, 0
        bne     con_20

        lwz     r.4, KiPcr+PcCurrentThread(r.0)
        lwz     r.5, con_test_alert(r.sp)
        lwz     r.12, con_tr_frame(r.sp)
        cmpwi   r.5, 0
        lwz     r.6, TrTrapFrame(r.12)
        lbz     r.7, TrPreviousMode(r.12)
        lbz     r.3, ThPreviousMode(r.4)
        stw     r.6, ThTrapFrame(r.4)
        stb     r.7, ThPreviousMode(r.4)
        beq     con_10
        bl      ..KeTestAlertThread

con_10:
        la      r.3, con_ex_frame(r.sp)
        lwz     r.4, con_tr_frame(r.sp)
        b       ..KiExceptionExit

con_20:
        NESTED_EXIT(NtContinue, con_cr_length, 0, 0)

//++
//
// NTSTATUS
// NtRaiseException (
//    IN PEXCEPTION_RECORD ExceptionRecord,
//    IN PCONTEXT ContextRecord,
//    IN BOOLEAN FirstChance
//    )
//
//--

                .struct 0
rai_cr_hdr:     .space  StackFrameHeaderLength
rai_ex_frame:   .space  ExceptionFrameLength
rai_tr_frame:   .space  4
rai_saved_lr:   .space  4
                .align  3
rai_cr_length:

        NESTED_ENTRY(NtRaiseException, rai_cr_length, 0, 0)
        PROLOGUE_END(NtRaiseException)

        stw     r.12, rai_tr_frame(r.sp)        // save incoming TrapFrame
        ori     r.7, r.5, 0                     // FirstChance -> arg 5

        la      r.5, rai_ex_frame(r.sp)         // r.5 = &ExceptionFrame

        stw     r.13, ExGpr13(r.5)
        stw     r.14, ExGpr14(r.5)
        stw     r.15, ExGpr15(r.5)
        stw     r.16, ExGpr16(r.5)
        stw     r.17, ExGpr17(r.5)
        stw     r.18, ExGpr18(r.5)
        stw     r.19, ExGpr19(r.5)
        stw     r.20, ExGpr20(r.5)
        stw     r.21, ExGpr21(r.5)
        stw     r.22, ExGpr22(r.5)
        stw     r.23, ExGpr23(r.5)
        stw     r.24, ExGpr24(r.5)
        stw     r.25, ExGpr25(r.5)
        stw     r.26, ExGpr26(r.5)
        stw     r.27, ExGpr27(r.5)
        stw     r.28, ExGpr28(r.5)
        stw     r.29, ExGpr29(r.5)
        stw     r.30, ExGpr30(r.5)
        stw     r.31, ExGpr31(r.5)

        stfd    f.14, ExFpr14(r.5)
        stfd    f.15, ExFpr15(r.5)
        stfd    f.16, ExFpr16(r.5)
        stfd    f.17, ExFpr17(r.5)
        stfd    f.18, ExFpr18(r.5)
        stfd    f.19, ExFpr19(r.5)
        stfd    f.20, ExFpr20(r.5)
        stfd    f.21, ExFpr21(r.5)
        stfd    f.22, ExFpr22(r.5)
        stfd    f.23, ExFpr23(r.5)
        stfd    f.24, ExFpr24(r.5)
        stfd    f.25, ExFpr25(r.5)
        stfd    f.26, ExFpr26(r.5)
        stfd    f.27, ExFpr27(r.5)
        stfd    f.28, ExFpr28(r.5)
        stfd    f.29, ExFpr29(r.5)
        stfd    f.30, ExFpr30(r.5)
        stfd    f.31, ExFpr31(r.5)

        ori     r.6, r.12, 0                    // r.6 = &TrapFrame
        bl      ..KiRaiseException

        lwz     r.5, KiPcr+PcCurrentThread(r.0)
        lwz     r.4, rai_tr_frame(r.sp)
        lwz     r.6, TrTrapFrame(r.4)
        cmpwi   r.3, 0
        stw     r.6, ThTrapFrame(r.5)
        bne     rai10

        la      r.3, rai_ex_frame(r.sp)
        b       ..KiExceptionExit

rai10:
        NESTED_EXIT(NtRaiseException, rai_cr_length, 0, 0)

//++
//
// PKTHREAD
// KeGetCurrentThread (VOID)
//
//--

        LEAF_ENTRY(KeGetCurrentThread)
        lwz     r.3, KiPcr+PcCurrentThread(r.0)
        LEAF_EXIT(KeGetCurrentThread)

//++
//
// KIRQL
// KeGetCurrentIrql (VOID)
//
//--

        LEAF_ENTRY(KeGetCurrentIrql)
        lbz     r.3, KiPcr+PcCurrentIrql(r.0)
        LEAF_EXIT(KeGetCurrentIrql)

//++
//
// BOOLEAN
// KeInvalidAccessAllowed (
//    IN PVOID TrapInformation OPTIONAL
//    )
//
// Routine Description:
//
//    Determines whether an invalid memory access at the fault PC in
//    TrapInformation is an expected lock-free SList pop fault that MM
//    should return as STATUS_ACCESS_VIOLATION instead of bugchecking.
//
//--

        LEAF_ENTRY(KeInvalidAccessAllowed)

        cmpwi   r.3, 0
        beq     kiaa_false
        lwz     r.4, TrIar(r.3)
        lwz     r.5, [toc]ExpInterlockedPopEntrySListFault(r.toc)
        cmpw    r.4, r.5
        bne     kiaa_false
        li      r.3, TRUE
        blr

kiaa_false:
        li      r.3, FALSE

        LEAF_EXIT(KeInvalidAccessAllowed)
