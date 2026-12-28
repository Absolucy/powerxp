/*++

Module Name:

    exinit.c

Abstract:

    Executive initialization, lookaside setup, suite verification, and
    miscellaneous executive system services for Windows NT 5.1 (PowerPC).

Environment:

    Kernel mode only.

--*/

#include "exp.h"
#include "inbv.h"

extern WCHAR CmSuiteBuffer[];
extern ULONG CmSuiteBufferType;
extern POBJECT_TYPE CmpKeyObjectType;
extern LIST_ENTRY ExSystemLookasideListHead;

ULONG ExpTickCountMultiplier;
ULONG KdDumpEnableOffset;
ULONG ExpHydraEnabled;
ULONG ExpMultiUserTS = 1;
BOOLEAN ExpInTextModeSetup;

ERESOURCE ExpKeyManipLock;
PVOID ExpControlKey[2];
HANDLE ExpProductTypeKey;
PKEY_VALUE_PARTIAL_INFORMATION ExpProductTypeValueInfo;
static PKEY_VALUE_PARTIAL_INFORMATION ExpProductSuiteValueInfo;
static ULONG ExpSuiteMask;

ULONG ExpProductTypeChangeBuffer;
ULONG ExpSystemPrefixChangeBuffer;
IO_STATUS_BLOCK ExpProductTypeIoSb;
IO_STATUS_BLOCK ExpSystemPrefixIoSb;
WORK_QUEUE_ITEM ExpWatchProductTypeWorkItem;
WORK_QUEUE_ITEM ExpWatchSystemPrefixWorkItem;

PEXP_LICENSE_INFO ExpLicenseInfo;
ULONG ExpLicenseInfoCount;

#ifdef ALLOC_PRAGMA
#pragma alloc_text(INIT, ExInitPoolLookasidePointers)
#pragma alloc_text(INIT, ExInitSystem)
#pragma alloc_text(INIT, ExpInitSystemPhase0)
#pragma alloc_text(INIT, ExpInitSystemPhase1)
#pragma alloc_text(INIT, ExInitSystemPhase2)
#pragma alloc_text(INIT, ExComputeTickCountMultiplier)
#pragma alloc_text(INIT, ExpWatchProductTypeInitialization)
#pragma alloc_text(PAGE, ExpWatchProductTypeWork)
#pragma alloc_text(PAGE, ExpWatchSystemPrefixWork)
#pragma alloc_text(PAGE, ExVerifySuite)
#pragma alloc_text(PAGE, NtShutdownSystem)
#pragma alloc_text(PAGE, NtDisplayString)
#endif

static ULONG
ExpParseSuiteMultiSz (
    IN PWCHAR Buffer,
    IN ULONG MaxWchars
    )
{
    ULONG Mask = 0;
    ULONG Offset = 0;

    while (Offset < MaxWchars && Buffer[Offset] != UNICODE_NULL) {
        PWCHAR Entry = &Buffer[Offset];
        ULONG Len = 0;

        while ((Offset + Len) < MaxWchars && Entry[Len] != UNICODE_NULL) {
            Len += 1;
        }

        if ((Offset + Len) >= MaxWchars) {
            break;
        }

        if (wcscmp(Entry, L"Small Business") == 0) {
            Mask |= (1 << SmallBusiness);
        } else if (wcscmp(Entry, L"Small Business(Restricted)") == 0) {
            Mask |= (1 << SmallBusinessRestricted);
        } else if (wcscmp(Entry, L"Enterprise") == 0) {
            Mask |= (1 << Enterprise);
        } else if (wcscmp(Entry, L"CommunicationServer") == 0) {
            Mask |= (1 << CommunicationServer);
        } else if (wcscmp(Entry, L"BackOffice") == 0) {
            Mask |= (1 << BackOffice);
        } else if (wcscmp(Entry, L"Terminal Server") == 0) {
            Mask |= (1 << TerminalServer);
        } else if (wcscmp(Entry, L"EmbeddedNT") == 0) {
            Mask |= (1 << EmbeddedNT);
        } else if (wcscmp(Entry, L"DataCenter") == 0) {
            Mask |= (1 << DataCenter);
        } else if (wcscmp(Entry, L"Personal") == 0) {
            Mask |= (1 << Personal);
        } else if (wcscmp(Entry, L"Blade") == 0) {
            Mask |= (1 << Blade);
        }

        Offset += Len + 1;
    }

    return Mask;
}

static VOID
ExpUpdateSharedSuiteMask (
    VOID
    )
{
    if (ExpHydraEnabled != 0) {
        ExpSuiteMask |= (1 << TerminalServer);
        SharedUserData->SuiteMask = ExpSuiteMask |
            (ExpMultiUserTS != 0 ? 0 : (1 << SingleUserTS));
    } else {
        SharedUserData->SuiteMask = ExpSuiteMask;
    }
}

VOID
ExInitPoolLookasidePointers (
    VOID
    )
{
    PKPRCB Prcb;
    ULONG Index;
    PGENERAL_LOOKASIDE Lookaside;

    Prcb = KeGetCurrentPrcb();
    for (Index = 0; Index < POOL_SMALL_LISTS; Index += 1) {
        Lookaside = &ExpSmallNPagedPoolLookasideLists[Index];
        InitializeSListHead(&Lookaside->ListHead);
        Prcb->PPNPagedLookasideList[Index].L = Lookaside;
        Prcb->PPNPagedLookasideList[Index].P = Lookaside;

        Lookaside = &ExpSmallPagedPoolLookasideLists[Index];
        InitializeSListHead(&Lookaside->ListHead);
        Prcb->PPPagedLookasideList[Index].L = Lookaside;
        Prcb->PPPagedLookasideList[Index].P = Lookaside;
    }
}

VOID
ExInitializeSystemLookasideList (
    IN PGENERAL_LOOKASIDE Lookaside,
    IN POOL_TYPE Type,
    IN ULONG Size,
    IN ULONG Tag,
    IN USHORT Depth,
    IN PLIST_ENTRY ListHead
    )
{
    InitializeSListHead(&Lookaside->ListHead);
    Lookaside->Depth = 2;
    Lookaside->MaximumDepth = Depth;
    Lookaside->TotalAllocates = 0;
    Lookaside->AllocateMisses = 0;
    Lookaside->TotalFrees = 0;
    Lookaside->FreeMisses = 0;
    Lookaside->LastTotalAllocates = 0;
    Lookaside->LastAllocateMisses = 0;
    Lookaside->Type = Type;
    Lookaside->Tag = Tag;
    Lookaside->Size = Size;
    Lookaside->Allocate = ExAllocatePoolWithTag;
    Lookaside->Free = ExFreePool;
    InsertTailList(ListHead, &Lookaside->ListEntry);
}

BOOLEAN
ExInitSystem (
    VOID
    )
{
    switch (InitializationPhase) {
    case 0:
        return ExpInitSystemPhase0();

    case 1:
        return ExpInitSystemPhase1();

    default:
        KeBugCheckEx(UNEXPECTED_INITIALIZATION_CALL, 3, InitializationPhase, 0, 0);
    }
}

BOOLEAN
ExpInitSystemPhase0 (
    VOID
    )
{
    BOOLEAN Initialized = TRUE;
    ULONG Index;
    ULONG Size;

    if (ExpResourceInitialization() == FALSE) {
        Initialized = FALSE;
    }

    ExInitializeFastMutex(&ExpEnvironmentLock);
    ExInitializeResourceLite(&ExpKeyManipLock);

    InitializeListHead(&ExPoolLookasideListHead);
    for (Index = 0; Index < POOL_SMALL_LISTS; Index += 1) {
        Size = (Index + 1) * 32;
        ExInitializeSystemLookasideList(&ExpSmallNPagedPoolLookasideLists[Index],
                                        NonPagedPool,
                                        Size,
                                        'looP',
                                        256,
                                        &ExPoolLookasideListHead);

        ExInitializeSystemLookasideList(&ExpSmallPagedPoolLookasideLists[Index],
                                        PagedPool,
                                        Size,
                                        'looP',
                                        256,
                                        &ExPoolLookasideListHead);
    }

    InitializeListHead(&ExNPagedLookasideListHead);
    KeInitializeSpinLock(&ExNPagedLookasideLock);
    InitializeListHead(&ExPagedLookasideListHead);
    KeInitializeSpinLock(&ExPagedLookasideLock);
    InitializeListHead(&ExSystemLookasideListHead);

    if (CmSuiteBufferType == REG_MULTI_SZ && CmSuiteBuffer[0] != UNICODE_NULL) {
        ExpSuiteMask |= ExpParseSuiteMultiSz(CmSuiteBuffer, 128);
    }

    return Initialized;
}

BOOLEAN
ExpInitSystemPhase1 (
    VOID
    )
{
    BOOLEAN Initialized = TRUE;
    ULONG Number;
    ULONG Index;
    ULONG Size;
    PKPRCB Prcb;
    PGENERAL_LOOKASIDE Lookaside;

    RtlInitializeAtomPackage('motA');

    if (!NT_SUCCESS(ExpWorkerInitialization())) {
        Initialized = FALSE;
    }

    if (ExpEventInitialization() == FALSE) {
        Initialized = FALSE;
    }

    if (ExpEventPairInitialization() == FALSE) {
        Initialized = FALSE;
    }

    if (ExpMutantInitialization() == FALSE) {
        Initialized = FALSE;
    }

    if (ExpInitializeCallbacks() == FALSE) {
        Initialized = FALSE;
    }

    if (ExpSemaphoreInitialization() == FALSE) {
        Initialized = FALSE;
    }

    if (ExpTimerInitialization() == FALSE) {
        Initialized = FALSE;
    }

    if (ExpProfileInitialization() == FALSE) {
        Initialized = FALSE;
    }

    if (ExpUuidInitialization() == FALSE) {
        Initialized = FALSE;
    }

    if (!NT_SUCCESS(ExpKeyedEventInitialization())) {
        Initialized = FALSE;
    }

    if (ExpWin32Initialization() == FALSE) {
        Initialized = FALSE;
    }

    for (Number = 0; Number < (ULONG)KeNumberProcessors; Number += 1) {
        Prcb = KiProcessorBlock[Number];
        Lookaside = ExAllocatePoolWithTag(NonPagedPool,
                                          POOL_SMALL_LISTS * 2 * sizeof(GENERAL_LOOKASIDE),
                                          'LooP');
        if (Lookaside == NULL) {
            continue;
        }

        for (Index = 0; Index < POOL_SMALL_LISTS; Index += 1) {
            Size = (Index + 1) * 32;

            ExInitializeSystemLookasideList(Lookaside,
                                            NonPagedPool,
                                            Size,
                                            'LooP',
                                            256,
                                            &ExPoolLookasideListHead);
            Prcb->PPNPagedLookasideList[Index].P = Lookaside;
            Lookaside += 1;

            ExInitializeSystemLookasideList(Lookaside,
                                            PagedPool,
                                            Size,
                                            'LooP',
                                            256,
                                            &ExPoolLookasideListHead);
            Prcb->PPPagedLookasideList[Index].P = Lookaside;
            Lookaside += 1;
        }
    }

    return Initialized;
}

VOID
ExInitSystemPhase2 (
    VOID
    )
{
    ExpWatchProductTypeInitialization();
    SharedUserData->ComPlusPackage = COMPLUS_PACKAGE_INVALID;
}

static VOID
ExpWatchProductTypeWork (
    IN PVOID Context
    )
{
    UNICODE_STRING ValueName;
    NTSTATUS Status;

    UNREFERENCED_PARAMETER(Context);

    PAGED_CODE();

    KeEnterCriticalRegion();
    ExAcquireResourceSharedLite(&ExpKeyManipLock, TRUE);

    if (ExpProductTypeKey != NULL) {
        if (!ExpSetupModeDetected && ExpProductTypeValueInfo != NULL) {
            RtlInitUnicodeString(&ValueName, L"ProductType");
            NtSetValueKey(ExpProductTypeKey,
                          &ValueName,
                          0,
                          ExpProductTypeValueInfo->Type,
                          ExpProductTypeValueInfo->Data,
                          ExpProductTypeValueInfo->DataLength);

            if (ExpProductSuiteValueInfo != NULL) {
                RtlInitUnicodeString(&ValueName, L"ProductSuite");
                NtSetValueKey(ExpProductTypeKey,
                              &ValueName,
                              0,
                              ExpProductSuiteValueInfo->Type,
                              ExpProductSuiteValueInfo->Data,
                              ExpProductSuiteValueInfo->DataLength);
            }

            NtFlushKey(ExpProductTypeKey);
        }

        Status = NtNotifyChangeKey(ExpProductTypeKey,
                                   NULL,
                                   (PIO_APC_ROUTINE)&ExpWatchProductTypeWorkItem,
                                   (PVOID)DelayedWorkQueue,
                                   &ExpProductTypeIoSb,
                                   REG_LEGAL_CHANGE_FILTER,
                                   FALSE,
                                   &ExpProductTypeChangeBuffer,
                                   sizeof(ExpProductTypeChangeBuffer),
                                   TRUE);
        if (!NT_SUCCESS(Status)) {
            KdPrint(("EX: ExpWatchProductTypeWork re-arm failed: %08lx\n", Status));
        }
    }

    ExReleaseResourceLite(&ExpKeyManipLock);
    KeLeaveCriticalRegion();
}

static VOID
ExpWatchSystemPrefixWork (
    IN PVOID Context
    )
{
    UNICODE_STRING ValueName;
    NTSTATUS Status;

    UNREFERENCED_PARAMETER(Context);

    PAGED_CODE();

    KeEnterCriticalRegion();
    ExAcquireResourceSharedLite(&ExpKeyManipLock, TRUE);

    if (ExpSetupKey != NULL) {
        if (!ExpSetupModeDetected && ExpSystemPrefixValid) {
            RtlInitUnicodeString(&ValueName, L"SystemPrefix");
            NtSetValueKey(ExpSetupKey,
                          &ValueName,
                          0,
                          REG_BINARY,
                          &ExpSetupSystemPrefix,
                          sizeof(ExpSetupSystemPrefix));
            NtFlushKey(ExpSetupKey);
        }

        Status = NtNotifyChangeKey(ExpSetupKey,
                                   NULL,
                                   (PIO_APC_ROUTINE)&ExpWatchSystemPrefixWorkItem,
                                   (PVOID)DelayedWorkQueue,
                                   &ExpSystemPrefixIoSb,
                                   REG_LEGAL_CHANGE_FILTER,
                                   FALSE,
                                   &ExpSystemPrefixChangeBuffer,
                                   sizeof(ExpSystemPrefixChangeBuffer),
                                   TRUE);
        if (!NT_SUCCESS(Status)) {
            KdPrint(("EX: ExpWatchSystemPrefixWork re-arm failed: %08lx\n", Status));
        }
    }

    ExReleaseResourceLite(&ExpKeyManipLock);
    KeLeaveCriticalRegion();
}

static BOOLEAN
ExpWatchProductTypeInitialization (
    VOID
    )
{
    UNICODE_STRING KeyName;
    UNICODE_STRING ValueName;
    OBJECT_ATTRIBUTES ObjectAttributes;
    UCHAR Buffer[512];
    PKEY_VALUE_PARTIAL_INFORMATION ValueInfo;
    ULONG ResultLength;
    ULONG SetupType;
    NTSTATUS Status;

    PAGED_CODE();

    ValueInfo = (PKEY_VALUE_PARTIAL_INFORMATION)Buffer;

    ExInitializeWorkItem(&ExpWatchProductTypeWorkItem, ExpWatchProductTypeWork, NULL);
    ExInitializeWorkItem(&ExpWatchSystemPrefixWorkItem, ExpWatchSystemPrefixWork, NULL);

    //
    // Read SetupType and SystemPrefix from HKLM\System\Setup.
    //

    RtlInitUnicodeString(&KeyName, L"\\Registry\\Machine\\System\\Setup");
    InitializeObjectAttributes(&ObjectAttributes,
                               &KeyName,
                               OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE,
                               NULL,
                               NULL);

    Status = NtOpenKey(&ExpSetupKey,
                       KEY_READ | KEY_WRITE | KEY_NOTIFY,
                       &ObjectAttributes);
    if (NT_SUCCESS(Status)) {
        RtlInitUnicodeString(&ValueName, L"SetupType");
        Status = NtQueryValueKey(ExpSetupKey,
                                 &ValueName,
                                 KeyValuePartialInformation,
                                 ValueInfo,
                                 sizeof(Buffer),
                                 &ResultLength);
        if (NT_SUCCESS(Status) &&
            ValueInfo->Type == REG_DWORD &&
            ValueInfo->DataLength >= sizeof(ULONG)) {
            RtlCopyMemory(&SetupType, ValueInfo->Data, sizeof(ULONG));
            if (SetupType >= 1 && SetupType <= 4) {
                ExpSetupModeDetected = TRUE;
                SharedUserData->ProductTypeIsValid = FALSE;
            } else {
                ExpSetupModeDetected = FALSE;
                SharedUserData->ProductTypeIsValid = TRUE;
            }
        } else {
            ExpSetupModeDetected = FALSE;
            SharedUserData->ProductTypeIsValid = TRUE;
        }

        RtlInitUnicodeString(&ValueName, L"SystemPrefix");
        Status = NtQueryValueKey(ExpSetupKey,
                                 &ValueName,
                                 KeyValuePartialInformation,
                                 ValueInfo,
                                 sizeof(Buffer),
                                 &ResultLength);
        if (NT_SUCCESS(Status) &&
            ValueInfo->Type == REG_BINARY &&
            ValueInfo->DataLength >= sizeof(LARGE_INTEGER)) {
            RtlCopyMemory(&ExpSetupSystemPrefix, ValueInfo->Data, sizeof(LARGE_INTEGER));
            ExpSystemPrefixValid = TRUE;
        }

        if (!ExpSetupModeDetected) {
            Status = ObReferenceObjectByHandle(ExpSetupKey,
                                               KEY_READ,
                                               CmpKeyObjectType,
                                               KernelMode,
                                               &ExpControlKey[0],
                                               NULL);
            if (!NT_SUCCESS(Status)) {
                ExpControlKey[0] = NULL;
            }
        }

        NtNotifyChangeKey(ExpSetupKey,
                          NULL,
                          (PIO_APC_ROUTINE)&ExpWatchSystemPrefixWorkItem,
                          (PVOID)DelayedWorkQueue,
                          &ExpSystemPrefixIoSb,
                          REG_LEGAL_CHANGE_FILTER,
                          FALSE,
                          &ExpSystemPrefixChangeBuffer,
                          sizeof(ExpSystemPrefixChangeBuffer),
                          TRUE);
    } else {
        ExpSetupKey = NULL;
        SharedUserData->ProductTypeIsValid = TRUE;
        KdPrint(("EX: Failed to open System\\Setup: %08lx\n", Status));
    }

    //
    // Read ProductType and ProductSuite from ProductOptions.
    //

    RtlInitUnicodeString(&KeyName,
                         L"\\Registry\\Machine\\System\\CurrentControlSet\\Control\\ProductOptions");
    InitializeObjectAttributes(&ObjectAttributes,
                               &KeyName,
                               OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE,
                               NULL,
                               NULL);

    Status = NtOpenKey(&ExpProductTypeKey,
                       KEY_READ | KEY_WRITE | KEY_NOTIFY,
                       &ObjectAttributes);
    if (!NT_SUCCESS(Status)) {
        ExpProductTypeKey = NULL;
        ExpUpdateSharedSuiteMask();
        KdPrint(("EX: Failed to open ProductOptions: %08lx\n", Status));
        return FALSE;
    }

    Status = ObReferenceObjectByHandle(ExpProductTypeKey,
                                       KEY_READ,
                                       CmpKeyObjectType,
                                       KernelMode,
                                       &ExpControlKey[1],
                                       NULL);
    if (!NT_SUCCESS(Status)) {
        ExpControlKey[1] = NULL;
    }

    RtlInitUnicodeString(&ValueName, L"ProductType");
    Status = NtQueryValueKey(ExpProductTypeKey,
                             &ValueName,
                             KeyValuePartialInformation,
                             ValueInfo,
                             sizeof(Buffer),
                             &ResultLength);
    if (NT_SUCCESS(Status) &&
        ValueInfo->Type == REG_SZ &&
        ValueInfo->DataLength >= sizeof(WCHAR)) {
        UNICODE_STRING TypeUnicode;
        UNICODE_STRING MatchString;

        ExpProductTypeValueInfo = ExAllocatePoolWithTag(PagedPool, ResultLength, 'iPxE');
        if (ExpProductTypeValueInfo != NULL) {
            RtlCopyMemory(ExpProductTypeValueInfo, ValueInfo, ResultLength);
        }

        RtlInitUnicodeString(&TypeUnicode, (PWSTR)ValueInfo->Data);
        RtlInitUnicodeString(&MatchString, L"WinNT");
        if (RtlEqualUnicodeString(&TypeUnicode, &MatchString, TRUE)) {
            SharedUserData->NtProductType = NtProductWinNt;
        } else {
            RtlInitUnicodeString(&MatchString, L"LanmanNT");
            if (RtlEqualUnicodeString(&TypeUnicode, &MatchString, TRUE)) {
                SharedUserData->NtProductType = NtProductLanManNt;
            } else {
                RtlInitUnicodeString(&MatchString, L"ServerNT");
                if (RtlEqualUnicodeString(&TypeUnicode, &MatchString, TRUE)) {
                    SharedUserData->NtProductType = NtProductServer;
                }
            }
        }
    }

    RtlInitUnicodeString(&ValueName, L"ProductSuite");
    Status = NtQueryValueKey(ExpProductTypeKey,
                             &ValueName,
                             KeyValuePartialInformation,
                             ValueInfo,
                             sizeof(Buffer),
                             &ResultLength);
    if (NT_SUCCESS(Status) &&
        ValueInfo->Type == REG_MULTI_SZ &&
        ValueInfo->DataLength >= sizeof(WCHAR)) {
        ExpProductSuiteValueInfo = ExAllocatePoolWithTag(PagedPool, ResultLength, 'iPxE');
        if (ExpProductSuiteValueInfo != NULL) {
            RtlCopyMemory(ExpProductSuiteValueInfo, ValueInfo, ResultLength);
        }

        ExpSuiteMask |= ExpParseSuiteMultiSz((PWCHAR)ValueInfo->Data,
                                             ValueInfo->DataLength / sizeof(WCHAR));
    }

    ExpUpdateSharedSuiteMask();

    NtNotifyChangeKey(ExpProductTypeKey,
                      NULL,
                      (PIO_APC_ROUTINE)&ExpWatchProductTypeWorkItem,
                      (PVOID)DelayedWorkQueue,
                      &ExpProductTypeIoSb,
                      REG_LEGAL_CHANGE_FILTER,
                      FALSE,
                      &ExpProductTypeChangeBuffer,
                      sizeof(ExpProductTypeChangeBuffer),
                      TRUE);

    return TRUE;
}

ULONG
ExComputeTickCountMultiplier (
    IN ULONG TimeIncrement
    )
{
    ULONG FractionPart;
    ULONG IntegerPart;
    ULONG Index;
    ULONG Remainder;

    //
    // Compute the integer and 24-bit fractional parts of milliseconds per
    // clock tick (TimeIncrement is in 100ns units; 10,000 units = 1 ms).
    //

    IntegerPart = TimeIncrement / (10 * 1000);
    Remainder = TimeIncrement - (IntegerPart * (10 * 1000));
    FractionPart = 0;

    for (Index = 0; Index < 24; Index += 1) {
        FractionPart <<= 1;
        Remainder <<= 1;
        if (Remainder >= (10 * 1000)) {
            Remainder -= (10 * 1000);
            FractionPart |= 1;
        }
    }

    if ((Remainder << 1) >= (10 * 1000)) {
        FractionPart += 1;
    }

    return (IntegerPart << 24) | FractionPart;
}

BOOLEAN
ExVerifySuite (
    IN SUITE_TYPE SuiteType
    )
{
    PAGED_CODE();

    if (SuiteType >= MaxSuiteType) {
        return FALSE;
    }

    if (SuiteType == TerminalServer && ExpHydraEnabled == 0) {
        return FALSE;
    }

    return (BOOLEAN)((ExpSuiteMask & (1 << SuiteType)) != 0);
}

NTSTATUS
NtShutdownSystem (
    IN SHUTDOWN_ACTION Action
    )
{
    POWER_ACTION SystemAction;

    PAGED_CODE();

    switch (Action) {
    case ShutdownNoReboot:
        SystemAction = PowerActionShutdown;
        break;

    case ShutdownReboot:
        SystemAction = PowerActionShutdownReset;
        break;

    case ShutdownPowerOff:
        SystemAction = PowerActionShutdownOff;
        break;

    default:
        return STATUS_INVALID_PARAMETER;
    }

    return NtSetSystemPowerState(SystemAction,
                                 PowerSystemSleeping3,
                                 POWER_ACTION_OVERRIDE_APPS |
                                 POWER_ACTION_DISABLE_WAKES |
                                 POWER_ACTION_CRITICAL);
}

NTSTATUS
NtDisplayString (
    IN PUNICODE_STRING String
    )
{
    KPROCESSOR_MODE PreviousMode;
    UNICODE_STRING CapturedString;
    PWSTR LocalBuffer = NULL;
    OEM_STRING OemString;
    ULONG OemLength;
    NTSTATUS Status;

    PAGED_CODE();

    PreviousMode = KeGetPreviousMode();
    if (!SeSinglePrivilegeCheck(SeTcbPrivilege, PreviousMode)) {
        return STATUS_PRIVILEGE_NOT_HELD;
    }

    OemString.Buffer = NULL;

    try {
        if (PreviousMode != KernelMode) {
            CapturedString = ProbeAndReadUnicodeString(String);
            ProbeForRead(CapturedString.Buffer, CapturedString.Length, sizeof(UCHAR));
        } else {
            CapturedString = *String;
        }

        if (CapturedString.Length > 0) {
            LocalBuffer = ExAllocatePoolWithTag(NonPagedPool,
                                                CapturedString.Length,
                                                'grtS');
            if (LocalBuffer == NULL) {
                Status = STATUS_NO_MEMORY;
                leave;
            }

            RtlCopyMemory(LocalBuffer, CapturedString.Buffer, CapturedString.Length);
            CapturedString.Buffer = LocalBuffer;
            CapturedString.MaximumLength = CapturedString.Length;
        } else {
            CapturedString.Buffer = NULL;
            CapturedString.MaximumLength = 0;
        }

        OemLength = RtlUnicodeStringToOemSize(&CapturedString);
        if (OemLength > 0xFFFF) {
            Status = STATUS_BUFFER_OVERFLOW;
            leave;
        }

        OemString.Buffer = ExAllocatePoolWithTag(NonPagedPool, OemLength, 'grtS');
        if (OemString.Buffer == NULL) {
            Status = STATUS_NO_MEMORY;
            leave;
        }

        OemString.Length = 0;
        OemString.MaximumLength = (USHORT)OemLength;
        Status = RtlUnicodeStringToOemString(&OemString, &CapturedString, FALSE);
        if (NT_SUCCESS(Status)) {
            InbvDisplayString((PUCHAR)OemString.Buffer);
        }
    } except (EXCEPTION_EXECUTE_HANDLER) {
        Status = GetExceptionCode();
    }

    if (OemString.Buffer != NULL) {
        ExFreePoolWithTag(OemString.Buffer, 'grtS');
    }
    if (LocalBuffer != NULL) {
        ExFreePoolWithTag(LocalBuffer, 'grtS');
    }

    return Status;
}

int
ExSystemExceptionFilter (
    VOID
    )
{
    return (KeGetPreviousMode() != KernelMode) ?
        EXCEPTION_EXECUTE_HANDLER :
        EXCEPTION_CONTINUE_SEARCH;
}

KPROCESSOR_MODE
ExGetPreviousMode (
    VOID
    )
{
    return KeGetPreviousMode();
}
