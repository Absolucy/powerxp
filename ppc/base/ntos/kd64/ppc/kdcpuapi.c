/*++

Module Name:

    kdcpuapi.c

Abstract:

    PowerPC CPU-specific KD64 remote debug APIs.

Environment:

    Kernel mode.

--*/

#include "kdp.h"

#ifdef ALLOC_PRAGMA
#pragma alloc_text(PAGEKD, KdpSetContextState)
#pragma alloc_text(PAGEKD, KdpSetStateChange)
#pragma alloc_text(PAGEKD, KdpGetStateChange)
#pragma alloc_text(PAGEKD, KdpSysReadControlSpace)
#pragma alloc_text(PAGEKD, KdpSysWriteControlSpace)
#pragma alloc_text(PAGEKD, KdpSysReadIoSpace)
#pragma alloc_text(PAGEKD, KdpSysWriteIoSpace)
#pragma alloc_text(PAGEKD, KdpSysReadMsr)
#pragma alloc_text(PAGEKD, KdpSysWriteMsr)
#endif

VOID
KdpSetContextState (
    IN OUT PDBGKD_ANY_WAIT_STATE_CHANGE WaitStateChange,
    IN PCONTEXT ContextRecord
    )
{
    UNREFERENCED_PARAMETER(WaitStateChange);
    UNREFERENCED_PARAMETER(ContextRecord);
}

VOID
KdpSetStateChange (
    IN OUT PDBGKD_ANY_WAIT_STATE_CHANGE WaitStateChange,
    IN PEXCEPTION_RECORD ExceptionRecord,
    IN PCONTEXT ContextRecord,
    IN BOOLEAN SecondChance
    )
{
    UNREFERENCED_PARAMETER(WaitStateChange);
    UNREFERENCED_PARAMETER(ExceptionRecord);
    UNREFERENCED_PARAMETER(ContextRecord);
    UNREFERENCED_PARAMETER(SecondChance);
}

VOID
KdpGetStateChange (
    IN PDBGKD_MANIPULATE_STATE64 ManipulateState,
    IN PCONTEXT ContextRecord
    )
{
    UNREFERENCED_PARAMETER(ManipulateState);
    UNREFERENCED_PARAMETER(ContextRecord);
}

NTSTATUS
KdpSysReadControlSpace (
    ULONG Processor,
    ULONG64 Address,
    PVOID Buffer,
    ULONG Request,
    PULONG Actual
    )
{
    ULONG Length;
    ULONG Remaining;
    PVOID Pointer;
    PVOID Source;

    *Actual = 0;

    if ((Processor >= (ULONG)KeNumberProcessors) ||
        (KiProcessorBlock[Processor] == NULL)) {
        return STATUS_UNSUCCESSFUL;
    }

    if (Address == DEBUG_CONTROL_SPACE_PCR) {
        if (Processor == (ULONG)KeGetCurrentPrcb()->Number) {
            Pointer = (PVOID)PCR;
        } else {
            Pointer = (PVOID)(KSEG0_BASE | (KiProcessorBlock[Processor]->PcrPage << PAGE_SHIFT));
        }
        Source = &Pointer;
        Length = sizeof(Pointer);
        if (Length > Request) {
            Length = Request;
        }
        return KdpCopyToPtr(Buffer, Source, Length, Actual);
    }

    if (Address < sizeof(KPROCESSOR_STATE)) {
        Remaining = (ULONG)(sizeof(KPROCESSOR_STATE) - (ULONG)Address);
        Length = (Request < Remaining) ? Request : Remaining;
        Source = (PUCHAR)&KiProcessorBlock[Processor]->ProcessorState + (ULONG)Address;
        return KdpCopyToPtr(Buffer, Source, Length, Actual);
    }

    return STATUS_UNSUCCESSFUL;
}

NTSTATUS
KdpSysWriteControlSpace (
    ULONG Processor,
    ULONG64 Address,
    PVOID Buffer,
    ULONG Request,
    PULONG Actual
    )
{
    PVOID Dest;

    *Actual = 0;

    if ((Processor >= (ULONG)KeNumberProcessors) ||
        (KiProcessorBlock[Processor] == NULL)) {
        return STATUS_UNSUCCESSFUL;
    }

    if ((Address <= sizeof(KPROCESSOR_STATE)) &&
        (Request <= (sizeof(KPROCESSOR_STATE) - (ULONG)Address))) {
        Dest = (PUCHAR)&KiProcessorBlock[Processor]->ProcessorState + (ULONG)Address;
        return KdpCopyFromPtr(Dest, Buffer, Request, Actual);
    }

    return STATUS_UNSUCCESSFUL;
}

NTSTATUS
KdpSysReadIoSpace (
    INTERFACE_TYPE InterfaceType,
    ULONG BusNumber,
    ULONG AddressSpace,
    ULONG64 Address,
    PVOID Buffer,
    ULONG Request,
    PULONG Actual
    )
{
    NTSTATUS Status = STATUS_SUCCESS;

    *Actual = 0;

    if ((InterfaceType != Isa) || (BusNumber != 0) || (AddressSpace != 1)) {
        return STATUS_UNSUCCESSFUL;
    }

    switch (Request) {
    case 1:
        *(PUCHAR)Buffer = READ_PORT_UCHAR((PUCHAR)(ULONG_PTR)Address);
        *Actual = 1;
        break;

    case 2:
        if ((Address & 1) != 0) {
            Status = STATUS_DATATYPE_MISALIGNMENT;
        } else {
            *(PUSHORT)Buffer = READ_PORT_USHORT((PUSHORT)(ULONG_PTR)Address);
            *Actual = 2;
        }
        break;

    case 4:
        if ((Address & 3) != 0) {
            Status = STATUS_DATATYPE_MISALIGNMENT;
        } else {
            *(PULONG)Buffer = READ_PORT_ULONG((PULONG)(ULONG_PTR)Address);
            *Actual = 4;
        }
        break;

    default:
        Status = STATUS_INVALID_PARAMETER;
        break;
    }

    return Status;
}

NTSTATUS
KdpSysWriteIoSpace (
    INTERFACE_TYPE InterfaceType,
    ULONG BusNumber,
    ULONG AddressSpace,
    ULONG64 Address,
    PVOID Buffer,
    ULONG Request,
    PULONG Actual
    )
{
    NTSTATUS Status = STATUS_SUCCESS;

    *Actual = 0;

    if ((InterfaceType != Isa) || (BusNumber != 0) || (AddressSpace != 1)) {
        return STATUS_UNSUCCESSFUL;
    }

    switch (Request) {
    case 1:
        WRITE_PORT_UCHAR((PUCHAR)(ULONG_PTR)Address, *(PUCHAR)Buffer);
        *Actual = 1;
        break;

    case 2:
        if ((Address & 1) != 0) {
            Status = STATUS_DATATYPE_MISALIGNMENT;
        } else {
            WRITE_PORT_USHORT((PUSHORT)(ULONG_PTR)Address, *(PUSHORT)Buffer);
            *Actual = 2;
        }
        break;

    case 4:
        if ((Address & 3) != 0) {
            Status = STATUS_DATATYPE_MISALIGNMENT;
        } else {
            WRITE_PORT_ULONG((PULONG)(ULONG_PTR)Address, *(PULONG)Buffer);
            *Actual = 4;
        }
        break;

    default:
        Status = STATUS_INVALID_PARAMETER;
        break;
    }

    return Status;
}

NTSTATUS
KdpSysReadMsr (
    ULONG Msr,
    PULONG64 Data
    )
{
    UNREFERENCED_PARAMETER(Msr);

    *Data = 0;
    return STATUS_NOT_IMPLEMENTED;
}

NTSTATUS
KdpSysWriteMsr (
    ULONG Msr,
    PULONG64 Data
    )
{
    UNREFERENCED_PARAMETER(Msr);
    UNREFERENCED_PARAMETER(Data);

    return STATUS_NOT_IMPLEMENTED;
}
