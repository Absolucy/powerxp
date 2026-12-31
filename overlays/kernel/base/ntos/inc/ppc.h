/*
 * PowerPC (32-bit little-endian) hardware-specific kernel header for NT 5.1.
 * Adapted from NT4 ppc.h with XP SP1 KPRCB, PFN_NUMBER, queued spinlock,
 * and 17-word syscall trap-frame layout updates.
 */

#ifndef _PPCH_
#define _PPCH_

#if defined(_PPC_)

#ifdef __cplusplus
extern "C" {
#endif

typedef ULONG PFN_COUNT;
typedef LONG SPFN_NUMBER, *PSPFN_NUMBER;
typedef ULONG PFN_NUMBER, *PPFN_NUMBER;

#define FLUSH_MULTIPLE_MAXIMUM 48
#define ALLOC_PRAGMA 1
#define ALLOC_DATA_PRAGMA 1

#if defined(_NTDRIVER_) || defined(_NTDDK_) || defined(_NTIFS_) || defined(_NTHAL_)
#define NTKERNELAPI DECLSPEC_IMPORT
#else
#define NTKERNELAPI
#endif

#if !defined(_NTHAL_)
#define NTHALAPI DECLSPEC_IMPORT
#else
#define NTHALAPI
#endif

#define IMPORT_NAME(name) __imp_##name

#define RESULT_ZERO      0
#define RESULT_NEGATIVE -2
#define RESULT_POSITIVE -1

typedef enum _INTERLOCKED_RESULT {
    ResultNegative = RESULT_NEGATIVE,
    ResultZero     = RESULT_ZERO,
    ResultPositive = RESULT_POSITIVE
} INTERLOCKED_RESULT;

#define ExInterlockedIncrementLong(Addend, Lock) \
    ExPpcInterlockedIncrementLong(Addend)

#define ExInterlockedDecrementLong(Addend, Lock) \
    ExPpcInterlockedDecrementLong(Addend)

#define ExInterlockedExchangeUlong(Target, Value, Lock) \
    ExPpcInterlockedExchangeUlong(Target, Value)

NTKERNELAPI
INTERLOCKED_RESULT
ExPpcInterlockedIncrementLong (
    IN PLONG Addend
    );

NTKERNELAPI
INTERLOCKED_RESULT
ExPpcInterlockedDecrementLong (
    IN PLONG Addend
    );

NTKERNELAPI
LARGE_INTEGER
ExInterlockedExchangeAddLargeInteger (
    IN PLARGE_INTEGER Addend,
    IN LARGE_INTEGER Increment,
    IN PKSPIN_LOCK Lock
    );

NTKERNELAPI
ULONG
ExPpcInterlockedExchangeUlong (
    IN PULONG Target,
    IN ULONG Value
    );

#if !defined(RC_INVOKED)

LONG __cdecl _InterlockedIncrement(LONG volatile *Addend);
LONG __cdecl _InterlockedDecrement(LONG volatile *Addend);
LONG __cdecl _InterlockedExchange(LONG volatile *Target, LONG Value);
LONG __cdecl _InterlockedExchangeAdd(LONG volatile *Addend, LONG Value);
LONG __cdecl _InterlockedCompareExchange(LONG volatile *Destination, LONG Exchange, LONG Comperand);
LONG __cdecl _InterlockedOr(LONG volatile *Destination, LONG Value);
LONG __cdecl _InterlockedAnd(LONG volatile *Destination, LONG Value);
LONG __cdecl _InterlockedXor(LONG volatile *Destination, LONG Value);

#define InterlockedIncrement _InterlockedIncrement
#define InterlockedDecrement _InterlockedDecrement
#define InterlockedExchange _InterlockedExchange
#define InterlockedExchangeAdd _InterlockedExchangeAdd
#define InterlockedCompareExchange _InterlockedCompareExchange
#define InterlockedOr _InterlockedOr
#define InterlockedAnd _InterlockedAnd
#define InterlockedXor _InterlockedXor

#define InterlockedExchangePointer(Target, Value) \
    ((PVOID)_InterlockedExchange((LONG volatile *)(Target), (LONG)(Value)))

#define InterlockedCompareExchangePointer(Destination, Exchange, Comperand) \
    ((PVOID)_InterlockedCompareExchange((LONG volatile *)(Destination), (LONG)(Exchange), (LONG)(Comperand)))

#define InterlockedIncrementAcquire InterlockedIncrement
#define InterlockedIncrementRelease InterlockedIncrement
#define InterlockedDecrementAcquire InterlockedDecrement
#define InterlockedDecrementRelease InterlockedDecrement
#define InterlockedCompareExchangeAcquire InterlockedCompareExchange
#define InterlockedCompareExchangeRelease InterlockedCompareExchange
#define InterlockedCompareExchangePointerAcquire InterlockedCompareExchangePointer
#define InterlockedCompareExchangePointerRelease InterlockedCompareExchangePointer

#if defined(__clang__)
static __inline VOID _ReadWriteBarrier(VOID) {
    __asm__ volatile("" ::: "memory");
}
static __inline VOID MemoryBarrier(VOID) {
    __asm__ volatile("sync" ::: "memory");
}
static __inline BOOLEAN _BitScanForward(PULONG Index, ULONG Mask) {
    if (Mask == 0) {
        return FALSE;
    }
    *Index = (ULONG)__builtin_ctz(Mask);
    return TRUE;
}
static __inline BOOLEAN _BitScanReverse(PULONG Index, ULONG Mask) {
    if (Mask == 0) {
        return FALSE;
    }
    *Index = (ULONG)(31 - __builtin_clz(Mask));
    return TRUE;
}
#define KeMemoryBarrier() MemoryBarrier()
#define KeMemoryBarrierWithoutFence() _ReadWriteBarrier()
#define YieldProcessor() do {} while (0)
#define KeYieldProcessor() do {} while (0)
#endif

#endif // !RC_INVOKED

//
// PowerPC Interrupt Definitions.
//

#define DISPATCH_LENGTH 4

#define PASSIVE_LEVEL   0
#define LOW_LEVEL       0
#define APC_LEVEL       1
#define DISPATCH_LEVEL  2
#define PROFILE_LEVEL   27
#define CLOCK1_LEVEL    28
#define CLOCK2_LEVEL    28
#define CLOCK_LEVEL     28
#define IPI_LEVEL       29
#define POWER_LEVEL     30
#define FLOAT_LEVEL     31
#define HIGH_LEVEL      31

#if defined(NT_UP)
#define SYNCH_LEVEL     DISPATCH_LEVEL
#else
#define SYNCH_LEVEL     (IPI_LEVEL - 1)
#endif

#define DEFAULT_PROFILE_COUNT 0x40000000
#define DEFAULT_PROFILE_INTERVAL (10 * 500)
#define MAXIMUM_PROFILE_INTERVAL (10 * 1000 * 1000)
#define MINIMUM_PROFILE_INTERVAL (10 * 40)

#define KiSynchIrql SYNCH_LEVEL
#define KiProfileIrql PROFILE_LEVEL

extern ULONG KiInterruptTemplate[];

#define SANITIZE_FPSCR(fpscr, mode) (fpscr)

#define SANITIZE_MSR(msr, mode) \
    ((mode) == KernelMode ? \
        ((0x00010001L) | ((msr) & 0x0007FF77L)) : \
        ((0x0001F033L) | ((msr) & 0x0001FF37L)))

#define MAXIMUM_VECTOR 256

#define PCR_MINOR_VERSION 1
#define PCR_MAJOR_VERSION 1

typedef struct _KPCR {
    USHORT MinorVersion;
    USHORT MajorVersion;

    // Architecturally defined HAL-visible prefix (matches NT4 / halunin).
    PKINTERRUPT_ROUTINE InterruptRoutine[MAXIMUM_VECTOR];
    ULONG PcrPage2;
    ULONG Kseg0Top;
    ULONG Spare7[30];

    ULONG FirstLevelDcacheSize;
    ULONG FirstLevelDcacheFillSize;
    ULONG FirstLevelIcacheSize;
    ULONG FirstLevelIcacheFillSize;
    ULONG SecondLevelDcacheSize;
    ULONG SecondLevelDcacheFillSize;
    ULONG SecondLevelIcacheSize;
    ULONG SecondLevelIcacheFillSize;

    struct _KPRCB *Prcb;
    PVOID Teb;

    ULONG DcacheAlignment;
    ULONG DcacheFillSize;
    ULONG IcacheAlignment;
    ULONG IcacheFillSize;

    ULONG ProcessorVersion;
    ULONG ProcessorRevision;

    ULONG ProfileInterval;
    ULONG ProfileCount;

    ULONG StallExecutionCount;
    ULONG StallScaleFactor;

    ULONG Spare;

    union {
        ULONG CachePolicy;
        struct {
            UCHAR IcacheMode;
            UCHAR DcacheMode;
            USHORT ModeSpare;
        };
    };

    UCHAR IrqlMask[32];
    UCHAR IrqlTable[9];
    UCHAR CurrentIrql;
    CCHAR Number;
    KAFFINITY SetMember;

    ULONG ReservedVectors;
    struct _KTHREAD *CurrentThread;
    ULONG AlignedCachePolicy;

    union {
        ULONG SoftwareInterrupt;
        struct {
            UCHAR ApcInterrupt;
            UCHAR DispatchInterrupt;
            UCHAR Spare4;
            UCHAR Spare5;
        };
    };

    KAFFINITY NotMember;
    ULONG SystemReserved[16];
    ULONG HalReserved[16];

    // OS-release-dependent PCR section.
    ULONG FirstLevelActive;
    ULONG SystemServiceDispatchStart;
    ULONG SystemServiceDispatchEnd;
    ULONG InterruptStack;
    ULONG QuantumEnd;

    PVOID InitialStack;
    PVOID PanicStack;
    ULONG BadVaddr;
    PVOID StackLimit;
    PVOID SavedStackLimit;
    ULONG SavedV0;
    ULONG SavedV1;
    UCHAR DebugActive;
    UCHAR Spare6[3];

    ULONG GprSave[6];

    ULONG SiR0;
    ULONG SiR2;
    ULONG SiR3;
    ULONG SiR4;
    ULONG SiR5;

    ULONG Spare0;
    ULONG Spare8;

    ULONG PgDirRa;
    ULONG OnInterruptStack;
    ULONG SavedInitialStack;

} KPCR, *PKPCR;

KPCR * KiGetPcr(VOID);

#define KIPCR2  0xffffe000
#define KI_USER_SHARED_DATA KIPCR2
#define SharedUserData ((KUSER_SHARED_DATA * const)KIPCR2)

#define KIPCR   0xffffd000
#define PCR ((volatile KPCR * const)KIPCR)

#if defined(__clang__)
KPCR * __builtin_get_sprg1(VOID);
ULONG __builtin_get_msr(VOID);
VOID __builtin_set_msr(ULONG);
ULONG __builtin_get_pvr(VOID);
#define PCRsprg1 ((volatile KPCR * volatile)__builtin_get_sprg1())
#define _enable()  (__builtin_set_msr(__builtin_get_msr() | 0x00008000), __builtin_isync())
#define _disable() (__builtin_set_msr(__builtin_get_msr() & 0xffff7fff), __builtin_isync())
#define KeGetPvr() __builtin_get_pvr()
#else
unsigned __sregister_get(unsigned const regnum);
void __sregister_set(unsigned const regnum, unsigned value);
#define _PPC_SPRG1_ 273
#define _PPC_PVR_   287
#define _PPC_MSR_   (unsigned)(~0x0)
#define PCRsprg1 ((volatile KPCR * volatile)__sregister_get(_PPC_SPRG1_))
#define _enable()  (__sregister_set(_PPC_MSR_, __sregister_get(_PPC_MSR_) | 0x00008000), __emit(0x4C000382))
#define _disable() (__sregister_set(_PPC_MSR_, __sregister_get(_PPC_MSR_) & 0xffff7fff), __emit(0x4C000382))
#define __builtin_get_msr() __sregister_get(_PPC_MSR_)
#define KeGetPvr() __sregister_get(_PPC_PVR_)
#endif

#define KeGetCurrentIrql()            PCR->CurrentIrql
#define KeGetCurrentPrcb()            PCR->Prcb
#define KeGetPcr()                    PCR
#define KeGetCurrentThread()          PCR->CurrentThread
#define KeGetCurrentProcessorNumber() PCR->Number
#define KeGetDcacheFillSize()         PCR->DcacheFillSize

BOOLEAN
KeIsExecutingDpc (
    VOID
    );

#define KeSaveFloatingPointState(a)         STATUS_SUCCESS
#define KeRestoreFloatingPointState(a)      STATUS_SUCCESS

#ifndef _assume
#define _assume(x) ((void)0)
#endif

LONGLONG
InterlockedCompareExchange64 (
    IN OUT LONGLONG volatile *Destination,
    IN LONGLONG Exchange,
    IN LONGLONG Comperand
    );

LONGLONG
ExfInterlockedCompareExchange64 (
    IN OUT PLONGLONG Destination,
    IN PLONGLONG Exchange,
    IN PLONGLONG Comperand
    );

LONGLONG
InterlockedIncrement64 (
    IN OUT LONGLONG volatile *Addend
    );

NTKERNELAPI
VOID
KeFlushCurrentTb (
    VOID
    );

NTKERNELAPI
VOID
KeFillEntryTb (
    IN HARDWARE_PTE Pte[2],
    IN PVOID Virtual,
    IN BOOLEAN Invalid
    );

NTKERNELAPI
VOID
KeChangeColorPage (
    IN PVOID NewColor,
    IN PVOID OldColor,
    IN ULONG PageFrame
    );

NTKERNELAPI
VOID
KeSweepDcache (
    IN BOOLEAN AllProcessors
    );

#define KeSweepCurrentDcache() \
    HalSweepDcache();

NTKERNELAPI
VOID
KeSweepIcache (
    IN BOOLEAN AllProcessors
    );

#define KeSweepCurrentIcache() \
    HalSweepIcache();          \
    HalSweepDcache();

NTKERNELAPI
VOID
KeSweepIcacheRange (
    IN BOOLEAN AllProcessors,
    IN PVOID BaseAddress,
    IN ULONG_PTR Length
    );

NTKERNELAPI
VOID
KeFlushIcacheRange (
    IN BOOLEAN AllProcessors,
    IN PVOID BaseAddress,
    IN ULONG_PTR Length
    );

NTKERNELAPI
VOID
KeFlushIoBuffers (
    IN PMDL Mdl,
    IN BOOLEAN ReadOperation,
    IN BOOLEAN DmaOperation
    );

struct _KEXCEPTION_FRAME;
struct _KTRAP_FRAME;

NTKERNELAPI
VOID
KeIpiInterrupt (
    IN struct _KTRAP_FRAME *TrapFrame
    );

NTKERNELAPI
VOID
KeProfileInterrupt (
    IN struct _KTRAP_FRAME *TrapFrame
    );

NTKERNELAPI
VOID
KeProfileInterruptWithSource (
    IN struct _KTRAP_FRAME *TrapFrame,
    IN KPROFILE_SOURCE ProfileSource
    );

NTKERNELAPI
VOID
KeUpdateRunTime (
    IN struct _KTRAP_FRAME *TrapFrame
    );

NTKERNELAPI
VOID
KeUpdateSystemTime (
    IN struct _KTRAP_FRAME *TrapFrame,
    IN ULONG TimeIncrement
    );

#if defined(NT_UP)
#define KiAcquireSpinLock(SpinLock)
#define KiReleaseSpinLock(SpinLock)
#define KeTestSpinLock(SpinLock) (TRUE)
#else
NTKERNELAPI
VOID
KiAcquireSpinLock (
    IN PKSPIN_LOCK SpinLock
    );

NTKERNELAPI
VOID
KiReleaseSpinLock (
    IN PKSPIN_LOCK SpinLock
    );

NTKERNELAPI
BOOLEAN
KeTestSpinLock (
    IN PKSPIN_LOCK SpinLock
    );
#endif

#define KfLowerIrql(a) KeLowerIrql(a)

#if defined(NT_UP) && !defined(_NTDDK_) && !defined(_NTIFS_)
#define ExAcquireSpinLock(Lock, OldIrql) (*(OldIrql) = KeRaiseIrqlToDpcLevel())
#define ExReleaseSpinLock(Lock, OldIrql) KeLowerIrql((OldIrql))
#define ExAcquireSpinLockAtDpcLevel(Lock)
#define ExReleaseSpinLockFromDpcLevel(Lock)
#else
#define ExAcquireSpinLock(Lock, OldIrql) KeAcquireSpinLock((Lock), (OldIrql))
#define ExReleaseSpinLock(Lock, OldIrql) KeReleaseSpinLock((Lock), (OldIrql))
#define ExAcquireSpinLockAtDpcLevel(Lock) KeAcquireSpinLockAtDpcLevel(Lock)
#define ExReleaseSpinLockFromDpcLevel(Lock) KeReleaseSpinLockFromDpcLevel(Lock)
#endif

#if defined(NT_UP) && !DBG
#define ExAcquireFastLock(Lock, OldIrql) _disable()
#define ExReleaseFastLock(Lock, OldIrql) _enable()
#else
#define ExAcquireFastLock(Lock, OldIrql) ExAcquireSpinLock(Lock, OldIrql)
#define ExReleaseFastLock(Lock, OldIrql) ExReleaseSpinLock(Lock, OldIrql)
#endif

#if defined(_NTDRIVER_) || defined(_NTDDK_) || defined(_NTIFS_)
#define KeQueryTickCount(CurrentCount) { \
    PKSYSTEM_TIME _TickCount = *((PKSYSTEM_TIME *)(&KeTickCount)); \
    do {                                                           \
        (CurrentCount)->HighPart = _TickCount->High1Time;          \
        (CurrentCount)->LowPart = _TickCount->LowPart;             \
    } while ((CurrentCount)->HighPart != _TickCount->High2Time);    \
}
#else
#define KiQueryTickCount(CurrentCount) \
    do {                                                        \
        (CurrentCount)->HighPart = KeTickCount.High1Time;       \
        (CurrentCount)->LowPart = KeTickCount.LowPart;          \
    } while ((CurrentCount)->HighPart != KeTickCount.High2Time)

NTKERNELAPI
VOID
KeQueryTickCount (
    OUT PLARGE_INTEGER CurrentCount
    );
#endif

#define KiQueryLowTickCount() KeTickCount.LowPart

ULONG
KiEmulateBranch (
    IN struct _KEXCEPTION_FRAME *ExceptionFrame,
    IN struct _KTRAP_FRAME *TrapFrame
    );

BOOLEAN
KiEmulateFloating (
    IN OUT PEXCEPTION_RECORD ExceptionRecord,
    IN OUT struct _KEXCEPTION_FRAME *ExceptionFrame,
    IN OUT struct _KTRAP_FRAME *TrapFrame
    );

BOOLEAN
KiEmulateReference (
    IN OUT PEXCEPTION_RECORD ExceptionRecord,
    IN OUT struct _KEXCEPTION_FRAME *ExceptionFrame,
    IN OUT struct _KTRAP_FRAME *TrapFrame
    );

ULONG
KiGetRegisterValue (
    IN ULONG Register,
    IN struct _KEXCEPTION_FRAME *ExceptionFrame,
    IN struct _KTRAP_FRAME *TrapFrame
    );

VOID
KiSetRegisterValue (
    IN ULONG Register,
    IN ULONG Value,
    OUT struct _KEXCEPTION_FRAME *ExceptionFrame,
    OUT struct _KTRAP_FRAME *TrapFrame
    );

VOID
KiRequestSoftwareInterrupt (
    KIRQL RequestIrql
    );

//
// I/O space read and write macros.
//

#define READ_REGISTER_UCHAR(x) \
    *(volatile UCHAR * const)(x)

#define READ_REGISTER_USHORT(x) \
    *(volatile USHORT * const)(x)

#define READ_REGISTER_ULONG(x) \
    *(volatile ULONG * const)(x)

#define READ_REGISTER_BUFFER_UCHAR(x, y, z) {                           \
    PUCHAR registerBuffer = x;                                          \
    PUCHAR readBuffer = y;                                              \
    ULONG readCount;                                                    \
    for (readCount = z; readCount--; readBuffer++, registerBuffer++) {  \
        *readBuffer = *(volatile UCHAR * const)(registerBuffer);        \
    }                                                                   \
}

#define READ_REGISTER_BUFFER_USHORT(x, y, z) {                          \
    PUSHORT registerBuffer = x;                                         \
    PUSHORT readBuffer = y;                                             \
    ULONG readCount;                                                    \
    for (readCount = z; readCount--; readBuffer++, registerBuffer++) {  \
        *readBuffer = *(volatile USHORT * const)(registerBuffer);       \
    }                                                                   \
}

#define READ_REGISTER_BUFFER_ULONG(x, y, z) {                           \
    PULONG registerBuffer = x;                                          \
    PULONG readBuffer = y;                                              \
    ULONG readCount;                                                    \
    for (readCount = z; readCount--; readBuffer++, registerBuffer++) {  \
        *readBuffer = *(volatile ULONG * const)(registerBuffer);        \
    }                                                                   \
}

#define WRITE_REGISTER_UCHAR(x, y) {    \
    *(volatile UCHAR * const)(x) = y;   \
    KeFlushWriteBuffer();               \
}

#define WRITE_REGISTER_USHORT(x, y) {   \
    *(volatile USHORT * const)(x) = y;  \
    KeFlushWriteBuffer();               \
}

#define WRITE_REGISTER_ULONG(x, y) {    \
    *(volatile ULONG * const)(x) = y;   \
    KeFlushWriteBuffer();               \
}

#define WRITE_REGISTER_BUFFER_UCHAR(x, y, z) {                            \
    PUCHAR registerBuffer = x;                                            \
    PUCHAR writeBuffer = y;                                               \
    ULONG writeCount;                                                     \
    for (writeCount = z; writeCount--; writeBuffer++, registerBuffer++) { \
        *(volatile UCHAR * const)(registerBuffer) = *writeBuffer;         \
    }                                                                     \
    KeFlushWriteBuffer();                                                 \
}

#define WRITE_REGISTER_BUFFER_USHORT(x, y, z) {                           \
    PUSHORT registerBuffer = x;                                           \
    PUSHORT writeBuffer = y;                                              \
    ULONG writeCount;                                                     \
    for (writeCount = z; writeCount--; writeBuffer++, registerBuffer++) { \
        *(volatile USHORT * const)(registerBuffer) = *writeBuffer;        \
    }                                                                     \
    KeFlushWriteBuffer();                                                 \
}

#define WRITE_REGISTER_BUFFER_ULONG(x, y, z) {                            \
    PULONG registerBuffer = x;                                            \
    PULONG writeBuffer = y;                                               \
    ULONG writeCount;                                                     \
    for (writeCount = z; writeCount--; writeBuffer++, registerBuffer++) { \
        *(volatile ULONG * const)(registerBuffer) = *writeBuffer;         \
    }                                                                     \
    KeFlushWriteBuffer();                                                 \
}

#define READ_PORT_UCHAR(x)  *(volatile UCHAR * const)(x)
#define READ_PORT_USHORT(x) *(volatile USHORT * const)(x)
#define READ_PORT_ULONG(x)  *(volatile ULONG * const)(x)

#define READ_PORT_BUFFER_UCHAR(x, y, z) {                             \
    PUCHAR readBuffer = y;                                            \
    ULONG readCount;                                                  \
    for (readCount = 0; readCount < z; readCount++, readBuffer++) {   \
        *readBuffer = *(volatile UCHAR * const)(x);                   \
    }                                                                 \
}

#define READ_PORT_BUFFER_USHORT(x, y, z) {                            \
    PUSHORT readBuffer = y;                                           \
    ULONG readCount;                                                  \
    for (readCount = 0; readCount < z; readCount++, readBuffer++) {   \
        *readBuffer = *(volatile USHORT * const)(x);                  \
    }                                                                 \
}

#define READ_PORT_BUFFER_ULONG(x, y, z) {                             \
    PULONG readBuffer = y;                                            \
    ULONG readCount;                                                  \
    for (readCount = 0; readCount < z; readCount++, readBuffer++) {   \
        *readBuffer = *(volatile ULONG * const)(x);                   \
    }                                                                 \
}

#define WRITE_PORT_UCHAR(x, y) {        \
    *(volatile UCHAR * const)(x) = y;   \
    KeFlushWriteBuffer();               \
}

#define WRITE_PORT_USHORT(x, y) {       \
    *(volatile USHORT * const)(x) = y;  \
    KeFlushWriteBuffer();               \
}

#define WRITE_PORT_ULONG(x, y) {        \
    *(volatile ULONG * const)(x) = y;   \
    KeFlushWriteBuffer();               \
}

#define WRITE_PORT_BUFFER_UCHAR(x, y, z) {                                \
    PUCHAR writeBuffer = y;                                               \
    ULONG writeCount;                                                     \
    for (writeCount = 0; writeCount < z; writeCount++, writeBuffer++) {   \
        *(volatile UCHAR * const)(x) = *writeBuffer;                      \
        KeFlushWriteBuffer();                                             \
    }                                                                     \
}

#define WRITE_PORT_BUFFER_USHORT(x, y, z) {                               \
    PUSHORT writeBuffer = y;                                              \
    ULONG writeCount;                                                     \
    for (writeCount = 0; writeCount < z; writeCount++, writeBuffer++) {   \
        *(volatile USHORT * const)(x) = *writeBuffer;                     \
        KeFlushWriteBuffer();                                             \
    }                                                                     \
}

#define WRITE_PORT_BUFFER_ULONG(x, y, z) {                                \
    PULONG writeBuffer = y;                                               \
    ULONG writeCount;                                                     \
    for (writeCount = 0; writeCount < z; writeCount++, writeBuffer++) {   \
        *(volatile ULONG * const)(x) = *writeBuffer;                      \
        KeFlushWriteBuffer();                                             \
    }                                                                     \
}

//
// Debug register sanitize macros.
//

#define DR6_LEGAL   0x0000e00f
#define DR7_LEGAL   0xffff0155
#define DR7_ACTIVE  0x00000055

#define SANITIZE_DR6(Dr6, mode) ((Dr6 & DR6_LEGAL));
#define SANITIZE_DR7(Dr7, mode) ((Dr7 & DR7_LEGAL));
#define SANITIZE_DRADDR(DrReg, mode) (                \
    (mode) == KernelMode ?                            \
        (DrReg) :                                     \
        (((PVOID)(DrReg) <= MM_HIGHEST_USER_ADDRESS) ? \
        (DrReg) :                                     \
            (0)                                       \
        )                                             \
    )

#define CR_VOLATILE_FIELDS 0xFF000FFFL

typedef struct _KTRAP_FRAME {
    PVOID TrapFrame;
    UCHAR OldIrql;
    UCHAR PreviousMode;
    UCHAR SavedApcStateIndex;
    UCHAR SavedKernelApcDisable;

    UCHAR ExceptionRecord[(sizeof(EXCEPTION_RECORD) + 7) & (~7)];
    ULONG FILL2;

    ULONG Gpr0;
    ULONG Gpr1;
    ULONG Gpr2;
    ULONG Gpr3;
    ULONG Gpr4;
    ULONG Gpr5;
    ULONG Gpr6;
    ULONG Gpr7;
    ULONG Gpr8;
    ULONG Gpr9;
    ULONG Gpr10;
    ULONG Gpr11;
    ULONG Gpr12;

    DOUBLE Fpr0;
    DOUBLE Fpr1;
    DOUBLE Fpr2;
    DOUBLE Fpr3;
    DOUBLE Fpr4;
    DOUBLE Fpr5;
    DOUBLE Fpr6;
    DOUBLE Fpr7;
    DOUBLE Fpr8;
    DOUBLE Fpr9;
    DOUBLE Fpr10;
    DOUBLE Fpr11;
    DOUBLE Fpr12;
    DOUBLE Fpr13;

    DOUBLE Fpscr;

    ULONG Cr;
    ULONG Xer;
    ULONG Msr;
    ULONG Iar;
    ULONG Lr;
    ULONG Ctr;

    ULONG Dr0;
    ULONG Dr1;
    ULONG Dr2;
    ULONG Dr3;
    ULONG Dr4;
    ULONG Dr5;
    ULONG Dr6;
    ULONG Dr7;
} KTRAP_FRAME, *PKTRAP_FRAME;

#define KTRAP_FRAME_LENGTH ((sizeof(KTRAP_FRAME) + 7) & (~7))
#define KTRAP_FRAME_ALIGN (sizeof(DOUBLE))
#define KTRAP_FRAME_ROUND (KTRAP_FRAME_ALIGN - 1)

typedef struct _KCALLOUT_FRAME {
    STACK_FRAME_HEADER Frame;
    ULONG   CbStk;
    ULONG   TrFr;
    ULONG   InStk;
    ULONG   TrIar;
    ULONG   TrToc;
    ULONG   R3;
    ULONG   R4;
    ULONG   Lr;
    ULONG   Gpr[18];
    DOUBLE  Fpr[18];
} KCALLOUT_FRAME, *PKCALLOUT_FRAME;

typedef struct _UCALLOUT_FRAME {
    STACK_FRAME_HEADER Frame;
    PVOID Buffer;
    ULONG Length;
    ULONG ApiNumber;
    ULONG Lr;
    ULONG Toc;
    ULONG Pad;
} UCALLOUT_FRAME, *PUCALLOUT_FRAME;

typedef struct _KEXCEPTION_FRAME {
    ULONG  Fill1;
    ULONG  Gpr13;
    ULONG  Gpr14;
    ULONG  Gpr15;
    ULONG  Gpr16;
    ULONG  Gpr17;
    ULONG  Gpr18;
    ULONG  Gpr19;
    ULONG  Gpr20;
    ULONG  Gpr21;
    ULONG  Gpr22;
    ULONG  Gpr23;
    ULONG  Gpr24;
    ULONG  Gpr25;
    ULONG  Gpr26;
    ULONG  Gpr27;
    ULONG  Gpr28;
    ULONG  Gpr29;
    ULONG  Gpr30;
    ULONG  Gpr31;

    DOUBLE Fpr14;
    DOUBLE Fpr15;
    DOUBLE Fpr16;
    DOUBLE Fpr17;
    DOUBLE Fpr18;
    DOUBLE Fpr19;
    DOUBLE Fpr20;
    DOUBLE Fpr21;
    DOUBLE Fpr22;
    DOUBLE Fpr23;
    DOUBLE Fpr24;
    DOUBLE Fpr25;
    DOUBLE Fpr26;
    DOUBLE Fpr27;
    DOUBLE Fpr28;
    DOUBLE Fpr29;
    DOUBLE Fpr30;
    DOUBLE Fpr31;
} KEXCEPTION_FRAME, *PKEXCEPTION_FRAME;

typedef struct _KSWAP_FRAME {
    KEXCEPTION_FRAME ExceptionFrame;
    ULONG ConditionRegister;
    ULONG SwapReturn;
} KSWAP_FRAME, *PKSWAP_FRAME;

typedef struct _KFLOATING_SAVE {
    ULONG Reserved;
} KFLOATING_SAVE, *PKFLOATING_SAVE;

//
// PowerPC G4 AltiVec (VMX) processor feature and save/restore state.
//

#define KF_ALTIVEC                              0x00000001UL

#ifndef PF_PPC_ALTIVEC_INSTRUCTIONS_AVAILABLE
#define PF_PPC_ALTIVEC_INSTRUCTIONS_AVAILABLE   63
#endif

#define MSR_VEC_MASK            0x02000000UL
#define MSR_PR_MASK             0x00004000UL

#define KTHREAD_ALTIVEC_USER    0x01
#define KTHREAD_ALTIVEC_KERNEL  0x02

#define KALTIVEC_SAVE_MAGIC_MASK 0xFFFF0000UL
#define KALTIVEC_SAVE_MAGIC      0x41560000UL
#define KALTIVEC_SAVE_THREAD     0x00000001UL
#define KALTIVEC_SAVE_INTERRUPT  0x00000002UL
#define KALTIVEC_SAVE_SWAP_VEC   0x00000008UL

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

extern BOOLEAN KiAltivecPresent;

NTKERNELAPI
NTSTATUS
NTAPI
KeSaveAltivecState (
    OUT PKALTIVEC_SAVE SaveArea
    );

NTKERNELAPI
NTSTATUS
NTAPI
KeRestoreAltivecState (
    IN PKALTIVEC_SAVE SaveArea
    );

VOID
KiInitAltivecRegs (
    VOID
    );

//
// PowerXP kernel-owned user helper block (top 1 KiB of KIPCR2 at 0xFFFFE000,
// clear of KUSER_SHARED_DATA through XP SP2/SP3 and later NT releases) and
// extension system service table (Table 3: 0x3000..0x3FFF).
//

#define POWERXP_USER_HELPER_OFFSET      0x0C00UL
#define POWERXP_USER_HELPER_VA          (KIPCR2 + POWERXP_USER_HELPER_OFFSET)
#define POWERXP_USER_HELPER_CODE_VA     (POWERXP_USER_HELPER_VA + 0x0040UL)
#define POWERXP_USER_HELPER_MAX_SIZE    0x0400UL
#define POWERXP_USER_HELPER_MAGIC       0x50585048UL // "PXPH"
#define POWERXP_USER_HELPER_VERSION     1UL

#define POWERXP_UHF_CMPXCHG64_SYSCALL   0x00000001UL
#define POWERXP_UHF_CMPXCHG64_RAS       0x00000002UL

#define POWERXP_SERVICE_TABLE_INDEX     3UL
#define POWERXP_SYS_CMPXCHG64           0x3000UL

#define POWERXP_CAS64_RAISE_ON_FAULT    0x00000001UL

typedef struct _POWERXP_USER_HELPER_HEADER {
    ULONG Magic;
    ULONG Version;
    ULONG HeaderSize;
    ULONG Features;
    ULONG Cmpxchg64Entry;
    ULONG Cmpxchg64Syscall;
    ULONG RasStart;
    ULONG RasCommit;
    ULONG HelperEnd;
    ULONG Cmpxchg64SyscallEntry;
    ULONG Reserved[6];
} POWERXP_USER_HELPER_HEADER, *PPOWERXP_USER_HELPER_HEADER;

extern BOOLEAN KiPowerXpDisableRas;

VOID
KiPowerXpInitUserHelpers (
    VOID
    );

VOID
KiInitAltivecRegsUser (
    VOID
    );

VOID
KiSaveAltivecRegs (
    OUT PKALTIVEC_STATE State
    );

VOID
KiRestoreAltivecRegs (
    IN PKALTIVEC_STATE State
    );

VOID
KiStopAltivecStreams (
    VOID
    );

NTSTATUS
KiAltivecUnavailable (
    IN struct _KTRAP_FRAME *TrapFrame
    );

VOID
KiRundownAltivec (
    IN struct _KTHREAD *Thread
    );

VOID
KiFreeAltivecState (
    IN struct _KTHREAD *Thread
    );

//
// Expanded AdditionalParameters from NT4's 8 words to 10 words (40 bytes)
// so XP's 17-word syscall #7 (8 reg + 9 stack = 36 bytes) fits while keeping
// TrapFrame 16-byte aligned at offset 0x60.
//

#define STK_SLACK_SPACE 232

typedef struct _KEXCEPTION_STACK_FRAME {
    STACK_FRAME_HEADER Header;
    ULONG AdditionalParameters[10];
    KTRAP_FRAME TrapFrame;
    KEXCEPTION_FRAME ExceptionFrame;
    PVOID Lr;
    PVOID Cr;
    UCHAR SlackSpace[STK_SLACK_SPACE];
} KEXCEPTION_STACK_FRAME, *PKEXCEPTION_STACK_FRAME;

typedef struct _KSPECIAL_REGISTERS {
    ULONG  KernelDr0;
    ULONG  KernelDr1;
    ULONG  KernelDr2;
    ULONG  KernelDr3;
    ULONG  KernelDr4;
    ULONG  KernelDr5;
    ULONG  KernelDr6;
    ULONG  KernelDr7;
    ULONG  Sprg0;
    ULONG  Sprg1;
    ULONG  Sr0;
    ULONG  Sr1;
    ULONG  Sr2;
    ULONG  Sr3;
    ULONG  Sr4;
    ULONG  Sr5;
    ULONG  Sr6;
    ULONG  Sr7;
    ULONG  Sr8;
    ULONG  Sr9;
    ULONG  Sr10;
    ULONG  Sr11;
    ULONG  Sr12;
    ULONG  Sr13;
    ULONG  Sr14;
    ULONG  Sr15;
    ULONG  DBAT0L;
    ULONG  DBAT0U;
    ULONG  DBAT1L;
    ULONG  DBAT1U;
    ULONG  DBAT2L;
    ULONG  DBAT2U;
    ULONG  DBAT3L;
    ULONG  DBAT3U;
    ULONG  IBAT0L;
    ULONG  IBAT0U;
    ULONG  IBAT1L;
    ULONG  IBAT1U;
    ULONG  IBAT2L;
    ULONG  IBAT2U;
    ULONG  IBAT3L;
    ULONG  IBAT3U;
    ULONG  Sdr1;
    ULONG  Reserved[9];
} KSPECIAL_REGISTERS, *PKSPECIAL_REGISTERS;

typedef struct _KPROCESSOR_STATE {
    struct _CONTEXT ContextFrame;
    struct _KSPECIAL_REGISTERS SpecialRegisters;
} KPROCESSOR_STATE, *PKPROCESSOR_STATE;

//
// Processor Control Block (PRCB) for XP SP1 PowerPC.
// Architecturally defined prefix matches halunin; XP executive/MM/Ke/Po
// fields follow.
//

#define PRCB_MINOR_VERSION 1
#define PRCB_MAJOR_VERSION 1
#define PRCB_BUILD_DEBUG        0x0001
#define PRCB_BUILD_UNIPROCESSOR 0x0002

struct _RESTART_BLOCK;
struct _KNODE;

typedef struct _KPRCB {
    USHORT MinorVersion;
    USHORT MajorVersion;

    struct _KTHREAD *CurrentThread;
    struct _KTHREAD *RESTRICTED_POINTER NextThread;
    struct _KTHREAD *IdleThread;
    CCHAR Number;
    CCHAR Reserved;
    USHORT BuildType;
    KAFFINITY SetMember;
    struct _RESTART_BLOCK *RestartBlock;
    ULONG PcrPage;
    ULONG PcrPage2;

    ULONG SystemReserved[15];
    ULONG HalReserved[16];

    // Queued spinlock entries (XP).
    KSPIN_LOCK_QUEUE LockQueue[16];

    // Timing and scheduler counters.
    ULONG DpcTime;
    ULONG DebugDpcTime;
    ULONG InterruptTime;
    ULONG KernelTime;
    ULONG UserTime;
    ULONG AdjustDpcThreshold;
    ULONG InterruptCount;
    ULONG ApcBypassCount;
    ULONG DpcBypassCount;
    ULONG DispatchInterruptCount;
    ULONG SoftwareInterrupts;
    ULONG PageColor;
    LOGICAL SkipTick;

    // NUMA / SMT topology fields expected by XP ke/.
    BOOLEAN MultiThreadSetBusy;
    UCHAR Spare2[3];
    struct _KNODE *ParentNode;
    KAFFINITY MultiThreadProcessorSet;
    struct _KPRCB *MultiThreadSetMaster;
    ULONG ThreadStartCount[2];

    // MP state and saved processor context.
    PKTRAP_FRAME InterruptTrapFrame;
    PVOID Spare1;
    PVOID Spare2Ptr;
    volatile ULONG IpiFrozen;
    struct _KPROCESSOR_STATE ProcessorState;

    // Cache manager performance counters.
    ULONG CcFastReadNoWait;
    ULONG CcFastReadWait;
    ULONG CcFastReadNotPossible;
    ULONG CcCopyReadNoWait;
    ULONG CcCopyReadWait;
    ULONG CcCopyReadNoWaitMiss;

    // Kernel performance counters.
    ULONG KeAlignmentFixupCount;
    ULONG KeContextSwitches;
    ULONG KeDcacheFlushCount;
    ULONG KeExceptionDispatchCount;
    ULONG KeFirstLevelTbFills;
    ULONG KeFloatingEmulationCount;
    ULONG KeIcacheFlushCount;
    ULONG KeSecondLevelTbFills;
    ULONG KeSystemCalls;

    // Per-processor lookaside lists (XP ex/pool.c, io/, ob/, cc/).
    PP_LOOKASIDE_LIST PPLookasideList[16];
    PP_LOOKASIDE_LIST PPNPagedLookasideList[POOL_SMALL_LISTS];
    PP_LOOKASIDE_LIST PPPagedLookasideList[POOL_SMALL_LISTS];

    // MP interprocessor request packet & barrier.
    volatile ULONG PacketBarrier;
    volatile ULONG ReverseStall;
    PVOID IpiFrame;
    volatile PVOID CurrentPacket[3];
    volatile KAFFINITY TargetSet;
    volatile PKIPI_WORKER WorkerRoutine;

    // Request summary and SignalDone (adjacent quadword).
    volatile ULONG RequestSummary;
    volatile struct _KPRCB *SignalDone;

    // DPC queue, stack, and batching.
    LIST_ENTRY DpcListHead;
    PVOID DpcStack;
    KSPIN_LOCK DpcLock;
    ULONG DpcCount;
    volatile ULONG DpcQueueDepth;
    volatile ULONG DpcRoutineActive;
    volatile ULONG DpcInterruptRequested;
    ULONG DpcLastCount;
    ULONG DpcRequestRate;
    ULONG MaximumDpcQueueDepth;
    ULONG MinimumDpcRate;
    ULONG QuantumEnd;

    // Chained interrupts & I/O IRP float.
    PVOID ChainedInterruptList;
    LONG LookasideIrpFloat;

    // MP IPI counts and start count.
    PKIPI_COUNTS IpiCounts;
    LARGE_INTEGER StartCount;

    // Processor info.
    UCHAR VendorString[13];
    UCHAR InitialApicId;
    UCHAR LogicalProcessorsPerPhysicalProcessor;
    ULONG MHz;
    ULONG FeatureBits;

    // Processor power state (XP po/).
    PROCESSOR_POWER_STATE PowerState;

} KPRCB, *PKPRCB, *RESTRICTED_POINTER PRKPRCB;

//
// Page size and address space constants.
//

#define PAGE_SIZE  0x1000
#define PAGE_SHIFT 12L
#define PDI_SHIFT  22
#define PTI_SHIFT  12

#define MM_HIGHEST_USER_ADDRESS (PVOID)0x7FFEFFFF
#define MM_USER_PROBE_ADDRESS   0x7FFF0000
#define MM_LOWEST_USER_ADDRESS  (PVOID)0x00010000
#define MM_SYSTEM_RANGE_START   (PVOID)0x80000000

extern PVOID MmHighestUserAddress;
extern PVOID MmSystemRangeStart;
extern ULONG_PTR MmUserProbeAddress;

#define MmGetProcedureAddress(Address) *((PVOID *)(Address))
#define MmLockPagableCodeSection(Address) MmLockPagableDataSection(*((PVOID *)(Address)))

#define PDE_BASE (ULONG)0xC0300000
#define PTE_BASE (ULONG)0xC0000000

#define MM_LOWEST_SYSTEM_ADDRESS (PVOID)0x80000000
#define SYSTEM_BASE 0x80000000

#define UNCACHED_POLICY 2

typedef struct _DSISR {
    ULONG UpdateReg :  5;
    ULONG DataReg   :  5;
    ULONG Index     :  7;
    ULONG Fill2     :  1;
    ULONG XO        :  2;
    ULONG Fill1     : 12;
} DSISR, *PDSISR;

DSISR KiGetDsisr(VOID);
void  KiSetDsisr(DSISR Value);

#define KiIsThreadNumericStateSaved(a) TRUE
#define KiRundownThread(a) KiRundownAltivec((a))
#define Isx86FeaturePresent(_f_) TRUE

#define ppc_machine_check               1
#define ppc_data_storage                2
#define ppc_instruction_storage         3
#define ppc_external                    4
#define ppc_alignment                   5
#define ppc_program                     6
#define ppc_fp_unavailable              7
#define ppc_decrementer                 8
#define ppc_direct_store_error          9
#define ppc_syscall                     10
#define ppc_trace                       11
#define ppc_fp_assist                   12
#define ppc_run_mode                    13

#ifdef __cplusplus
}
#endif

#endif // defined(_PPC_)

#endif // _PPCH_
