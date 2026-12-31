// SPDX-License-Identifier: GPL-2.0-only
// Diagnostic-only, single-CPU PowerXP driver. No PMU vector or raw SPR API.
#include <ntddk.h>
#include <runtime.h>

#define READ_SPR(n) ({ ULONG value; __asm__ volatile("mfspr %0," #n : "=r"(value) :: "memory"); value; })
#define WRITE_SPR(n, v) __asm__ volatile("mtspr " #n ",%0" :: "r"((ULONG)(v)) : "memory")

static void G4Barrier(void) { __asm__ volatile("sync; isync" ::: "memory"); }
static ULONGLONG G4Time(void) { return KeQueryPerformanceCounter(NULL).QuadPart; }

#include "counters.h"
C_ASSERT(sizeof(G4_SNAPSHOT) == 240);

static G4_MONITOR Monitor;
static KTIMER Timer;
static KDPC PollDpc;
static ULONG Support, Pvr, MaxTicks;

// A CPUMask of 1 is required before any PMU access. DISPATCH_LEVEL
// serializes IRPs with the DPC on this UP HAL. Use a lock for the
// client count and status even on unsupported SMP configurations.
static KSPIN_LOCK Lock;

static VOID Poll(PKDPC Dpc, PVOID Context, PVOID Arg1, PVOID Arg2)
{
    KeAcquireSpinLockAtDpcLevel(&Lock);
    if (Monitor.Total.Clients) G4Poll(&Monitor, TRUE);
    KeReleaseSpinLockFromDpcLevel(&Lock);
}

static VOID AcquireMonitor(PFILE_OBJECT File)
{
    LARGE_INTEGER due;
    if (!Monitor.Total.Clients) {
        RtlZeroMemory(&Monitor, sizeof(Monitor));
        Monitor.Total.Version = 1;
        Monitor.Total.Pvr = Pvr;
        Monitor.Total.Status = Support;
        Monitor.MaxTicks = MaxTicks;
        G4Start(&Monitor);
        if (Monitor.Total.Status == G4_ACTIVE) {
            due.QuadPart = -100000; // 10 ms, existing system timer queue
            KeSetTimerEx(&Timer, due, 10, &PollDpc);
        }
    }
    Monitor.Total.Clients++;
    File->FsContext = &Monitor;
}

static VOID ReleaseMonitor(PFILE_OBJECT File)
{
    if (File->FsContext != &Monitor) return;
    File->FsContext = NULL;
    if (--Monitor.Total.Clients == 0) {
        KeCancelTimer(&Timer);
        G4Stop(&Monitor);
    }
}

static NTSTATUS Dispatch(PDEVICE_OBJECT Device, PIRP Irp)
{
    PIO_STACK_LOCATION sp = IoGetCurrentIrpStackLocation(Irp);
    PFILE_OBJECT file = sp->FileObject;
    NTSTATUS status = STATUS_SUCCESS;
    ULONG bytes = 0;
    KIRQL old;
    LUID tcb = {SE_TCB_PRIVILEGE, 0};

    switch (sp->MajorFunction) {
    case IRP_MJ_CREATE:
        // PowerXP runs the test desktop as SYSTEM. Restrict the CPU-wide
        // diagnostic to callers with its enabled trusted-computing privilege.
        if (file->FileName.Length || !SeSinglePrivilegeCheck(tcb, Irp->RequestorMode)) {
            status = STATUS_ACCESS_DENIED;
            break;
        }
        KeAcquireSpinLock(&Lock, &old);
        AcquireMonitor(file);
        KeReleaseSpinLock(&Lock, old);
        break;
    case IRP_MJ_READ:
        if (sp->Parameters.Read.Length < sizeof(G4_SNAPSHOT) || !Irp->AssociatedIrp.SystemBuffer) {
            status = STATUS_BUFFER_TOO_SMALL;
            break;
        }
        KeAcquireSpinLock(&Lock, &old);
        if (file->FsContext == &Monitor) {
            G4Poll(&Monitor, FALSE);
            bytes = sizeof(G4_SNAPSHOT);
            RtlCopyMemory(Irp->AssociatedIrp.SystemBuffer, &Monitor.Total, bytes);
        } else {
            status = STATUS_FILE_CLOSED;
        }
        KeReleaseSpinLock(&Lock, old);
        break;
    case IRP_MJ_CLEANUP:
    case IRP_MJ_CLOSE:
        KeAcquireSpinLock(&Lock, &old);
        ReleaseMonitor(file);
        KeReleaseSpinLock(&Lock, old);
        break;
    default:
        status = STATUS_INVALID_DEVICE_REQUEST;
    }
    Irp->IoStatus.Status = status;
    Irp->IoStatus.Information = bytes;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    return status;
}

NTSTATUS DriverEntry(PDRIVER_OBJECT Driver, PUNICODE_STRING RegistryPath)
{
    PDEVICE_OBJECT device;
    UNICODE_STRING name;
    NTSTATUS status;
    LARGE_INTEGER frequency;
    ULONG runtime = (ULONG)RUNTIME_BLOCK;
    BOOLEAN valid = runtime >= 0x80000000u && runtime < 0x81000000u && !(runtime & 3);
    Pvr = READ_SPR(287);
    KeQueryPerformanceCounter(&frequency);
    MaxTicks = frequency.LowPart / 4;
    Support = G4Support(Pvr, KeQueryActiveProcessors(), valid && MaxTicks,
                        valid && RUNTIME_BLOCK[RUNTIME_IN_EMULATOR] != NULL);
    KeInitializeSpinLock(&Lock);
    KeInitializeDpc(&PollDpc, Poll, NULL);
    KeInitializeTimer(&Timer);
    Driver->MajorFunction[IRP_MJ_CREATE] = Dispatch;
    Driver->MajorFunction[IRP_MJ_READ] = Dispatch;
    Driver->MajorFunction[IRP_MJ_CLEANUP] = Dispatch;
    Driver->MajorFunction[IRP_MJ_CLOSE] = Dispatch;
    RtlInitUnicodeString(&name, L"\\Device\\G4Pmu");
    status = IoCreateDevice(Driver, 0, &name, FILE_DEVICE_UNKNOWN, FILE_DEVICE_SECURE_OPEN, FALSE, &device);
    if (!NT_SUCCESS(status)) return status;
    device->Flags |= DO_BUFFERED_IO;
    device->Flags &= ~DO_DEVICE_INITIALIZING;
    DbgPrint("[g4pmu] PVR %08lx capability %lu\n", Pvr, Support);
    return STATUS_SUCCESS;
}
