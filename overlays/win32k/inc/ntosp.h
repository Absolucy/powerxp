#ifndef _WIN32K_PPC_NTOSP_WRAP_
#define _WIN32K_PPC_NTOSP_WRAP_
#define InterlockedPopEntrySList ExpInterlockedPopEntrySList
#define InterlockedPushEntrySList ExpInterlockedPushEntrySList
#define ExInterlockedFlushSList ExpInterlockedFlushSList
#include_next <ntosp.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct _KFLOATING_SAVE {
	ULONG Dummy;
} KFLOATING_SAVE, *PKFLOATING_SAVE;
NTKERNELAPI NTSTATUS NTAPI KeSaveFloatingPointState(OUT PKFLOATING_SAVE FloatSave);
NTKERNELAPI NTSTATUS NTAPI KeRestoreFloatingPointState(IN PKFLOATING_SAVE FloatSave);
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
NTKERNELAPI LONG FASTCALL InterlockedIncrement(IN LONG volatile *Addend);
NTKERNELAPI LONG FASTCALL InterlockedDecrement(IN LONG volatile *Addend);
NTKERNELAPI LONG FASTCALL InterlockedExchange(IN OUT LONG volatile *Target, IN LONG Value);
NTKERNELAPI LONG FASTCALL InterlockedExchangeAdd(IN OUT LONG volatile *Addend, IN LONG Increment);
NTKERNELAPI LONG FASTCALL InterlockedCompareExchange(IN OUT LONG volatile *Destination, IN LONG ExChange, IN LONG Comperand);
NTKERNELAPI LONGLONG FASTCALL ExfInterlockedCompareExchange64(IN OUT LONGLONG volatile *Destination, IN PLONGLONG ExChange, IN PLONGLONG Comperand);
#ifndef InterlockedExchangePointer
#define InterlockedExchangePointer(Target, Value) ((PVOID)InterlockedExchange((PLONG)(Target), (LONG)(Value)))
#endif
#ifndef InterlockedCompareExchangePointer
#define InterlockedCompareExchangePointer(Destination, ExChange, Comperand) ((PVOID)InterlockedCompareExchange((PLONG)(Destination), (LONG)(ExChange), (LONG)(Comperand)))
#endif
#ifndef InterlockedCompareExchange64
#define InterlockedCompareExchange64(Destination, ExChange, Comperand) ExfInterlockedCompareExchange64(Destination, &(ExChange), &(Comperand))
#endif
#ifdef __cplusplus
}
#endif
#endif
