/*++

Module Name:

    getcalr.c

Abstract:

    Caller address lookup, frame chain walking, and stack backtrace capture
    for Windows NT 5.1 (PowerPC).

Environment:

    Any mode.

--*/

#include "ntrtlp.h"

#undef RtlGetCallersAddress

static ULONG
RtlpWalkFrameChainExceptionFilter (
    IN ULONG ExceptionCode,
    IN PVOID ExceptionRecord
    )
{
    UNREFERENCED_PARAMETER(ExceptionCode);
    UNREFERENCED_PARAMETER(ExceptionRecord);

    return EXCEPTION_EXECUTE_HANDLER;
}

VOID
RtlGetCallersAddress (
    OUT PVOID *CallersPc,
    OUT PVOID *CallersCallersPc
    )
{
    CONTEXT ContextRecord;
    ULONG EstablisherFrame;
    PRUNTIME_FUNCTION FunctionEntry;
    BOOLEAN InFunction;
    ULONG NextPc;
    ULONG_PTR HighLimit;
    ULONG_PTR LowLimit;

    *CallersPc = NULL;
    *CallersCallersPc = NULL;

    RtlCaptureContext(&ContextRecord);
    NextPc = ContextRecord.Lr;

    RtlpGetStackLimits(&LowLimit, &HighLimit);

    //
    // Unwind out of RtlGetCallersAddress to its caller (C).
    //

    FunctionEntry = RtlLookupFunctionEntry(NextPc);
    if (FunctionEntry != NULL) {
        NextPc = RtlVirtualUnwind(NextPc,
                                  FunctionEntry,
                                  &ContextRecord,
                                  &InFunction,
                                  &EstablisherFrame,
                                  NULL,
                                  0,
                                  0xffffffff);

        //
        // Unwind to the caller of the caller (B).
        //

        FunctionEntry = RtlLookupFunctionEntry(NextPc);
        if (FunctionEntry != NULL && ContextRecord.Gpr1 < (ULONG)HighLimit) {
            NextPc = RtlVirtualUnwind(NextPc,
                                      FunctionEntry,
                                      &ContextRecord,
                                      &InFunction,
                                      &EstablisherFrame,
                                      NULL,
                                      0,
                                      0xffffffff);

            *CallersPc = (PVOID)(ULONG_PTR)NextPc;

            //
            // Unwind to the caller of the caller of the caller (A).
            //

            FunctionEntry = RtlLookupFunctionEntry(NextPc);
            if (FunctionEntry != NULL && ContextRecord.Gpr1 < (ULONG)HighLimit) {
                NextPc = RtlVirtualUnwind(NextPc,
                                          FunctionEntry,
                                          &ContextRecord,
                                          &InFunction,
                                          &EstablisherFrame,
                                          NULL,
                                          0,
                                          0xffffffff);

                *CallersCallersPc = (PVOID)(ULONG_PTR)NextPc;
            }
        }
    }
}

ULONG
RtlWalkFrameChain (
    OUT PVOID *Callers,
    IN ULONG Count,
    IN ULONG Flags
    )
{
    CONTEXT ContextRecord;
    ULONG EstablisherFrame;
    PRUNTIME_FUNCTION FunctionEntry;
    BOOLEAN InFunction;
    ULONG ControlPc;
    ULONG NextPc;
    ULONG PrevSp;
    ULONG_PTR HighLimit;
    ULONG_PTR LowLimit;
    ULONG CallersFound;

    UNREFERENCED_PARAMETER(Flags);

#ifdef NTOS_KERNEL_RUNTIME
    //
    // Avoid touching pageable image .pdata sections above PASSIVE_LEVEL.
    //

    if (KeGetCurrentIrql() > PASSIVE_LEVEL) {
        return 0;
    }
#endif

    CallersFound = 0;
    RtlZeroMemory(Callers, Count * sizeof(PVOID));

    RtlCaptureContext(&ContextRecord);
    NextPc = ContextRecord.Lr;

    RtlpGetStackLimits(&LowLimit, &HighLimit);

    try {
        while (CallersFound < Count) {
            ControlPc = NextPc;
            PrevSp = ContextRecord.Gpr1;

            if (ControlPc == 0) {
                break;
            }

#ifdef NTOS_KERNEL_RUNTIME
            if (MmIsSessionAddress((PVOID)(ULONG_PTR)ControlPc) &&
                MmGetSessionId(PsGetCurrentProcess()) == 0) {
                break;
            }
#endif

            if ((ULONG_PTR)PrevSp >= HighLimit || (ULONG_PTR)PrevSp <= LowLimit) {
                break;
            }

            FunctionEntry = RtlLookupFunctionEntry(ControlPc);
            if (FunctionEntry == NULL) {
                break;
            }

            NextPc = RtlVirtualUnwind(ControlPc,
                                      FunctionEntry,
                                      &ContextRecord,
                                      &InFunction,
                                      &EstablisherFrame,
                                      NULL,
                                      (ULONG)LowLimit,
                                      (ULONG)HighLimit);

            if (NextPc == 0 || (NextPc == ControlPc && ContextRecord.Gpr1 == PrevSp)) {
                break;
            }

            Callers[CallersFound] = (PVOID)(ULONG_PTR)NextPc;
            CallersFound += 1;
        }
    } except (RtlpWalkFrameChainExceptionFilter(GetExceptionCode(), GetExceptionInformation())) {
        CallersFound = 0;
    }

    return CallersFound;
}

USHORT
RtlCaptureStackBackTrace (
    IN ULONG FramesToSkip,
    IN ULONG FramesToCapture,
    OUT PVOID *BackTrace,
    OUT PULONG BackTraceHash OPTIONAL
    )
{
    PVOID Trace[2 * MAX_STACK_DEPTH];
    ULONG FramesFound;
    ULONG HashValue;
    ULONG Index;

    //
    // Skip RtlWalkFrameChain itself in addition to caller-requested frames.
    //

    FramesToSkip += 1;

    if (FramesToCapture + FramesToSkip >= 2 * MAX_STACK_DEPTH) {
        return 0;
    }

    FramesFound = RtlWalkFrameChain(Trace, FramesToCapture + FramesToSkip, 0);
    if (FramesFound <= FramesToSkip) {
        return 0;
    }

    HashValue = 0;
    for (Index = 0; Index < FramesToCapture; Index += 1) {
        if (FramesToSkip + Index >= FramesFound) {
            break;
        }

        BackTrace[Index] = Trace[FramesToSkip + Index];
        HashValue += PtrToUlong(BackTrace[Index]);
    }

    if (BackTraceHash != NULL) {
        *BackTraceHash = HashValue;
    }

    return (USHORT)Index;
}
