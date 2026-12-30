/*++

Module Name:

    altivec.c

Abstract:

    PowerPC G4 AltiVec (VMX) lazy user-mode activation and kernel-mode
    save/restore support for Windows XP (NT 5.1).

Environment:

    Kernel mode only.

--*/

#include "ki.h"
#pragma hdrstop
#define _KXPPC_C_HEADER_
#include "kxppc.h"

typedef char _KiAltivecCheckVscr[(FIELD_OFFSET(KALTIVEC_STATE, Vscr) == 0x200) ? 1 : -1];
typedef char _KiAltivecCheckVrsave[(FIELD_OFFSET(KALTIVEC_STATE, Vrsave) == 0x210) ? 1 : -1];

static __inline PKALTIVEC_STATE
KiAlignAltivecBuffer (
    IN PVOID Buffer
    )
{
    return (PKALTIVEC_STATE)(((ULONG_PTR)Buffer + 15UL) & ~15UL);
}

NTSTATUS
KiAltivecUnavailable (
    IN PKTRAP_FRAME TrapFrame
    )
{
    PKTHREAD Thread;
    PVOID Raw;
    PKALTIVEC_STATE SaveArea;
    KIRQL OldIrql;

    // Kernel code must opt in via KeSaveAltivecState so it cannot silently
    // clobber a user thread's live vector registers.
    if (!KiAltivecPresent || (TrapFrame->Msr & MSR_PR_MASK) == 0) {
        return STATUS_ILLEGAL_INSTRUCTION;
    }

    Thread = KeGetCurrentThread();

    if ((Thread->NpxState & KTHREAD_ALTIVEC_USER) != 0) {
        TrapFrame->Msr |= MSR_VEC_MASK;
        return STATUS_SUCCESS;
    }

    Raw = ExAllocatePoolWithTag(NonPagedPool, sizeof(KALTIVEC_STATE) + 16, 'XMVK');
    if (Raw == NULL) {
        return STATUS_INSUFFICIENT_RESOURCES;
    }

    SaveArea = KiAlignAltivecBuffer(Raw);
    RtlZeroMemory(SaveArea, sizeof(KALTIVEC_STATE));
    SaveArea->RawAllocation = Raw;

    // Block context switches while publishing the save area and initializing hardware.
    OldIrql = KeRaiseIrqlToDpcLevel();
    Thread->AltivecState = SaveArea;
    KiInitAltivecRegsUser();
    Thread->NpxState |= KTHREAD_ALTIVEC_USER;
    TrapFrame->Msr |= MSR_VEC_MASK;
    KeLowerIrql(OldIrql);

    return STATUS_SUCCESS;
}

NTSTATUS
KeSaveAltivecState (
    OUT PKALTIVEC_SAVE SaveArea
    )
{
    PKALTIVEC_STATE State;
    ULONG OldMsr;

    if (!KiAltivecPresent) {
        return STATUS_NOT_SUPPORTED;
    }

    if (SaveArea == NULL) {
        return STATUS_INVALID_PARAMETER;
    }

    State = KiAlignAltivecBuffer(SaveArea->Buffer);

    OldMsr = __builtin_get_msr();
    __builtin_set_msr(OldMsr & ~MASK_SPR(MSR_EE, 1));
    __builtin_isync();

    if ((PCR->OnInterruptStack != 0) || (KeGetCurrentIrql() > DISPATCH_LEVEL)) {
        // ISR or interrupt-stack DPC: cannot context switch, so save the live
        // hardware regs directly into the caller's frame and restore on exit.
        SaveArea->Previous = NULL;
        SaveArea->State = State;
        SaveArea->SavedMsr = OldMsr & MSR_VEC_MASK;
        SaveArea->Flags = KALTIVEC_SAVE_MAGIC | KALTIVEC_SAVE_INTERRUPT;
        KiSaveAltivecRegs(State);
        KiInitAltivecRegs();
    } else {
        PKTHREAD Thread = KeGetCurrentThread();
        PKALTIVEC_SAVE Prev = (PKALTIVEC_SAVE)Thread->KernelAltivecSave;

        SaveArea->Previous = Prev;
        SaveArea->State = State;
        SaveArea->SavedMsr = OldMsr & MSR_VEC_MASK;
        SaveArea->Flags = KALTIVEC_SAVE_MAGIC | KALTIVEC_SAVE_THREAD;

        if (Prev != NULL) {
            KiSaveAltivecRegs(Prev->State);
        } else if ((Thread->NpxState & KTHREAD_ALTIVEC_USER) != 0) {
            KiSaveAltivecRegs((PKALTIVEC_STATE)Thread->AltivecState);
        }

        Thread->KernelAltivecSave = SaveArea;
        Thread->NpxState |= KTHREAD_ALTIVEC_KERNEL;
        KiInitAltivecRegs();
    }

    __builtin_set_msr(OldMsr | MSR_VEC_MASK);
    __builtin_isync();
    return STATUS_SUCCESS;
}

NTSTATUS
KeRestoreAltivecState (
    IN PKALTIVEC_SAVE SaveArea
    )
{
    ULONG OldMsr;
    ULONG SavedMsr;
    ULONG Flags;

    if (!KiAltivecPresent) {
        return STATUS_NOT_SUPPORTED;
    }

    if (SaveArea == NULL) {
        return STATUS_INVALID_PARAMETER;
    }

    OldMsr = __builtin_get_msr();
    __builtin_set_msr(OldMsr & ~MASK_SPR(MSR_EE, 1));
    __builtin_isync();

    Flags = SaveArea->Flags;
    if ((Flags & KALTIVEC_SAVE_MAGIC_MASK) != KALTIVEC_SAVE_MAGIC) {
        KeBugCheckEx(UNEXPECTED_KERNEL_MODE_TRAP,
                     0x41560001UL,
                     (ULONG_PTR)SaveArea,
                     Flags,
                     0);
    }

    SavedMsr = SaveArea->SavedMsr;

    if ((Flags & KALTIVEC_SAVE_INTERRUPT) != 0) {
        KiRestoreAltivecRegs(SaveArea->State);
    } else {
        PKTHREAD Thread = KeGetCurrentThread();
        PKALTIVEC_SAVE Prev;

        if ((PKALTIVEC_SAVE)Thread->KernelAltivecSave != SaveArea) {
            KeBugCheckEx(UNEXPECTED_KERNEL_MODE_TRAP,
                         0x41560002UL,
                         (ULONG_PTR)SaveArea,
                         (ULONG_PTR)Thread->KernelAltivecSave,
                         0);
        }

        Prev = SaveArea->Previous;
        Thread->KernelAltivecSave = Prev;

        if (Prev != NULL) {
            KiRestoreAltivecRegs(Prev->State);
        } else {
            Thread->NpxState &= ~KTHREAD_ALTIVEC_KERNEL;
            if ((Thread->NpxState & KTHREAD_ALTIVEC_USER) != 0) {
                KiRestoreAltivecRegs((PKALTIVEC_STATE)Thread->AltivecState);
            } else {
                KiInitAltivecRegs();
            }
        }
    }

    SaveArea->Flags = 0;

    __builtin_set_msr((OldMsr & ~MSR_VEC_MASK) | (SavedMsr & MSR_VEC_MASK));
    __builtin_isync();
    return STATUS_SUCCESS;
}

VOID
KiRundownAltivec (
    IN PKTHREAD Thread
    )
{
    if (Thread->NpxState != 0) {
        Thread->KernelAltivecSave = NULL;
        Thread->NpxState = 0;
        if (KiAltivecPresent) {
            KiStopAltivecStreams();
        }
    }
}

VOID
KiFreeAltivecState (
    IN PKTHREAD Thread
    )
{
    PKALTIVEC_STATE SaveArea = (PKALTIVEC_STATE)Thread->AltivecState;

    if (SaveArea != NULL) {
        Thread->NpxState = 0;
        Thread->AltivecState = NULL;
        Thread->KernelAltivecSave = NULL;
        ExFreePool(SaveArea->RawAllocation);
    }
}
