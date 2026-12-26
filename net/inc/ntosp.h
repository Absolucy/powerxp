#pragma once
#define InterlockedPopEntrySList ExpInterlockedPopEntrySList
#define InterlockedPushEntrySList ExpInterlockedPushEntrySList
#define InterlockedFlushSList ExpInterlockedFlushSList
#define ExInterlockedFlushSList ExpInterlockedFlushSList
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

#ifndef READ_REGISTER_UCHAR
#define READ_REGISTER_UCHAR(x)  (*(volatile UCHAR * const)(x))
#define READ_REGISTER_USHORT(x) (*(volatile USHORT * const)(x))
#define READ_REGISTER_ULONG(x)  (*(volatile ULONG * const)(x))
#define WRITE_REGISTER_UCHAR(x, y)  do { *(volatile UCHAR * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_REGISTER_USHORT(x, y) do { *(volatile USHORT * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_REGISTER_ULONG(x, y)  do { *(volatile ULONG * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#endif

#ifndef READ_PORT_UCHAR
#define READ_PORT_UCHAR(x)  (*(volatile UCHAR * const)(x))
#define READ_PORT_USHORT(x) (*(volatile USHORT * const)(x))
#define READ_PORT_ULONG(x)  (*(volatile ULONG * const)(x))
#define WRITE_PORT_UCHAR(x, y)  do { *(volatile UCHAR * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_PORT_USHORT(x, y) do { *(volatile USHORT * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_PORT_ULONG(x, y)  do { *(volatile ULONG * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#endif

#ifndef READ_REGISTER_BUFFER_UCHAR
static __inline VOID READ_REGISTER_BUFFER_UCHAR(PUCHAR Register, PUCHAR Buffer, ULONG Count) {
	while (Count--) {
		*Buffer++ = *(volatile UCHAR *)Register++;
	}
}
static __inline VOID WRITE_REGISTER_BUFFER_UCHAR(PUCHAR Register, PUCHAR Buffer, ULONG Count) {
	while (Count--) {
		*(volatile UCHAR *)Register++ = *Buffer++;
	}
	KeFlushWriteBuffer();
}
#endif
#endif
