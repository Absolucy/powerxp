//++
//
// Module Name:
//
//    mpipi.s
//
// Abstract:
//
//    This module implements the PowerPC interprocessor interrupt (IPI)
//    support routines.
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

        .extern ..KiFreezeTargetExecution
        .extern __imp_HalRequestIpi
        .extern KiProcessorBlock

//++
//
// VOID
// KeIpiInterrupt (
//    IN PKTRAP_FRAME TrapFrame
//    )
//
//--

                .struct 0
ipi_int_hdr:    .space  StackFrameHeaderLength
ipi_int_ex_frm: .space  ExceptionFrameLength
                .align  3
ipi_int_frm_len:

        SPECIAL_ENTRY_S(KeIpiInterrupt, _TEXT$01)

#if !defined(NT_UP)

        stw     r.31, ExGpr31+ipi_int_ex_frm-ipi_int_frm_len(r.sp)
        stw     r.30, ExGpr30+ipi_int_ex_frm-ipi_int_frm_len(r.sp)
        mflr    r.30
        stwu    r.sp, -ipi_int_frm_len(r.sp)

#endif

        PROLOGUE_END(KeIpiInterrupt)

#if !defined(NT_UP)

        ori     r.31, r.3, 0

        bl      ..KiIpiProcessRequests
        bf      29, ipi_int_fini

        SAVE_VOLATILE_FLOAT_STATE(r.31)

        la      r.4, ipi_int_ex_frm(r.sp)

        stw     r.13, ExGpr13(r.4)
        stw     r.14, ExGpr14(r.4)
        stw     r.15, ExGpr15(r.4)
        stw     r.16, ExGpr16(r.4)
        stw     r.17, ExGpr17(r.4)
        stw     r.18, ExGpr18(r.4)
        stw     r.19, ExGpr19(r.4)
        stw     r.20, ExGpr20(r.4)
        stw     r.21, ExGpr21(r.4)
        stw     r.22, ExGpr22(r.4)
        stw     r.23, ExGpr23(r.4)
        stw     r.24, ExGpr24(r.4)
        stw     r.25, ExGpr25(r.4)
        stw     r.26, ExGpr26(r.4)
        stw     r.27, ExGpr27(r.4)
        stw     r.28, ExGpr28(r.4)
        stw     r.29, ExGpr29(r.4)

        stfd    f.14, ExFpr14(r.4)
        stfd    f.15, ExFpr15(r.4)
        stfd    f.16, ExFpr16(r.4)
        stfd    f.17, ExFpr17(r.4)
        stfd    f.18, ExFpr18(r.4)
        stfd    f.19, ExFpr19(r.4)
        stfd    f.20, ExFpr20(r.4)
        stfd    f.21, ExFpr21(r.4)
        stfd    f.22, ExFpr22(r.4)
        stfd    f.23, ExFpr23(r.4)
        stfd    f.24, ExFpr24(r.4)
        stfd    f.25, ExFpr25(r.4)
        stfd    f.26, ExFpr26(r.4)
        stfd    f.27, ExFpr27(r.4)
        stfd    f.28, ExFpr28(r.4)
        stfd    f.29, ExFpr29(r.4)
        stfd    f.30, ExFpr30(r.4)
        stfd    f.31, ExFpr31(r.4)

        ori     r.3, r.31, 0
        bl      ..KiFreezeTargetExecution

        la      r.3, ipi_int_ex_frm(r.sp)

        lfd     f.14, ExFpr14(r.3)
        lfd     f.15, ExFpr15(r.3)
        lfd     f.16, ExFpr16(r.3)
        lfd     f.17, ExFpr17(r.3)
        lfd     f.18, ExFpr18(r.3)
        lfd     f.19, ExFpr19(r.3)
        lfd     f.20, ExFpr20(r.3)
        lfd     f.21, ExFpr21(r.3)
        lfd     f.22, ExFpr22(r.3)
        lfd     f.23, ExFpr23(r.3)
        lfd     f.24, ExFpr24(r.3)
        lfd     f.25, ExFpr25(r.3)
        lfd     f.26, ExFpr26(r.3)
        lfd     f.27, ExFpr27(r.3)
        lfd     f.28, ExFpr28(r.3)
        lfd     f.29, ExFpr29(r.3)
        lfd     f.30, ExFpr30(r.3)
        lfd     f.31, ExFpr31(r.3)

        lwz     r.14, ExGpr14(r.3)
        lwz     r.15, ExGpr15(r.3)
        lwz     r.16, ExGpr16(r.3)
        lwz     r.17, ExGpr17(r.3)
        lwz     r.18, ExGpr18(r.3)
        lwz     r.19, ExGpr19(r.3)
        lwz     r.20, ExGpr20(r.3)
        lwz     r.21, ExGpr21(r.3)
        lwz     r.22, ExGpr22(r.3)
        lwz     r.23, ExGpr23(r.3)
        lwz     r.24, ExGpr24(r.3)
        lwz     r.25, ExGpr25(r.3)
        lwz     r.26, ExGpr26(r.3)
        lwz     r.27, ExGpr27(r.3)
        lwz     r.28, ExGpr28(r.3)
        lwz     r.29, ExGpr29(r.3)

        RESTORE_VOLATILE_FLOAT_STATE(r.31)

ipi_int_fini:
        mtlr    r.30
        lwz     r.31, ExGpr31+ipi_int_ex_frm(r.sp)
        lwz     r.30, ExGpr30+ipi_int_ex_frm(r.sp)
        addi    r.sp, r.sp, ipi_int_frm_len

#endif
        SPECIAL_EXIT(KeIpiInterrupt)

//++
//
// ULONG
// KiIpiProcessRequests (
//    VOID
//    )
//
//--

                .struct 0
                .space  StackFrameHeaderLength
PrTocSave:      .space  4
PrLrSave:       .space  4
Pr30Save:       .space  4
                .align  3
PrFrameLength:

        SPECIAL_ENTRY_S(KiIpiProcessRequests, _TEXT$01)

#if !defined(NT_UP)

        mflr    r.0
        stwu    r.sp, -PrFrameLength(r.sp)
        stw     r.30,  Pr30Save(r.sp)
        stw     r.toc, PrTocSave(r.sp)
        lwz     r.30,  KiPcr+PcPrcb(r.0)
        stw     r.0,   PrLrSave(r.sp)

#endif

        PROLOGUE_END(KiIpiProcessRequests)

#if !defined(NT_UP)

kipr_10:
        lwz     r.3, PbSignalDone(r.30)
        li      r.6, 0
        cmpwi   r.3, 0
        addi    r.30, r.30, PbRequestSummary
        beq     kipr_20

        stw     r.6, PbSignalDone-PbRequestSummary(r.30)
        lwz     r.6, PbWorkerRoutine(r.3)
        lwz     r.4, PbCurrentPacket(r.3)
        lwz     r.0, 0(r.6)
        lwz     r.5, PbCurrentPacket+4(r.3)
        mtlr    r.0
        lwz     r.toc, 4(r.6)
        lwz     r.6, PbCurrentPacket+8(r.3)
        blrl
        lwz     r.0,  PrLrSave(r.sp)
        lwz     r.toc, PrTocSave(r.sp)
        li      r.6, 0
        mtlr    r.0

kipr_20:
        lwarx   r.3, 0, r.30
        stwcx.  r.6, 0, r.30
        bne-    kipr_20

        // IPI_APC = 1 (CR bit 31), IPI_DPC = 2 (CR bit 30), IPI_FREEZE = 4 (CR bit 29)
        mtcrf   0x01, r.3
        li      r.4, 1

        bf      31, kipr_25
        stb     r.4, KiPcr+PcApcInterrupt(r.0)

kipr_25:
        bf      30, kipr_30
        stb     r.4, KiPcr+PcDispatchInterrupt(r.0)

kipr_30:
        lwz     r.30, Pr30Save(r.sp)
        addi    r.sp, r.sp, PrFrameLength

#endif

        SPECIAL_EXIT(KiIpiProcessRequests)

//++
//
// VOID
// KiIpiSend (
//    IN KAFFINITY TargetProcessors,
//    IN KIPI_REQUEST IpiRequest
//    )
//
//--

                .struct 0
                .space  StackFrameHeaderLength
SpTocSave:      .space  4
Sp31Save:       .space  4
                .align  3
SpFrameLength:

        SPECIAL_ENTRY_S(KiIpiSend, _TEXT$01)

#if !defined(NT_UP)

        lwz     r.9, [toc]__imp_HalRequestIpi(r.toc)
        stwu    r.sp, -SpFrameLength(r.sp)
        stw     r.31, Sp31Save(r.sp)
        mflr    r.31
        lwz     r.9, 0(r.9)
        rlwinm. r.5, r.3, 0, 1
        lwz     r.7, [toc]KiProcessorBlock(r.toc)
        stw     r.2, SpTocSave(r.sp)

#endif

        PROLOGUE_END(KiIpiSend)

#if !defined(NT_UP)

        ori     r.6, r.3, 0
        lwz     r.0, 0(r.9)
        li      r.10, PbRequestSummary

kis10:  beq     kis30

        lwz     r.5, 0(r.7)

kis20:  lwarx   r.8, r.10, r.5
        or      r.8, r.8, r.4
        stwcx.  r.8, r.10, r.5
        bne-    kis20

kis30:  addi    r.7, r.7, 4
        srwi.   r.6, r.6, 1
        beq     kis40
        rlwinm. r.5, r.6, 0, 1
        b       kis10

kis40:  mtlr    r.0
        lwz     r.2, 4(r.9)
        blrl

        mtlr    r.31
        lwz     r.toc, SpTocSave(r.sp)
        lwz     r.31, Sp31Save(r.sp)
        addi    r.sp, r.sp, SpFrameLength

#endif

        SPECIAL_EXIT(KiIpiSend)

//++
//
// VOID
// KiIpiSendPacket (
//    IN KAFFINITY TargetProcessors,
//    IN PKIPI_WORKER WorkerFunction,
//    IN PVOID Parameter1,
//    IN PVOID Parameter2,
//    IN PVOID Parameter3
//    )
//
//--

        SPECIAL_ENTRY_S(KiIpiSendPacket, _TEXT$01)

#if !defined(NT_UP)

        lwz     r.9, [toc]__imp_HalRequestIpi(r.toc)
        stwu    r.sp, -SpFrameLength(r.sp)
        stw     r.31, Sp31Save(r.sp)
        mflr    r.31
        lwz     r.9, 0(r.9)
        stw     r.2, SpTocSave(r.sp)

#endif

        PROLOGUE_END(KiIpiSendPacket)

#if !defined(NT_UP)

        lwz     r.12, KiPcr+PcPrcb(r.0)
        ori     r.11, r.3, 0
        lwz     r.0,  0(r.9)

        stw     r.3, PbTargetSet(r.12)
        stw     r.4, PbWorkerRoutine(r.12)
        stw     r.5, PbCurrentPacket(r.12)
        stw     r.6, PbCurrentPacket+4(r.12)
        stw     r.7, PbCurrentPacket+8(r.12)

        lwz     r.4, [toc]KiProcessorBlock(r.toc)
        mtlr    r.0

        eieio

kisp10:
        lwz     r.10, 0(r.4)
        rlwinm. r.8, r.11, 0, 1
        srwi    r.11, r.11, 1
        addi    r.10, r.10, PbSignalDone
        beq     kisp30

        ACQUIRE_SPIN_LOCK(r.10, r.12, r.6, kisp20, kisp40)

kisp30: cmpwi   r.11, 0
        addi    r.4, r.4, 4
        bne     kisp10

        lwz     r.2, 4(r.9)
        blrl

        mtlr    r.31
        lwz     r.toc, SpTocSave(r.sp)
        lwz     r.31, Sp31Save(r.sp)
        addi    r.sp, r.sp, SpFrameLength
        blr

        SPIN_ON_SPIN_LOCK(r.10, r.6, kisp20, kisp40)
#endif

        DUMMY_EXIT(KiIpiSendPacket)

//++
//
// VOID
// KiIpiSignalPacketDone (
//    IN PVOID SignalDone
//    )
//
//--

        LEAF_ENTRY(KiIpiSignalPacketDone)

        li      r.9, PbTargetSet
        lwz     r.4, KiPcr+PcNotMember(r.0)
sigdn:  lwarx   r.5, r.9, r.3
        and     r.5, r.5, r.4
        stwcx.  r.5, r.9, r.3
        bne-    sigdn

        LEAF_EXIT(KiIpiSignalPacketDone)
