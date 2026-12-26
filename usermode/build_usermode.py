#!/usr/bin/env python3
"""Standalone Clang/LLVM builder for Windows XP SP1 PowerPC user-mode ntdll.dll and ppcprobe.exe."""

from __future__ import annotations

import argparse
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

USERMODE_DIR = Path(__file__).resolve().parent
BUILD_ROOT = USERMODE_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"
PPC_DIR = BUILD_ROOT / "ppc"
NT4_ROOT = Path("/home/lucy/Code/sources/misc/winnt4")
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")

OBJ_DIR = USERMODE_DIR / "obj"
LOCAL_SRC_DIR = USERMODE_DIR / "src"
OVERLAY_DIR = USERMODE_DIR / "overlay"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLVM_NM = LLVM_BIN / "llvm-nm"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"
LLVM_OBJDUMP = LLVM_BIN / "llvm-objdump"

OUT_NTDLL = OUT_DIR / "ntdll.dll"
OUT_NTDLL_LIB = LIB_DIR / "ntdll.lib"
OUT_PPCPROBE = OUT_DIR / "ppcprobe.exe"
OUT_SMSS = OUT_DIR / "smss.exe"

BASE_C_FLAGS = [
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
	"-DLITTLEENDIAN=1",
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
	"-Wno-pointer-sign",
	"-Wno-parentheses",
]

NTDLL_C_FLAGS = BASE_C_FLAGS + [
	"-D_NTSYSTEM_",
	"-D_NTDLLBUILD_",
	"-DUSE_RTL_ASSERT2=1",
]

ASM_FLAGS = [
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

USER_RTL_C_SRCS = [
	"acledit.c",
	"add2stra.c",
	"add2strw.c",
	"assert.c",
	"atom.c",
	"avltable.c",
	"bitmap.c",
	"bootstatus.c",
	"checksum.c",
	"cnvint.c",
	"compress.c",
	"debug.c",
	"eballoc.c",
	"environ.c",
	"error.c",
	"excptdbg.c",
	"gen8dot3.c",
	"gentable.c",
	"guid.c",
	"handle.c",
	"heap.c",
	"heaplowf.c",
	"heapdll.c",
	"heapleak.c",
	"heapdbg.c",
	"heappage.c",
	"imagedir.c",
	"intbits.c",
	"ldrrsrc.c",
	"ldrreloc.c",
	"lookasid.c",
	"lznt1.c",
	"message.c",
	"nls.c",
	"nlsxlat.c",
	"pctohdr.c",
	"peb.c",
	"prefix.c",
	"prodtype.c",
	"random.c",
	"range.c",
	"registry.c",
	"regutil.c",
	"rtlassig.c",
	"rtldata.c",
	"rtlexec.c",
	"rxact.c",
	"secmem.c",
	"sertl.c",
	"slistfunc.c",
	"splay.c",
	"stktrace.c",
	"str2adda.c",
	"str2addw.c",
	"string.c",
	"sysvol.c",
	"threads.c",
	"time.c",
	"timer.c",
	"tracedb.c",
	"version.c",
	"wait.c",
	"worker.c",
]

XP_NTDLL_C_SRCS = [
	"buffer.c",
	"curdir.c",
	"csrinit.c",
	"csrtask.c",
	"csrutil.c",
	"dllssstb.c",
	"dlluistb.c",
	"filestm.c",
	"frame.c",
	"heaptag.c",
	"ldrapi.c",
	"ldrinit.c",
	"ldrsnap.c",
	"ldrutil.c",
	"ldrwx86.c",
	"memstm.c",
	"query.c",
	"resource.c",
	"seurtl.c",
	"sxsactctx.c",
	"sxsctxact.c",
	"sxsctxsrch.c",
	"sxsquery.c",
	"sxsstorage.c",
	"sxsstoragemap.c",
	"uilist.c",
	"vectxcpt.c",
	"verifier.c",
	"wow64apc.c",
]

PPC_RTL_C_SRCS = [
	"byteswap.c",
	"context.c",
	"exdsptch.c",
	"getcalr.c",
]

PPC_RTL_ASM_SRCS = [
	"debugstb.s",
	"largeint.s",
	"movemem.s",
	"trampoln.s",
	"xcptmisc.s",
]

NT4_DLL_PPC_ASM_SRCS = [
	"ldrthunk.s",
	"currteb.s",
]

LOCAL_NTDLL_C_SRCS = [
	"slist_user.c",
	"ntdll_ppc.c",
]

SMSS_C_SRCS = [
	"dbgloop.c",
	"pagefile.c",
	"smcrash.c",
	"sminit.c",
	"smloop.c",
	"smsbapi.c",
	"smsesnid.c",
	"smsmapi.c",
	"smss.c",
	"smutil.c",
	"termsrv.c",
]

# Mandatory kernel-looked-up entrypoints (ps/psinit.c + ps/kulookup.c).
MANDATORY_KERNEL_EXPORTS = [
	"LdrInitializeThunk",
	"KiUserApcDispatcher",
	"KiUserCallbackDispatcher",
	"KiUserExceptionDispatcher",
	"KiRaiseUserExceptionDispatcher",
]

# Data exports that must carry the CONSTANT/DATA attribute in ntdll.def.
DATA_EXPORTS = {
	"NlsMbCodePageTag",
	"NlsMbOemCodePageTag",
	"NlsAnsiCodePage",
	"_fltused",
}

# Aliased exports from ntdlldef.src.
ALIAS_EXPORTS = [
	("RtlAnsiStringToUnicodeSize", "RtlxAnsiStringToUnicodeSize"),
	("RtlOemStringToUnicodeSize", "RtlxOemStringToUnicodeSize"),
	("RtlUnicodeStringToAnsiSize", "RtlxUnicodeStringToAnsiSize"),
	("RtlUnicodeStringToOemSize", "RtlxUnicodeStringToOemSize"),
	("RtlConvertLongToLargeInteger", "__RtlConvertLongToLargeInteger"),
	("RtlConvertUlongToLargeInteger", "__RtlConvertUlongToLargeInteger"),
	("RtlEnlargedIntegerMultiply", "_RtlEnlargedIntegerMultiply"),
	("RtlEnlargedUnsignedMultiply", "_RtlEnlargedUnsignedMultiply"),
	("RtlEnlargedUnsignedDivide", "_RtlEnlargedUnsignedDivide"),
	("RtlGetNativeSystemInformation", "NtQuerySystemInformation"),
	("_strcmpi", "_stricmp"),
]

# Additional PPC + CRT + core NTDLL exports beyond ntdlldef.src parsing.
EXTRA_EXPORTS = [
	"NtCurrentTeb",
	"setjmp",
	"_setjmpex",
	"longjmp",
	"RtlCaptureContext",
	"RtlCopyMemory",
	"RtlCopyMemory32",
	"RtlEqualMemory",
	"RtlMoveMemory",
	"RtlZeroMemory",
	"RtlLookupFunctionEntry",
	"RtlVirtualUnwind",
	"RtlUnwind",
	"RtlUnwind2",
	"RtlDispatchException",
	"__C_specific_handler",
	"__C_ExecuteExceptionFilter",
	"__C_ExecuteTerminationHandler",
	"__jump_unwind",
	"DbgBreakPoint",
	"DbgBreakPointWithStatus",
	"DbgUserBreakPoint",
	"DbgPrint",
	"DbgPrintEx",
	"vDbgPrintEx",
	"vDbgPrintExWithPrefix",
	"DbgPrintReturnControlC",
	"DbgPrompt",
	"DbgSetDebugFilterState",
	"DbgQueryDebugFilterState",
	"RtlInitializeSListHead",
	"RtlFirstEntrySList",
	"RtlQueryDepthSList",
	"RtlInterlockedPopEntrySList",
	"RtlInterlockedPushEntrySList",
	"RtlInterlockedFlushSList",
	"RtlInterlockedPushListSList",
	"RtlGetLastWin32Error",
	"RtlSetLastWin32Error",
	"RtlRestoreLastWin32Error",
	"RtlGetLastNtStatus",
	"RtlSetLastWin32ErrorAndNtStatusFromNtStatus",
	"RtlEncodePointer",
	"RtlDecodePointer",
	"RtlEncodeSystemPointer",
	"RtlDecodeSystemPointer",
	"CsrClientConnectToServer",
	"CsrClientCallServer",
	"CsrAllocateCaptureBuffer",
	"CsrFreeCaptureBuffer",
	"CsrAllocateMessagePointer",
	"CsrCaptureMessageBuffer",
	"CsrCaptureMessageString",
	"CsrNewThread",
	"CsrIdentifyAlertableThread",
	"CsrGetProcessId",
]

MANDATORY_CORE_EXPORTS = [
	"NtCurrentTeb",
	"DbgPrint",
	"DbgPrintEx",
	"DbgBreakPoint",
	"LdrLoadDll",
	"LdrUnloadDll",
	"LdrGetDllHandle",
	"LdrGetDllHandleEx",
	"LdrGetProcedureAddress",
	"LdrFindEntryForAddress",
	"LdrLockLoaderLock",
	"LdrUnlockLoaderLock",
	"RtlInitUnicodeString",
	"RtlInitAnsiString",
	"RtlAnsiStringToUnicodeString",
	"RtlUnicodeStringToAnsiString",
	"RtlNormalizeProcessParams",
	"RtlCreateHeap",
	"RtlAllocateHeap",
	"RtlFreeHeap",
	"RtlInitializeCriticalSection",
	"RtlEnterCriticalSection",
	"RtlLeaveCriticalSection",
	"RtlTryEnterCriticalSection",
	"RtlDeleteCriticalSection",
	"RtlAcquirePebLock",
	"RtlReleasePebLock",
	"RtlGetCurrentPeb",
	"RtlPcToFileHeader",
	"RtlLookupFunctionEntry",
	"RtlVirtualUnwind",
	"RtlCaptureContext",
	"RtlRaiseException",
	"RtlRaiseStatus",
	"RtlDispatchException",
	"RtlImageNtHeader",
	"RtlImageDirectoryEntryToData",
	"RtlMoveMemory",
	"RtlZeroMemory",
	"RtlFillMemory",
	"RtlCopyMemory",
	"CsrClientConnectToServer",
	"CsrClientCallServer",
	"_vsnprintf",
	"_snprintf",
	"sprintf",
	"strlen",
	"strcmp",
	"memcpy",
	"memset",
	"memmove",
	"wcslen",
	"__C_specific_handler",
]


def replace_once(text: str, old: str, new: str, label: str) -> str:
	if old not in text:
		raise RuntimeError(f"Expected snippet not found for {label}: {old!r}")
	if text.count(old) != 1:
		raise RuntimeError(f"Snippet matched {text.count(old)} times for {label}: {old!r}")
	return text.replace(old, new, 1)


def write_overlay(src_path: Path, dst_rel: str, transform) -> Path:
	dst_path = OVERLAY_DIR / dst_rel
	dst_path.parent.mkdir(parents=True, exist_ok=True)
	original = src_path.read_text(errors="replace")
	updated = transform(original)
	if updated == original:
		raise RuntimeError(f"Overlay transform made no changes to {dst_rel}")
	if not dst_path.exists() or dst_path.read_text(errors="replace") != updated:
		dst_path.write_text(updated)
	return dst_path


def generate_overlays() -> dict[str, Path]:
	ov: dict[str, Path] = {}

	# 1. heappriv.h: guard x86 inline _asm nop to _X86_ only.
	ov["heappriv.h"] = write_overlay(
		SRC_DIR / "base/ntos/rtl/heappriv.h",
		"rtl/heappriv.h",
		lambda t: replace_once(
			t,
			"#if !defined(_WIN64)\n        _asm {",
			"#if defined(_X86_)\n        _asm {",
			"heappriv.h x86 asm guard",
		),
	)
	# Symlink RTL files that #include "heappriv.h" into overlay/rtl/ so quoted includes hit our patched header.
	for huser in ("heap.c", "heaplowf.c", "heapdll.c", "heapleak.c", "heapdbg.c", "lookasid.c", "stktrace.c"):
		link_dst = OVERLAY_DIR / "rtl" / huser
		src_target = (SRC_DIR / "base/ntos/rtl" / huser).resolve()
		if link_dst.is_symlink() or link_dst.exists():
			link_dst.unlink()
		link_dst.symlink_to(src_target)
		ov[huser] = link_dst

	# 2. heappage.c: add _PPC_ to 32-bit 4 KiB page / 8-byte alignment branch.
	ov["heappage.c"] = write_overlay(
		SRC_DIR / "base/ntos/rtl/heappage.c",
		"rtl/heappage.c",
		lambda t: replace_once(
			t,
			"#if defined(_X86_)\n    #ifndef PAGE_SIZE",
			"#if defined(_X86_) || defined(_PPC_)\n    #ifndef PAGE_SIZE",
			"heappage.c PPC alignment",
		),
	)

	# 3. message.c: fix MSVC lvalue-cast post-increment on Arguments.
	def patch_message(t: str) -> str:
		t = replace_once(
			t,
			"                            rgInserts[ MaxInsert++ ] = *((PULONG_PTR)Arguments)++;",
			"                            { PULONG_PTR _ap = (PULONG_PTR)Arguments; rgInserts[ MaxInsert++ ] = *_ap++; Arguments = (va_list *)_ap; }",
			"message.c lvalue cast 1",
		)
		t = replace_once(
			t,
			"                            PrintParameter1 = rgInserts[ MaxInsert++ ] = *((PULONG_PTR)Arguments)++;",
			"                            { PULONG_PTR _ap = (PULONG_PTR)Arguments; PrintParameter1 = rgInserts[ MaxInsert++ ] = *_ap++; Arguments = (va_list *)_ap; }",
			"message.c lvalue cast 2",
		)
		t = replace_once(
			t,
			"                                PrintParameter2 = rgInserts[ MaxInsert++ ] = *((PULONG_PTR)Arguments)++;",
			"                                { PULONG_PTR _ap = (PULONG_PTR)Arguments; PrintParameter2 = rgInserts[ MaxInsert++ ] = *_ap++; Arguments = (va_list *)_ap; }",
			"message.c lvalue cast 3",
		)
		return t

	ov["message.c"] = write_overlay(SRC_DIR / "base/ntos/rtl/message.c", "rtl/message.c", patch_message)

	# 4. ldrinit.c: fix MSVC lvalue-cast += on AppCompatEntry.
	ov["ldrinit.c"] = write_overlay(
		XP_ROOT / "base/ntdll/ldrinit.c",
		"ntdll/ldrinit.c",
		lambda t: replace_once(
			t,
			"(PUCHAR) AppCompatEntry += AppCompatEntry->dwEntryTotalSize;",
			"AppCompatEntry = (PVOID)((PUCHAR)AppCompatEntry + AppCompatEntry->dwEntryTotalSize);",
			"ldrinit.c AppCompatEntry cast",
		),
	)

	# 5. resource.c: drop stray trailing comma in VERIFIER_STOP invocation.
	ov["resource.c"] = write_overlay(
		XP_ROOT / "base/ntdll/resource.c",
		"ntdll/resource.c",
		lambda t: replace_once(
			t,
			'StartAddress, "DLL base address",\n                                   );',
			'StartAddress, "DLL base address"\n                                   );',
			"resource.c VERIFIER_STOP trailing comma",
		),
	)

	# 6. sxsactctx.c: match nturtl.h non-const PVOID parameter type while preserving typed local.
	def patch_sxsactctx(t: str) -> str:
		t = replace_once(
			t,
			"RtlCreateActivationContext(\n"
			"    IN ULONG Flags,\n"
			"    IN PCACTIVATION_CONTEXT_DATA ActivationContextData,    \n"
			"    IN ULONG ExtraBytes,\n"
			"    IN PACTIVATION_CONTEXT_NOTIFY_ROUTINE NotificationRoutine,\n"
			"    IN PVOID NotificationContext,\n"
			"    OUT PACTIVATION_CONTEXT *ActCtx\n"
			"    )\n"
			"{\n",
			"RtlCreateActivationContext(\n"
			"    IN ULONG Flags,\n"
			"    IN PVOID ActivationContextDataRaw,\n"
			"    IN ULONG ExtraBytes,\n"
			"    IN PACTIVATION_CONTEXT_NOTIFY_ROUTINE NotificationRoutine,\n"
			"    IN PVOID NotificationContext,\n"
			"    OUT PACTIVATION_CONTEXT *ActCtx\n"
			"    )\n"
			"{\n"
			"    PCACTIVATION_CONTEXT_DATA ActivationContextData = (PCACTIVATION_CONTEXT_DATA)ActivationContextDataRaw;\n",
			"sxsactctx.c RtlCreateActivationContext prototype",
		)
		return t

	ov["sxsactctx.c"] = write_overlay(XP_ROOT / "base/ntdll/sxsactctx.c", "ntdll/sxsactctx.c", patch_sxsactctx)

	# 7. sxsp.h + sxsctxsrch.c + sxsstoragemap.c: match Clang strict prototype checking.
	def patch_sxsp(t: str) -> str:
		t = replace_once(
			t,
			"    IN PCUNICODE_STRING StorageLocation,\n    IN HANDLE OpenDirectoryHandle\n    );",
			"    IN PCUNICODE_STRING StorageLocation,\n    IN HANDLE *OpenDirectoryHandle\n    );",
			"sxsp.h InsertAssemblyStorageMapEntry ptr",
		)
		t = replace_once(
			t,
			"    OUT PUNICODE_STRING *StringUsed,\n    OUT HANDLE OpenDirectoryHandle\n    );",
			"    OUT PUNICODE_STRING *StringUsed,\n    OUT HANDLE *OpenDirectoryHandle\n    );",
			"sxsp.h ProbeAssemblyStorageRoot ptr",
		)
		return t

	ov["sxsp.h"] = write_overlay(XP_ROOT / "base/ntdll/sxsp.h", "ntdll/sxsp.h", patch_sxsp)

	def patch_sxsctxsrch(t: str) -> str:
		t = replace_once(
			t,
			"    ULONG Id,\n    PVOID *SectionData,\n    ULONG *SectionLength",
			"    ULONG Id,\n    VOID CONST **SectionData,\n    ULONG *SectionLength",
			"sxsctxsrch.c LocateActivationContextSection const",
		)
		t = replace_once(
			t,
			"    PFINDFIRSTACTIVATIONCONTEXTSECTION Context,\n    PVOID *SectionData,\n    ULONG *SectionLength",
			"    PFINDFIRSTACTIVATIONCONTEXTSECTION Context,\n    VOID CONST **SectionData,\n    ULONG *SectionLength",
			"sxsctxsrch.c FindNextActivationContextSection const",
		)
		return t

	ov["sxsctxsrch.c"] = write_overlay(XP_ROOT / "base/ntdll/sxsctxsrch.c", "ntdll/sxsctxsrch.c", patch_sxsctxsrch)

	link_sxs = OVERLAY_DIR / "ntdll/sxsstoragemap.c"
	if link_sxs.is_symlink() or link_sxs.exists():
		link_sxs.unlink()
	link_sxs.symlink_to((XP_ROOT / "base/ntdll/sxsstoragemap.c").resolve())
	ov["sxsstoragemap.c"] = link_sxs

	# 8. ldrapi.c: avoid duplicate DefaultExtension definition (extern declared in ldrp.h, defined in ldrsnap.c).
	ov["ldrapi.c"] = write_overlay(
		XP_ROOT / "base/ntdll/ldrapi.c",
		"ntdll/ldrapi.c",
		lambda t: replace_once(
			t,
			'static UNICODE_STRING DefaultExtension = RTL_CONSTANT_STRING(L".DLL");',
			'/* DefaultExtension is defined in ldrsnap.c */',
			"ldrapi.c duplicate DefaultExtension",
		),
	)

	# 9. smss.c: trace SmpInit / SmpExecuteInitialCommand progress to console/serial.
	def patch_smss(t: str) -> str:
		helper = (
			"static void SmpTrace(const char *fmt, ...) {\n"
			"    char a[160]; WCHAR w[160]; UNICODE_STRING u; va_list ap; int n, i;\n"
			"    va_start(ap, fmt); n = _vsnprintf(a, sizeof(a) - 1, fmt, ap); va_end(ap);\n"
			"    if (n < 0 || n >= (int)sizeof(a) - 1) n = (int)sizeof(a) - 1;\n"
			"    a[n] = 0; for (i = 0; i < n; i++) w[i] = (WCHAR)(UCHAR)a[i]; w[n] = 0;\n"
			"    u.Buffer = w; u.Length = (USHORT)(n * 2); u.MaximumLength = (USHORT)((n + 1) * 2);\n"
			"    NtDisplayString(&u);\n"
			"}\n"
		)
		t = replace_once(t, '#include "smsrvp.h"\n', '#include "smsrvp.h"\n#include <stdarg.h>\n#include <stdio.h>\n' + helper, "smss.c trace helper")
		t = replace_once(
			t,
			"        Status = SmpInit( &InitialCommand, &ProcessHandles[ 0 ] );\n",
			"        SmpTrace(\"[smss] calling SmpInit...\\n\");\n"
			"        Status = SmpInit( &InitialCommand, &ProcessHandles[ 0 ] );\n"
			"        SmpTrace(\"[smss] SmpInit returned 0x%08lx\\n\", Status);\n",
			"smss.c SmpInit trace",
		)
		t = replace_once(
			t,
			"            Status = SmpExecuteInitialCommand( 0L, &InitialCommand, &ProcessHandles[ 1 ], NULL );\n",
			"            SmpTrace(\"[smss] launching initial command...\\n\");\n"
			"            Status = SmpExecuteInitialCommand( 0L, &InitialCommand, &ProcessHandles[ 1 ], NULL );\n"
			"            SmpTrace(\"[smss] SmpExecuteInitialCommand returned 0x%08lx\\n\", Status);\n",
			"smss.c ExecInit trace",
		)
		t = replace_once(
			t,
			"            if (NT_SUCCESS( Status )) {\n"
			"                Parameters[ 1 ] = (ULONG)ProcessInfo.ExitStatus;\n",
			"            SmpTrace(\"[smss] terminating! qst=0x%08lx exit=0x%08lx who=%ls\\n\", Status, ProcessInfo.ExitStatus, UnicodeParameter.Buffer ? UnicodeParameter.Buffer : L\"?\");\n"
			"            if (NT_SUCCESS( Status )) {\n"
			"                Parameters[ 1 ] = (ULONG)ProcessInfo.ExitStatus;\n",
			"smss.c exit status trace",
		)
		return t

	ov["smss.c"] = write_overlay(XP_ROOT / "base/subsys/sm/server/smss.c", "smss/smss.c", patch_smss)

	return ov


def include_flags(extra: list[Path] | None = None) -> list[str]:
	dirs = [
		GEN_DIR / "inc",
		GEN_DIR / "rtl",
		GEN_DIR / "bugcodes",
		GEN_DIR / "ntiologc",
		*(extra or []),
		SRC_DIR / "base/ntos/rtl",
		SRC_DIR / "base/ntos/rtl/ppc",
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/inc",
		Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT/base/inc"),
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


def run_cmd(cmd: list[str], check: bool = True) -> subprocess.CompletedProcess[str]:
	return subprocess.run(cmd, text=True, capture_output=True, check=check)


def compile_one(job: tuple[Path, Path, list[str]]) -> tuple[Path, Path, int, str]:
	src, obj, flags = job
	obj.parent.mkdir(parents=True, exist_ok=True)
	cmd = [str(CLANG), *flags, "-c", str(src), "-o", str(obj)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	output = (res.stdout + res.stderr).strip()
	return src, obj, res.returncode, output


def parse_syscall_names(usrstubs_s: Path) -> list[str]:
	names: list[str] = []
	pat = re.compile(r"^USRSTUBS_ENTRY1\(\s*\d+\s*,\s*([A-Za-z0-9_]+)\s*,")
	for line in usrstubs_s.read_text().splitlines():
		m = pat.match(line.strip())
		if m:
			names.append(m.group(1))
	return names


def collect_defined_symbols(paths: list[Path]) -> set[str]:
	defined: set[str] = set()
	# Batch in chunks so argv stays short.
	chunk_size = 64
	for i in range(0, len(paths), chunk_size):
		chunk = [str(p) for p in paths[i : i + chunk_size]]
		res = run_cmd([str(LLVM_NM), "--defined-only", *chunk])
		for line in res.stdout.splitlines():
			parts = line.split()
			if len(parts) == 3 and parts[1] in ("T", "D", "R", "B", "C", "A"):
				sym = parts[2]
				if not sym.startswith("."):
					defined.add(sym)
	return defined


def parse_ntdlldef_candidates() -> list[str]:
	def_src = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT/base/ntdll/ntdlldef.src")
	cands: list[str] = []
	for raw in def_src.read_text(errors="replace").splitlines():
		line = raw.split("//", 1)[0].split(";", 1)[0].strip()
		if not line or line.startswith("#") or line == "EXPORTS":
			continue
		if "=" in line:
			continue
		tok = line.split()[0]
		if re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", tok):
			cands.append(tok)
	return cands


def generate_ntdll_def(
	def_path: Path,
	syscall_names: list[str],
	defined_syms: set[str],
) -> tuple[int, list[str]]:
	lines = [
		"LIBRARY ntdll.dll",
		"EXPORTS",
	]
	exported: set[str] = set()

	def add_export(name: str, suffix: str = "") -> None:
		if name in exported:
			return
		exported.add(name)
		lines.append(f"    {name}{suffix}")

	# 1. Mandatory kernel-looked-up user dispatchers.
	for sym in MANDATORY_KERNEL_EXPORTS:
		if sym not in defined_syms:
			raise RuntimeError(f"Missing mandatory kernel-looked-up export: {sym}")
		add_export(sym)

	# 2. All 284 Nt* and Zw* user-mode syscalls.
	for svc in syscall_names:
		for prefix in ("Nt", "Zw"):
			sym = f"{prefix}{svc}"
			if sym not in defined_syms:
				raise RuntimeError(f"Missing syscall symbol from usrstubs.s: {sym}")
			add_export(sym)

	# 3. Aliased exports whose target exists.
	for ext_name, int_name in ALIAS_EXPORTS:
		if int_name in defined_syms and ext_name not in exported:
			exported.add(ext_name)
			lines.append(f"    {ext_name} = {int_name}")

	# 4. Candidate exports from XP ntdlldef.src + PPC/core extras that exist in our objects/libcntpr.
	for sym in parse_ntdlldef_candidates() + EXTRA_EXPORTS:
		if sym in exported or sym not in defined_syms:
			continue
		if sym in DATA_EXPORTS:
			add_export(sym, " DATA")
		else:
			add_export(sym)

	missing_core = [s for s in MANDATORY_CORE_EXPORTS if s not in exported]
	if missing_core:
		raise RuntimeError(f"Missing mandatory core exports: {missing_core}")

	def_path.parent.mkdir(parents=True, exist_ok=True)
	def_path.write_text("\n".join(lines) + "\n")
	return len(exported), sorted(exported)


def verify_outputs(syscall_names: list[str]) -> None:
	print("[verify] inspecting out/ntdll.dll...")
	ntdll_info = run_cmd([
		str(LLVM_READOBJ),
		"--file-headers",
		"--sections",
		"--coff-imports",
		"--coff-exports",
		str(OUT_NTDLL),
	]).stdout

	if "ImageBase: 0x77F50000" not in ntdll_info:
		raise RuntimeError("ntdll.dll ImageBase is not 0x77F50000")
	if "ImportTableSize: 0x0" not in ntdll_info:
		raise RuntimeError("ntdll.dll must have zero external imports (ImportTableSize != 0x0)")

	exported_names = set(re.findall(r"^\s*Name:\s+([A-Za-z0-9_@$.]+)\s*$", ntdll_info, re.M))
	for sym in MANDATORY_KERNEL_EXPORTS:
		if sym not in exported_names:
			raise RuntimeError(f"ntdll.dll missing mandatory kernel export: {sym}")

	missing_sc = [
		f"{p}{svc}"
		for svc in syscall_names
		for p in ("Nt", "Zw")
		if f"{p}{svc}" not in exported_names
	]
	if missing_sc:
		raise RuntimeError(f"ntdll.dll missing {len(missing_sc)} syscall exports (e.g. {missing_sc[:5]})")

	print(
		f"[verify] ntdll.dll OK: {OUT_NTDLL.stat().st_size:,} bytes, "
		f"0 external imports, {len(exported_names)} exports "
		f"({len(MANDATORY_KERNEL_EXPORTS)}/5 kernel dispatchers, {len(syscall_names) * 2}/568 Nt/Zw syscalls)"
	)

	print("[verify] inspecting out/ppcprobe.exe...")
	probe_info = run_cmd([
		str(LLVM_READOBJ),
		"--file-headers",
		"--sections",
		"--coff-imports",
		str(OUT_PPCPROBE),
	]).stdout

	import_dlls = re.findall(r"^\s*Name:\s+(\S+\.dll)\s*$", probe_info, re.M | re.I)
	if [d.lower() for d in import_dlls] != ["ntdll.dll"]:
		raise RuntimeError(f"ppcprobe.exe imports unexpected DLLs: {import_dlls}")

	imported_syms = re.findall(r"^\s*Symbol:\s+([A-Za-z0-9_@$.]+)\s+\(", probe_info, re.M)
	if not imported_syms:
		raise RuntimeError("ppcprobe.exe has no imported symbols!")
	unresolved = [s for s in imported_syms if s not in exported_names]
	if unresolved:
		raise RuntimeError(f"ppcprobe.exe imports symbols missing from ntdll.dll: {unresolved}")

	m_ep = re.search(r"AddressOfEntryPoint:\s+0x([0-9A-Fa-f]+)", probe_info)
	m_base = re.search(r"ImageBase:\s+0x([0-9A-Fa-f]+)", probe_info)
	if not m_ep or not m_base:
		raise RuntimeError("Failed to read ppcprobe.exe entry point / image base")
	ep_rva = int(m_ep.group(1), 16)
	img_base = int(m_base.group(1), 16)
	if ep_rva == 0:
		raise RuntimeError("ppcprobe.exe AddressOfEntryPoint is 0")

	# Verify entry descriptor {code_va, toc_va} lies inside ppcprobe.exe's image range.
	raw = OUT_PPCPROBE.read_bytes()
	# Find section containing ep_rva via llvm-readobj output.
	sec_blocks = re.split(r"Section\s*\{", probe_info)[1:]
	code_va = toc_va = 0
	for blk in sec_blocks:
		m_va = re.search(r"VirtualAddress:\s+0x([0-9A-Fa-f]+)", blk)
		m_vs = re.search(r"VirtualSize:\s+0x([0-9A-Fa-f]+)", blk)
		m_raw = re.search(r"PointerToRawData:\s+0x([0-9A-Fa-f]+)", blk)
		if m_va and m_vs and m_raw:
			sva = int(m_va.group(1), 16)
			svs = int(m_vs.group(1), 16)
			sraw = int(m_raw.group(1), 16)
			if sva <= ep_rva < sva + svs:
				off = sraw + (ep_rva - sva)
				code_va = int.from_bytes(raw[off : off + 4], "little")
				toc_va = int.from_bytes(raw[off + 4 : off + 8], "little")
				break
	if not (img_base <= code_va < img_base + 0x100000 and img_base <= toc_va < img_base + 0x100000):
		raise RuntimeError(
			f"ppcprobe.exe entry descriptor invalid: ep_rva=0x{ep_rva:x} -> code=0x{code_va:08x}, toc=0x{toc_va:08x}"
		)

	print(
		f"[verify] ppcprobe.exe OK: {OUT_PPCPROBE.stat().st_size:,} bytes, "
		f"base=0x{img_base:08x}, entry_desc=0x{img_base + ep_rva:08x} -> "
		f"{{code=0x{code_va:08x}, toc=0x{toc_va:08x}}}, "
		f"imports={len(imported_syms)} symbols from ntdll.dll only: {', '.join(imported_syms)}"
	)


def main() -> int:
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC user-mode ntdll.dll and ppcprobe.exe")
	parser.add_argument("--clean", action="store_true", help="Clean usermode/obj before building")
	parser.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4, help="Parallel compile jobs")
	args = parser.parse_args()

	if args.clean and OBJ_DIR.exists():
		shutil.rmtree(OBJ_DIR)

	libcntpr = LIB_DIR / "libcntpr.lib"
	usrstubs_s = GEN_DIR / "syscalls/usrstubs.s"
	for req in (libcntpr, usrstubs_s, GEN_DIR / "inc/ksppc.h"):
		if not req.exists():
			print(f"[usermode] missing prerequisite: {req}", file=sys.stderr)
			return 1

	syscall_names = parse_syscall_names(usrstubs_s)
	if len(syscall_names) != 284:
		print(f"[usermode] expected 284 syscalls in usrstubs.s, got {len(syscall_names)}", file=sys.stderr)
		return 1

	overlays = generate_overlays()

	c_incs = include_flags([
		OVERLAY_DIR / "rtl",
		OVERLAY_DIR / "ntdll",
		XP_ROOT / "base/ntdll",
		XP_ROOT / "base/wmi/ntdll",
		SRC_DIR / "public/internal/ds/inc/crypto",
	])
	asm_incs = include_flags([SRC_DIR / "base/ntos/ke/ppc"])

	jobs: list[tuple[Path, Path, list[str]]] = []

	for fname in USER_RTL_C_SRCS:
		src = overlays.get(fname, SRC_DIR / "base/ntos/rtl" / fname)
		obj = OBJ_DIR / "rtl" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, NTDLL_C_FLAGS + c_incs))

	for fname in XP_NTDLL_C_SRCS:
		src = overlays.get(fname, XP_ROOT / "base/ntdll" / fname)
		obj = OBJ_DIR / "ntdll" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, NTDLL_C_FLAGS + c_incs))

	jobs.append((
		XP_ROOT / "base/ntdll/amd64/critsect.c",
		OBJ_DIR / "ntdll/critsect.obj",
		NTDLL_C_FLAGS + c_incs,
	))

	for fname in PPC_RTL_C_SRCS:
		src = PPC_DIR / "base/ntos/rtl/ppc" / fname
		obj = OBJ_DIR / "rtl_ppc" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, NTDLL_C_FLAGS + c_incs))

	for fname in PPC_RTL_ASM_SRCS:
		src = PPC_DIR / "base/ntos/rtl/ppc" / fname
		obj = OBJ_DIR / "rtl_ppc" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, ASM_FLAGS + asm_incs))

	for fname in NT4_DLL_PPC_ASM_SRCS:
		src = NT4_ROOT / "private/ntos/dll/ppc" / fname
		obj = OBJ_DIR / "dll_ppc" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, ASM_FLAGS + asm_incs))

	jobs.append((usrstubs_s, OBJ_DIR / "syscalls/usrstubs.obj", ASM_FLAGS + asm_incs))

	for fname in LOCAL_NTDLL_C_SRCS:
		src = LOCAL_SRC_DIR / fname
		obj = OBJ_DIR / "local" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, NTDLL_C_FLAGS + c_incs))

	print(f"[usermode] compiling {len(jobs)} ntdll units with {args.jobs} workers...")
	failures: list[tuple[Path, str]] = []
	ntdll_objs: list[Path] = []
	with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
		for src, obj, rc, output in pool.map(compile_one, jobs):
			if rc != 0:
				failures.append((src, output))
			else:
				ntdll_objs.append(obj)

	if failures:
		print(f"[usermode] FAILED: {len(failures)}/{len(jobs)} files failed:", file=sys.stderr)
		for src, out in failures:
			print(f"\n--- {src} ---\n{out}", file=sys.stderr)
		return 1

	defined_syms = collect_defined_symbols(ntdll_objs + [libcntpr])
	def_path = OBJ_DIR / "ntdll.def"
	exp_count, _ = generate_ntdll_def(def_path, syscall_names, defined_syms)
	print(f"[usermode] generated {def_path} ({exp_count} exports)")

	link_rsp = OBJ_DIR / "ntdll_link.rsp"
	link_rsp.write_text("\n".join(str(o) for o in ntdll_objs) + "\n")

	ntdll_cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/dll",
		"/noentry",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0x77F50000",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{def_path}",
		f"/implib:{OUT_NTDLL_LIB}",
		f"/out:{OUT_NTDLL}",
		f"@{link_rsp}",
		str(libcntpr),
	]
	print("[usermode] linking out/ntdll.dll + out/lib/ntdll.lib...")
	res = run_cmd(ntdll_cmd, check=False)
	if res.stdout:
		print(res.stdout)
	if res.stderr:
		print(res.stderr, file=sys.stderr)
	if res.returncode != 0:
		return res.returncode
	print(
		f"[usermode] OK {OUT_NTDLL} ({OUT_NTDLL.stat().st_size:,} bytes), "
		f"{OUT_NTDLL_LIB} ({OUT_NTDLL_LIB.stat().st_size:,} bytes)"
	)

	# Compile and link ppcprobe.exe against out/lib/ntdll.lib only (no _NTSYSTEM_!).
	probe_src = LOCAL_SRC_DIR / "ppcprobe.c"
	probe_obj = OBJ_DIR / "probe/ppcprobe.obj"
	probe_flags = BASE_C_FLAGS + include_flags()
	_, _, rc, output = compile_one((probe_src, probe_obj, probe_flags))
	if rc != 0:
		print(f"[usermode] ppcprobe.c compile FAILED:\n{output}", file=sys.stderr)
		return rc

	probe_cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0x01000000",
		"/entry:NtProcessStartup",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/out:{OUT_PPCPROBE}",
		str(probe_obj),
		str(OUT_NTDLL_LIB),
	]
	print("[usermode] linking out/ppcprobe.exe...")
	res = run_cmd(probe_cmd, check=False)
	if res.stdout:
		print(res.stdout)
	if res.stderr:
		print(res.stderr, file=sys.stderr)
	if res.returncode != 0:
		return res.returncode

	verify_outputs(syscall_names)

	# Build smdll.lib (used by both smss.exe and csrsrv.dll).
	smdll_incs = include_flags([XP_ROOT / "base/subsys/sm/inc"])
	smdll_flags = BASE_C_FLAGS + smdll_incs
	smdll_jobs = [
		(XP_ROOT / "base/subsys/sm/client" / fname, OBJ_DIR / "smdll" / f"{Path(fname).stem}.obj", smdll_flags)
		for fname in ("smcsup.c", "smstub.c")
	] + [
		(LOCAL_SRC_DIR / "interlocked_ppc.c", OBJ_DIR / "smdll/interlocked_ppc.obj", smdll_flags),
	]
	smdll_objs: list[Path] = []
	for job in smdll_jobs:
		src, obj, rc, output = compile_one(job)
		if rc != 0:
			print(f"[usermode] smdll FAILED ({src}):\n{output}", file=sys.stderr)
			return rc
		smdll_objs.append(obj)
	out_smdll_lib = LIB_DIR / "smdll.lib"
	run_cmd([str(LLVM_LIB), f"/out:{out_smdll_lib}", "/machine:ppc", *[str(o) for o in smdll_objs]])

	# Compile and link real XP smss.exe against out/lib/ntdll.lib + smdll.lib.
	smss_incs = include_flags([
		XP_ROOT / "base/subsys/sm/server",
		XP_ROOT / "base/subsys/sm/inc",
		XP_ROOT / "base/subsys/sm/sfc/files",
	])
	smss_flags = BASE_C_FLAGS + ["-ffreestanding"] + smss_incs
	smss_jobs = [
		(overlays.get(fname, XP_ROOT / "base/subsys/sm/server" / fname), OBJ_DIR / "smss" / f"{Path(fname).stem}.obj", smss_flags)
		for fname in SMSS_C_SRCS
	] + [
		(XP_ROOT / "base/urtl/startup.c", OBJ_DIR / "smss/startup.obj", smss_flags),
	]
	print(f"[usermode] compiling {len(smss_jobs)} smss.exe units...")
	smss_failures: list[tuple[Path, str]] = []
	smss_objs: list[Path] = []
	with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
		for src, obj, rc, output in pool.map(compile_one, smss_jobs):
			if rc != 0:
				smss_failures.append((src, output))
			else:
				smss_objs.append(obj)
	if smss_failures:
		print(f"[usermode] smss FAILED: {len(smss_failures)}/{len(smss_jobs)} files failed:", file=sys.stderr)
		for src, out in smss_failures:
			print(f"\n--- {src} ---\n{out}", file=sys.stderr)
		return 1

	smss_cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0x48580000",
		"/entry:NtProcessStartup",
		"/stack:262144,12288",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/out:{OUT_SMSS}",
		*[str(o) for o in smss_objs],
		str(out_smdll_lib),
		str(OUT_NTDLL_LIB),
		str(libcntpr),
	]
	print("[usermode] linking out/smss.exe...")
	res = run_cmd(smss_cmd, check=False)
	if res.stdout:
		print(res.stdout)
	if res.stderr:
		print(res.stderr, file=sys.stderr)
	if res.returncode != 0:
		return res.returncode
	print(f"[usermode] OK {OUT_SMSS} ({OUT_SMSS.stat().st_size:,} bytes)")
	return 0


if __name__ == "__main__":
	sys.exit(main())
