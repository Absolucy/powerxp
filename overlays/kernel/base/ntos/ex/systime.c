/*++

Module Name:

    systime.c

Abstract:

    Executive system time, time zone, timer resolution, evaluation expiration,
    product activation key locking, and executive shutdown services for
    Windows NT 5.1 (PowerPC).

Environment:

    Kernel mode only.

--*/

#include "exp.h"

#define EXP_ONE_SECOND          (10 * 1000 * 1000)
#define EXP_REFRESH_TIME        (-3600)
#define EXP_DEFAULT_SEPERATION  60
#define EXP_PRIVATE_VERSION     0x00000E7A

extern BOOLEAN ExpInTextModeSetup;
extern BOOLEAN ExpTooLateForErrors;
extern ULONG InitSafeBootMode;

LARGE_INTEGER ExpTimeZoneBias;
ULONG ExpCurrentTimeZoneId = 0xffffffff;
RTL_TIME_ZONE_INFORMATION ExpTimeZoneInformation;
LONG ExpLastTimeZoneBias = -1;
LONG ExpAltTimeZoneBias;
ULONG ExpRealTimeIsUniversal;
BOOLEAN ExpSystemIsInCmosMode = TRUE;
BOOLEAN ExCmosClockIsSane = TRUE;
ULONG ExpMaxTimeSeperationBeforeCorrect = EXP_DEFAULT_SEPERATION;

KDPC ExpTimeZoneDpc;
KTIMER ExpTimeZoneTimer;
WORK_QUEUE_ITEM ExpTimeZoneWorkItem;

KDPC ExpCenturyDpc;
KTIMER ExpCenturyTimer;
WORK_QUEUE_ITEM ExpCenturyWorkItem;
LARGE_INTEGER ExpNextCenturyTime;
TIME_FIELDS ExpNextCenturyTimeFields;

KDPC ExpTimeRefreshDpc;
KTIMER ExpTimeRefreshTimer;
WORK_QUEUE_ITEM ExpTimeRefreshWorkItem;
LARGE_INTEGER ExpTimeRefreshInterval;
LARGE_INTEGER ExpNextSystemCutover;

ERESOURCE ExpTimeRefreshLock;
ULONG ExpOkToTimeRefresh;
ULONG ExpOkToTimeZoneRefresh;
ULONG ExpRefreshFailures;
ULONG ExpRefreshCount;

ULONG ExpNtExpirationDataLength = sizeof(ExpNtExpirationData);
LARGE_INTEGER ExpNtExpirationDate;
LARGE_INTEGER ExpNtInstallationDate;
BOOLEAN ExpShuttingDown;
BOOLEAN ExpNextExpirationIsFatal;
WORK_QUEUE_ITEM ExpWatchExpirationDataWorkItem;
HANDLE ExpExpirationDataKey;
ULONG ExpExpirationDataChangeBuffer;
IO_STATUS_BLOCK ExpExpirationDataIoSb;

ULONG ExpTimerResolutionCount = 0;
ULONG ExpKernelResolutionCount = 0;
LARGE_INTEGER ExpLastShutDown;

VOID
ExpCenturyDpcRoutine (
    IN PKDPC Dpc,
    IN PVOID DeferredContext,
    IN PVOID SystemArgument1,
    IN PVOID SystemArgument2
    );

VOID
ExpSetSystemTime (
    IN BOOLEAN UpdateCmos,
    IN BOOLEAN UpdateInterruptTime,
    IN LARGE_INTEGER NewTime,
    OUT PLARGE_INTEGER OldTime
    );

BOOLEAN
ExpRefreshTimeZoneInformation (
    IN PLARGE_INTEGER CurrentUniversalTime
    );

#ifdef ALLOC_PRAGMA
#pragma alloc_text(PAGE, ExpTimeZoneWork)
#pragma alloc_text(PAGE, ExpTimeRefreshWork)
#pragma alloc_text(PAGE, ExpRefreshTimeZoneInformation)
#pragma alloc_text(PAGE, NtQuerySystemTime)
#pragma alloc_text(PAGE, NtSetSystemTime)
#pragma alloc_text(PAGE, NtQueryTimerResolution)
#pragma alloc_text(PAGE, NtSetTimerResolution)
#pragma alloc_text(PAGE, ExSetTimerResolution)
#pragma alloc_text(PAGE, ExShutdownSystem)
#pragma alloc_text(PAGE, ExpExpirationThread)
#pragma alloc_text(PAGE, ExpWatchExpirationDataWork)
#pragma alloc_text(PAGE, NtLockProductActivationKeys)
#pragma alloc_text(INIT, ExInitializeTimeRefresh)
#endif

BOOLEAN
ExAcquireTimeRefreshLock (
    IN BOOLEAN Wait
    )
{
    KeEnterCriticalRegion();
    if (!ExAcquireResourceExclusiveLite(&ExpTimeRefreshLock, Wait)) {
        KeLeaveCriticalRegion();
        return FALSE;
    }

    return TRUE;
}

VOID
ExReleaseTimeRefreshLock (
    VOID
    )
{
    ExReleaseResourceLite(&ExpTimeRefreshLock);
    KeLeaveCriticalRegion();
}

VOID
ExpTimeRefreshDpcRoutine (
    IN PKDPC Dpc,
    IN PVOID DeferredContext,
    IN PVOID SystemArgument1,
    IN PVOID SystemArgument2
    )
{
    UNREFERENCED_PARAMETER(Dpc);
    UNREFERENCED_PARAMETER(DeferredContext);
    UNREFERENCED_PARAMETER(SystemArgument1);
    UNREFERENCED_PARAMETER(SystemArgument2);

    if (InterlockedIncrement((PLONG)&ExpOkToTimeRefresh) == 1) {
        ExQueueWorkItem(&ExpTimeRefreshWorkItem, DelayedWorkQueue);
    }
}

VOID
ExpTimeZoneDpcRoutine (
    IN PKDPC Dpc,
    IN PVOID DeferredContext,
    IN PVOID SystemArgument1,
    IN PVOID SystemArgument2
    )
{
    UNREFERENCED_PARAMETER(Dpc);
    UNREFERENCED_PARAMETER(DeferredContext);
    UNREFERENCED_PARAMETER(SystemArgument1);
    UNREFERENCED_PARAMETER(SystemArgument2);

    if (InterlockedIncrement((PLONG)&ExpOkToTimeZoneRefresh) == 1) {
        ExQueueWorkItem(&ExpTimeZoneWorkItem, DelayedWorkQueue);
    }
}

VOID
ExpCenturyDpcRoutine (
    IN PKDPC Dpc,
    IN PVOID DeferredContext,
    IN PVOID SystemArgument1,
    IN PVOID SystemArgument2
    )
{
    UNREFERENCED_PARAMETER(Dpc);
    UNREFERENCED_PARAMETER(DeferredContext);
    UNREFERENCED_PARAMETER(SystemArgument1);
    UNREFERENCED_PARAMETER(SystemArgument2);

    if (InterlockedIncrement((PLONG)&ExpOkToTimeZoneRefresh) == 1) {
        ExQueueWorkItem(&ExpTimeZoneWorkItem, DelayedWorkQueue);
    }
}

VOID
ExpTimeZoneWork (
    IN PVOID Context
    )
{
    UNREFERENCED_PARAMETER(Context);

    PAGED_CODE();

    do {
        ZwSetSystemTime(NULL, NULL);
    } while (InterlockedDecrement((PLONG)&ExpOkToTimeZoneRefresh) != 0);
}

VOID
ExpSetSystemTime (
    IN BOOLEAN UpdateCmos,
    IN BOOLEAN UpdateInterruptTime,
    IN LARGE_INTEGER NewTime,
    OUT PLARGE_INTEGER OldTime
    )
{
    LARGE_INTEGER CmosTime;
    TIME_FIELDS TimeFields;

    if (ExpRealTimeIsUniversal != 0) {
        CmosTime = NewTime;
    } else {
        ExSystemTimeToLocalTime(&NewTime, &CmosTime);
    }

    KeSetSystemTime(&NewTime, OldTime, UpdateInterruptTime, UpdateCmos ? &CmosTime : NULL);

    if (UpdateCmos) {
        ExpRefreshTimeZoneInformation(&CmosTime);
        if (ExpRealTimeIsUniversal == 0 && !ExpSystemIsInCmosMode) {
            ExSystemTimeToLocalTime(&NewTime, &CmosTime);
            RtlTimeToTimeFields(&CmosTime, &TimeFields);
            ExCmosClockIsSane = HalSetRealTimeClock(&TimeFields);
        }
    }

    PoNotifySystemTimeSet();
}

VOID
ExUpdateSystemTimeFromCmos (
    IN BOOLEAN UpdateInterruptTime,
    IN ULONG MaxSepInSeconds
    )
{
    LARGE_INTEGER SystemTime;
    LARGE_INTEGER CmosTime;
    LARGE_INTEGER KeTime;
    LARGE_INTEGER TimeDiff;
    LARGE_INTEGER MaxSeparation;
    TIME_FIELDS TimeFields;

    if (!ExCmosClockIsSane) {
        return;
    }

    MaxSeparation.QuadPart = UInt32x32To64(
        MaxSepInSeconds != 0 ? MaxSepInSeconds : ExpMaxTimeSeperationBeforeCorrect,
        EXP_ONE_SECOND);

    if (!HalQueryRealTimeClock(&TimeFields)) {
        return;
    }

    if (!RtlTimeFieldsToTime(&TimeFields, &CmosTime)) {
        ExCmosClockIsSane = FALSE;
        return;
    }

    if (ExpRealTimeIsUniversal != 0) {
        SystemTime = CmosTime;
    } else {
        ExLocalTimeToSystemTime(&CmosTime, &SystemTime);
    }

    KeQuerySystemTime(&KeTime);
    if (SystemTime.QuadPart > KeTime.QuadPart) {
        TimeDiff.QuadPart = SystemTime.QuadPart - KeTime.QuadPart;
    } else {
        TimeDiff.QuadPart = KeTime.QuadPart - SystemTime.QuadPart;
    }

    if (TimeDiff.QuadPart > MaxSeparation.QuadPart) {
        ExpSetSystemTime(FALSE, UpdateInterruptTime, SystemTime, &KeTime);
    }
}

VOID
ExpTimeRefreshWork (
    IN PVOID Context
    )
{
    LARGE_INTEGER KeTime;
    HANDLE Thread;
    NTSTATUS Status;

    UNREFERENCED_PARAMETER(Context);

    PAGED_CODE();

    do {
        if (!ExpSetupModeDetected && !ExpInTextModeSetup) {
            ExpRefreshCount += 1;
        }

        if (KeTimeSynchronization != FALSE) {
            ExAcquireTimeRefreshLock(TRUE);
            ExUpdateSystemTimeFromCmos(FALSE, 0);
            ExReleaseTimeRefreshLock();
        }

        if (ExpNtExpirationData[1] != 0) {
            KeQuerySystemTime(&KeTime);
            if (KeTime.QuadPart >= ExpNtExpirationDate.QuadPart) {
                if (ExpNextExpirationIsFatal) {
                    PoShutdownBugCheck(FALSE,
                                       END_OF_NT_EVALUATION_PERIOD,
                                       ExpNtInstallationDate.LowPart,
                                       ExpNtInstallationDate.HighPart,
                                       ExpNtExpirationData[1],
                                       0);
                } else {
                    ExpNextExpirationIsFatal = TRUE;
                    Status = PsCreateSystemThread(&Thread,
                                                  THREAD_ALL_ACCESS,
                                                  NULL,
                                                  NULL,
                                                  NULL,
                                                  ExpExpirationThread,
                                                  (PVOID)STATUS_EVALUATION_EXPIRATION);
                    if (NT_SUCCESS(Status)) {
                        ZwClose(Thread);
                    }
                }
            }
        }
    } while (InterlockedDecrement((PLONG)&ExpOkToTimeRefresh) != 0);

    KeSetTimer(&ExpTimeRefreshTimer,
               ExpTimeRefreshInterval,
               &ExpTimeRefreshDpc);
}

VOID
ExInitializeTimeRefresh (
    VOID
    )
{
    LARGE_INTEGER ExpirationPeriod;
    UNICODE_STRING KeyName;
    OBJECT_ATTRIBUTES ObjectAttributes;
    ULONG PrivateVer = EXP_PRIVATE_VERSION;
    NTSTATUS Status;

    ZwLockProductActivationKeys(&PrivateVer, NULL);

    if (ExpSetupModeDetected) {
        ExpNtExpirationData[1] = 0;
    }

    if (ExpNtExpirationData[1] != 0) {
        if (ExpNtExpirationData[0] == 0 && ExpNtExpirationData[2] == 0) {
            KeQuerySystemTime(&ExpNtInstallationDate);
        } else {
            ExpNtInstallationDate.LowPart = ExpNtExpirationData[0];
            ExpNtInstallationDate.HighPart = ExpNtExpirationData[2];
        }

        ExpirationPeriod.QuadPart = UInt32x32To64(EXP_ONE_SECOND,
                                                  ExpNtExpirationData[1] * 60);
        ExpNtExpirationDate.QuadPart =
            ExpNtInstallationDate.QuadPart + ExpirationPeriod.QuadPart;
        SharedUserData->SystemExpirationDate = ExpNtExpirationDate;

        ExpShuttingDown = FALSE;
        ExInitializeWorkItem(&ExpWatchExpirationDataWorkItem,
                             ExpWatchExpirationDataWork,
                             NULL);

        RtlInitUnicodeString(
            &KeyName,
            L"\\Registry\\Machine\\System\\CurrentControlSet\\Control\\Session Manager\\Executive");
        InitializeObjectAttributes(&ObjectAttributes,
                                   &KeyName,
                                   OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE,
                                   NULL,
                                   NULL);
        Status = ZwOpenKey(&ExpExpirationDataKey,
                           KEY_READ | KEY_NOTIFY | KEY_WRITE,
                           &ObjectAttributes);
        if (NT_SUCCESS(Status)) {
            ZwNotifyChangeKey(ExpExpirationDataKey,
                              NULL,
                              (PIO_APC_ROUTINE)&ExpWatchExpirationDataWorkItem,
                              (PVOID)DelayedWorkQueue,
                              &ExpExpirationDataIoSb,
                              REG_LEGAL_CHANGE_FILTER,
                              FALSE,
                              &ExpExpirationDataChangeBuffer,
                              sizeof(ExpExpirationDataChangeBuffer),
                              TRUE);
        }
    } else {
        ExpNtExpirationDate.QuadPart = 0;
        SharedUserData->SystemExpirationDate.QuadPart = 0;
    }

    ExInitializeResourceLite(&ExpTimeRefreshLock);

    KeInitializeDpc(&ExpTimeRefreshDpc, ExpTimeRefreshDpcRoutine, NULL);
    ExInitializeWorkItem(&ExpTimeRefreshWorkItem, ExpTimeRefreshWork, NULL);
    KeInitializeTimer(&ExpTimeRefreshTimer);

    ExpTimeRefreshInterval.QuadPart = Int32x32To64(EXP_ONE_SECOND, EXP_REFRESH_TIME);
    KeSetTimer(&ExpTimeRefreshTimer,
               ExpTimeRefreshInterval,
               &ExpTimeRefreshDpc);
}

BOOLEAN
ExpRefreshTimeZoneInformation (
    IN PLARGE_INTEGER CurrentUniversalTime
    )
{
    NTSTATUS Status;
    RTL_TIME_ZONE_INFORMATION Tzi;
    LARGE_INTEGER NewTimeZoneBias;
    LARGE_INTEGER LocalCustomBias;
    LARGE_INTEGER StandardTime;
    LARGE_INTEGER DaylightTime;
    LARGE_INTEGER NextCutover;
    TIME_FIELDS CurrentFields;
    LONG ActiveBias;

    PAGED_CODE();

    if (ExpTimeZoneWorkItem.WorkerRoutine == NULL) {
        ExInitializeTimeRefresh();

        KeInitializeDpc(&ExpTimeZoneDpc, ExpTimeZoneDpcRoutine, NULL);
        ExInitializeWorkItem(&ExpTimeZoneWorkItem, ExpTimeZoneWork, NULL);
        KeInitializeTimer(&ExpTimeZoneTimer);

        KeInitializeDpc(&ExpCenturyDpc, ExpCenturyDpcRoutine, NULL);
        ExInitializeWorkItem(&ExpCenturyWorkItem, ExpTimeZoneWork, NULL);
        KeInitializeTimer(&ExpCenturyTimer);

        RtlZeroMemory(&ExpNextCenturyTimeFields, sizeof(ExpNextCenturyTimeFields));
        ExpNextCenturyTimeFields.Month = 1;
        ExpNextCenturyTimeFields.Day = 1;
        ExpNextCenturyTimeFields.Milliseconds = 1;
    }

    Status = RtlQueryTimeZoneInformation(&Tzi);
    if (!NT_SUCCESS(Status)) {
        ExpSystemIsInCmosMode = TRUE;
        ExpRefreshFailures += 1;
        return FALSE;
    }

    NewTimeZoneBias.QuadPart = Int32x32To64(Tzi.Bias * 60, EXP_ONE_SECOND);
    ActiveBias = Tzi.Bias;

    if (Tzi.StandardStart.Month != 0 && Tzi.DaylightStart.Month != 0) {
        if (!RtlCutoverTimeToSystemTime(&Tzi.StandardStart,
                                        &StandardTime,
                                        CurrentUniversalTime,
                                        TRUE) ||
            !RtlCutoverTimeToSystemTime(&Tzi.DaylightStart,
                                        &DaylightTime,
                                        CurrentUniversalTime,
                                        TRUE)) {
            ExpSystemIsInCmosMode = TRUE;
            ExpRefreshFailures += 1;
            return FALSE;
        }

        if (DaylightTime.QuadPart < StandardTime.QuadPart) {
            if (CurrentUniversalTime->QuadPart >= DaylightTime.QuadPart &&
                CurrentUniversalTime->QuadPart < StandardTime.QuadPart) {
                if (!RtlCutoverTimeToSystemTime(&Tzi.StandardStart,
                                                &NextCutover,
                                                CurrentUniversalTime,
                                                FALSE)) {
                    ExpSystemIsInCmosMode = TRUE;
                    ExpRefreshFailures += 1;
                    return FALSE;
                }
                ExpCurrentTimeZoneId = TIME_ZONE_ID_DAYLIGHT;
            } else {
                if (!RtlCutoverTimeToSystemTime(&Tzi.DaylightStart,
                                                &NextCutover,
                                                CurrentUniversalTime,
                                                FALSE)) {
                    ExpSystemIsInCmosMode = TRUE;
                    ExpRefreshFailures += 1;
                    return FALSE;
                }
                ExpCurrentTimeZoneId = TIME_ZONE_ID_STANDARD;
            }
        } else {
            if (CurrentUniversalTime->QuadPart >= StandardTime.QuadPart &&
                CurrentUniversalTime->QuadPart < DaylightTime.QuadPart) {
                if (!RtlCutoverTimeToSystemTime(&Tzi.DaylightStart,
                                                &NextCutover,
                                                CurrentUniversalTime,
                                                FALSE)) {
                    ExpSystemIsInCmosMode = TRUE;
                    ExpRefreshFailures += 1;
                    return FALSE;
                }
                ExpCurrentTimeZoneId = TIME_ZONE_ID_STANDARD;
            } else {
                if (!RtlCutoverTimeToSystemTime(&Tzi.StandardStart,
                                                &NextCutover,
                                                CurrentUniversalTime,
                                                FALSE)) {
                    ExpSystemIsInCmosMode = TRUE;
                    ExpRefreshFailures += 1;
                    return FALSE;
                }
                ExpCurrentTimeZoneId = TIME_ZONE_ID_DAYLIGHT;
            }
        }

        SharedUserData->TimeZoneId = ExpCurrentTimeZoneId;

        if (ExpCurrentTimeZoneId == TIME_ZONE_ID_DAYLIGHT) {
            LocalCustomBias.QuadPart = Int32x32To64(Tzi.DaylightBias * 60, EXP_ONE_SECOND);
            ActiveBias += Tzi.DaylightBias;
        } else {
            LocalCustomBias.QuadPart = Int32x32To64(Tzi.StandardBias * 60, EXP_ONE_SECOND);
            ActiveBias += Tzi.StandardBias;
        }

        ExpTimeZoneBias.QuadPart = NewTimeZoneBias.QuadPart + LocalCustomBias.QuadPart;
        SharedUserData->TimeZoneBias.High2Time = ExpTimeZoneBias.HighPart;
        SharedUserData->TimeZoneBias.LowPart = ExpTimeZoneBias.LowPart;
        SharedUserData->TimeZoneBias.High1Time = ExpTimeZoneBias.HighPart;

        ExpTimeZoneInformation = Tzi;
        ExpLastTimeZoneBias = ActiveBias;
        ExpSystemIsInCmosMode = FALSE;

        ExLocalTimeToSystemTime(&NextCutover, &ExpNextSystemCutover);
        KeSetTimer(&ExpTimeZoneTimer, ExpNextSystemCutover, &ExpTimeZoneDpc);
    } else {
        KeCancelTimer(&ExpTimeZoneTimer);
        ExpTimeZoneBias = NewTimeZoneBias;
        SharedUserData->TimeZoneBias.High2Time = ExpTimeZoneBias.HighPart;
        SharedUserData->TimeZoneBias.LowPart = ExpTimeZoneBias.LowPart;
        SharedUserData->TimeZoneBias.High1Time = ExpTimeZoneBias.HighPart;

        ExpCurrentTimeZoneId = TIME_ZONE_ID_UNKNOWN;
        SharedUserData->TimeZoneId = ExpCurrentTimeZoneId;
        ExpTimeZoneInformation = Tzi;
        ExpLastTimeZoneBias = ActiveBias;
        ExpSystemIsInCmosMode = FALSE;
    }

    //
    // Arm the century rollover timer for the start of the next century.
    //

    RtlTimeToTimeFields(CurrentUniversalTime, &CurrentFields);
    ExpNextCenturyTimeFields.Year = (CSHORT)(((CurrentFields.Year / 100) + 1) * 100);
    if (RtlTimeFieldsToTime(&ExpNextCenturyTimeFields, &ExpNextCenturyTime)) {
        if (ExpRealTimeIsUniversal == 0) {
            ExLocalTimeToSystemTime(&ExpNextCenturyTime, &ExpNextCenturyTime);
        }
        KeSetTimer(&ExpCenturyTimer, ExpNextCenturyTime, &ExpCenturyDpc);
    }

    if (ExpRealTimeIsUniversal == 0) {
        RtlSetActiveTimeBias(ExpLastTimeZoneBias);
    }

    return TRUE;
}

NTSTATUS
NtQuerySystemTime (
    OUT PLARGE_INTEGER SystemTime
    )
{
    LARGE_INTEGER CurrentTime;
    KPROCESSOR_MODE PreviousMode;
    NTSTATUS ReturnValue;

    PAGED_CODE();

    try {
        PreviousMode = KeGetPreviousMode();
        if (PreviousMode != KernelMode) {
            ProbeForWrite((PVOID)SystemTime, sizeof(LARGE_INTEGER), sizeof(ULONG));
        }

        KeQuerySystemTime(&CurrentTime);
        *SystemTime = CurrentTime;
        ReturnValue = STATUS_SUCCESS;
    } except (EXCEPTION_EXECUTE_HANDLER) {
        ReturnValue = GetExceptionCode();
    }

    return ReturnValue;
}

NTSTATUS
NtSetSystemTime (
    IN PLARGE_INTEGER SystemTime,
    OUT PLARGE_INTEGER PreviousTime OPTIONAL
    )
{
    LARGE_INTEGER CurrentTime;
    LARGE_INTEGER NewTime;
    LARGE_INTEGER CmosTime;
    KPROCESSOR_MODE PreviousMode;
    TIME_FIELDS TimeFields;
    BOOLEAN CmosMode;
    NTSTATUS Status;

    PAGED_CODE();

    PreviousMode = KeGetPreviousMode();

    if (ARGUMENT_PRESENT(SystemTime)) {
        if (!SeSinglePrivilegeCheck(SeSystemtimePrivilege, PreviousMode)) {
            return STATUS_PRIVILEGE_NOT_HELD;
        }

        try {
            if (PreviousMode != KernelMode) {
                ProbeForRead((PVOID)SystemTime, sizeof(LARGE_INTEGER), sizeof(ULONG));
                if (ARGUMENT_PRESENT(PreviousTime)) {
                    ProbeForWrite((PVOID)PreviousTime, sizeof(LARGE_INTEGER), sizeof(ULONG));
                }
            }

            NewTime = *SystemTime;
        } except (EXCEPTION_EXECUTE_HANDLER) {
            return GetExceptionCode();
        }

        if (NewTime.HighPart < 0 || NewTime.HighPart > 0x20000000) {
            return STATUS_INVALID_PARAMETER;
        }

        ExAcquireTimeRefreshLock(TRUE);
        ExpSetSystemTime(TRUE, FALSE, NewTime, &CurrentTime);
        SeAuditSystemTimeChange(CurrentTime, NewTime);
        ExReleaseTimeRefreshLock();

        if (ARGUMENT_PRESENT(PreviousTime)) {
            try {
                *PreviousTime = CurrentTime;
            } except (EXCEPTION_EXECUTE_HANDLER) {
                return GetExceptionCode();
            }
        }

        return STATUS_SUCCESS;
    }

    //
    // SystemTime == NULL refreshes time zone bias and reconciles CMOS time.
    //

    ExAcquireTimeRefreshLock(TRUE);
    Status = STATUS_INVALID_PARAMETER;
    CmosMode = ExpSystemIsInCmosMode;

    if (HalQueryRealTimeClock(&TimeFields) &&
        RtlTimeFieldsToTime(&TimeFields, &CmosTime)) {
        if (ExpRefreshTimeZoneInformation(&CmosTime)) {
            if (ExpRealTimeIsUniversal == 0) {
                KeQuerySystemTime(&CurrentTime);
                if (!CmosMode) {
                    ExSystemTimeToLocalTime(&CurrentTime, &CmosTime);
                    RtlTimeToTimeFields(&CmosTime, &TimeFields);
                    ExCmosClockIsSane = HalSetRealTimeClock(&TimeFields);
                } else {
                    ExLocalTimeToSystemTime(&CmosTime, &NewTime);
                    KeSetSystemTime(&NewTime, &CurrentTime, FALSE, NULL);
                    PoNotifySystemTimeSet();
                }
            }

            Status = STATUS_SUCCESS;
        }
    }

    ExReleaseTimeRefreshLock();
    return Status;
}

NTSTATUS
NtQueryTimerResolution (
    OUT PULONG MaximumTime,
    OUT PULONG MinimumTime,
    OUT PULONG CurrentTime
    )
{
    KPROCESSOR_MODE PreviousMode;
    NTSTATUS ReturnValue;

    PAGED_CODE();

    try {
        PreviousMode = KeGetPreviousMode();
        if (PreviousMode != KernelMode) {
            ProbeForWriteUlong(MaximumTime);
            ProbeForWriteUlong(MinimumTime);
            ProbeForWriteUlong(CurrentTime);
        }

        *MaximumTime = KeMaximumIncrement;
        *MinimumTime = KeMinimumIncrement;
        *CurrentTime = KeTimeIncrement;
        ReturnValue = STATUS_SUCCESS;
    } except (ExSystemExceptionFilter()) {
        ReturnValue = GetExceptionCode();
    }

    return ReturnValue;
}

NTSTATUS
NtSetTimerResolution (
    IN ULONG DesiredTime,
    IN BOOLEAN SetResolution,
    OUT PULONG ActualTime
    )
{
    ULONG NewResolution;
    PEPROCESS Process;
    NTSTATUS Status;

    PAGED_CODE();

    ExAcquireTimeRefreshLock(TRUE);

    Process = PsGetCurrentProcess();
    try {
        if (KeGetPreviousMode() != KernelMode) {
            ProbeForWriteUlong(ActualTime);
        }

        NewResolution = KeTimeIncrement;
        Status = STATUS_SUCCESS;

        if (SetResolution == FALSE) {
            if ((PS_TEST_CLEAR_BITS(&Process->Flags,
                                    PS_PROCESS_FLAGS_SET_TIMER_RESOLUTION) &
                 PS_PROCESS_FLAGS_SET_TIMER_RESOLUTION) == 0) {
                Status = STATUS_TIMER_RESOLUTION_NOT_SET;
            } else {
                ExpTimerResolutionCount -= 1;
                if (ExpTimerResolutionCount == 0) {
                    KeSetSystemAffinityThread((KAFFINITY)1);
                    NewResolution = HalSetTimeIncrement(KeMaximumIncrement);
                    KeRevertToUserAffinityThread();
                    KeTimeIncrement = NewResolution;
                }
            }
        } else {
            if ((PS_TEST_SET_BITS(&Process->Flags,
                                  PS_PROCESS_FLAGS_SET_TIMER_RESOLUTION) &
                 PS_PROCESS_FLAGS_SET_TIMER_RESOLUTION) == 0) {
                ExpTimerResolutionCount += 1;
            }

            if (DesiredTime < KeMinimumIncrement) {
                DesiredTime = KeMinimumIncrement;
            }

            if (DesiredTime < KeTimeIncrement) {
                KeSetSystemAffinityThread((KAFFINITY)1);
                NewResolution = HalSetTimeIncrement(DesiredTime);
                KeRevertToUserAffinityThread();
                KeTimeIncrement = NewResolution;
            }
        }

        try {
            *ActualTime = NewResolution;
        } except (ExSystemExceptionFilter()) {
            NOTHING;
        }
    } except (ExSystemExceptionFilter()) {
        Status = GetExceptionCode();
    }

    ExReleaseTimeRefreshLock();
    return Status;
}

ULONG
ExSetTimerResolution (
    IN ULONG DesiredTime,
    IN BOOLEAN SetResolution
    )
{
    ULONG NewResolution;

    PAGED_CODE();

    ExAcquireTimeRefreshLock(TRUE);

    NewResolution = KeTimeIncrement;
    if (SetResolution != FALSE) {
        if (ExpKernelResolutionCount == 0) {
            ExpTimerResolutionCount += 1;
        }
        ExpKernelResolutionCount += 1;

        if (DesiredTime < KeMinimumIncrement) {
            DesiredTime = KeMinimumIncrement;
        }

        if (DesiredTime < KeTimeIncrement) {
            KeSetSystemAffinityThread((KAFFINITY)1);
            NewResolution = HalSetTimeIncrement(DesiredTime);
            KeRevertToUserAffinityThread();
            KeTimeIncrement = NewResolution;
        }
    } else if (ExpKernelResolutionCount != 0) {
        ExpKernelResolutionCount -= 1;
        if (ExpKernelResolutionCount == 0) {
            ExpTimerResolutionCount -= 1;
            if (ExpTimerResolutionCount == 0) {
                KeSetSystemAffinityThread((KAFFINITY)1);
                NewResolution = HalSetTimeIncrement(KeMaximumIncrement);
                KeRevertToUserAffinityThread();
                KeTimeIncrement = NewResolution;
            }
        }
    }

    ExReleaseTimeRefreshLock();
    return NewResolution;
}

VOID
ExSystemTimeToLocalTime (
    IN PLARGE_INTEGER SystemTime,
    OUT PLARGE_INTEGER LocalTime
    )
{
    LocalTime->QuadPart = SystemTime->QuadPart - ExpTimeZoneBias.QuadPart;
}

VOID
ExLocalTimeToSystemTime (
    IN PLARGE_INTEGER LocalTime,
    OUT PLARGE_INTEGER SystemTime
    )
{
    SystemTime->QuadPart = LocalTime->QuadPart + ExpTimeZoneBias.QuadPart;
}

VOID
ExShutdownSystem (
    IN ULONG Phase
    )
{
    UNICODE_STRING KeyName;
    UNICODE_STRING KeyValueName;
    OBJECT_ATTRIBUTES ObjectAttributes;
    HANDLE Key;
    LARGE_INTEGER ShutDownTime;
    NTSTATUS Status;

    PAGED_CODE();

    if (Phase == 0) {
        ExpTooLateForErrors = TRUE;

        if (ExpNtExpirationData[1] != 0) {
            ExpShuttingDown = TRUE;
            RtlInitUnicodeString(
                &KeyName,
                L"\\Registry\\Machine\\System\\CurrentControlSet\\Control\\Session Manager\\Executive");
            InitializeObjectAttributes(&ObjectAttributes,
                                       &KeyName,
                                       OBJ_CASE_INSENSITIVE,
                                       NULL,
                                       NULL);
            Status = NtOpenKey(&Key, GENERIC_WRITE, &ObjectAttributes);
            if (NT_SUCCESS(Status)) {
                RtlInitUnicodeString(&KeyValueName, L"PriorityQuantumMatrix");
                NtSetValueKey(Key,
                              &KeyValueName,
                              0,
                              REG_BINARY,
                              &ExpNtExpirationData[0],
                              sizeof(ExpNtExpirationData));
                NtFlushKey(Key);
                NtClose(Key);
            }
        }

        if (!ExpInTextModeSetup) {
            ExpShuttingDown = TRUE;
            KeQuerySystemTime(&ShutDownTime);

            RtlInitUnicodeString(
                &KeyName,
                L"\\Registry\\Machine\\System\\CurrentControlSet\\Control\\Windows");
            InitializeObjectAttributes(&ObjectAttributes,
                                       &KeyName,
                                       OBJ_CASE_INSENSITIVE,
                                       NULL,
                                       NULL);
            Status = NtOpenKey(&Key,
                               KEY_READ | KEY_WRITE | KEY_NOTIFY,
                               &ObjectAttributes);
            if (NT_SUCCESS(Status)) {
                RtlInitUnicodeString(&KeyValueName, L"ShutdownTime");
                NtSetValueKey(Key,
                              &KeyValueName,
                              0,
                              REG_BINARY,
                              &ShutDownTime,
                              sizeof(ShutDownTime));
                NtFlushKey(Key);
                NtClose(Key);
            }
        }

        if (ExpDefaultErrorPort != NULL) {
            ObDereferenceObject(ExpDefaultErrorPort);
            ExpDefaultErrorPort = NULL;
        }

        if (ExpDefaultErrorPortProcess != NULL) {
            ObDereferenceObject(ExpDefaultErrorPortProcess);
            ExpDefaultErrorPortProcess = NULL;
        }

        KeEnterCriticalRegion();
        ExAcquireResourceExclusiveLite(&ExpKeyManipLock, TRUE);

        if (ExpControlKey[0] != NULL) {
            ObDereferenceObject(ExpControlKey[0]);
            ExpControlKey[0] = NULL;
        }

        if (ExpControlKey[1] != NULL) {
            ObDereferenceObject(ExpControlKey[1]);
            ExpControlKey[1] = NULL;
        }

        if (ExpExpirationDataKey != NULL) {
            ObCloseHandle(ExpExpirationDataKey, KernelMode);
            ExpExpirationDataKey = NULL;
        }

        if (ExpProductTypeKey != NULL) {
            ObCloseHandle(ExpProductTypeKey, KernelMode);
            ExpProductTypeKey = NULL;
        }

        if (ExpSetupKey != NULL) {
            ObCloseHandle(ExpSetupKey, KernelMode);
            ExpSetupKey = NULL;
        }

        ExReleaseResourceLite(&ExpKeyManipLock);
        KeLeaveCriticalRegion();
    } else if (Phase == 1) {
        if (PoCleanShutdownEnabled() & PO_CLEAN_SHUTDOWN_PAGING) {
            ExSwapinWorkerThreads(FALSE);
        }
    } else {
        if (PoCleanShutdownEnabled() & PO_CLEAN_SHUTDOWN_WORKERS) {
            ExpShutdownWorkerThreads();
        }
        ExDeleteResourceLite(&ExpKeyManipLock);
    }
}

VOID
ExpExpirationThread (
    IN PVOID StartContext
    )
{
    NTSTATUS Status;
    ULONG Response;

    PAGED_CODE();

    if (StartContext != NULL) {
        Status = ExRaiseHardError((NTSTATUS)(ULONG_PTR)StartContext,
                                  0,
                                  0,
                                  NULL,
                                  OptionOk,
                                  &Response);
        PsTerminateSystemThread(Status);
    }
}

static VOID
ExpWatchExpirationDataWork (
    IN PVOID Context
    )
{
    UNICODE_STRING KeyName;
    UNICODE_STRING KeyValueName;
    OBJECT_ATTRIBUTES ObjectAttributes;
    NTSTATUS Status;

    UNREFERENCED_PARAMETER(Context);

    PAGED_CODE();

    if (ExpExpirationDataKey != NULL) {
        ZwClose(ExpExpirationDataKey);
        ExpExpirationDataKey = NULL;
    }

    if (ExpShuttingDown) {
        return;
    }

    RtlInitUnicodeString(
        &KeyName,
        L"\\Registry\\Machine\\System\\CurrentControlSet\\Control\\Session Manager\\Executive");
    InitializeObjectAttributes(&ObjectAttributes,
                               &KeyName,
                               OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE,
                               NULL,
                               NULL);
    Status = ZwOpenKey(&ExpExpirationDataKey,
                       KEY_READ | KEY_NOTIFY | KEY_WRITE,
                       &ObjectAttributes);
    if (!NT_SUCCESS(Status)) {
        ExpExpirationDataKey = NULL;
        return;
    }

    if (!ExpSetupModeDetected) {
        RtlInitUnicodeString(&KeyValueName, L"PriorityQuantumMatrix");
        ZwSetValueKey(ExpExpirationDataKey,
                      &KeyValueName,
                      0,
                      REG_BINARY,
                      &ExpNtExpirationData[0],
                      sizeof(ExpNtExpirationData));
        ZwFlushKey(ExpExpirationDataKey);
    }

    ZwNotifyChangeKey(ExpExpirationDataKey,
                      NULL,
                      (PIO_APC_ROUTINE)&ExpWatchExpirationDataWorkItem,
                      (PVOID)DelayedWorkQueue,
                      &ExpExpirationDataIoSb,
                      REG_LEGAL_CHANGE_FILTER,
                      FALSE,
                      &ExpExpirationDataChangeBuffer,
                      sizeof(ExpExpirationDataChangeBuffer),
                      TRUE);
}

NTSTATUS
NtLockProductActivationKeys (
    IN OUT ULONG *pPrivateVer OPTIONAL,
    OUT ULONG *pIsSafeMode OPTIONAL
    )
{
    KPROCESSOR_MODE PreviousMode;
    UNICODE_STRING KeyName;
    OBJECT_ATTRIBUTES ObjectAttributes;
    HANDLE WpaKey;
    HANDLE SubKey;
    UCHAR EnumBuffer[512];
    PKEY_BASIC_INFORMATION KeyInfo;
    ULONG ResultLength;
    ULONG Index;
    NTSTATUS Status;

    PAGED_CODE();

    PreviousMode = KeGetPreviousMode();

    try {
        if (ARGUMENT_PRESENT(pPrivateVer)) {
            if (PreviousMode != KernelMode) {
                ProbeForWriteUlong(pPrivateVer);
            }
            *pPrivateVer = EXP_PRIVATE_VERSION;
        }

        if (ARGUMENT_PRESENT(pIsSafeMode)) {
            if (PreviousMode != KernelMode) {
                ProbeForWriteUlong(pIsSafeMode);
            }
            *pIsSafeMode = InitSafeBootMode;
        }
    } except (ExSystemExceptionFilter()) {
        return GetExceptionCode();
    }

    RtlInitUnicodeString(&KeyName, L"\\Registry\\Machine\\System\\WPA");
    InitializeObjectAttributes(&ObjectAttributes,
                               &KeyName,
                               OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE,
                               NULL,
                               NULL);

    Status = ZwOpenKey(&WpaKey, KEY_ENUMERATE_SUB_KEYS, &ObjectAttributes);
    if (!NT_SUCCESS(Status)) {
        return Status;
    }

    KeyInfo = (PKEY_BASIC_INFORMATION)EnumBuffer;
    for (Index = 0; ; Index += 1) {
        Status = ZwEnumerateKey(WpaKey,
                                Index,
                                KeyBasicInformation,
                                KeyInfo,
                                sizeof(EnumBuffer) - sizeof(WCHAR),
                                &ResultLength);
        if (Status == STATUS_NO_MORE_ENTRIES) {
            Status = STATUS_SUCCESS;
            break;
        }
        if (!NT_SUCCESS(Status)) {
            break;
        }

        KeyName.Length = (USHORT)KeyInfo->NameLength;
        KeyName.MaximumLength = (USHORT)KeyInfo->NameLength;
        KeyName.Buffer = KeyInfo->Name;

        InitializeObjectAttributes(&ObjectAttributes,
                                   &KeyName,
                                   OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE,
                                   WpaKey,
                                   NULL);
        if (NT_SUCCESS(ZwOpenKey(&SubKey, KEY_READ, &ObjectAttributes))) {
            ZwLockRegistryKey(SubKey);
            ZwClose(SubKey);
        }
    }

    ZwClose(WpaKey);
    return Status;
}
