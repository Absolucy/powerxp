/*
 * PowerPC machine-dependent memory management initialization for NT 5.1.
 */

#include "mi.h"

#ifdef ALLOC_PRAGMA
#pragma alloc_text(INIT, MiInitMachineDependent)
#endif

#define _16MB ((16 * 1024 * 1024) / PAGE_SIZE)

extern ULONG MmLargeStackSize;
extern KEVENT MiImageMappingPteEvent;

static PFN_NUMBER
MiAllocBootstrapPage(
    IN OUT PPFN_NUMBER NextPhysicalPage,
    IN OUT PPFN_NUMBER NumberOfPages,
    IN OUT PMEMORY_ALLOCATION_DESCRIPTOR *BackupDescriptor
    )
{
    PFN_NUMBER Page;

    if (*NumberOfPages == 0) {
        if (*BackupDescriptor != NULL && (*BackupDescriptor)->PageCount != 0) {
            *NextPhysicalPage = (*BackupDescriptor)->BasePage;
            *NumberOfPages = (*BackupDescriptor)->PageCount;
            *BackupDescriptor = NULL;
        } else {
            KeBugCheckEx(INSTALL_MORE_MEMORY,
                         MmNumberOfPhysicalPages,
                         MmLowestPhysicalPage,
                         MmHighestPhysicalPage,
                         1);
        }
    }

    Page = *NextPhysicalPage;
    *NextPhysicalPage += 1;
    *NumberOfPages -= 1;
    return Page;
}

VOID
MiInitMachineDependent(
    IN PLOADER_PARAMETER_BLOCK LoaderBlock
    )
{
    ULONG i, j;
    PFN_NUMBER HighPage;
    PFN_NUMBER PdePageNumber;
    PFN_NUMBER PdePage;
    PFN_NUMBER PageFrameIndex;
    PFN_NUMBER HyperSpacePage;
    PFN_NUMBER NextPhysicalPage;
    PFN_NUMBER NumberOfPages;
    PFN_NUMBER PfnAllocation;
    SIZE_T MaxPool;
    KIRQL OldIrql;
    PEPROCESS CurrentProcess;
    ULONG DirBase;
    PFN_NUMBER MostFreePage = 0;
    PFN_NUMBER MostFreeLowMem = 0;
    PLIST_ENTRY NextMd;
    PMEMORY_ALLOCATION_DESCRIPTOR FreeDescriptor = NULL;
    PMEMORY_ALLOCATION_DESCRIPTOR FreeDescriptorLowMem = NULL;
    PMEMORY_ALLOCATION_DESCRIPTOR BackupDescriptor = NULL;
    PMEMORY_ALLOCATION_DESCRIPTOR MemoryDescriptor;
    MMPTE TempPte;
    MMPTE TempPde;
    PMMPTE PointerPde;
    PMMPTE PointerPte;
    PMMPTE LastPte;
    PMMPTE Pde;
    PMMPTE StartPde;
    PMMPTE EndPde;
    PMMPFN Pfn1;
    PMMPFN Pfn2;
    ULONG va;

    if (InitializationPhase == 1) {
        return;
    }

    ASSERT(InitializationPhase == 0);

    if (MmLargeStackSize > (KERNEL_LARGE_STACK_SIZE / 1024)) {
        MmLargeStackSize = KERNEL_LARGE_STACK_SIZE;
    } else {
        MmLargeStackSize *= 1024;
        MmLargeStackSize = MI_ROUND_TO_SIZE(MmLargeStackSize, PAGE_SIZE);
        MmLargeStackSize -= PAGE_SIZE;
        if (MmLargeStackSize < KERNEL_STACK_SIZE) {
            MmLargeStackSize = KERNEL_STACK_SIZE;
        }
    }

    PointerPte = MiGetPdeAddress(PDE_BASE);
    PdePageNumber = MI_GET_PAGE_FRAME_FROM_PTE(PointerPte);
    DirBase = PdePageNumber << PAGE_SHIFT;

    CurrentProcess = PsGetCurrentProcess();
    CurrentProcess->Pcb.DirectoryTableBase[0] = DirBase;

    KeSweepDcache(FALSE);

    /*
     * Walk the loader memory descriptors without modifying them; our caller
     * walks them again to construct MmPhysicalMemoryBlock.
     */
    NextMd = LoaderBlock->MemoryDescriptorListHead.Flink;
    while (NextMd != &LoaderBlock->MemoryDescriptorListHead) {
        MemoryDescriptor = CONTAINING_RECORD(NextMd,
                                             MEMORY_ALLOCATION_DESCRIPTOR,
                                             ListEntry);

        if ((MemoryDescriptor->MemoryType != LoaderFirmwarePermanent) &&
            (MemoryDescriptor->MemoryType != LoaderBBTMemory) &&
            (MemoryDescriptor->MemoryType != LoaderHALCachedMemory) &&
            (MemoryDescriptor->MemoryType != LoaderSpecialMemory)) {

            HighPage = MemoryDescriptor->BasePage + MemoryDescriptor->PageCount - 1;

            if (MemoryDescriptor->MemoryType != LoaderBad) {
                MmNumberOfPhysicalPages += MemoryDescriptor->PageCount;
            }

            if (MemoryDescriptor->BasePage < MmLowestPhysicalPage) {
                MmLowestPhysicalPage = MemoryDescriptor->BasePage;
            }

            if (HighPage > MmHighestPhysicalPage) {
                MmHighestPhysicalPage = HighPage;
            }

            if ((MemoryDescriptor->MemoryType == LoaderFree) ||
                (MemoryDescriptor->MemoryType == LoaderLoadedProgram) ||
                (MemoryDescriptor->MemoryType == LoaderFirmwareTemporary) ||
                (MemoryDescriptor->MemoryType == LoaderOsloaderStack)) {

                if ((MemoryDescriptor->BasePage < _16MB) &&
                    (MostFreeLowMem < MemoryDescriptor->PageCount) &&
                    (MostFreeLowMem < (_16MB - MemoryDescriptor->BasePage))) {

                    MostFreeLowMem = _16MB - MemoryDescriptor->BasePage;
                    if (MemoryDescriptor->PageCount < MostFreeLowMem) {
                        MostFreeLowMem = MemoryDescriptor->PageCount;
                    }
                    FreeDescriptorLowMem = MemoryDescriptor;
                } else if (MemoryDescriptor->PageCount > MostFreePage) {
                    MostFreePage = MemoryDescriptor->PageCount;
                    FreeDescriptor = MemoryDescriptor;
                }
            }
        }

        NextMd = MemoryDescriptor->ListEntry.Flink;
    }

    if (MmNumberOfPhysicalPages < 1100) {
        KeBugCheckEx(INSTALL_MORE_MEMORY,
                     MmNumberOfPhysicalPages,
                     MmLowestPhysicalPage,
                     MmHighestPhysicalPage,
                     0);
    }

    MmHighestPossiblePhysicalPage = MmHighestPhysicalPage;

    if (FreeDescriptorLowMem == NULL) {
        FreeDescriptorLowMem = FreeDescriptor;
        FreeDescriptor = NULL;
    }

    if (FreeDescriptorLowMem == NULL) {
        KeBugCheckEx(INSTALL_MORE_MEMORY,
                     MmNumberOfPhysicalPages,
                     MmLowestPhysicalPage,
                     MmHighestPhysicalPage,
                     2);
    }

    BackupDescriptor = FreeDescriptor;

    /* Size initial and maximum nonpaged pool. */
    if ((MmSizeOfNonPagedPoolInBytes >> PAGE_SHIFT) >
        (7 * (MmNumberOfPhysicalPages >> 3))) {
        MmSizeOfNonPagedPoolInBytes = 0;
    }

    if (MmSizeOfNonPagedPoolInBytes < MmMinimumNonPagedPoolSize) {
        MmSizeOfNonPagedPoolInBytes = MmMinimumNonPagedPoolSize;
        MmSizeOfNonPagedPoolInBytes +=
            ((MmNumberOfPhysicalPages - 1024) / 256) *
            MmMinAdditionNonPagedPoolPerMb;
    }

    if (MmSizeOfNonPagedPoolInBytes > MM_MAX_INITIAL_NONPAGED_POOL) {
        MmSizeOfNonPagedPoolInBytes = MM_MAX_INITIAL_NONPAGED_POOL;
    }

    MmSizeOfNonPagedPoolInBytes &= ~(PAGE_SIZE - 1);

    /* Determine secondary colors now so we know the exact PFN database size. */
    if (MmSecondaryColors == 0) {
        MmSecondaryColors = PCR->SecondLevelDcacheSize;
    }

    MmSecondaryColors = MmSecondaryColors >> PAGE_SHIFT;

    if (((MmSecondaryColors & (MmSecondaryColors - 1)) != 0) ||
        (MmSecondaryColors < MM_SECONDARY_COLORS_MIN) ||
        (MmSecondaryColors > MM_SECONDARY_COLORS_MAX)) {
        MmSecondaryColors = MM_SECONDARY_COLORS_DEFAULT;
    }

    MmSecondaryColorMask = MmSecondaryColors - 1;

    PfnAllocation = 1 + ((((MmHighestPossiblePhysicalPage + 1) * sizeof(MMPFN)) +
                          (MmSecondaryColors * sizeof(MMCOLOR_TABLES) * 2)) >> PAGE_SHIFT);

    if (MmMaximumNonPagedPoolInBytes == 0) {
        MmMaximumNonPagedPoolInBytes = MmDefaultMaximumNonPagedPool;
        MmMaximumNonPagedPoolInBytes += (PfnAllocation << PAGE_SHIFT);
        MmMaximumNonPagedPoolInBytes +=
            ((MmNumberOfPhysicalPages - 1024) / 256) *
            MmMaxAdditionNonPagedPoolPerMb;
    }

    MaxPool = MmSizeOfNonPagedPoolInBytes + (PAGE_SIZE * 16) +
              (PfnAllocation << PAGE_SHIFT);

    if (MmMaximumNonPagedPoolInBytes < MaxPool) {
        MmMaximumNonPagedPoolInBytes = MaxPool;
    }

    if (MmMaximumNonPagedPoolInBytes > MM_MAX_ADDITIONAL_NONPAGED_POOL) {
        MmMaximumNonPagedPoolInBytes = MM_MAX_ADDITIONAL_NONPAGED_POOL;
    }

    MmNonPagedPoolStart = (PVOID)((ULONG_PTR)MmNonPagedPoolEnd -
                                  MmMaximumNonPagedPoolInBytes);
    MmNonPagedPoolStart = (PVOID)PAGE_ALIGN(MmNonPagedPoolStart);

    /* System PTEs live directly below nonpaged pool. */
    MmNonPagedSystemStart = (PVOID)(((ULONG_PTR)MmNonPagedPoolStart -
                                     ((MmNumberOfSystemPtes + 1) * PAGE_SIZE)) &
                                    ~PAGE_DIRECTORY_MASK);

    if (MmNonPagedSystemStart < MM_LOWEST_NONPAGED_SYSTEM_START) {
        MmNonPagedSystemStart = MM_LOWEST_NONPAGED_SYSTEM_START;
        MmNumberOfSystemPtes = (ULONG)((((ULONG_PTR)MmNonPagedPoolStart -
                                         (ULONG_PTR)MmNonPagedSystemStart) >> PAGE_SHIFT) - 1);
        ASSERT(MmNumberOfSystemPtes > 1000);
    }

    NextPhysicalPage = FreeDescriptorLowMem->BasePage;
    NumberOfPages = FreeDescriptorLowMem->PageCount;
    TempPde = ValidKernelPde;
    TempPte = ValidKernelPte;

    /* Map page tables covering system PTEs and all of nonpaged pool. */
    StartPde = MiGetPdeAddress(MmNonPagedSystemStart);
    EndPde = MiGetPdeAddress((PVOID)((PCHAR)MmNonPagedPoolEnd - 1));

    while (StartPde <= EndPde) {
        if (StartPde->u.Hard.Valid == 0) {
            TempPde.u.Hard.PageFrameNumber = MiAllocBootstrapPage(&NextPhysicalPage,
                                                                  &NumberOfPages,
                                                                  &BackupDescriptor);
            *StartPde = TempPde;
            RtlZeroMemory(MiGetVirtualAddressMappedByPte(StartPde), PAGE_SIZE);
        }
        StartPde += 1;
    }

    /* Ensure the page table for MmCrashDumpPte exists before crash dump init. */
    PointerPde = MiGetPdeAddress(MM_CRASH_DUMP_VA);
    if (PointerPde->u.Hard.Valid == 0) {
        TempPde.u.Hard.PageFrameNumber = MiAllocBootstrapPage(&NextPhysicalPage,
                                                              &NumberOfPages,
                                                              &BackupDescriptor);
        *PointerPde = TempPde;
        RtlZeroMemory(MiGetVirtualAddressMappedByPte(PointerPde), PAGE_SIZE);
    }

    /* Zero all PTEs across system PTEs and nonpaged pool (including expansion). */
    PointerPte = MiGetPteAddress(MmNonPagedSystemStart);
    LastPte = MiGetPteAddress(MmNonPagedPoolEnd);
    RtlZeroMemory(PointerPte, (ULONG_PTR)LastPte - (ULONG_PTR)PointerPte);

    /* Fill PTEs for initial nonpaged pool. */
    PointerPte = MiGetPteAddress(MmNonPagedPoolStart);
    LastPte = MiGetPteAddress((PVOID)((ULONG_PTR)MmNonPagedPoolStart +
                                      MmSizeOfNonPagedPoolInBytes - 1));
    while (PointerPte <= LastPte) {
        TempPte.u.Hard.PageFrameNumber = MiAllocBootstrapPage(&NextPhysicalPage,
                                                              &NumberOfPages,
                                                              &BackupDescriptor);
        *PointerPte = TempPte;
        PointerPte += 1;
    }

    MmPageAlignedPoolBase[NonPagedPool] = MmNonPagedPoolStart;
    MmSubsectionBase = (ULONG_PTR)MmNonPagedPoolStart;
    MmNonPagedPoolExpansionStart = (PVOID)((PCHAR)MmNonPagedPoolStart +
                                           MmSizeOfNonPagedPoolInBytes);

    MiInitializeNonPagedPool();

    /*
     * Carve the PFN database out of the top of nonpaged pool expansion, plus
     * one guard PTE just below it (matches i386 /3GB and Alpha virtual PFN).
     */
    PointerPte = MiReserveSystemPtes((ULONG)PfnAllocation, NonPagedPoolExpansion);
    if (PointerPte == NULL) {
        MiIssueNoPtesBugcheck((ULONG)PfnAllocation, NonPagedPoolExpansion);
    }

    MmPfnDatabase = (PMMPFN)MiGetVirtualAddressMappedByPte(PointerPte);
    MmNonPagedPoolEnd = (PVOID)MmPfnDatabase;
    MmAllocatedNonPagedPool += PfnAllocation;

    if (MiReserveSystemPtes(1, NonPagedPoolExpansion) == NULL) {
        MiIssueNoPtesBugcheck(1, NonPagedPoolExpansion);
    }

    /* Map PFN pages for every non-firmware physical memory descriptor. */
    NextMd = LoaderBlock->MemoryDescriptorListHead.Flink;
    while (NextMd != &LoaderBlock->MemoryDescriptorListHead) {
        MemoryDescriptor = CONTAINING_RECORD(NextMd,
                                             MEMORY_ALLOCATION_DESCRIPTOR,
                                             ListEntry);

        if ((MemoryDescriptor->MemoryType == LoaderFirmwarePermanent) ||
            (MemoryDescriptor->MemoryType == LoaderBBTMemory) ||
            (MemoryDescriptor->MemoryType == LoaderSpecialMemory)) {
            NextMd = MemoryDescriptor->ListEntry.Flink;
            continue;
        }

        PointerPte = MiGetPteAddress(MI_PFN_ELEMENT(MemoryDescriptor->BasePage));
        LastPte = MiGetPteAddress(((PCHAR)MI_PFN_ELEMENT(
                                       MemoryDescriptor->BasePage +
                                       MemoryDescriptor->PageCount)) - 1);

        while (PointerPte <= LastPte) {
            if (PointerPte->u.Hard.Valid == 0) {
                TempPte.u.Hard.PageFrameNumber = MiAllocBootstrapPage(&NextPhysicalPage,
                                                                      &NumberOfPages,
                                                                      &BackupDescriptor);
                *PointerPte = TempPte;
                RtlZeroMemory(MiGetVirtualAddressMappedByPte(PointerPte), PAGE_SIZE);
            }
            PointerPte += 1;
        }

        NextMd = MemoryDescriptor->ListEntry.Flink;
    }

    /* Map color tables immediately after the PFN database. */
    MmFreePagesByColor[0] = (PMMCOLOR_TABLES)&MmPfnDatabase[MmHighestPossiblePhysicalPage + 1];
    MmFreePagesByColor[1] = &MmFreePagesByColor[0][MmSecondaryColors];

    PointerPte = MiGetPteAddress(&MmFreePagesByColor[0][0]);
    LastPte = MiGetPteAddress((PVOID)((PCHAR)&MmFreePagesByColor[1][MmSecondaryColors] - 1));

    while (PointerPte <= LastPte) {
        if (PointerPte->u.Hard.Valid == 0) {
            TempPte.u.Hard.PageFrameNumber = MiAllocBootstrapPage(&NextPhysicalPage,
                                                                  &NumberOfPages,
                                                                  &BackupDescriptor);
            *PointerPte = TempPte;
            RtlZeroMemory(MiGetVirtualAddressMappedByPte(PointerPte), PAGE_SIZE);
        }
        PointerPte += 1;
    }

    for (i = 0; i < MmSecondaryColors; i += 1) {
        MmFreePagesByColor[ZeroedPageList][i].Flink = MM_EMPTY_LIST;
        MmFreePagesByColor[ZeroedPageList][i].Count = 0;
        MmFreePagesByColor[FreePageList][i].Flink = MM_EMPTY_LIST;
        MmFreePagesByColor[FreePageList][i].Count = 0;
    }

    /* Populate PFN entries for all currently valid PDEs and PTEs. */
    Pde = MiGetPdeAddress(NULL);
    va = 0;

    for (i = 0; i < PDE_PER_PAGE; i += 1) {
        if (Pde->u.Hard.Valid == 1) {
            PdePage = MI_GET_PAGE_FRAME_FROM_PTE(Pde);
            Pfn1 = MI_PFN_ELEMENT(PdePage);
            Pfn1->u4.PteFrame = PdePageNumber;
            Pfn1->PteAddress = Pde;
            Pfn1->u2.ShareCount += 1;
            Pfn1->u3.e2.ReferenceCount = 1;
            Pfn1->u3.e1.PageLocation = ActiveAndValid;
            Pfn1->u3.e1.CacheAttribute = MiCached;
            MiDetermineNode(PdePage, Pfn1);

            PointerPte = MiGetPteAddress((PVOID)va);

            for (j = 0; j < PTE_PER_PAGE; j += 1) {
                if (PointerPte->u.Hard.Valid == 1) {
                    Pfn1->u2.ShareCount += 1;
                    PageFrameIndex = MI_GET_PAGE_FRAME_FROM_PTE(PointerPte);

                    if (PageFrameIndex <= MmHighestPhysicalPage) {
                        Pfn2 = MI_PFN_ELEMENT(PageFrameIndex);
                        if (MmIsAddressValid(Pfn2) &&
                            MmIsAddressValid((PUCHAR)(Pfn2 + 1) - 1)) {
                            Pfn2->u4.PteFrame = PdePage;
                            Pfn2->PteAddress = PointerPte;
                            Pfn2->u2.ShareCount += 1;
                            Pfn2->u3.e2.ReferenceCount = 1;
                            Pfn2->u3.e1.PageLocation = ActiveAndValid;
                            Pfn2->u3.e1.CacheAttribute = MiCached;
                            MiDetermineNode(PageFrameIndex, Pfn2);
                        }
                    }
                }
                va += PAGE_SIZE;
                PointerPte += 1;
            }
        } else {
            va += PDE_PER_PAGE * PAGE_SIZE;
        }
        Pde += 1;
    }

    /* Keep physical page 0 marked in use so zero-PFN bugs trap early. */
    Pfn1 = &MmPfnDatabase[MmLowestPhysicalPage];
    if ((MmLowestPhysicalPage == 0) && (Pfn1->u3.e2.ReferenceCount == 0)) {
        Pde = MiGetPdeAddress((PVOID)0xFFFFFFFF);
        Pfn1->u4.PteFrame = PdePageNumber;
        Pfn1->PteAddress = Pde;
        Pfn1->u2.ShareCount += 1;
        Pfn1->u3.e2.ReferenceCount = 0xFFF0;
        Pfn1->u3.e1.PageLocation = ActiveAndValid;
        Pfn1->u3.e1.CacheAttribute = MiCached;
        MiDetermineNode(0, Pfn1);
    }

    /*
     * Walk descriptors backwards so high physical pages go to the front of the
     * free list, preserving low RAM (<16MB) for DMA devices.
     */
    NextMd = LoaderBlock->MemoryDescriptorListHead.Blink;
    while (NextMd != &LoaderBlock->MemoryDescriptorListHead) {
        MemoryDescriptor = CONTAINING_RECORD(NextMd,
                                             MEMORY_ALLOCATION_DESCRIPTOR,
                                             ListEntry);

        i = MemoryDescriptor->PageCount;
        PageFrameIndex = MemoryDescriptor->BasePage;

        if (PageFrameIndex > MmHighestPhysicalPage) {
            NextMd = MemoryDescriptor->ListEntry.Blink;
            continue;
        }

        if (PageFrameIndex + i > MmHighestPhysicalPage + 1) {
            i = (ULONG)(MmHighestPhysicalPage + 1 - PageFrameIndex);
        }

        switch (MemoryDescriptor->MemoryType) {
            case LoaderBad:
                while (i != 0) {
                    MiInsertPageInList(&MmBadPageListHead, PageFrameIndex);
                    i -= 1;
                    PageFrameIndex += 1;
                }
                break;

            case LoaderFree:
            case LoaderLoadedProgram:
            case LoaderFirmwareTemporary:
            case LoaderOsloaderStack:
                Pfn1 = MI_PFN_ELEMENT(PageFrameIndex);
                while (i != 0) {
                    if (Pfn1->u3.e2.ReferenceCount == 0) {
                        Pfn1->PteAddress = (PMMPTE)(PageFrameIndex << PTE_SHIFT);
                        MiDetermineNode(PageFrameIndex, Pfn1);
                        MiInsertPageInFreeList(PageFrameIndex);
                    }
                    Pfn1 += 1;
                    i -= 1;
                    PageFrameIndex += 1;
                }
                break;

            case LoaderFirmwarePermanent:
            case LoaderSpecialMemory:
            case LoaderBBTMemory:
                break;

            default:
                PointerPte = MiGetPteAddress((PVOID)(KSEG0_BASE +
                                                     (PageFrameIndex << PAGE_SHIFT)));
                Pfn1 = MI_PFN_ELEMENT(PageFrameIndex);
                while (i != 0) {
                    if (Pfn1->u3.e2.ReferenceCount == 0) {
                        Pfn1->u4.PteFrame = PdePageNumber;
                        Pfn1->PteAddress = PointerPte;
                        Pfn1->u2.ShareCount += 1;
                        Pfn1->u3.e2.ReferenceCount = 1;
                        Pfn1->u3.e1.PageLocation = ActiveAndValid;
                        MiDetermineNode(PageFrameIndex, Pfn1);

                        if (MemoryDescriptor->MemoryType == LoaderXIPRom) {
                            Pfn1->u1.Flink = 0;
                            Pfn1->u2.ShareCount = 0;
                            Pfn1->u3.e2.ReferenceCount = 0;
                            Pfn1->u3.e1.PageLocation = 0;
                            Pfn1->u3.e1.Rom = 1;
                            Pfn1->u4.InPageError = 0;
                            Pfn1->u3.e1.PrototypePte = 1;
                        }
                        Pfn1->u3.e1.CacheAttribute = MiCached;
                    }
                    Pfn1 += 1;
                    i -= 1;
                    PageFrameIndex += 1;
                    PointerPte += 1;
                }
                break;
        }

        NextMd = MemoryDescriptor->ListEntry.Blink;
    }

    /* Mark PFN database allocation bounds in the PFN database itself. */
    Pfn1 = MI_PFN_ELEMENT(MiGetPteAddress(&MmPfnDatabase[MmLowestPhysicalPage])->u.Hard.PageFrameNumber);
    Pfn1->u3.e1.StartOfAllocation = 1;
    Pfn1 = MI_PFN_ELEMENT(MiGetPteAddress(&MmPfnDatabase[MmHighestPossiblePhysicalPage])->u.Hard.PageFrameNumber);
    Pfn1->u3.e1.EndOfAllocation = 1;

    /* Initialize nonpaged pool and the system PTE pool. */
    InitializePool(NonPagedPool, 0);

    PointerPte = (PMMPTE)PAGE_ALIGN(MiGetPteAddress(MmNonPagedSystemStart));
    MmNumberOfSystemPtes = (ULONG)(MiGetPteAddress(MmNonPagedPoolStart) - PointerPte - 1);
    MiInitializeSystemPtes(PointerPte, MmNumberOfSystemPtes, SystemPteSpace);

    /* Ensure the hyperspace page table page exists and is zeroed. */
    PointerPde = MiGetPdeAddress(HYPER_SPACE);
    LOCK_PFN(OldIrql);

    if (PointerPde->u.Hard.Valid == 0) {
        TempPde = ValidKernelPdeLocal;
        HyperSpacePage = MiRemoveAnyPage(0);
        TempPde.u.Hard.PageFrameNumber = HyperSpacePage;
        *PointerPde = TempPde;
        KeFlushCurrentTb();
    } else {
        PointerPde->u.Hard.Write = 1;
        HyperSpacePage = MI_GET_PAGE_FRAME_FROM_PTE(PointerPde);
    }

    UNLOCK_PFN(OldIrql);

    PointerPte = MiGetPteAddress(HYPER_SPACE);
    RtlZeroMemory((PVOID)PointerPte, PAGE_SIZE);

    /* Initialize hyperspace mapping PTEs, zeroing PTEs, and VAD bitmap. */
    MmFirstReservedMappingPte = MiGetPteAddress(FIRST_MAPPING_PTE);
    MmLastReservedMappingPte = MiGetPteAddress(LAST_MAPPING_PTE);
    MmFirstReservedMappingPte->u.Hard.PageFrameNumber = NUMBER_OF_MAPPING_PTES;

    MmWorkingSetList = (PMMWSL)((ULONG_PTR)VAD_BITMAP_SPACE + PAGE_SIZE);

    MiFirstReservedZeroingPte = MiReserveSystemPtes(NUMBER_OF_ZEROING_PTES + 1,
                                                    SystemPteSpace);
    RtlZeroMemory(MiFirstReservedZeroingPte,
                  (NUMBER_OF_ZEROING_PTES + 1) * sizeof(MMPTE));
    MiFirstReservedZeroingPte->u.Hard.PageFrameNumber = NUMBER_OF_ZEROING_PTES;

    PointerPte = MiGetPteAddress(VAD_BITMAP_SPACE);
    LOCK_PFN(OldIrql);
    PageFrameIndex = MiRemoveAnyPage(0);
    UNLOCK_PFN(OldIrql);

    TempPte = ValidKernelPteLocal;
    TempPte.u.Hard.PageFrameNumber = PageFrameIndex;
    *PointerPte = TempPte;
    RtlZeroMemory(VAD_BITMAP_SPACE, PAGE_SIZE);

    MiLastVadBit = (ULONG)(((ULONG_PTR)MI_64K_ALIGN(MM_HIGHEST_VAD_ADDRESS)) / X64K);

    KeInitializeEvent(&MiImageMappingPteEvent, NotificationEvent, FALSE);

    /*
     * Clear PFN share/ref counts on the page directory and hyperspace PDE so
     * MmInitializeProcessAddressSpace can call MiInitializePfn on them.
     */
    LOCK_PFN(OldIrql);

    Pfn1 = MI_PFN_ELEMENT(PdePageNumber);
    Pfn1->u2.ShareCount = 0;
    Pfn1->u3.e2.ReferenceCount = 0;

    Pfn1 = MI_PFN_ELEMENT(HyperSpacePage);
    Pfn1->u2.ShareCount = 0;
    Pfn1->u3.e2.ReferenceCount = 0;

    /* Allocate and map the initial process working set page. */
    TempPte = ValidKernelPteLocal;
    PageFrameIndex = MiRemoveAnyPage(0);
    TempPte.u.Hard.PageFrameNumber = PageFrameIndex;

    PointerPte = MiGetPteAddress(MmWorkingSetList);
    *PointerPte = TempPte;
    RtlZeroMemory(MiGetVirtualAddressMappedByPte(PointerPte), PAGE_SIZE);

    CurrentProcess->WorkingSetPage = PageFrameIndex;

    KeFlushCurrentTb();
    UNLOCK_PFN(OldIrql);

    CurrentProcess->Vm.MaximumWorkingSetSize = MmSystemProcessWorkingSetMax;
    CurrentProcess->Vm.MinimumWorkingSetSize = MmSystemProcessWorkingSetMin;

    MmInitializeProcessAddressSpace(CurrentProcess, NULL, NULL, NULL);

    /*
     * If the color tables landed on a separate page at the end of the PFN
     * database and fit in under a page, copy them into pool and free the page.
     */
    if ((((ULONG_PTR)MmFreePagesByColor[0] & (PAGE_SIZE - 1)) == 0) &&
        ((MmSecondaryColors * 2 * sizeof(MMCOLOR_TABLES)) < PAGE_SIZE)) {
        PMMCOLOR_TABLES OldColorTables;

        OldColorTables = MmFreePagesByColor[0];
        MmFreePagesByColor[0] = ExAllocatePoolWithTag(
                                    NonPagedPool,
                                    MmSecondaryColors * 2 * sizeof(MMCOLOR_TABLES),
                                    '  mM');
        if (MmFreePagesByColor[0] != NULL) {
            MmFreePagesByColor[1] = &MmFreePagesByColor[0][MmSecondaryColors];
            RtlCopyMemory(MmFreePagesByColor[0],
                          OldColorTables,
                          MmSecondaryColors * 2 * sizeof(MMCOLOR_TABLES));

            PointerPte = MiGetPteAddress(OldColorTables);
            PageFrameIndex = MI_GET_PAGE_FRAME_FROM_PTE(PointerPte);
            *PointerPte = ZeroKernelPte;

            LOCK_PFN(OldIrql);
            Pfn1 = MI_PFN_ELEMENT(PageFrameIndex);
            ASSERT((Pfn1->u3.e2.ReferenceCount <= 1) && (Pfn1->u2.ShareCount <= 1));
            Pfn1->u2.ShareCount = 0;
            Pfn1->u3.e2.ReferenceCount = 0;
            MI_SET_PFN_DELETED(Pfn1);
#if DBG
            Pfn1->u3.e1.PageLocation = StandbyPageList;
#endif
            MiInsertPageInFreeList(PageFrameIndex);
            UNLOCK_PFN(OldIrql);
        } else {
            MmFreePagesByColor[0] = OldColorTables;
        }
    }
}
