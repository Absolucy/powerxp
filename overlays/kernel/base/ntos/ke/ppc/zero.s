//++
//
// Module Name:
//
//    zero.s
//
// Abstract:
//
//    This module implements KeZeroPage for Windows XP (NT 5.1) on PowerPC.
//    Unlike NT 4.0 (which passed a physical PFN), NT 5.1 passes a mapped
//    virtual page base address.
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

//++
//
// VOID
// KeZeroPage (
//    IN PVOID PageBase
//    )
//
// Routine Description:
//
//    This function zeros a single PAGE_SIZE (4096-byte) page at the
//    specified virtual address. Plain integer stores are used rather than
//    dcbz so the routine is safe on any PowerPC model and cache policy.
//
// Arguments:
//
//    PageBase (r.3) - Supplies the page-aligned virtual address to zero.
//
// Return Value:
//
//    None.
//
//--

        LEAF_ENTRY(KeZeroPage)

        li      r.0, 0
        li      r.4, PAGE_SIZE / 32             // 128 iterations x 32 bytes
        mtctr   r.4

kzp_loop:
        stw     r.0, 0(r.3)
        stw     r.0, 4(r.3)
        stw     r.0, 8(r.3)
        stw     r.0, 12(r.3)
        stw     r.0, 16(r.3)
        stw     r.0, 20(r.3)
        stw     r.0, 24(r.3)
        stw     r.0, 28(r.3)
        addi    r.3, r.3, 32
        bdnz    kzp_loop

        LEAF_EXIT(KeZeroPage)
