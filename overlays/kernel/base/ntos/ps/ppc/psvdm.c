/*++

Module Name:

    psvdm.c

Abstract:

    PowerPC stubs for VDM and I/O port handler support.

Environment:

    Kernel mode.

--*/

#include "psp.h"

NTSTATUS
PspSetProcessIoHandlers (
    IN PEPROCESS Process,
    IN PVOID IoHandlerInformation,
    IN ULONG IoHandlerLength
    )
{
    UNREFERENCED_PARAMETER(Process);
    UNREFERENCED_PARAMETER(IoHandlerInformation);
    UNREFERENCED_PARAMETER(IoHandlerLength);
    return STATUS_NOT_IMPLEMENTED;
}

VOID
PspDeleteIoHandlers (
    IN PEPROCESS Process
    )
{
    UNREFERENCED_PARAMETER(Process);
}

VOID
PspDeleteVdmObjects (
    IN PEPROCESS Process
    )
{
    UNREFERENCED_PARAMETER(Process);
}
