#!/usr/bin/env python3
"""Repeatable Clang/LLVM + Ninja build script for XP SP1 PowerPC osloader.exe."""

from __future__ import annotations

import argparse
import os
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

OSLOADER_DIR = Path(__file__).resolve().parent
HARNESS_DIR = OSLOADER_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_KERNEL_DIR = OUT_DIR / "gen"
KERNEL_LIB_DIR = OUT_DIR / "lib"

INC_DIR = OSLOADER_DIR / "inc"
PPC_DIR = OSLOADER_DIR / "ppc"
OVERLAY_DIR = OSLOADER_DIR / "overlay"
GEN_DIR = OSLOADER_DIR / "gen"
OBJ_DIR = OSLOADER_DIR / "obj"
LIB_DIR = OSLOADER_DIR / "lib"

COMMON_C_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
	"-fno-builtin",
	"-O2",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_NTSYSTEM_",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
	"-DLANGUAGE_C",
	"-D_WANT_MACHINE_IDENTIFICATION",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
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
]

COMMON_ASM_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-D_NTSDK",
	"-DDEVL=1",
	"-D_NTSYSTEM_",
	"-DWINNT=1",
	"-D_WIN32_WINNT=0x0501",
	"-DPPC=1",
	"-D_PPC_=1",
	"-fdollars-in-identifiers",
	"-x",
	"assembler-with-cpp",
]


def run(cmd: list[str], cwd: Path | None = None, check: bool = True) -> subprocess.CompletedProcess[str]:
	return subprocess.run(cmd, cwd=cwd, text=True, capture_output=True, check=check)


def is_stale(outputs: list[Path], inputs: list[Path]) -> bool:
	if not all(p.exists() and p.stat().st_size > 0 for p in outputs):
		return True
	oldest_out = min(p.stat().st_mtime for p in outputs)
	return any(p.exists() and p.stat().st_mtime > oldest_out for p in inputs)


def replace_once(text: str, old: str, new: str, label: str) -> str:
	if old not in text:
		raise RuntimeError(f"Expected snippet not found for {label}: {old!r}")
	if text.count(old) != 1:
		raise RuntimeError(f"Snippet matched {text.count(old)} times for {label}: {old!r}")
	return text.replace(old, new, 1)


def write_overlay(src_path: Path, dst_name: str, transform) -> Path:
	OVERLAY_DIR.mkdir(parents=True, exist_ok=True)
	dst_path = OVERLAY_DIR / dst_name
	original = src_path.read_text(errors="replace")
	updated = transform(original)
	if updated == original:
		raise RuntimeError(f"Overlay transform made no changes to {dst_name}")
	if not dst_path.exists() or dst_path.read_text(errors="replace") != updated:
		dst_path.write_text(updated)
	return dst_path


def generate_overlays() -> dict[str, Path]:
	overlays: dict[str, Path] = {}

	# 1. osloader.c: enable BlMemoryInitialize + BlPpcInitialize, add milestone traces, allow missing OEM font.
	def patch_osloader(t: str) -> str:
		t = replace_once(
			t,
			"    BlShowProgressBar = FALSE;\n    BlStartTime = ArcGetRelativeTime();\n",
			"    BlShowProgressBar = FALSE;\n    BlStartTime = ArcGetRelativeTime();\n"
			"    BlPpcTrace(\"[osloader] entry argc=%lu argv0=%s\\r\\n\", Argc, (Argc && Argv[0]) ? Argv[0] : \"<null>\");\n",
			"osloader.c entry trace",
		)
		t = replace_once(
			t,
			"    Status = BlInitStdio(Argc, Argv);\n    if (Status != ESUCCESS) {\n        return Status;\n    }\n",
			"#if defined(_PPC_)\n"
			"    BOOLEAN AutoDirectPrompt = FALSE;\n"
			"    static CHAR AutoPartBuf[208];\n"
			"    static CHAR AutoExtraOpts[256];\n"
			"    static CHAR SynthLoadPart[260];\n"
			"    static CHAR SynthOptions[320];\n"
			"    if (Argc >= 1 && Argv[0] != NULL &&\n"
			"        BlGetArgumentValue(Argc, Argv, \"osloadpartition\") == NULL &&\n"
			"        BlGetArgumentValue(Argc, Argv, \"osloadfilename\") == NULL) {\n"
			"        static CHAR SynthOsLoader[280];\n"
			"        static CHAR SynthSysPart[260];\n"
			"        static CHAR SynthConIn[128];\n"
			"        static CHAR SynthConOut[128];\n"
			"        static CHAR *SynthArgv[8];\n"
			"        PCHAR slash = strchr(Argv[0], '\\\\');\n"
			"        if (slash != NULL) {\n"
			"            ULONG partLen = (ULONG)(slash - Argv[0]);\n"
			"            if (partLen > 0 && partLen < 200) {\n"
			"                CHAR probePath[260];\n"
			"                ULONG probeFid = 0;\n"
			"                BOOLEAN directBoot = FALSE;\n"
			"                PCHAR envConIn, envConOut;\n"
			"                ULONG extraIdx;\n"
			"                RtlCopyMemory(AutoPartBuf, Argv[0], partLen);\n"
			"                AutoPartBuf[partLen] = '\\0';\n"
			"                AutoExtraOpts[0] = '\\0';\n"
			"                sprintf(probePath, \"%s\\\\WINDOWS\\\\system32\\\\ntoskrnl.exe\", AutoPartBuf);\n"
			"                if (ArcOpen(probePath, ArcOpenReadOnly, &probeFid) == ESUCCESS) {\n"
			"                    ArcClose(probeFid);\n"
			"                    directBoot = TRUE;\n"
			"                }\n"
			"                for (extraIdx = 1; extraIdx < Argc; extraIdx++) {\n"
			"                    if (Argv[extraIdx] != NULL &&\n"
			"                        strlen(AutoExtraOpts) + strlen(Argv[extraIdx]) + 2 < sizeof(AutoExtraOpts)) {\n"
			"                        if (AutoExtraOpts[0] != '\\0') {\n"
			"                            strcat(AutoExtraOpts, \" \");\n"
			"                        }\n"
			"                        strcat(AutoExtraOpts, Argv[extraIdx]);\n"
			"                    }\n"
			"                }\n"
			"                sprintf(SynthOsLoader, \"OSLOADER=%s\", Argv[0]);\n"
			"                sprintf(SynthSysPart, \"SYSTEMPARTITION=%s\", AutoPartBuf);\n"
			"                if (directBoot) {\n"
			"                    sprintf(SynthLoadPart, \"OSLOADPARTITION=%s\", AutoPartBuf);\n"
			"                    sprintf(SynthOptions, \"OSLOADOPTIONS=%s\", AutoExtraOpts);\n"
			"                    AutoDirectPrompt = TRUE;\n"
			"                } else {\n"
			"                    strcpy(SynthLoadPart, \"OSLOADPARTITION=ramdisk(0)\");\n"
			"                    if (AutoExtraOpts[0] != '\\0') {\n"
			"                        sprintf(SynthOptions, \"OSLOADOPTIONS=/RDPATH=%s\\\\xp.img %s\", AutoPartBuf, AutoExtraOpts);\n"
			"                    } else {\n"
			"                        sprintf(SynthOptions, \"OSLOADOPTIONS=/RDPATH=%s\\\\xp.img\", AutoPartBuf);\n"
			"                    }\n"
			"                }\n"
			"                envConIn = ArcGetEnvironmentVariable(\"CONSOLEIN\");\n"
			"                sprintf(SynthConIn, \"CONSOLEIN=%s\", envConIn ? envConIn : \"multi(1)keyboard(0)\");\n"
			"                envConOut = ArcGetEnvironmentVariable(\"CONSOLEOUT\");\n"
			"                sprintf(SynthConOut, \"CONSOLEOUT=%s\", envConOut ? envConOut : \"multi(0)video(0)monitor(0)\");\n"
			"                SynthArgv[0] = Argv[0];\n"
			"                SynthArgv[1] = SynthOsLoader;\n"
			"                SynthArgv[2] = SynthSysPart;\n"
			"                SynthArgv[3] = SynthLoadPart;\n"
			"                SynthArgv[4] = \"OSLOADFILENAME=\\\\WINDOWS\";\n"
			"                SynthArgv[5] = SynthOptions;\n"
			"                SynthArgv[6] = SynthConIn;\n"
			"                SynthArgv[7] = SynthConOut;\n"
			"                Argc = 8;\n"
			"                Argv = SynthArgv;\n"
			"                if (!directBoot) {\n"
			"                    BlPpcTrace(\"[osloader] auto-ramdisk: %s\\r\\n\", SynthOptions);\n"
			"                }\n"
			"            }\n"
			"        }\n"
			"    }\n"
			"#endif\n"
			"    Status = BlInitStdio(Argc, Argv);\n    if (Status != ESUCCESS) {\n"
			"        BlPpcTrace(\"[osloader] BlInitStdio failed status=%lu\\r\\n\", Status);\n"
			"        return Status;\n    }\n"
			"    BlPpcTrace(\"[osloader] stdio ok\\r\\n\");\n"
			"#if defined(_PPC_)\n"
			"    if (AutoDirectPrompt) {\n"
			"        if (BlPpcChooseBootMode(AutoPartBuf)) {\n"
			"            strcpy(SynthLoadPart, \"OSLOADPARTITION=ramdisk(0)\");\n"
			"            if (AutoExtraOpts[0] != '\\0') {\n"
			"                sprintf(SynthOptions, \"OSLOADOPTIONS=/RDPATH=%s\\\\ %s\", AutoPartBuf, AutoExtraOpts);\n"
			"            } else {\n"
			"                sprintf(SynthOptions, \"OSLOADOPTIONS=/RDPATH=%s\\\\\", AutoPartBuf);\n"
			"            }\n"
			"            BlPpcTrace(\"[osloader] boot mode: ramdisk (%s)\\r\\n\", SynthOptions);\n"
			"        } else {\n"
			"            BlPpcTrace(\"[osloader] boot mode: direct (%s)\\r\\n\", AutoPartBuf);\n"
			"        }\n"
			"    }\n"
			"#endif\n",
			"osloader.c Run-a-program auto-ramdisk + stdio trace",
		)
		t = replace_once(
			t,
			"#if 0 && !defined(_IA64_)\n",
			"#if defined(_PPC_)\n",
			"osloader.c enable BlMemoryInitialize",
		)
		t = replace_once(
			t,
			"    Status = BlMemoryInitialize();\n"
			"    if (Status != ESUCCESS) {\n"
			"        BlFatalError(LOAD_HW_MEM_CLASS,\n"
			"                     DIAG_BL_MEMORY_INIT,\n"
			"                     LOAD_HW_MEM_ACT);\n"
			"\n"
			"        goto LoadFailed;\n"
			"    }\n"
			"#endif\n",
			"    Status = BlMemoryInitialize();\n"
			"    if (Status != ESUCCESS) {\n"
			"        BlPpcTrace(\"[osloader] BlMemoryInitialize failed status=%lu\\r\\n\", Status);\n"
			"        BlFatalError(LOAD_HW_MEM_CLASS,\n"
			"                     DIAG_BL_MEMORY_INIT,\n"
			"                     LOAD_HW_MEM_ACT);\n"
			"\n"
			"        goto LoadFailed;\n"
			"    }\n"
			"    Status = BlPpcInitialize();\n"
			"    if (Status != ESUCCESS) {\n"
			"        BlPpcTrace(\"[osloader] BlPpcInitialize failed status=%lu\\r\\n\", Status);\n"
			"        BlFatalError(LOAD_HW_MEM_CLASS,\n"
			"                     DIAG_BL_MEMORY_INIT,\n"
			"                     LOAD_HW_MEM_ACT);\n"
			"\n"
			"        goto LoadFailed;\n"
			"    }\n"
			"    BlPpcTrace(\"[osloader] mem/ppc init ok hpt=%08lx pdr=%lx pcr=%lx/%lx usable=%lx\\r\\n\",\n"
			"               BlLoaderBlock->u.Ppc.HashedPageTable,\n"
			"               BlLoaderBlock->u.Ppc.PdrPage,\n"
			"               BlLoaderBlock->u.Ppc.PcrPage,\n"
			"               BlLoaderBlock->u.Ppc.PcrPage2,\n"
			"               BlUsableLimit);\n"
			"#endif\n",
			"osloader.c BlPpcInitialize + trace",
		)
		t = replace_once(
			t,
			"    Status = ArcOpen(LoadDevice, ArcOpenReadWrite, &LoadDeviceId);\n",
			"    BlPpcTrace(\"[osloader] loaddev=%s path=%s opts=%s\\r\\n\",\n"
			"               LoadDevice,\n"
			"               LoadFileName ? LoadFileName : \"<null>\",\n"
			"               LoadOptions ? LoadOptions : \"<null>\");\n"
			"    Status = ArcOpen(LoadDevice, ArcOpenReadWrite, &LoadDeviceId);\n",
			"osloader.c loaddev trace",
		)
		t = replace_once(
			t,
			"    NtHeaders = RtlImageNtHeader(SystemBase);\n"
			"    SystemEntry = (PTRANSFER_ROUTINE)((ULONG_PTR)SystemBase +\n"
			"                                NtHeaders->OptionalHeader.AddressOfEntryPoint);\n",
			"    NtHeaders = RtlImageNtHeader(SystemBase);\n"
			"    SystemEntry = (PTRANSFER_ROUTINE)((ULONG_PTR)SystemBase +\n"
			"                                NtHeaders->OptionalHeader.AddressOfEntryPoint);\n"
			"    BlPpcTrace(\"[osloader] images bound: krnl=%p entry=%p hal=%p kd=%p\\r\\n\",\n"
			"               SystemBase, SystemEntry, HalBase, KdDllLoadFailed ? NULL : KdDllBase);\n",
			"osloader.c images bound trace",
		)
		t = replace_once(
			t,
			"    Status = BlLoadBootDrivers(&LoadDevicePathSet,\n"
			"                               &BlLoaderBlock->BootDriverListHead,\n"
			"                               BadFileName);\n",
			"    BlPpcTrace(\"[osloader] SYSTEM hive + NLS loaded; loading boot drivers...\\r\\n\");\n"
			"    Status = BlLoadBootDrivers(&LoadDevicePathSet,\n"
			"                               &BlLoaderBlock->BootDriverListHead,\n"
			"                               BadFileName);\n",
			"osloader.c hive trace",
		)
		t = replace_once(
			t,
			"    //\n"
			"    // Transfer control to loaded image.\n"
			"    //\n"
			"\n"
			"    (SystemEntry)(BlLoaderBlock);\n",
			"    BlPpcTrace(\"[osloader] jumping to KiSystemStartup=%p lpb=%p kseg0top=%08lx pcr=%lx pdr=%lx hpt=%08lx\\r\\n\",\n"
			"               SystemEntry,\n"
			"               BlLoaderBlock,\n"
			"               BlLoaderBlock->u.Ppc.Kseg0Top,\n"
			"               BlLoaderBlock->u.Ppc.PcrPage,\n"
			"               BlLoaderBlock->u.Ppc.PdrPage,\n"
			"               BlLoaderBlock->u.Ppc.HashedPageTable);\n"
			"\n"
			"    (SystemEntry)(BlLoaderBlock);\n",
			"osloader.c transfer trace",
		)
		t = replace_once(
			t,
			"LoadFailed:\n",
			"LoadFailed:\n"
			"    BlPpcTrace(\"[osloader] LoadFailed status=%lu\\r\\n\", Status);\n",
			"osloader.c LoadFailed trace",
		)
		# Allow booting even if OemHalFont is not specified in a minimal SYSTEM hive.
		t = replace_once(
			t,
			"#ifdef i386\n\n    if (OemHalFont.Buffer == NULL) {\n        goto oktoskipfont;\n    }\n\n#endif",
			"#if defined(i386) || defined(_PPC_)\n\n    if (OemHalFont.Buffer == NULL) {\n        goto oktoskipfont;\n    }\n\n#endif",
			"osloader.c skip null OemHalFont",
		)
		t = replace_once(
			t,
			"#ifndef i386\n        goto HiveScanFailed;\n#endif",
			"#if !defined(i386) && !defined(_PPC_)\n        goto HiveScanFailed;\n#endif",
			"osloader.c tolerate missing OemHalFont",
		)
		t = replace_once(
			t,
			"#ifdef i386\noktoskipfont:\n#endif",
			"#if defined(i386) || defined(_PPC_)\noktoskipfont:\n#endif",
			"osloader.c oktoskipfont label",
		)
		return t

	overlays["osloader.c"] = write_overlay(SRC_DIR / "base/boot/bldr/osloader.c", "osloader.c", patch_osloader)

	# 2. blmemory.c: PPC KSEG0 (< 256 MB) bounds, NT4 PPC ProgramDescriptor/Stack/Heap init, no LoaderReserve.
	def patch_blmemory(t: str) -> str:
		t = replace_once(
			t,
			"#else\n\nULONG BlUsableBase = 0;\nULONG BlUsableLimit = 0xffffffff;\n\n#endif",
			"#elif defined(_PPC_)\n\nULONG BlUsableBase = 0;\nULONG BlUsableLimit = BL_PPC_MAX_KSEG0_PAGES;\n\n#else\n\nULONG BlUsableBase = 0;\nULONG BlUsableLimit = 0xffffffff;\n\n#endif",
			"blmemory.c PPC BlUsableLimit",
		)
		t = replace_once(
			t,
			"    PMEMORY_DESCRIPTOR HeapDescriptor;\n"
			"    PMEMORY_DESCRIPTOR MemoryDescriptor;\n",
			"    PMEMORY_DESCRIPTOR HeapDescriptor;\n"
			"    PMEMORY_DESCRIPTOR StackDescriptor = NULL;\n"
			"    PMEMORY_DESCRIPTOR MemoryDescriptor;\n",
			"blmemory.c StackDescriptor decl",
		)
		t = replace_once(
			t,
			"    ProgramDescriptor = NULL;\n"
			"    while ((ProgramDescriptor = ArcGetMemoryDescriptor(ProgramDescriptor)) != NULL) {\n"
			"        if (ProgramDescriptor->MemoryType == MemoryLoadedProgram) {\n"
			"            break;\n"
			"        }\n"
			"    }\n",
			"    ProgramDescriptor = NULL;\n"
			"    while ((ProgramDescriptor = ArcGetMemoryDescriptor(ProgramDescriptor)) != NULL) {\n"
			"        if (ProgramDescriptor->MemoryType == MemoryLoadedProgram) {\n"
			"#if defined(_PPC_)\n"
			"            if (ProgramDescriptor->BasePage < ((8 * 1024 * 1024) >> PAGE_SHIFT)) {\n"
			"                break;\n"
			"            }\n"
			"#else\n"
			"            break;\n"
			"#endif\n"
			"        }\n"
			"    }\n",
			"blmemory.c PPC ProgramDescriptor",
		)
		old_heap_pick = (
			"#ifndef EFI\n"
			"    //\n"
			"    // Find the memory descriptor that describes the allocation for the OS\n"
			"    // loader itself.\n"
			"    //\n"
			"\n"
			"    ProgramDescriptor = NULL;\n"
			"    while ((ProgramDescriptor = ArcGetMemoryDescriptor(ProgramDescriptor)) != NULL) {\n"
			"        if (ProgramDescriptor->MemoryType == MemoryLoadedProgram) {\n"
			"#if defined(_PPC_)\n"
			"            if (ProgramDescriptor->BasePage < ((8 * 1024 * 1024) >> PAGE_SHIFT)) {\n"
			"                break;\n"
			"            }\n"
			"#else\n"
			"            break;\n"
			"#endif\n"
			"        }\n"
			"    }\n"
			"\n"
			"    //\n"
			"    // If a loaded program memory descriptor was found, then it must be\n"
			"    // for the OS loader since that is the only program that can be loaded.\n"
			"    // If a loaded program memory descriptor was not found, then firmware\n"
			"    // is not functioning properly and an unsuccessful status is returned.\n"
			"    //\n"
			"\n"
			"    if (ProgramDescriptor == NULL) {\n"
			"        DBGTRACE( TEXT(\"Couldn't find ProgramDescriptor\\r\\n\"));\n"
			"        return ENOMEM;\n"
			"    }\n"
			"\n"
			"    //\n"
			"    // Find the free memory descriptor that is just below the loaded\n"
			"    // program in memory. There should be several megabytes of free\n"
			"    // memory just preceeding the OS loader.\n"
			"    //\n"
			"\n"
			"    StackPages = BL_STACK_PAGES;\n"
			"    HeapAndStackPages = BL_HEAP_PAGES + BL_STACK_PAGES;\n"
			"\n"
			"    HeapDescriptor = NULL;\n"
			"    while ((HeapDescriptor = ArcGetMemoryDescriptor(HeapDescriptor)) != NULL) {\n"
			"        if (((HeapDescriptor->MemoryType == MemoryFree) ||\n"
			"            (HeapDescriptor->MemoryType == MemoryFreeContiguous)) &&\n"
			"            ((HeapDescriptor->BasePage + HeapDescriptor->PageCount) ==\n"
			"                                                        ProgramDescriptor->BasePage)) {\n"
			"            break;\n"
			"        }\n"
			"    }\n"
			"#else\n"
			"    StackPages = BL_STACK_PAGES;\n"
			"    HeapAndStackPages = BL_HEAP_PAGES + BL_STACK_PAGES;\n"
			"    HeapDescriptor = NULL;\n"
			"#endif\n"
			"    //\n"
			"    // If a free memory descriptor was not found that describes the free\n"
			"    // memory just below the OS loader, or the memory descriptor is not\n"
			"    // large enough for the OS loader stack and heap, then try and find\n"
			"    // a suitable one.\n"
			"    //\n"
			"    if ((HeapDescriptor == NULL) ||\n"
			"        (HeapDescriptor->PageCount < (BL_HEAP_PAGES + BL_STACK_PAGES))) {\n"
			"\n"
			"        HeapDescriptor = NULL;\n"
			"        while ((HeapDescriptor = ArcGetMemoryDescriptor(HeapDescriptor)) != NULL) {\n"
			"#if defined(_IA64_)\n"
			"            //\n"
			"            // We only have enough TR's to map the region between 16 MB\n"
			"            // and 80 MB.  So we ignore anything that's not in that range\n"
			"            //\n"
			"            if ((HeapDescriptor->BasePage < _48MB) &&\n"
			"                (HeapDescriptor->BasePage >= _16MB)) {\n"
			"#endif            \n"
			"                if (((HeapDescriptor->MemoryType == MemoryFree) ||\n"
			"                    (HeapDescriptor->MemoryType == MemoryFreeContiguous)) &&\n"
			"                    (HeapDescriptor->PageCount >= (BL_HEAP_PAGES + BL_STACK_PAGES))) {\n"
			"                    break;\n"
			"                }\n"
			"#if defined(_IA64_)\n"
			"            }\n"
			"#endif\n"
			"        }\n"
			"    }\n"
			"\n"
			"    //\n"
			"    // A suitable descriptor could not be found, return an unsuccessful\n"
			"    // status.\n"
			"    //\n"
			"    if (HeapDescriptor == NULL) {\n"
			"        DBGTRACE( TEXT(\"Couldn't find HeapDescriptor\\r\\n\"));\n"
			"        return(ENOMEM);\n"
			"    }\n"
			"\n"
			"    StackBasePage = HeapDescriptor->BasePage + HeapDescriptor->PageCount - BL_STACK_PAGES;\n"
		)
		new_heap_pick = (
			"#if defined(_PPC_)\n"
			"    ProgramDescriptor = NULL;\n"
			"    while ((ProgramDescriptor = ArcGetMemoryDescriptor(ProgramDescriptor)) != NULL) {\n"
			"        if ((ProgramDescriptor->MemoryType == MemoryLoadedProgram) &&\n"
			"            (ProgramDescriptor->BasePage < ((8 * 1024 * 1024) >> PAGE_SHIFT))) {\n"
			"            break;\n"
			"        }\n"
			"    }\n"
			"    if (ProgramDescriptor == NULL) {\n"
			"        return ENOMEM;\n"
			"    }\n"
			"    {\n"
			"        ULONG ContigPages = 0;\n"
			"        ULONG MaxBatPages = (128 * 1024) >> PAGE_SHIFT;\n"
			"        MemoryDescriptor = NULL;\n"
			"        while ((MemoryDescriptor = ArcGetMemoryDescriptor(MemoryDescriptor)) != NULL) {\n"
			"            if (MemoryDescriptor->BasePage == ContigPages) {\n"
			"                ContigPages += MemoryDescriptor->PageCount;\n"
			"            }\n"
			"        }\n"
			"        if (ContigPages > BL_PPC_MAX_KSEG0_PAGES) {\n"
			"            ContigPages = BL_PPC_MAX_KSEG0_PAGES;\n"
			"        }\n"
			"        while ((MaxBatPages << 1) <= ContigPages) {\n"
			"            MaxBatPages <<= 1;\n"
			"        }\n"
			"        BlUsableLimit = MaxBatPages;\n"
			"    }\n"
			"    StackPages = 0;\n"
			"    HeapAndStackPages = BL_HEAP_PAGES;\n"
			"    StackBasePage = 0;\n"
			"    StackDescriptor = NULL;\n"
			"    while ((StackDescriptor = ArcGetMemoryDescriptor(StackDescriptor)) != NULL) {\n"
			"        if (((StackDescriptor->MemoryType == MemoryFree) ||\n"
			"            (StackDescriptor->MemoryType == MemoryFreeContiguous)) &&\n"
			"            ((StackDescriptor->BasePage + StackDescriptor->PageCount) == ProgramDescriptor->BasePage)) {\n"
			"            if (StackDescriptor->PageCount >= BL_STACK_PAGES) {\n"
			"                StackPages = BL_STACK_PAGES;\n"
			"                StackBasePage = StackDescriptor->BasePage + StackDescriptor->PageCount - StackPages;\n"
			"            }\n"
			"            break;\n"
			"        }\n"
			"    }\n"
			"    HeapDescriptor = NULL;\n"
			"    MemoryDescriptor = NULL;\n"
			"    while ((MemoryDescriptor = ArcGetMemoryDescriptor(MemoryDescriptor)) != NULL) {\n"
			"        ULONG Needed = BL_HEAP_PAGES + ((MemoryDescriptor == StackDescriptor) ? StackPages : 0);\n"
			"        if (((MemoryDescriptor->MemoryType == MemoryFree) ||\n"
			"            (MemoryDescriptor->MemoryType == MemoryFreeContiguous)) &&\n"
			"            (MemoryDescriptor->PageCount >= Needed) &&\n"
			"            ((MemoryDescriptor->BasePage + MemoryDescriptor->PageCount) <= BlUsableLimit)) {\n"
			"            if ((HeapDescriptor == NULL) ||\n"
			"                (MemoryDescriptor->BasePage > HeapDescriptor->BasePage)) {\n"
			"                HeapDescriptor = MemoryDescriptor;\n"
			"            }\n"
			"        }\n"
			"    }\n"
			"    if (HeapDescriptor == NULL) {\n"
			"        return ENOMEM;\n"
			"    }\n"
			"    if (HeapDescriptor == StackDescriptor) {\n"
			"        HeapAndStackPages = BL_HEAP_PAGES + StackPages;\n"
			"        StackDescriptor = NULL;\n"
			"    }\n"
			"#else\n"
			+ old_heap_pick
			+ "#endif\n"
		)
		t = replace_once(t, old_heap_pick, new_heap_pick, "blmemory.c PPC heap/stack selection")
		t = replace_once(
			t,
			"        if (MemoryDescriptor == HeapDescriptor) {\n"
			"            AllocationDescriptor->PageCount -= HeapAndStackPages;\n"
			"        }\n",
			"        if (MemoryDescriptor == HeapDescriptor) {\n"
			"            AllocationDescriptor->PageCount -= HeapAndStackPages;\n"
			"        }\n"
			"        if (MemoryDescriptor == StackDescriptor) {\n"
			"            AllocationDescriptor->PageCount -= StackPages;\n"
			"        }\n",
			"blmemory.c subtract StackDescriptor",
		)
		t = replace_once(
			t,
			"                    if ((NextDescriptor->MemoryType == LoaderFree) &&\n"
			"                        (NextDescriptor->PageCount >= NewHeapPages)) {\n",
			"                    if ((NextDescriptor->MemoryType == LoaderFree) &&\n"
			"                        (NextDescriptor->PageCount >= NewHeapPages)\n"
			"#if defined(_PPC_)\n"
			"                        && (NextDescriptor->BasePage >= BlUsableBase)\n"
			"                        && ((NextDescriptor->BasePage + NextDescriptor->PageCount) <= BlUsableLimit)\n"
			"#endif\n"
			"                    ) {\n",
			"blmemory.c BlAllocateHeap PPC limit",
		)
		t = replace_once(
			t,
			"    if (MemoryType == LoaderXIPRom) {\n#ifndef EFI\n",
			"#if defined(_PPC_)\n"
			"    if (MemoryType == LoaderXIPRom || MemoryType == LoaderFirmwareTemporary) {\n"
			"        BlMemoryAllocationPolicy = BlAllocateHighestFit;\n"
			"    }\n"
			"    return LoaderFree;\n"
			"#endif\n"
			"    if (MemoryType == LoaderXIPRom) {\n#ifndef EFI\n",
			"blmemory.c PPC allocation policy",
		)
		t = replace_once(
			t,
			"        if (BlMemoryAllocationPolicy == BlAllocateHighestFit) {\n"
			"            AlignedBasePage = (FreeBasePage + FreePageCount - PageCount) & ~(Alignment - 1);\n"
			"        }\n"
			"        *ActualBase = AlignedBasePage;",
			"        if (BlMemoryAllocationPolicy == BlAllocateHighestFit) {\n"
			"            AlignedBasePage = (FreeBasePage + FreePageCount - PageCount) & ~(Alignment - 1);\n"
			"        } else {\n"
			"            AlignedBasePage = FreeBasePage;\n"
			"        }\n"
			"        *ActualBase = AlignedBasePage;",
			"blmemory.c fix BestFit stale AlignedBasePage",
		)
		return t

	overlays["blmemory.c"] = write_overlay(SRC_DIR / "base/boot/lib/blmemory.c", "blmemory.c", patch_blmemory)

	# 3. blres.c: support full PE (MZ + e_lfanew) headers and RVA-based .rsrc lookup on PPC.
	def patch_blres(t: str) -> str:
		t = replace_once(
			t,
			"#if defined(_IA64_)\n"
			"    PIMAGE_NT_HEADERS NtHeader;\n"
			"#endif\n",
			"    PIMAGE_NT_HEADERS NtHeader;\n"
			"    BOOLEAN IsFullPE = FALSE;\n",
			"blres.c NtHeader decl",
		)
		t = replace_once(
			t,
			"#if defined(_IA64_)\n"
			"    NtHeader = (PIMAGE_NT_HEADERS) ( (PCHAR) LocalPointer +\n"
			"                                     ((PIMAGE_DOS_HEADER) LocalPointer)->e_lfanew);\n"
			"    FileHeader = &(NtHeader->FileHeader);\n"
			"    LocalPointer = (PUCHAR) FileHeader;\n"
			"#else\n"
			"    FileHeader = (PIMAGE_FILE_HEADER)LocalPointer;\n"
			"#endif\n",
			"    if (((PIMAGE_DOS_HEADER)LocalPointer)->e_magic == IMAGE_DOS_SIGNATURE) {\n"
			"        NtHeader = (PIMAGE_NT_HEADERS)((PCHAR)LocalPointer +\n"
			"                                       ((PIMAGE_DOS_HEADER)LocalPointer)->e_lfanew);\n"
			"        FileHeader = &(NtHeader->FileHeader);\n"
			"        LocalPointer = (PUCHAR)FileHeader;\n"
			"        IsFullPE = TRUE;\n"
			"    } else {\n"
			"        FileHeader = (PIMAGE_FILE_HEADER)LocalPointer;\n"
			"    }\n",
			"blres.c full PE parse",
		)
		t = replace_once(
			t,
			"            if (FileHeader->Machine == IMAGE_FILE_MACHINE_POWERPC) {\n"
			"                BlpResourceDirectory += OptionalHeader->ImageBase;\n"
			"            }\n",
			"            if (FileHeader->Machine == IMAGE_FILE_MACHINE_POWERPC) {\n"
			"                BlpResourceDirectory += OptionalHeader->ImageBase;\n"
			"                if (IsFullPE) {\n"
			"                    BlpResourceFileOffset = (PUCHAR)(ULONG_PTR)SectionHeader->VirtualAddress;\n"
			"                }\n"
			"            }\n",
			"blres.c PPC PE rsrc RVA offset",
		)
		return t

	overlays["blres.c"] = write_overlay(SRC_DIR / "base/boot/lib/blres.c", "blres.c", patch_blres)

	# 4. peldr.c + peldrt.c: read up to PAGE_SIZE of PE headers so 20-section ntkrnlmp.exe (1216 B headers) fits.
	def patch_peldrt(t: str) -> str:
		t = replace_once(
			t,
			"    UCHAR LocalBuffer[(SECTOR_SIZE * 2) + 256];\n",
			"    UCHAR LocalBuffer[PAGE_SIZE + 256];\n",
			"peldrt.c LocalBuffer size",
		)
		t = replace_once(
			t,
			"    Status = BlImageRead(&ImgCache, FileId, LocalPointer, SECTOR_SIZE * 2, &Count);\n",
			"    Status = BlImageRead(&ImgCache, FileId, LocalPointer, PAGE_SIZE, &Count);\n",
			"peldrt.c header probe read size",
		)
		return t

	overlays["peldrt.c"] = write_overlay(SRC_DIR / "base/boot/lib/peldrt.c", "peldrt.c", patch_peldrt)
	overlays["peldr.c"] = write_overlay(
		SRC_DIR / "base/boot/lib/peldr.c",
		"peldr.c",
		lambda t: replace_once(t, '#include "peldrt.c"', '#include "peldrt.c" /* overlay */', "peldr.c marker"),
	)

	# 5. blio.c: route ArcCacheClose through BlPpcArcClose so ramdisk(0) handles close properly.
	def patch_blio(t: str) -> str:
		return replace_once(
			t,
			"  return ((PARC_CLOSE_ROUTINE)\n"
			"          (SYSTEM_BLOCK->FirmwareVector[CloseRoutine]))(DeviceId);\n",
			"  return BlPpcArcClose(DeviceId);\n",
			"blio.c ArcCacheClose",
		)

	overlays["blio.c"] = write_overlay(SRC_DIR / "base/boot/lib/blio.c", "blio.c", patch_blio)

	# 6. ramdisk.c: map ramdisk pages through KSEG0 on PPC and guard out x86/EFI TFTP/MTFTP paths.
	def patch_ramdisk(t: str) -> str:
		t = replace_once(
			t,
			"    if ( RamdiskDeviceId == NET_DEVICE_ID && RamdiskMTFTPAddr == 0) {",
			"#if !defined(_PPC_)\n    if ( RamdiskDeviceId == NET_DEVICE_ID && RamdiskMTFTPAddr == 0) {",
			"ramdisk.c guard TFTP start",
		)
		t = replace_once(
			t,
			"    } else {\n"
			"    \n"
			"        //\n"
			"        // Open the RAM disk image.\n"
			"        //\n"
			"    \n"
			"        status = BlOpen( RamdiskDeviceId, p, ArcOpenReadOnly, &RamdiskFileId );\n"
			"        if (status != ESUCCESS) {\n"
			"            DBGPRINT(ERR, (\"BlOpen(%s) failed: %d\\n\", p, status));\n"
			"            ArcClose( RamdiskDeviceId );\n"
			"            return status;\n"
			"        }\n"
			"    \n"
			"        //\n"
			"        // Get the size of the RAM disk image.\n"
			"        //\n"
			"    \n"
			"        status = BlGetFileInformation( RamdiskFileId, &fileInformation );\n"
			"        if (status != ESUCCESS) {\n"
			"            DBGPRINT(ERR, (\"BlGetFileInformation(%s) failed: %d\\n\", p, status));\n"
			"            BlClose( RamdiskFileId );\n"
			"            ArcClose( RamdiskDeviceId );\n"
			"            return status;\n"
			"        }\n",
			"    } else\n#endif\n    {\n"
			"        BOOLEAN rawPartition = (*p == '\\0');\n"
			"        if (rawPartition) {\n"
			"            status = ArcGetFileInformation( RamdiskDeviceId, &fileInformation );\n"
			"            if (status != ESUCCESS) {\n"
			"                DBGPRINT(ERR, (\"ArcGetFileInformation(%s) failed: %d\\n\", RamdiskPath, status));\n"
			"                ArcClose( RamdiskDeviceId );\n"
			"                return status;\n"
			"            }\n"
			"        } else {\n"
			"            status = BlOpen( RamdiskDeviceId, p, ArcOpenReadOnly, &RamdiskFileId );\n"
			"            if (status != ESUCCESS) {\n"
			"                DBGPRINT(ERR, (\"BlOpen(%s) failed: %d\\n\", p, status));\n"
			"                ArcClose( RamdiskDeviceId );\n"
			"                return status;\n"
			"            }\n"
			"            status = BlGetFileInformation( RamdiskFileId, &fileInformation );\n"
			"            if (status != ESUCCESS) {\n"
			"                DBGPRINT(ERR, (\"BlGetFileInformation(%s) failed: %d\\n\", p, status));\n"
			"                BlClose( RamdiskFileId );\n"
			"                ArcClose( RamdiskDeviceId );\n"
			"                return status;\n"
			"            }\n"
			"        }\n",
			"ramdisk.c guard TFTP end + raw partition open",
		)
		t = replace_once(
			t,
			"        if (status != ESUCCESS) {\n"
			"            DBGPRINT(ERR, (\"BlAllocateAlignedDescriptor(%d pages) failed: %d\\n\", RamdiskFileSizeInPages, status));\n"
			"            BlClose( RamdiskFileId );\n"
			"            ArcClose( RamdiskDeviceId );\n"
			"            return status;\n"
			"        }\n",
			"        if (status != ESUCCESS) {\n"
			"            DBGPRINT(ERR, (\"BlAllocateAlignedDescriptor(%d pages) failed: %d\\n\", RamdiskFileSizeInPages, status));\n"
			"            if (!rawPartition) { BlClose( RamdiskFileId ); }\n"
			"            ArcClose( RamdiskDeviceId );\n"
			"            return status;\n"
			"        }\n",
			"ramdisk.c raw partition alloc cleanup",
		)
		t = replace_once(
			t,
			"            status = BlSeek( RamdiskFileId, &offset, SeekAbsolute );\n"
			"            if ( status != ESUCCESS ) {\n"
			"                DBGPRINT(ERR, (\"Unable to seek RAM disk image: %d\\n\", status));\n"
			"                BlClose( RamdiskFileId );\n"
			"                ArcClose( RamdiskDeviceId );\n"
			"                return status;\n"
			"            }\n"
			"    \n"
			"            status = BlRead( RamdiskFileId, va, readLength, &count );\n"
			"            if ( (status != ESUCCESS) || (count != readLength) ) {\n"
			"                DBGPRINT(ERR, ( \"Unable to read RAM disk image: status %d count %x (wanted %x)\\n\", status, count, readLength) );\n"
			"                BlClose( RamdiskFileId );\n"
			"                ArcClose( RamdiskDeviceId );\n"
			"                return status;\n"
			"            }\n",
			"            status = rawPartition ? ArcSeek( RamdiskDeviceId, &offset, SeekAbsolute ) : BlSeek( RamdiskFileId, &offset, SeekAbsolute );\n"
			"            if ( status != ESUCCESS ) {\n"
			"                DBGPRINT(ERR, (\"Unable to seek RAM disk image: %d\\n\", status));\n"
			"                if (!rawPartition) { BlClose( RamdiskFileId ); }\n"
			"                ArcClose( RamdiskDeviceId );\n"
			"                return status;\n"
			"            }\n"
			"    \n"
			"            status = rawPartition ? ArcRead( RamdiskDeviceId, va, readLength, &count ) : BlRead( RamdiskFileId, va, readLength, &count );\n"
			"            if ( (status != ESUCCESS) || (count != readLength) ) {\n"
			"                DBGPRINT(ERR, ( \"Unable to read RAM disk image: status %d count %x (wanted %x)\\n\", status, count, readLength) );\n"
			"                if (!rawPartition) { BlClose( RamdiskFileId ); }\n"
			"                ArcClose( RamdiskDeviceId );\n"
			"                return status;\n"
			"            }\n",
			"ramdisk.c raw partition seek/read",
		)
		t = replace_once(
			t,
			"        BlClose( RamdiskFileId );\n"
			"        RamdiskFileId = BL_INVALID_FILE_ID;\n",
			"        if (!rawPartition) {\n"
			"            BlClose( RamdiskFileId );\n"
			"            RamdiskFileId = BL_INVALID_FILE_ID;\n"
			"        }\n",
			"ramdisk.c raw partition close",
		)
		t = replace_once(
			t,
			"#if defined(_X86_)\n"
			"    //\n"
			"    // the high 32 bits of physicalAddressOfOffset are \n"
			"    // going to be lost when returning the address as a pvoid.\n"
			"    // find out if this is happening now.\n"
			"    //\n"
			"    ASSERT( (physicalAddressOfOffset >> 32) == 0 );\n"
			"    return (PVOID)(ULONG)physicalAddressOfOffset;\n"
			"#else\n"
			"    return (PVOID)physicalAddressOfOffset;\n"
			"#endif\n",
			"#if defined(_X86_)\n"
			"    ASSERT( (physicalAddressOfOffset >> 32) == 0 );\n"
			"    return (PVOID)(ULONG)physicalAddressOfOffset;\n"
			"#elif defined(_PPC_)\n"
			"    ASSERT( (physicalAddressOfOffset >> 32) == 0 );\n"
			"    return (PVOID)(KSEG0_BASE | (ULONG)physicalAddressOfOffset);\n"
			"#else\n"
			"    return (PVOID)physicalAddressOfOffset;\n"
			"#endif\n",
			"ramdisk.c MapRamdisk KSEG0",
		)
		return t

	overlays["ramdisk.c"] = write_overlay(SRC_DIR / "base/boot/lib/ramdisk.c", "ramdisk.c", patch_ramdisk)

	# 7. advboot.c: include bldr.h on _PPC_.
	overlays["advboot.c"] = write_overlay(
		SRC_DIR / "base/boot/bldr/advboot.c",
		"advboot.c",
		lambda t: replace_once(
			t,
			"#if defined(_IA64_)\n#include \"bldria64.h\"\n#endif\n",
			"#if defined(_IA64_)\n#include \"bldria64.h\"\n#elif defined(_PPC_)\n#include \"bldr.h\"\n#endif\n",
			"advboot.c PPC bldr.h",
		),
	)

	# 8. blcache.c: include bldr.h on _PPC_ for BL_DISK_CACHE_RANGE_*.
	overlays["blcache.c"] = write_overlay(
		SRC_DIR / "base/boot/lib/blcache.c",
		"blcache.c",
		lambda t: replace_once(
			t,
			"#if defined(_IA64_)\n#include \"bldria64.h\"\n#endif\n",
			"#if defined(_IA64_)\n#include \"bldria64.h\"\n#elif defined(_PPC_)\n#include \"bldr.h\"\n#endif\n",
			"blcache.c PPC bldr.h",
		),
	)

	# 9. blload.c: fix MSVC lvalue-cast post-increment and handle LF-only windmc message strings.
	def patch_blload(t: str) -> str:
		t = replace_once(
			t,
			"    ScaleFactor = *((SHORT UNALIGNED *)TableAddress)++;\n",
			"    ScaleFactor = *(SHORT UNALIGNED *)TableAddress;\n"
			"    TableAddress = (PRESOURCE_TYPE_INFORMATION)((PUCHAR)TableAddress + sizeof(SHORT));\n",
			"blload.c lvalue cast",
		)
		t = replace_once(
			t,
			"        if ((lCount > 2) && szText[lCount-2] == TEXT('\\r') && szText[lCount-1] == TEXT('\\n')) {\n"
			"            szText[lCount-2] = TEXT('\\0');\n"
			"            lCount -= 2;\n"
			"        }\n",
			"        while (lCount > 0 && (szText[lCount-1] == TEXT('\\n') || szText[lCount-1] == TEXT('\\r'))) {\n"
			"            szText[--lCount] = TEXT('\\0');\n"
			"        }\n",
			"blload.c trailer LF strip",
		)
		t = replace_once(
			t,
			"        if ((len == 1) ||\n"
			"                ((len > 2) && (szBar[1] == TEXT('\\r')) && (szBar[2] == TEXT('\\n')))) {\n"
			"            BlFrontChar = szBar[0];\n",
			"        if ((len == 1) ||\n"
			"                ((len >= 2) && (szBar[1] == TEXT('\\n'))) ||\n"
			"                ((len > 2) && (szBar[1] == TEXT('\\r')) && (szBar[2] == TEXT('\\n')))) {\n"
			"            BlFrontChar = szBar[0];\n",
			"blload.c BlFrontChar LF strip",
		)
		t = replace_once(
			t,
			"        if ((len == 1) ||\n"
			"                ((len > 2) && (szBar[1] == TEXT('\\r')) && (szBar[2] == TEXT('\\n')))) {\n"
			"            BlBackChar = szBar[0];\n",
			"        if ((len == 1) ||\n"
			"                ((len >= 2) && (szBar[1] == TEXT('\\n'))) ||\n"
			"                ((len > 2) && (szBar[1] == TEXT('\\r')) && (szBar[2] == TEXT('\\n')))) {\n"
			"            BlBackChar = szBar[0];\n",
			"blload.c BlBackChar LF strip",
		)
		return t

	overlays["blload.c"] = write_overlay(SRC_DIR / "base/boot/lib/blload.c", "blload.c", patch_blload)

	return overlays


def patch_empty_mc_bodies(mc_path: Path, out_path: Path) -> None:
	raw = mc_path.read_bytes().replace(b"\r\n", b"\n")
	lines = raw.splitlines(keepends=True)
	fixed: list[bytes] = []
	prev_lang = False
	for line in lines:
		stripped = line.strip()
		low = stripped.lower()
		if low.startswith(b"messageid="):
			line = b"MessageId=" + line[len(b"messageid=") :]
		if prev_lang and stripped == b".":
			fixed.append(b" \n")
		fixed.append(line)
		prev_lang = b"language=" in low
	out_path.write_bytes(b"".join(fixed))


def generate_msg_and_res() -> tuple[Path, Path]:
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	msg_src = SRC_DIR / "base/boot/bldr/msg.usa"
	msg_mc = GEN_DIR / "msg.mc"
	msg_h = GEN_DIR / "msg.h"
	msg_rc = GEN_DIR / "msg.rc"
	msg_bin = GEN_DIR / "MSG00001.bin"
	res_out = GEN_DIR / "osloader.res"

	if is_stale([msg_h, msg_rc, msg_bin], [msg_src]):
		patch_empty_mc_bodies(msg_src, msg_mc)
		res = run(
			["x86_64-w64-mingw32-windmc", "-a", "-A", "-h", str(GEN_DIR), "-r", str(GEN_DIR), str(msg_mc)],
			check=False,
		)
		if res.returncode != 0:
			print(f"[gen] windmc failed:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
			sys.exit(1)
		print(f"[gen] msg.h + msg.rc + MSG00001.bin generated ({msg_bin.stat().st_size} B)")

	rc_in = SRC_DIR / "base/boot/bldr/osloader.rc"
	if is_stale([res_out], [rc_in, msg_rc, msg_bin, SRC_DIR / "public/sdk/inc/ntverp.h"]):
		res = run(
			[
				str(LLVM_RC),
				"/C",
				"1252",
				f"/I{GEN_DIR}",
				f"/I{SRC_DIR / 'base/boot/bldr'}",
				f"/I{SRC_DIR / 'base/boot/inc'}",
				f"/I{SRC_DIR / 'base/ntos/inc'}",
				f"/I{SRC_DIR / 'public/sdk/inc'}",
				f"/I{SRC_DIR / 'public/sdk/inc/crt'}",
				f"/I{SRC_DIR / 'public/oak/inc'}",
				"/D_PPC_=1",
				"/DPPC=1",
				"/DWINNT=1",
				"/U_WIN64",
				f"/FO{res_out}",
				str(rc_in),
			],
			check=False,
		)
		if res.returncode != 0:
			print(f"[gen] llvm-rc failed:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
			sys.exit(1)
		print(f"[gen] osloader.res compiled ({res_out.stat().st_size} B)")

	return msg_h, res_out


def include_flags(extra: list[Path] | None = None) -> list[str]:
	dirs = [
		INC_DIR,
		GEN_DIR,
		GEN_KERNEL_DIR / "inc",
		GEN_KERNEL_DIR / "bugcodes",
		GEN_KERNEL_DIR / "ntiologc",
		*(extra or []),
		SRC_DIR / "base/boot/inc",
		SRC_DIR / "base/boot/lib",
		SRC_DIR / "base/boot/bldr",
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/ntos/config",
		SRC_DIR / "base/ntos/ke",
		SRC_DIR / "base/inc",
		SRC_DIR / "base/fs/fastfat",
		XP_ROOT / "base/fs/cdfs",
		XP_ROOT / "base/fs/ntfs",
		XP_ROOT / "base/fs/udfs",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/internal/ds/inc",
		SRC_DIR / "public/internal/net/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/sdktools/inc",
		SRC_DIR / "public/halkit/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
	]
	return [f"-I{d}" for d in dirs]


def ninja_esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def ninja_flags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_ninja(overlays: dict[str, Path]) -> tuple[Path, list[Path]]:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

	bldr_dir = SRC_DIR / "base/boot/bldr"
	boot_lib_dir = SRC_DIR / "base/boot/lib"
	cfg_dir = SRC_DIR / "base/ntos/config"
	rtl_dir = SRC_DIR / "base/ntos/rtl"

	groups: list[tuple[str, str, list[Path], list[str], list[Path]]] = [
		(
			"bldr",
			"bldr.lib",
			[
				overlays["osloader.c"],
				bldr_dir / "dcmpstub.c",
				bldr_dir / "regboot.c",
				overlays["advboot.c"],
				bldr_dir / "bootstat.c",
			],
			[],
			[bldr_dir],
		),
		(
			"boot",
			"boot.lib",
			[
				boot_lib_dir / "arcdisk.c",
				overlays["blmemory.c"],
				boot_lib_dir / "blbind.c",
				boot_lib_dir / "blconfig.c",
				boot_lib_dir / "blgpt.c",
				overlays["blio.c"],
				overlays["blload.c"],
				overlays["blres.c"],
				boot_lib_dir / "debug.c",
				boot_lib_dir / "fatboot.c",
				boot_lib_dir / "ntfsboot.c",
				boot_lib_dir / "cdfsboot.c",
				boot_lib_dir / "udfsboot.c",
				boot_lib_dir / "nlsboot.c",
				boot_lib_dir / "parseini.c",
				overlays["peldr.c"],
				boot_lib_dir / "bllog.c",
				boot_lib_dir / "blmisc.c",
				overlays["blcache.c"],
				boot_lib_dir / "blrange.c",
				overlays["ramdisk.c"],
				PPC_DIR / "ntsetup.c",
				PPC_DIR / "stubs.c",
				PPC_DIR / "query.s",
				PPC_DIR / "xxchkstk.s",
			],
			[],
			[boot_lib_dir, OVERLAY_DIR, PPC_DIR],
		),
		(
			"bconfig",
			"bconfig.lib",
			[
				cfg_dir / f
				for f in (
					"cmboot.c",
					"cmchek.c",
					"cmdat.c",
					"cmdat2.c",
					"cmindex.c",
					"cmname.c",
					"cmvalue.c",
					"cmtree.c",
					"hivecell.c",
					"hivechek.c",
					"hiveinit.c",
					"hivesum.c",
					"hivemap.c",
				)
			],
			["-D_CM_LDR_"],
			[cfg_dir, SRC_DIR / "base/ntos/mm"],
		),
		(
			"bldrrtl",
			"bldrrtl.lib",
			[
				rtl_dir / f
				for f in (
					"assert.c",
					"bitmap.c",
					"cnvint.c",
					"debug.c",
					"imagedir.c",
					"checksum.c",
					"compress.c",
					"ldrreloc.c",
					"lznt1.c",
					"time.c",
					"nlsxlat.c",
					"xdecode.c",
					"sertl.c",
					"ppc/byteswap.c",
					"ppc/miscc.c",
					"ppc/debugstb.s",
					"ppc/largeint.s",
					"ppc/movemem.s",
				)
			]
			+ [SRC_DIR / "base/ntos/ke/config.c"],
			["-DBLDR_KERNEL_RUNTIME=1"],
			[GEN_KERNEL_DIR / "rtl", rtl_dir / "ppc", rtl_dir],
		),
	]

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"llvm_lib = {LLVM_LIB}",
		f"common_cflags = {ninja_flags(COMMON_C_FLAGS)}",
		f"common_asflags = {ninja_flags(COMMON_ASM_FLAGS)}",
		"",
		"rule cc",
		"  command = $clang $common_cflags $extra_flags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule as",
		"  command = $clang $common_asflags $extra_flags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = AS $out",
		"",
		"rule lib",
		"  command = rm -f $out && $llvm_lib /out:$out /machine:ppc $in",
		"  description = LIB $out",
		"",
	]

	libs_out: list[Path] = []
	for tag, lib_name, srcs, extra_defs, extra_incs in groups:
		cflags = extra_defs + include_flags(extra_incs)
		lines.append(f"cflags_{tag} = {ninja_flags(cflags)}")
		objs: list[str] = []
		for src in srcs:
			stem = f"ppc_{src.stem}" if src.parent.name == "ppc" else src.stem
			obj_path = OBJ_DIR / tag / f"{stem}.obj"
			obj_path.parent.mkdir(parents=True, exist_ok=True)
			obj_rel = str(obj_path.relative_to(OSLOADER_DIR))
			objs.append(obj_rel)
			rule = "as" if src.suffix.lower() == ".s" else "cc"
			lines.append(f"build {ninja_esc(obj_rel)}: {rule} {ninja_esc(str(src))}")
			lines.append(f"  extra_flags = $cflags_{tag}")
		lib_path = LIB_DIR / lib_name
		libs_out.append(lib_path)
		lib_rel = str(lib_path.relative_to(OSLOADER_DIR))
		lines.append(f"build {ninja_esc(lib_rel)}: lib {' '.join(ninja_esc(o) for o in objs)}")
		lines.append(f"build {tag}: phony {ninja_esc(lib_rel)}")
		lines.append("")

	all_rels = " ".join(ninja_esc(str(p.relative_to(OSLOADER_DIR))) for p in libs_out)
	lines.append(f"build libs: phony {all_rels}")
	lines.append("default libs")

	ninja_path = OSLOADER_DIR / "build.ninja"
	ninja_path.write_text("\n".join(lines) + "\n")
	return ninja_path, libs_out


def verify_pe(exe_path: Path) -> None:
	res = run([str(LLVM_READOBJ), "--file-headers", "--sections", str(exe_path)], check=True)
	text = res.stdout

	# Parse DOS/PE headers directly to verify arcunin loader invariants and BlOsLoader descriptor.
	blob = exe_path.read_bytes()
	if blob[:2] != b"MZ":
		raise RuntimeError("Missing MZ signature")
	pe_off = struct.unpack_from("<I", blob, 0x3C)[0]
	if blob[pe_off : pe_off + 4] != b"PE\0\0":
		raise RuntimeError("Missing PE signature")

	machine, num_sections, _, _, _, opt_size, _ = struct.unpack_from("<HHIIIHH", blob, pe_off + 4)
	opt_off = pe_off + 24
	entry_rva = struct.unpack_from("<I", blob, opt_off + 16)[0]
	image_base = struct.unpack_from("<I", blob, opt_off + 28)[0]
	size_of_image = struct.unpack_from("<I", blob, opt_off + 56)[0]
	size_of_headers = struct.unpack_from("<I", blob, opt_off + 60)[0]
	import_rva, import_size = struct.unpack_from("<II", blob, opt_off + 96 + 8)
	rsrc_rva, rsrc_size = struct.unpack_from("<II", blob, opt_off + 96 + 16)

	if machine != 0x01F0:
		raise RuntimeError(f"Expected PPC machine 0x01F0, got {machine:#x}")
	if image_base != 0x80600000:
		raise RuntimeError(f"Expected ImageBase 0x80600000, got {image_base:#x}")
	if size_of_headers > 1024:
		raise RuntimeError(f"SizeOfHeaders {size_of_headers} exceeds arcunin 1024-byte header read")
	if import_size != 0:
		raise RuntimeError(f"Expected zero external imports, got ImportTableSize={import_size:#x}")
	if rsrc_size == 0:
		raise RuntimeError("Missing .rsrc message table section")

	# Locate entry descriptor in its section and verify {code_ptr, toc_ptr}.
	sec_off = opt_off + opt_size
	entry_sec_name = None
	code_ptr = toc_ptr = 0
	for i in range(num_sections):
		s_off = sec_off + i * 40
		name = blob[s_off : s_off + 8].split(b"\0", 1)[0].decode("ascii", errors="replace")
		vsize, vrva, rsize, rptr = struct.unpack_from("<IIII", blob, s_off + 8)
		if vrva <= entry_rva < vrva + max(vsize, rsize):
			entry_sec_name = name
			file_off = rptr + (entry_rva - vrva)
			code_ptr, toc_ptr = struct.unpack_from("<II", blob, file_off)
			break

	if entry_sec_name is None:
		raise RuntimeError(f"AddressOfEntryPoint {entry_rva:#x} does not fall in any section")
	if not (image_base <= code_ptr < image_base + size_of_image):
		raise RuntimeError(f"Invalid entry code_ptr {code_ptr:#x}")
	if not (image_base <= toc_ptr < image_base + size_of_image):
		raise RuntimeError(f"Invalid entry toc_ptr {toc_ptr:#x}")

	print(
		f"[verify] OK {exe_path} ({len(blob):,} B): machine=0x{machine:04X} base=0x{image_base:08X} "
		f"hdrs={size_of_headers} B sections={num_sections} imports=0 rsrc=0x{rsrc_rva:X}({rsrc_size} B)"
	)
	print(
		f"[verify] BlOsLoader descriptor at RVA 0x{entry_rva:X} ({entry_sec_name}): "
		f"code=0x{code_ptr:08X} toc=0x{toc_ptr:08X}"
	)


def link_osloader(libs: list[Path], res_path: Path) -> Path:
	crt_lib = KERNEL_LIB_DIR / "libcntpr.lib"
	if not crt_lib.exists():
		raise RuntimeError(f"Missing {crt_lib}; build kernel libs first")

	out_exe = OUT_DIR / "osloader.exe"
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0x80600000",
		"/filealign:0x200",
		"/fixed",
		"/entry:BlOsLoader",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/opt:ref",
		"/opt:noicf",
		f"/out:{out_exe}",
		str(res_path),
		*[str(lib) for lib in libs],
		str(crt_lib),
	]
	print("[link] linking out/osloader.exe...")
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout)
	if res.stderr:
		print(res.stderr, file=sys.stderr)
	if res.returncode != 0:
		sys.exit(res.returncode)
	print(f"[link] OK {out_exe} ({out_exe.stat().st_size:,} bytes)")
	return out_exe


def main() -> int:
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC osloader.exe")
	parser.add_argument("--clean", action="store_true", help="Clean osloader/obj, lib, gen, overlay")
	parser.add_argument("-k", type=int, default=0, help="Ninja keep-going limit (0 = unlimited)")
	args = parser.parse_args()

	if args.clean:
		for d in (OBJ_DIR, LIB_DIR, GEN_DIR, OVERLAY_DIR):
			if d.exists():
				shutil.rmtree(d)

	overlays = generate_overlays()
	_, res_path = generate_msg_and_res()
	_, libs = write_ninja(overlays)

	rc = subprocess.run(["ninja", "-C", str(OSLOADER_DIR), "-k", str(args.k)]).returncode
	if rc != 0:
		return rc

	exe_path = link_osloader(libs, res_path)
	verify_pe(exe_path)
	return 0


if __name__ == "__main__":
	sys.exit(main())
