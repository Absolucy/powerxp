#pragma once
#include_next <ntosp.h>

#if defined(_PPC_)
#ifndef KIPCR
#define KIPCR 0xffffd000
#endif
#ifndef KeGetCurrentProcessorNumber
#define KeGetCurrentProcessorNumber() ((ULONG)(*(volatile CCHAR * const)(KIPCR + 0x506)))
#endif
#ifndef MmGetProcedureAddress
#define MmGetProcedureAddress(Address) (*((PVOID *)(Address)))
#endif
#ifndef MmLockPagableCodeSection
#define MmLockPagableCodeSection(Address) MmLockPagableDataSection(*((PVOID *)(Address)))
#endif
#ifndef InterlockedExchangePointer
#define InterlockedExchangePointer(Target, Value) \
	((PVOID)InterlockedExchange((LONG volatile *)(Target), (LONG)(Value)))
#endif
#ifndef InterlockedCompareExchangePointer
#define InterlockedCompareExchangePointer(Destination, Exchange, Comperand) \
	((PVOID)InterlockedCompareExchange((LONG volatile *)(Destination), (LONG)(Exchange), (LONG)(Comperand)))
#endif
#endif
