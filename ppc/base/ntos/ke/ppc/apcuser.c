/*++

Copyright (c) 1993  IBM Corporation and Microsoft Corporation

Module Name:

    apcuser.c

Abstract:

    This module implements the machine dependent code necessary to initialize
    a user mode APC.

Environment:

    Kernel mode only, IRQL APC_LEVEL.

--*/

#include "ki.h"
#pragma hdrstop
#define _KXPPC_C_HEADER_
#include "kxppc.h"

VOID
KiInitializeUserApc (
    IN PKEXCEPTION_FRAME ExceptionFrame,
    IN PKTRAP_FRAME TrapFrame,
    IN PKNORMAL_ROUTINE NormalRoutine,
    IN PVOID NormalContext,
    IN PVOID SystemArgument1,
    IN PVOID SystemArgument2
    )
{

    CONTEXT ContextRecord;
    EXCEPTION_RECORD ExceptionRecord;
    LONG Length;
    ULONG UserStack;
    PULONG PUserStack;

    //
    // Move the user mode state from the trap and exception frames to the
    // context frame.
    //

    ContextRecord.ContextFlags = CONTEXT_FULL;
    KeContextFromKframes(TrapFrame, ExceptionFrame, &ContextRecord);

    try {
        PULONG FnDesc = (PULONG)KeUserApcDispatcher;

        //
        // Compute length of context record and new aligned user stack pointer.
        //

        Length = (STK_MIN_FRAME + CONTEXT_LENGTH + KTRAP_FRAME_LENGTH +
                    sizeof(ULONG) + STK_SLACK_SPACE + 7) & (-8);
        UserStack = (ContextRecord.Gpr1 & (~7)) - Length;

        //
        // Probe user stack area for writeability and then transfer the
        // context record to the user stack.
        //

        ProbeForWrite((PCHAR)UserStack, Length, sizeof(QUAD));
        RtlCopyMemory((PULONG)(UserStack + STK_MIN_FRAME), &ContextRecord, sizeof(CONTEXT));

        //
        // Set the back chain in the new stack frame and fill in TOC value
        // as if it had been saved by prologue.
        //

        PUserStack = (PULONG)UserStack;
        PUserStack[0] = ContextRecord.Gpr1;
        PUserStack[(STK_MIN_FRAME + CONTEXT_LENGTH +
                    KTRAP_FRAME_LENGTH) / sizeof(ULONG)] = FnDesc[1];

        //
        // Set the address of the user APC routine, the APC parameters, and
        // the new stack pointer in the current trap frame.
        //

        TrapFrame->Gpr1 = UserStack;
        TrapFrame->Gpr2 = FnDesc[1];
        TrapFrame->Gpr3 = (ULONG)NormalContext;
        TrapFrame->Gpr4 = (ULONG)SystemArgument1;
        TrapFrame->Gpr5 = (ULONG)SystemArgument2;
        TrapFrame->Gpr6 = (ULONG)NormalRoutine;
        TrapFrame->Iar  = FnDesc[0];

    } except (KiCopyInformation(&ExceptionRecord,
                                (GetExceptionInformation())->ExceptionRecord)) {

        ExceptionRecord.ExceptionAddress = (PVOID)(TrapFrame->Iar);
        KiDispatchException(&ExceptionRecord,
                            ExceptionFrame,
                            TrapFrame,
                            UserMode,
                            TRUE);
    }

    return;
}
