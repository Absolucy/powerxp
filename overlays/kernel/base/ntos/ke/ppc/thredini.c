/*++

Copyright (c) 1990  Microsoft Corporation

Module Name:

    thredini.c

Abstract:

    This module implements the machine dependent functions to set the initial
    context and data alignment handling mode of a thread object.

Author:

    David N. Cutler (davec) 1-Apr-1990

Environment:

    Kernel mode only.

--*/

#include "ki.h"

#define ASSERT_PROCESS(E) {                    \
    ASSERT((E)->Header.Type == ProcessObject); \
}

#define ASSERT_THREAD(E) {                    \
    ASSERT((E)->Header.Type == ThreadObject); \
}

VOID
KiInitializeContextThread (
    IN PKTHREAD Thread,
    IN PKSYSTEM_ROUTINE SystemRoutine,
    IN PKSTART_ROUTINE StartRoutine OPTIONAL,
    IN PVOID StartContext OPTIONAL,
    IN PCONTEXT ContextRecord OPTIONAL
    )
{

    PKEXCEPTION_FRAME ExFrame;
    ULONG InitialStack;
    PKTRAP_FRAME TrFrame;
    PKSWAP_FRAME SwFrame;
    PSTACK_FRAME_HEADER StkFrame, ResumeFrame;

    InitialStack = (ULONG)Thread->InitialStack;

    //
    // If a context frame is specified, then initialize a trap frame and
    // an exception frame with the specified user mode context.
    //
    // The stack frame layout must match KEXCEPTION_STACK_FRAME (TF_BASE == 0x60,
    // with 10 additional parameter words between STACK_FRAME_HEADER and KTRAP_FRAME
    // for 17+ word system calls in XP SP1).
    //

    if (ARGUMENT_PRESENT(ContextRecord)) {
        ExFrame = (PKEXCEPTION_FRAME)(InitialStack - 8 -
                  sizeof(KEXCEPTION_FRAME));
        TrFrame = (PKTRAP_FRAME)((ULONG)ExFrame - sizeof(KTRAP_FRAME));
        StkFrame = (PSTACK_FRAME_HEADER)((ULONG)TrFrame - (10 * sizeof(ULONG)) -
                  sizeof(STACK_FRAME_HEADER));

        //
        // Zero the exception and trap frames and copy information from the
        // specified context frame to the trap and exception frames.
        //

        RtlZeroMemory((PVOID)ExFrame, sizeof(KEXCEPTION_FRAME));
        RtlZeroMemory((PVOID)TrFrame, sizeof(KTRAP_FRAME));
        KeContextToKframes(TrFrame, ExFrame,
                           ContextRecord,
                           ContextRecord->ContextFlags | CONTEXT_CONTROL,
                           UserMode);

        //
        // Set the saved previous processor mode in the trap frame and the
        // previous processor mode in the thread object to user mode.
        //

        TrFrame->PreviousMode = UserMode;
        Thread->PreviousMode = UserMode;

    } else {

        StkFrame = (PSTACK_FRAME_HEADER)((InitialStack -
                  sizeof(STACK_FRAME_HEADER)) & 0xfffffff0);
        ExFrame = NULL;
        TrFrame = NULL;

        //
        // Set the previous mode in thread object to kernel.
        //

        Thread->PreviousMode = KernelMode;
    }

    StkFrame->BackChain = (ULONG)0;

    //
    // Initialize the Swap Frame that swap context will use to
    // initiate execution of this thread.
    //

    SwFrame = (PKSWAP_FRAME)(((ULONG)StkFrame -
              sizeof(KSWAP_FRAME)) & 0xfffffff0);

    if (ExFrame == NULL) {
        SwFrame->ExceptionFrame.Gpr20 = (ULONG)ExFrame;
    } else {
        SwFrame->ExceptionFrame.Gpr20 = (ULONG)TrFrame;
    }

    SwFrame->ExceptionFrame.Gpr16 = (ULONG)ContextRecord;
    SwFrame->ExceptionFrame.Gpr17 = (ULONG)StartContext;
    SwFrame->ExceptionFrame.Gpr18 = (ULONG)StartRoutine;

    //
    // Pass the actual entry point addresses rather than the function
    // descriptor's address.
    //

    SwFrame->ExceptionFrame.Gpr19 = *(ULONG *)SystemRoutine;

    SwFrame->SwapReturn = *(ULONG *)KiThreadStartup;
    SwFrame->ConditionRegister = 0;

    //
    // Buy a stack frame so we have the stack frame that will be
    // current when SwapContext is running when we resume this
    // thread.
    //

    ResumeFrame = ((PSTACK_FRAME_HEADER)SwFrame) - 1;
    ResumeFrame->BackChain = (ULONG)StkFrame;

    //
    // Set the initial kernel stack pointer.
    //

    Thread->KernelStack = (PVOID)ResumeFrame;
    ASSERT(!((ULONG)ResumeFrame & 0x7));
    return;
}

BOOLEAN
KeSetAutoAlignmentProcess (
    IN PKPROCESS Process,
    IN BOOLEAN Enable
    )
{

    KIRQL OldIrql;
    BOOLEAN Previous;

    ASSERT_PROCESS(Process);

    KiLockDispatcherDatabase(&OldIrql);

    Previous = Process->AutoAlignment;
    Process->AutoAlignment = Enable;

    KiUnlockDispatcherDatabase(OldIrql);
    return Previous;
}

BOOLEAN
KeSetAutoAlignmentThread (
    IN PKTHREAD Thread,
    IN BOOLEAN Enable
    )
{

    KIRQL OldIrql;
    BOOLEAN Previous;

    ASSERT_THREAD(Thread);

    KiLockDispatcherDatabase(&OldIrql);

    Previous = Thread->AutoAlignment;
    Thread->AutoAlignment = Enable;

    KiUnlockDispatcherDatabase(OldIrql);
    return Previous;
}
