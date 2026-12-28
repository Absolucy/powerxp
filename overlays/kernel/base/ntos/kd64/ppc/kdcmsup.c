/*++

Module Name:

    kdcmsup.c

Abstract:

    PowerPC performance counter helper for the kernel debugger.

Environment:

    Kernel mode.

--*/

#include "kdp.h"

LARGE_INTEGER
KdpQueryPerformanceCounter (
    IN PKTRAP_FRAME TrapFrame
    )
{
    UNREFERENCED_PARAMETER(TrapFrame);

    return KeQueryPerformanceCounter(0);
}
