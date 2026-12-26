#include "bldr.h"
#include <stdio.h>
#include <string.h>

#define KB 1024
#define MB (KB * KB)
#define MBpages (MB / PAGE_SIZE)

#define MIN(_a,_b) (((_a) <= (_b)) ? (_a) : (_b))
#define MAX(_a,_b) (((_a) >= (_b)) ? (_a) : (_b))

#define PAGES(_bytes) ((_bytes) >> PAGE_SHIFT)
#define BYTES(_pages) ((_pages) << PAGE_SHIFT)

#define PageFromAddress(_addr) PAGES((_addr) & ~KSEG0_BASE)
#define AddressFromPage(_page) (KSEG0_BASE | BYTES(_page))
#define RealAddressFromPage(_page) BYTES(_page)

#define ROUND_UP(x) ((sizeof(x) + 15) & (~15))

BOOLEAN PageKernel = FALSE;

typedef struct _CONFIGURATION_DATA_HEADER {
	USHORT Version;
	USHORT Revision;
	PCHAR  Type;
	PCHAR  Vendor;
	PCHAR  ProductName;
	PCHAR  SerialNumber;
} CONFIGURATION_DATA_HEADER;

#define CONFIGURATION_DATA_HEADER_SIZE sizeof(CONFIGURATION_DATA_HEADER)

ARC_STATUS
ReorganizeEisaConfigurationTree(
	IN PCONFIGURATION_COMPONENT_DATA RootEntry
	);

ARC_STATUS
CreateEisaConfigurationData(
	IN PCONFIGURATION_COMPONENT_DATA RootEntry
	);

VOID
BlQueryImplementationAndRevision(
	OUT PULONG ProcessorId,
	OUT PULONG ProcessorRev
	);

static VOID
BlPpcSyncRangeForExec(
	IN ULONG StartAddr,
	IN ULONG Length,
	IN ULONG CacheLineSize
	)
{
	ULONG Addr;
	ULONG End;

	if (CacheLineSize == 0 || (CacheLineSize & (CacheLineSize - 1)) != 0) {
		CacheLineSize = 32;
	}

	Addr = StartAddr & ~(CacheLineSize - 1);
	End = (StartAddr + Length + CacheLineSize - 1) & ~(CacheLineSize - 1);

	for (; Addr < End; Addr += CacheLineSize) {
		__asm__ volatile("dcbst 0, %0" :: "b"(Addr) : "memory");
	}
	__asm__ volatile("sync" ::: "memory");

	Addr = StartAddr & ~(CacheLineSize - 1);
	for (; Addr < End; Addr += CacheLineSize) {
		__asm__ volatile("icbi 0, %0" :: "b"(Addr) : "memory");
	}
	__asm__ volatile("sync ; isync" ::: "memory");
}

static ARC_STATUS
NextFreePage(
	IN OUT PULONG FreePage,
	IN OUT PULONG NumberFree,
	IN OUT PMEMORY_ALLOCATION_DESCRIPTOR *FreeDescriptor
	)
{
	PLIST_ENTRY NextEntry;
	PMEMORY_ALLOCATION_DESCRIPTOR NextDescriptor;

	(*FreePage)++;
	(*NumberFree)--;

	if (*NumberFree != 0) {
		return ESUCCESS;
	}

	(*FreeDescriptor)->MemoryType = LoaderFirmwarePermanent;

	NextEntry = (*FreeDescriptor)->ListEntry.Flink;
	while (NextEntry != &BlLoaderBlock->MemoryDescriptorListHead) {
		NextDescriptor = CONTAINING_RECORD(NextEntry,
										   MEMORY_ALLOCATION_DESCRIPTOR,
										   ListEntry);

		if (NextDescriptor->MemoryType == LoaderFree) {
			*FreeDescriptor = NextDescriptor;
			*FreePage = NextDescriptor->BasePage;
			*NumberFree = NextDescriptor->PageCount;
			return ESUCCESS;
		}

		NextEntry = NextEntry->Flink;
	}

	return ENOMEM;
}

static ARC_STATUS
AllocateKseg0Blocks(
	OUT PULONG HighestKseg0PageParameter
	)
{
	ARC_STATUS Status;
	ULONG HighestKseg0Page;
	ULONG HptPages;
	ULONG BasePage;
	ULONG NumberOfPcrs;

	BlSetAllocationPolicy(BlAllocateLowestFit, BlAllocateHighestFit);
	HighestKseg0Page = 5;

	HptPages = BlLoaderBlock->u.Ppc.HashedPageTableSize;
	BlLoaderBlock->u.Ppc.HashedPageTable = 0;
	if (HptPages != 0) {
		Status = BlAllocateAlignedDescriptor(LoaderFirmwarePermanent,
											 0,
											 HptPages,
											 HptPages,
											 &BasePage);
		if (Status != ESUCCESS) {
			return Status;
		}

		BlLoaderBlock->u.Ppc.HashedPageTable = RealAddressFromPage(BasePage);
		RtlZeroMemory((PVOID)AddressFromPage(BasePage), BYTES(HptPages));

		if ((BasePage + HptPages) > HighestKseg0Page) {
			HighestKseg0Page = BasePage + HptPages;
		}
	}

	BlLoaderBlock->u.Ppc.PcrPagesDescriptor = NULL;
	NumberOfPcrs = MAXIMUM_PROCESSORS - 1;
	do {
		Status = BlAllocateAlignedDescriptor(LoaderStartupPcrPage,
											 0,
											 NumberOfPcrs,
											 0,
											 &BasePage);
		if (Status == ESUCCESS) {
			break;
		}
		NumberOfPcrs--;
	} while (NumberOfPcrs != 0);

	if (Status != ESUCCESS) {
		return Status;
	}

	BlLoaderBlock->u.Ppc.PcrPagesDescriptor = BlFindMemoryDescriptor(BasePage);
	RtlZeroMemory((PVOID)AddressFromPage(BasePage), NumberOfPcrs * PAGE_SIZE);

	if ((BasePage + NumberOfPcrs) > HighestKseg0Page) {
		HighestKseg0Page = BasePage + NumberOfPcrs;
	}

	// Extra KSEG0 pages for real0.s Kseg0CodeStart..Kseg0CodeEnd copy.
	Status = BlAllocateDescriptor(LoaderFirmwarePermanent,
								  0,
								  5,
								  &BasePage);
	if (Status != ESUCCESS) {
		return Status;
	}

	BlLoaderBlock->u.Ppc.KernelKseg0PagesDescriptor = BlFindMemoryDescriptor(BasePage);
	RtlZeroMemory((PVOID)AddressFromPage(BasePage), 5 * PAGE_SIZE);

	if ((BasePage + 5) > HighestKseg0Page) {
		HighestKseg0Page = BasePage + 5;
	}

	// 3 pages: page directory, hyperspace PTE page, HAL/PCR2 PTE page.
	Status = BlAllocateDescriptor(LoaderStartupPdrPage,
								  0,
								  3,
								  &BasePage);
	if (Status != ESUCCESS) {
		return Status;
	}

	BlLoaderBlock->u.Ppc.PdrPage = BasePage;
	RtlZeroMemory((PVOID)AddressFromPage(BasePage), 3 * PAGE_SIZE);

	if ((BasePage + 3) > HighestKseg0Page) {
		HighestKseg0Page = BasePage + 3;
	}

	// 2 pages: PCR for CPU 0 and shared PCR2 (KUSER_SHARED_DATA).
	Status = BlAllocateDescriptor(LoaderStartupPcrPage,
								  0,
								  2,
								  &BasePage);
	if (Status != ESUCCESS) {
		return Status;
	}

	BlLoaderBlock->u.Ppc.PcrPage = BasePage;
	BlLoaderBlock->u.Ppc.PcrPage2 = BasePage + 1;
	RtlZeroMemory((PVOID)AddressFromPage(BasePage), 2 * PAGE_SIZE);

	if ((BasePage + 2) > HighestKseg0Page) {
		HighestKseg0Page = BasePage + 2;
	}

	BlSetAllocationPolicy(BlAllocateBestFit, BlAllocateBestFit);
	*HighestKseg0PageParameter = HighestKseg0Page;
	return ESUCCESS;
}

ARC_STATUS
BlSetupForNt(
	IN PLOADER_PARAMETER_BLOCK LoaderBlock
	)
{
	PCONFIGURATION_COMPONENT_DATA ConfigEntry;
	CHAR Identifier[256];
	ULONG KernelPage;
	ULONG LinesPerBlock;
	ULONG LineSize;
	PCHAR NewIdentifier;
	ARC_STATUS Status;
	PCHAR IcacheModeString;
	PCHAR DcacheModeString;
	ULONG HighestKseg0Page;
	ULONG Kseg0Pages;
	ULONG Page;
	ULONG HighPage;
	ULONG Entry;
	PHARDWARE_PTE PdePage;
	PHARDWARE_PTE PtePage;
	PLIST_ENTRY NextEntry;
	PMEMORY_ALLOCATION_DESCRIPTOR NextDescriptor;
	PMEMORY_ALLOCATION_DESCRIPTOR FreeDescriptor = NULL;
	ULONG FreePage = 0;
	ULONG NumberFree = 0;
	ULONG ProcessorId;
	ULONG ProcessorRev;
	CHAR Processor[32];
	CHAR Revision[32];

	if (SYSTEM_BLOCK->RestartBlock == NULL) {
		ConfigEntry = KeFindConfigurationEntry(LoaderBlock->ConfigurationRoot,
											   ProcessorClass,
											   CentralProcessor,
											   NULL);

		if (ConfigEntry != NULL) {
			BlQueryImplementationAndRevision(&ProcessorId, &ProcessorRev);

			switch (ProcessorId) {
			case 6:
				strcpy(Processor, "603+");
				break;
			case 7:
				strcpy(Processor, "603++");
				break;
			case 8:
				strcpy(Processor, "750");
				break;
			case 9:
				strcpy(Processor, "604+");
				break;
			case 12:
				strcpy(Processor, "7400");
				break;
			case 0x800C:
				strcpy(Processor, "7410");
				break;
			case 0x8000:
			case 0x8001:
			case 0x8002:
			case 0x8003:
			case 0x8004:
				strcpy(Processor, "7450");
				break;
			default:
				if (ProcessorId < 100) {
					sprintf(Processor, "%lu", ProcessorId + 600);
				} else {
					sprintf(Processor, "PPC-%04lX", ProcessorId);
				}
				break;
			}

			if (ProcessorId == 1) {
				sprintf(Revision, "%lu", ProcessorRev);
			} else {
				sprintf(Revision, "%lu.%lu", ProcessorRev >> 8, ProcessorRev & 0xff);
			}

			sprintf(Identifier,
					"%s - Pr %s, Rev %s",
					ConfigEntry->ComponentEntry.Identifier ? ConfigEntry->ComponentEntry.Identifier : "PowerPC",
					Processor,
					Revision);

			NewIdentifier = (PCHAR)BlAllocateHeap(strlen(Identifier) + 1);
			if (NewIdentifier != NULL) {
				strcpy(NewIdentifier, Identifier);
				ConfigEntry->ComponentEntry.IdentifierLength = strlen(NewIdentifier);
				ConfigEntry->ComponentEntry.Identifier = NewIdentifier;
			}
		}
	}

	ConfigEntry = KeFindConfigurationEntry(LoaderBlock->ConfigurationRoot,
										   SystemClass,
										   ArcSystem,
										   NULL);
	if (ConfigEntry) {
		ConfigEntry = ConfigEntry->Child;
	}

	while (ConfigEntry) {
		if ((ConfigEntry->ComponentEntry.Class == AdapterClass) &&
			(ConfigEntry->ComponentEntry.Type == EisaAdapter)) {
			Status = ReorganizeEisaConfigurationTree(ConfigEntry);
			if (Status != ESUCCESS) {
				return Status;
			}
		}
		ConfigEntry = ConfigEntry->Sibling;
	}

	// Fill cache descriptors from ARC config tree when present; keep PVR defaults otherwise.
	ConfigEntry = KeFindConfigurationEntry(LoaderBlock->ConfigurationRoot,
										   CacheClass,
										   PrimaryDcache,
										   NULL);
	if (ConfigEntry != NULL) {
		LinesPerBlock = ConfigEntry->ComponentEntry.Key >> 24;
		LineSize = 1 << ((ConfigEntry->ComponentEntry.Key >> 16) & 0xff);
		if (LinesPerBlock != 0 && LineSize != 0) {
			LoaderBlock->u.Ppc.FirstLevelDcacheFillSize = LinesPerBlock * LineSize;
			LoaderBlock->u.Ppc.FirstLevelDcacheSize =
				1 << ((ConfigEntry->ComponentEntry.Key & 0xffff) + PAGE_SHIFT);
		}
	}

	ConfigEntry = KeFindConfigurationEntry(LoaderBlock->ConfigurationRoot,
										   CacheClass,
										   PrimaryIcache,
										   NULL);
	if (ConfigEntry != NULL) {
		LinesPerBlock = ConfigEntry->ComponentEntry.Key >> 24;
		LineSize = 1 << ((ConfigEntry->ComponentEntry.Key >> 16) & 0xff);
		if (LinesPerBlock != 0 && LineSize != 0) {
			LoaderBlock->u.Ppc.FirstLevelIcacheFillSize = LinesPerBlock * LineSize;
			LoaderBlock->u.Ppc.FirstLevelIcacheSize =
				1 << ((ConfigEntry->ComponentEntry.Key & 0xffff) + PAGE_SHIFT);
		}
	}

	ConfigEntry = KeFindConfigurationEntry(LoaderBlock->ConfigurationRoot,
										   CacheClass,
										   SecondaryCache,
										   NULL);
	if (ConfigEntry != NULL) {
		LinesPerBlock = ConfigEntry->ComponentEntry.Key >> 24;
		LineSize = 1 << ((ConfigEntry->ComponentEntry.Key >> 16) & 0xff);
		LoaderBlock->u.Ppc.SecondLevelDcacheFillSize = LinesPerBlock * LineSize;
		LoaderBlock->u.Ppc.SecondLevelDcacheSize =
			1 << ((ConfigEntry->ComponentEntry.Key & 0xffff) + PAGE_SHIFT);
		LoaderBlock->u.Ppc.SecondLevelIcacheSize = 0;
		LoaderBlock->u.Ppc.SecondLevelIcacheFillSize = 0;
	} else {
		ConfigEntry = KeFindConfigurationEntry(LoaderBlock->ConfigurationRoot,
											   CacheClass,
											   SecondaryDcache,
											   NULL);
		if (ConfigEntry != NULL) {
			LinesPerBlock = ConfigEntry->ComponentEntry.Key >> 24;
			LineSize = 1 << ((ConfigEntry->ComponentEntry.Key >> 16) & 0xff);
			LoaderBlock->u.Ppc.SecondLevelDcacheFillSize = LinesPerBlock * LineSize;
			LoaderBlock->u.Ppc.SecondLevelDcacheSize =
				1 << ((ConfigEntry->ComponentEntry.Key & 0xffff) + PAGE_SHIFT);

			ConfigEntry = KeFindConfigurationEntry(LoaderBlock->ConfigurationRoot,
												   CacheClass,
												   SecondaryIcache,
												   NULL);
			if (ConfigEntry != NULL) {
				LinesPerBlock = ConfigEntry->ComponentEntry.Key >> 24;
				LineSize = 1 << ((ConfigEntry->ComponentEntry.Key >> 16) & 0xff);
				LoaderBlock->u.Ppc.SecondLevelIcacheFillSize = LinesPerBlock * LineSize;
				LoaderBlock->u.Ppc.SecondLevelIcacheSize =
					1 << ((ConfigEntry->ComponentEntry.Key & 0xffff) + PAGE_SHIFT);
			} else {
				LoaderBlock->u.Ppc.SecondLevelIcacheSize = 0;
				LoaderBlock->u.Ppc.SecondLevelIcacheFillSize = 0;
			}
		} else {
			LoaderBlock->u.Ppc.SecondLevelDcacheSize = 0;
			LoaderBlock->u.Ppc.SecondLevelDcacheFillSize = 0;
			LoaderBlock->u.Ppc.SecondLevelIcacheSize = 0;
			LoaderBlock->u.Ppc.SecondLevelIcacheFillSize = 0;
		}
	}

	// Allocate DPC, idle kernel, and panic stacks inside KSEG0.
	Status = BlAllocateDescriptor(LoaderStartupDpcStack,
								  0,
								  PAGES(KERNEL_STACK_SIZE),
								  &KernelPage);
	if (Status != ESUCCESS) {
		return Status;
	}
	LoaderBlock->u.Ppc.InterruptStack = AddressFromPage(KernelPage) + KERNEL_STACK_SIZE;

	Status = BlAllocateDescriptor(LoaderStartupKernelStack,
								  0,
								  PAGES(KERNEL_STACK_SIZE),
								  &KernelPage);
	if (Status != ESUCCESS) {
		return Status;
	}
	LoaderBlock->KernelStack = AddressFromPage(KernelPage) + KERNEL_STACK_SIZE;

	Status = BlAllocateDescriptor(LoaderStartupPanicStack,
								  0,
								  PAGES(KERNEL_STACK_SIZE),
								  &KernelPage);
	if (Status != ESUCCESS) {
		return Status;
	}
	LoaderBlock->u.Ppc.PanicStack = AddressFromPage(KernelPage) + KERNEL_STACK_SIZE;

	LoaderBlock->u.Ppc.IcacheMode = 0;
	if ((IcacheModeString = ArcGetEnvironmentVariable("ICACHEMODE")) != NULL) {
		if (_stricmp(IcacheModeString, "OFF") == 0) {
			LoaderBlock->u.Ppc.IcacheMode = 1;
		}
	}

	LoaderBlock->u.Ppc.DcacheMode = 0;
	if ((DcacheModeString = ArcGetEnvironmentVariable("DCACHEMODE")) != NULL) {
		if (_stricmp(DcacheModeString, "OFF") == 0) {
			LoaderBlock->u.Ppc.DcacheMode = 1;
		}
	}

	// Allocate PRCB, idle EPROCESS, and idle ETHREAD (spanning as many pages as XP needs).
#define OS_DATA_SIZE PAGES(ROUND_UP(KPRCB) + ROUND_UP(EPROCESS) + ROUND_UP(ETHREAD) + (PAGE_SIZE - 1))

	Status = BlAllocateDescriptor(LoaderStartupPdrPage,
								  0,
								  OS_DATA_SIZE,
								  &KernelPage);
	if (Status != ESUCCESS) {
		return Status;
	}

	LoaderBlock->Prcb = AddressFromPage(KernelPage);
	RtlZeroMemory((PVOID)LoaderBlock->Prcb, BYTES(OS_DATA_SIZE));
	LoaderBlock->Process = LoaderBlock->Prcb + ROUND_UP(KPRCB);
	LoaderBlock->Thread = LoaderBlock->Process + ROUND_UP(EPROCESS);

	// Initialize page directory (self-map PDE_BASE, hyperspace, HAL PTE page + PCR2).
	PdePage = (PHARDWARE_PTE)AddressFromPage(LoaderBlock->u.Ppc.PdrPage);

	PdePage[PDE_BASE >> PDI_SHIFT].PageFrameNumber = LoaderBlock->u.Ppc.PdrPage;
	PdePage[PDE_BASE >> PDI_SHIFT].Valid = 1;
	PdePage[PDE_BASE >> PDI_SHIFT].Write = 1;

	PdePage[(PDE_BASE >> PDI_SHIFT) + 1].PageFrameNumber = LoaderBlock->u.Ppc.PdrPage + 1;
	PdePage[(PDE_BASE >> PDI_SHIFT) + 1].Valid = 1;
	PdePage[(PDE_BASE >> PDI_SHIFT) + 1].Write = 1;

	PdePage[1023].PageFrameNumber = LoaderBlock->u.Ppc.PdrPage + 2;
	PdePage[1023].Valid = 1;
	PdePage[1023].Write = 1;

	// Map KUSER_SHARED_DATA (PcrPage2) at 0xFFFFE000.
	PtePage = (PHARDWARE_PTE)AddressFromPage(LoaderBlock->u.Ppc.PdrPage + 2);
	PtePage[1022].PageFrameNumber = LoaderBlock->u.Ppc.PcrPage2;
	PtePage[1022].Valid = 1;
	PtePage[1022].Dirty = 1;
	PtePage[1022].Change = 1;
	PtePage[1022].Reference = 1;

	if (PageKernel) {
		NextEntry = LoaderBlock->MemoryDescriptorListHead.Flink;
		while (NextEntry != &LoaderBlock->MemoryDescriptorListHead) {
			NextDescriptor = CONTAINING_RECORD(NextEntry,
											   MEMORY_ALLOCATION_DESCRIPTOR,
											   ListEntry);

			if (NextDescriptor->MemoryType == LoaderFree) {
				FreeDescriptor = NextDescriptor;
				FreePage = FreeDescriptor->BasePage;
				NumberFree = FreeDescriptor->PageCount;
				break;
			}
			NextEntry = NextEntry->Flink;
		}
		if (FreePage == 0) {
			return ENOMEM;
		}
	}

	Kseg0Pages = PageFromAddress(LoaderBlock->u.Ppc.Kseg0Top);
	HighestKseg0Page = 0;
	if (LoaderBlock->u.Ppc.HashedPageTable != 0) {
		HighPage = PAGES(LoaderBlock->u.Ppc.HashedPageTable) + LoaderBlock->u.Ppc.HashedPageTableSize;
		if (HighPage > HighestKseg0Page) {
			HighestKseg0Page = HighPage;
		}
	}
	if (LoaderBlock->u.Ppc.KernelKseg0PagesDescriptor != NULL) {
		PMEMORY_ALLOCATION_DESCRIPTOR Kseg0Desc =
			(PMEMORY_ALLOCATION_DESCRIPTOR)LoaderBlock->u.Ppc.KernelKseg0PagesDescriptor;
		HighPage = Kseg0Desc->BasePage + Kseg0Desc->PageCount;
		if (HighPage > HighestKseg0Page) {
			HighestKseg0Page = HighPage;
		}
	}

	NextEntry = LoaderBlock->MemoryDescriptorListHead.Flink;
	while (NextEntry != &LoaderBlock->MemoryDescriptorListHead) {
		NextDescriptor = CONTAINING_RECORD(NextEntry,
										   MEMORY_ALLOCATION_DESCRIPTOR,
										   ListEntry);

		if ((NextDescriptor->MemoryType != LoaderExceptionBlock) &&
			(NextDescriptor->MemoryType != LoaderSystemBlock) &&
			(NextDescriptor->MemoryType != LoaderFree) &&
			(NextDescriptor->MemoryType != LoaderBad) &&
			(NextDescriptor->MemoryType != LoaderLoadedProgram) &&
			(NextDescriptor->MemoryType != LoaderFirmwareTemporary) &&
			(NextDescriptor->MemoryType != LoaderFirmwarePermanent) &&
			(NextDescriptor->MemoryType != LoaderOsloaderStack) &&
			(NextDescriptor->MemoryType != LoaderSpecialMemory)) {

			HighPage = NextDescriptor->BasePage + NextDescriptor->PageCount;

			if (PageKernel) {
				if (NextDescriptor->BasePage >= Kseg0Pages) {
					for (Page = NextDescriptor->BasePage; Page < HighPage; Page++) {
						Entry = AddressFromPage(Page) >> PDI_SHIFT;
						if (PdePage[Entry].Valid == 0) {
							PtePage = (PHARDWARE_PTE)AddressFromPage(FreePage);
							RtlZeroMemory(PtePage, PAGE_SIZE);
							PdePage[Entry].PageFrameNumber = FreePage;
							PdePage[Entry].Valid = 1;
							PdePage[Entry].Write = 1;
							if (NextFreePage(&FreePage, &NumberFree, &FreeDescriptor) != ESUCCESS) {
								return ENOMEM;
							}
						} else {
							PtePage = (PHARDWARE_PTE)AddressFromPage(PdePage[Entry].PageFrameNumber);
						}
						Entry = Page & ((1 << (PDI_SHIFT - PTI_SHIFT)) - 1);
						PtePage[Entry].PageFrameNumber = Page;
						PtePage[Entry].Valid = 1;
						PtePage[Entry].Write = 1;
					}
				}
			} else {
				if (HighPage > HighestKseg0Page) {
					HighestKseg0Page = HighPage;
				}
			}
		}

		NextEntry = NextEntry->Flink;
	}

	if (PageKernel) {
		if (NumberFree != FreeDescriptor->PageCount) {
			BlGenerateDescriptor(FreeDescriptor,
								 LoaderFirmwarePermanent,
								 FreeDescriptor->BasePage,
								 FreeDescriptor->PageCount - NumberFree);
		}
	} else {
		ULONG MaxBatPages = PAGES(LoaderBlock->u.Ppc.MaximumBlockLength);

		Kseg0Pages = PAGES(LoaderBlock->u.Ppc.MinimumBlockLength);
		while (Kseg0Pages < PAGES(LoaderBlock->u.Ppc.FirstLevelDcacheSize)) {
			Kseg0Pages <<= 1;
		}
		while (Kseg0Pages < HighestKseg0Page && Kseg0Pages < MaxBatPages) {
			Kseg0Pages <<= 1;
		}
		if (Kseg0Pages > MaxBatPages) {
			Kseg0Pages = MaxBatPages;
		}
		LoaderBlock->u.Ppc.Kseg0Top = AddressFromPage(Kseg0Pages);
	}

	if (LoaderBlock->Extension != NULL) {
		LoaderBlock->Extension->LoaderPagesSpanned = HighestKseg0Page;
	}

	// Ensure every loaded PE image (kernel, HAL, bootvid, kdcom, boot drivers)
	// is flushed from D-cache and invalidated in I-cache before entering KiSystemStartup.
	for (NextEntry = LoaderBlock->LoadOrderListHead.Flink;
		 NextEntry != &LoaderBlock->LoadOrderListHead;
		 NextEntry = NextEntry->Flink) {
		PKLDR_DATA_TABLE_ENTRY DataTableEntry = CONTAINING_RECORD(
			NextEntry, KLDR_DATA_TABLE_ENTRY, InLoadOrderLinks);
		if (DataTableEntry->DllBase != NULL && DataTableEntry->SizeOfImage != 0) {
			BlPpcSyncRangeForExec((ULONG)DataTableEntry->DllBase,
								  DataTableEntry->SizeOfImage,
								  LoaderBlock->u.Ppc.FirstLevelDcacheFillSize);
		}
	}

	if (SYSTEM_BLOCK->FirmwareVectorLength > (sizeof(PVOID) * FlushAllCachesRoutine)) {
		ArcFlushAllCaches();
	}

	return ESUCCESS;
}

ARC_STATUS
ReorganizeEisaConfigurationTree(
	IN PCONFIGURATION_COMPONENT_DATA RootEntry
	)
{
	PCONFIGURATION_COMPONENT_DATA CurrentEntry, PreviousEntry;
	PCONFIGURATION_COMPONENT_DATA EntryFound, EntryFoundPrevious;
	PCONFIGURATION_COMPONENT_DATA AttachedEntry, DetachedList;
	ARC_STATUS Status;

	AttachedEntry = NULL;
	DetachedList = RootEntry->Child;

	while (DetachedList) {
		EntryFound = DetachedList;
		EntryFoundPrevious = NULL;
		CurrentEntry = DetachedList->Sibling;
		PreviousEntry = DetachedList;
		while (CurrentEntry) {
			if (CurrentEntry->ComponentEntry.Key < EntryFound->ComponentEntry.Key) {
				EntryFound = CurrentEntry;
				EntryFoundPrevious = PreviousEntry;
			}
			PreviousEntry = CurrentEntry;
			CurrentEntry = CurrentEntry->Sibling;
		}

		if (EntryFoundPrevious) {
			EntryFoundPrevious->Sibling = EntryFound->Sibling;
		} else {
			DetachedList = EntryFound->Sibling;
		}

		if (AttachedEntry) {
			AttachedEntry->Sibling = EntryFound;
		} else {
			RootEntry->Child = EntryFound;
		}
		AttachedEntry = EntryFound;
		AttachedEntry->Sibling = NULL;
	}

	Status = CreateEisaConfigurationData(RootEntry);
	RootEntry->Child = NULL;
	return Status;
}

ARC_STATUS
CreateEisaConfigurationData(
	IN PCONFIGURATION_COMPONENT_DATA RootEntry
	)
{
	ULONG DataSize, NextSlot = 0, i;
	PCM_PARTIAL_RESOURCE_LIST Descriptor;
	PCONFIGURATION_COMPONENT Component;
	PCONFIGURATION_COMPONENT_DATA CurrentEntry;
	PUCHAR DataPointer;
	CM_EISA_SLOT_INFORMATION EmptySlot = { EISA_EMPTY_SLOT, 0, 0, 0, 0, 0, 0, 0 };

	RootEntry->ConfigurationData = NULL;
	RootEntry->ComponentEntry.ConfigurationDataLength = 0;

	if (RootEntry->Child) {
		DataSize = sizeof(CM_PARTIAL_RESOURCE_LIST);
		CurrentEntry = RootEntry->Child;

		while (CurrentEntry) {
			Component = &CurrentEntry->ComponentEntry;
			if (CurrentEntry->ConfigurationData) {
				if (Component->Key > NextSlot) {
					DataSize += (Component->Key - NextSlot) * sizeof(CM_EISA_SLOT_INFORMATION);
				}
				DataSize += Component->ConfigurationDataLength + 1 - CONFIGURATION_DATA_HEADER_SIZE;
				NextSlot = Component->Key + 1;
			}
			CurrentEntry = CurrentEntry->Sibling;
		}

		DataPointer = BlAllocateHeap(DataSize);
		if (DataPointer == NULL) {
			return ENOMEM;
		}
		RootEntry->ConfigurationData = DataPointer;
		RootEntry->ComponentEntry.ConfigurationDataLength = DataSize;

		Descriptor = (PCM_PARTIAL_RESOURCE_LIST)DataPointer;
		Descriptor->Version = 0;
		Descriptor->Revision = 0;
		Descriptor->Count = 1;
		Descriptor->PartialDescriptors[0].Type = CmResourceTypeDeviceSpecific;
		Descriptor->PartialDescriptors[0].ShareDisposition = 0;
		Descriptor->PartialDescriptors[0].Flags = 0;
		Descriptor->PartialDescriptors[0].u.DeviceSpecificData.Reserved1 = 0;
		Descriptor->PartialDescriptors[0].u.DeviceSpecificData.Reserved2 = 0;
		Descriptor->PartialDescriptors[0].u.DeviceSpecificData.DataSize =
			DataSize - sizeof(CM_PARTIAL_RESOURCE_LIST);

		CurrentEntry = RootEntry->Child;
		DataPointer += sizeof(CM_PARTIAL_RESOURCE_LIST);
		NextSlot = 0;

		while (CurrentEntry) {
			Component = &CurrentEntry->ComponentEntry;
			if (CurrentEntry->ConfigurationData) {
				if (Component->Key > NextSlot) {
					for (i = NextSlot; i < CurrentEntry->ComponentEntry.Key; i++) {
						*(PCM_EISA_SLOT_INFORMATION)DataPointer = EmptySlot;
						DataPointer += sizeof(CM_EISA_SLOT_INFORMATION);
					}
				}

				*DataPointer++ = 0;
				RtlMoveMemory(
					DataPointer,
					(PUCHAR)CurrentEntry->ConfigurationData + CONFIGURATION_DATA_HEADER_SIZE,
					Component->ConfigurationDataLength - CONFIGURATION_DATA_HEADER_SIZE);
				DataPointer += Component->ConfigurationDataLength - CONFIGURATION_DATA_HEADER_SIZE;
				NextSlot = Component->Key + 1;
			}
			CurrentEntry = CurrentEntry->Sibling;
		}
	}
	return ESUCCESS;
}

static ARC_STATUS
BlPpcMemoryInitialize(
	VOID
	)
{
	ARC_STATUS Status;
	ULONG HighestKseg0Page;
	ULONG TotalPages;
	ULONG ContiguousLowMemoryPages;
	ULONG HighPage;
	PLIST_ENTRY NextEntry;
	PMEMORY_ALLOCATION_DESCRIPTOR NextDescriptor;
	PMEMORY_ALLOCATION_DESCRIPTOR PreviousDescriptor;
	PMEMORY_ALLOCATION_DESCRIPTOR NewDescriptor;
	ULONG Kseg0Length;
	ULONG Kseg0Pages;
	ULONG Kseg0PagesAdded;
	PCHAR EnvironmentVariable;

	TotalPages = 0;
	ContiguousLowMemoryPages = 0;

	for (NextEntry = BlLoaderBlock->MemoryDescriptorListHead.Flink;
		 NextEntry != &BlLoaderBlock->MemoryDescriptorListHead;
		 NextEntry = NextEntry->Flink) {
		NextDescriptor = CONTAINING_RECORD(NextEntry,
										   MEMORY_ALLOCATION_DESCRIPTOR,
										   ListEntry);
		TotalPages += NextDescriptor->PageCount;
		if (NextDescriptor->BasePage == ContiguousLowMemoryPages) {
			ContiguousLowMemoryPages += NextDescriptor->PageCount;
		}
	}

	// Default to unpaged BAT0 kernel on Mac99; allow PAGEKERNEL=TRUE override.
	EnvironmentVariable = ArcGetEnvironmentVariable("PAGEKERNEL");
	if (EnvironmentVariable != NULL) {
		PageKernel = (BOOLEAN)(_stricmp(EnvironmentVariable, "FALSE") != 0);
	} else {
		PageKernel = FALSE;
	}

	if (PageKernel) {
		Kseg0Pages = 256 * MBpages;
	} else {
		ULONG MaxBatPages = MIN(ContiguousLowMemoryPages,
								PAGES(BlLoaderBlock->u.Ppc.MaximumBlockLength));
		// Largest power of 2 <= MaxBatPages so BAT0 never maps past real RAM.
		Kseg0Pages = PAGES(BlLoaderBlock->u.Ppc.MinimumBlockLength);
		while ((Kseg0Pages << 1) <= MaxBatPages) {
			Kseg0Pages <<= 1;
		}
	}

	// Keep all subsequent loader allocations within KSEG0 (< 256 MB).
	if (BlUsableLimit > Kseg0Pages) {
		BlUsableLimit = Kseg0Pages;
	}

	// Convert Firmware-marked LoadedProgram blocks above 8 MB (and below Kseg0Pages) to Free.
	NextEntry = BlLoaderBlock->MemoryDescriptorListHead.Flink;
	while (NextEntry != &BlLoaderBlock->MemoryDescriptorListHead) {
		NextDescriptor = CONTAINING_RECORD(NextEntry,
										   MEMORY_ALLOCATION_DESCRIPTOR,
										   ListEntry);

		if (NextDescriptor->BasePage >= Kseg0Pages) {
			break;
		}

		if ((NextDescriptor->MemoryType == LoaderLoadedProgram) &&
			(NextDescriptor->BasePage >= 8 * MBpages)) {

			if ((NextDescriptor->BasePage + NextDescriptor->PageCount) <= Kseg0Pages) {
				NextDescriptor->MemoryType = LoaderFree;
				BlRemoveDescriptor(NextDescriptor);
				BlInsertDescriptor(NextDescriptor);
			} else {
				Kseg0PagesAdded = Kseg0Pages - NextDescriptor->BasePage;
				PreviousDescriptor = CONTAINING_RECORD(NextDescriptor->ListEntry.Blink,
													   MEMORY_ALLOCATION_DESCRIPTOR,
													   ListEntry);
				if ((&PreviousDescriptor->ListEntry != &BlLoaderBlock->MemoryDescriptorListHead) &&
					(PreviousDescriptor->MemoryType == LoaderFree) &&
					((PreviousDescriptor->BasePage + PreviousDescriptor->PageCount) ==
						NextDescriptor->BasePage)) {
					PreviousDescriptor->PageCount += Kseg0PagesAdded;
					NextDescriptor->BasePage += Kseg0PagesAdded;
					NextDescriptor->PageCount -= Kseg0PagesAdded;
				} else {
					NewDescriptor = BlAllocateHeap(sizeof(MEMORY_ALLOCATION_DESCRIPTOR));
					if (NewDescriptor != NULL) {
						NewDescriptor->MemoryType = LoaderFree;
						NewDescriptor->BasePage = NextDescriptor->BasePage;
						NewDescriptor->PageCount = Kseg0PagesAdded;
						NextDescriptor->BasePage += Kseg0PagesAdded;
						NextDescriptor->PageCount -= Kseg0PagesAdded;
						BlInsertDescriptor(NewDescriptor);
					}
				}
			}
		}

		NextEntry = NextEntry->Flink;
	}

	if (BlLoaderBlock->u.Ppc.HashedPageTableSize != 0) {
		EnvironmentVariable = ArcGetEnvironmentVariable("HPTSIZE");
		if (EnvironmentVariable != NULL) {
			ULONG NewHptSize = 0;
			PCHAR p = EnvironmentVariable;

			while ((*p >= '0') && (*p <= '9')) {
				NewHptSize = (NewHptSize * 10) + (*p - '0');
				p++;
			}
			if ((*p == 'k') || (*p == 'K')) {
				NewHptSize *= KB;
				p++;
			} else if ((*p == 'm') || (*p == 'M')) {
				NewHptSize *= MB;
				p++;
			}
			if ((*p == 0) &&
				((NewHptSize & (NewHptSize - 1)) == 0) &&
				(NewHptSize >= 64 * KB) && (NewHptSize <= 32 * MB)) {
				BlLoaderBlock->u.Ppc.HashedPageTableSize = PAGES(NewHptSize);
			}
		}
	}

	Status = AllocateKseg0Blocks(&HighestKseg0Page);
	if (Status != ESUCCESS) {
		return Status;
	}

	if (PageKernel) {
		Kseg0Pages = PAGES(BlLoaderBlock->u.Ppc.MinimumBlockLength);
		while (Kseg0Pages < PAGES(BlLoaderBlock->u.Ppc.FirstLevelDcacheSize)) {
			Kseg0Pages <<= 1;
		}
		while (Kseg0Pages < HighestKseg0Page) {
			Kseg0Pages <<= 1;
		}
		Kseg0Length = BYTES(Kseg0Pages);
		BlLoaderBlock->u.Ppc.Kseg0Top = AddressFromPage(Kseg0Pages);

		if (Kseg0Length > BlLoaderBlock->u.Ppc.MaximumBlockLength) {
			return ENOMEM;
		}
		if (ContiguousLowMemoryPages < Kseg0Pages) {
			return ENOMEM;
		}

		NextEntry = BlLoaderBlock->MemoryDescriptorListHead.Flink;
		while (NextEntry != &BlLoaderBlock->MemoryDescriptorListHead) {
			NextDescriptor = CONTAINING_RECORD(NextEntry,
											   MEMORY_ALLOCATION_DESCRIPTOR,
											   ListEntry);
			if (NextDescriptor->BasePage >= Kseg0Pages) {
				break;
			}
			if (NextDescriptor->MemoryType == LoaderFree) {
				HighPage = NextDescriptor->BasePage + NextDescriptor->PageCount;
				HighPage = MIN(HighPage, Kseg0Pages);
				BlGenerateDescriptor(NextDescriptor,
									 LoaderFirmwareTemporary,
									 NextDescriptor->BasePage,
									 HighPage - NextDescriptor->BasePage);
			}
			NextEntry = NextEntry->Flink;
		}
	}

	return ESUCCESS;
}

ARC_STATUS
BlPpcInitialize(
	VOID
	)
{
	ULONG ProcessorId;
	ULONG ProcessorRev;
	ULONG MinBat;
	ULONG MaxBat;
	ULONG HptSize;
	ULONG DcacheSize;
	ULONG DcacheFill;
	ULONG IcacheSize;
	ULONG IcacheFill;
	ULONG TlbSets;

	BlQueryImplementationAndRevision(&ProcessorId, &ProcessorRev);

	switch (ProcessorId) {
	case 1: // 601
		MinBat = 128 * KB;
		MaxBat = 8 * MB;
		HptSize = 64 * KB;
		DcacheSize = 32 * KB;
		DcacheFill = 64;
		IcacheSize = 32 * KB;
		IcacheFill = 64;
		TlbSets = 128;
		break;
	case 3: // 603
		MinBat = 128 * KB;
		MaxBat = 256 * MB;
		HptSize = 0;
		DcacheSize = 8 * KB;
		DcacheFill = 32;
		IcacheSize = 8 * KB;
		IcacheFill = 32;
		TlbSets = 32;
		break;
	case 4: // 604
		MinBat = 128 * KB;
		MaxBat = 256 * MB;
		HptSize = 64 * KB;
		DcacheSize = 16 * KB;
		DcacheFill = 32;
		IcacheSize = 16 * KB;
		IcacheFill = 32;
		TlbSets = 64;
		break;
	case 6: // 603+
	case 7: // 603++
		MinBat = 128 * KB;
		MaxBat = 256 * MB;
		HptSize = 0;
		DcacheSize = 16 * KB;
		DcacheFill = 32;
		IcacheSize = 16 * KB;
		IcacheFill = 32;
		TlbSets = 32;
		break;
	case 20: // 620+
		MinBat = 128 * KB;
		MaxBat = 256 * MB;
		HptSize = 256 * KB;
		DcacheSize = 32 * KB;
		DcacheFill = 64;
		IcacheSize = 32 * KB;
		IcacheFill = 64;
		TlbSets = 64;
		break;
	case 8:      // 750 (G3)
	case 9:      // 604+
	case 0x000C: // 7400 (G4 Sawtooth)
	case 0x800C: // 7410 (G4)
	case 0x8000: // 7450
	case 0x8001: // 7455
	case 0x8002: // 7457
	case 0x8003: // 7447A
	case 0x8004: // 7448
	default:
		// Safe G3/G4/604+ defaults; never panic on newer Mac99 PVRs.
		MinBat = 128 * KB;
		MaxBat = 256 * MB;
		HptSize = 64 * KB;
		DcacheSize = 32 * KB;
		DcacheFill = 32;
		IcacheSize = 32 * KB;
		IcacheFill = 32;
		TlbSets = 64;
		break;
	}

	BlLoaderBlock->u.Ppc.MinimumBlockLength = MinBat;
	BlLoaderBlock->u.Ppc.MaximumBlockLength = MaxBat;
	BlLoaderBlock->u.Ppc.HashedPageTableSize = PAGES(HptSize);
	BlLoaderBlock->u.Ppc.FirstLevelDcacheSize = DcacheSize;
	BlLoaderBlock->u.Ppc.FirstLevelDcacheFillSize = DcacheFill;
	BlLoaderBlock->u.Ppc.FirstLevelIcacheSize = IcacheSize;
	BlLoaderBlock->u.Ppc.FirstLevelIcacheFillSize = IcacheFill;
	BlLoaderBlock->u.Ppc.NumberCongruenceClasses = (USHORT)TlbSets;
	BlLoaderBlock->u.Ppc.MajorVersion = 2;
	BlLoaderBlock->u.Ppc.MinorVersion = 0;

	return BlPpcMemoryInitialize();
}
