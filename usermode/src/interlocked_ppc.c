#include <nt.h>

/*
 * Out-of-line PowerPC interlocked helpers for native user-mode modules
 * (smss.exe, csrsrv.dll, etc.) that include ntosp.h without ppc.h macros.
 */

LONG
NTAPI
InterlockedIncrement(
	IN OUT LONG volatile *Addend
	)
{
	return _InterlockedIncrement(Addend);
}

LONG
NTAPI
InterlockedDecrement(
	IN OUT LONG volatile *Addend
	)
{
	return _InterlockedDecrement(Addend);
}

LONG
NTAPI
InterlockedExchange(
	IN OUT LONG volatile *Target,
	IN LONG Value
	)
{
	return _InterlockedExchange(Target, Value);
}

LONG
NTAPI
InterlockedExchangeAdd(
	IN OUT LONG volatile *Addend,
	IN LONG Value
	)
{
	return _InterlockedExchangeAdd(Addend, Value);
}

LONG
NTAPI
InterlockedCompareExchange(
	IN OUT LONG volatile *Destination,
	IN LONG Exchange,
	IN LONG Comperand
	)
{
	return _InterlockedCompareExchange(Destination, Exchange, Comperand);
}

PVOID
NTAPI
InterlockedCompareExchangePointer(
	IN OUT PVOID volatile *Destination,
	IN PVOID Exchange,
	IN PVOID Comperand
	)
{
	return (PVOID)(ULONG_PTR)_InterlockedCompareExchange(
		(LONG volatile *)Destination,
		(LONG)(ULONG_PTR)Exchange,
		(LONG)(ULONG_PTR)Comperand
	);
}

PVOID
NTAPI
InterlockedExchangePointer(
	IN OUT PVOID volatile *Target,
	IN PVOID Value
	)
{
	return (PVOID)(ULONG_PTR)_InterlockedExchange(
		(LONG volatile *)Target,
		(LONG)(ULONG_PTR)Value
	);
}
