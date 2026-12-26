#!/usr/bin/env python3
"""Build Windows XP SP1 PowerPC boot/system drivers (ramdisk, fastfat, wmilib, kbdclass, mouclass, macusb, macide)."""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
import subprocess
import sys
from pathlib import Path

DRV_DIR = Path(__file__).resolve().parent
HARNESS_DIR = DRV_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
MACINTOSH_DIR = Path("/home/lucy/Code/random-bs/maciNTosh")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"
WINDMC = "x86_64-w64-mingw32-windmc"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

DRV_INC = DRV_DIR / "inc"
DRV_SRC = DRV_DIR / "src"
DRV_OBJ = DRV_DIR / "obj"

COMMON_C_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
	"-DLANGUAGE_C",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Werror=jump-seh-finally",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-implicit-int",
	"-Wno-return-type",
	"-Wno-microsoft-enum-forward-reference",
	"-Wno-visibility",
	"-Wno-gnu-folding-constant",
	"-Wno-comment",
	"-Wno-dangling-else",
	"-Wno-invalid-token-paste",
	"-Wno-multichar",
]

RAMDISK_SOURCES = [
	"ioctl.c",
	"pnp.c",
	"ramdisk.c",
	"readwrite.c",
	"scsi.c",
	"utils.c",
]

FASTFAT_SOURCES = [
	"acchksup.c",
	"allocsup.c",
	"cachesup.c",
	"cleanup.c",
	"close.c",
	"create.c",
	"devctrl.c",
	"deviosup.c",
	"dirctrl.c",
	"dirsup.c",
	"dumpsup.c",
	"ea.c",
	"easup.c",
	"fatdata.c",
	"fatinit.c",
	"fileinfo.c",
	"filobsup.c",
	"flush.c",
	"fsctrl.c",
	"fspdisp.c",
	"lockctrl.c",
	"namesup.c",
	"pnp.c",
	"read.c",
	"resrcsup.c",
	"shutdown.c",
	"strucsup.c",
	"splaysup.c",
	"timesup.c",
	"verfysup.c",
	"volinfo.c",
	"workque.c",
	"write.c",
]

FASTFAT_HEADER_ALIASES = {
	"FatProcs.h": "fatprocs.h",
	"Fat.h": "fat.h",
	"Lfn.h": "lfn.h",
	"FatStruc.h": "fatstruc.h",
	"FatData.h": "fatdata.h",
}

MACUSB_SOURCES = [
	"entry.c",
	"ohci.c",
	"usb.c",
	"keyboard.c",
	"mouse.c",
	"ramdisk.c",
	"usbms.c",
	"tree.c",
]

PPC_NTIFS_BLOCK = """
#if defined(_PPC_)

typedef ULONG PFN_COUNT;
typedef LONG SPFN_NUMBER, *PSPFN_NUMBER;
typedef ULONG PFN_NUMBER, *PPFN_NUMBER;

#define PAGE_SIZE 0x1000
#define PAGE_SHIFT 12L
#define ALLOC_PRAGMA 1
#define ALLOC_DATA_PRAGMA 1
#define FLUSH_MULTIPLE_MAXIMUM 48

#define PASSIVE_LEVEL 0
#define LOW_LEVEL 0
#define APC_LEVEL 1
#define DISPATCH_LEVEL 2
#define PROFILE_LEVEL 27
#define CLOCK1_LEVEL 28
#define CLOCK2_LEVEL 28
#define CLOCK_LEVEL 28
#define IPI_LEVEL 29
#define POWER_LEVEL 30
#define HIGH_LEVEL 31
#define SYNCH_LEVEL (IPI_LEVEL - 1)

#define MM_HIGHEST_USER_ADDRESS (PVOID)0x7FFEFFFF
#define MM_USER_PROBE_ADDRESS 0x7FFF0000
#define MM_LOWEST_USER_ADDRESS (PVOID)0x00010000
#define MM_SYSTEM_RANGE_START (PVOID)0x80000000
#define MM_LOWEST_SYSTEM_ADDRESS (PVOID)0x80000000

#define MmGetProcedureAddress(Address) (*((PVOID *)(Address)))
#define MmLockPagableCodeSection(Address) MmLockPagableDataSection(*((PVOID *)(Address)))

#define KIPCR 0xffffd000
#define KIPCR2 0xffffe000
#define KI_USER_SHARED_DATA KIPCR2
#define SharedUserData ((KUSER_SHARED_DATA * const)KIPCR2)

// PcNumber = 0x506 in generated ksppc.h (KPCR.Number is CCHAR).
#define KeGetCurrentProcessorNumber() ((ULONG)(*(volatile CCHAR * const)(KIPCR + 0x506)))

NTHALAPI VOID KeLowerIrql(IN KIRQL NewIrql);
NTHALAPI VOID KeRaiseIrql(IN KIRQL NewIrql, OUT PKIRQL OldIrql);
NTKERNELAPI KIRQL KfRaiseIrql(IN KIRQL NewIrql);
NTKERNELAPI KIRQL KeRaiseIrqlToDpcLevel(VOID);
NTKERNELAPI KIRQL KeRaiseIrqlToSynchLevel(VOID);
NTKERNELAPI KIRQL KeGetCurrentIrql(VOID);
NTKERNELAPI struct _KTHREAD *KeGetCurrentThread(VOID);
NTKERNELAPI VOID KeFlushIoBuffers(IN PMDL Mdl, IN BOOLEAN ReadOperation, IN BOOLEAN DmaOperation);

#define KfLowerIrql(a) KeLowerIrql(a)

#define ExAcquireSpinLock(Lock, OldIrql) KeAcquireSpinLock((Lock), (OldIrql))
#define ExReleaseSpinLock(Lock, OldIrql) KeReleaseSpinLock((Lock), (OldIrql))
#define ExAcquireSpinLockAtDpcLevel(Lock) KeAcquireSpinLockAtDpcLevel(Lock)
#define ExReleaseSpinLockFromDpcLevel(Lock) KeReleaseSpinLockFromDpcLevel(Lock)

NTKERNELAPI LONG InterlockedIncrement(IN LONG volatile *Addend);
NTKERNELAPI LONG InterlockedDecrement(IN LONG volatile *Addend);
NTKERNELAPI LONG InterlockedExchange(IN OUT LONG volatile *Target, IN LONG Value);
NTKERNELAPI LONG InterlockedExchangeAdd(IN OUT LONG volatile *Addend, IN LONG Value);
NTKERNELAPI LONG InterlockedCompareExchange(IN OUT LONG volatile *Destination, IN LONG Exchange, IN LONG Comperand);

#define InterlockedExchangePointer(Target, Value) \\
	((PVOID)InterlockedExchange((LONG volatile *)(Target), (LONG)(Value)))
#define InterlockedCompareExchangePointer(Destination, Exchange, Comperand) \\
	((PVOID)InterlockedCompareExchange((LONG volatile *)(Destination), (LONG)(Exchange), (LONG)(Comperand)))

#define KeQueryTickCount(CurrentCount) { \\
	volatile PKSYSTEM_TIME _TickCount = *((volatile PKSYSTEM_TIME *)(&KeTickCount)); \\
	do { \\
		(CurrentCount)->HighPart = _TickCount->High1Time; \\
		(CurrentCount)->LowPart = _TickCount->LowPart; \\
	} while ((CurrentCount)->HighPart != _TickCount->High2Time); \\
}

#define READ_REGISTER_UCHAR(x)  (*(volatile UCHAR * const)(x))
#define READ_REGISTER_USHORT(x) (*(volatile USHORT * const)(x))
#define READ_REGISTER_ULONG(x)  (*(volatile ULONG * const)(x))
#define WRITE_REGISTER_UCHAR(x, y)  do { *(volatile UCHAR * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_REGISTER_USHORT(x, y) do { *(volatile USHORT * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_REGISTER_ULONG(x, y)  do { *(volatile ULONG * const)(x) = (y); KeFlushWriteBuffer(); } while (0)

#define READ_PORT_UCHAR(x)  (*(volatile UCHAR * const)(x))
#define READ_PORT_USHORT(x) (*(volatile USHORT * const)(x))
#define READ_PORT_ULONG(x)  (*(volatile ULONG * const)(x))
#define WRITE_PORT_UCHAR(x, y)  do { *(volatile UCHAR * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_PORT_USHORT(x, y) do { *(volatile USHORT * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_PORT_ULONG(x, y)  do { *(volatile ULONG * const)(x) = (y); KeFlushWriteBuffer(); } while (0)

#endif // defined(_PPC_)
"""


def replace_once(text: str, old: str, new: str, label: str) -> str:
	count = text.count(old)
	if count != 1:
		raise RuntimeError(f"{label}: expected 1 match, got {count}")
	return text.replace(old, new, 1)


def is_stale(out_path: Path, inputs: list[Path]) -> bool:
	if not out_path.exists() or out_path.stat().st_size == 0:
		return True
	out_mtime = out_path.stat().st_mtime
	return any(p.exists() and p.stat().st_mtime > out_mtime for p in inputs)


def prepare_overlays() -> None:
	DRV_INC.mkdir(parents=True, exist_ok=True)
	(DRV_INC / "fastfat").mkdir(parents=True, exist_ok=True)
	(DRV_SRC / "ramdisk").mkdir(parents=True, exist_ok=True)
	(DRV_SRC / "fastfat").mkdir(parents=True, exist_ok=True)
	(DRV_SRC / "kbdclass").mkdir(parents=True, exist_ok=True)
	(DRV_SRC / "mouclass").mkdir(parents=True, exist_ok=True)
	(DRV_SRC / "macusb").mkdir(parents=True, exist_ok=True)

	# Case-sensitive header aliases for fastfat without touching out/src.
	fat_src_dir = SRC_DIR / "base/fs/fastfat"
	for alias, target in FASTFAT_HEADER_ALIASES.items():
		link = DRV_INC / "fastfat" / alias
		want = fat_src_dir / target
		if link.is_symlink():
			if link.resolve() == want.resolve():
				continue
			link.unlink()
		elif link.exists():
			link.unlink()
		link.symlink_to(want)

	# Generate PPC-enabled ntifs.h inside drivers/inc/.
	ntifs_src = XP_ROOT / "public/ifskit/inc/ntifs.h"
	ntifs_dst = DRV_INC / "ntifs.h"
	if is_stale(ntifs_dst, [ntifs_src, Path(__file__)]):
		t = ntifs_src.read_text(errors="replace")
		t = replace_once(
			t,
			"#endif // _IA64_\n",
			"#endif // _IA64_\n\n#if defined(_PPC_)\n#include <ntppc.h>\n#endif\n",
			"ntifs.h ntppc.h",
		)
		t = replace_once(t, "    (PRTL_SPLAY_LINKS)(Links)->Parent \\", "    ((Links)->Parent) \\", "ntifs.h RtlParent")
		t = replace_once(t, "    (PRTL_SPLAY_LINKS)(Links)->LeftChild \\", "    ((Links)->LeftChild) \\", "ntifs.h RtlLeftChild")
		t = replace_once(t, "    (PRTL_SPLAY_LINKS)(Links)->RightChild \\", "    ((Links)->RightChild) \\", "ntifs.h RtlRightChild")
		t = replace_once(
			t,
			"#if defined(_X86_) || defined(_IA64_)\n\nDECLSPEC_DEPRECATED_DDK         // Use native __int64 math\nNTSYSAPI\nLARGE_INTEGER\nNTAPI\nRtlExtendedMagicDivide",
			"#if defined(_X86_) || defined(_IA64_) || defined(_PPC_)\n\nDECLSPEC_DEPRECATED_DDK         // Use native __int64 math\nNTSYSAPI\nLARGE_INTEGER\nNTAPI\nRtlExtendedMagicDivide",
			"ntifs.h RtlExtendedMagicDivide",
		)
		t = replace_once(
			t,
			"#endif // defined(_IA64_)\n",
			"#endif // defined(_IA64_)\n" + PPC_NTIFS_BLOCK,
			"ntifs.h PPC block",
		)
		t = replace_once(
			t,
			"#elif defined(_AMD64_)\n\n//\n// These function are defined in amd64.h for the AMD64 platform.\n//\n\n#else\n\n#error \"no target architecture\"",
			"#elif defined(_AMD64_) || defined(_PPC_)\n\n// Defined in arch block.\n\n#else\n\n#error \"no target architecture\"",
			"ntifs.h IRQL",
		)
		t = replace_once(
			t,
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_AMD64_)\n\nNTKERNELAPI\nVOID\nFASTCALL\nExAcquireFastMutex",
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_AMD64_) || defined(_PPC_)\n\nNTKERNELAPI\nVOID\nFASTCALL\nExAcquireFastMutex",
			"ntifs.h FastMutex",
		)
		t = replace_once(
			t,
			"#if defined(_WIN64)\n\n#define ExInterlockedPopEntrySList(Head, Lock)",
			"#if defined(_WIN64) || defined(_PPC_)\n\n#define ExInterlockedPopEntrySList(Head, Lock)",
			"ntifs.h SList",
		)
		t = replace_once(
			t,
			"#if defined(_ALPHA_) || defined(_IA64_)         \n                                                \nDECLSPEC_DEPRECATED_DDK                 // Use GetDmaRequirement\nNTHALAPI\nULONG\nHalGetDmaAlignmentRequirement",
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_PPC_)\n                                                \nDECLSPEC_DEPRECATED_DDK                 // Use GetDmaRequirement\nNTHALAPI\nULONG\nHalGetDmaAlignmentRequirement",
			"ntifs.h HalGetDmaAlignmentRequirement",
		)
		ntifs_dst.write_text(t)

	# Generate PPC-enabled ntddk.h + wdm.h wrapper inside drivers/inc/.
	ntddk_src = XP_ROOT / "public/ddk/inc/ntddk.h"
	ntddk_dst = DRV_INC / "ntddk.h"
	if is_stale(ntddk_dst, [ntddk_src, Path(__file__)]):
		t = ntddk_src.read_text(errors="replace")
		t = replace_once(
			t,
			"#endif // _IA64_\n",
			"#endif // _IA64_\n\n#if defined(_PPC_)\n#include <ntppc.h>\n#endif\n",
			"ntddk.h ntppc.h",
		)
		t = replace_once(
			t,
			"#if defined(_X86_) || defined(_IA64_)\n\nDECLSPEC_DEPRECATED_DDK         // Use native __int64 math\nNTSYSAPI\nLARGE_INTEGER\nNTAPI\nRtlExtendedMagicDivide",
			"#if defined(_X86_) || defined(_IA64_) || defined(_PPC_)\n\nDECLSPEC_DEPRECATED_DDK         // Use native __int64 math\nNTSYSAPI\nLARGE_INTEGER\nNTAPI\nRtlExtendedMagicDivide",
			"ntddk.h RtlExtendedMagicDivide",
		)
		t = replace_once(
			t,
			"#endif // defined(_IA64_)\n",
			"#endif // defined(_IA64_)\n" + PPC_NTIFS_BLOCK,
			"ntddk.h PPC block",
		)
		t = replace_once(
			t,
			"#elif defined(_AMD64_)\n\n//\n// These function are defined in amd64.h for the AMD64 platform.\n//\n\n#else\n\n#error \"no target architecture\"",
			"#elif defined(_AMD64_) || defined(_PPC_)\n\n// Defined in arch block.\n\n#else\n\n#error \"no target architecture\"",
			"ntddk.h IRQL",
		)
		t = replace_once(
			t,
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_AMD64_)\n\nNTKERNELAPI\nVOID\nFASTCALL\nExAcquireFastMutex",
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_AMD64_) || defined(_PPC_)\n\nNTKERNELAPI\nVOID\nFASTCALL\nExAcquireFastMutex",
			"ntddk.h FastMutex",
		)
		t = replace_once(
			t,
			"#if defined(_WIN64)\n\n#define ExInterlockedPopEntrySList(Head, Lock)",
			"#if defined(_WIN64) || defined(_PPC_)\n\n#define ExInterlockedPopEntrySList(Head, Lock)",
			"ntddk.h SList",
		)
		t = replace_once(
			t,
			"#if defined(_ALPHA_) || defined(_IA64_)         \n                                                \nDECLSPEC_DEPRECATED_DDK                 // Use GetDmaRequirement\nNTHALAPI\nULONG\nHalGetDmaAlignmentRequirement",
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_PPC_)\n                                                \nDECLSPEC_DEPRECATED_DDK                 // Use GetDmaRequirement\nNTHALAPI\nULONG\nHalGetDmaAlignmentRequirement",
			"ntddk.h HalGetDmaAlignmentRequirement",
		)
		ntddk_dst.write_text(t)

	wdm_dst = DRV_INC / "wdm.h"
	if is_stale(wdm_dst, [Path(__file__)]):
		wdm_dst.write_text("#ifndef _WDMDDK_\n#define _WDMDDK_\n#include <ntddk.h>\n#endif\n")

	# Local 1-line pointer-subtraction signedness fix for ramdisk.c (PUCHAR - PCHAR).
	ramdisk_c_src = SRC_DIR / "drivers/storage/ramdisk/ramdisk.c"
	ramdisk_c_dst = DRV_SRC / "ramdisk/ramdisk.c"
	if is_stale(ramdisk_c_dst, [ramdisk_c_src, Path(__file__)]):
		t = ramdisk_c_src.read_text(errors="replace")
		t = replace_once(
			t,
			"originalDataBufferOffset = (ULONG)(originalDataBuffer -\n                                            (PCHAR)MmGetMdlVirtualAddress( irp->MdlAddress ));",
			"originalDataBufferOffset = (ULONG)(originalDataBuffer -\n                                            (PUCHAR)MmGetMdlVirtualAddress( irp->MdlAddress ));",
			"ramdisk.c PUCHAR subtraction",
		)
		ramdisk_c_dst.write_text(t)

	# Local 1-line lvalue-cast fix for fastfat/allocsup.c (FatBuffer is PUSHORT).
	allocsup_src = SRC_DIR / "base/fs/fastfat/allocsup.c"
	allocsup_dst = DRV_SRC / "fastfat/allocsup.c"
	if is_stale(allocsup_dst, [allocsup_src, Path(__file__)]):
		t = allocsup_src.read_text(errors="replace")
		t = replace_once(
			t,
			"                    FatEntry = *((PULONG)FatBuffer)++;",
			"                    FatEntry = *(PULONG)FatBuffer;\n                    FatBuffer += 2;",
			"allocsup.c lvalue cast",
		)
		allocsup_dst.write_text(t)

	# Local fix for fastfat/dirctrl.c under -ftrivial-auto-var-init=zero:
	# FatQueryDirectory declared `VBO NextVbo;` inside `while (TRUE)`, relying
	# on MSVC leaving the stack slot intact across iterations so FatLocateDirent
	# can read `*ByteOffset` as IN/OUT when `*Bcb != NULL`. Clang zeroes it
	# every iteration, making FatLocateDirent advance `*Dirent` by CurrentVbo
	# instead of (CurrentVbo - prev_NextVbo) and scramble LFN enumeration.
	dirctrl_src = SRC_DIR / "base/fs/fastfat/dirctrl.c"
	dirctrl_dst = DRV_SRC / "fastfat/dirctrl.c"
	if is_stale(dirctrl_dst, [dirctrl_src, Path(__file__)]):
		t = dirctrl_src.read_text(errors="replace")
		t = replace_once(
			t,
			"    BOOLEAN InitialQuery;\n    VBO CurrentVbo;",
			"    BOOLEAN InitialQuery;\n    VBO CurrentVbo;\n    VBO NextVbo = 0;",
			"dirctrl.c hoist NextVbo",
		)
		t = replace_once(
			t,
			"        while ( TRUE ) {\n\n            VBO NextVbo;",
			"        while ( TRUE ) {\n",
			"dirctrl.c remove loop-local NextVbo",
		)
		dirctrl_dst.write_text(t)

	# Local fix for XP SP1 fastfat FatToggleMediaEjectDisable use-after-return
	# stack corruption: it passes Event=NULL + FatSpecialSyncCompletionRoutine
	# (which wakes the caller at APC_LEVEL before IopCompleteRequest runs) with
	# a stack-allocated Iosb, so the deferred IopCompleteRequest APC later writes
	# 8 bytes into the popped stack frame (clobbering KeWaitForSingleObject's
	# saved r30 in FatPerformDevIoCtrl on removable USB media).
	deviosup_src = SRC_DIR / "base/fs/fastfat/deviosup.c"
	deviosup_dst = DRV_SRC / "fastfat/deviosup.c"
	if is_stale(deviosup_dst, [deviosup_src, Path(__file__)]):
		t = deviosup_src.read_text(errors="replace")
		t = replace_once(
			t,
			"{\n    PKEVENT Event = (PKEVENT)Contxt;\n\n"
			"    DebugTrace(+1, Dbg, \"FatSpecialSyncCompletionRoutine, Context = %08lx\\n\", Contxt );\n\n"
			"    KeSetEvent( Event, 0, FALSE );\n\n"
			"    DebugTrace(-1, Dbg, \"FatSpecialSyncCompletionRoutine -> STATUS_SUCCESS\\n\", 0 );\n\n"
			"    UNREFERENCED_PARAMETER( DeviceObject );\n\n"
			"    return STATUS_SUCCESS;\n}",
			"{\n"
			"    struct { KEVENT Event; NTSTATUS Status; } *SyncCtx = Contxt;\n\n"
			"    SyncCtx->Status = Irp->IoStatus.Status;\n"
			"    KeSetEvent( &SyncCtx->Event, 0, FALSE );\n\n"
			"    UNREFERENCED_PARAMETER( DeviceObject );\n\n"
			"    return STATUS_SUCCESS;\n}",
			"deviosup.c FatSpecialSyncCompletionRoutine status capture",
		)
		t = replace_once(
			t,
			"    PIRP Irp;\n"
			"    KEVENT Event;\n"
			"    KIRQL SavedIrql;\n"
			"    NTSTATUS Status;\n"
			"    IO_STATUS_BLOCK Iosb;\n"
			"    PREVENT_MEDIA_REMOVAL Prevent;",
			"    PIRP Irp;\n"
			"    struct { KEVENT Event; NTSTATUS Status; } SyncCtx;\n"
			"    KIRQL SavedIrql;\n"
			"    NTSTATUS Status;\n"
			"    static IO_STATUS_BLOCK JunkIosb;\n"
			"    PREVENT_MEDIA_REMOVAL Prevent;",
			"deviosup.c FatToggleMediaEjectDisable static junk IOSB",
		)
		t = replace_once(
			t,
			"    KeInitializeEvent( &Event, NotificationEvent, FALSE );\n\n"
			"    //\n"
			"    //  We build this IRP using a junk Iosb that will receive the final\n"
			"    //  completion status since we won't be around for it.\n"
			"    //\n\n"
			"    Irp = IoBuildDeviceIoControlRequest( IOCTL_DISK_MEDIA_REMOVAL,\n"
			"                                         Vcb->TargetDeviceObject,\n"
			"                                         &Prevent,\n"
			"                                         sizeof(PREVENT_MEDIA_REMOVAL),\n"
			"                                         NULL,\n"
			"                                         0,\n"
			"                                         FALSE,\n"
			"                                         NULL,\n"
			"                                         &Iosb );\n\n"
			"    if ( Irp != NULL ) {\n\n"
			"        //\n"
			"        //  Use our special completion routine which will remove the requirement that\n"
			"        //  the caller must be below APC level.  All it tells us is that the Irp got\n"
			"        //  back, but will not tell us if it was succesful or not.  We don't care,\n"
			"        //  and there is of course no fallback if the attempt to prevent removal\n"
			"        //  doesn't work for some mysterious reason.\n"
			"        //\n"
			"        //  Normally, all IO is done at passive level. However, MM needs to be able\n"
			"        //  to issue IO with fast mutexes locked down, which raises us to APC.  The\n"
			"        //  overlying IRP is set up to complete in yet another magical fashion even\n"
			"        //  though APCs are disabled, and any IRPage we do in these cases has to do\n"
			"        //  the same.  Marking media dirty (and toggling eject state) is one.\n"
			"        //\n\n"
			"        IoSetCompletionRoutine( Irp,\n"
			"                                FatSpecialSyncCompletionRoutine,\n"
			"                                &Event,\n"
			"                                TRUE,\n"
			"                                TRUE,\n"
			"                                TRUE );\n\n"
			"        Status = IoCallDriver( Vcb->TargetDeviceObject, Irp );\n\n"
			"        if (Status == STATUS_PENDING) {\n"
			"            \n"
			"            (VOID) KeWaitForSingleObject( &Event,\n"
			"                                          Executive,\n"
			"                                          KernelMode,\n"
			"                                          FALSE,\n"
			"                                          NULL );\n\n"
			"            Status = Iosb.Status;\n"
			"        }",
			"    SyncCtx.Status = STATUS_SUCCESS;\n"
			"    KeInitializeEvent( &SyncCtx.Event, NotificationEvent, FALSE );\n\n"
			"    Irp = IoBuildDeviceIoControlRequest( IOCTL_DISK_MEDIA_REMOVAL,\n"
			"                                         Vcb->TargetDeviceObject,\n"
			"                                         &Prevent,\n"
			"                                         sizeof(PREVENT_MEDIA_REMOVAL),\n"
			"                                         NULL,\n"
			"                                         0,\n"
			"                                         FALSE,\n"
			"                                         NULL,\n"
			"                                         &JunkIosb );\n\n"
			"    if ( Irp != NULL ) {\n\n"
			"        IoSetCompletionRoutine( Irp,\n"
			"                                FatSpecialSyncCompletionRoutine,\n"
			"                                &SyncCtx,\n"
			"                                TRUE,\n"
			"                                TRUE,\n"
			"                                TRUE );\n\n"
			"        Status = IoCallDriver( Vcb->TargetDeviceObject, Irp );\n\n"
			"        if (Status == STATUS_PENDING) {\n"
			"            \n"
			"            (VOID) KeWaitForSingleObject( &SyncCtx.Event,\n"
			"                                          Executive,\n"
			"                                          KernelMode,\n"
			"                                          FALSE,\n"
			"                                          NULL );\n\n"
			"            Status = SyncCtx.Status;\n"
			"        }",
			"deviosup.c FatToggleMediaEjectDisable wait and non-stack IOSB",
		)
		deviosup_dst.write_text(t)

	# Local prototype/lvalue-cast fixes for kbdclass.c and mouclass.c.
	kbd_c_src = XP_ROOT / "drivers/input/kbdclass/kbdclass.c"
	kbd_c_dst = DRV_SRC / "kbdclass/kbdclass.c"
	if is_stale(kbd_c_dst, [kbd_c_src, Path(__file__)]):
		t = kbd_c_src.read_text(errors="replace")
		t = replace_once(
			t,
			"NTSTATUS\nKeyboardCallAllPorts (\n   PDEVICE_OBJECT       Device,\n   PIRP                 Irp,\n   PKBD_CALL_ALL_PORTS  CallAll\n   )",
			"NTSTATUS\nKeyboardCallAllPorts (\n   PDEVICE_OBJECT       Device,\n   PIRP                 Irp,\n   PVOID                CallAllArg\n   )",
			"kbdclass KeyboardCallAllPorts sig",
		)
		t = replace_once(
			t,
			"{\n    PIO_STACK_LOCATION  nextSp;\n    NTSTATUS            status;\n    PDEVICE_EXTENSION   port;\n    BOOLEAN             firstTime;",
			"{\n    PKBD_CALL_ALL_PORTS CallAll = (PKBD_CALL_ALL_PORTS)CallAllArg;\n    PIO_STACK_LOCATION  nextSp;\n    NTSTATUS            status;\n    PDEVICE_EXTENSION   port;\n    BOOLEAN             firstTime;",
			"kbdclass KeyboardCallAllPorts body",
		)
		t = replace_once(
			t,
			"            (PNP_DEVICE_STATE) Irp->IoStatus.Information |=\n                PNP_DEVICE_NOT_DISABLEABLE;",
			"            Irp->IoStatus.Information |=\n                (ULONG_PTR)PNP_DEVICE_NOT_DISABLEABLE;",
			"kbdclass lvalue cast",
		)
		t = replace_once(
			t,
			"NTSTATUS\nKeyboardClassPlugPlayNotification(\n    IN PTARGET_DEVICE_REMOVAL_NOTIFICATION NotificationStructure,\n    IN PDEVICE_EXTENSION Port\n    )",
			"NTSTATUS\nKeyboardClassPlugPlayNotification(\n    IN PVOID NotificationStructureArg,\n    IN PDEVICE_EXTENSION Port\n    )",
			"kbdclass PlugPlayNotification sig",
		)
		t = replace_once(
			t,
			"{\n    NTSTATUS    status = STATUS_SUCCESS;\n    PVOID       notify = NULL;\n\n    PAGED_CODE ();\n\n    ASSERT (Globals.GrandMaster->Self == Port->TrueClassDevice);",
			"{\n    PTARGET_DEVICE_REMOVAL_NOTIFICATION NotificationStructure = (PTARGET_DEVICE_REMOVAL_NOTIFICATION)NotificationStructureArg;\n    NTSTATUS    status = STATUS_SUCCESS;\n    PVOID       notify = NULL;\n\n    PAGED_CODE ();\n\n    ASSERT (Globals.GrandMaster->Self == Port->TrueClassDevice);",
			"kbdclass PlugPlayNotification body",
		)
		t = replace_once(
			t,
			"VOID\nKeyboardClassPoRequestComplete (\n    IN PDEVICE_OBJECT DeviceObject,\n    IN UCHAR MinorFunction,\n    IN POWER_STATE D_PowerState,\n    IN PIRP S_Irp, // The S irp that caused us to request the power.\n    IN PIO_STATUS_BLOCK IoStatus\n    )\n{\n    PDEVICE_EXTENSION   data;\n    PKEYBOARD_WORK_ITEM_DATA    itemData;",
			"VOID\nKeyboardClassPoRequestComplete (\n    IN PDEVICE_OBJECT DeviceObject,\n    IN UCHAR MinorFunction,\n    IN POWER_STATE D_PowerState,\n    IN PVOID S_IrpArg, // The S irp that caused us to request the power.\n    IN PIO_STATUS_BLOCK IoStatus\n    )\n{\n    PIRP S_Irp = (PIRP)S_IrpArg;\n    PDEVICE_EXTENSION   data;\n    PKEYBOARD_WORK_ITEM_DATA    itemData;",
			"kbdclass PoRequestComplete",
		)
		kbd_c_dst.write_text(t)

	mou_c_src = XP_ROOT / "drivers/input/mouclass/mouclass.c"
	mou_c_dst = DRV_SRC / "mouclass/mouclass.c"
	if is_stale(mou_c_dst, [mou_c_src, Path(__file__)]):
		t = mou_c_src.read_text(errors="replace")
		t = replace_once(
			t,
			"NTSTATUS\nMouseClassPlugPlayNotification(\n    IN PTARGET_DEVICE_REMOVAL_NOTIFICATION NotificationStructure,\n    IN PDEVICE_EXTENSION Port\n    )",
			"NTSTATUS\nMouseClassPlugPlayNotification(\n    IN PVOID NotificationStructureArg,\n    IN PDEVICE_EXTENSION Port\n    )",
			"mouclass PlugPlayNotification sig",
		)
		t = replace_once(
			t,
			"{\n    NTSTATUS    status = STATUS_SUCCESS;\n    PVOID       notify = NULL;\n\n    PAGED_CODE ();\n\n    ASSERT (Globals.GrandMaster->Self == Port->TrueClassDevice);",
			"{\n    PTARGET_DEVICE_REMOVAL_NOTIFICATION NotificationStructure = (PTARGET_DEVICE_REMOVAL_NOTIFICATION)NotificationStructureArg;\n    NTSTATUS    status = STATUS_SUCCESS;\n    PVOID       notify = NULL;\n\n    PAGED_CODE ();\n\n    ASSERT (Globals.GrandMaster->Self == Port->TrueClassDevice);",
			"mouclass PlugPlayNotification body",
		)
		t = replace_once(
			t,
			"VOID\nMouseClassPoRequestComplete (\n    IN PDEVICE_OBJECT DeviceObject,\n    IN UCHAR MinorFunction,\n    IN POWER_STATE D_PowerState,\n    IN PIRP S_Irp, // The S irp that caused us to request the power.\n    IN PIO_STATUS_BLOCK IoStatus\n    )\n{\n    PDEVICE_EXTENSION   data;\n    PMOUSE_WORK_ITEM_DATA   itemData;",
			"VOID\nMouseClassPoRequestComplete (\n    IN PDEVICE_OBJECT DeviceObject,\n    IN UCHAR MinorFunction,\n    IN POWER_STATE D_PowerState,\n    IN PVOID S_IrpArg, // The S irp that caused us to request the power.\n    IN PIO_STATUS_BLOCK IoStatus\n    )\n{\n    PIRP S_Irp = (PIRP)S_IrpArg;\n    PDEVICE_EXTENSION   data;\n    PMOUSE_WORK_ITEM_DATA   itemData;",
			"mouclass PoRequestComplete",
		)
		mou_c_dst.write_text(t)

	# XP overlay for macusb/usbms.c: expose boot-time USB disks immediately for
	# direct USB boot (IopCreateArcNames) and add XP disk/storage/volume IOCTLs.
	usbms_src = MACINTOSH_DIR / "macusbdrv/source/usbms.c"
	usbms_dst = DRV_SRC / "macusb/usbms.c"
	if is_stale(usbms_dst, [usbms_src, Path(__file__)]):
		t = usbms_src.read_text(errors="replace")
		t = replace_once(
			t,
			"#include <ntdddisk.h>\n#include <ntddcdrm.h>",
			"#include <ntdddisk.h>\n#include <ntddstor.h>\n#include <ntddvol.h>\n#include <ntddcdrm.h>",
			"usbms.c XP storage/volume headers",
		)
		t = replace_once(
			t,
			"        case IOCTL_DISK_CHECK_VERIFY:\n        case IOCTL_CDROM_CHECK_VERIFY:",
			"        case IOCTL_DISK_CHECK_VERIFY:\n        case IOCTL_STORAGE_CHECK_VERIFY:\n        case IOCTL_STORAGE_CHECK_VERIFY2:\n        case IOCTL_CDROM_CHECK_VERIFY:",
			"usbms.c storage check verify",
		)
		t = replace_once(
			t,
			"        case IOCTL_DISK_GET_DRIVE_GEOMETRY:\n        case IOCTL_DISK_GET_MEDIA_TYPES:\n        case IOCTL_CDROM_GET_DRIVE_GEOMETRY:",
			"        case IOCTL_DISK_GET_DRIVE_GEOMETRY:\n        case IOCTL_DISK_GET_MEDIA_TYPES:\n        case IOCTL_STORAGE_GET_MEDIA_TYPES:\n        case IOCTL_CDROM_GET_DRIVE_GEOMETRY:",
			"usbms.c storage media types",
		)
		t = replace_once(
			t,
			"        case IOCTL_DISK_VERIFY:\n            status = STATUS_SUCCESS;\n            break;",
			"        case IOCTL_DISK_VERIFY:\n        case IOCTL_VOLUME_ONLINE:\n            status = STATUS_SUCCESS;\n            break;\n\n"
			"        case IOCTL_DISK_GET_DRIVE_GEOMETRY_EX:\n"
			"            if (outLen < FIELD_OFFSET(DISK_GEOMETRY_EX, Data)) {\n"
			"                status = STATUS_BUFFER_TOO_SMALL;\n"
			"            } else {\n"
			"                PDISK_GEOMETRY_EX gex = (PDISK_GEOMETRY_EX)Irp->AssociatedIrp.SystemBuffer;\n"
			"                ULONG spt = disk->IsCdRom ? 32u : 63u;\n"
			"                ULONG heads = disk->IsCdRom ? 64u : 16u;\n"
			"                ULONG cyls = disk->SectorCount / (spt * heads);\n"
			"                if (cyls == 0) cyls = 1;\n"
			"                RtlZeroMemory(gex, FIELD_OFFSET(DISK_GEOMETRY_EX, Data));\n"
			"                gex->Geometry.MediaType = RemovableMedia;\n"
			"                gex->Geometry.BytesPerSector = disk->SectorSize;\n"
			"                gex->Geometry.SectorsPerTrack = spt;\n"
			"                gex->Geometry.TracksPerCylinder = heads;\n"
			"                gex->Geometry.Cylinders.QuadPart = cyls;\n"
			"                gex->DiskSize.QuadPart = (LONGLONG)((ULONGLONG)disk->SectorCount << disk->SectorShift);\n"
			"                info = FIELD_OFFSET(DISK_GEOMETRY_EX, Data);\n"
			"                status = STATUS_SUCCESS;\n"
			"            }\n"
			"            break;\n\n"
			"        case IOCTL_DISK_GET_LENGTH_INFO:\n"
			"            if (outLen < sizeof(GET_LENGTH_INFORMATION)) {\n"
			"                status = STATUS_BUFFER_TOO_SMALL;\n"
			"            } else {\n"
			"                PGET_LENGTH_INFORMATION li = (PGET_LENGTH_INFORMATION)Irp->AssociatedIrp.SystemBuffer;\n"
			"                li->Length.QuadPart = (part != NULL)\n"
			"                    ? part->PartitionLength.QuadPart\n"
			"                    : (LONGLONG)((ULONGLONG)disk->SectorCount << disk->SectorShift);\n"
			"                info = sizeof(GET_LENGTH_INFORMATION);\n"
			"                status = STATUS_SUCCESS;\n"
			"            }\n"
			"            break;\n\n"
			"        case IOCTL_DISK_GET_PARTITION_INFO_EX:\n"
			"            if (disk->IsCdRom) {\n"
			"                status = STATUS_INVALID_DEVICE_REQUEST;\n"
			"            } else if (outLen < sizeof(PARTITION_INFORMATION_EX)) {\n"
			"                status = STATUS_BUFFER_TOO_SMALL;\n"
			"            } else {\n"
			"                PPARTITION_INFORMATION_EX pix = (PPARTITION_INFORMATION_EX)Irp->AssociatedIrp.SystemBuffer;\n"
			"                RtlZeroMemory(pix, sizeof(*pix));\n"
			"                pix->PartitionStyle = PARTITION_STYLE_MBR;\n"
			"                if (part != NULL) {\n"
			"                    pix->StartingOffset = part->StartingOffset;\n"
			"                    pix->PartitionLength = part->PartitionLength;\n"
			"                    pix->PartitionNumber = part->PartitionNumber;\n"
			"                    pix->Mbr.PartitionType = part->PartitionType;\n"
			"                    pix->Mbr.RecognizedPartition = part->RecognizedPartition;\n"
			"                    pix->Mbr.HiddenSectors = part->HiddenSectors;\n"
			"                } else {\n"
			"                    pix->StartingOffset.QuadPart = 0;\n"
			"                    pix->PartitionLength.QuadPart = (LONGLONG)((ULONGLONG)disk->SectorCount << disk->SectorShift);\n"
			"                    pix->PartitionNumber = 0;\n"
			"                }\n"
			"                info = sizeof(PARTITION_INFORMATION_EX);\n"
			"                status = STATUS_SUCCESS;\n"
			"            }\n"
			"            break;\n\n"
			"        case IOCTL_STORAGE_GET_DEVICE_NUMBER:\n"
			"            if (outLen < sizeof(STORAGE_DEVICE_NUMBER)) {\n"
			"                status = STATUS_BUFFER_TOO_SMALL;\n"
			"            } else {\n"
			"                PSTORAGE_DEVICE_NUMBER sdn = (PSTORAGE_DEVICE_NUMBER)Irp->AssociatedIrp.SystemBuffer;\n"
			"                sdn->DeviceType = disk->IsCdRom ? FILE_DEVICE_CD_ROM : FILE_DEVICE_DISK;\n"
			"                sdn->DeviceNumber = disk->DiskNumber;\n"
			"                sdn->PartitionNumber = (part != NULL) ? part->PartitionNumber : 0u;\n"
			"                info = sizeof(STORAGE_DEVICE_NUMBER);\n"
			"                status = STATUS_SUCCESS;\n"
			"            }\n"
			"            break;\n\n"
			"        case IOCTL_VOLUME_GET_GPT_ATTRIBUTES:\n"
			"            if (outLen < sizeof(VOLUME_GET_GPT_ATTRIBUTES_INFORMATION)) {\n"
			"                status = STATUS_BUFFER_TOO_SMALL;\n"
			"            } else {\n"
			"                PVOLUME_GET_GPT_ATTRIBUTES_INFORMATION ga =\n"
			"                    (PVOLUME_GET_GPT_ATTRIBUTES_INFORMATION)Irp->AssociatedIrp.SystemBuffer;\n"
			"                ga->GptAttributes = 0;\n"
			"                info = sizeof(VOLUME_GET_GPT_ATTRIBUTES_INFORMATION);\n"
			"                status = STATUS_SUCCESS;\n"
			"            }\n"
			"            break;",
			"usbms.c XP disk/storage/volume IOCTLs",
		)
		t = replace_once(
			t,
			"    if (!s_BootScanComplete && RamdiskDeviceObject == NULL) {",
			"    if (FALSE && !s_BootScanComplete && RamdiskDeviceObject == NULL) {",
			"usbms.c expose boot USB disks immediately for XP direct USB boot",
		)
		usbms_dst.write_text(t)


def driver_include_flags(extra: list[Path]) -> list[str]:
	dirs = [
		DRV_INC,
		GEN_DIR / "inc",
		GEN_DIR / "bugcodes",
		GEN_DIR / "ntiologc",
		*extra,
		SRC_DIR / "base/inc",
		SRC_DIR / "public/internal/base/inc",
		XP_ROOT / "public/internal/drivers/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc/wdm",
	]
	return [f"-I{d}" for d in dirs]


def compile_c(src: Path, obj: Path, extra_flags: list[str], force: bool = False) -> tuple[Path, int, str]:
	obj.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(obj, [src, DRV_INC / "ntdef.h", DRV_INC / "ntifs.h"]):
		return obj, 0, ""
	cmd = [str(CLANG), *COMMON_C_FLAGS, *extra_flags, "-c", str(src), "-o", str(obj)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	return obj, res.returncode, res.stderr


def compile_rc(rc_in: Path, res_out: Path, extra_inc: list[Path], force: bool = False) -> None:
	res_out.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(res_out, [rc_in]):
		return
	inc_dirs = [
		*extra_inc,
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
	]
	cmd = [
		str(LLVM_RC),
		"/C",
		"1252",
		*[f"/I{d}" for d in inc_dirs],
		"/D_PPC_=1",
		"/DPPC=1",
		"/DWINNT=1",
		"/U_WIN64",
		f"/FO{res_out}",
		str(rc_in),
	]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.returncode != 0:
		raise RuntimeError(f"llvm-rc failed for {rc_in}:\n{res.stdout}\n{res.stderr}")


def compile_mc(mc_in: Path, out_dir: Path, force: bool = False) -> Path:
	out_dir.mkdir(parents=True, exist_ok=True)
	hdr = out_dir / f"{mc_in.stem}.h"
	if not force and not is_stale(hdr, [mc_in]):
		return out_dir
	cmd = [WINDMC, "-U", "-h", str(out_dir), "-r", str(out_dir), str(mc_in)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.returncode != 0:
		raise RuntimeError(f"windmc failed for {mc_in}:\n{res.stdout}\n{res.stderr}")
	return out_dir


def link_driver(
	out_sys: Path,
	objs: list[Path],
	libs: list[Path],
	extra_link: list[str] | None = None,
) -> None:
	# Default SectionAlignment = 0x1000; never pass /align:0x20 on .sys drivers.
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/entry:DriverEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/base:0x10000",
		"/section:INIT,erd",
		*(extra_link or []),
		f"/out:{out_sys}",
		*[str(o) for o in objs],
		*[str(l) for l in libs],
	]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout, end="")
	if res.stderr:
		print(res.stderr, end="", file=sys.stderr)
	if res.returncode != 0:
		raise RuntimeError(f"lld-link failed for {out_sys.name} (rc={res.returncode})")
	print(f"[link] OK {out_sys} ({out_sys.stat().st_size:,} bytes)")


def read_exports(pe_path: Path) -> set[str]:
	res = subprocess.run([str(LLVM_READOBJ), "--coff-exports", str(pe_path)], text=True, capture_output=True, check=True)
	exports: set[str] = set()
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name: "):
			exports.add(s[6:].strip())
	return exports


def verify_driver(sys_path: Path, export_tables: dict[str, set[str]]) -> None:
	res = subprocess.run(
		[str(LLVM_READOBJ), "--file-headers", "--sections", "--coff-imports", str(sys_path)],
		text=True,
		capture_output=True,
		check=True,
	)
	text = res.stdout
	for needle in (
		"Machine: IMAGE_FILE_MACHINE_POWERPC (0x1F0)",
		"SectionAlignment: 4096",
		"Subsystem: IMAGE_SUBSYSTEM_NATIVE",
	):
		if needle not in text:
			raise RuntimeError(f"{sys_path.name}: missing expected PE header field {needle!r}")

	imports: dict[str, list[str]] = {}
	cur_dll: str | None = None
	for line in text.splitlines():
		s = line.strip()
		if s.startswith("Name: ") and s.lower().endswith((".exe", ".dll", ".sys")):
			cur_dll = s[6:].strip()
			imports.setdefault(cur_dll, [])
		elif s.startswith("Symbol: ") and cur_dll is not None:
			sym = s[8:].split(" (", 1)[0].strip()
			imports[cur_dll].append(sym)

	missing: list[str] = []
	total = 0
	for dll, syms in imports.items():
		total += len(syms)
		key = dll.lower()
		if key not in export_tables:
			missing.append(f"{dll}: unknown module")
			continue
		known = export_tables[key]
		for sym in syms:
			if sym not in known:
				missing.append(f"{dll}!{sym}")
	if missing:
		raise RuntimeError(f"{sys_path.name}: missing exports in target binaries:\n  " + "\n  ".join(missing))
	summary = ", ".join(f"{dll} ({len(syms)})" for dll, syms in imports.items())
	print(f"[verify] OK {sys_path.name}: PPC/4096/NATIVE, {total} imports verified -> {summary}")


def build_one(
	name: str,
	sources: list[Path],
	rc_path: Path,
	extra_flags: list[str],
	extra_rc_inc: list[Path],
	intrin_obj: Path,
	force: bool,
	extra_libs: list[Path] | None = None,
	extra_link: list[str] | None = None,
) -> Path:
	obj_dir = DRV_OBJ / name
	jobs = [(src, obj_dir / f"{src.stem}.obj") for src in sources]
	failed = False
	with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
		futs = [pool.submit(compile_c, src, obj, extra_flags, force) for src, obj in jobs]
		for fut in futs:
			obj, rc, err = fut.result()
			if rc != 0:
				print(f"[{name}] FAILED {obj.stem}.c:\n{err}", file=sys.stderr)
				failed = True
	if failed:
		raise RuntimeError(f"{name}: compilation failed")

	res_obj = obj_dir / f"{rc_path.stem}.res"
	compile_rc(rc_path, res_obj, extra_rc_inc, force=force)

	out_sys = OUT_DIR / f"{name}.sys"
	objs = [obj for _, obj in jobs] + [intrin_obj, res_obj]
	libs = [LIB_DIR / "ntoskrnl.lib", LIB_DIR / "hal.lib", *(extra_libs or []), LIB_DIR / "libcntpr.lib"]
	link_driver(out_sys, objs, libs, extra_link=extra_link)
	return out_sys


def main() -> int:
	all_targets = ["ramdisk", "fastfat", "wmilib", "kbdclass", "mouclass", "macusb", "macide", "macsnd"]
	parser = argparse.ArgumentParser(description="Build XP SP1 PPC boot/system drivers")
	parser.add_argument("--force", action="store_true", help="Recompile all objects")
	parser.add_argument("targets", nargs="*", choices=all_targets, help="Drivers to build (default: all)")
	args = parser.parse_args()
	targets = args.targets or all_targets

	prepare_overlays()

	intrin_obj = DRV_OBJ / "ppc_intrinsics.obj"
	_, rc, err = compile_c(DRV_DIR / "ppc_intrinsics.c", intrin_obj, [], force=args.force)
	if rc != 0:
		print(f"[intrin] FAILED ppc_intrinsics.c:\n{err}", file=sys.stderr)
		return 1

	built: list[Path] = []

	if "ramdisk" in targets:
		ram_dir = SRC_DIR / "drivers/storage/ramdisk"
		ram_srcs = [
			(DRV_SRC / "ramdisk/ramdisk.c") if f == "ramdisk.c" else (ram_dir / f)
			for f in RAMDISK_SOURCES
		]
		ram_flags = driver_include_flags([ram_dir])
		built.append(build_one("ramdisk", ram_srcs, ram_dir / "ramdisk.rc", ram_flags, [ram_dir], intrin_obj, args.force))

	if "fastfat" in targets:
		fat_dir = SRC_DIR / "base/fs/fastfat"
		fat_overlays = {"allocsup.c", "deviosup.c", "dirctrl.c"}
		fat_srcs = [
			(DRV_SRC / "fastfat" / f) if f in fat_overlays else (fat_dir / f)
			for f in FASTFAT_SOURCES
		]
		fat_flags = ["-D_NTDRIVER_"] + driver_include_flags([DRV_INC / "fastfat", fat_dir])
		built.append(build_one("fastfat", fat_srcs, fat_dir / "fastfat.rc", fat_flags, [fat_dir], intrin_obj, args.force))

	if "wmilib" in targets or (("kbdclass" in targets or "mouclass" in targets) and not (LIB_DIR / "wmilib.lib").exists()):
		wmi_dir = XP_ROOT / "drivers/wmilib"
		wmi_def = DRV_OBJ / "wmilib/wmilib.def"
		wmi_def.parent.mkdir(parents=True, exist_ok=True)
		wmi_def.write_text("LIBRARY WMILIB.SYS\nEXPORTS\n    WmiSystemControl\n    WmiCompleteRequest\n    WmiFireEvent\n")
		wmi_flags = ["-D_NTDRIVER_"] + driver_include_flags([wmi_dir])
		built.append(
			build_one(
				"wmilib",
				[wmi_dir / "wmilib.c"],
				wmi_dir / "wmilib.rc",
				wmi_flags,
				[wmi_dir],
				intrin_obj,
				args.force,
				extra_link=["/dll", f"/def:{wmi_def}", f"/implib:{LIB_DIR / 'wmilib.lib'}"],
			)
		)

	if "kbdclass" in targets:
		kbd_dir = XP_ROOT / "drivers/input/kbdclass"
		mc_dir = compile_mc(kbd_dir / "kbdlog.mc", DRV_OBJ / "kbdclass/mc", force=args.force)
		kbd_flags = ["-D_NTDRIVER_"] + driver_include_flags([mc_dir, kbd_dir])
		built.append(
			build_one(
				"kbdclass",
				[DRV_SRC / "kbdclass/kbdclass.c"],
				kbd_dir / "kbdclass.rc",
				kbd_flags,
				[mc_dir, kbd_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "wmilib.lib"],
			)
		)

	if "mouclass" in targets:
		mou_dir = XP_ROOT / "drivers/input/mouclass"
		mc_dir = compile_mc(mou_dir / "moulog.mc", DRV_OBJ / "mouclass/mc", force=args.force)
		mou_flags = ["-D_NTDRIVER_"] + driver_include_flags([mc_dir, mou_dir])
		built.append(
			build_one(
				"mouclass",
				[DRV_SRC / "mouclass/mouclass.c"],
				mou_dir / "mouclass.rc",
				mou_flags,
				[mc_dir, mou_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "wmilib.lib"],
			)
		)

	if "macusb" in targets:
		usb_dir = MACINTOSH_DIR / "macusbdrv/source"
		usb_srcs = [
			(DRV_SRC / "macusb/usbms.c") if f == "usbms.c" else (usb_dir / f)
			for f in MACUSB_SOURCES
		]
		usb_flags = ["-D_NTDRIVER_"] + driver_include_flags([usb_dir, MACINTOSH_DIR / "inc"])
		built.append(
			build_one(
				"macusb",
				usb_srcs,
				usb_dir / "macusb.rc",
				usb_flags,
				[usb_dir],
				intrin_obj,
				args.force,
			)
		)

	if "macide" in targets:
		ide_dir = DRV_DIR / "macide"
		ide_flags = ["-D_NTDRIVER_"] + driver_include_flags([ide_dir, MACINTOSH_DIR / "inc"])
		built.append(
			build_one(
				"macide",
				[ide_dir / "macide.c"],
				ide_dir / "macide.rc",
				ide_flags,
				[ide_dir],
				intrin_obj,
				args.force,
			)
		)

	if "macsnd" in targets:
		snd_dir = MACINTOSH_DIR / "macsnddrv/sys"
		snd_srcs = [snd_dir / f for f in ("entry.c", "hw.c", "stream.c")]
		snd_flags = ["-D_NTDRIVER_"] + driver_include_flags([snd_dir, MACINTOSH_DIR / "macsnddrv/inc", MACINTOSH_DIR / "inc"])
		built.append(
			build_one(
				"macsnd",
				snd_srcs,
				snd_dir / "macsnd_sys.rc",
				snd_flags,
				[snd_dir, MACINTOSH_DIR / "macsnddrv/inc"],
				intrin_obj,
				args.force,
			)
		)

	export_tables = {
		"ntoskrnl.exe": read_exports(OUT_DIR / "ntkrnlmp.exe"),
		"hal.dll": read_exports(OUT_DIR / "hal.dll"),
	}
	if (OUT_DIR / "wmilib.sys").exists():
		export_tables["wmilib.sys"] = read_exports(OUT_DIR / "wmilib.sys")
	for sys_path in built:
		verify_driver(sys_path, export_tables)
	return 0


if __name__ == "__main__":
	sys.exit(main())
