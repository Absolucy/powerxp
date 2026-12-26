/*++

Copyright (c) 1992-1994 Microsoft Corporation
Copyright (c) 1994 IBM Corporation

Module Name:

    flushtb.c

Abstract:

    This module implements machine dependent functions to flush the
    translation buffer and synchronize PIDs in an MP system.

Environment:

    Kernel mode only.

--*/

#include "ki.h"

VOID
KeFlushEntireTb (
    IN BOOLEAN Invalid,
    IN BOOLEAN AllProcessors
    )
{

    KIRQL OldIrql;

    ASSERT(KeGetCurrentIrql() <= SYNCH_LEVEL);

#if !defined(NT_UP)

    //
    // Raise IRQL to synchronization level to avoid a possible context switch.
    //

    OldIrql = KeRaiseIrqlToSynchLevel();

    IPI_INSTRUMENT_COUNT(KeGetCurrentPrcb()->Number, FlushEntireTb);

#endif

    //
    // Mark TB flush timestamp busy while flushing, then bump it on completion.
    // PowerPC hardware broadcasts tlbie if MP.
    //

    KiSetTbFlushTimeStampBusy();
    KeFlushCurrentTb();
    KiClearTbFlushTimeStampBusy();

#if !defined(NT_UP)

    //
    // Lower IRQL to previous level.
    //

    KeLowerIrql(OldIrql);

#endif

    return;
}

VOID
KeFlushMultipleTb (
    IN ULONG Number,
    IN PVOID *Virtual,
    IN BOOLEAN Invalid,
    IN BOOLEAN AllProcessors,
    IN PHARDWARE_PTE *PtePointer OPTIONAL,
    IN HARDWARE_PTE PteValue
    )
{

    ULONG Index;

    ASSERT(KeGetCurrentIrql() >= DISPATCH_LEVEL);

    //
    // If a page table entry address array is specified, then set the
    // specified page table entries to the specific value.
    //

    if (ARGUMENT_PRESENT(PtePointer)) {
        for (Index = 0; Index < Number; Index += 1) {
            *PtePointer[Index] = PteValue;
        }
    }

#if !defined(NT_UP)

    IPI_INSTRUMENT_COUNT(KeGetCurrentPrcb()->Number, FlushSingleTb);

#endif

    //
    // Flush the specified entries from the TB on the current processor.
    // PowerPC hardware broadcasts if MP.
    //

    for (Index = 0; Index < Number; Index += 1) {
        KiFlushSingleTb(Invalid, Virtual[Index]);
    }

    return;
}

HARDWARE_PTE
KeFlushSingleTb (
    IN PVOID Virtual,
    IN BOOLEAN Invalid,
    IN BOOLEAN AllProcessors,
    IN PHARDWARE_PTE PtePointer,
    IN HARDWARE_PTE PteValue
    )
{

    HARDWARE_PTE OldPte;

    ASSERT(KeGetCurrentIrql() >= DISPATCH_LEVEL);

#if defined(_COLLECT_FLUSH_SINGLE_CALLDATA_)

    RECORD_CALL_DATA(&KiFlushSingleCallData);

#endif

    //
    // Capture the previous contents of the page table entry and set the
    // page table entry to the new value.
    //

    OldPte = *PtePointer;
    *PtePointer = PteValue;

#if !defined(NT_UP)

    IPI_INSTRUMENT_COUNT(KeGetCurrentPrcb()->Number, FlushSingleTb);

#endif

    //
    // Flush the specified entry from the TB on the current processor.
    // PowerPC hardware broadcasts if MP.
    //

    KiFlushSingleTb(Invalid, Virtual);

    return OldPte;
}
