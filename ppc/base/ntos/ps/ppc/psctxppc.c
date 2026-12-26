/*++

Module Name:

    psctxppc.c

Abstract:

    This module implements PowerPC routines to get and set thread context.

Environment:

    Kernel mode.

--*/

#include "psp.h"

extern ULONG KiBreakPoints;

VOID
PspGetContext (
    IN PKTRAP_FRAME TrapFrame,
    IN PKNONVOLATILE_CONTEXT_POINTERS ContextPointers,
    IN OUT PCONTEXT ContextRecord
    )
{
    if ((ContextRecord->ContextFlags & CONTEXT_CONTROL) == CONTEXT_CONTROL) {
        ContextRecord->Msr = TrapFrame->Msr;
        ContextRecord->Iar = TrapFrame->Iar;
        ContextRecord->Lr  = TrapFrame->Lr;
        ContextRecord->Ctr = TrapFrame->Ctr;
    }

    if ((ContextRecord->ContextFlags & CONTEXT_INTEGER) == CONTEXT_INTEGER) {
        RtlMoveMemory(&ContextRecord->Gpr0, &TrapFrame->Gpr0, sizeof(ULONG) * 13);

        ContextRecord->Gpr13 = *ContextPointers->IntegerContext[13];
        ContextRecord->Gpr14 = *ContextPointers->IntegerContext[14];
        ContextRecord->Gpr15 = *ContextPointers->IntegerContext[15];
        ContextRecord->Gpr16 = *ContextPointers->IntegerContext[16];
        ContextRecord->Gpr17 = *ContextPointers->IntegerContext[17];
        ContextRecord->Gpr18 = *ContextPointers->IntegerContext[18];
        ContextRecord->Gpr19 = *ContextPointers->IntegerContext[19];
        ContextRecord->Gpr20 = *ContextPointers->IntegerContext[20];
        ContextRecord->Gpr21 = *ContextPointers->IntegerContext[21];
        ContextRecord->Gpr22 = *ContextPointers->IntegerContext[22];
        ContextRecord->Gpr23 = *ContextPointers->IntegerContext[23];
        ContextRecord->Gpr24 = *ContextPointers->IntegerContext[24];
        ContextRecord->Gpr25 = *ContextPointers->IntegerContext[25];
        ContextRecord->Gpr26 = *ContextPointers->IntegerContext[26];
        ContextRecord->Gpr27 = *ContextPointers->IntegerContext[27];
        ContextRecord->Gpr28 = *ContextPointers->IntegerContext[28];
        ContextRecord->Gpr29 = *ContextPointers->IntegerContext[29];
        ContextRecord->Gpr30 = *ContextPointers->IntegerContext[30];
        ContextRecord->Gpr31 = *ContextPointers->IntegerContext[31];

        ContextRecord->Cr  = TrapFrame->Cr;
        ContextRecord->Xer = TrapFrame->Xer;
    }

    if ((ContextRecord->ContextFlags & CONTEXT_FLOATING_POINT) == CONTEXT_FLOATING_POINT) {
        RtlMoveMemory(&ContextRecord->Fpr0, &TrapFrame->Fpr0, sizeof(DOUBLE) * 14);

        ContextRecord->Fpr14 = *ContextPointers->FloatingContext[14];
        ContextRecord->Fpr15 = *ContextPointers->FloatingContext[15];
        ContextRecord->Fpr16 = *ContextPointers->FloatingContext[16];
        ContextRecord->Fpr17 = *ContextPointers->FloatingContext[17];
        ContextRecord->Fpr18 = *ContextPointers->FloatingContext[18];
        ContextRecord->Fpr19 = *ContextPointers->FloatingContext[19];
        ContextRecord->Fpr20 = *ContextPointers->FloatingContext[20];
        ContextRecord->Fpr21 = *ContextPointers->FloatingContext[21];
        ContextRecord->Fpr22 = *ContextPointers->FloatingContext[22];
        ContextRecord->Fpr23 = *ContextPointers->FloatingContext[23];
        ContextRecord->Fpr24 = *ContextPointers->FloatingContext[24];
        ContextRecord->Fpr25 = *ContextPointers->FloatingContext[25];
        ContextRecord->Fpr26 = *ContextPointers->FloatingContext[26];
        ContextRecord->Fpr27 = *ContextPointers->FloatingContext[27];
        ContextRecord->Fpr28 = *ContextPointers->FloatingContext[28];
        ContextRecord->Fpr29 = *ContextPointers->FloatingContext[29];
        ContextRecord->Fpr30 = *ContextPointers->FloatingContext[30];
        ContextRecord->Fpr31 = *ContextPointers->FloatingContext[31];

        ContextRecord->Fpscr = TrapFrame->Fpscr;
    }

    if ((ContextRecord->ContextFlags & CONTEXT_DEBUG_REGISTERS) == CONTEXT_DEBUG_REGISTERS) {
        ContextRecord->Dr0 = TrapFrame->Dr0;
        ContextRecord->Dr1 = TrapFrame->Dr1;
        ContextRecord->Dr2 = TrapFrame->Dr2;
        ContextRecord->Dr3 = TrapFrame->Dr3;
        ContextRecord->Dr4 = 0;
        ContextRecord->Dr5 = 0;
        ContextRecord->Dr6 = TrapFrame->Dr6;

        // Clear Dr7 for non-active user frames so a later SetContext won't arm garbage DRs.
        if ((TrapFrame->PreviousMode != KernelMode) &&
            (KeGetCurrentThread()->DebugActive)) {
            ContextRecord->Dr7 = TrapFrame->Dr7;
            ContextRecord->Dr6 |= KiBreakPoints;
        } else {
            ContextRecord->Dr7 = 0;
            ContextRecord->Dr6 = KiBreakPoints;
        }
    }
}

VOID
PspSetContext (
    IN OUT PKTRAP_FRAME TrapFrame,
    IN PKNONVOLATILE_CONTEXT_POINTERS ContextPointers,
    IN PCONTEXT ContextRecord,
    IN KPROCESSOR_MODE ProcessorMode
    )
{
    if ((ContextRecord->ContextFlags & CONTEXT_CONTROL) == CONTEXT_CONTROL) {
        TrapFrame->Lr  = ContextRecord->Lr;
        TrapFrame->Ctr = ContextRecord->Ctr;
        TrapFrame->Msr = SANITIZE_MSR(ContextRecord->Msr, ProcessorMode);

        // Remote thread creation passes a function descriptor in Iar with Gpr2 == 0.
        if (((ContextRecord->ContextFlags & CONTEXT_INTEGER) == CONTEXT_INTEGER) &&
            (ContextRecord->Gpr2 == 0)) {
            try {
                PULONG FuncDesc = (PULONG)ContextRecord->Iar;
                ProbeForRead(FuncDesc, sizeof(ULONG) * 2, sizeof(ULONG));
                TrapFrame->Iar = FuncDesc[0];
                ContextRecord->Iar += sizeof(ULONG);
                ContextRecord->Gpr2 = FuncDesc[1];
            } except(EXCEPTION_EXECUTE_HANDLER) {
                TrapFrame->Iar = ContextRecord->Iar;
                return;
            }
        } else {
            TrapFrame->Iar = ContextRecord->Iar;
        }
    }

    if ((ContextRecord->ContextFlags & CONTEXT_INTEGER) == CONTEXT_INTEGER) {
        RtlMoveMemory(&TrapFrame->Gpr0, &ContextRecord->Gpr0, sizeof(ULONG) * 13);

        *ContextPointers->IntegerContext[13] = ContextRecord->Gpr13;
        *ContextPointers->IntegerContext[14] = ContextRecord->Gpr14;
        *ContextPointers->IntegerContext[15] = ContextRecord->Gpr15;
        *ContextPointers->IntegerContext[16] = ContextRecord->Gpr16;
        *ContextPointers->IntegerContext[17] = ContextRecord->Gpr17;
        *ContextPointers->IntegerContext[18] = ContextRecord->Gpr18;
        *ContextPointers->IntegerContext[19] = ContextRecord->Gpr19;
        *ContextPointers->IntegerContext[20] = ContextRecord->Gpr20;
        *ContextPointers->IntegerContext[21] = ContextRecord->Gpr21;
        *ContextPointers->IntegerContext[22] = ContextRecord->Gpr22;
        *ContextPointers->IntegerContext[23] = ContextRecord->Gpr23;
        *ContextPointers->IntegerContext[24] = ContextRecord->Gpr24;
        *ContextPointers->IntegerContext[25] = ContextRecord->Gpr25;
        *ContextPointers->IntegerContext[26] = ContextRecord->Gpr26;
        *ContextPointers->IntegerContext[27] = ContextRecord->Gpr27;
        *ContextPointers->IntegerContext[28] = ContextRecord->Gpr28;
        *ContextPointers->IntegerContext[29] = ContextRecord->Gpr29;
        *ContextPointers->IntegerContext[30] = ContextRecord->Gpr30;
        *ContextPointers->IntegerContext[31] = ContextRecord->Gpr31;

        TrapFrame->Cr  = ContextRecord->Cr;
        TrapFrame->Xer = ContextRecord->Xer;
    }

    if ((ContextRecord->ContextFlags & CONTEXT_FLOATING_POINT) == CONTEXT_FLOATING_POINT) {
        RtlMoveMemory(&TrapFrame->Fpr0, &ContextRecord->Fpr0, sizeof(DOUBLE) * 14);

        *ContextPointers->FloatingContext[14] = ContextRecord->Fpr14;
        *ContextPointers->FloatingContext[15] = ContextRecord->Fpr15;
        *ContextPointers->FloatingContext[16] = ContextRecord->Fpr16;
        *ContextPointers->FloatingContext[17] = ContextRecord->Fpr17;
        *ContextPointers->FloatingContext[18] = ContextRecord->Fpr18;
        *ContextPointers->FloatingContext[19] = ContextRecord->Fpr19;
        *ContextPointers->FloatingContext[20] = ContextRecord->Fpr20;
        *ContextPointers->FloatingContext[21] = ContextRecord->Fpr21;
        *ContextPointers->FloatingContext[22] = ContextRecord->Fpr22;
        *ContextPointers->FloatingContext[23] = ContextRecord->Fpr23;
        *ContextPointers->FloatingContext[24] = ContextRecord->Fpr24;
        *ContextPointers->FloatingContext[25] = ContextRecord->Fpr25;
        *ContextPointers->FloatingContext[26] = ContextRecord->Fpr26;
        *ContextPointers->FloatingContext[27] = ContextRecord->Fpr27;
        *ContextPointers->FloatingContext[28] = ContextRecord->Fpr28;
        *ContextPointers->FloatingContext[29] = ContextRecord->Fpr29;
        *ContextPointers->FloatingContext[30] = ContextRecord->Fpr30;
        *ContextPointers->FloatingContext[31] = ContextRecord->Fpr31;

        TrapFrame->Fpscr = SANITIZE_FPSCR(ContextRecord->Fpscr, ProcessorMode);
    }

    if ((ContextRecord->ContextFlags & CONTEXT_DEBUG_REGISTERS) == CONTEXT_DEBUG_REGISTERS) {
        TrapFrame->Dr0 = SANITIZE_DRADDR(ContextRecord->Dr0, ProcessorMode);
        TrapFrame->Dr1 = SANITIZE_DRADDR(ContextRecord->Dr1, ProcessorMode);
        TrapFrame->Dr2 = SANITIZE_DRADDR(ContextRecord->Dr2, ProcessorMode);
        TrapFrame->Dr3 = SANITIZE_DRADDR(ContextRecord->Dr3, ProcessorMode);
        TrapFrame->Dr6 = SANITIZE_DR6(ContextRecord->Dr6, ProcessorMode);
        TrapFrame->Dr7 = SANITIZE_DR7(ContextRecord->Dr7, ProcessorMode);

        if (ProcessorMode != KernelMode) {
            KeGetPcr()->DebugActive = KeGetCurrentThread()->DebugActive =
                (UCHAR)(TrapFrame->Dr7 & DR7_ACTIVE);
        }
    }
}

VOID
PspGetSetContextApc (
    IN PKAPC Apc,
    IN PKNORMAL_ROUTINE *NormalRoutine,
    IN PVOID *NormalContext,
    IN PVOID *SystemArgument1,
    IN PVOID *SystemArgument2
    )
{
    PGETSETCONTEXT ContextBlock;
    KNONVOLATILE_CONTEXT_POINTERS ContextPointers;
    CONTEXT ContextRecord;
    ULONG ControlPc;
    ULONG EstablisherFrame;
    PRUNTIME_FUNCTION FunctionEntry;
    BOOLEAN InFunction;
    PETHREAD Thread;
    PKTRAP_FRAME TrapFrame;

    UNREFERENCED_PARAMETER(NormalRoutine);
    UNREFERENCED_PARAMETER(NormalContext);
    UNREFERENCED_PARAMETER(SystemArgument1);
    UNREFERENCED_PARAMETER(SystemArgument2);

    ContextBlock = CONTAINING_RECORD(Apc, GETSETCONTEXT, Apc);
    Thread = PsGetCurrentThread();

    TrapFrame = NULL;
    if (ContextBlock->Mode == KernelMode) {
        TrapFrame = Thread->Tcb.TrapFrame;
    }

    if (TrapFrame == NULL) {
        TrapFrame = (PKTRAP_FRAME)((ULONG_PTR)Thread->Tcb.InitialStack -
                                   (KTRAP_FRAME_LENGTH +
                                    sizeof(KEXCEPTION_FRAME) +
                                    (2 * sizeof(ULONG))));
    }

    RtlCaptureContext(&ContextRecord);
    ControlPc = ContextRecord.Lr;

    ContextPointers.IntegerContext[13] = &ContextRecord.Gpr13;
    ContextPointers.IntegerContext[14] = &ContextRecord.Gpr14;
    ContextPointers.IntegerContext[15] = &ContextRecord.Gpr15;
    ContextPointers.IntegerContext[16] = &ContextRecord.Gpr16;
    ContextPointers.IntegerContext[17] = &ContextRecord.Gpr17;
    ContextPointers.IntegerContext[18] = &ContextRecord.Gpr18;
    ContextPointers.IntegerContext[19] = &ContextRecord.Gpr19;
    ContextPointers.IntegerContext[20] = &ContextRecord.Gpr20;
    ContextPointers.IntegerContext[21] = &ContextRecord.Gpr21;
    ContextPointers.IntegerContext[22] = &ContextRecord.Gpr22;
    ContextPointers.IntegerContext[23] = &ContextRecord.Gpr23;
    ContextPointers.IntegerContext[24] = &ContextRecord.Gpr24;
    ContextPointers.IntegerContext[25] = &ContextRecord.Gpr25;
    ContextPointers.IntegerContext[26] = &ContextRecord.Gpr26;
    ContextPointers.IntegerContext[27] = &ContextRecord.Gpr27;
    ContextPointers.IntegerContext[28] = &ContextRecord.Gpr28;
    ContextPointers.IntegerContext[29] = &ContextRecord.Gpr29;
    ContextPointers.IntegerContext[30] = &ContextRecord.Gpr30;
    ContextPointers.IntegerContext[31] = &ContextRecord.Gpr31;

    ContextPointers.FloatingContext[14] = &ContextRecord.Fpr14;
    ContextPointers.FloatingContext[15] = &ContextRecord.Fpr15;
    ContextPointers.FloatingContext[16] = &ContextRecord.Fpr16;
    ContextPointers.FloatingContext[17] = &ContextRecord.Fpr17;
    ContextPointers.FloatingContext[18] = &ContextRecord.Fpr18;
    ContextPointers.FloatingContext[19] = &ContextRecord.Fpr19;
    ContextPointers.FloatingContext[20] = &ContextRecord.Fpr20;
    ContextPointers.FloatingContext[21] = &ContextRecord.Fpr21;
    ContextPointers.FloatingContext[22] = &ContextRecord.Fpr22;
    ContextPointers.FloatingContext[23] = &ContextRecord.Fpr23;
    ContextPointers.FloatingContext[24] = &ContextRecord.Fpr24;
    ContextPointers.FloatingContext[25] = &ContextRecord.Fpr25;
    ContextPointers.FloatingContext[26] = &ContextRecord.Fpr26;
    ContextPointers.FloatingContext[27] = &ContextRecord.Fpr27;
    ContextPointers.FloatingContext[28] = &ContextRecord.Fpr28;
    ContextPointers.FloatingContext[29] = &ContextRecord.Fpr29;
    ContextPointers.FloatingContext[30] = &ContextRecord.Fpr30;
    ContextPointers.FloatingContext[31] = &ContextRecord.Fpr31;

    do {
        FunctionEntry = RtlLookupFunctionEntry(ControlPc);
        ControlPc = RtlVirtualUnwind(ControlPc,
                                     FunctionEntry,
                                     &ContextRecord,
                                     &InFunction,
                                     &EstablisherFrame,
                                     &ContextPointers,
                                     (ULONG)Thread->Tcb.StackLimit,
                                     (ULONG)Thread->Tcb.InitialStack);
    } while ((ContextRecord.Gpr1 >= (ULONG)Thread->Tcb.StackLimit) &&
             (ContextRecord.Gpr1 < (ULONG)Thread->Tcb.InitialStack));

    if (Apc->SystemArgument1 != 0) {
        PspSetContext(TrapFrame,
                      &ContextPointers,
                      &ContextBlock->Context,
                      ContextBlock->Mode);
    } else {
        PspGetContext(TrapFrame,
                      &ContextPointers,
                      &ContextBlock->Context);
    }

    KeSetEvent(&ContextBlock->OperationComplete, 0, FALSE);
}
