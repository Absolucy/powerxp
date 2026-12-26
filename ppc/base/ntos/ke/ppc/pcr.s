//++
//
// Module Name:
//
//    pcr.s
//
// Abstract:
//
//    This module implements routines for accessing PCR and PRCB fields.
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

//++
//
// BOOLEAN
// KeIsExecutingDpc (
//    VOID
//    )
//
// Routine Description:
//
//    This function returns the DPC Active flag on the current processor.
//
// Arguments:
//
//    None.
//
// Return Value:
//
//    TRUE if a DPC routine is currently running on this processor, else FALSE.
//
//--

        LEAF_ENTRY(KeIsExecutingDpc)

#if !defined(NT_UP)
        DISABLE_INTERRUPTS(r.9, r.8)
#endif

        lwz     r.4, KiPcr+PcPrcb(r.0)          // get PRCB address
        li      r.3, FALSE                      // assume DPC not active
        lwz     r.4, PbDpcRoutineActive(r.4)    // get DPC active indicator
        cmpwi   r.4, 0                          // DPC active?
        beq     kied10                          // branch if not
        li      r.3, TRUE                       // indicate DPC active
kied10:

#if !defined(NT_UP)
        ENABLE_INTERRUPTS(r.9)
#endif

        LEAF_EXIT(KeIsExecutingDpc)

//++
//
// PKPRCB
// KeGetCurrentPrcb (
//    VOID
//    )
//
// Routine Description:
//
//    This function returns the address of the current processor's PRCB.
//
// Arguments:
//
//    None.
//
// Return Value:
//
//    Address of current KPRCB.
//
//--

        LEAF_ENTRY(KeGetCurrentPrcb)

        lwz     r.3, KiPcr+PcPrcb(r.0)

        LEAF_EXIT(KeGetCurrentPrcb)
