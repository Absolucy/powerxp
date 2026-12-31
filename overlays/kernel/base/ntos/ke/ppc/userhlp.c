/*++

Module Name:

    userhlp.c

Abstract:

    PowerXP kernel-owned user-mode helper setup (0xFFFFEC00 in KIPCR2) and
    NtPowerXpCompareExchange64 (Table 3, service 0x3000) implementation.

Environment:

    Kernel mode only.

--*/

#include "ki.h"
#pragma hdrstop
#define _KXPPC_C_HEADER_
#include "kxppc.h"

extern UCHAR KiPowerXpUserHelperCodeStart[];
extern UCHAR KiPowerXpRasStartTemplate[];
extern UCHAR KiPowerXpRasCommitTemplate[];
extern UCHAR KiPowerXpSyscallEntryTemplate[];
extern UCHAR KiPowerXpUserHelperCodeEnd[];

extern ULONG_PTR KiPowerXpServiceTable[];
extern UCHAR KiPowerXpArgumentTable[];
extern ULONG KiPowerXpServiceLimit;

BOOLEAN KiPowerXpDisableRas = FALSE;

static ULONG KiPowerXpSyscallEntryVa = 0;

#if !defined(NT_UP)
static KSPIN_LOCK KiPowerXpCas64Lock;

typedef struct _POWERXP_CAS64_IPI_CTX {
    volatile LONG Entered;
    volatile LONG Release;
} POWERXP_CAS64_IPI_CTX, *PPOWERXP_CAS64_IPI_CTX;

static VOID
KiPowerXpCas64IpiTarget (
    IN PKIPI_CONTEXT SignalDone,
    IN PVOID Parameter1,
    IN PVOID Parameter2,
    IN PVOID Parameter3
    )
{
    PPOWERXP_CAS64_IPI_CTX Ctx = (PPOWERXP_CAS64_IPI_CTX)Parameter1;

    UNREFERENCED_PARAMETER(Parameter2);
    UNREFERENCED_PARAMETER(Parameter3);

    __asm__ volatile("sync" ::: "memory");
    InterlockedIncrement(&Ctx->Entered);
    while (Ctx->Release == 0) {
        __asm__ volatile("" ::: "memory");
    }
    __asm__ volatile("sync" ::: "memory");
    KiIpiSignalPacketDone(SignalDone);
}
#endif

static ULONG
KiPowerXpDoCas64 (
    IN volatile UCHAR *Ptr1,
    IN ULONG Len1,
    IN volatile UCHAR *Ptr2,
    IN ULONG ExpectedLo,
    IN ULONG ExpectedHi,
    IN ULONG DesiredLo,
    IN ULONG DesiredHi,
    OUT PULONG ObservedLo,
    OUT PULONG ObservedHi
    )
{
    ULONG Lo;
    ULONG Hi;
    ULONG Exchanged = 0;

    __asm__ volatile("sync" ::: "memory");

    if (Len1 == 8UL) {
        if ((((ULONG_PTR)Ptr1) & 3UL) == 0UL) {
            volatile ULONG *W = (volatile ULONG *)Ptr1;
            Lo = W[0];
            Hi = W[1];
            if ((Lo == ExpectedLo) && (Hi == ExpectedHi)) {
                W[0] = DesiredLo;
                W[1] = DesiredHi;
                Exchanged = 1;
            }
        } else {
            Lo = ((ULONG)Ptr1[0]) |
                 (((ULONG)Ptr1[1]) << 8) |
                 (((ULONG)Ptr1[2]) << 16) |
                 (((ULONG)Ptr1[3]) << 24);
            Hi = ((ULONG)Ptr1[4]) |
                 (((ULONG)Ptr1[5]) << 8) |
                 (((ULONG)Ptr1[6]) << 16) |
                 (((ULONG)Ptr1[7]) << 24);
            if ((Lo == ExpectedLo) && (Hi == ExpectedHi)) {
                Ptr1[0] = (UCHAR)(DesiredLo);
                Ptr1[1] = (UCHAR)(DesiredLo >> 8);
                Ptr1[2] = (UCHAR)(DesiredLo >> 16);
                Ptr1[3] = (UCHAR)(DesiredLo >> 24);
                Ptr1[4] = (UCHAR)(DesiredHi);
                Ptr1[5] = (UCHAR)(DesiredHi >> 8);
                Ptr1[6] = (UCHAR)(DesiredHi >> 16);
                Ptr1[7] = (UCHAR)(DesiredHi >> 24);
                Exchanged = 1;
            }
        }
    } else {
        UCHAR Buf[8];
        ULONG i;

        for (i = 0; i < Len1; i++) {
            Buf[i] = Ptr1[i];
        }
        for (i = 0; i < (8UL - Len1); i++) {
            Buf[Len1 + i] = Ptr2[i];
        }

        Lo = ((ULONG)Buf[0]) |
             (((ULONG)Buf[1]) << 8) |
             (((ULONG)Buf[2]) << 16) |
             (((ULONG)Buf[3]) << 24);
        Hi = ((ULONG)Buf[4]) |
             (((ULONG)Buf[5]) << 8) |
             (((ULONG)Buf[6]) << 16) |
             (((ULONG)Buf[7]) << 24);

        if ((Lo == ExpectedLo) && (Hi == ExpectedHi)) {
            Buf[0] = (UCHAR)(DesiredLo);
            Buf[1] = (UCHAR)(DesiredLo >> 8);
            Buf[2] = (UCHAR)(DesiredLo >> 16);
            Buf[3] = (UCHAR)(DesiredLo >> 24);
            Buf[4] = (UCHAR)(DesiredHi);
            Buf[5] = (UCHAR)(DesiredHi >> 8);
            Buf[6] = (UCHAR)(DesiredHi >> 16);
            Buf[7] = (UCHAR)(DesiredHi >> 24);

            for (i = 0; i < Len1; i++) {
                Ptr1[i] = Buf[i];
            }
            for (i = 0; i < (8UL - Len1); i++) {
                Ptr2[i] = Buf[Len1 + i];
            }
            Exchanged = 1;
        }
    }

    __asm__ volatile("sync" ::: "memory");

    *ObservedLo = Lo;
    *ObservedHi = Hi;
    return Exchanged;
}

static LONG
KiPowerXpFaultFilter (
    IN PEXCEPTION_POINTERS ExceptionPointers,
    IN ULONG_PTR FaultAddr,
    OUT PEXCEPTION_RECORD OutRecord
    )
{
    PEXCEPTION_RECORD Src = ExceptionPointers->ExceptionRecord;

    RtlZeroMemory(OutRecord, sizeof(*OutRecord));
    OutRecord->ExceptionCode = Src->ExceptionCode;
    OutRecord->ExceptionFlags = 0;
    OutRecord->ExceptionRecord = NULL;
    OutRecord->ExceptionAddress = (PVOID)KiPowerXpSyscallEntryVa;
    OutRecord->NumberParameters = Src->NumberParameters;
    if (OutRecord->NumberParameters > EXCEPTION_MAXIMUM_PARAMETERS) {
        OutRecord->NumberParameters = EXCEPTION_MAXIMUM_PARAMETERS;
    }
    if (OutRecord->NumberParameters != 0) {
        RtlCopyMemory(OutRecord->ExceptionInformation,
                      Src->ExceptionInformation,
                      OutRecord->NumberParameters * sizeof(ULONG_PTR));
    }
    // MmProbeAndLockPages raises ExRaiseStatus(ProbeStatus) with 0 parameters;
    // populate write-access and exact faulting page address so user SEH sees a
    // standard NT memory-fault ExceptionRecord.
    if ((OutRecord->NumberParameters < 2) &&
        ((OutRecord->ExceptionCode == STATUS_ACCESS_VIOLATION) ||
         (OutRecord->ExceptionCode == STATUS_GUARD_PAGE_VIOLATION))) {
        OutRecord->NumberParameters = 2;
        OutRecord->ExceptionInformation[0] = 1;
        OutRecord->ExceptionInformation[1] = FaultAddr;
    }
    return EXCEPTION_EXECUTE_HANDLER;
}

static BOOLEAN
KiPowerXpFinishFault (
    IN PKTRAP_FRAME TrapFrame,
    IN ULONG Flags,
    IN OUT PEXCEPTION_RECORD ExceptionRecord,
    OUT PNTSTATUS ReturnStatus
    )
{
    if ((Flags & POWERXP_CAS64_RAISE_ON_FAULT) != 0) {
        // Reconstruct caller TOC/LR saved in r9/r10 and scrub volatile state
        // that KiSystemServiceDispatch did not capture.
        TrapFrame->Gpr2 = TrapFrame->Gpr9;
        TrapFrame->Lr = TrapFrame->Gpr10;
        TrapFrame->Iar = KiPowerXpSyscallEntryVa;
        TrapFrame->Gpr0 = 0;
        TrapFrame->Gpr11 = 0;
        TrapFrame->Gpr12 = 0;
        TrapFrame->Cr = 0;
        TrapFrame->Ctr = 0;
        TrapFrame->Xer = 0;
        RtlZeroMemory(&TrapFrame->Fpr0, sizeof(DOUBLE) * 14);
        *ReturnStatus = ExceptionRecord->ExceptionCode;
        return TRUE;
    }

    TrapFrame->Gpr4 = (ExceptionRecord->NumberParameters >= 2)
        ? (ULONG)ExceptionRecord->ExceptionInformation[1]
        : TrapFrame->Gpr3;
    TrapFrame->Gpr5 = (ExceptionRecord->NumberParameters >= 1)
        ? (ULONG)ExceptionRecord->ExceptionInformation[0]
        : 1UL;
    TrapFrame->Gpr6 = 0;
    *ReturnStatus = ExceptionRecord->ExceptionCode;
    return FALSE;
}

BOOLEAN
KiPowerXpCompareExchange64 (
    IN PKTRAP_FRAME TrapFrame,
    OUT PEXCEPTION_RECORD ExceptionRecord,
    OUT PNTSTATUS ReturnStatus
    )
{
    ULONG_PTR UserAddr;
    ULONG_PTR Page1;
    ULONG_PTR Page2;
    ULONG Len1;
    ULONG ExpectedLo;
    ULONG ExpectedHi;
    ULONG DesiredLo;
    ULONG DesiredHi;
    ULONG Flags;
    ULONG MdlBuf1[(sizeof(MDL) + sizeof(ULONG) - 1) / sizeof(ULONG) + 2];
    ULONG MdlBuf2[(sizeof(MDL) + sizeof(ULONG) - 1) / sizeof(ULONG) + 2];
    PMDL Mdl1 = (PMDL)MdlBuf1;
    PMDL Mdl2 = (PMDL)MdlBuf2;
    BOOLEAN Locked1 = FALSE;
    BOOLEAN Locked2 = FALSE;
    volatile UCHAR *KernelVa1 = NULL;
    volatile UCHAR *KernelVa2 = NULL;
    ULONG ObservedLo = 0;
    ULONG ObservedHi = 0;
    ULONG Exchanged = 0;

    if (KeGetPreviousMode() == KernelMode) {
        *ReturnStatus = STATUS_INVALID_PARAMETER;
        return FALSE;
    }

    UserAddr = (ULONG_PTR)TrapFrame->Gpr3;
    ExpectedLo = TrapFrame->Gpr4;
    ExpectedHi = TrapFrame->Gpr5;
    DesiredLo = TrapFrame->Gpr6;
    DesiredHi = TrapFrame->Gpr7;
    Flags = TrapFrame->Gpr8;

    if ((Flags & ~POWERXP_CAS64_RAISE_ON_FAULT) != 0) {
        *ReturnStatus = STATUS_INVALID_PARAMETER;
        return FALSE;
    }

    if ((UserAddr == 0) || (UserAddr > ((ULONG_PTR)MM_USER_PROBE_ADDRESS - 8UL))) {
        RtlZeroMemory(ExceptionRecord, sizeof(*ExceptionRecord));
        ExceptionRecord->ExceptionCode = STATUS_ACCESS_VIOLATION;
        ExceptionRecord->ExceptionAddress = (PVOID)KiPowerXpSyscallEntryVa;
        ExceptionRecord->NumberParameters = 2;
        ExceptionRecord->ExceptionInformation[0] = 1;
        ExceptionRecord->ExceptionInformation[1] = UserAddr;
        return KiPowerXpFinishFault(TrapFrame, Flags, ExceptionRecord, ReturnStatus);
    }

    Page1 = UserAddr & ~(ULONG_PTR)(PAGE_SIZE - 1);
    Page2 = (UserAddr + 7UL) & ~(ULONG_PTR)(PAGE_SIZE - 1);
    Len1 = (Page1 == Page2) ? 8UL : (ULONG)(Page2 - UserAddr);

    // Probe and lock each spanned page separately so a page-2 fault reports
    // Page2 as the exact faulting address and avoids double-faulting guard pages.
    MmInitializeMdl(Mdl1, (PVOID)UserAddr, Len1);
    try {
        MmProbeAndLockPages(Mdl1, UserMode, IoModifyAccess);
        Locked1 = TRUE;
    } except (KiPowerXpFaultFilter(GetExceptionInformation(), UserAddr, ExceptionRecord)) {
        return KiPowerXpFinishFault(TrapFrame, Flags, ExceptionRecord, ReturnStatus);
    }

    if (Len1 < 8UL) {
        MmInitializeMdl(Mdl2, (PVOID)Page2, 8UL - Len1);
        try {
            MmProbeAndLockPages(Mdl2, UserMode, IoModifyAccess);
            Locked2 = TRUE;
        } except (KiPowerXpFaultFilter(GetExceptionInformation(), Page2, ExceptionRecord)) {
            MmUnlockPages(Mdl1);
            return KiPowerXpFinishFault(TrapFrame, Flags, ExceptionRecord, ReturnStatus);
        }
    }

    // Use kernel mappings of the locked page(s) so concurrent user unmap or
    // working-set trimming cannot fault inside the non-preemptible section.
    KernelVa1 = (volatile UCHAR *)MmGetSystemAddressForMdlSafe(Mdl1, HighPagePriority);
    if (KernelVa1 == NULL) {
        if (Locked2) {
            MmUnlockPages(Mdl2);
        }
        MmUnlockPages(Mdl1);
        *ReturnStatus = STATUS_INSUFFICIENT_RESOURCES;
        return FALSE;
    }
    if (Locked2) {
        KernelVa2 = (volatile UCHAR *)MmGetSystemAddressForMdlSafe(Mdl2, HighPagePriority);
        if (KernelVa2 == NULL) {
            MmUnlockPages(Mdl2);
            MmUnlockPages(Mdl1);
            *ReturnStatus = STATUS_INSUFFICIENT_RESOURCES;
            return FALSE;
        }
    }

    // Warm the HPT translation(s) before disabling interrupts.
    (VOID)KernelVa1[0];
    (VOID)KernelVa1[Len1 - 1];
    if (Locked2) {
        (VOID)KernelVa2[0];
        (VOID)KernelVa2[8UL - Len1 - 1];
    }

#if !defined(NT_UP)
    if (KeNumberProcessors > 1) {
        KIRQL OldIrql;
        KIRQL SynchIrql;
        KAFFINITY TargetProcessors;

        KeAcquireSpinLock(&KiPowerXpCas64Lock, &OldIrql);
        SynchIrql = KeRaiseIrqlToSynchLevel();
        TargetProcessors = KeActiveProcessors & PCR->NotMember;

        if (TargetProcessors != 0) {
            POWERXP_CAS64_IPI_CTX Ctx;
            LONG TargetCount = 0;
            KAFFINITY Mask = TargetProcessors;
            BOOLEAN IntEnabled;

            while (Mask != 0) {
                TargetCount += (LONG)(Mask & 1);
                Mask >>= 1;
            }

            Ctx.Entered = 0;
            Ctx.Release = 0;
            KiIpiSendPacket(TargetProcessors,
                            KiPowerXpCas64IpiTarget,
                            &Ctx,
                            NULL,
                            NULL);
            while (Ctx.Entered < TargetCount) {
                __asm__ volatile("" ::: "memory");
            }

            IntEnabled = KiDisableInterrupts();
            Exchanged = KiPowerXpDoCas64(KernelVa1,
                                         Len1,
                                         KernelVa2,
                                         ExpectedLo,
                                         ExpectedHi,
                                         DesiredLo,
                                         DesiredHi,
                                         &ObservedLo,
                                         &ObservedHi);
            KiRestoreInterrupts(IntEnabled);

            Ctx.Release = 1;
            __asm__ volatile("sync" ::: "memory");
            KiIpiStallOnPacketTargets(TargetProcessors);
        } else {
            BOOLEAN IntEnabled = KiDisableInterrupts();
            Exchanged = KiPowerXpDoCas64(KernelVa1,
                                         Len1,
                                         KernelVa2,
                                         ExpectedLo,
                                         ExpectedHi,
                                         DesiredLo,
                                         DesiredHi,
                                         &ObservedLo,
                                         &ObservedHi);
            KiRestoreInterrupts(IntEnabled);
        }

        KeLowerIrql(SynchIrql);
        KeReleaseSpinLock(&KiPowerXpCas64Lock, OldIrql);
    } else
#endif
    {
        BOOLEAN IntEnabled = KiDisableInterrupts();
        Exchanged = KiPowerXpDoCas64(KernelVa1,
                                     Len1,
                                     KernelVa2,
                                     ExpectedLo,
                                     ExpectedHi,
                                     DesiredLo,
                                     DesiredHi,
                                     &ObservedLo,
                                     &ObservedHi);
        KiRestoreInterrupts(IntEnabled);
    }

    if (Locked2) {
        MmUnlockPages(Mdl2);
    }
    if (Locked1) {
        MmUnlockPages(Mdl1);
    }

    TrapFrame->Gpr4 = ObservedLo;
    TrapFrame->Gpr5 = ObservedHi;
    TrapFrame->Gpr6 = Exchanged;
    *ReturnStatus = STATUS_SUCCESS;
    return FALSE;
}

VOID
KiPowerXpInitUserHelpers (
    VOID
    )
{
    PPOWERXP_USER_HELPER_HEADER Header =
        (PPOWERXP_USER_HELPER_HEADER)POWERXP_USER_HELPER_VA;
    ULONG CodeSize = (ULONG)(KiPowerXpUserHelperCodeEnd - KiPowerXpUserHelperCodeStart);
    ULONG RasStartOff = (ULONG)(KiPowerXpRasStartTemplate - KiPowerXpUserHelperCodeStart);
    ULONG RasCommitOff = (ULONG)(KiPowerXpRasCommitTemplate - KiPowerXpUserHelperCodeStart);
    ULONG SyscallOff = (ULONG)(KiPowerXpSyscallEntryTemplate - KiPowerXpUserHelperCodeStart);
    BOOLEAN UseRas = (KeNumberProcessors == 1) && (!KiPowerXpDisableRas);

    ASSERT(sizeof(POWERXP_USER_HELPER_HEADER) == 0x40);
    ASSERT((0x40UL + CodeSize) <= POWERXP_USER_HELPER_MAX_SIZE);

#if !defined(NT_UP)
    KeInitializeSpinLock(&KiPowerXpCas64Lock);
#endif

    if (!KeAddSystemServiceTable(KiPowerXpServiceTable,
                                 NULL,
                                 KiPowerXpServiceLimit,
                                 KiPowerXpArgumentTable,
                                 POWERXP_SERVICE_TABLE_INDEX)) {
        DbgPrint("[powerxp] failed to register extension service table 3\n");
        return;
    }

    RtlZeroMemory((PVOID)POWERXP_USER_HELPER_VA, POWERXP_USER_HELPER_MAX_SIZE);
    RtlCopyMemory((PVOID)POWERXP_USER_HELPER_CODE_VA,
                  KiPowerXpUserHelperCodeStart,
                  CodeSize);

    KiPowerXpSyscallEntryVa = POWERXP_USER_HELPER_CODE_VA + SyscallOff;

    if (!UseRas) {
        // Patch entry word to `b KiPowerXpSyscallEntryTemplate` so callers
        // transparently take the SMP/syscall path without changing addresses.
        *(PULONG)POWERXP_USER_HELPER_CODE_VA =
            0x48000000UL | (SyscallOff & 0x03FFFFFCUL);
    }

    Header->Version = POWERXP_USER_HELPER_VERSION;
    Header->HeaderSize = sizeof(POWERXP_USER_HELPER_HEADER);
    Header->Features = POWERXP_UHF_CMPXCHG64_SYSCALL |
                       (UseRas ? POWERXP_UHF_CMPXCHG64_RAS : 0UL);
    Header->Cmpxchg64Entry = POWERXP_USER_HELPER_CODE_VA;
    Header->Cmpxchg64Syscall = POWERXP_SYS_CMPXCHG64;
    Header->RasStart = UseRas ? (POWERXP_USER_HELPER_CODE_VA + RasStartOff) : 0UL;
    Header->RasCommit = UseRas ? (POWERXP_USER_HELPER_CODE_VA + RasCommitOff) : 0UL;
    Header->HelperEnd = POWERXP_USER_HELPER_CODE_VA + CodeSize;
    Header->Cmpxchg64SyscallEntry = KiPowerXpSyscallEntryVa;

    // Publish Magic after the code and metadata are written and cache-flushed.
    KeSweepIcacheRange(TRUE,
                       (PVOID)POWERXP_USER_HELPER_VA,
                       POWERXP_USER_HELPER_MAX_SIZE);
    __asm__ volatile("sync" ::: "memory");
    Header->Magic = POWERXP_USER_HELPER_MAGIC;
    KeSweepIcacheRange(TRUE,
                       (PVOID)POWERXP_USER_HELPER_VA,
                       sizeof(POWERXP_USER_HELPER_HEADER));

    DbgPrint("[powerxp] user helper @ %08lx (syscall=%04lx, ras=%s, range=%08lx..%08lx)\n",
             POWERXP_USER_HELPER_VA,
             POWERXP_SYS_CMPXCHG64,
             UseRas ? "on" : "off",
             Header->RasStart,
             Header->RasCommit);
}
