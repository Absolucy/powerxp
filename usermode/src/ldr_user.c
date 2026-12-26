#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <ntldr.h>
#include <string.h>

PVOID NtDllBase = NULL;

static PEB_LDR_DATA LdrpPebLdrData;
static LDR_DATA_TABLE_ENTRY LdrpExeEntry;
static LDR_DATA_TABLE_ENTRY LdrpNtDllEntry;
static RTL_CRITICAL_SECTION LdrpLoaderLock;
static RTL_CRITICAL_SECTION FastPebLock;
static RTL_BITMAP TlsBitMap;
static RTL_BITMAP TlsExpansionBitMap;
static BOOLEAN LdrpProcessInitialized = FALSE;
static BOOLEAN LdrpShutdownInProgress = FALSE;
static HANDLE LdrpShutdownThreadId = NULL;

static WCHAR LdrpNtDllFullPathBuf[] = L"\\SystemRoot\\System32\\ntdll.dll";
static WCHAR LdrpNtDllBaseNameBuf[] = L"ntdll.dll";

static PVOID
NtdllpAllocateStringRoutine(
	SIZE_T NumberOfBytes
	)
{
	return RtlAllocateHeap(RtlProcessHeap(), 0, NumberOfBytes);
}

static VOID
NtdllpFreeStringRoutine(
	PVOID Buffer
	)
{
	RtlFreeHeap(RtlProcessHeap(), 0, Buffer);
}

const PRTL_ALLOCATE_STRING_ROUTINE RtlAllocateStringRoutine = NtdllpAllocateStringRoutine;
const PRTL_FREE_STRING_ROUTINE RtlFreeStringRoutine = NtdllpFreeStringRoutine;

static CHAR
AsciiToLower(CHAR c)
{
	return (c >= 'A' && c <= 'Z') ? (CHAR)(c + ('a' - 'A')) : c;
}

static BOOLEAN
AsciiNameIsNtDll(PCSTR Name)
{
	static const CHAR target[] = "ntdll.dll";
	ULONG i;

	if (Name == NULL) {
		return FALSE;
	}
	for (i = 0; target[i] != '\0'; i++) {
		if (AsciiToLower(Name[i]) != target[i]) {
			if (i == 5 && Name[i] == '\0') {
				return TRUE;
			}
			return FALSE;
		}
	}
	return Name[i] == '\0';
}

static BOOLEAN
UnicodeEndsWithNameCI(PCUNICODE_STRING FullOrBase, PCUNICODE_STRING Target)
{
	USHORT i;
	USHORT fullChars;
	USHORT targetChars;
	PWSTR pFull;
	PWSTR pTarget;

	if (FullOrBase == NULL || Target == NULL || FullOrBase->Buffer == NULL || Target->Buffer == NULL) {
		return FALSE;
	}
	fullChars = FullOrBase->Length / sizeof(WCHAR);
	targetChars = Target->Length / sizeof(WCHAR);
	if (targetChars == 0 || fullChars < targetChars) {
		return FALSE;
	}
	if (fullChars > targetChars && FullOrBase->Buffer[fullChars - targetChars - 1] != L'\\') {
		return FALSE;
	}
	pFull = FullOrBase->Buffer + (fullChars - targetChars);
	pTarget = Target->Buffer;
	for (i = 0; i < targetChars; i++) {
		WCHAR a = pFull[i];
		WCHAR b = pTarget[i];
		if (a >= L'A' && a <= L'Z') {
			a = (WCHAR)(a + (L'a' - L'A'));
		}
		if (b >= L'A' && b <= L'Z') {
			b = (WCHAR)(b + (L'a' - L'A'));
		}
		if (a != b) {
			return FALSE;
		}
	}
	return TRUE;
}

static VOID
ExtractBaseName(PCUNICODE_STRING FullName, PUNICODE_STRING BaseName)
{
	USHORT count;
	USHORT i;
	PWSTR start;

	if (FullName == NULL || FullName->Buffer == NULL || FullName->Length == 0) {
		BaseName->Buffer = NULL;
		BaseName->Length = 0;
		BaseName->MaximumLength = 0;
		return;
	}
	count = FullName->Length / sizeof(WCHAR);
	start = FullName->Buffer;
	for (i = count; i > 0; i--) {
		if (FullName->Buffer[i - 1] == L'\\' || FullName->Buffer[i - 1] == L'/') {
			start = &FullName->Buffer[i];
			break;
		}
	}
	BaseName->Buffer = start;
	BaseName->Length = (USHORT)((FullName->Buffer + count - start) * sizeof(WCHAR));
	BaseName->MaximumLength = BaseName->Length;
}

static NTSTATUS
LdrpLookupExport(
	IN PVOID DllBase,
	IN PCSTR ProcName OPTIONAL,
	IN ULONG Ordinal OPTIONAL,
	IN USHORT Hint,
	OUT PVOID *ProcAddr
	)
{
	PIMAGE_EXPORT_DIRECTORY expDir;
	ULONG expSize = 0;
	PULONG funcs;
	PULONG names;
	PUSHORT ordinals;
	ULONG funcIndex = (ULONG)-1;
	ULONG funcRva;
	PUCHAR base = (PUCHAR)DllBase;

	expDir = (PIMAGE_EXPORT_DIRECTORY)RtlImageDirectoryEntryToData(
		DllBase,
		TRUE,
		IMAGE_DIRECTORY_ENTRY_EXPORT,
		&expSize
	);
	if (expDir == NULL || expSize == 0) {
		return STATUS_PROCEDURE_NOT_FOUND;
	}

	funcs = (PULONG)(base + expDir->AddressOfFunctions);
	names = (PULONG)(base + expDir->AddressOfNames);
	ordinals = (PUSHORT)(base + expDir->AddressOfNameOrdinals);

	if (ProcName != NULL) {
		if (Hint < expDir->NumberOfNames) {
			PCSTR hintName = (PCSTR)(base + names[Hint]);
			if (strcmp(ProcName, hintName) == 0) {
				funcIndex = ordinals[Hint];
			}
		}
		if (funcIndex == (ULONG)-1 && expDir->NumberOfNames > 0) {
			LONG low = 0;
			LONG high = (LONG)expDir->NumberOfNames - 1;
			while (low <= high) {
				LONG mid = (low + high) >> 1;
				PCSTR cur = (PCSTR)(base + names[mid]);
				int cmp = strcmp(ProcName, cur);
				if (cmp == 0) {
					funcIndex = ordinals[mid];
					break;
				}
				if (cmp < 0) {
					high = mid - 1;
				} else {
					low = mid + 1;
				}
			}
		}
		if (funcIndex == (ULONG)-1) {
			return STATUS_ENTRYPOINT_NOT_FOUND;
		}
	} else {
		if (Ordinal < expDir->Base) {
			return STATUS_ORDINAL_NOT_FOUND;
		}
		funcIndex = Ordinal - expDir->Base;
	}

	if (funcIndex >= expDir->NumberOfFunctions) {
		return STATUS_ENTRYPOINT_NOT_FOUND;
	}

	funcRva = funcs[funcIndex];
	if (funcRva == 0) {
		return STATUS_ENTRYPOINT_NOT_FOUND;
	}

	/* Handle PE forwarded exports ("DLL.Func" or "DLL.#ord"). */
	if (funcRva >= (ULONG)((PUCHAR)expDir - base) &&
	    funcRva < (ULONG)((PUCHAR)expDir - base) + expSize) {
		PCSTR fwd = (PCSTR)(base + funcRva);
		PCSTR dot = strchr(fwd, '.');
		CHAR dllAnsi[128];
		WCHAR dllWide[128];
		UNICODE_STRING dllUni;
		PVOID fwdDll = NULL;
		NTSTATUS st;
		SIZE_T dllLen;
		SIZE_T i;

		if (dot == NULL) {
			return STATUS_ENTRYPOINT_NOT_FOUND;
		}
		dllLen = (SIZE_T)(dot - fwd);
		if (dllLen + 5 >= sizeof(dllAnsi)) {
			return STATUS_ENTRYPOINT_NOT_FOUND;
		}
		RtlCopyMemory(dllAnsi, fwd, dllLen);
		RtlCopyMemory(dllAnsi + dllLen, ".dll", 5);
		for (i = 0; dllAnsi[i] != '\0'; i++) {
			dllWide[i] = (WCHAR)(UCHAR)dllAnsi[i];
		}
		dllWide[i] = L'\0';
		RtlInitUnicodeString(&dllUni, dllWide);

		st = LdrGetDllHandle(NULL, NULL, &dllUni, &fwdDll);
		if (!NT_SUCCESS(st)) {
			st = LdrLoadDll(NULL, NULL, &dllUni, &fwdDll);
			if (!NT_SUCCESS(st)) {
				return st;
			}
		}
		if (dot[1] == '#') {
			ULONG fwdOrd = 0;
			PCSTR p = dot + 2;
			while (*p >= '0' && *p <= '9') {
				fwdOrd = fwdOrd * 10 + (ULONG)(*p - '0');
				p++;
			}
			return LdrpLookupExport(fwdDll, NULL, fwdOrd, 0, ProcAddr);
		}
		return LdrpLookupExport(fwdDll, dot + 1, 0, 0, ProcAddr);
	}

	*ProcAddr = (PVOID)(base + funcRva);
	return STATUS_SUCCESS;
}

static NTSTATUS
LdrpSnapImports(
	IN PVOID ImageBase
	)
{
	PIMAGE_IMPORT_DESCRIPTOR impDesc;
	ULONG impSize = 0;
	PUCHAR base = (PUCHAR)ImageBase;

	impDesc = (PIMAGE_IMPORT_DESCRIPTOR)RtlImageDirectoryEntryToData(
		ImageBase,
		TRUE,
		IMAGE_DIRECTORY_ENTRY_IMPORT,
		&impSize
	);
	if (impDesc == NULL || impSize == 0) {
		return STATUS_SUCCESS;
	}

	for (; impDesc->Name != 0 && impDesc->FirstThunk != 0; impDesc++) {
		PCSTR dllName = (PCSTR)(base + impDesc->Name);
		PVOID targetBase = NULL;
		PIMAGE_THUNK_DATA origThunk;
		PIMAGE_THUNK_DATA iatThunk;
		ULONG thunkCount = 0;
		PVOID protBase;
		SIZE_T protSize;
		ULONG oldProt = 0;
		NTSTATUS st;
		ULONG i;

		if (AsciiNameIsNtDll(dllName)) {
			targetBase = NtDllBase;
		} else {
			WCHAR wideName[260];
			UNICODE_STRING uniName;
			ULONG k;
			for (k = 0; k < 259 && dllName[k] != '\0'; k++) {
				wideName[k] = (WCHAR)(UCHAR)dllName[k];
			}
			wideName[k] = L'\0';
			RtlInitUnicodeString(&uniName, wideName);
			st = LdrGetDllHandle(NULL, NULL, &uniName, &targetBase);
			if (!NT_SUCCESS(st)) {
				st = LdrLoadDll(NULL, NULL, &uniName, &targetBase);
				if (!NT_SUCCESS(st)) {
					return st;
				}
			}
		}

		origThunk = (PIMAGE_THUNK_DATA)(base + (impDesc->OriginalFirstThunk ? impDesc->OriginalFirstThunk : impDesc->FirstThunk));
		iatThunk = (PIMAGE_THUNK_DATA)(base + impDesc->FirstThunk);

		while (origThunk[thunkCount].u1.AddressOfData != 0) {
			thunkCount++;
		}
		if (thunkCount == 0) {
			continue;
		}

		protBase = (PVOID)iatThunk;
		protSize = thunkCount * sizeof(IMAGE_THUNK_DATA);
		st = NtProtectVirtualMemory(
			NtCurrentProcess(),
			&protBase,
			&protSize,
			PAGE_READWRITE,
			&oldProt
		);
		if (!NT_SUCCESS(st)) {
			return st;
		}

		for (i = 0; i < thunkCount; i++) {
			ULONG_PTR data = origThunk[i].u1.AddressOfData;
			PVOID procAddr = NULL;

			if (IMAGE_SNAP_BY_ORDINAL(data)) {
				st = LdrpLookupExport(targetBase, NULL, (ULONG)IMAGE_ORDINAL(data), 0, &procAddr);
			} else {
				PIMAGE_IMPORT_BY_NAME ibn = (PIMAGE_IMPORT_BY_NAME)(base + data);
				st = LdrpLookupExport(targetBase, (PCSTR)ibn->Name, 0, ibn->Hint, &procAddr);
			}
			if (!NT_SUCCESS(st)) {
				ULONG ignored = 0;
				NtProtectVirtualMemory(NtCurrentProcess(), &protBase, &protSize, oldProt, &ignored);
				return st;
			}
			iatThunk[i].u1.Function = (ULONG_PTR)procAddr;
		}

		{
			ULONG ignored = 0;
			NtProtectVirtualMemory(NtCurrentProcess(), &protBase, &protSize, oldProt, &ignored);
		}
	}

	return STATUS_SUCCESS;
}

static VOID
LdrpInitModuleEntry(
	IN PLDR_DATA_TABLE_ENTRY Entry,
	IN PVOID ImageBase,
	IN PCUNICODE_STRING FullName,
	IN USHORT LoadCount
	)
{
	PIMAGE_NT_HEADERS ntHdr;

	RtlZeroMemory(Entry, sizeof(*Entry));
	Entry->DllBase = ImageBase;
	Entry->LoadCount = LoadCount;
	Entry->Flags = LDRP_PROCESS_ATTACH_CALLED | LDRP_IMAGE_DLL;

	ntHdr = RtlImageNtHeader(ImageBase);
	if (ntHdr != NULL) {
		Entry->SizeOfImage = ntHdr->OptionalHeader.SizeOfImage;
		Entry->TimeDateStamp = ntHdr->FileHeader.TimeDateStamp;
		Entry->CheckSum = ntHdr->OptionalHeader.CheckSum;
		if (ntHdr->OptionalHeader.AddressOfEntryPoint != 0) {
			Entry->EntryPoint = (PVOID)((PUCHAR)ImageBase + ntHdr->OptionalHeader.AddressOfEntryPoint);
		}
	}

	if (FullName != NULL) {
		Entry->FullDllName = *FullName;
		ExtractBaseName(FullName, &Entry->BaseDllName);
	}
}

/*
 * Called by LdrInitializeThunk (ldrthunk.s) as the initial user-mode APC
 * for every thread. When this returns, ldrthunk.s dereferences Context->Iar
 * as a PowerPC function descriptor if Context->Gpr2 == 0, then
 * KiUserApcDispatcher calls ZwContinue(&Context, TRUE).
 */
VOID
LdrpInitialize(
	IN PCONTEXT Context,
	IN PVOID SystemArgument1,
	IN PVOID SystemArgument2
	)
{
	PPEB peb;
	PTEB teb;
	NTSTATUS st;
	MEMORY_BASIC_INFORMATION memInfo;

	(void)Context;
	(void)SystemArgument2;

	peb = NtCurrentPeb();
	teb = NtCurrentTeb();

	if (!LdrpProcessInitialized) {
		PRTL_USER_PROCESS_PARAMETERS params;
		UNICODE_STRING ntdllFull;
		UNICODE_STRING exeFull;

		NtDllBase = SystemArgument1;
		LdrpProcessInitialized = TRUE;

		RtlInitializeCriticalSection(&LdrpLoaderLock);
		RtlInitializeCriticalSection(&FastPebLock);
		peb->FastPebLock = &FastPebLock;
		peb->FastPebLockRoutine = (PVOID)&RtlEnterCriticalSection;
		peb->FastPebUnlockRoutine = (PVOID)&RtlLeaveCriticalSection;
		peb->LoaderLock = &LdrpLoaderLock;

		RtlInitializeBitMap(&TlsBitMap, peb->TlsBitmapBits, TLS_MINIMUM_AVAILABLE);
		peb->TlsBitmap = &TlsBitMap;
		RtlInitializeBitMap(&TlsExpansionBitMap, peb->TlsExpansionBitmapBits, TLS_EXPANSION_SLOTS);
		peb->TlsExpansionBitmap = &TlsExpansionBitMap;

		params = RtlNormalizeProcessParams(peb->ProcessParameters);
		if (params != NULL) {
			exeFull = params->ImagePathName;
		} else {
			RtlInitUnicodeString(&exeFull, L"");
		}

		if (peb->AnsiCodePageData != NULL &&
		    peb->OemCodePageData != NULL &&
		    peb->UnicodeCaseTableData != NULL) {
			NLSTABLEINFO nlsTable;
			RtlInitNlsTables(
				peb->AnsiCodePageData,
				peb->OemCodePageData,
				peb->UnicodeCaseTableData,
				&nlsTable
			);
			RtlResetRtlTranslations(&nlsTable);
		}

		RtlInitializeHeapManager();
		peb->ProcessHeap = RtlCreateHeap(
			HEAP_GROWABLE,
			NULL,
			peb->HeapSegmentReserve ? peb->HeapSegmentReserve : (1024UL * 1024UL),
			peb->HeapSegmentCommit ? peb->HeapSegmentCommit : (16UL * 1024UL),
			NULL,
			NULL
		);

		RtlZeroMemory(&LdrpPebLdrData, sizeof(LdrpPebLdrData));
		LdrpPebLdrData.Length = sizeof(LdrpPebLdrData);
		InitializeListHead(&LdrpPebLdrData.InLoadOrderModuleList);
		InitializeListHead(&LdrpPebLdrData.InMemoryOrderModuleList);
		InitializeListHead(&LdrpPebLdrData.InInitializationOrderModuleList);

		LdrpInitModuleEntry(&LdrpExeEntry, peb->ImageBaseAddress, &exeFull, 0xFFFF);
		LdrpExeEntry.Flags = LDRP_PROCESS_ATTACH_CALLED;
		InsertTailList(&LdrpPebLdrData.InLoadOrderModuleList, &LdrpExeEntry.InLoadOrderLinks);
		InsertTailList(&LdrpPebLdrData.InMemoryOrderModuleList, &LdrpExeEntry.InMemoryOrderLinks);

		RtlInitUnicodeString(&ntdllFull, LdrpNtDllFullPathBuf);
		LdrpInitModuleEntry(&LdrpNtDllEntry, NtDllBase, &ntdllFull, 0xFFFF);
		RtlInitUnicodeString(&LdrpNtDllEntry.BaseDllName, LdrpNtDllBaseNameBuf);
		InsertTailList(&LdrpPebLdrData.InLoadOrderModuleList, &LdrpNtDllEntry.InLoadOrderLinks);
		InsertTailList(&LdrpPebLdrData.InMemoryOrderModuleList, &LdrpNtDllEntry.InMemoryOrderLinks);
		InsertTailList(&LdrpPebLdrData.InInitializationOrderModuleList, &LdrpNtDllEntry.InInitializationOrderLinks);

		LdrpPebLdrData.Initialized = TRUE;
		peb->Ldr = &LdrpPebLdrData;

		if (teb->DeallocationStack == NULL) {
			st = NtQueryVirtualMemory(
				NtCurrentProcess(),
				teb->NtTib.StackLimit,
				MemoryBasicInformation,
				&memInfo,
				sizeof(memInfo),
				NULL
			);
			if (NT_SUCCESS(st)) {
				teb->DeallocationStack = memInfo.AllocationBase;
			}
		}

		st = LdrpSnapImports(peb->ImageBaseAddress);
		if (!NT_SUCCESS(st)) {
			DbgPrint("LDR: LdrpSnapImports failed for %p with status 0x%08lx\n",
				peb->ImageBaseAddress, st);
			RtlRaiseStatus(st);
		}
	} else {
		PLIST_ENTRY head;
		PLIST_ENTRY cur;

		if (teb->DeallocationStack == NULL) {
			st = NtQueryVirtualMemory(
				NtCurrentProcess(),
				teb->NtTib.StackLimit,
				MemoryBasicInformation,
				&memInfo,
				sizeof(memInfo),
				NULL
			);
			if (NT_SUCCESS(st)) {
				teb->DeallocationStack = memInfo.AllocationBase;
			}
		}

		RtlEnterCriticalSection(&LdrpLoaderLock);
		head = &LdrpPebLdrData.InInitializationOrderModuleList;
		for (cur = head->Flink; cur != head; cur = cur->Flink) {
			PLDR_DATA_TABLE_ENTRY entry = CONTAINING_RECORD(
				cur, LDR_DATA_TABLE_ENTRY, InInitializationOrderLinks);
			if (entry->DllBase != NtDllBase &&
			    entry->EntryPoint != NULL &&
			    !(entry->Flags & LDRP_DONT_CALL_FOR_THREADS)) {
				((PDLL_INIT_ROUTINE)entry->EntryPoint)(entry->DllBase, DLL_THREAD_ATTACH, NULL);
			}
		}
		RtlLeaveCriticalSection(&LdrpLoaderLock);
	}

	NtTestAlert();
}

NTSTATUS
NTAPI
LdrLockLoaderLock(
	IN ULONG Flags,
	OUT ULONG *Disposition OPTIONAL,
	OUT PVOID *Cookie
	)
{
	if (Disposition != NULL) {
		*Disposition = LDR_LOCK_LOADER_LOCK_DISPOSITION_INVALID;
	}
	if (Cookie != NULL) {
		*Cookie = NULL;
	}
	if (!LdrpProcessInitialized) {
		if (Disposition != NULL) {
			*Disposition = LDR_LOCK_LOADER_LOCK_DISPOSITION_LOCK_NOT_ACQUIRED;
		}
		return STATUS_SUCCESS;
	}
	if (Flags & LDR_LOCK_LOADER_LOCK_FLAG_TRY_ONLY) {
		if (RtlTryEnterCriticalSection(&LdrpLoaderLock)) {
			if (Disposition != NULL) {
				*Disposition = LDR_LOCK_LOADER_LOCK_DISPOSITION_LOCK_ACQUIRED;
			}
			if (Cookie != NULL) {
				*Cookie = (PVOID)&LdrpLoaderLock;
			}
		} else {
			if (Disposition != NULL) {
				*Disposition = LDR_LOCK_LOADER_LOCK_DISPOSITION_LOCK_NOT_ACQUIRED;
			}
		}
		return STATUS_SUCCESS;
	}

	RtlEnterCriticalSection(&LdrpLoaderLock);
	if (Disposition != NULL) {
		*Disposition = LDR_LOCK_LOADER_LOCK_DISPOSITION_LOCK_ACQUIRED;
	}
	if (Cookie != NULL) {
		*Cookie = (PVOID)&LdrpLoaderLock;
	}
	return STATUS_SUCCESS;
}

NTSTATUS
NTAPI
LdrUnlockLoaderLock(
	IN ULONG Flags,
	IN OUT PVOID Cookie
	)
{
	(void)Flags;
	if (Cookie == (PVOID)&LdrpLoaderLock && LdrpProcessInitialized) {
		RtlLeaveCriticalSection(&LdrpLoaderLock);
	}
	return STATUS_SUCCESS;
}

NTSTATUS
NTAPI
LdrFindEntryForAddress(
	IN PVOID Address,
	OUT PLDR_DATA_TABLE_ENTRY *TableEntry
	)
{
	PLIST_ENTRY head;
	PLIST_ENTRY cur;

	if (TableEntry == NULL) {
		return STATUS_INVALID_PARAMETER;
	}
	*TableEntry = NULL;
	if (!LdrpProcessInitialized) {
		return STATUS_NO_MORE_ENTRIES;
	}

	head = &LdrpPebLdrData.InMemoryOrderModuleList;
	for (cur = head->Flink; cur != head; cur = cur->Flink) {
		PLDR_DATA_TABLE_ENTRY entry = CONTAINING_RECORD(
			cur, LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);
		ULONG_PTR start = (ULONG_PTR)entry->DllBase;
		ULONG_PTR end = start + entry->SizeOfImage;
		if ((ULONG_PTR)Address >= start && (ULONG_PTR)Address < end) {
			*TableEntry = entry;
			return STATUS_SUCCESS;
		}
	}
	return STATUS_NO_MORE_ENTRIES;
}

NTSTATUS
NTAPI
LdrEnumerateLoadedModules(
	IN ULONG Flags,
	IN PLDR_LOADED_MODULE_ENUMERATION_CALLBACK_FUNCTION CallbackFunction,
	IN PVOID Context
	)
{
	PLIST_ENTRY head;
	PLIST_ENTRY cur;
	BOOLEAN stop = FALSE;

	if (Flags != 0 || CallbackFunction == NULL) {
		return STATUS_INVALID_PARAMETER;
	}
	if (!LdrpProcessInitialized) {
		return STATUS_SUCCESS;
	}

	RtlEnterCriticalSection(&LdrpLoaderLock);
	head = &LdrpPebLdrData.InLoadOrderModuleList;
	for (cur = head->Flink; cur != head && !stop; cur = cur->Flink) {
		PLDR_DATA_TABLE_ENTRY entry = CONTAINING_RECORD(
			cur, LDR_DATA_TABLE_ENTRY, InLoadOrderLinks);
		CallbackFunction(entry, Context, &stop);
	}
	RtlLeaveCriticalSection(&LdrpLoaderLock);
	return STATUS_SUCCESS;
}

NTSTATUS
NTAPI
LdrGetDllHandleEx(
	IN ULONG Flags,
	IN PWSTR DllPath OPTIONAL,
	IN PULONG DllCharacteristics OPTIONAL,
	IN PUNICODE_STRING DllName,
	OUT PVOID *DllHandle OPTIONAL
	)
{
	PLIST_ENTRY head;
	PLIST_ENTRY cur;

	(void)DllPath;
	(void)DllCharacteristics;
	if (DllName == NULL || DllName->Buffer == NULL) {
		return STATUS_INVALID_PARAMETER;
	}
	if (DllHandle != NULL) {
		*DllHandle = NULL;
	}
	if (!LdrpProcessInitialized) {
		return STATUS_DLL_NOT_FOUND;
	}

	RtlEnterCriticalSection(&LdrpLoaderLock);
	head = &LdrpPebLdrData.InLoadOrderModuleList;
	for (cur = head->Flink; cur != head; cur = cur->Flink) {
		PLDR_DATA_TABLE_ENTRY entry = CONTAINING_RECORD(
			cur, LDR_DATA_TABLE_ENTRY, InLoadOrderLinks);
		if (UnicodeEndsWithNameCI(&entry->FullDllName, DllName) ||
		    UnicodeEndsWithNameCI(&entry->BaseDllName, DllName)) {
			if (Flags & LDR_GET_DLL_HANDLE_EX_PIN) {
				entry->LoadCount = 0xFFFF;
			} else if (!(Flags & LDR_GET_DLL_HANDLE_EX_UNCHANGED_REFCOUNT) &&
			           entry->LoadCount != 0xFFFF) {
				entry->LoadCount++;
			}
			if (DllHandle != NULL) {
				*DllHandle = entry->DllBase;
			}
			RtlLeaveCriticalSection(&LdrpLoaderLock);
			return STATUS_SUCCESS;
		}
	}
	RtlLeaveCriticalSection(&LdrpLoaderLock);
	return STATUS_DLL_NOT_FOUND;
}

NTSTATUS
NTAPI
LdrGetDllHandle(
	IN PWSTR DllPath OPTIONAL,
	IN PULONG DllCharacteristics OPTIONAL,
	IN PUNICODE_STRING DllName,
	OUT PVOID *DllHandle
	)
{
	return LdrGetDllHandleEx(
		LDR_GET_DLL_HANDLE_EX_UNCHANGED_REFCOUNT,
		DllPath,
		DllCharacteristics,
		DllName,
		DllHandle
	);
}

NTSTATUS
NTAPI
LdrAddRefDll(
	IN ULONG Flags,
	IN PVOID DllHandle
	)
{
	PLDR_DATA_TABLE_ENTRY entry;
	NTSTATUS st;

	RtlEnterCriticalSection(&LdrpLoaderLock);
	st = LdrFindEntryForAddress(DllHandle, &entry);
	if (NT_SUCCESS(st)) {
		if (Flags & LDR_ADDREF_DLL_PIN) {
			entry->LoadCount = 0xFFFF;
		} else if (entry->LoadCount != 0xFFFF) {
			entry->LoadCount++;
		}
	}
	RtlLeaveCriticalSection(&LdrpLoaderLock);
	return st;
}

NTSTATUS
NTAPI
LdrGetProcedureAddress(
	IN PVOID DllHandle,
	IN CONST ANSI_STRING *ProcedureName OPTIONAL,
	IN ULONG ProcedureNumber OPTIONAL,
	OUT PVOID *ProcedureAddress
	)
{
	CHAR nameBuf[256];
	PCSTR procName = NULL;

	if (DllHandle == NULL || ProcedureAddress == NULL) {
		return STATUS_INVALID_PARAMETER;
	}
	*ProcedureAddress = NULL;

	if (ProcedureName != NULL && ProcedureName->Buffer != NULL) {
		USHORT len = ProcedureName->Length;
		if (len >= sizeof(nameBuf)) {
			return STATUS_NAME_TOO_LONG;
		}
		RtlCopyMemory(nameBuf, ProcedureName->Buffer, len);
		nameBuf[len] = '\0';
		procName = nameBuf;
	}

	return LdrpLookupExport(DllHandle, procName, ProcedureNumber, 0, ProcedureAddress);
}

NTSTATUS
NTAPI
LdrLoadDll(
	IN PWSTR DllPath OPTIONAL,
	IN PULONG DllCharacteristics OPTIONAL,
	IN PUNICODE_STRING DllName,
	OUT PVOID *DllHandle
	)
{
	NTSTATUS st;
	WCHAR pathBuf[260];
	UNICODE_STRING ntPath;
	OBJECT_ATTRIBUTES objAttr;
	IO_STATUS_BLOCK iosb;
	HANDLE fileHandle = NULL;
	HANDLE sectionHandle = NULL;
	PVOID viewBase = NULL;
	SIZE_T viewSize = 0;
	PLDR_DATA_TABLE_ENTRY entry;
	PWSTR nameCopy;
	PIMAGE_NT_HEADERS ntHdr;

	(void)DllPath;
	(void)DllCharacteristics;

	if (DllName == NULL || DllName->Buffer == NULL || DllHandle == NULL) {
		return STATUS_INVALID_PARAMETER;
	}
	*DllHandle = NULL;

	st = LdrGetDllHandleEx(0, DllPath, DllCharacteristics, DllName, DllHandle);
	if (NT_SUCCESS(st)) {
		return STATUS_SUCCESS;
	}

	if (DllName->Length >= sizeof(WCHAR) && DllName->Buffer[0] == L'\\') {
		ntPath = *DllName;
	} else {
		static const WCHAR sys32[] = L"\\SystemRoot\\System32\\";
		USHORT prefixChars = (USHORT)((sizeof(sys32) / sizeof(WCHAR)) - 1);
		USHORT nameChars = DllName->Length / sizeof(WCHAR);
		if (prefixChars + nameChars >= 259) {
			return STATUS_NAME_TOO_LONG;
		}
		RtlCopyMemory(pathBuf, sys32, prefixChars * sizeof(WCHAR));
		RtlCopyMemory(pathBuf + prefixChars, DllName->Buffer, DllName->Length);
		pathBuf[prefixChars + nameChars] = L'\0';
		ntPath.Buffer = pathBuf;
		ntPath.Length = (USHORT)((prefixChars + nameChars) * sizeof(WCHAR));
		ntPath.MaximumLength = (USHORT)((prefixChars + nameChars + 1) * sizeof(WCHAR));
	}

	InitializeObjectAttributes(&objAttr, &ntPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
	st = NtOpenFile(
		&fileHandle,
		SYNCHRONIZE | FILE_EXECUTE | FILE_READ_DATA,
		&objAttr,
		&iosb,
		FILE_SHARE_READ | FILE_SHARE_DELETE,
		FILE_SYNCHRONOUS_IO_NONALERT | FILE_NON_DIRECTORY_FILE
	);
	if (!NT_SUCCESS(st)) {
		return STATUS_DLL_NOT_FOUND;
	}

	st = NtCreateSection(
		&sectionHandle,
		SECTION_MAP_READ | SECTION_MAP_EXECUTE | SECTION_MAP_WRITE,
		NULL,
		NULL,
		PAGE_EXECUTE,
		SEC_IMAGE,
		fileHandle
	);
	NtClose(fileHandle);
	if (!NT_SUCCESS(st)) {
		return st;
	}

	st = NtMapViewOfSection(
		sectionHandle,
		NtCurrentProcess(),
		&viewBase,
		0,
		0,
		NULL,
		&viewSize,
		ViewShare,
		0,
		PAGE_READWRITE
	);
	NtClose(sectionHandle);
	if (!NT_SUCCESS(st)) {
		return st;
	}

	ntHdr = RtlImageNtHeader(viewBase);
	if (ntHdr == NULL) {
		NtUnmapViewOfSection(NtCurrentProcess(), viewBase);
		return STATUS_INVALID_IMAGE_FORMAT;
	}

	if (st == STATUS_IMAGE_NOT_AT_BASE) {
		st = LdrRelocateImage(
			viewBase,
			"LDR",
			STATUS_SUCCESS,
			STATUS_CONFLICTING_ADDRESSES,
			STATUS_INVALID_IMAGE_FORMAT
		);
		if (!NT_SUCCESS(st)) {
			NtUnmapViewOfSection(NtCurrentProcess(), viewBase);
			return st;
		}
	}

	entry = (PLDR_DATA_TABLE_ENTRY)RtlAllocateHeap(RtlProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*entry));
	nameCopy = (PWSTR)RtlAllocateHeap(RtlProcessHeap(), 0, ntPath.Length + sizeof(WCHAR));
	if (entry == NULL || nameCopy == NULL) {
		if (entry != NULL) {
			RtlFreeHeap(RtlProcessHeap(), 0, entry);
		}
		if (nameCopy != NULL) {
			RtlFreeHeap(RtlProcessHeap(), 0, nameCopy);
		}
		NtUnmapViewOfSection(NtCurrentProcess(), viewBase);
		return STATUS_NO_MEMORY;
	}

	RtlCopyMemory(nameCopy, ntPath.Buffer, ntPath.Length);
	nameCopy[ntPath.Length / sizeof(WCHAR)] = L'\0';
	ntPath.Buffer = nameCopy;
	ntPath.MaximumLength = ntPath.Length + sizeof(WCHAR);

	LdrpInitModuleEntry(entry, viewBase, &ntPath, 1);

	RtlEnterCriticalSection(&LdrpLoaderLock);
	InsertTailList(&LdrpPebLdrData.InLoadOrderModuleList, &entry->InLoadOrderLinks);
	InsertTailList(&LdrpPebLdrData.InMemoryOrderModuleList, &entry->InMemoryOrderLinks);
	RtlLeaveCriticalSection(&LdrpLoaderLock);

	st = LdrpSnapImports(viewBase);
	if (!NT_SUCCESS(st)) {
		RtlEnterCriticalSection(&LdrpLoaderLock);
		RemoveEntryList(&entry->InLoadOrderLinks);
		RemoveEntryList(&entry->InMemoryOrderLinks);
		RtlLeaveCriticalSection(&LdrpLoaderLock);
		NtUnmapViewOfSection(NtCurrentProcess(), viewBase);
		RtlFreeHeap(RtlProcessHeap(), 0, nameCopy);
		RtlFreeHeap(RtlProcessHeap(), 0, entry);
		return st;
	}

	RtlEnterCriticalSection(&LdrpLoaderLock);
	InsertTailList(&LdrpPebLdrData.InInitializationOrderModuleList, &entry->InInitializationOrderLinks);
	RtlLeaveCriticalSection(&LdrpLoaderLock);

	if (entry->EntryPoint != NULL) {
		((PDLL_INIT_ROUTINE)entry->EntryPoint)(viewBase, DLL_PROCESS_ATTACH, NULL);
	}

	*DllHandle = viewBase;
	return STATUS_SUCCESS;
}

NTSTATUS
NTAPI
LdrUnloadDll(
	IN PVOID DllHandle
	)
{
	PLDR_DATA_TABLE_ENTRY entry;
	NTSTATUS st;

	if (DllHandle == NULL || DllHandle == NtDllBase) {
		return STATUS_SUCCESS;
	}

	RtlEnterCriticalSection(&LdrpLoaderLock);
	st = LdrFindEntryForAddress(DllHandle, &entry);
	if (!NT_SUCCESS(st)) {
		RtlLeaveCriticalSection(&LdrpLoaderLock);
		return st;
	}
	if (entry->LoadCount == 0xFFFF) {
		RtlLeaveCriticalSection(&LdrpLoaderLock);
		return STATUS_SUCCESS;
	}
	if (--entry->LoadCount > 0) {
		RtlLeaveCriticalSection(&LdrpLoaderLock);
		return STATUS_SUCCESS;
	}

	RemoveEntryList(&entry->InLoadOrderLinks);
	RemoveEntryList(&entry->InMemoryOrderLinks);
	RemoveEntryList(&entry->InInitializationOrderLinks);
	RtlLeaveCriticalSection(&LdrpLoaderLock);

	if (entry->EntryPoint != NULL) {
		((PDLL_INIT_ROUTINE)entry->EntryPoint)(entry->DllBase, DLL_PROCESS_DETACH, NULL);
	}
	NtUnmapViewOfSection(NtCurrentProcess(), entry->DllBase);
	if (entry->FullDllName.Buffer != NULL) {
		RtlFreeHeap(RtlProcessHeap(), 0, entry->FullDllName.Buffer);
	}
	RtlFreeHeap(RtlProcessHeap(), 0, entry);
	return STATUS_SUCCESS;
}

NTSTATUS
NTAPI
LdrDisableThreadCalloutsForDll(
	IN PVOID DllHandle
	)
{
	PLDR_DATA_TABLE_ENTRY entry;
	NTSTATUS st;

	RtlEnterCriticalSection(&LdrpLoaderLock);
	st = LdrFindEntryForAddress(DllHandle, &entry);
	if (NT_SUCCESS(st)) {
		entry->Flags |= LDRP_DONT_CALL_FOR_THREADS;
	}
	RtlLeaveCriticalSection(&LdrpLoaderLock);
	return st;
}

VOID
NTAPI
LdrShutdownThread(VOID)
{
	PLIST_ENTRY head;
	PLIST_ENTRY cur;

	if (!LdrpProcessInitialized) {
		return;
	}
	RtlEnterCriticalSection(&LdrpLoaderLock);
	head = &LdrpPebLdrData.InInitializationOrderModuleList;
	for (cur = head->Blink; cur != head; cur = cur->Blink) {
		PLDR_DATA_TABLE_ENTRY entry = CONTAINING_RECORD(
			cur, LDR_DATA_TABLE_ENTRY, InInitializationOrderLinks);
		if (entry->DllBase != NtDllBase &&
		    entry->EntryPoint != NULL &&
		    !(entry->Flags & LDRP_DONT_CALL_FOR_THREADS)) {
			((PDLL_INIT_ROUTINE)entry->EntryPoint)(entry->DllBase, DLL_THREAD_DETACH, NULL);
		}
	}
	RtlLeaveCriticalSection(&LdrpLoaderLock);
}

VOID
NTAPI
LdrShutdownProcess(VOID)
{
	PLIST_ENTRY head;
	PLIST_ENTRY cur;

	if (!LdrpProcessInitialized || LdrpShutdownInProgress) {
		return;
	}
	LdrpShutdownInProgress = TRUE;
	LdrpShutdownThreadId = NtCurrentTeb()->ClientId.UniqueThread;

	head = &LdrpPebLdrData.InInitializationOrderModuleList;
	for (cur = head->Blink; cur != head; cur = cur->Blink) {
		PLDR_DATA_TABLE_ENTRY entry = CONTAINING_RECORD(
			cur, LDR_DATA_TABLE_ENTRY, InInitializationOrderLinks);
		if (entry->DllBase != NtDllBase && entry->EntryPoint != NULL) {
			((PDLL_INIT_ROUTINE)entry->EntryPoint)(entry->DllBase, DLL_PROCESS_DETACH, (PCONTEXT)1);
		}
	}
}

BOOLEAN
NTAPI
RtlDllShutdownInProgress(VOID)
{
	return LdrpShutdownInProgress;
}

VOID
NTAPI
LdrSetDllManifestProber(
	IN PLDR_MANIFEST_PROBER_ROUTINE ManifestProberRoutine
	)
{
	(void)ManifestProberRoutine;
}

NTSTATUS
NTAPI
LdrSetAppCompatDllRedirectionCallback(
	IN ULONG Flags,
	IN PLDR_APP_COMPAT_DLL_REDIRECTION_CALLBACK_FUNCTION CallbackFunction,
	IN PVOID CallbackData
	)
{
	(void)Flags;
	(void)CallbackFunction;
	(void)CallbackData;
	return STATUS_SUCCESS;
}

/*
 * Minimal path and CSR client helpers so native tools (including future smss)
 * link cleanly against ntdll.lib.
 */
RTL_PATH_TYPE
NTAPI
RtlDetermineDosPathNameType_U(
	IN PCWSTR DosFileName
	)
{
	if (DosFileName == NULL || DosFileName[0] == L'\0') {
		return RtlPathTypeRelative;
	}
	if (DosFileName[0] == L'\\' || DosFileName[0] == L'/') {
		if (DosFileName[1] == L'\\' || DosFileName[1] == L'/') {
			if (DosFileName[2] == L'.' || DosFileName[2] == L'?') {
				return RtlPathTypeLocalDevice;
			}
			return RtlPathTypeUncAbsolute;
		}
		return RtlPathTypeRooted;
	}
	if (DosFileName[1] == L':') {
		if (DosFileName[2] == L'\\' || DosFileName[2] == L'/') {
			return RtlPathTypeDriveAbsolute;
		}
		return RtlPathTypeDriveRelative;
	}
	return RtlPathTypeRelative;
}

BOOLEAN
NTAPI
RtlDosPathNameToNtPathName_U(
	IN PCWSTR DosFileName,
	OUT PUNICODE_STRING NtFileName,
	OUT PWSTR *FilePart OPTIONAL,
	OUT PRTL_RELATIVE_NAME RelativeName OPTIONAL
	)
{
	static const WCHAR prefix[] = L"\\??\\";
	SIZE_T len;
	SIZE_T totalChars;
	PWSTR buf;

	if (DosFileName == NULL || NtFileName == NULL) {
		return FALSE;
	}
	if (RelativeName != NULL) {
		RtlZeroMemory(RelativeName, sizeof(*RelativeName));
	}
	len = wcslen(DosFileName);
	if (DosFileName[0] == L'\\' && DosFileName[1] == L'?' &&
	    DosFileName[2] == L'?' && DosFileName[3] == L'\\') {
		totalChars = len;
		buf = (PWSTR)RtlAllocateHeap(RtlProcessHeap(), 0, (totalChars + 1) * sizeof(WCHAR));
		if (buf == NULL) {
			return FALSE;
		}
		RtlCopyMemory(buf, DosFileName, (len + 1) * sizeof(WCHAR));
	} else {
		totalChars = 4 + len;
		buf = (PWSTR)RtlAllocateHeap(RtlProcessHeap(), 0, (totalChars + 1) * sizeof(WCHAR));
		if (buf == NULL) {
			return FALSE;
		}
		RtlCopyMemory(buf, prefix, 4 * sizeof(WCHAR));
		RtlCopyMemory(buf + 4, DosFileName, (len + 1) * sizeof(WCHAR));
	}

	NtFileName->Buffer = buf;
	NtFileName->Length = (USHORT)(totalChars * sizeof(WCHAR));
	NtFileName->MaximumLength = (USHORT)((totalChars + 1) * sizeof(WCHAR));
	if (FilePart != NULL) {
		PWSTR lastSlash = NULL;
		SIZE_T i;
		for (i = 0; i < totalChars; i++) {
			if (buf[i] == L'\\' || buf[i] == L'/') {
				lastSlash = &buf[i];
			}
		}
		*FilePart = lastSlash ? (lastSlash + 1) : buf;
	}
	return TRUE;
}

ULONG
NTAPI
RtlGetCurrentDirectory_U(
	IN ULONG nBufferLength,
	OUT PWSTR lpBuffer
	)
{
	PPEB peb = NtCurrentPeb();
	PUNICODE_STRING cur;
	ULONG bytes;

	if (peb == NULL || peb->ProcessParameters == NULL) {
		return 0;
	}
	cur = &peb->ProcessParameters->CurrentDirectory.DosPath;
	bytes = cur->Length;
	if (nBufferLength < bytes + sizeof(WCHAR)) {
		return bytes + sizeof(WCHAR);
	}
	if (lpBuffer != NULL) {
		RtlCopyMemory(lpBuffer, cur->Buffer, bytes);
		lpBuffer[bytes / sizeof(WCHAR)] = L'\0';
	}
	return bytes;
}

NTSTATUS
NTAPI
RtlSetCurrentDirectory_U(
	IN PUNICODE_STRING PathName
	)
{
	PPEB peb = NtCurrentPeb();
	PUNICODE_STRING cur;

	if (peb == NULL || peb->ProcessParameters == NULL || PathName == NULL) {
		return STATUS_INVALID_PARAMETER;
	}
	cur = &peb->ProcessParameters->CurrentDirectory.DosPath;
	if (PathName->Length + sizeof(WCHAR) > cur->MaximumLength) {
		return STATUS_BUFFER_TOO_SMALL;
	}
	RtlCopyMemory(cur->Buffer, PathName->Buffer, PathName->Length);
	cur->Buffer[PathName->Length / sizeof(WCHAR)] = L'\0';
	cur->Length = PathName->Length;
	return STATUS_SUCCESS;
}

ULONG
NTAPI
RtlGetFullPathName_U(
	IN PCWSTR lpFileName,
	IN ULONG nBufferLength,
	OUT PWSTR lpBuffer,
	OUT PWSTR *lpFilePart OPTIONAL
	)
{
	SIZE_T len;
	ULONG bytes;

	if (lpFileName == NULL) {
		return 0;
	}
	len = wcslen(lpFileName);
	bytes = (ULONG)(len * sizeof(WCHAR));
	if (nBufferLength < bytes + sizeof(WCHAR)) {
		return bytes + sizeof(WCHAR);
	}
	RtlCopyMemory(lpBuffer, lpFileName, bytes + sizeof(WCHAR));
	if (lpFilePart != NULL) {
		PWSTR last = NULL;
		SIZE_T i;
		for (i = 0; i < len; i++) {
			if (lpBuffer[i] == L'\\' || lpBuffer[i] == L'/') {
				last = &lpBuffer[i];
			}
		}
		*lpFilePart = last ? (last + 1) : lpBuffer;
	}
	return bytes;
}

NTSTATUS
NTAPI
CsrClientConnectToServer(
	IN PWSTR ObjectDirectory,
	IN ULONG ServerDllIndex,
	IN PVOID ConnectionInformation,
	IN OUT PULONG ConnectionInformationLength,
	OUT PBOOLEAN CalledFromServer OPTIONAL
	)
{
	(void)ObjectDirectory;
	(void)ServerDllIndex;
	(void)ConnectionInformation;
	(void)ConnectionInformationLength;
	if (CalledFromServer != NULL) {
		*CalledFromServer = FALSE;
	}
	return STATUS_NOT_IMPLEMENTED;
}

NTSTATUS
NTAPI
CsrClientCallServer(
	IN OUT PVOID ApiMessage,
	IN OUT PVOID CaptureBuffer OPTIONAL,
	IN ULONG ApiNumber,
	IN ULONG DataLength
	)
{
	(void)ApiMessage;
	(void)CaptureBuffer;
	(void)ApiNumber;
	(void)DataLength;
	return STATUS_NOT_IMPLEMENTED;
}

PVOID
NTAPI
CsrAllocateCaptureBuffer(
	IN ULONG CountMessagePointers,
	IN ULONG Size
	)
{
	(void)CountMessagePointers;
	(void)Size;
	return NULL;
}

VOID
NTAPI
CsrFreeCaptureBuffer(
	IN PVOID CaptureBuffer
	)
{
	(void)CaptureBuffer;
}

ULONG
NTAPI
CsrAllocateMessagePointer(
	IN OUT PVOID CaptureBuffer,
	IN ULONG Length,
	OUT PVOID *Pointer
	)
{
	(void)CaptureBuffer;
	(void)Length;
	if (Pointer != NULL) {
		*Pointer = NULL;
	}
	return 0;
}

VOID
NTAPI
CsrCaptureMessageBuffer(
	IN OUT PVOID CaptureBuffer,
	IN PVOID Buffer OPTIONAL,
	IN ULONG Length,
	OUT PVOID *CapturedBuffer
	)
{
	(void)CaptureBuffer;
	(void)Buffer;
	(void)Length;
	if (CapturedBuffer != NULL) {
		*CapturedBuffer = NULL;
	}
}

VOID
NTAPI
CsrCaptureMessageString(
	IN OUT PVOID CaptureBuffer,
	IN PCSTR String OPTIONAL,
	IN ULONG Length,
	IN ULONG MaximumLength,
	OUT PSTRING CapturedString
	)
{
	(void)CaptureBuffer;
	(void)String;
	(void)Length;
	(void)MaximumLength;
	if (CapturedString != NULL) {
		RtlZeroMemory(CapturedString, sizeof(*CapturedString));
	}
}

NTSTATUS
NTAPI
CsrNewThread(VOID)
{
	return STATUS_SUCCESS;
}

NTSTATUS
NTAPI
CsrIdentifyAlertableThread(VOID)
{
	return STATUS_SUCCESS;
}

HANDLE
NTAPI
CsrGetProcessId(VOID)
{
	return NULL;
}
