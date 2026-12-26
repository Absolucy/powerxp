#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>

static volatile LONG RtlpCritSectEventSpin = 0;

static LONG
RtlpAtomicCompareExchange(
	IN OUT volatile LONG *Destination,
	IN LONG Exchange,
	IN LONG Comperand
	)
{
	LONG prev;

	__asm__ volatile(
		"1:\n\t"
		"lwarx  %0, 0, %1\n\t"
		"cmpw   %0, %3\n\t"
		"bne-   2f\n\t"
		"stwcx. %2, 0, %1\n\t"
		"bne-   1b\n\t"
		"isync\n\t"
		"2:\n\t"
		: "=&r"(prev)
		: "r"(Destination), "r"(Exchange), "r"(Comperand)
		: "cr0", "memory"
	);
	return prev;
}

static HANDLE
RtlpEnsureCritSectEvent(
	IN PRTL_CRITICAL_SECTION CriticalSection
	)
{
	HANDLE ev;
	HANDLE existing;
	NTSTATUS st;

	ev = CriticalSection->LockSemaphore;
	if (ev != NULL) {
		return ev;
	}

	st = NtCreateEvent(&ev, EVENT_ALL_ACCESS, NULL, SynchronizationEvent, FALSE);
	if (!NT_SUCCESS(st)) {
		RtlRaiseStatus(st);
	}

	existing = (HANDLE)(ULONG_PTR)RtlpAtomicCompareExchange(
		(volatile LONG *)&CriticalSection->LockSemaphore,
		(LONG)(ULONG_PTR)ev,
		0
	);
	if (existing != NULL) {
		NtClose(ev);
		return existing;
	}
	return ev;
}

NTSTATUS
NTAPI
RtlInitializeCriticalSectionAndSpinCount(
	IN PRTL_CRITICAL_SECTION CriticalSection,
	IN ULONG SpinCount
	)
{
	CriticalSection->DebugInfo = NULL;
	CriticalSection->LockCount = -1;
	CriticalSection->RecursionCount = 0;
	CriticalSection->OwningThread = NULL;
	CriticalSection->LockSemaphore = NULL;
	CriticalSection->SpinCount = SpinCount & 0x00FFFFFFUL;
	return STATUS_SUCCESS;
}

NTSTATUS
NTAPI
RtlInitializeCriticalSection(
	IN PRTL_CRITICAL_SECTION CriticalSection
	)
{
	return RtlInitializeCriticalSectionAndSpinCount(CriticalSection, 0);
}

ULONG
NTAPI
RtlSetCriticalSectionSpinCount(
	IN PRTL_CRITICAL_SECTION CriticalSection,
	IN ULONG SpinCount
	)
{
	ULONG old = (ULONG)CriticalSection->SpinCount;
	CriticalSection->SpinCount = SpinCount & 0x00FFFFFFUL;
	return old;
}

NTSTATUS
NTAPI
RtlDeleteCriticalSection(
	IN PRTL_CRITICAL_SECTION CriticalSection
	)
{
	NTSTATUS st = STATUS_SUCCESS;

	if (CriticalSection->LockSemaphore != NULL) {
		st = NtClose(CriticalSection->LockSemaphore);
	}
	RtlZeroMemory(CriticalSection, sizeof(*CriticalSection));
	return st;
}

VOID
NTAPI
RtlEnableEarlyCriticalSectionEventCreation(VOID)
{
	(void)RtlpCritSectEventSpin;
}

VOID
NTAPI
RtlCheckForOrphanedCriticalSections(
	IN HANDLE hThread
	)
{
	(void)hThread;
}

/*
 * Slow-path wait/wake helpers called directly from critsect.s.
 */
VOID
NTAPI
RtlpWaitForCriticalSection(
	IN PRTL_CRITICAL_SECTION CriticalSection
	)
{
	HANDLE ev;
	NTSTATUS st;

	ev = RtlpEnsureCritSectEvent(CriticalSection);
	for (;;) {
		st = NtWaitForSingleObject(ev, FALSE, NULL);
		if (st == STATUS_SUCCESS) {
			return;
		}
		if (!NT_SUCCESS(st)) {
			RtlRaiseStatus(st);
		}
	}
}

VOID
NTAPI
RtlpUnWaitCriticalSection(
	IN PRTL_CRITICAL_SECTION CriticalSection
	)
{
	HANDLE ev;
	NTSTATUS st;

	ev = RtlpEnsureCritSectEvent(CriticalSection);
	st = NtSetEvent(ev, NULL);
	if (!NT_SUCCESS(st)) {
		RtlRaiseStatus(st);
	}
}

VOID
NTAPI
RtlpNotOwnerCriticalSection(
	IN PRTL_CRITICAL_SECTION CriticalSection
	)
{
	(void)CriticalSection;
	RtlRaiseStatus(STATUS_RESOURCE_NOT_OWNED);
}

/*
 * User-mode shared/exclusive RTL_RESOURCE implementation.
 */
VOID
NTAPI
RtlInitializeResource(
	IN PRTL_RESOURCE Resource
	)
{
	NTSTATUS st;

	RtlZeroMemory(Resource, sizeof(*Resource));
	st = RtlInitializeCriticalSection(&Resource->CriticalSection);
	if (!NT_SUCCESS(st)) {
		RtlRaiseStatus(st);
	}
	st = NtCreateSemaphore(&Resource->SharedSemaphore, SEMAPHORE_ALL_ACCESS, NULL, 0, MAXLONG);
	if (!NT_SUCCESS(st)) {
		RtlRaiseStatus(st);
	}
	st = NtCreateSemaphore(&Resource->ExclusiveSemaphore, SEMAPHORE_ALL_ACCESS, NULL, 0, MAXLONG);
	if (!NT_SUCCESS(st)) {
		RtlRaiseStatus(st);
	}
}

VOID
NTAPI
RtlDeleteResource(
	IN PRTL_RESOURCE Resource
	)
{
	RtlDeleteCriticalSection(&Resource->CriticalSection);
	if (Resource->SharedSemaphore != NULL) {
		NtClose(Resource->SharedSemaphore);
	}
	if (Resource->ExclusiveSemaphore != NULL) {
		NtClose(Resource->ExclusiveSemaphore);
	}
	RtlZeroMemory(Resource, sizeof(*Resource));
}

BOOLEAN
NTAPI
RtlAcquireResourceShared(
	IN PRTL_RESOURCE Resource,
	IN BOOLEAN Wait
	)
{
	NTSTATUS st;

	RtlEnterCriticalSection(&Resource->CriticalSection);
	if (Resource->NumberOfActive < 0) {
		if (Resource->ExclusiveOwnerThread == NtCurrentTeb()->ClientId.UniqueThread) {
			Resource->NumberOfActive--;
			RtlLeaveCriticalSection(&Resource->CriticalSection);
			return TRUE;
		}
		if (!Wait) {
			RtlLeaveCriticalSection(&Resource->CriticalSection);
			return FALSE;
		}
		Resource->NumberOfWaitingShared++;
		RtlLeaveCriticalSection(&Resource->CriticalSection);
		st = NtWaitForSingleObject(Resource->SharedSemaphore, FALSE, NULL);
		if (!NT_SUCCESS(st)) {
			RtlRaiseStatus(st);
		}
		return TRUE;
	}

	if (Resource->NumberOfWaitingExclusive != 0) {
		if (!Wait) {
			RtlLeaveCriticalSection(&Resource->CriticalSection);
			return FALSE;
		}
		Resource->NumberOfWaitingShared++;
		RtlLeaveCriticalSection(&Resource->CriticalSection);
		st = NtWaitForSingleObject(Resource->SharedSemaphore, FALSE, NULL);
		if (!NT_SUCCESS(st)) {
			RtlRaiseStatus(st);
		}
		return TRUE;
	}

	Resource->NumberOfActive++;
	RtlLeaveCriticalSection(&Resource->CriticalSection);
	return TRUE;
}

BOOLEAN
NTAPI
RtlAcquireResourceExclusive(
	IN PRTL_RESOURCE Resource,
	IN BOOLEAN Wait
	)
{
	NTSTATUS st;

	RtlEnterCriticalSection(&Resource->CriticalSection);
	if (Resource->NumberOfActive == 0) {
		Resource->NumberOfActive = -1;
		Resource->ExclusiveOwnerThread = NtCurrentTeb()->ClientId.UniqueThread;
		RtlLeaveCriticalSection(&Resource->CriticalSection);
		return TRUE;
	}

	if (Resource->NumberOfActive < 0 &&
	    Resource->ExclusiveOwnerThread == NtCurrentTeb()->ClientId.UniqueThread) {
		Resource->NumberOfActive--;
		RtlLeaveCriticalSection(&Resource->CriticalSection);
		return TRUE;
	}

	if (!Wait) {
		RtlLeaveCriticalSection(&Resource->CriticalSection);
		return FALSE;
	}

	Resource->NumberOfWaitingExclusive++;
	RtlLeaveCriticalSection(&Resource->CriticalSection);
	st = NtWaitForSingleObject(Resource->ExclusiveSemaphore, FALSE, NULL);
	if (!NT_SUCCESS(st)) {
		RtlRaiseStatus(st);
	}
	Resource->ExclusiveOwnerThread = NtCurrentTeb()->ClientId.UniqueThread;
	return TRUE;
}

VOID
NTAPI
RtlReleaseResource(
	IN PRTL_RESOURCE Resource
	)
{
	LONG count;

	RtlEnterCriticalSection(&Resource->CriticalSection);
	if (Resource->NumberOfActive > 0) {
		Resource->NumberOfActive--;
		if (Resource->NumberOfActive == 0 && Resource->NumberOfWaitingExclusive > 0) {
			Resource->NumberOfActive = -1;
			Resource->NumberOfWaitingExclusive--;
			NtReleaseSemaphore(Resource->ExclusiveSemaphore, 1, NULL);
		}
	} else if (Resource->NumberOfActive < 0) {
		Resource->NumberOfActive++;
		if (Resource->NumberOfActive == 0) {
			Resource->ExclusiveOwnerThread = NULL;
			if (Resource->NumberOfWaitingShared > 0) {
				count = (LONG)Resource->NumberOfWaitingShared;
				Resource->NumberOfActive = count;
				Resource->NumberOfWaitingShared = 0;
				NtReleaseSemaphore(Resource->SharedSemaphore, count, NULL);
			} else if (Resource->NumberOfWaitingExclusive > 0) {
				Resource->NumberOfActive = -1;
				Resource->NumberOfWaitingExclusive--;
				NtReleaseSemaphore(Resource->ExclusiveSemaphore, 1, NULL);
			}
		}
	}
	RtlLeaveCriticalSection(&Resource->CriticalSection);
}

VOID
NTAPI
RtlConvertSharedToExclusive(
	IN PRTL_RESOURCE Resource
	)
{
	NTSTATUS st;

	RtlEnterCriticalSection(&Resource->CriticalSection);
	if (Resource->NumberOfActive == 1) {
		Resource->NumberOfActive = -1;
		Resource->ExclusiveOwnerThread = NtCurrentTeb()->ClientId.UniqueThread;
		RtlLeaveCriticalSection(&Resource->CriticalSection);
		return;
	}

	Resource->NumberOfActive--;
	Resource->NumberOfWaitingExclusive++;
	RtlLeaveCriticalSection(&Resource->CriticalSection);
	st = NtWaitForSingleObject(Resource->ExclusiveSemaphore, FALSE, NULL);
	if (!NT_SUCCESS(st)) {
		RtlRaiseStatus(st);
	}
	Resource->ExclusiveOwnerThread = NtCurrentTeb()->ClientId.UniqueThread;
}

VOID
NTAPI
RtlConvertExclusiveToShared(
	IN PRTL_RESOURCE Resource
	)
{
	LONG count;

	RtlEnterCriticalSection(&Resource->CriticalSection);
	Resource->ExclusiveOwnerThread = NULL;
	Resource->NumberOfActive = 1;
	if (Resource->NumberOfWaitingShared > 0) {
		count = (LONG)Resource->NumberOfWaitingShared;
		Resource->NumberOfActive += count;
		Resource->NumberOfWaitingShared = 0;
		NtReleaseSemaphore(Resource->SharedSemaphore, count, NULL);
	}
	RtlLeaveCriticalSection(&Resource->CriticalSection);
}

VOID
NTAPI
RtlDumpResource(
	IN PRTL_RESOURCE Resource
	)
{
	DbgPrint("RtlDumpResource(%p): Active=%ld WaitShared=%lu WaitExcl=%lu Owner=%p\n",
		Resource,
		Resource->NumberOfActive,
		Resource->NumberOfWaitingShared,
		Resource->NumberOfWaitingExclusive,
		Resource->ExclusiveOwnerThread);
}
