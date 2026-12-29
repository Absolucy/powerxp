/*++

Copyright (c) 1993  IBM Corporation and Microsoft Corporation

Module Name:

    exceptn.c

Abstract:

    This module implements the code necessary to dispatch exceptions to the
    proper mode and invoke the exception dispatcher.

Environment:

    Kernel mode only.

--*/

#include "ki.h"
#pragma hdrstop
#include <stdio.h>
#include <inbv.h>
#define _KXPPC_C_HEADER_
#include "kxppc.h"

BOOLEAN
KiEmulateDcbz (
    IN OUT PEXCEPTION_RECORD ExceptionRecord,
    IN OUT PKEXCEPTION_FRAME ExceptionFrame,
    IN OUT PKTRAP_FRAME TrapFrame
    );

//
// Data misalignment exception (auto alignment fixup) control.
//
// 0 = emulate all misaligned references (user and kernel)
// 1 = emulate only when thread or process AutoAlignment is enabled
// 2 = emulate all user-mode misaligned references
//

ULONG KiEnableAlignmentFaultExceptions = 1;

//
// Breakpoint is a trap word immediate with a TO field of all ones.
//

#define BREAK_INST  (TRAP_INSTR | TO_BREAKPOINT)

//
// Define divide by zero breakpoint instruction values.
//

#define DIVIDE_BREAKPOINT   (TRAP_INSTR | TO_DIVIDE_BY_ZERO)
#define UDIVIDE_BREAKPOINT  (TRAP_INSTR | TO_UNCONDITIONAL_DIVIDE_BY_ZERO)

//
// Define external kernel breakpoint and breakin breakpoint instructions.
//

#define KERNEL_BREAKPOINT_INSTRUCTION (BREAK_INSTR | DEBUG_STOP_BREAKPOINT)
#define KDDEBUG_BREAKPOINT  (BREAK_INSTR | BREAKIN_BREAKPOINT)

//
// Define available hardware breakpoint register mask.
//

ULONG KiBreakPoints;

VOID
KeContextFromKframes (
    IN PKTRAP_FRAME TrapFrame,
    IN PKEXCEPTION_FRAME ExceptionFrame,
    IN OUT PCONTEXT ContextFrame
    )
{

    if ((ContextFrame->ContextFlags & CONTEXT_CONTROL) == CONTEXT_CONTROL) {
        ContextFrame->Msr = TrapFrame->Msr;
        ContextFrame->Iar = TrapFrame->Iar;
        ContextFrame->Lr  = TrapFrame->Lr;
        ContextFrame->Ctr = TrapFrame->Ctr;
    }

    if ((ContextFrame->ContextFlags & CONTEXT_INTEGER) == CONTEXT_INTEGER) {
        RtlMoveMemory(&ContextFrame->Gpr0, &TrapFrame->Gpr0,
                      sizeof(ULONG) * 13);
        RtlMoveMemory(&ContextFrame->Gpr13, &ExceptionFrame->Gpr13,
                      sizeof(ULONG) * 19);
        ContextFrame->Cr = TrapFrame->Cr;
        ContextFrame->Xer = TrapFrame->Xer;
    }

    if ((ContextFrame->ContextFlags & CONTEXT_FLOATING_POINT) == CONTEXT_FLOATING_POINT) {
        RtlMoveMemory(&ContextFrame->Fpr0, &TrapFrame->Fpr0,
                      sizeof(DOUBLE) * 14);
        RtlMoveMemory(&ContextFrame->Fpr14, &ExceptionFrame->Fpr14,
                      sizeof(DOUBLE) * 18);
        ContextFrame->Fpscr = TrapFrame->Fpscr;
    }

    if ((ContextFrame->ContextFlags & CONTEXT_DEBUG_REGISTERS) ==
        CONTEXT_DEBUG_REGISTERS) {

        ContextFrame->Dr0 = TrapFrame->Dr0;
        ContextFrame->Dr1 = TrapFrame->Dr1;
        ContextFrame->Dr2 = TrapFrame->Dr2;
        ContextFrame->Dr3 = TrapFrame->Dr3;
        ContextFrame->Dr6 = TrapFrame->Dr6;
        ContextFrame->Dr6 |= KiBreakPoints;
        ContextFrame->Dr5 = 0;
        ContextFrame->Dr4 = 0;

        if (((TrapFrame->PreviousMode) != KernelMode) &&
            (KeGetCurrentThread()->DebugActive)) {
            ContextFrame->Dr7 = TrapFrame->Dr7;
        } else {
            ContextFrame->Dr7 = 0;
        }
    }

    return;
}

VOID
KeContextToKframes (
    IN OUT PKTRAP_FRAME TrapFrame,
    IN OUT PKEXCEPTION_FRAME ExceptionFrame,
    IN PCONTEXT ContextFrame,
    IN ULONG ContextFlags,
    IN KPROCESSOR_MODE PreviousMode
    )
{

    if ((ContextFlags & CONTEXT_CONTROL) == CONTEXT_CONTROL) {
        TrapFrame->Iar = ContextFrame->Iar;
        TrapFrame->Lr  = ContextFrame->Lr;
        TrapFrame->Ctr = ContextFrame->Ctr;
        TrapFrame->Msr = SANITIZE_MSR(ContextFrame->Msr, PreviousMode);
    }

    if ((ContextFlags & CONTEXT_INTEGER) == CONTEXT_INTEGER) {
        RtlMoveMemory(&TrapFrame->Gpr0, &ContextFrame->Gpr0,
                      sizeof(ULONG) * 13);
        RtlMoveMemory(&ExceptionFrame->Gpr13, &ContextFrame->Gpr13,
                      sizeof(ULONG) * 19);
        TrapFrame->Cr = ContextFrame->Cr;
        TrapFrame->Xer = ContextFrame->Xer;
    }

    if ((ContextFlags & CONTEXT_FLOATING_POINT) == CONTEXT_FLOATING_POINT) {
        RtlMoveMemory(&TrapFrame->Fpr0, &ContextFrame->Fpr0,
                      sizeof(DOUBLE) * 14);
        RtlMoveMemory(&ExceptionFrame->Fpr14, &ContextFrame->Fpr14,
                      sizeof(DOUBLE) * 18);
        TrapFrame->Fpscr = SANITIZE_FPSCR(ContextFrame->Fpscr, PreviousMode);
    }

    if ((ContextFlags & CONTEXT_DEBUG_REGISTERS) == CONTEXT_DEBUG_REGISTERS) {
        TrapFrame->Dr0 = SANITIZE_DRADDR(ContextFrame->Dr0, PreviousMode);
        TrapFrame->Dr1 = SANITIZE_DRADDR(ContextFrame->Dr1, PreviousMode);
        TrapFrame->Dr2 = SANITIZE_DRADDR(ContextFrame->Dr2, PreviousMode);
        TrapFrame->Dr3 = SANITIZE_DRADDR(ContextFrame->Dr3, PreviousMode);
        TrapFrame->Dr6 = SANITIZE_DR6(ContextFrame->Dr6, PreviousMode);
        TrapFrame->Dr7 = SANITIZE_DR7(ContextFrame->Dr7, PreviousMode);

        if (PreviousMode != KernelMode) {
            KeGetPcr()->DebugActive = KeGetCurrentThread()->DebugActive =
                                      (UCHAR)(TrapFrame->Dr7 & DR7_ACTIVE);
        }
    }

    return;
}

VOID
KiDispatchException (
    IN PEXCEPTION_RECORD ExceptionRecord,
    IN PKEXCEPTION_FRAME ExceptionFrame,
    IN PKTRAP_FRAME TrapFrame,
    IN KPROCESSOR_MODE PreviousMode,
    IN BOOLEAN FirstChance
    )
{

    CONTEXT ContextFrame;
    EXCEPTION_RECORD ExceptionRecord1;
    BOOLEAN UserApcPending;

    //
    // Handle data misalignment exceptions. PowerPC raises an alignment fault
    // for dcbz on non-cached memory even in kernel mode, so always allow
    // dcbz emulation on first chance.
    //

    if (ExceptionRecord->ExceptionCode == STATUS_DATATYPE_MISALIGNMENT) {
        if (FirstChance != FALSE) {
            if ((KiEnableAlignmentFaultExceptions == 0) ||
                ((PreviousMode == UserMode) &&
                 (KiEnableAlignmentFaultExceptions == 2)) ||
                (KeGetCurrentThread()->AutoAlignment != FALSE) ||
                (KeGetCurrentThread()->ApcState.Process->AutoAlignment != FALSE)) {
                if (KiEmulateReference(ExceptionRecord, ExceptionFrame, TrapFrame) != FALSE) {
                    KeGetCurrentPrcb()->KeAlignmentFixupCount += 1;
                    goto Handled2;
                }
            } else {
                if (KiEmulateDcbz(ExceptionRecord, ExceptionFrame, TrapFrame) != FALSE) {
                    KeGetCurrentPrcb()->KeAlignmentFixupCount += 1;
                    goto Handled2;
                }
            }
        }
    }

    //
    // Translate divide-by-zero traps and advance IAR past kernel breakin traps.
    //

    if (ExceptionRecord->ExceptionCode == STATUS_BREAKPOINT) {
        ULONG Instr = ExceptionRecord->ExceptionInformation[0];

        if (((Instr & 0xffe0ffff) == DIVIDE_BREAKPOINT) ||
            ((Instr & 0xffe0ffff) == UDIVIDE_BREAKPOINT)) {
            ExceptionRecord->ExceptionCode = STATUS_INTEGER_DIVIDE_BY_ZERO;
        } else if (Instr == KDDEBUG_BREAKPOINT) {
            TrapFrame->Iar += 4;
        }
    }

    //
    // Decode PowerPC floating-point enabled exceptions from FPSCR and clear
    // the triggering enable bit to prevent exception recursion.
    //

    if (ExceptionRecord->ExceptionCode == STATUS_FLOAT_STACK_CHECK) {
        PFPSCR Fpscr = (PFPSCR)(&TrapFrame->Fpscr);

        if ((Fpscr->XE == 1) && (Fpscr->XX == 1)) {
            ExceptionRecord->ExceptionCode = STATUS_FLOAT_INEXACT_RESULT;
            Fpscr->XE = 0;

        } else if ((Fpscr->ZE == 1) && (Fpscr->ZX == 1)) {
            ExceptionRecord->ExceptionCode = STATUS_FLOAT_DIVIDE_BY_ZERO;
            Fpscr->ZE = 0;

        } else if ((Fpscr->UE == 1) && (Fpscr->UX == 1)) {
            ExceptionRecord->ExceptionCode = STATUS_FLOAT_UNDERFLOW;
            Fpscr->UE = 0;

        } else if ((Fpscr->OE == 1) && (Fpscr->OX == 1)) {
            ExceptionRecord->ExceptionCode = STATUS_FLOAT_OVERFLOW;
            Fpscr->OE = 0;

        } else {
            ExceptionRecord->ExceptionCode = STATUS_FLOAT_INVALID_OPERATION;
            Fpscr->VE = 0;
        }
    }

    //
    // Move machine state from trap and exception frames to a context frame,
    // and increment the number of exceptions dispatched.
    //

    ContextFrame.ContextFlags = CONTEXT_FULL | CONTEXT_DEBUG_REGISTERS;
    KeContextFromKframes(TrapFrame, ExceptionFrame, &ContextFrame);
    KeGetCurrentPrcb()->KeExceptionDispatchCount += 1;

    if (PreviousMode == KernelMode) {
        if (FirstChance != FALSE) {
            if ((KiDebugRoutine != NULL) &&
                ((ExceptionRecord->ExceptionCode == STATUS_BREAKPOINT) ||
                 (ExceptionRecord->ExceptionCode == STATUS_SINGLE_STEP)) &&
                (KdIsThisAKdTrap(ExceptionRecord,
                                 &ContextFrame,
                                 KernelMode) != FALSE)) {

                if (((KiDebugRoutine)(TrapFrame,
                                      ExceptionFrame,
                                      ExceptionRecord,
                                      &ContextFrame,
                                      KernelMode,
                                      FALSE)) != FALSE) {
                    goto Handled1;
                }
            }

            if (RtlDispatchException(ExceptionRecord, &ContextFrame) != FALSE) {
                goto Handled1;
            }
        }

        if (KiDebugRoutine != NULL) {
            if (((KiDebugRoutine)(TrapFrame,
                                  ExceptionFrame,
                                  ExceptionRecord,
                                  &ContextFrame,
                                  PreviousMode,
                                  TRUE)) != FALSE) {
                goto Handled1;
            }
        }

        KeBugCheckEx(KMODE_EXCEPTION_NOT_HANDLED,
                     ExceptionRecord->ExceptionCode,
                     (ULONG)ExceptionRecord->ExceptionAddress,
                     ExceptionRecord->ExceptionInformation[0],
                     ExceptionRecord->ExceptionInformation[1]);

    } else {
        if (FirstChance != FALSE) {
            if ((KiDebugRoutine != NULL) &&
                ((ExceptionRecord->ExceptionCode == STATUS_BREAKPOINT) ||
                 (ExceptionRecord->ExceptionCode == STATUS_SINGLE_STEP)) &&
                (KdIsThisAKdTrap(ExceptionRecord,
                                 &ContextFrame,
                                 UserMode) != FALSE) &&
                ((PsGetCurrentProcess()->DebugPort == NULL) ||
                 ((PsGetCurrentProcess()->DebugPort != NULL) &&
                  (ExceptionRecord->ExceptionInformation[0] !=
                                            KERNEL_BREAKPOINT_INSTRUCTION)))) {

                if (((KiDebugRoutine)(TrapFrame,
                                      ExceptionFrame,
                                      ExceptionRecord,
                                      &ContextFrame,
                                      UserMode,
                                      FALSE)) != FALSE) {
                    goto Handled1;
                }
            }

            if (DbgkForwardException(ExceptionRecord, TRUE, FALSE) != FALSE) {
                TrapFrame->Fpscr = SANITIZE_FPSCR(TrapFrame->Fpscr, UserMode);
                goto Handled2;
            }

        repeat:
            try {
                ULONG Length = (sizeof(STACK_FRAME_HEADER) + sizeof(EXCEPTION_RECORD) +
                                sizeof(CONTEXT) + sizeof(ULONG) + STK_SLACK_SPACE + 7) & (~7);

                ULONG UserStack = (ContextFrame.Gpr1 & (~7)) - Length;
                ULONG ExceptSlot = UserStack + sizeof(STACK_FRAME_HEADER);
                ULONG ContextSlot = ExceptSlot + sizeof(EXCEPTION_RECORD);
                ULONG TocSlot = ContextSlot + sizeof(CONTEXT);

                ProbeForWrite((PCHAR)UserStack, ContextFrame.Gpr1 - UserStack, sizeof(QUAD));
                RtlMoveMemory((PVOID)ExceptSlot, ExceptionRecord, sizeof(EXCEPTION_RECORD));
                RtlMoveMemory((PVOID)ContextSlot, &ContextFrame, sizeof(CONTEXT));

                *((PULONG)TocSlot) = ContextFrame.Gpr2;
                *((PULONG)UserStack) = ContextFrame.Gpr1;

                TrapFrame->Gpr1 = UserStack;
                TrapFrame->Gpr3 = ExceptSlot;
                TrapFrame->Gpr4 = ContextSlot;
                TrapFrame->Fpscr = SANITIZE_FPSCR(ContextFrame.Fpscr, UserMode);

                {
                    PULONG FnDesc = (PULONG)KeUserExceptionDispatcher;
                    TrapFrame->Iar = FnDesc[0];
                    TrapFrame->Gpr2 = FnDesc[1];
                }

                return;

            } except (KiCopyInformation(&ExceptionRecord1,
                                        (GetExceptionInformation())->ExceptionRecord)) {

                if (ExceptionRecord1.ExceptionCode == STATUS_STACK_OVERFLOW) {
                    ExceptionRecord1.ExceptionAddress = ExceptionRecord->ExceptionAddress;
                    RtlMoveMemory((PVOID)ExceptionRecord,
                                  &ExceptionRecord1,
                                  sizeof(EXCEPTION_RECORD));
                    goto repeat;
                }
            }
        }

        UserApcPending = KeGetCurrentThread()->ApcState.UserApcPending;
        if (DbgkForwardException(ExceptionRecord, TRUE, TRUE)) {
            TrapFrame->Fpscr = SANITIZE_FPSCR(TrapFrame->Fpscr, UserMode);
            goto Handled2;

        } else {
            {
                CHAR buf[160];
                ULONG insn = 0;
                PEPROCESS proc = PsGetCurrentProcess();
                PCHAR pname = (proc != NULL && proc->ImageFileName[0] != '\0')
                    ? (PCHAR)proc->ImageFileName : "?";
                try {
                    if (ExceptionRecord->ExceptionAddress != NULL) {
                        ProbeForRead(ExceptionRecord->ExceptionAddress, sizeof(ULONG), sizeof(ULONG));
                        insn = *(PULONG)ExceptionRecord->ExceptionAddress;
                    }
                } except (EXCEPTION_EXECUTE_HANDLER) {
                    insn = 0xBAD0BAD0u;
                }
                sprintf(buf, "[exc2] %s code=%08lx pc=%08lx info=%08lx,%08lx\n",
                        pname,
                        (ULONG)ExceptionRecord->ExceptionCode,
                        (ULONG)ExceptionRecord->ExceptionAddress,
                        (ULONG)ExceptionRecord->ExceptionInformation[0],
                        (ULONG)ExceptionRecord->ExceptionInformation[1]);
                DbgPrint("%s", buf);
                InbvDisplayString((PUCHAR)buf);
                sprintf(buf, "[exc2] lr=%08lx sp=%08lx toc=%08lx r3=%08lx insn=%08lx\n",
                        (ULONG)ContextFrame.Lr,
                        (ULONG)ContextFrame.Gpr1,
                        (ULONG)ContextFrame.Gpr2,
                        (ULONG)ContextFrame.Gpr3,
                        insn);
                DbgPrint("%s", buf);
                InbvDisplayString((PUCHAR)buf);
            }
            if (DbgkForwardException(ExceptionRecord, FALSE, TRUE)) {
                if ((UserApcPending == FALSE) &&
                    (KeGetCurrentThread()->ApcState.UserApcPending != FALSE)) {
                    NOTHING;
                }

                TrapFrame->Fpscr = SANITIZE_FPSCR(TrapFrame->Fpscr, UserMode);
                goto Handled2;

            } else {
                ZwTerminateProcess(NtCurrentProcess(), ExceptionRecord->ExceptionCode);
                KeBugCheckEx(KMODE_EXCEPTION_NOT_HANDLED,
                             ExceptionRecord->ExceptionCode,
                             (ULONG)ExceptionRecord->ExceptionAddress,
                             ExceptionRecord->ExceptionInformation[0],
                             ExceptionRecord->ExceptionInformation[1]);
            }
        }
    }

Handled1:
    KeContextToKframes(TrapFrame,
                       ExceptionFrame,
                       &ContextFrame,
                       ContextFrame.ContextFlags,
                       PreviousMode);

Handled2:
    return;
}

ULONG
KiCopyInformation (
    IN OUT PEXCEPTION_RECORD ExceptionRecord1,
    IN PEXCEPTION_RECORD ExceptionRecord2
    )
{

    RtlMoveMemory((PVOID)ExceptionRecord1,
                  (PVOID)ExceptionRecord2,
                  sizeof(EXCEPTION_RECORD));

    return EXCEPTION_EXECUTE_HANDLER;
}

NTSTATUS
KeRaiseUserException (
    IN NTSTATUS ExceptionCode
    )
{

    PKTRAP_FRAME TrapFrame;
    PULONG FnDesc;

    ASSERT(KeGetPreviousMode() == UserMode);

    TrapFrame = KeGetCurrentThread()->TrapFrame;
    FnDesc = (PULONG)KeRaiseUserExceptionDispatcher;

    TrapFrame->Iar = FnDesc[0];
    TrapFrame->Gpr2 = FnDesc[1];

    return ExceptionCode;
}
