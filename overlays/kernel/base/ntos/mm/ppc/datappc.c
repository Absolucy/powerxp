/*
 * PowerPC-specific memory management globals for NT 5.1 (XP SP1).
 */

#include "mi.h"

const MMPTE ZeroPte = { 0 };

const MMPTE ZeroKernelPte = { 0 };

/* PowerPC Dirty bits == 0 (MM_PTE_DIRTY) means read/write in the HPT. */
MMPTE ValidKernelPte = { MM_PTE_VALID_MASK | MM_PTE_WRITE_MASK };

const MMPTE ValidKernelPteLocal = { MM_PTE_VALID_MASK | MM_PTE_WRITE_MASK };

const MMPTE ValidUserPte = { MM_PTE_VALID_MASK | MM_PTE_WRITE_MASK };

const MMPTE ValidPtePte = { MM_PTE_VALID_MASK | MM_PTE_WRITE_MASK };

const MMPTE ValidPdePde = { MM_PTE_VALID_MASK | MM_PTE_WRITE_MASK };

MMPTE ValidKernelPde = { MM_PTE_VALID_MASK | MM_PTE_WRITE_MASK };

const MMPTE ValidKernelPdeLocal = { MM_PTE_VALID_MASK | MM_PTE_WRITE_MASK };

MMPTE DemandZeroPde = { MM_READWRITE << MM_PROTECT_FIELD_SHIFT };

const MMPTE DemandZeroPte = { MM_READWRITE << MM_PROTECT_FIELD_SHIFT };

const MMPTE TransitionPde = { MM_PTE_TRANSITION_MASK | (MM_READWRITE << MM_PROTECT_FIELD_SHIFT) };

MMPTE PrototypePte = { 0xFFFFF000 | (MM_READWRITE << MM_PROTECT_FIELD_SHIFT) | MM_PTE_PROTOTYPE_MASK };

const MMPTE NoAccessPte = { MM_NOACCESS << MM_PROTECT_FIELD_SHIFT };

PVOID MmNonPagedPoolStart;
PVOID MmNonPagedPoolEnd = (PVOID)MM_NONPAGED_POOL_END;
PVOID MmPagedPoolStart = (PVOID)MM_DEFAULT_PAGED_POOL_START;
PVOID MmPagedPoolEnd;

PMMWSL MmWorkingSetList;

PMMCOLOR_TABLES MmFreePagesByColor[2];

MMPFNLIST MmModifiedPageListByColor[MM_MAXIMUM_NUMBER_OF_COLORS] = {
    { 0, ModifiedPageList, MM_EMPTY_LIST, MM_EMPTY_LIST }
};

ULONG MmTotalPagesForPagingFile = 0;

PMMPTE MmDebugPte = MiGetPteAddress(MM_DEBUG_VA);

PMMPTE MmCrashDumpPte = MiGetPteAddress(MM_CRASH_DUMP_VA);

ULONG MiNumberOfExtraSystemPdes = 0;
ULONG MiMaximumSystemExtraSystemPdes = 0;
ULONG MiExtraPtes1 = 0;
ULONG MiExtraPtes2 = 0;
ULONG_PTR MiUseMaximumSystemSpace = 0;
ULONG_PTR MiUseMaximumSystemSpaceEnd = 0;
ULONG MiMaximumSystemCacheSizeExtra = 0;
PVOID MiSystemCacheStartExtra = NULL;
PVOID MiSystemCacheEndExtra = NULL;
ULONG_PTR MmBootImageSize = 0;
