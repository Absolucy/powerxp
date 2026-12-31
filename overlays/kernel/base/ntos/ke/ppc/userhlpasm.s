//++
//
// Module Name:
//
//    userhlp.s
//
// Abstract:
//
//    PowerXP kernel-owned user-mode helper code (copied into the top 1 KiB of
//    KIPCR2 at 0xFFFFEC00), extension system service table (Table 3, 0x3000+),
//    and the NtPowerXpCompareExchange64 system service entry stub.
//
// Environment:
//
//    User helper template runs in user mode from 0xFFFFEC40; service table
//    and stub run in kernel mode.
//
//--

#include "ksppc.h"

        .extern ..KiPowerXpCompareExchange64
        .extern ..KiDispatchException
        .extern ..KiExceptionExit

//--------------------------------------------------------------------------
//
// Position-independent user-mode CMPXCHG64 helper copied to 0xFFFFEC40.
//
// Calling convention (leaf; preserves r1, r2, r13..r31, f1..f31, XER, FPSCR):
//   Inputs:
//     r.3 = TargetAddress (any alignment)
//     r.4 = ExpectedLo
//     r.5 = ExpectedHi
//     r.6 = DesiredLo
//     r.7 = DesiredHi
//     Caller provides standard WinNT PPC 56-byte frame ([r1+24..39] home area).
//   Outputs:
//     r.3 = ObservedLo
//     r.4 = ObservedHi
//     r.5 = Exchanged (1 if replaced, 0 if mismatch)
//   Clobbers:
//     r.0, r.3..r.12, f.0, cr0, cr1
//
//--------------------------------------------------------------------------

        .rdata
        .align  4
        .globl  KiPowerXpUserHelperCodeStart
        .globl  KiPowerXpRasStartTemplate
        .globl  KiPowerXpRasCommitTemplate
        .globl  KiPowerXpSyscallEntryTemplate
        .globl  KiPowerXpUserHelperCodeEnd

KiPowerXpUserHelperCodeStart:
        // On SMP or when /NOPOWERXPRAS is set, boot init patches this word
        // to an unconditional branch to KiPowerXpSyscallEntryTemplate.
        andi.   r.0, r.3, 7                     // 8-byte aligned?
        bne-    KiPowerXpSyscallEntryTemplate   // unaligned -> kernel syscall

        // Stage Desired (r6=lo, r7=hi) into 8-byte aligned [r1+24..31].
        // WinNT PPC guarantees r1 is >= 8-byte aligned, so r1+24 is too.
        stw     r.6, 24(r.1)
        stw     r.7, 28(r.1)
        sync                                    // x86 LOCK entry barrier

        // Restartable Atomic Sequence: [RasStart ..= RasCommit].
        // real0.s rewinds user IAR in (RasStart, RasCommit] back to RasStart
        // on any async interrupt or recoverable DSI (COW / demand-zero / page-in).
        // Invariant: r1, r2, r3..r7, LR, and [r1+24..31] are never modified here.
KiPowerXpRasStartTemplate:
        lwz     r.8, 0(r.3)                     // load ObservedLo (may DSI)
        lwz     r.9, 4(r.3)                     // load ObservedHi
        cmpw    cr.0, r.8, r.4                  // ObservedLo == ExpectedLo?
        cmpw    cr.1, r.9, r.5                  // ObservedHi == ExpectedHi?
        bne     cr.0, pxp_ras_mismatch
        bne     cr.1, pxp_ras_mismatch
        lfd     f.0, 24(r.1)                    // raw 64-bit Desired bits
        li      r.10, 1                         // Exchanged = 1
        b       KiPowerXpRasCommitTemplate

pxp_ras_mismatch:
        // x86 CMPXCHG8B performs a write cycle even on mismatch so RO/COW faults fire.
        lfd     f.0, 0(r.3)                     // raw 64-bit Observed bits
        li      r.10, 0                         // Exchanged = 0

KiPowerXpRasCommitTemplate:
        stfd    f.0, 0(r.3)                     // single 64-bit commit store
        // Past RasCommit: store has retired; never restart.

        sync                                    // x86 LOCK exit barrier
        mr      r.3, r.8                        // ObservedLo
        mr      r.4, r.9                        // ObservedHi
        mr      r.5, r.10                       // Exchanged
        blr

        .align  4
KiPowerXpSyscallEntryTemplate:
        // Save caller TOC (r2) and LR in home area [r1+32..39] and pass them
        // in r9/r10 so the kernel can deliver an exact exception on fault.
        mflr    r.10
        mr      r.9, r.2
        stw     r.2, 32(r.1)
        stw     r.10, 36(r.1)
        li      r.8, 1                          // POWERXP_CAS64_RAISE_ON_FAULT
        li      r.2, 0x3000                     // POWERXP_SYS_CMPXCHG64
        bl      pxp_cas64_sc                    // LR = return point below
        // Returns here only on STATUS_SUCCESS:
        //   r3 = STATUS_SUCCESS, r4 = ObservedLo, r5 = ObservedHi, r6 = Exchanged
        lwz     r.2, 32(r.1)
        lwz     r.0, 36(r.1)
        mtlr    r.0
        mr      r.3, r.4                        // ObservedLo
        mr      r.4, r.5                        // ObservedHi
        mr      r.5, r.6                        // Exchanged
        blr

pxp_cas64_sc:
        sc
        blr

KiPowerXpUserHelperCodeEnd:

//--------------------------------------------------------------------------
//
// PowerXP Extension System Service Table (Table 3: 0x3000..0x3FFF).
// real0.s loads the service table's TOC from KiPowerXpServiceTable - 4.
//
//--------------------------------------------------------------------------

        .rdata
        .align  4
        .long   .toc
        .globl  KiPowerXpServiceTable
KiPowerXpServiceTable:
        .word   ..NtPowerXpCompareExchange64

        .globl  KiPowerXpArgumentTable
KiPowerXpArgumentTable:
        .byte   0

        .data
        .align  2
        .globl  KiPowerXpServiceLimit
KiPowerXpServiceLimit:
        .word   1

//--------------------------------------------------------------------------
//
// NTSTATUS
// NtPowerXpCompareExchange64 (
//    IN PVOID TargetAddress,   // r.3
//    IN ULONG ExpectedLo,      // r.4
//    IN ULONG ExpectedHi,      // r.5
//    IN ULONG DesiredLo,       // r.6
//    IN ULONG DesiredHi,       // r.7
//    IN ULONG Flags,           // r.8
//    IN ULONG CallerToc,       // r.9  (used if Flags & POWERXP_CAS64_RAISE_ON_FAULT)
//    IN ULONG CallerLr         // r.10 (used if Flags & POWERXP_CAS64_RAISE_ON_FAULT)
//    )
//
// KiSystemServiceDispatch supplies TrapFrame in r.12 and preserves r.13..r.31
// and f.14..f.31. If KiPowerXpCompareExchange64 returns TRUE (fault with
// POWERXP_CAS64_RAISE_ON_FAULT), this stub captures the live non-volatile
// registers into a KEXCEPTION_FRAME and dispatches the exception to user mode
// via KiDispatchException + KiExceptionExit.
//
//--------------------------------------------------------------------------

                .struct 0
pxc_hdr:        .space  StackFrameHeaderLength
pxc_ex_frame:   .space  ExceptionFrameLength
pxc_er:         .space  ExceptionRecordLength
pxc_tr_frame:   .space  4
pxc_status:     .space  4
pxc_saved_lr:   .space  4
                .align  3
pxc_len:

        .text
        .align  4

        NESTED_ENTRY(NtPowerXpCompareExchange64, pxc_len, 0, 0)
        PROLOGUE_END(NtPowerXpCompareExchange64)

        stw     r.12, pxc_tr_frame(r.sp)        // save TrapFrame
        ori     r.3, r.12, 0                    // arg1: TrapFrame
        la      r.4, pxc_er(r.sp)               // arg2: &ExceptionRecord
        la      r.5, pxc_status(r.sp)           // arg3: &ReturnStatus
        bl      ..KiPowerXpCompareExchange64

        cmpwi   r.3, 0
        beq+    pxc_ret

pxc_raise:
        // Capture live user non-volatile registers into KEXCEPTION_FRAME.
        la      r.4, pxc_ex_frame(r.sp)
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
        stw     r.30, ExGpr30(r.4)
        stw     r.31, ExGpr31(r.4)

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

        la      r.3, pxc_er(r.sp)               // arg1: &ExceptionRecord
        // r.4 already = &ExceptionFrame
        lwz     r.5, pxc_tr_frame(r.sp)         // arg3: TrapFrame
        li      r.6, 1                          // arg4: UserMode
        li      r.7, 1                          // arg5: FirstChance = TRUE
        bl      ..KiDispatchException

        // Restore thread's saved TrapFrame and PreviousMode (normally done by
        // KiSystemServiceExit) before resuming user mode via KiExceptionExit.
        lwz     r.5, KiPcr+PcCurrentThread(r.0)
        lwz     r.4, pxc_tr_frame(r.sp)
        lwz     r.6, TrTrapFrame(r.4)
        lbz     r.7, TrPreviousMode(r.4)
        stw     r.6, ThTrapFrame(r.5)
        stb     r.7, ThPreviousMode(r.5)

        la      r.3, pxc_ex_frame(r.sp)         // r.3 = &ExceptionFrame
        // r.4 already = TrapFrame
        b       ..KiExceptionExit

pxc_ret:
        lwz     r.3, pxc_status(r.sp)
        NESTED_EXIT(NtPowerXpCompareExchange64, pxc_len, 0, 0)
