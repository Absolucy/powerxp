#pragma once

#if defined(_PPC_)

typedef ULONG PFN_COUNT;
typedef LONG SPFN_NUMBER, *PSPFN_NUMBER;
typedef ULONG PFN_NUMBER, *PPFN_NUMBER;

#define PAGE_SIZE 0x1000
#define PAGE_SHIFT 12L
#define ALLOC_PRAGMA 1
#define ALLOC_DATA_PRAGMA 1
#define FLUSH_MULTIPLE_MAXIMUM 48

#define PASSIVE_LEVEL 0
#define LOW_LEVEL 0
#define APC_LEVEL 1
#define DISPATCH_LEVEL 2
#define PROFILE_LEVEL 27
#define CLOCK1_LEVEL 28
#define CLOCK2_LEVEL 28
#define CLOCK_LEVEL 28
#define IPI_LEVEL 29
#define POWER_LEVEL 30
#define HIGH_LEVEL 31
#define SYNCH_LEVEL (IPI_LEVEL - 1)

#define MM_HIGHEST_USER_ADDRESS (PVOID)0x7FFEFFFF
#define MM_USER_PROBE_ADDRESS 0x7FFF0000
#define MM_LOWEST_USER_ADDRESS (PVOID)0x00010000
#define MM_SYSTEM_RANGE_START (PVOID)0x80000000
#define MM_LOWEST_SYSTEM_ADDRESS (PVOID)0x80000000

#define MmGetProcedureAddress(Address) (*((PVOID *)(Address)))
#define MmLockPagableCodeSection(Address) MmLockPagableDataSection(*((PVOID *)(Address)))

#define KIPCR 0xffffd000
#define KIPCR2 0xffffe000
#define KI_USER_SHARED_DATA KIPCR2
#define SharedUserData ((KUSER_SHARED_DATA * const)KIPCR2)

// PcNumber = 0x506 in generated ksppc.h (KPCR.Number is CCHAR).
#define KeGetCurrentProcessorNumber() ((ULONG)(*(volatile CCHAR * const)(KIPCR + 0x506)))

NTHALAPI VOID KeLowerIrql(IN KIRQL NewIrql);
NTHALAPI VOID KeRaiseIrql(IN KIRQL NewIrql, OUT PKIRQL OldIrql);
NTKERNELAPI KIRQL KfRaiseIrql(IN KIRQL NewIrql);
NTKERNELAPI KIRQL KeRaiseIrqlToDpcLevel(VOID);
NTKERNELAPI KIRQL KeRaiseIrqlToSynchLevel(VOID);
NTKERNELAPI KIRQL KeGetCurrentIrql(VOID);
NTKERNELAPI struct _KTHREAD *KeGetCurrentThread(VOID);
NTKERNELAPI VOID KeFlushIoBuffers(IN PMDL Mdl, IN BOOLEAN ReadOperation, IN BOOLEAN DmaOperation);

#ifndef PF_PPC_ALTIVEC_INSTRUCTIONS_AVAILABLE
#define PF_PPC_ALTIVEC_INSTRUCTIONS_AVAILABLE 63
#endif

typedef struct _KALTIVEC_STATE {
	ULONG Vr[32][4];
	ULONG Vscr[4];
	ULONG Vrsave;
	ULONG Reserved;
	PVOID RawAllocation;
	ULONG Pad;
} KALTIVEC_STATE, *PKALTIVEC_STATE;

typedef struct _KALTIVEC_SAVE {
	struct _KALTIVEC_SAVE *Previous;
	PKALTIVEC_STATE State;
	ULONG SavedMsr;
	ULONG Flags;
	UCHAR Buffer[sizeof(KALTIVEC_STATE) + 16];
} KALTIVEC_SAVE, *PKALTIVEC_SAVE;

NTKERNELAPI NTSTATUS NTAPI KeSaveAltivecState(OUT PKALTIVEC_SAVE SaveArea);
NTKERNELAPI NTSTATUS NTAPI KeRestoreAltivecState(IN PKALTIVEC_SAVE SaveArea);

#define KfLowerIrql(a) KeLowerIrql(a)

#define ExAcquireSpinLock(Lock, OldIrql) KeAcquireSpinLock((Lock), (OldIrql))
#define ExReleaseSpinLock(Lock, OldIrql) KeReleaseSpinLock((Lock), (OldIrql))
#define ExAcquireSpinLockAtDpcLevel(Lock) KeAcquireSpinLockAtDpcLevel(Lock)
#define ExReleaseSpinLockFromDpcLevel(Lock) KeReleaseSpinLockFromDpcLevel(Lock)

NTKERNELAPI LONG InterlockedIncrement(IN LONG volatile *Addend);
NTKERNELAPI LONG InterlockedDecrement(IN LONG volatile *Addend);
NTKERNELAPI LONG InterlockedExchange(IN OUT LONG volatile *Target, IN LONG Value);
NTKERNELAPI LONG InterlockedExchangeAdd(IN OUT LONG volatile *Addend, IN LONG Value);
NTKERNELAPI LONG InterlockedCompareExchange(IN OUT LONG volatile *Destination, IN LONG Exchange, IN LONG Comperand);

#define InterlockedExchangePointer(Target, Value) \
	((PVOID)InterlockedExchange((LONG volatile *)(Target), (LONG)(Value)))
#define InterlockedCompareExchangePointer(Destination, Exchange, Comperand) \
	((PVOID)InterlockedCompareExchange((LONG volatile *)(Destination), (LONG)(Exchange), (LONG)(Comperand)))

#define KeQueryTickCount(CurrentCount) { \
	volatile PKSYSTEM_TIME _TickCount = *((volatile PKSYSTEM_TIME *)(&KeTickCount)); \
	do { \
		(CurrentCount)->HighPart = _TickCount->High1Time; \
		(CurrentCount)->LowPart = _TickCount->LowPart; \
	} while ((CurrentCount)->HighPart != _TickCount->High2Time); \
}

#define READ_REGISTER_UCHAR(x)  (*(volatile UCHAR * const)(x))
#define READ_REGISTER_USHORT(x) (*(volatile USHORT * const)(x))
#define READ_REGISTER_ULONG(x)  (*(volatile ULONG * const)(x))
#define WRITE_REGISTER_UCHAR(x, y)  do { *(volatile UCHAR * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_REGISTER_USHORT(x, y) do { *(volatile USHORT * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_REGISTER_ULONG(x, y)  do { *(volatile ULONG * const)(x) = (y); KeFlushWriteBuffer(); } while (0)

#define READ_PORT_UCHAR(x)  (*(volatile UCHAR * const)(x))
#define READ_PORT_USHORT(x) (*(volatile USHORT * const)(x))
#define READ_PORT_ULONG(x)  (*(volatile ULONG * const)(x))
#define WRITE_PORT_UCHAR(x, y)  do { *(volatile UCHAR * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_PORT_USHORT(x, y) do { *(volatile USHORT * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_PORT_ULONG(x, y)  do { *(volatile ULONG * const)(x) = (y); KeFlushWriteBuffer(); } while (0)

#endif // defined(_PPC_)
