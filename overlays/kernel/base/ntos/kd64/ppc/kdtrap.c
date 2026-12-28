/*++

Module Name:

    kdtrap.c

Abstract:

    PowerPC target-side trap dispatch for the KD64 kernel debugger.

Environment:

    Kernel mode.

--*/

#include "kdp.h"

#define BREAKPOINT_CODE_MASK 0xFFFFUL

#ifdef ALLOC_PRAGMA
#pragma alloc_text(PAGEKD, KdpTrap)
#pragma alloc_text(PAGEKD, KdIsThisAKdTrap)
#endif

BOOLEAN
KdpTrap (
    IN PKTRAP_FRAME TrapFrame,
    IN PKEXCEPTION_FRAME ExceptionFrame,
    IN PEXCEPTION_RECORD ExceptionRecord,
    IN PCONTEXT ContextRecord,
    IN KPROCESSOR_MODE PreviousMode,
    IN BOOLEAN SecondChance
    )
{
    BOOLEAN Completion = FALSE;
    BOOLEAN UnloadSymbols = FALSE;
    ULONG BreakpointCode;
    ULONG OldIar;

    if ((ExceptionRecord->ExceptionCode == STATUS_BREAKPOINT) &&
        (ExceptionRecord->NumberParameters > 0)) {

        BreakpointCode = (ULONG)(ExceptionRecord->ExceptionInformation[0] & BREAKPOINT_CODE_MASK);

        switch (BreakpointCode) {

            //
            // DebugPrint convention on PowerPC:
            //   Gpr3 - Output string buffer pointer
            //   Gpr4 - Output string length
            //   Gpr5 - ComponentId
            //   Gpr6 - Output filter level
            //
        case DEBUG_PRINT_BREAKPOINT:
            ContextRecord->Iar += 4;
            ContextRecord->Gpr3 = KdpPrint((ULONG)ContextRecord->Gpr5,
                                           (ULONG)ContextRecord->Gpr6,
                                           (PCHAR)ContextRecord->Gpr3,
                                           (USHORT)ContextRecord->Gpr4,
                                           PreviousMode,
                                           TrapFrame,
                                           ExceptionFrame,
                                           &Completion);
            return Completion;

            //
            // DebugPrompt convention on PowerPC:
            //   Gpr3 - Output prompt buffer pointer
            //   Gpr4 - Output prompt length
            //   Gpr5 - Input reply buffer pointer
            //   Gpr6 - Input reply maximum length
            //
        case DEBUG_PROMPT_BREAKPOINT:
            ContextRecord->Iar += 4;
            ContextRecord->Gpr3 = KdpPrompt((PCHAR)ContextRecord->Gpr3,
                                            (USHORT)ContextRecord->Gpr4,
                                            (PCHAR)ContextRecord->Gpr5,
                                            (USHORT)ContextRecord->Gpr6,
                                            PreviousMode,
                                            TrapFrame,
                                            ExceptionFrame);
            return TRUE;

        case DEBUG_UNLOAD_SYMBOLS_BREAKPOINT:
            UnloadSymbols = TRUE;
            // fall through

        case DEBUG_LOAD_SYMBOLS_BREAKPOINT:
            OldIar = ContextRecord->Iar;
            KdpSymbol((PSTRING)ContextRecord->Gpr3,
                      (PKD_SYMBOLS_INFO)ContextRecord->Gpr4,
                      UnloadSymbols,
                      PreviousMode,
                      ContextRecord,
                      TrapFrame,
                      ExceptionFrame);
            if (ContextRecord->Iar == OldIar) {
                ContextRecord->Iar += 4;
            }
            return TRUE;

        case DEBUG_COMMAND_STRING_BREAKPOINT:
            OldIar = ContextRecord->Iar;
            KdpCommandString((PSTRING)ContextRecord->Gpr3,
                             (PSTRING)ContextRecord->Gpr4,
                             PreviousMode,
                             ContextRecord,
                             TrapFrame,
                             ExceptionFrame);
            if (ContextRecord->Iar == OldIar) {
                ContextRecord->Iar += 4;
            }
            return TRUE;

        default:
            break;
        }
    }

    return KdpReport(TrapFrame,
                     ExceptionFrame,
                     ExceptionRecord,
                     ContextRecord,
                     PreviousMode,
                     SecondChance);
}

BOOLEAN
KdIsThisAKdTrap (
    IN PEXCEPTION_RECORD ExceptionRecord,
    IN PCONTEXT ContextRecord,
    IN KPROCESSOR_MODE PreviousMode
    )
{
    ULONG BreakpointCode;

    if (ContextRecord->Dr6 != 0) {
        if ((PreviousMode == KernelMode) ||
            (KeGetCurrentThread()->DebugActive == 0)) {
            return TRUE;
        }
        return FALSE;
    }

    if (ExceptionRecord->ExceptionCode == STATUS_SINGLE_STEP) {
#if DEVL
        return TRUE;
#else
        return (PreviousMode == KernelMode);
#endif
    }

    if ((ExceptionRecord->ExceptionCode != STATUS_BREAKPOINT) ||
        (ExceptionRecord->NumberParameters == 0)) {
        return FALSE;
    }

    BreakpointCode = (ULONG)(ExceptionRecord->ExceptionInformation[0] & BREAKPOINT_CODE_MASK);

    switch (BreakpointCode) {
    case BREAKIN_BREAKPOINT:
    case KERNEL_BREAKPOINT:
    case SINGLE_STEP_BREAKPOINT:
    case DEBUG_STOP_BREAKPOINT:
#if DEVL
        return TRUE;
#else
        return (PreviousMode == KernelMode);
#endif

    case DEBUG_PRINT_BREAKPOINT:
    case DEBUG_PROMPT_BREAKPOINT:
        return TRUE;

    case DEBUG_LOAD_SYMBOLS_BREAKPOINT:
    case DEBUG_UNLOAD_SYMBOLS_BREAKPOINT:
    case DEBUG_COMMAND_STRING_BREAKPOINT:
        return (PreviousMode == KernelMode);

    default:
        return FALSE;
    }
}

BOOLEAN
KdpStub (
    IN PKTRAP_FRAME TrapFrame,
    IN PKEXCEPTION_FRAME ExceptionFrame,
    IN PEXCEPTION_RECORD ExceptionRecord,
    IN PCONTEXT ContextRecord,
    IN KPROCESSOR_MODE PreviousMode,
    IN BOOLEAN SecondChance
    )
{
    ULONG BreakpointCode;

    UNREFERENCED_PARAMETER(TrapFrame);
    UNREFERENCED_PARAMETER(ExceptionFrame);
    UNREFERENCED_PARAMETER(PreviousMode);
    UNREFERENCED_PARAMETER(SecondChance);

    if ((ExceptionRecord->ExceptionCode != STATUS_BREAKPOINT) ||
        (ExceptionRecord->NumberParameters == 0)) {
        return FALSE;
    }

    BreakpointCode = (ULONG)(ExceptionRecord->ExceptionInformation[0] & BREAKPOINT_CODE_MASK);

    if ((BreakpointCode == DEBUG_PRINT_BREAKPOINT) ||
        (BreakpointCode == DEBUG_LOAD_SYMBOLS_BREAKPOINT) ||
        (BreakpointCode == DEBUG_UNLOAD_SYMBOLS_BREAKPOINT) ||
        (BreakpointCode == DEBUG_COMMAND_STRING_BREAKPOINT)) {
        ContextRecord->Iar += 4;
        return TRUE;
    }

    return FALSE;
}
