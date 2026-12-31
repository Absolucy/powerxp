/*++

Copyright (c) 1990  Microsoft Corporation

Module Name:

    initkr.c

Abstract:

    This module contains the code to initialize the kernel data structures
    and to initialize the idle thread, its process, and the processor control
    block.

Environment:

    Kernel mode only.

--*/

#include "ki.h"

BOOLEAN KiAltivecPresent = FALSE;

static BOOLEAN
KiCpuHasAltivec (
    IN USHORT PvrVersion
    )
{
    switch (PvrVersion) {
    case 0x000C: // MPC7400
    case 0x800C: // MPC7410
    case 0x8000: // MPC7450 / MPC7441 / MPC7451
    case 0x8001: // MPC7455 / MPC7445
    case 0x8002: // MPC7457 / MPC7447
    case 0x8003: // MPC7457A / MPC7447A
    case 0x8004: // MPC7448
    case 0x0039: // PPC970
    case 0x003C: // PPC970FX
    case 0x0044: // PPC970MP
    case 0x0045: // PPC970GX
        return TRUE;
    default:
        return FALSE;
    }
}

#if defined(ALLOC_PRAGMA)

#pragma alloc_text(INIT, KiInitializeKernel)
#pragma alloc_text(INIT, KiInitMachineDependent)

#endif

//
// Unexpected interrupt template object (copied into unconnected vectors).
//

KINTERRUPT KxUnexpectedInterrupt;

extern KSPIN_LOCK KiContextSwapLock;

#if !defined(NT_UP)
VOID
KiPhase0SyncIoMap (
    VOID
    );
#endif

VOID
KiSetDbatInvalid (
    IN ULONG Number
    );

VOID
KiSetDbat (
    IN ULONG Number,
    IN ULONG PhysicalAddress,
    IN ULONG VirtualAddress,
    IN ULONG Length,
    IN ULONG Coherence
    );

ULONG
KiInitExceptionFilter (
    IN PEXCEPTION_POINTERS ExceptionPointers
    )
{
#if DBG
    DbgPrint("KE: Phase0 Exception Pointers = %p\n", ExceptionPointers);
    DbgPrint("Code %x Addr %p Info0 %x Info1 %x Info2 %x Info3 %x\n",
             ExceptionPointers->ExceptionRecord->ExceptionCode,
             ExceptionPointers->ExceptionRecord->ExceptionAddress,
             ExceptionPointers->ExceptionRecord->ExceptionInformation[0],
             ExceptionPointers->ExceptionRecord->ExceptionInformation[1],
             ExceptionPointers->ExceptionRecord->ExceptionInformation[2],
             ExceptionPointers->ExceptionRecord->ExceptionInformation[3]);
    DbgBreakPoint();
#endif
    return EXCEPTION_EXECUTE_HANDLER;
}

VOID
KiInitializeKernel (
    IN PKPROCESS Process,
    IN PKTHREAD Thread,
    IN PVOID IdleStack,
    IN PKPRCB Prcb,
    IN CCHAR Number,
    IN PLOADER_PARAMETER_BLOCK LoaderBlock
    )
{

    LONG Index;
    KIRQL OldIrql;
    PRESTART_BLOCK RestartBlock;
    KPCR *Pcr;

    //
    // Before the hashed page table is set up, the PCR must be referred
    // to by its SPRG.1 address, not by its 0xffffd000 address.
    //

    Pcr = (PKPCR)PCRsprg1;

#if !defined(NT_UP)

    if (Number != 0) {
        KiPhase0SyncIoMap();
    }

#endif

    //
    // Set processor version and revision in PCR.
    //

    Pcr->ProcessorRevision = KeGetPvr() & 0xFFFF;
    Pcr->ProcessorVersion = (KeGetPvr() >> 16);

    if (Number == 0) {
        KiAltivecPresent = KiCpuHasAltivec((USHORT)Pcr->ProcessorVersion);
    } else if (!KiCpuHasAltivec((USHORT)Pcr->ProcessorVersion)) {
        KiAltivecPresent = FALSE;
    }

    //
    // Set global processor architecture, level and revision. The
    // latter two are the least common denominator on an MP system.
    //

    KeProcessorArchitecture = PROCESSOR_ARCHITECTURE_PPC;
    KeFeatureBits = KiAltivecPresent ? KF_ALTIVEC : 0;
    Prcb->FeatureBits = KiCpuHasAltivec((USHORT)Pcr->ProcessorVersion) ? KF_ALTIVEC : 0;
    if ((KeProcessorLevel == 0) ||
        (KeProcessorLevel > (USHORT)Pcr->ProcessorVersion)) {
        KeProcessorLevel = (USHORT)Pcr->ProcessorVersion;
    }

    if ((KeProcessorRevision == 0) ||
        (KeProcessorRevision > (USHORT)Pcr->ProcessorRevision)) {
        KeProcessorRevision = (USHORT)Pcr->ProcessorRevision;
    }

    //
    // Perform platform dependent processor initialization.
    //

    HalInitializeProcessor(Number, LoaderBlock);
    HalSweepIcache();

    //
    // Save the address of the loader parameter block.
    //

    KeLoaderBlock = LoaderBlock;

    //
    // Initialize the processor block.
    //

    Prcb->MinorVersion = PRCB_MINOR_VERSION;
    Prcb->MajorVersion = PRCB_MAJOR_VERSION;
    Prcb->BuildType = 0;

#if DBG

    Prcb->BuildType |= PRCB_BUILD_DEBUG;

#endif

#if defined(NT_UP)

    Prcb->BuildType |= PRCB_BUILD_UNIPROCESSOR;

#endif

    Prcb->CurrentThread = Thread;
    Prcb->NextThread = (PKTHREAD)NULL;
    Prcb->IdleThread = Thread;
    Prcb->Number = Number;
    Prcb->SetMember = AFFINITY_MASK(Number);
    Prcb->PcrPage = LoaderBlock->u.Ppc.PcrPage;
    Prcb->PcrPage2 = LoaderBlock->u.Ppc.PcrPage2;
    Prcb->DpcStack = (PVOID)LoaderBlock->u.Ppc.InterruptStack;
    Prcb->InterruptTrapFrame = NULL;
    Prcb->SkipTick = FALSE;
    Prcb->QuantumEnd = 0;
    Prcb->ProcessorState.SpecialRegisters.Sprg0 =
                    LoaderBlock->u.Ppc.PcrPage << PAGE_SHIFT;
    Prcb->ProcessorState.SpecialRegisters.Sprg1 = (ULONG)Pcr;

    //
    // Initialize NUMA node association (single node 0 on PowerPC).
    //

    if (Number == 0) {
        KeNodeBlock[0] = &KiNode0;
        KiNode0.ProcessorMask = Prcb->SetMember;
    } else {
        KeNodeBlock[0]->ProcessorMask |= Prcb->SetMember;
    }

    Prcb->ParentNode = KeNodeBlock[0];

#if !defined(NT_UP)

    Prcb->TargetSet = 0;
    Prcb->WorkerRoutine = NULL;
    Prcb->RequestSummary = 0;
    Prcb->IpiFrozen = 0;
    Prcb->MultiThreadProcessorSet = Prcb->SetMember;
    Prcb->MultiThreadSetMaster = Prcb;
    Prcb->MultiThreadSetBusy = FALSE;

#if NT_INST

    Prcb->IpiCounts = &KiIpiCounts[Number];

#endif

    //
    // Initialize per-processor queued spinlock array.
    //

    KiInitQueuedSpinLocks(Prcb, Number);

#endif

    Prcb->MaximumDpcQueueDepth = KiMaximumDpcQueueDepth;
    Prcb->MinimumDpcRate = KiMinimumDpcRate;
    Prcb->AdjustDpcThreshold = KiAdjustDpcThreshold;

    //
    // Initialize DPC listhead and lock.
    //

    InitializeListHead(&Prcb->DpcListHead);
    KeInitializeSpinLock(&Prcb->DpcLock);

    //
    // Initialize processor power management state.
    //

    PoInitializePrcb(Prcb);

    //
    // Set address of processor block.
    //

    KiProcessorBlock[Number] = Prcb;

    //
    // Initialize the idle thread initial kernel stack value.
    //

    Pcr->InitialStack = IdleStack;
    Pcr->StackLimit = (PVOID)((ULONG)IdleStack - KERNEL_STACK_SIZE);

    //
    // Initialize all interrupt vectors to transfer control to the unexpected
    // interrupt routine.
    //

    if (Number == 0) {
        KxUnexpectedInterrupt.DispatchAddress = KiUnexpectedInterrupt;
        KxUnexpectedInterrupt.DispatchCode[0] =
                *(PULONG)(KxUnexpectedInterrupt.DispatchAddress);
        KxUnexpectedInterrupt.DispatchCode[1] =
                *(((PULONG)(KxUnexpectedInterrupt.DispatchAddress)) + 1);

        KeInitializeSpinLock(&KiContextSwapLock);
        KeInitializeSpinLock(&KiFreezeExecutionLock);

        //
        // PowerPC D-cache is coherent, but I-cache does not snoop DMA reads.
        //

        KiDmaIoCoherency = DMA_READ_DCACHE_INVALIDATE | DMA_WRITE_DCACHE_SNOOP;
    }

    for (Index = 0; Index < MAXIMUM_VECTOR; Index += 1) {
        Pcr->InterruptRoutine[Index] =
                    (PKINTERRUPT_ROUTINE)(&KxUnexpectedInterrupt.DispatchCode);
    }

    //
    // Initialize the profile count and interval.
    //

    Pcr->ProfileCount = 0;
    Pcr->ProfileInterval = 0x200000;

    //
    // On PowerPC APC and Dispatch Level interrupts are handled explicitly,
    // so point those vectors at KiUnexpectedInterrupt.
    //

    Pcr->InterruptRoutine[0] = KiUnexpectedInterrupt;
    Pcr->InterruptRoutine[APC_LEVEL] = KiUnexpectedInterrupt;
    Pcr->InterruptRoutine[DISPATCH_LEVEL] = KiUnexpectedInterrupt;

    Pcr->ReservedVectors = (1 << PASSIVE_LEVEL) |
                           (1 << APC_LEVEL)     |
                           (1 << DISPATCH_LEVEL);

    //
    // Initialize the set member for the current processor, set IRQL to
    // APC_LEVEL, and set the processor number.
    //

    Pcr->CurrentIrql = APC_LEVEL;
    Pcr->SetMember = AFFINITY_MASK(Number);
    Pcr->NotMember = ~Pcr->SetMember;
    Pcr->Number = Number;

    //
    // Set the initial stall execution scale factor. Recomputed later by HAL.
    //

    Pcr->StallScaleFactor = 50;

    //
    // Set address of process object in thread object.
    //

    Thread->ApcState.Process = Process;

    //
    // Set the appropriate member in the active processors set.
    //

    SetMember(Number, KeActiveProcessors);

    //
    // Set the number of processors based on the maximum of the current
    // number of processors and the current processor number.
    //

    if ((Number + 1) > KeNumberProcessors) {
        KeNumberProcessors = (CCHAR)(Number + 1);
    }

    //
    // If the initial processor is being initialized, then initialize the
    // per system data structures.
    //

    if (Number == 0) {

        //
        // Initialize the kernel debugger.
        //

        if (KdInitSystem(0, LoaderBlock) == FALSE) {
            KeBugCheck(PHASE0_INITIALIZATION_FAILED);
        }

        //
        // Sweep both the D and the I caches and flush HPT/TLB.
        //

        HalSweepDcache();
        HalSweepIcache();
        KeFlushCurrentTb();

#if DBG
        if ((PCR->IcacheMode) || (PCR->DcacheMode)) {
            DbgPrint("******  Dynamic Cache Mode Kernel Invocation\n");
            if (PCR->IcacheMode) {
                DbgPrint("******  Icache is OFF\n");
            }
            if (PCR->DcacheMode) {
                DbgPrint("******  Dcache is OFF\n");
            }
        }
#endif

        //
        // Initialize the address of the restart block for the boot master.
        //

        Prcb->RestartBlock = SYSTEM_BLOCK->RestartBlock;

        //
        // Initialize processor block array.
        //

        for (Index = 1; Index < MAXIMUM_PROCESSORS; Index += 1) {
            KiProcessorBlock[Index] = (PKPRCB)NULL;
        }

        //
        // Perform architecture independent initialization.
        //

        KiInitSystem();

        //
        // Initialize idle thread process object.
        //

        KeInitializeProcess(Process,
                            (KPRIORITY)0,
                            (KAFFINITY)(0xffffffff),
                            (PULONG)(PDE_BASE + ((PDE_BASE >> (PDI_SHIFT - 2)) & 0xffc)),
                            FALSE);

        Process->ThreadQuantum = MAXCHAR;
    }

    //
    // Initialize idle thread object.
    //

    KeInitializeThread(Thread,
                       (PVOID)((ULONG)IdleStack - PAGE_SIZE),
                       (PKSYSTEM_ROUTINE)KeBugCheck,
                       (PKSTART_ROUTINE)NULL,
                       (PVOID)NULL,
                       (PCONTEXT)NULL,
                       (PVOID)NULL,
                       Process);

    Thread->InitialStack = IdleStack;
    Thread->StackBase = IdleStack;
    Thread->StackLimit = (PVOID)((ULONG)IdleStack - KERNEL_STACK_SIZE);
    Thread->NextProcessor = Number;
    Thread->Priority = HIGH_PRIORITY;
    Thread->State = Running;
    Thread->Affinity = AFFINITY_MASK(Number);
    Thread->WaitIrql = DISPATCH_LEVEL;

    if ((Number == 0) && (LoaderBlock != NULL) && (LoaderBlock->LoadOptions != NULL)) {
        if (strstr(LoaderBlock->LoadOptions, "NOPOWERXPRAS") != NULL) {
            KiPowerXpDisableRas = TRUE;
        }
    }

    if (Number == 0) {
        SetMember(Number, Process->ActiveProcessors);
    }

    //
    // Execute the executive initialization.
    //

    try {
        ExpInitializeExecutive(Number, LoaderBlock);

    } except (KiInitExceptionFilter(GetExceptionInformation())) {
        KeBugCheck(PHASE0_EXCEPTION);
    }

    if (Number == 0) {
        KiTimeIncrementReciprocal = KiComputeReciprocal((LONG)KeMaximumIncrement,
                                                        &KiTimeIncrementShiftCount);
        Prcb->MaximumDpcQueueDepth = KiMaximumDpcQueueDepth;
        Prcb->MinimumDpcRate = KiMinimumDpcRate;
        Prcb->AdjustDpcThreshold = KiAdjustDpcThreshold;
    }

    //
    // Raise IRQL to dispatch level and set the priority of the idle thread
    // to zero so the phase 1 thread gets scheduled immediately.
    //

    OldIrql = KeRaiseIrqlToDpcLevel();
    KeSetPriorityThread(Thread, (KPRIORITY)0);
    Thread->Priority = LOW_REALTIME_PRIORITY;

    //
    // Raise IRQL to the highest level before dropping into KiIdleLoop.
    //

    KeRaiseIrql(HIGH_LEVEL, &OldIrql);

#if !defined(NT_UP)

    RestartBlock = Prcb->RestartBlock;
    if (RestartBlock != NULL) {
        RestartBlock->BootStatus.BootFinished = 1;
    }

    if (Number != 0) {
        SetMember(Number, KiIdleSummary);
    }

#endif

    return;
}

BOOLEAN
KiInitMachineDependent (
    VOID
    )
{

    HAL_PROCESSOR_SPEED_INFORMATION ProcessorSpeedInfo;
    NTSTATUS Status;
    ULONG Size;
    ULONG LineSize;
    ULONG i;

    //
    // Record the largest cache line size reported by the firmware/loader.
    //

    LineSize = PCR->FirstLevelDcacheFillSize;
    if (PCR->SecondLevelDcacheFillSize > LineSize) {
        LineSize = PCR->SecondLevelDcacheFillSize;
    }

    if (LineSize > KeLargestCacheLine) {
        KeLargestCacheLine = LineSize;
    }

    SharedUserData->ProcessorFeatures[PF_PPC_ALTIVEC_INSTRUCTIONS_AVAILABLE] = KiAltivecPresent;

    KiPowerXpInitUserHelpers();

    //
    // Query HAL for processor speed and populate PRCB MHz fields if supported.
    //

    Status = HalQuerySystemInformation(HalProcessorSpeedInformation,
                                       sizeof(ProcessorSpeedInfo),
                                       &ProcessorSpeedInfo,
                                       &Size);
    if (NT_SUCCESS(Status)) {
        for (i = 0; i < (ULONG)KeNumberProcessors; i += 1) {
            if (KiProcessorBlock[i] != NULL) {
                KiProcessorBlock[i]->MHz = ProcessorSpeedInfo.ProcessorSpeed;
            }
        }
    }

    return TRUE;
}

#define NumBats                 3
#define RoundDownTo8MB(x)       ((x) & ~(0x7fffff))
#define VirtBase                0xb0000000
#define EightMeg(x)             ((x) << 23)

static struct {
    ULONG   PhysBase;
    ULONG   RefCount;
} AllocatedBats[NumBats];

PVOID
KePhase0MapIo (
    IN PVOID PhysicalAddress,
    IN ULONG Length
    )
{

    ULONG Base, Offset;
    LONG i, FreeBat = -1;

    Base = RoundDownTo8MB((ULONG)PhysicalAddress);
    Offset = (ULONG)PhysicalAddress - Base;

    if ((Offset + Length) > 0x800000) {
        return (PVOID)0;
    }

    for (i = 0; i < NumBats; i += 1) {
        if (AllocatedBats[i].RefCount) {
            if (Base == AllocatedBats[i].PhysBase) {
                AllocatedBats[i].RefCount += 1;
                return (PVOID)(VirtBase + EightMeg(i) + Offset);
            }
        } else {
            FreeBat = i;
        }
    }

    if (FreeBat == -1) {
        return (PVOID)0;
    }

    AllocatedBats[FreeBat].PhysBase = Base;
    AllocatedBats[FreeBat].RefCount = 1;
    KiSetDbat(FreeBat + 1, Base, VirtBase + EightMeg(FreeBat), 0x800000, 6);
    return (PVOID)(VirtBase + EightMeg(FreeBat) + Offset);
}

VOID
KePhase0DeleteIoMap (
    IN PVOID PhysicalAddress,
    IN ULONG Length
    )
{

    ULONG Base;
    LONG i;

    UNREFERENCED_PARAMETER(Length);

    Base = RoundDownTo8MB((ULONG)PhysicalAddress);

    for (i = 0; i < NumBats; i += 1) {
        if (AllocatedBats[i].RefCount) {
            if (Base == AllocatedBats[i].PhysBase) {
                if (--AllocatedBats[i].RefCount == 0) {
                    KiSetDbatInvalid(i + 1);
                }
                return;
            }
        }
    }

    KeBugCheck(MEMORY_MANAGEMENT);
}

#if !defined(NT_UP)

VOID
KiPhase0SyncIoMap (
    VOID
    )
{

    LONG i;

    for (i = 0; i < NumBats; i += 1) {
        if (AllocatedBats[i].RefCount) {
            KiSetDbat(i + 1,
                      AllocatedBats[i].PhysBase,
                      VirtBase + EightMeg(i),
                      0x800000,
                      6);
        }
    }
}

#endif
