#pragma once

// XP's DDK and private ntosp.h expose different subsets of the PPC API.
NTKERNELAPI LONG InterlockedIncrement(IN LONG volatile *Addend);
NTKERNELAPI LONG InterlockedDecrement(IN LONG volatile *Addend);
NTKERNELAPI LONG InterlockedExchange(IN OUT LONG volatile *Target, IN LONG Value);
NTKERNELAPI LONG InterlockedExchangeAdd(IN OUT LONG volatile *Addend, IN LONG Value);
NTKERNELAPI LONG InterlockedCompareExchange(IN OUT LONG volatile *Destination, IN LONG Exchange, IN LONG Comperand);

#define InterlockedExchangePointer(Target, Value) \
	((PVOID)InterlockedExchange((LONG volatile *)(Target), (LONG)(Value)))
#define InterlockedCompareExchangePointer(Destination, Exchange, Comperand) \
	((PVOID)InterlockedCompareExchange((LONG volatile *)(Destination), (LONG)(Exchange), (LONG)(Comperand)))
