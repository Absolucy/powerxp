/*
 * PowerPC dirty-bit fault handler for uniprocessor builds.
 * MP builds use the shared MiSetDirtyBit in base/ntos/mm/wrtfault.c.
 */

#include "mi.h"

#if defined(NT_UP)

VOID
MiSetDirtyBit(
    IN PVOID FaultingAddress,
    IN PMMPTE PointerPte,
    IN ULONG PfnHeld
    )
{
    MMPTE TempPte;
    PFN_NUMBER PageFrameIndex;
    PMMPFN Pfn1;

    PageFrameIndex = MI_GET_PAGE_FRAME_FROM_PTE(PointerPte);
    Pfn1 = MI_PFN_ELEMENT(PageFrameIndex);

    TempPte = *PointerPte;
    MI_SET_PTE_DIRTY(TempPte);
    MI_SET_ACCESSED_IN_PTE(&TempPte, 1);
    MI_WRITE_VALID_PTE_NEW_PROTECTION(PointerPte, TempPte);

    if (PfnHeld) {
        if ((Pfn1->OriginalPte.u.Soft.Prototype == 0) &&
            (Pfn1->u3.e1.WriteInProgress == 0)) {
            MiReleasePageFileSpace(Pfn1->OriginalPte);
            Pfn1->OriginalPte.u.Soft.PageFileHigh = 0;
        }

        MI_SET_MODIFIED(Pfn1, 1, 0x17);
    }

    KeFillEntryTb((PHARDWARE_PTE)PointerPte, FaultingAddress, TRUE);
}

#endif
