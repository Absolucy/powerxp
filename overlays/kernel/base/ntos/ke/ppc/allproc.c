/*++

Copyright (c) 1990  Microsoft Corporation
Copyright (c) 1994  Motorola, IBM Corp.

Module Name:

    allproc.c

Abstract:

    This module allocates and initializes kernel resources required
    to start a new processor, and passes a complete processor state
    structure to the HAL to obtain a new processor.

Environment:

    Kernel mode only.

--*/

#include "ki.h"

#ifdef ALLOC_PRAGMA

#pragma alloc_text(INIT, KeStartAllProcessors)
#if !defined(NT_UP)
#pragma alloc_text(INIT, KiAllProcessorsStarted)
#endif

#endif

#define ROUND_UP(x) ((sizeof(x) + 63) & (~63))
#define BLOCK1_SIZE (3 * KERNEL_STACK_SIZE)
#define BLOCK2_SIZE (ROUND_UP(KPRCB) + ROUND_UP(ETHREAD) + 64)

#if !defined(NT_UP)

ULONG KiBarrierWait = 0;
MEMORY_ALLOCATION_DESCRIPTOR KiFreePcrPagesDescriptor;

#endif

VOID
KiCalibratePerformanceCounter (
    VOID
    );

VOID
KiCalibratePerformanceCounterTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID Count,
    IN PVOID Parameter2,
    IN PVOID Parameter3
    );

VOID
KiStartProcessor (
    IN PLOADER_PARAMETER_BLOCK LoaderBlock
    );

VOID
KeStartAllProcessors (
    VOID
    )
{

#if !defined(NT_UP)

    ULONG MemoryBlock1;
    ULONG MemoryBlock2;
    ULONG Number;
    ULONG PcrAddress;
    ULONG PcrPage;
    PKPRCB Prcb;
    KPROCESSOR_STATE ProcessorState;
    volatile PRESTART_BLOCK RestartBlock;
    BOOLEAN Started;
    PMEMORY_ALLOCATION_DESCRIPTOR KiPcrPagesDescriptor =
        KeLoaderBlock->u.Ppc.PcrPagesDescriptor;

    if (KeRegisteredProcessors > MAXIMUM_PROCESSORS) {
        KeRegisteredProcessors = MAXIMUM_PROCESSORS;
    }

    //
    // Set barrier that will prevent any other processor from entering the
    // idle loop until all processors have been started.
    //

    KiBarrierWait = 1;

    RtlZeroMemory(&ProcessorState, sizeof(KPROCESSOR_STATE));
    ProcessorState.ContextFrame.Gpr3 = (ULONG)KeLoaderBlock;
    ProcessorState.ContextFrame.Iar = *(PULONG)KiStartProcessor;

    Number = 0;

    while ((Number + 1) < KeRegisteredProcessors) {
        if ((KiPcrPagesDescriptor == NULL) ||
            (Number >= KiPcrPagesDescriptor->PageCount)) {
            break;
        }

        MemoryBlock1 = (ULONG)ExAllocatePoolWithTag(NonPagedPool,
                                                    BLOCK1_SIZE,
                                                    '  eK');
        if ((PVOID)MemoryBlock1 == NULL) {
            break;
        }

        MemoryBlock2 = (ULONG)ExAllocatePoolWithTag(NonPagedPool,
                                                    BLOCK2_SIZE,
                                                    '  eK');
        if ((PVOID)MemoryBlock2 == NULL) {
            ExFreePool((PVOID)MemoryBlock1);
            break;
        }

        RtlZeroMemory((PVOID)MemoryBlock1, BLOCK1_SIZE);
        RtlZeroMemory((PVOID)MemoryBlock2, BLOCK2_SIZE);

        KeLoaderBlock->u.Ppc.InterruptStack = MemoryBlock1 + (1 * KERNEL_STACK_SIZE);
        KeLoaderBlock->KernelStack = MemoryBlock1 + (2 * KERNEL_STACK_SIZE);
        ProcessorState.ContextFrame.Gpr1 = (ULONG)KeLoaderBlock->KernelStack;
        KeLoaderBlock->u.Ppc.PanicStack = MemoryBlock1 + (3 * KERNEL_STACK_SIZE);

        PcrPage = KiPcrPagesDescriptor->BasePage + Number;
        PcrAddress = KSEG0_BASE | (PcrPage << PAGE_SHIFT);
        RtlZeroMemory((PVOID)PcrAddress, PAGE_SIZE);
        ProcessorState.ContextFrame.Gpr4 = PcrAddress;
        KeLoaderBlock->u.Ppc.PcrPage = PcrPage;
        KeLoaderBlock->u.Ppc.PcrPage2 = PCR->PcrPage2 >> PAGE_SHIFT;

        KeLoaderBlock->Prcb = (MemoryBlock2 + 63) & ~63;
        KeLoaderBlock->Thread = KeLoaderBlock->Prcb + ROUND_UP(KPRCB);

        Prcb = (PKPRCB)(KeLoaderBlock->Prcb);
        Prcb->Number = (CCHAR)(Number + 1);
        Prcb->ParentNode = KeNodeBlock[0];

        Started = HalStartNextProcessor(KeLoaderBlock, &ProcessorState);

        if (Started == FALSE) {
            ExFreePool((PVOID)MemoryBlock1);
            ExFreePool((PVOID)MemoryBlock2);
            break;

        } else {
            RestartBlock = Prcb->RestartBlock;
            if (RestartBlock != NULL) {
                while (RestartBlock->BootStatus.BootFinished == 0) {
                }
            }
        }

        Number += 1;
    }

    KiAllProcessorsStarted();

    //
    // Allow all processors that were started to enter the idle loop.
    //

    KiBarrierWait = 0;

    if ((KiPcrPagesDescriptor != NULL) &&
        (Number < KiPcrPagesDescriptor->PageCount)) {
        if (Number == 0) {
            KiPcrPagesDescriptor->MemoryType = LoaderOsloaderHeap;
        } else {
            KiFreePcrPagesDescriptor.BasePage = KiPcrPagesDescriptor->BasePage + Number;
            KiFreePcrPagesDescriptor.PageCount = KiPcrPagesDescriptor->PageCount - Number;
            KiFreePcrPagesDescriptor.MemoryType = LoaderOsloaderHeap;
            InsertTailList(&KeLoaderBlock->MemoryDescriptorListHead,
                           &KiFreePcrPagesDescriptor.ListEntry);
        }
    }

#endif

    //
    // Reset and synchronize the performance counters of all processors.
    //

    KiCalibratePerformanceCounter();
    return;
}

#if !defined(NT_UP)

VOID
KiAllProcessorsStarted (
    VOID
    )
{

    //
    // Single-node PowerPC configuration requires no additional node fixups.
    //

    return;
}

#endif

VOID
KiCalibratePerformanceCounter (
    VOID
    )
{

    LONG Count = 1;

#if !defined(NT_UP)

    KIRQL OldIrql;
    KAFFINITY TargetProcessors;

    ASSERT(KeGetCurrentIrql() <= SYNCH_LEVEL);

    OldIrql = KeRaiseIrqlToSynchLevel();

    TargetProcessors = KeActiveProcessors & PCR->NotMember;
    if (TargetProcessors != 0) {
        Count = (LONG)KeNumberProcessors;
        KiIpiSendPacket(TargetProcessors,
                        KiCalibratePerformanceCounterTarget,
                        (PVOID)&Count,
                        NULL,
                        NULL);
    }

#endif

    HalCalibratePerformanceCounter((volatile PLONG)&Count, 0);

#if !defined(NT_UP)

    if (TargetProcessors != 0) {
        KiIpiStallOnPacketTargets(TargetProcessors);
    }

    KeLowerIrql(OldIrql);

#endif

    return;
}

VOID
KiCalibratePerformanceCounterTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID Count,
    IN PVOID Parameter2,
    IN PVOID Parameter3
    )
{

    UNREFERENCED_PARAMETER(Parameter2);
    UNREFERENCED_PARAMETER(Parameter3);

#if !defined(NT_UP)

    HalCalibratePerformanceCounter((volatile PLONG)Count, 0);
    KiIpiSignalPacketDone(SignalDone);

#else

    UNREFERENCED_PARAMETER(SignalDone);
    UNREFERENCED_PARAMETER(Count);

#endif

    return;
}
