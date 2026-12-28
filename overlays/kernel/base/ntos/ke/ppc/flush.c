/*++

Copyright (c) 1990  Microsoft Corporation

Module Name:

    flush.c

Abstract:

    This module implements PowerPC machine dependent kernel functions to flush
    the data and instruction caches and to flush I/O buffers.

Environment:

    Kernel mode only.

--*/

#include "ki.h"

VOID
KiChangeColorPageTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID NewColor,
    IN PVOID OldColor,
    IN PVOID PageFrame
    );

VOID
KiSweepDcacheTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID Parameter1,
    IN PVOID Parameter2,
    IN PVOID Parameter3
    );

VOID
KiSweepIcacheTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID Parameter1,
    IN PVOID Parameter2,
    IN PVOID Parameter3
    );

VOID
KiSweepIcacheRangeTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID BaseAddress,
    IN PVOID Length,
    IN PVOID Parameter3
    );

VOID
KiFlushIoBuffersTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID Mdl,
    IN PVOID ReadOperation,
    IN PVOID DmaOperation
    );

VOID
KeChangeColorPage (
    IN PVOID NewColor,
    IN PVOID OldColor,
    IN ULONG PageFrame
    )
{

    KIRQL OldIrql;
    KAFFINITY TargetProcessors;

    ASSERT(KeGetCurrentIrql() <= SYNCH_LEVEL);

#if !defined(NT_UP)

    OldIrql = KeRaiseIrqlToSynchLevel();

    TargetProcessors = KeActiveProcessors & PCR->NotMember;
    if (TargetProcessors != 0) {
        KiIpiSendPacket(TargetProcessors,
                        KiChangeColorPageTarget,
                        (PVOID)NewColor,
                        (PVOID)OldColor,
                        (PVOID)(ULONG_PTR)PageFrame);
    }

#endif

#ifdef COLORED_PAGES
    HalChangeColorPage(NewColor, OldColor, PageFrame);
#else
    UNREFERENCED_PARAMETER(NewColor);
    UNREFERENCED_PARAMETER(OldColor);
    UNREFERENCED_PARAMETER(PageFrame);
#endif

#if !defined(NT_UP)

    if (TargetProcessors != 0) {
        KiIpiStallOnPacketTargets(TargetProcessors);
    }

    KeLowerIrql(OldIrql);

#endif

    return;
}

VOID
KiChangeColorPageTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID NewColor,
    IN PVOID OldColor,
    IN PVOID PageFrame
    )
{

    UNREFERENCED_PARAMETER(NewColor);
    UNREFERENCED_PARAMETER(OldColor);
    UNREFERENCED_PARAMETER(PageFrame);

#if !defined(NT_UP)

#ifdef COLORED_PAGES
    HalChangeColorPage(NewColor, OldColor, (ULONG)(ULONG_PTR)PageFrame);
#endif

    KiIpiSignalPacketDone(SignalDone);

#else

    UNREFERENCED_PARAMETER(SignalDone);

#endif

    return;
}

VOID
KeSweepDcache (
    IN BOOLEAN AllProcessors
    )
{

    KIRQL OldIrql;
    KAFFINITY TargetProcessors;

    UNREFERENCED_PARAMETER(AllProcessors);
    ASSERT(KeGetCurrentIrql() <= SYNCH_LEVEL);

#if !defined(NT_UP)

    OldIrql = KeRaiseIrqlToSynchLevel();

    TargetProcessors = KeActiveProcessors & PCR->NotMember;
    if (TargetProcessors != 0) {
        KiIpiSendPacket(TargetProcessors,
                        KiSweepDcacheTarget,
                        NULL,
                        NULL,
                        NULL);
    }

#endif

    HalSweepDcache();

#if !defined(NT_UP)

    if (TargetProcessors != 0) {
        KiIpiStallOnPacketTargets(TargetProcessors);
    }

    KeLowerIrql(OldIrql);

#endif

    return;
}

VOID
KiSweepDcacheTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID Parameter1,
    IN PVOID Parameter2,
    IN PVOID Parameter3
    )
{

    UNREFERENCED_PARAMETER(Parameter1);
    UNREFERENCED_PARAMETER(Parameter2);
    UNREFERENCED_PARAMETER(Parameter3);

#if !defined(NT_UP)

    HalSweepDcache();
    KiIpiSignalPacketDone(SignalDone);

#else

    UNREFERENCED_PARAMETER(SignalDone);

#endif

    return;
}

VOID
KeSweepIcache (
    IN BOOLEAN AllProcessors
    )
{

    KIRQL OldIrql;
    KAFFINITY TargetProcessors;

    UNREFERENCED_PARAMETER(AllProcessors);
    ASSERT(KeGetCurrentIrql() <= SYNCH_LEVEL);

#if !defined(NT_UP)

    OldIrql = KeRaiseIrqlToSynchLevel();

    TargetProcessors = KeActiveProcessors & PCR->NotMember;
    if (TargetProcessors != 0) {
        KiIpiSendPacket(TargetProcessors,
                        KiSweepIcacheTarget,
                        NULL,
                        NULL,
                        NULL);
    }

#endif

    if (((KeGetPvr() >> 16) & 0xffff) > 1) {
        HalSweepDcache();
    }

    HalSweepIcache();

#if !defined(NT_UP)

    if (TargetProcessors != 0) {
        KiIpiStallOnPacketTargets(TargetProcessors);
    }

    KeLowerIrql(OldIrql);

#endif

    return;
}

VOID
KiSweepIcacheTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID Parameter1,
    IN PVOID Parameter2,
    IN PVOID Parameter3
    )
{

    UNREFERENCED_PARAMETER(Parameter1);
    UNREFERENCED_PARAMETER(Parameter2);
    UNREFERENCED_PARAMETER(Parameter3);

    if (((KeGetPvr() >> 16) & 0xffff) > 1) {
        HalSweepDcache();
    }

#if !defined(NT_UP)

    HalSweepIcache();
    KiIpiSignalPacketDone(SignalDone);

#else

    UNREFERENCED_PARAMETER(SignalDone);

#endif

    return;
}

VOID
KeSweepIcacheRange (
    IN BOOLEAN AllProcessors,
    IN PVOID BaseAddress,
    IN ULONG_PTR Length
    )
{

    ULONG Offset;
    ULONG ProcessorType;
    ULONG DcacheAlignment;
    ULONG IcacheAlignment;

    ASSERT(KeGetCurrentIrql() <= SYNCH_LEVEL);

    if (Length > PCR->FirstLevelIcacheSize) {
        KeSweepIcache(AllProcessors);
        return;
    }

    ProcessorType = KeGetPvr() >> 16;

    if (ProcessorType != 1) {

        //
        // PowerPC 601 has a unified cache; all others have split caches.
        // Push D-cache lines before invalidating I-cache lines.
        //

        DcacheAlignment = PCR->DcacheAlignment;
        Offset = (ULONG)BaseAddress & DcacheAlignment;
        HalSweepDcacheRange(
            (PVOID)((ULONG)BaseAddress & ~DcacheAlignment),
            (Offset + (ULONG)Length + DcacheAlignment) & ~DcacheAlignment);
    }

    IcacheAlignment = PCR->IcacheAlignment;
    Offset = (ULONG)BaseAddress & IcacheAlignment;
    HalSweepIcacheRange((PVOID)((ULONG)BaseAddress & ~IcacheAlignment),
                        (Offset + (ULONG)Length + IcacheAlignment) & ~IcacheAlignment);

    return;
}

VOID
KeFlushIcacheRange (
    IN BOOLEAN AllProcessors,
    IN PVOID BaseAddress,
    IN ULONG_PTR Length
    )
{

    KeSweepIcacheRange(AllProcessors, BaseAddress, Length);
    return;
}

VOID
KiSweepIcacheRangeTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID BaseAddress,
    IN PVOID Length,
    IN PVOID Parameter3
    )
{

    UNREFERENCED_PARAMETER(SignalDone);
    UNREFERENCED_PARAMETER(BaseAddress);
    UNREFERENCED_PARAMETER(Length);
    UNREFERENCED_PARAMETER(Parameter3);
    return;
}

VOID
KeFlushIoBuffers (
    IN PMDL Mdl,
    IN BOOLEAN ReadOperation,
    IN BOOLEAN DmaOperation
    )
{

    KIRQL OldIrql;
    KAFFINITY TargetProcessors;
    ULONG MaxLocalSweep;

    ASSERT(KeGetCurrentIrql() <= SYNCH_LEVEL);

    if (DmaOperation != FALSE) {
        if (ReadOperation != FALSE) {

#if DBG
            if ((KiDmaIoCoherency & DMA_READ_ICACHE_INVALIDATE) != 0) {
                ASSERT((KiDmaIoCoherency & DMA_READ_DCACHE_INVALIDATE) != 0);
                return;
            }
#endif

            if ((Mdl->MdlFlags & MDL_IO_PAGE_READ) == 0) {
                ASSERT((KiDmaIoCoherency & DMA_READ_DCACHE_INVALIDATE) != 0);
                return;
            }

        } else if ((KiDmaIoCoherency & DMA_WRITE_DCACHE_SNOOP) != 0) {
            return;
        }

    } else if ((Mdl->MdlFlags & MDL_IO_PAGE_READ) == 0) {
        return;
    }

    if ((KeGetPvr() >> 16) == 1) {
        return;
    }

    MaxLocalSweep = PCR->FirstLevelDcacheSize;

#if !defined(NT_UP)

    MaxLocalSweep *= KeNumberProcessors;

#endif

    if (Mdl->ByteCount > MaxLocalSweep) {
        OldIrql = KeRaiseIrqlToSynchLevel();

#if !defined(NT_UP)

        TargetProcessors = KeActiveProcessors & PCR->NotMember;
        if (TargetProcessors != 0) {
            KiIpiSendPacket(TargetProcessors,
                            KiFlushIoBuffersTarget,
                            (PVOID)Mdl,
                            (PVOID)(ULONG_PTR)ReadOperation,
                            (PVOID)(ULONG_PTR)DmaOperation);
        }

#endif

        HalSweepDcache();
        HalSweepIcache();

#if !defined(NT_UP)

        if (TargetProcessors != 0) {
            KiIpiStallOnPacketTargets(TargetProcessors);
        }

#endif

        KeLowerIrql(OldIrql);
        return;
    }

    HalFlushIoBuffers(Mdl, ReadOperation, DmaOperation);
    return;
}

VOID
KiFlushIoBuffersTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID Mdl,
    IN PVOID ReadOperation,
    IN PVOID DmaOperation
    )
{

    UNREFERENCED_PARAMETER(Mdl);
    UNREFERENCED_PARAMETER(ReadOperation);
    UNREFERENCED_PARAMETER(DmaOperation);

#if !defined(NT_UP)

    HalSweepDcache();
    HalSweepIcache();
    KiIpiSignalPacketDone(SignalDone);

#else

    UNREFERENCED_PARAMETER(SignalDone);

#endif

    return;
}
