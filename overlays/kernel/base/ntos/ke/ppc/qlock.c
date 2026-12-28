/*++

Module Name:

    qlock.c

Abstract:

    This module implements queued spin lock operations for PowerPC on top of
    the architecture's standard spin lock primitives.

Environment:

    Kernel mode only.

--*/

#include "ki.h"

#if defined(NT_UP)
#undef KeAcquireQueuedSpinLockRaiseToSynch
#undef KeAcquireQueuedSpinLock
#undef KeReleaseQueuedSpinLock
#undef KeTryToAcquireQueuedSpinLockRaiseToSynch
#undef KeTryToAcquireQueuedSpinLock
#undef KeAcquireQueuedSpinLockAtDpcLevel
#undef KeReleaseQueuedSpinLockFromDpcLevel
#undef KeTryToAcquireQueuedSpinLockAtRaisedIrql
#endif

VOID
FASTCALL
KeAcquireQueuedSpinLockAtDpcLevel (
    IN PKSPIN_LOCK_QUEUE LockQueue
    )
{

    KiAcquireSpinLock(LockQueue->Lock);
    return;
}

VOID
FASTCALL
KeReleaseQueuedSpinLockFromDpcLevel (
    IN PKSPIN_LOCK_QUEUE LockQueue
    )
{

    KiReleaseSpinLock(LockQueue->Lock);
    return;
}

KIRQL
FASTCALL
KeAcquireQueuedSpinLock (
    IN KSPIN_LOCK_QUEUE_NUMBER Number
    )
{

    PKSPIN_LOCK Lock;
    KIRQL OldIrql;

    Lock = KeGetCurrentPrcb()->LockQueue[Number].Lock;
    KeAcquireSpinLock(Lock, &OldIrql);
    return OldIrql;
}

VOID
FASTCALL
KeReleaseQueuedSpinLock (
    IN KSPIN_LOCK_QUEUE_NUMBER Number,
    IN KIRQL OldIrql
    )
{

    PKSPIN_LOCK Lock;

    Lock = KeGetCurrentPrcb()->LockQueue[Number].Lock;
    KeReleaseSpinLock(Lock, OldIrql);
    return;
}

LOGICAL
FASTCALL
KeTryToAcquireQueuedSpinLock (
    IN KSPIN_LOCK_QUEUE_NUMBER Number,
    IN PKIRQL OldIrql
    )
{

    PKSPIN_LOCK Lock;

    Lock = KeGetCurrentPrcb()->LockQueue[Number].Lock;
    return KeTryToAcquireSpinLock(Lock, OldIrql);
}

KIRQL
FASTCALL
KeAcquireQueuedSpinLockRaiseToSynch (
    IN KSPIN_LOCK_QUEUE_NUMBER Number
    )
{

    PKSPIN_LOCK Lock;

    Lock = KeGetCurrentPrcb()->LockQueue[Number].Lock;
    return KeAcquireSpinLockRaiseToSynch(Lock);
}

LOGICAL
FASTCALL
KeTryToAcquireQueuedSpinLockRaiseToSynch (
    IN KSPIN_LOCK_QUEUE_NUMBER Number,
    IN PKIRQL OldIrql
    )
{

    KIRQL Irql;
    PKSPIN_LOCK Lock;

    Lock = KeGetCurrentPrcb()->LockQueue[Number].Lock;
    Irql = KeRaiseIrqlToSynchLevel();
    if (KeTryToAcquireSpinLockAtDpcLevel(Lock) != FALSE) {
        *OldIrql = Irql;
        return TRUE;
    }

    KeLowerIrql(Irql);
    return FALSE;
}

LOGICAL
FASTCALL
KeTryToAcquireQueuedSpinLockAtRaisedIrql (
    IN PKSPIN_LOCK_QUEUE LockQueue
    )
{

    return KeTryToAcquireSpinLockAtDpcLevel(LockQueue->Lock);
}

VOID
FASTCALL
KeAcquireInStackQueuedSpinLock (
    IN PKSPIN_LOCK SpinLock,
    IN PKLOCK_QUEUE_HANDLE LockHandle
    )
{

#if !defined(NT_UP)

    LockHandle->LockQueue.Next = NULL;
    LockHandle->LockQueue.Lock = SpinLock;

#endif

    LockHandle->OldIrql = KeRaiseIrqlToDpcLevel();

#if !defined(NT_UP)

    KeAcquireQueuedSpinLockAtDpcLevel(&LockHandle->LockQueue);

#endif

    return;
}

VOID
FASTCALL
KeAcquireInStackQueuedSpinLockRaiseToSynch (
    IN PKSPIN_LOCK SpinLock,
    IN PKLOCK_QUEUE_HANDLE LockHandle
    )
{

#if !defined(NT_UP)

    LockHandle->LockQueue.Next = NULL;
    LockHandle->LockQueue.Lock = SpinLock;

#endif

    LockHandle->OldIrql = KeRaiseIrqlToSynchLevel();

#if !defined(NT_UP)

    KeAcquireQueuedSpinLockAtDpcLevel(&LockHandle->LockQueue);

#endif

    return;
}

VOID
FASTCALL
KeReleaseInStackQueuedSpinLock (
    IN PKLOCK_QUEUE_HANDLE LockHandle
    )
{

#if !defined(NT_UP)

    KeReleaseQueuedSpinLockFromDpcLevel(&LockHandle->LockQueue);

#endif

    KeLowerIrql(LockHandle->OldIrql);
    return;
}

VOID
FASTCALL
KeAcquireInStackQueuedSpinLockAtDpcLevel (
    IN PKSPIN_LOCK SpinLock,
    IN PKLOCK_QUEUE_HANDLE LockHandle
    )
{

#if !defined(NT_UP)

    LockHandle->LockQueue.Next = NULL;
    LockHandle->LockQueue.Lock = SpinLock;
    KeAcquireQueuedSpinLockAtDpcLevel(&LockHandle->LockQueue);

#endif

    return;
}

VOID
FASTCALL
KeReleaseInStackQueuedSpinLockFromDpcLevel (
    IN PKLOCK_QUEUE_HANDLE LockHandle
    )
{

#if !defined(NT_UP)

    KeReleaseQueuedSpinLockFromDpcLevel(&LockHandle->LockQueue);

#endif

    return;
}
