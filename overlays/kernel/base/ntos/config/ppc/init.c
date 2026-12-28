/*++

Module Name:

    init.c

Abstract:

    PowerPC machine-dependent registry configuration initialization.
    ARC firmware supplies the hardware configuration tree on PowerPC.

Environment:

    Kernel mode.

--*/

#include "cmp.h"

#ifdef ALLOC_PRAGMA
#pragma alloc_text(INIT, CmpInitializeMachineDependentConfiguration)
#endif

NTSTATUS
CmpInitializeMachineDependentConfiguration (
    IN PLOADER_PARAMETER_BLOCK LoaderBlock
    )
{
    UNREFERENCED_PARAMETER(LoaderBlock);

    return STATUS_SUCCESS;
}
