#!/usr/bin/env python3
"""Out-of-tree Clang/LLVM + Ninja build harness for Windows NT 5.1 (XP SP1) PowerPC."""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

HARNESS_DIR = Path(__file__).resolve().parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
NT4_ROOT = Path("/home/lucy/Code/sources/misc/winnt4")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_DLLTOOL = LLVM_BIN / "llvm-dlltool"
LLVM_NM = LLVM_BIN / "llvm-nm"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

PPC_DIR = HARNESS_DIR / "ppc"
OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
OBJ_DIR = OUT_DIR / "obj"
LIB_DIR = OUT_DIR / "lib"

# Symlink only the subtrees we actually read so out/src stays tiny and fast.
XP_SYMLINK_SUBTREES = [
	"base/ntos",
	"base/boot",
	"base/crts",
	"base/hals",
	"base/published",
	"base/inc",
	"base/urtl",
	"base/fs/fastfat",
	"base/win32/inc",
	"drivers/nlsmsg",
	"drivers/storage/ramdisk",
	"ds/security/base/lsa",
	"windows/appcompat/sdbapi",
	"public/sdk/inc",
	"public/ddk/inc",
	"public/halkit/inc",
	"public/oak/inc",
	"public/internal/base/inc",
	"public/internal/ds/inc",
	"public/internal/net/inc",
	"public/internal/windows/inc",
	"public/internal/sdktools/inc",
	"sdktools/gensrv",
]

# Linux case-sensitivity aliases needed by XP headers and sources.
CASE_ALIASES = [
	("public/sdk/inc/NtRtlStringAndBuffer.h", "ntrtlstringandbuffer.h"),
	("public/sdk/inc/NtRtlPath.h", "ntrtlpath.h"),
	("public/sdk/inc/NtDdFt.h", "ntddft.h"),
	("public/sdk/inc/IoEvent.h", "ioevent.h"),
	("base/inc/NtdllTrc.h", "ntdlltrc.h"),
	("base/ntos/inc/FsRtl.h", "fsrtl.h"),
	("base/ntos/fsrtl/FsRtlP.h", "fsrtlp.h"),
	("base/ntos/raw/RawProcs.h", "rawprocs.h"),
	("base/ntos/raw/RawStruc.h", "rawstruc.h"),
	("base/ntos/io/pnpmgr/IopFileUtil.h", "iopfileutil.h"),
]

# Note: do NOT pass -DNT_UP=0; XP checks #ifdef NT_UP, so MP leaves NT_UP undefined.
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
	"-D_NTSYSTEM_",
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


def symlink_tree(rel: str) -> None:
	src_root = XP_ROOT / rel
	dst_root = SRC_DIR / rel
	if not src_root.exists():
		return
	for dirpath, dirnames, filenames in os.walk(src_root):
		cur_src = Path(dirpath)
		rel_dir = cur_src.relative_to(XP_ROOT)
		cur_dst = SRC_DIR / rel_dir
		cur_dst.mkdir(parents=True, exist_ok=True)
		# Skip prebuilt foreign obj dirs to keep the forest fast and tiny.
		dirnames[:] = [d for d in dirnames if d.lower() not in ("obj", "objfre", "objchk")]
		for fname in filenames:
			src_file = cur_src / fname
			dst_file = cur_dst / fname
			if dst_file.exists() or dst_file.is_symlink():
				continue
			dst_file.symlink_to(src_file)


def write_patched(rel: str, transform) -> None:
	src_path = XP_ROOT / rel
	dst_path = SRC_DIR / rel
	dst_path.parent.mkdir(parents=True, exist_ok=True)
	original = src_path.read_text(errors="replace")
	updated = transform(original)
	if updated == original:
		raise RuntimeError(f"Patch transform made no changes to {rel}")
	if dst_path.is_symlink():
		dst_path.unlink()
	if not dst_path.exists() or dst_path.read_text(errors="replace") != updated:
		dst_path.write_text(updated)


def replace_once(text: str, old: str, new: str, label: str) -> str:
	if old not in text:
		raise RuntimeError(f"Expected snippet not found for {label}: {old!r}")
	if text.count(old) != 1:
		raise RuntimeError(f"Snippet matched {text.count(old)} times for {label}: {old!r}")
	return text.replace(old, new, 1)


def apply_xp_overlays() -> None:
	# 1. public/sdk/inc/nt.h: select ntppc.h and nxppc.h
	def patch_nt_h(t: str) -> str:
		t = replace_once(t, '#elif defined(_IA64_)\n#include "ntia64.h"\n', '#elif defined(_IA64_)\n#include "ntia64.h"\n\n#elif defined(_PPC_)\n#include "ntppc.h"\n', "nt.h ntppc")
		t = replace_once(t, '#elif defined(_IA64_)\n#include "nxia64.h"\n', '#elif defined(_IA64_)\n#include "nxia64.h"\n\n#elif defined(_PPC_)\n#include "nxppc.h"\n', "nt.h nxppc")
		return t
	write_patched("public/sdk/inc/nt.h", patch_nt_h)

	# 2. public/sdk/inc/ntppc.h: drop duplicate KSYSTEM_TIME and wire Clang barriers/TEB
	def patch_ntppc_h(t: str) -> str:
		t = re.sub(r"typedef struct _KSYSTEM_TIME \{.*?\} KSYSTEM_TIME, \*PKSYSTEM_TIME;", "/* KSYSTEM_TIME defined in ntkeapi.h */", t, count=1, flags=re.S)
		old_bar = (
			"#if defined(_M_PPC) && defined(_MSC_VER) && (_MSC_VER>=1000)\n"
			"void __emit( unsigned const __int32 );\n"
			"#define __builtin_eieio() __emit( 0x7C0006AC )\n"
			"#define __builtin_sync()  __emit( 0x7C0004AC )\n"
			"#define __builtin_isync() __emit( 0x4C00012C )\n"
		)
		new_bar = (
			"#if defined(__clang__) && defined(_M_PPC)\n"
			"void __builtin_isync(void);\n"
			"#define __builtin_eieio() __asm__ volatile(\"eieio\" ::: \"memory\")\n"
			"#define __builtin_sync()  __asm__ volatile(\"sync\" ::: \"memory\")\n"
			"#elif defined(_M_PPC) && defined(_MSC_VER) && (_MSC_VER>=1000)\n"
			"void __emit( unsigned const __int32 );\n"
			"#define __builtin_eieio() __emit( 0x7C0006AC )\n"
			"#define __builtin_sync()  __emit( 0x7C0004AC )\n"
			"#define __builtin_isync() __emit( 0x4C00012C )\n"
		)
		t = replace_once(t, old_bar, new_bar, "ntppc.h barriers")
		t = replace_once(
			t,
			"#define DEBUG_COMMAND_STRING_BREAKPOINT 25  // command string breakpoint",
			"#define DEBUG_COMMAND_STRING_BREAKPOINT 25  // command string breakpoint\n"
			"#define BREAKPOINT_BREAK          0\n"
			"#define BREAKPOINT_PRINT          1\n"
			"#define BREAKPOINT_PROMPT         2\n"
			"#define BREAKPOINT_LOAD_SYMBOLS   3\n"
			"#define BREAKPOINT_UNLOAD_SYMBOLS 4\n"
			"#define BREAKPOINT_COMMAND_STRING 5",
			"ntppc.h BREAKPOINT_",
		)
		return t
	write_patched("public/sdk/inc/ntppc.h", patch_ntppc_h)

	# 3. public/sdk/inc/winnt.h: enable DECLSPEC_IMPORT on _M_PPC, disable accidental WX86
	def patch_winnt_h(t: str) -> str:
		t = replace_once(
			t,
			"#if (defined(_M_IX86) || defined(_M_IA64) || defined(_M_AMD64)) && !defined(MIDL_PASS)",
			"#if (defined(_M_IX86) || defined(_M_IA64) || defined(_M_AMD64) || defined(_M_PPC)) && !defined(MIDL_PASS)",
			"winnt.h DECLSPEC_IMPORT",
		)
		t = replace_once(
			t,
			"#if !defined(_X86_) && !defined(_IA64_) && !defined(_AMD64_)\n#define WX86\n#endif",
			"#if !defined(_X86_) && !defined(_IA64_) && !defined(_AMD64_) && !defined(_PPC_)\n#define WX86\n#endif",
			"winnt.h WX86",
		)
		return t
	write_patched("public/sdk/inc/winnt.h", patch_winnt_h)

	# 4. public/sdk/inc/crt/stdarg.h: Clang varargs builtins on _M_PPC
	def patch_stdarg_h(t: str) -> str:
		old = (
			"#define va_start(ap,v)  ( ap = (va_list)_ADDRESSOF(v) + _INTSIZEOF(v) )\n"
			"#define va_arg(ap,t)    ( *(t *)((ap = (char *) (_ALIGNIT(ap, t) + _INTSIZEOF(t))) - _INTSIZEOF(t)) )\n"
			"#define va_end(ap)      ( ap = (va_list)0 )\n"
		)
		new = (
			"#if defined(__clang__)\n"
			"#define va_start(ap,v)  __builtin_va_start(ap, v)\n"
			"#define va_arg(ap,t)    __builtin_va_arg(ap, t)\n"
			"#define va_end(ap)      __builtin_va_end(ap)\n"
			"#else\n"
			+ old
			+ "#endif\n"
		)
		return replace_once(t, old, new, "stdarg.h clang va_start")
	write_patched("public/sdk/inc/crt/stdarg.h", patch_stdarg_h)

	# 5. public/sdk/inc/ntrtl.h: RtlExtendedMagicDivide + splay lvalue + prototypes
	def patch_ntrtl_h(t: str) -> str:
		t = replace_once(
			t,
			"#if defined(_X86_) || defined(_IA64_)\n\nDECLSPEC_DEPRECATED_DDK         // Use native __int64 math\nNTSYSAPI\nLARGE_INTEGER\nNTAPI\nRtlExtendedMagicDivide",
			"#if defined(_X86_) || defined(_IA64_) || defined(_PPC_)\n\nDECLSPEC_DEPRECATED_DDK         // Use native __int64 math\nNTSYSAPI\nLARGE_INTEGER\nNTAPI\nRtlExtendedMagicDivide",
			"ntrtl.h RtlExtendedMagicDivide",
		)
		t = replace_once(t, "    (PRTL_SPLAY_LINKS)(Links)->Parent \\", "    ((Links)->Parent) \\", "ntrtl.h RtlParent")
		t = replace_once(t, "    (PRTL_SPLAY_LINKS)(Links)->LeftChild \\", "    ((Links)->LeftChild) \\", "ntrtl.h RtlLeftChild")
		t = replace_once(t, "    (PRTL_SPLAY_LINKS)(Links)->RightChild \\", "    ((Links)->RightChild) \\", "ntrtl.h RtlRightChild")
		return t
	write_patched("public/sdk/inc/ntrtl.h", patch_ntrtl_h)

	# 5b. public/sdk/inc/ntdef.h: compile-time FIELD_OFFSET via __builtin_offsetof
	def patch_ntdef_h(t: str) -> str:
		return replace_once(
			t,
			"#define FIELD_OFFSET(type, field)    ((LONG)(LONG_PTR)&(((type *)0)->field))",
			"#define FIELD_OFFSET(type, field)    ((LONG)__builtin_offsetof(type, field))",
			"ntdef.h FIELD_OFFSET",
		)
	write_patched("public/sdk/inc/ntdef.h", patch_ntdef_h)

	# 6. public/internal/base/inc/arc.h: restore SYSTEM_BLOCK and PPC_LOADER_BLOCK
	def patch_arc_h(t: str) -> str:
		t = replace_once(
			t,
			"#elif defined(_IA64_)\n\nextern SYSTEM_PARAMETER_BLOCK GlobalSystemBlock;\n\n#define SYSTEM_BLOCK (&GlobalSystemBlock)\n",
			"#elif defined(_PPC_)\n\n#define SYSTEM_BLOCK ((PSYSTEM_PARAMETER_BLOCK)(KSEG0_BASE | 0x4000))\n\n#elif defined(_IA64_)\n\nextern SYSTEM_PARAMETER_BLOCK GlobalSystemBlock;\n\n#define SYSTEM_BLOCK (&GlobalSystemBlock)\n",
			"arc.h SYSTEM_BLOCK",
		)
		ppc_block = """typedef struct _PPC_LOADER_BLOCK {

#if defined(_PPC_)

    ULONG InterruptStack;
    ULONG FirstLevelDcacheSize;
    ULONG FirstLevelDcacheFillSize;
    ULONG FirstLevelIcacheSize;
    ULONG FirstLevelIcacheFillSize;
    ULONG HashedPageTable;
    ULONG PanicStack;
    ULONG PcrPage;
    ULONG PdrPage;
    ULONG SecondLevelDcacheSize;
    ULONG SecondLevelDcacheFillSize;
    ULONG SecondLevelIcacheSize;
    ULONG SecondLevelIcacheFillSize;
    ULONG PcrPage2;
    UCHAR IcacheMode;
    UCHAR DcacheMode;
    USHORT NumberCongruenceClasses;
    ULONG Kseg0Top;
    UCHAR MajorVersion;
    UCHAR MinorVersion;
    USHORT Reserved;
    ULONG HashedPageTableSize;
    PVOID PcrPagesDescriptor;
    PVOID KernelKseg0PagesDescriptor;
    ULONG MinimumBlockLength;
    ULONG MaximumBlockLength;

#else

    ULONG PlaceHolder;

#endif

} PPC_LOADER_BLOCK, *PPPC_LOADER_BLOCK;

"""
		t = replace_once(t, "typedef struct _LOADER_PARAMETER_EXTENSION {", ppc_block + "typedef struct _LOADER_PARAMETER_EXTENSION {", "arc.h PPC_LOADER_BLOCK")
		t = replace_once(
			t,
			"        IA64_LOADER_BLOCK Ia64;\n    } u;",
			"        IA64_LOADER_BLOCK Ia64;\n        PPC_LOADER_BLOCK Ppc;\n    } u;",
			"arc.h u.Ppc",
		)
		return t
	write_patched("public/internal/base/inc/arc.h", patch_arc_h)

	# 7. base/ntos/inc/ntos.h: include ppc.h
	def patch_ntos_h(t: str) -> str:
		return replace_once(
			t,
			'#elif defined(_IA64_)\n#include "ia64.h"\n',
			'#elif defined(_IA64_)\n#include "ia64.h"\n\n#elif defined(_PPC_)\n#include "ppc.h"\n',
			"ntos.h ppc.h",
		)
	write_patched("base/ntos/inc/ntos.h", patch_ntos_h)

	# 8. base/ntos/inc/ke.h: KPROCESS PPC PID/Sequence + IRQL declarations
	def patch_ke_h(t: str) -> str:
		t = replace_once(
			t,
			"#endif // _IA64_\n\n#if defined(_ALPHA_)\n",
			"#endif // _IA64_\n\n#if defined(_PPC_)\n\n    ULONG ProcessPid;\n    ULONG ProcessSequence;\n    ULONG SessionPid;\n\n#endif\n\n#if defined(_ALPHA_)\n",
			"ke.h KPROCESS PPC",
		)
		ppc_irql = """#elif defined(_PPC_)

NTHALAPI
VOID
KeLowerIrql (
    IN KIRQL NewIrql
    );

NTHALAPI
VOID
KeRaiseIrql (
    IN KIRQL NewIrql,
    OUT PKIRQL OldIrql
    );

NTKERNELAPI
KIRQL
KfRaiseIrql (
    IN KIRQL NewIrql
    );

NTKERNELAPI
KIRQL
KeRaiseIrqlToDpcLevel (
    VOID
    );

NTKERNELAPI
KIRQL
KeRaiseIrqlToSynchLevel (
    VOID
    );

#else"""
		t = replace_once(t, "#else\n\n#error \"no target architecture\"", ppc_irql + "\n\n#error \"no target architecture\"", "ke.h IRQL")
		return t
	write_patched("base/ntos/inc/ke.h", patch_ke_h)

	# 9. base/ntos/inc/ex.h: FastMutex declarations for _PPC_
	def patch_ex_h(t: str) -> str:
		return replace_once(
			t,
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_AMD64_)\n\nNTKERNELAPI\nVOID\nFASTCALL\nExAcquireFastMutex",
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_AMD64_) || defined(_PPC_)\n\nNTKERNELAPI\nVOID\nFASTCALL\nExAcquireFastMutex",
			"ex.h FastMutex",
		)
	write_patched("base/ntos/inc/ex.h", patch_ex_h)

	# 10. base/ntos/inc/hal.h: cache/DMA exports for _PPC_
	def patch_hal_h(t: str) -> str:
		return replace_once(
			t,
			"#if defined(_ALPHA_) || defined(_IA64_)         // ntddk ntifs ntndis ntosp",
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_PPC_) // ntddk ntifs ntndis ntosp",
			"hal.h cache/DMA",
		)
	write_patched("base/ntos/inc/hal.h", patch_hal_h)

	# 11. base/ntos/mm/mi.h: include mippc.h and expose MmWorkingSetList
	def patch_mi_h(t: str) -> str:
		t = replace_once(
			t,
			'#elif defined(_IA64_)\n#include "..\\mm\\ia64\\miia64.h"\n',
			'#elif defined(_IA64_)\n#include "..\\mm\\ia64\\miia64.h"\n\n#elif defined(_PPC_)\n#include "../mm/ppc/mippc.h"\n',
			"mi.h mippc.h",
		)
		t = replace_once(
			t,
			"#if defined(_X86_)\nextern PMMWSL MmWorkingSetList;\n#endif",
			"#if defined(_X86_) || defined(_PPC_)\nextern PMMWSL MmWorkingSetList;\n#endif",
			"mi.h MmWorkingSetList",
		)
		return t
	write_patched("base/ntos/mm/mi.h", patch_mi_h)

	# 12. base/ntos/init/ntoskrnl.src: export RtlExtendedMagicDivide on _PPC_
	def patch_ntoskrnl_src(t: str) -> str:
		return replace_once(
			t,
			"#if defined(_X86_) || defined(_IA64_)\n    RtlExtendedMagicDivide",
			"#if defined(_X86_) || defined(_IA64_) || defined(_PPC_)\n    RtlExtendedMagicDivide",
			"ntoskrnl.src RtlExtendedMagicDivide",
		)
	write_patched("base/ntos/init/ntoskrnl.src", patch_ntoskrnl_src)

	# 13. public/sdk/inc/crt/excpt.h: C SEH keyword macros (try/except/finally/leave)
	def patch_excpt_h(t: str) -> str:
		return replace_once(
			t,
			"#define GetExceptionCode            _exception_code",
			"#if !defined(__cplusplus)\n#define try                         __try\n#define except                      __except\n#define finally                     __finally\n#define leave                       __leave\n#endif\n#define GetExceptionCode            _exception_code",
			"excpt.h SEH keywords",
		)
	write_patched("public/sdk/inc/crt/excpt.h", patch_excpt_h)

	# 14. public/sdk/inc/align.h: _PPC_ 8-byte ALIGN_WORST
	def patch_align_h(t: str) -> str:
		return replace_once(
			t,
			"#elif defined(_ALPHA_)",
			"#elif defined(_PPC_)\n#define ALIGN_WORST             8\n#elif defined(_ALPHA_)",
			"align.h PPC",
		)
	write_patched("public/sdk/inc/align.h", patch_align_h)

	# 15. public/sdk/inc/mce.h: expose MCA_EXCEPTION types for WMI on _PPC_
	def patch_mce_h(t: str) -> str:
		t = replace_once(
			t,
			"#if defined(_X86_) || defined(_IA64_) || defined(_AMD64_)",
			"#if defined(_X86_) || defined(_IA64_) || defined(_AMD64_) || defined(_PPC_)",
			"mce.h top",
		)
		t = replace_once(
			t,
			"#if defined(_X86_)\n\n//\n// STATUS register for each MCA bank.",
			"#if defined(_X86_) || defined(_PPC_)\n\n//\n// STATUS register for each MCA bank.",
			"mce.h MCI_STATS",
		)
		t = replace_once(
			t,
			"#if defined(_X86_) || defined(_AMD64_)",
			"#if defined(_X86_) || defined(_AMD64_) || defined(_PPC_)",
			"mce.h struct",
		)
		return t
	write_patched("public/sdk/inc/mce.h", patch_mce_h)

	# 16. public/halkit/inc/ntdbg.h & public/sdk/inc/ntdbg.h: PPC KD control structs
	def patch_ntdbg_h(t: str) -> str:
		return replace_once(
			t,
			"#elif defined(_AMD64_)\ntypedef AMD64_DBGKD_CONTROL_REPORT DBGKD_CONTROL_REPORT;\ntypedef AMD64_DBGKD_CONTROL_SET    DBGKD_CONTROL_SET;\n#endif",
			"#elif defined(_AMD64_)\ntypedef AMD64_DBGKD_CONTROL_REPORT DBGKD_CONTROL_REPORT;\ntypedef AMD64_DBGKD_CONTROL_SET    DBGKD_CONTROL_SET;\n#elif defined(_PPC_)\ntypedef ALPHA_DBGKD_CONTROL_REPORT DBGKD_CONTROL_REPORT;\ntypedef struct _PPC_DBGKD_CONTROL_SET {\n    ULONG Continue;\n    ULONG CurrentSymbolStart;\n    ULONG CurrentSymbolEnd;\n} DBGKD_CONTROL_SET;\n#endif",
			"ntdbg.h PPC control report/set",
		)
	write_patched("public/halkit/inc/ntdbg.h", patch_ntdbg_h)
	write_patched("public/internal/sdktools/inc/ntdbg.h", patch_ntdbg_h)

	# 17. public/internal/base/inc/ntosp.h: PPC arch definitions + IRQL/FastMutex selectors
	def patch_ntosp_h(t: str) -> str:
		ppc_ntosp = """
#if defined(_PPC_)
typedef ULONG PFN_COUNT;
typedef LONG SPFN_NUMBER, *PSPFN_NUMBER;
typedef ULONG PFN_NUMBER, *PPFN_NUMBER;
#define PAGE_SIZE 0x1000
#define PAGE_SHIFT 12L
#define ALLOC_PRAGMA 1
#define ALLOC_DATA_PRAGMA 1
#define FLUSH_MULTIPLE_MAXIMUM 48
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
#define KIPCR 0xffffd000
#define KIPCR2 0xffffe000
#define SharedUserData ((KUSER_SHARED_DATA * const)KIPCR2)
NTHALAPI VOID KeLowerIrql(IN KIRQL NewIrql);
NTHALAPI VOID KeRaiseIrql(IN KIRQL NewIrql, OUT PKIRQL OldIrql);
NTKERNELAPI KIRQL KfRaiseIrql(IN KIRQL NewIrql);
NTKERNELAPI KIRQL KeRaiseIrqlToDpcLevel(VOID);
NTKERNELAPI KIRQL KeRaiseIrqlToSynchLevel(VOID);
NTKERNELAPI KIRQL KeGetCurrentIrql(VOID);
NTKERNELAPI struct _KTHREAD *KeGetCurrentThread(VOID);
NTKERNELAPI VOID KeFlushIoBuffers(IN PMDL Mdl, IN BOOLEAN ReadOperation, IN BOOLEAN DmaOperation);
#define ExAcquireSpinLock(Lock, OldIrql) KeAcquireSpinLock((Lock), (OldIrql))
#define ExReleaseSpinLock(Lock, OldIrql) KeReleaseSpinLock((Lock), (OldIrql))
#define ExAcquireSpinLockAtDpcLevel(Lock) KeAcquireSpinLockAtDpcLevel(Lock)
#define ExReleaseSpinLockFromDpcLevel(Lock) KeReleaseSpinLockFromDpcLevel(Lock)
#endif
"""
		t = replace_once(
			t,
			"#endif // defined(_IA64_)\n",
			"#endif // defined(_IA64_)\n" + ppc_ntosp,
			"ntosp.h PPC block",
		)
		t = replace_once(
			t,
			"#elif defined(_AMD64_)\n\n//\n// These function are defined in amd64.h for the AMD64 platform.\n//\n\n#else\n\n#error \"no target architecture\"",
			"#elif defined(_AMD64_) || defined(_PPC_)\n\n// Defined in arch header.\n\n#else\n\n#error \"no target architecture\"",
			"ntosp.h IRQL",
		)
		t = replace_once(
			t,
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_AMD64_)\n\nNTKERNELAPI\nVOID\nFASTCALL\nExAcquireFastMutex",
			"#if defined(_ALPHA_) || defined(_IA64_) || defined(_AMD64_) || defined(_PPC_)\n\nNTKERNELAPI\nVOID\nFASTCALL\nExAcquireFastMutex",
			"ntosp.h FastMutex",
		)
		return t
	write_patched("public/internal/base/inc/ntosp.h", patch_ntosp_h)

	# 18. base/ntos/rtl/ntrtlp.h: include ppc/ntrtlppc.h
	def patch_ntrtlp_h(t: str) -> str:
		return replace_once(
			t,
			'#elif defined(_IA64_)\n#include "ia64\\ntrtli64.h"\n',
			'#elif defined(_IA64_)\n#include "ia64\\ntrtli64.h"\n\n#elif defined(_PPC_)\n#include "ppc/ntrtlppc.h"\n',
			"ntrtlp.h PPC",
		)
	write_patched("base/ntos/rtl/ntrtlp.h", patch_ntrtlp_h)

	# 19. base/ntos/kd64/kdp.h: include ppc/kdpcpu.h
	def patch_kdp_h(t: str) -> str:
		return replace_once(
			t,
			"#elif defined(_IA64_)",
			"#elif defined(_PPC_)\n#include \"ppc/kdpcpu.h\"\n#elif defined(_IA64_)",
			"kdp.h PPC",
		)
	write_patched("base/ntos/kd64/kdp.h", patch_kdp_h)

	# 20. Common kernel C arch switches for _PPC_
	def patch_apcsup_c(t: str) -> str:
		return replace_once(
			t,
			"#else\n#error \"No Target Architecture\"\n#endif",
			"#elif defined(_PPC_)\n        if ((TrapFrame->Iar >= (ULONG)&ExpInterlockedPopEntrySListResume) &&\n            (TrapFrame->Iar <= (ULONG)&ExpInterlockedPopEntrySListEnd)) {\n            TrapFrame->Iar = (ULONG)&ExpInterlockedPopEntrySListResume;\n        }\n#else\n#error \"No Target Architecture\"\n#endif",
			"ke/apcsup.c PPC",
		)
	write_patched("base/ntos/ke/apcsup.c", patch_apcsup_c)

	def patch_bugcheck_c(t: str) -> str:
		t = replace_once(
			t,
			"#elif defined(_IA64_)\n\n#define PROGRAM_COUNTER(_trapframe) ((_trapframe)->StIIP)",
			"#elif defined(_IA64_)\n\n#define PROGRAM_COUNTER(_trapframe) ((_trapframe)->StIIP)\n\n#elif defined(_PPC_)\n\n#define PROGRAM_COUNTER(_trapframe) ((_trapframe)->Iar)",
			"ke/bugcheck.c PPC",
		)
		return t
	write_patched("base/ntos/ke/bugcheck.c", patch_bugcheck_c)
	write_patched("base/ntos/init/bootvid.c", lambda t: replace_once(
		t,
		"    } else {\n\n        return FALSE;\n    }",
		"    } else if (InbvDisplayDebugStrings && Str != NULL) {\n        HalDisplayString(Str);\n        return TRUE;\n    } else {\n\n        return FALSE;\n    }",
		"init/bootvid.c Phase0 HalDisplayString fallback",
	))

	def patch_sysptes_c(t: str) -> str:
		t = t.replace("#elif defined(_X86_)", "#elif defined(_X86_) || defined(_PPC_)")
		return t
	write_patched("base/ntos/mm/sysptes.c", patch_sysptes_c)

	def patch_nbqueue_c(t: str) -> str:
		t = t.replace("#elif defined(_X86_)", "#elif defined(_X86_) || defined(_PPC_)")
		return t
	write_patched("base/ntos/ex/nbqueue.c", patch_nbqueue_c)

	def patch_ps_create_c(t: str) -> str:
		return replace_once(
			t,
			"#elif defined(_X86_)\n\n            Thread->Win32StartAddress = (PVOID)ThreadContext->Eax;",
			"#elif defined(_X86_)\n\n            Thread->Win32StartAddress = (PVOID)ThreadContext->Eax;\n\n#elif defined(_PPC_)\n\n            Thread->Win32StartAddress = (PVOID)ThreadContext->Gpr3;",
			"ps/create.c PPC",
		)
	write_patched("base/ntos/ps/create.c", patch_ps_create_c)

	def patch_mm_debugsup_c(t: str) -> str:
		return t.replace("#if defined(NT_UP) || defined(_IA64_)", "#if defined(NT_UP) || defined(_IA64_) || defined(_PPC_)")
	write_patched("base/ntos/mm/debugsup.c", patch_mm_debugsup_c)

	def patch_mm_mmfault_c(t: str) -> str:
		return replace_once(
			t,
			"        if (PointerPde->u.Hard.Valid == 1) {\n            if (PointerPde->u.Hard.LargePage == 1) {\n                return STATUS_SUCCESS;\n            }\n        }",
			"#if !defined(_PPC_)\n        if (PointerPde->u.Hard.Valid == 1) {\n            if (PointerPde->u.Hard.LargePage == 1) {\n                return STATUS_SUCCESS;\n            }\n        }\n#endif",
			"mm/mmfault.c PPC LargePage",
		)
	write_patched("base/ntos/mm/mmfault.c", patch_mm_mmfault_c)

	def patch_mm_specpool_c(t: str) -> str:
		return replace_once(
			t,
			"#if defined (_X86_)\nextern ULONG MiExtraPtes1;\nKSPIN_LOCK MiSpecialPoolLock;\n#endif",
			"#if defined (_X86_) || defined (_PPC_)\nextern ULONG MiExtraPtes1;\nKSPIN_LOCK MiSpecialPoolLock;\n#endif",
			"mm/specpool.c PPC lock",
		)
	write_patched("base/ntos/mm/specpool.c", patch_mm_specpool_c)

	def patch_vfstack_c(t: str) -> str:
		return replace_once(
			t,
			"#if !defined(_WIN64)\n    KIRQL oldIrql;",
			"#if defined(_X86_)\n    KIRQL oldIrql;",
			"verifier/vfstack.c x86 asm guard",
		)
	write_patched("base/ntos/verifier/vfstack.c", patch_vfstack_c)

	# 21. Remaining XP PPC switches & Clang strict C fixes across common kernel files
	def patch_init_c(t: str) -> str:
		t = replace_once(
			t,
			"#elif defined(_IA64_)\n\n        SharedUserData->ImageNumberLow = IMAGE_FILE_MACHINE_IA64;\n        SharedUserData->ImageNumberHigh = IMAGE_FILE_MACHINE_IA64;",
			"#elif defined(_IA64_)\n\n        SharedUserData->ImageNumberLow = IMAGE_FILE_MACHINE_IA64;\n        SharedUserData->ImageNumberHigh = IMAGE_FILE_MACHINE_IA64;\n\n#elif defined(_PPC_)\n\n        SharedUserData->ImageNumberLow = IMAGE_FILE_MACHINE_POWERPC;\n        SharedUserData->ImageNumberHigh = IMAGE_FILE_MACHINE_POWERPC;",
			"init.c PPC ImageNumber",
		)
		return t
	write_patched("base/ntos/init/init.c", patch_init_c)
	write_patched("base/ntos/io/iomgr/dumpctl.h", lambda t: replace_once(
		t,
		"#elif defined(_IA64_)\n\n#define PROGRAM_COUNTER(_context)   ((_context)->StIIP)\n#define STACK_POINTER(_context)     ((_context)->IntSp)\n#define CURRENT_IMAGE_TYPE()        IMAGE_FILE_MACHINE_IA64\n#define PaeEnabled() (FALSE)",
		"#elif defined(_IA64_)\n\n#define PROGRAM_COUNTER(_context)   ((_context)->StIIP)\n#define STACK_POINTER(_context)     ((_context)->IntSp)\n#define CURRENT_IMAGE_TYPE()        IMAGE_FILE_MACHINE_IA64\n#define PaeEnabled() (FALSE)\n\n#elif defined(_PPC_)\n\n#define PROGRAM_COUNTER(_context)   ((_context)->Iar)\n#define STACK_POINTER(_context)     ((_context)->Gpr1)\n#define CURRENT_IMAGE_TYPE()        IMAGE_FILE_MACHINE_POWERPC\n#define PaeEnabled() (FALSE)",
		"dumpctl.h PPC",
	))
	write_patched("base/ntos/mm/mapcache.c", lambda t: t.replace(
		"#if defined (_WIN64)\n    if (MI_DETERMINE_OWNER (PointerPte) == 0) {",
		"#if defined (_WIN64) || defined (_PPC_)\n    if (MI_DETERMINE_OWNER (PointerPte) == 0) {",
	))
	write_patched("base/ntos/wmi/dataprov.c", lambda t: replace_once(
		t,
		"#if  defined(_AMD64_) || defined(_IA64_) || defined(i386) || defined(MEMPHIS)\n    SmbiosDataGuidIndex,",
		"#if  defined(_AMD64_) || defined(_IA64_) || defined(i386) || defined(MEMPHIS) || defined(_PPC_)\n    SmbiosDataGuidIndex,",
		"wmi/dataprov.c PPC enum",
	))
	def patch_kddata_c(t: str) -> str:
		t = replace_once(
			t,
			"#elif defined(_M_IA64)\n\n    DBGKD_VERS_FLAG_HSS| DBGKD_VERS_FLAG_PTR64 | DBGKD_VERS_FLAG_DATA,\n    IMAGE_FILE_MACHINE_IA64,",
			"#elif defined(_M_IA64)\n\n    DBGKD_VERS_FLAG_HSS| DBGKD_VERS_FLAG_PTR64 | DBGKD_VERS_FLAG_DATA,\n    IMAGE_FILE_MACHINE_IA64,\n\n#elif defined(_M_PPC)\n\n    DBGKD_VERS_FLAG_DATA,\n    IMAGE_FILE_MACHINE_POWERPC,",
			"kddata.c KdVersionBlock PPC",
		)
		start = t.index("KDDEBUGGER_DATA64 KdDebuggerDataBlock = {")
		end = t.index("};\n\n//\n// Initialize the component name debug print filter table.", start) + 2
		ppc_block = """#if defined(_PPC_)
KDDEBUGGER_DATA64 KdDebuggerDataBlock = {
    {0},
    0, 0, 0,
    (USHORT)FIELD_OFFSET(KTHREAD, CallbackStack),
    (USHORT)FIELD_OFFSET(KCALLOUT_FRAME, CbStk),
    0,
    0,
};

VOID
KdpInitializeDebuggerDataBlock(
    VOID
    )
{
    KdDebuggerDataBlock.BreakpointWithStatus = (ULONG64)(LONG_PTR)RtlpBreakWithStatusInstruction;
    KdDebuggerDataBlock.KiCallUserMode = (ULONG64)(LONG_PTR)KiCallUserMode;
    KdDebuggerDataBlock.PsLoadedModuleList = (ULONG64)(LONG_PTR)&PsLoadedModuleList;
    KdDebuggerDataBlock.PsActiveProcessHead = (ULONG64)(LONG_PTR)&PsActiveProcessHead;
    KdDebuggerDataBlock.PspCidTable = (ULONG64)(LONG_PTR)&PspCidTable;
    KdDebuggerDataBlock.ExpSystemResourcesList = (ULONG64)(LONG_PTR)&ExpSystemResourcesList;
    KdDebuggerDataBlock.ExpPagedPoolDescriptor = (ULONG64)(LONG_PTR)&ExpPagedPoolDescriptor;
    KdDebuggerDataBlock.ExpNumberOfPagedPools = (ULONG64)(LONG_PTR)&ExpNumberOfPagedPools;
    KdDebuggerDataBlock.KeTimeIncrement = (ULONG64)(LONG_PTR)&KeTimeIncrement;
    KdDebuggerDataBlock.KeBugCheckCallbackListHead = (ULONG64)(LONG_PTR)&KeBugCheckCallbackListHead;
    KdDebuggerDataBlock.KiBugcheckData = (ULONG64)(LONG_PTR)KiBugCheckData;
    KdDebuggerDataBlock.IopErrorLogListHead = (ULONG64)(LONG_PTR)&IopErrorLogListHead;
    KdDebuggerDataBlock.ObpRootDirectoryObject = (ULONG64)(LONG_PTR)&ObpRootDirectoryObject;
    KdDebuggerDataBlock.ObpTypeObjectType = (ULONG64)(LONG_PTR)&ObpTypeObjectType;
    KdDebuggerDataBlock.MmSystemCacheStart = (ULONG64)(LONG_PTR)&MmSystemCacheStart;
    KdDebuggerDataBlock.MmSystemCacheEnd = (ULONG64)(LONG_PTR)&MmSystemCacheEnd;
    KdDebuggerDataBlock.MmSystemCacheWs = (ULONG64)(LONG_PTR)&MmSystemCacheWs;
    KdDebuggerDataBlock.MmPfnDatabase = (ULONG64)(LONG_PTR)&MmPfnDatabase;
    KdDebuggerDataBlock.MmSystemPtesStart = (ULONG64)(LONG_PTR)MmSystemPtesStart;
    KdDebuggerDataBlock.MmSystemPtesEnd = (ULONG64)(LONG_PTR)MmSystemPtesEnd;
    KdDebuggerDataBlock.MmSubsectionBase = (ULONG64)(LONG_PTR)&MmSubsectionBase;
    KdDebuggerDataBlock.MmNumberOfPagingFiles = (ULONG64)(LONG_PTR)&MmNumberOfPagingFiles;
    KdDebuggerDataBlock.MmLowestPhysicalPage = (ULONG64)(LONG_PTR)&MmLowestPhysicalPage;
    KdDebuggerDataBlock.MmHighestPhysicalPage = (ULONG64)(LONG_PTR)&MmHighestPhysicalPage;
    KdDebuggerDataBlock.MmNumberOfPhysicalPages = (ULONG64)(LONG_PTR)&MmNumberOfPhysicalPages;
    KdDebuggerDataBlock.MmMaximumNonPagedPoolInBytes = (ULONG64)(LONG_PTR)&MmMaximumNonPagedPoolInBytes;
    KdDebuggerDataBlock.MmNonPagedSystemStart = (ULONG64)(LONG_PTR)&MmNonPagedSystemStart;
    KdDebuggerDataBlock.MmNonPagedPoolStart = (ULONG64)(LONG_PTR)&MmNonPagedPoolStart;
    KdDebuggerDataBlock.MmNonPagedPoolEnd = (ULONG64)(LONG_PTR)&MmNonPagedPoolEnd;
    KdDebuggerDataBlock.MmPagedPoolStart = (ULONG64)(LONG_PTR)&MmPagedPoolStart;
    KdDebuggerDataBlock.MmPagedPoolEnd = (ULONG64)(LONG_PTR)&MmPagedPoolEnd;
    KdDebuggerDataBlock.MmPagedPoolInformation = (ULONG64)(LONG_PTR)&MmPagedPoolInfo;
    KdDebuggerDataBlock.MmPageSize = (ULONG64)PAGE_SIZE;
    KdDebuggerDataBlock.MmSizeOfPagedPoolInBytes = (ULONG64)(LONG_PTR)&MmSizeOfPagedPoolInBytes;
    KdDebuggerDataBlock.MmTotalCommitLimit = (ULONG64)(LONG_PTR)&MmTotalCommitLimit;
    KdDebuggerDataBlock.MmTotalCommittedPages = (ULONG64)(LONG_PTR)&MmTotalCommittedPages;
    KdDebuggerDataBlock.MmSharedCommit = (ULONG64)(LONG_PTR)&MmSharedCommit;
    KdDebuggerDataBlock.MmDriverCommit = (ULONG64)(LONG_PTR)&MmDriverCommit;
    KdDebuggerDataBlock.MmProcessCommit = (ULONG64)(LONG_PTR)&MmProcessCommit;
    KdDebuggerDataBlock.MmPagedPoolCommit = (ULONG64)(LONG_PTR)&MmPagedPoolCommit;
    KdDebuggerDataBlock.MmZeroedPageListHead = (ULONG64)(LONG_PTR)&MmZeroedPageListHead;
    KdDebuggerDataBlock.MmFreePageListHead = (ULONG64)(LONG_PTR)&MmFreePageListHead;
    KdDebuggerDataBlock.MmStandbyPageListHead = (ULONG64)(LONG_PTR)&MmStandbyPageListHead;
    KdDebuggerDataBlock.MmModifiedPageListHead = (ULONG64)(LONG_PTR)&MmModifiedPageListHead;
    KdDebuggerDataBlock.MmModifiedNoWritePageListHead = (ULONG64)(LONG_PTR)&MmModifiedNoWritePageListHead;
    KdDebuggerDataBlock.MmAvailablePages = (ULONG64)(LONG_PTR)&MmAvailablePages;
    KdDebuggerDataBlock.MmResidentAvailablePages = (ULONG64)(LONG_PTR)&MmResidentAvailablePages;
    KdDebuggerDataBlock.PoolTrackTable = (ULONG64)(LONG_PTR)&PoolTrackTable;
    KdDebuggerDataBlock.NonPagedPoolDescriptor = (ULONG64)(LONG_PTR)&NonPagedPoolDescriptor;
    KdDebuggerDataBlock.MmHighestUserAddress = (ULONG64)(LONG_PTR)&MmHighestUserAddress;
    KdDebuggerDataBlock.MmSystemRangeStart = (ULONG64)(LONG_PTR)&MmSystemRangeStart;
    KdDebuggerDataBlock.MmUserProbeAddress = (ULONG64)(LONG_PTR)&MmUserProbeAddress;
    KdDebuggerDataBlock.KdPrintCircularBuffer = (ULONG64)(LONG_PTR)KdPrintCircularBuffer;
    KdDebuggerDataBlock.KdPrintCircularBufferEnd = (ULONG64)(LONG_PTR)(KdPrintCircularBuffer + sizeof(KdPrintCircularBuffer));
    KdDebuggerDataBlock.KdPrintWritePointer = (ULONG64)(LONG_PTR)&KdPrintWritePointer;
    KdDebuggerDataBlock.KdPrintRolloverCount = (ULONG64)(LONG_PTR)&KdPrintRolloverCount;
    KdDebuggerDataBlock.MmLoadedUserImageList = (ULONG64)(LONG_PTR)&MmLoadedUserImageList;
    KdDebuggerDataBlock.NtBuildLab = (ULONG64)(LONG_PTR)NtBuildLab;
    KdDebuggerDataBlock.KiProcessorBlock = (ULONG64)(LONG_PTR)KiProcessorBlock;
    KdDebuggerDataBlock.MmUnloadedDrivers = (ULONG64)(LONG_PTR)&MmUnloadedDrivers;
    KdDebuggerDataBlock.MmLastUnloadedDriver = (ULONG64)(LONG_PTR)&MmLastUnloadedDriver;
    KdDebuggerDataBlock.MmTriageActionTaken = (ULONG64)(LONG_PTR)&MmTriageActionTaken;
    KdDebuggerDataBlock.MmSpecialPoolTag = (ULONG64)(LONG_PTR)&MmSpecialPoolTag;
    KdDebuggerDataBlock.KernelVerifier = (ULONG64)(LONG_PTR)&KernelVerifier;
    KdDebuggerDataBlock.MmVerifierData = (ULONG64)(LONG_PTR)&MmVerifierData;
    KdDebuggerDataBlock.MmAllocatedNonPagedPool = (ULONG64)(LONG_PTR)&MmAllocatedNonPagedPool;
    KdDebuggerDataBlock.MmPeakCommitment = (ULONG64)(LONG_PTR)&MmPeakCommitment;
    KdDebuggerDataBlock.MmTotalCommitLimitMaximum = (ULONG64)(LONG_PTR)&MmTotalCommitLimitMaximum;
    KdDebuggerDataBlock.CmNtCSDVersion = (ULONG64)(LONG_PTR)&CmNtCSDVersion;
    KdDebuggerDataBlock.MmPhysicalMemoryBlock = (ULONG64)(LONG_PTR)&MmPhysicalMemoryBlock;
    KdDebuggerDataBlock.MmSessionBase = (ULONG64)(LONG_PTR)&MmSessionBase;
    KdDebuggerDataBlock.MmSessionSize = (ULONG64)(LONG_PTR)&MmSessionSize;
}
#else
""" + t[start:end] + "\n#endif"
		t = t[:start] + ppc_block + t[end:]
		t = replace_once(
			t,
			'#else\n\n#error "no target architecture"',
			'#elif defined(_PPC_)\n\nC_ASSERT(PAGE_SIZE == 0x1000);\nC_ASSERT(sizeof(CONTEXT) == 464);\n\n#else\n\n#error "no target architecture"',
			"kddata.c PPC C_ASSERT",
		)
		return t
	write_patched("base/ntos/kd64/kddata.c", patch_kddata_c)
	write_patched("public/sdk/inc/ntxcapi.h", lambda t: replace_once(
		t,
		"#elif defined(_IA64_)\n\nNTSYSAPI\nVOID\nNTAPI\nRtlUnwind2 (\n    IN FRAME_POINTERS TargetFrame OPTIONAL,\n    IN PVOID TargetIp OPTIONAL,\n    IN PEXCEPTION_RECORD ExceptionRecord OPTIONAL,\n    IN PVOID ReturnValue,\n    IN PCONTEXT ContextRecord\n    );\n\n#endif",
		"#elif defined(_IA64_)\n\nNTSYSAPI\nVOID\nNTAPI\nRtlUnwind2 (\n    IN FRAME_POINTERS TargetFrame OPTIONAL,\n    IN PVOID TargetIp OPTIONAL,\n    IN PEXCEPTION_RECORD ExceptionRecord OPTIONAL,\n    IN PVOID ReturnValue,\n    IN PCONTEXT ContextRecord\n    );\n\n#elif defined(_PPC_)\n\nNTSYSAPI\nVOID\nNTAPI\nRtlUnwind2 (\n    IN PVOID TargetFrame OPTIONAL,\n    IN PVOID TargetIp OPTIONAL,\n    IN PEXCEPTION_RECORD ExceptionRecord OPTIONAL,\n    IN PVOID ReturnValue,\n    IN PCONTEXT ContextRecord\n    );\n\n#endif",
		"ntxcapi.h PPC RtlUnwind2",
	))
	write_patched("base/ntos/kd64/kdinit.c", lambda t: replace_once(
		t,
		"            InitializeListHead(&KdpDebuggerDataListHead);",
		"#if defined(_PPC_)\n            {\n                extern VOID KdpInitializeDebuggerDataBlock(VOID);\n                KdpInitializeDebuggerDataBlock();\n            }\n#endif\n            InitializeListHead(&KdpDebuggerDataListHead);",
		"kdinit.c KdpInitializeDebuggerDataBlock",
	))
	write_patched("base/ntos/inc/io.h", lambda t: replace_once(
		t,
		"NTKERNELAPI\nNTSTATUS\nIoCreateDisk(",
		"struct _CREATE_DISK;\nstruct _DRIVE_LAYOUT_INFORMATION_EX;\nstruct _SET_PARTITION_INFORMATION_EX;\nstruct _DISK_GEOMETRY_EX;\n\nNTKERNELAPI\nNTSTATUS\nIoCreateDisk(",
		"io.h forward structs",
	))
	write_patched("base/ntos/inc/kd.h", lambda t: replace_once(
		t,
		"VOID\nKdReportTraceData(",
		"struct _WMI_BUFFER_HEADER;\n\nVOID\nKdReportTraceData(",
		"kd.h forward struct",
	))
	write_patched("base/ntos/cache/prefboot.c", lambda t: replace_once(
		t,
		"InterlockedCompareExchange(&(LONG)CcPfBootPhase, Phase, OriginalPhase)",
		"InterlockedCompareExchange((LONG volatile *)&CcPfBootPhase, Phase, OriginalPhase)",
		"prefboot.c rvalue",
	))
	write_patched("base/ntos/cache/preftchp.h", lambda t: replace_once(
		replace_once(t, "    IN HANDLE ProcessHandle\n    );\n\nNTSTATUS\nCcPfActivateTrace", "    IN PEPROCESS Process\n    );\n\nNTSTATUS\nCcPfActivateTrace", "preftchp.h CcPfBeginTrace"),
		"VOID\nCcPfParametersWatcher (\n    IN PVOID Context\n    );",
		"VOID\nCcPfParametersWatcher (\n    IN PCCPF_PREFETCHER_PARAMETERS PrefetcherParameters\n    );",
		"preftchp.h CcPfParametersWatcher",
	))
	write_patched("base/ntos/config/cmtree.c", lambda t: t.replace("&((PCM_CACHED_VALUE) CachedList[Index])", "(PCM_CACHED_VALUE *)&CachedList[Index]"))
	write_patched("base/ntos/config/cmwrapr.c", lambda t: t.replace("(PUCHAR)DataBuffer += LengthToRead;", "DataBuffer = (PUCHAR)DataBuffer + LengthToRead;").replace("(PUCHAR)DataBuffer += LengthToWrite;", "DataBuffer = (PUCHAR)DataBuffer + LengthToWrite;"))
	write_patched("base/ntos/config/cmvalue.c", lambda t: replace_once(t, "((PUCHAR)Data) += CM_KEY_VALUE_BIG;", "Data = (PUCHAR)Data + CM_KEY_VALUE_BIG;", "cmvalue.c lvalue"))
	write_patched("base/ntos/fsrtl/filelock.c", lambda t: t.replace("(ULONGLONG)Length.QuadPart =", "Length.QuadPart = (LONGLONG)").replace("(ULONGLONG)BeyondLastByte.QuadPart =", "BeyondLastByte.QuadPart = (LONGLONG)").replace("(ULONGLONG)Ending.QuadPart =", "Ending.QuadPart = (LONGLONG)").replace("(ULONGLONG)FileLockInfo.EndingByte.QuadPart =", "FileLockInfo.EndingByte.QuadPart = (LONGLONG)"))
	write_patched("base/ntos/io/iomgr/qsquota.c", lambda t: replace_once(t, "    IN PULONG StartSid OPTIONAL,", "    IN PSID StartSid OPTIONAL,", "qsquota.c StartSid"))
	write_patched("base/ntos/io/iomgr/iosubs.c", lambda t: replace_once(t, "(PIRP) (PsGetCurrentThread())->TopLevelIrp = Irp;", "(PsGetCurrentThread())->TopLevelIrp = (ULONG_PTR)Irp;", "iosubs.c lvalue"))
	write_patched("base/ntos/io/pnpmgr/dockhwp.c", lambda t: replace_once(t, "(PCHAR) tmpStr += tmplen;", "tmpStr = (PWSTR)((PCHAR)tmpStr + tmplen);", "dockhwp.c lvalue"))
	write_patched("base/ntos/io/pnpmgr/pnppower.c", lambda t: t
		.replace("IoBuildPoDeviceNotifyList (\n    IN OUT PPO_DEVICE_NOTIFY_ORDER  Order\n    )\n{", "IoBuildPoDeviceNotifyList (\n    IN OUT PVOID  OrderArg\n    )\n{\n    PPO_DEVICE_NOTIFY_ORDER Order = (PPO_DEVICE_NOTIFY_ORDER)OrderArg;")
		.replace("IoGetPoNotifyParent(\n    IN PPO_DEVICE_NOTIFY Notify\n    )", "IoGetPoNotifyParent(\n    IN PVOID NotifyArg\n    )")
		.replace("    PDEVICE_NODE Node;\n\n    Node = Notify->Node;\n    if (Node->Parent != IopRootDeviceNode)", "    PDEVICE_NODE Node;\n    PPO_DEVICE_NOTIFY Notify = (PPO_DEVICE_NOTIFY)NotifyArg;\n\n    Node = Notify->Node;\n    if (Node->Parent != IopRootDeviceNode)")
		.replace("IoMovePoNotifyChildren(\n    IN PPO_DEVICE_NOTIFY Notify,\n    IN PPO_DEVICE_NOTIFY_ORDER Order\n    )", "IoMovePoNotifyChildren(\n    IN PVOID NotifyArg,\n    IN PVOID OrderArg\n    )")
		.replace("    PDEVICE_NODE Node;\n    PDEVICE_NODE Child;\n    PPO_DEVICE_NOTIFY ChildNotify;\n    PPO_NOTIFY_ORDER_LEVEL Level;", "    PDEVICE_NODE Node;\n    PDEVICE_NODE Child;\n    PPO_DEVICE_NOTIFY ChildNotify;\n    PPO_NOTIFY_ORDER_LEVEL Level;\n    PPO_DEVICE_NOTIFY Notify = (PPO_DEVICE_NOTIFY)NotifyArg;\n    PPO_DEVICE_NOTIFY_ORDER Order = (PPO_DEVICE_NOTIFY_ORDER)OrderArg;")
		.replace("IoFreePoDeviceNotifyList (\n    IN OUT PPO_DEVICE_NOTIFY_ORDER  Order\n    )\n{", "IoFreePoDeviceNotifyList (\n    IN OUT PVOID  OrderArg\n    )\n{\n    PPO_DEVICE_NOTIFY_ORDER Order = (PPO_DEVICE_NOTIFY_ORDER)OrderArg;")
	)
	write_patched("base/ntos/mm/deleteva.c", lambda t: replace_once(t, "&((PHARDWARE_PTE)PteFlushList->FlushPte[0])", "(PHARDWARE_PTE *)&PteFlushList->FlushPte[0]", "deleteva.c rvalue"))
	write_patched("base/ntos/mm/creasect.c", lambda t: replace_once(
		t,
		"    if (((Hdr)->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC) && \\\n        !((Hdr)->FileHeader.Machine == IMAGE_FILE_MACHINE_I386) ) { \\",
		"    if (((Hdr)->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC) && \\\n        !(((Hdr)->FileHeader.Machine == IMAGE_FILE_MACHINE_I386) || \\\n          ((Hdr)->FileHeader.Machine == IMAGE_FILE_MACHINE_POWERPC))) { \\",
		"creasect.c allow IMAGE_FILE_MACHINE_POWERPC in PE32 header check",
	))
	write_patched("base/ntos/mm/sysload.c", lambda t: replace_once(
		t,
		"        DataTableEntry = CONTAINING_RECORD(NextEntry,\n                                           KLDR_DATA_TABLE_ENTRY,\n                                           InLoadOrderLinks);\n\n        NtHeader = RtlImageNtHeader (DataTableEntry->DllBase);",
		"        DataTableEntry = CONTAINING_RECORD(NextEntry,\n                                           KLDR_DATA_TABLE_ENTRY,\n                                           InLoadOrderLinks);\n\n#if defined(_PPC_)\n        if (MI_IS_PHYSICAL_ADDRESS (DataTableEntry->DllBase)) {\n            continue;\n        }\n#endif\n\n        NtHeader = RtlImageNtHeader (DataTableEntry->DllBase);",
		"sysload.c skip KSEG0 BAT boot drivers in MiReloadBootLoadedDrivers",
	))
	write_patched("base/ntos/mm/pagfault.c", lambda t: replace_once(
		t,
		"                if (PrototypePte) {\n                    PageFrameIndex = MiRemoveZeroPage (PageColor);\n                }\n                else {\n                    PageFrameIndex = MiRemoveAnyPage (PageColor);\n                }",
		"                if (PrototypePte ||\n                    ((Process == HYDRA_PROCESS) &&\n                     (MI_IS_SESSION_IMAGE_ADDRESS (VirtualAddress) ||\n                      (((ULONG_PTR)VirtualAddress >= MiSessionViewStart) &&\n                       ((ULONG_PTR)VirtualAddress < MiSessionSpaceWs))))) {\n                    PageFrameIndex = MiRemoveZeroPage (PageColor);\n                }\n                else {\n                    PageFrameIndex = MiRemoveAnyPage (PageColor);\n                }",
		"pagfault.c zero private demand-zero pages in session images and views",
	))
	write_patched("base/ntos/fstub/drivesup.c", lambda t: replace_once(
		replace_once(
			t,
			"    if (!UseHardLinksIfNecessary) {\n        return 0;\n    }",
			"    if (!UseHardLinksIfNecessary && status != STATUS_OBJECT_NAME_NOT_FOUND) {\n        return 0;\n    }\n    if (status == STATUS_OBJECT_NAME_NOT_FOUND) {\n        RtlAnsiStringToUnicodeString(&unicodeString, NtDeviceName, TRUE);\n        if (RtlEqualUnicodeString(&unicodeString, DeviceName, TRUE)) {\n            RtlFreeUnicodeString(&unicodeString);\n            return 'C';\n        }\n        RtlFreeUnicodeString(&unicodeString);\n    }",
			"drivesup.c allow DosDevices fallback when mountmgr is absent",
		),
		"    harddiskDerangementArray = IopComputeHarddiskDerangements(diskCount);",
		"    if (!IoRemoteBootClient && NtDeviceName != NULL && NtDeviceName->Length > 0) {\n        UNICODE_STRING bootDev, bootLink;\n        RtlAnsiStringToUnicodeString(&bootDev, NtDeviceName, TRUE);\n        RtlInitUnicodeString(&bootLink, L\"\\\\DosDevices\\\\C:\");\n        if (NT_SUCCESS(IoCreateSymbolicLink(&bootLink, &bootDev))) {\n            if (NtSystemPath != NULL) {\n                NtSystemPath[0] = 'C';\n            }\n        }\n        RtlFreeUnicodeString(&bootDev);\n    }\n\n    harddiskDerangementArray = IopComputeHarddiskDerangements(diskCount);",
		"drivesup.c assign C: to boot volume first",
	))
	write_patched("base/ntos/mm/procsup.c", lambda t: replace_once(
		t,
		"    if (MiMaximumSystemExtraSystemPdes) {\n\n        PointerFillPte = &PointerPte[MiGetPdeOffset(MiUseMaximumSystemSpace)];\n        CurrentAddressSpacePde = MiGetPdeAddress(MiUseMaximumSystemSpace);\n\n        RtlCopyMemory (PointerFillPte,\n                       CurrentAddressSpacePde,\n                       MiMaximumSystemExtraSystemPdes * sizeof(MMPTE));\n    }",
		"#if defined(_X86_)\n    if (MiMaximumSystemExtraSystemPdes) {\n\n        PointerFillPte = &PointerPte[MiGetPdeOffset(MiUseMaximumSystemSpace)];\n        CurrentAddressSpacePde = MiGetPdeAddress(MiUseMaximumSystemSpace);\n\n        RtlCopyMemory (PointerFillPte,\n                       CurrentAddressSpacePde,\n                       MiMaximumSystemExtraSystemPdes * sizeof(MMPTE));\n    }\n#endif",
		"procsup.c MiMaximumSystemExtraSystemPdes",
	))
	write_patched("base/ntos/mm/sectsup.c", lambda t: replace_once(
		replace_once(t, "MmGetFileNameForSection (\n    IN PSECTION SectionObject,", "MmGetFileNameForSection (\n    IN PVOID SectionObjectArg,", "sectsup.c decl"),
		"    POBJECT_NAME_INFORMATION FileNameInfo;\n    ULONG whocares;",
		"    PSECTION SectionObject = (PSECTION)SectionObjectArg;\n    POBJECT_NAME_INFORMATION FileNameInfo;\n    ULONG whocares;",
		"sectsup.c local",
	))
	write_patched("base/ntos/ob/obhandle.c", lambda t: replace_once(t, "ObpCaptureHandleInformation (\n    IN OUT PSYSTEM_HANDLE_TABLE_ENTRY_INFO *HandleEntryInfo,\n    IN HANDLE UniqueProcessId,\n    IN PVOID HandleTableEntry,", "ObpCaptureHandleInformation (\n    IN OUT PSYSTEM_HANDLE_TABLE_ENTRY_INFO *HandleEntryInfo,\n    IN HANDLE UniqueProcessId,\n    IN PHANDLE_TABLE_ENTRY HandleTableEntry,", "obhandle.c decl"))
	write_patched("base/ntos/ob/obquery.c", lambda t: replace_once(t, "ObpSetHandleAttributes (\n    IN OUT PVOID TableEntry,", "ObpSetHandleAttributes (\n    IN OUT PHANDLE_TABLE_ENTRY TableEntry,", "obquery.c decl"))
	write_patched("base/ntos/po/hiber.c", lambda t: replace_once(
		replace_once(t, "        DmaIoPtr = NULL;", "        HiberContext->DmaIO = NULL;", "hiber.c DmaIoPtr NULL"),
		"                DmaIoPtr = (DMA_IOREGIONS *) (Ptr + IO_DUMP_WRITE_DATA_SIZE);",
		"                HiberContext->DmaIO = (DMA_IOREGIONS *) (Ptr + IO_DUMP_WRITE_DATA_SIZE);",
		"hiber.c DmaIoPtr assign",
	))
	write_patched("base/ntos/po/sys.c", lambda t: replace_once(t, "PopInvokeSystemStateHandler (\n    IN POWER_STATE_HANDLER_TYPE Type,\n    IN PVOID Memory\n    );", "PopInvokeSystemStateHandler (\n    IN POWER_STATE_HANDLER_TYPE Type,\n    IN PPOP_HIBER_CONTEXT HiberContext\n    );", "po/sys.c decl"))
	write_patched("base/ntos/rtl/checksum.c", lambda t: replace_once(
		replace_once(t, "RtlComputeCrc32(\n    ULONG32 PartialCrc,\n    PUCHAR Buffer,", "RtlComputeCrc32(\n    ULONG32 PartialCrc,\n    PVOID BufferArg,", "rtl/checksum.c decl"),
		"    ULONG32 Crc;",
		"    PUCHAR Buffer = (PUCHAR)BufferArg;\n    ULONG32 Crc;",
		"rtl/checksum.c local",
	))
	write_patched("base/ntos/rtl/nls.c", lambda t: replace_once(t, "RtlIsTextUnicode(\n    IN PVOID Buffer,", "RtlIsTextUnicode(\n    IN CONST VOID* Buffer,", "rtl/nls.c decl"))
	write_patched("base/ntos/rtl/lznt1.c", lambda t: t
		.replace("LZNT1CompressChunkHiber (\n    IN PUCHAR UncompressedBuffer,\n    IN PUCHAR EndOfUncompressedBufferPlus1,\n    OUT PUCHAR CompressedBuffer,\n    IN PUCHAR EndOfCompressedBufferPlus1,\n    OUT PULONG FinalCompressedChunkSize,\n    IN PVOID WorkSpace\n    );", "LZNT1CompressChunkHiber (\n    IN PUCHAR UncompressedBuffer,\n    IN PUCHAR EndOfUncompressedBufferPlus1,\n    OUT PUCHAR CompressedBuffer,\n    IN PUCHAR EndOfCompressedBufferPlus1,\n    OUT PULONG FinalCompressedChunkSize,\n    IN PLZNT1_HIBER_WORKSPACE WorkSpace\n    );")
		.replace("LZNT1FindMatchMaximum (\n    IN PUCHAR ZivString,\n    IN PVOID WorkSpace\n    );", "LZNT1FindMatchMaximum (\n    IN PUCHAR ZivString,\n    IN PLZNT1_MAXIMUM_WORKSPACE WorkSpace\n    );")
		.replace("    IN PLZNT1_FRAGMENT_WORKSPACE WorkSpace\n    )", "    IN PVOID WorkSpaceArg\n    )")
		.replace("    PUCHAR CompressedChunk = CompressedBuffer;\n\n    COMPRESSED_CHUNK_HEADER ChunkHeader;", "    PLZNT1_FRAGMENT_WORKSPACE WorkSpace = (PLZNT1_FRAGMENT_WORKSPACE)WorkSpaceArg;\n    PUCHAR CompressedChunk = CompressedBuffer;\n\n    COMPRESSED_CHUNK_HEADER ChunkHeader;")
	)
	write_patched("base/ntos/rtl/regutil.c", lambda t: replace_once(t, "(PUNICODE_STRING)(QueryTable->EntryContext) += 1;", "QueryTable->EntryContext = ((PUNICODE_STRING)QueryTable->EntryContext) + 1;", "rtl/regutil.c lvalue"))
	write_patched("base/ntos/se/capture.c", lambda t: replace_once(t, "            RtlPointerToOffset( PIOutputSecurityDescriptor,\n                                DescriptorOffset,\n                                );", "            RtlPointerToOffset( PIOutputSecurityDescriptor,\n                                DescriptorOffset );", "se/capture.c comma"))
	write_patched("base/ntos/verifier/vfutil.c", lambda t: t
		.replace("((PCHAR) Location)++;", "Location = (PCHAR)Location + 1;")
		.replace("((PCHAR) Location) += sizeof(ULONG_PTR);", "Location = (PCHAR)Location + sizeof(ULONG_PTR);")
	)
	write_patched("base/ntos/inc/verifier.h", lambda t: replace_once(
		t,
		"    IN ULONG Length,\n    IN PVOID ExecutionRoutine,",
		"    IN ULONG Length,\n    IN PDRIVER_LIST_CONTROL ExecutionRoutine,",
		"verifier.h VfGetScatterGatherList",
	))
	write_patched("base/ntos/verifier/vihal.h", lambda t: replace_once(
		replace_once(
			replace_once(
				replace_once(
					t,
					"#if defined (_X86_)\n\n//\n// Only save the time stamp counter on x86 machines\n//\n#define ViRdtsc ViRdtscX86",
					"#if defined (_X86_) || defined (_PPC_)\n\n#if defined (_X86_)\n#define ViRdtsc ViRdtscX86\n#else\n#define ViRdtsc ViRdtscNull\n#endif",
					"vihal.h 32-bit timer",
				),
				"        _asm { rep nop };",
				"        KeYieldProcessor();",
				"vihal.h pause",
			),
			"    IN ULONG Length,\n    IN PVOID ExecutionRoutine,",
			"    IN ULONG Length,\n    IN PDRIVER_LIST_CONTROL ExecutionRoutine,",
			"vihal.h VfGetScatterGatherList",
		),
		"#if defined(_X86_)\n\n#define GET_CALLING_ADDRESS",
		"#if defined(_X86_) || defined(_PPC_)\n\n#define GET_CALLING_ADDRESS",
		"vihal.h GET_CALLING_ADDRESS",
	))
	write_patched("base/ntos/verifier/vfhal.c", lambda t: replace_once(
		t,
		'                ("Driver has attempted to access an adapter (%p) that has already been released",\n                DmaAdapter),\n                );',
		'                ("Driver has attempted to access an adapter (%p) that has already been released",\n                DmaAdapter));',
		"vfhal.c comma",
	))
	write_patched("base/ntos/perf/hooks.c", lambda t: replace_once(t, "PerfInfoAddToFileHash(\n    PPERFINFO_ENTRY_TABLE HashTable,\n    PFILE_OBJECT ObjectPointer", "PerfInfoAddToFileHash(\n    PPERFINFO_ENTRY_TABLE HashTable,\n    PVOID ObjectPointer", "perf/hooks.c decl"))
	write_patched("base/ntos/ex/callback.c", lambda t: replace_once(
		replace_once(t, "ExNotifyCallback (\n    IN PCALLBACK_OBJECT     CallbackObject,", "ExNotifyCallback (\n    IN PVOID                CallbackObjectArg,", "ex/callback.c decl"),
		"    PLIST_ENTRY             Link;",
		"    PCALLBACK_OBJECT        CallbackObject = (PCALLBACK_OBJECT)CallbackObjectArg;\n    PLIST_ENTRY             Link;",
		"ex/callback.c local",
	))
	write_patched("base/ntos/wmi/tracelog.c", lambda t: replace_once(t, "WmiReserveWithSystemHeader(\n    IN ULONG LoggerId,\n    IN ULONG AuxSize,\n    IN PETHREAD Thread,\n    OUT PWMI_BUFFER_HEADER *BufferResource", "WmiReserveWithSystemHeader(\n    IN ULONG LoggerId,\n    IN ULONG AuxSize,\n    IN PETHREAD Thread,\n    OUT PVOID *BufferResource", "wmi/tracelog.c decl"))
	write_patched("windows/appcompat/sdbapi/attributes.c", lambda t: t
		.replace("SdbpCheckAttribute(\n    IN  PSDBCONTEXT pContext,", "SdbpCheckAttribute(\n    IN  HSDB        hSDB,")
		.replace("    int       nAttrIndex;\n    PATTRINFO pAttrInfo;", "    PSDBCONTEXT pContext = (PSDBCONTEXT)hSDB;\n    int       nAttrIndex;\n    PATTRINFO pAttrInfo;")
		.replace("SdbpCheckAllAttributes(\n    IN  PSDBCONTEXT pContext,", "SdbpCheckAllAttributes(\n    IN  HSDB        hSDB,")
		.replace("    int         i;\n    TAG         tAttrID;", "    PSDBCONTEXT pContext = (PSDBCONTEXT)hSDB;\n    int         i;\n    TAG         tAttrID;")
		.replace("SdbpQueryVersionString(\n    IN  PSDBCONTEXT      pContext,", "SdbpQueryVersionString(\n    IN  HSDB             hSDB,")
		.replace("    LPTSTR szReturn = NULL;", "    PSDBCONTEXT pContext = (PSDBCONTEXT)hSDB;\n    LPTSTR szReturn = NULL;")
	)


# Component archive link order from base/ntos/init/up/sources.cmn.
COMPONENTS: list[tuple[str, str]] = [
	("arb", "arb.lib"),
	("cache", "cache.lib"),
	("config", "config.lib"),
	("dbgk", "dbgk.lib"),
	("fsrtl", "FsRtl.lib"),
	("fstub", "FStub.lib"),
	("init", "init.lib"),
	("io", "io.lib"),
	("io/iomgr", "iomgr.lib"),
	("io/pnpmgr", "pnpmgr.lib"),
	("kd64", "kd.lib"),
	("ke", "ke.lib"),
	("lpc", "lpc.lib"),
	("mm", "mm.lib"),
	("ob", "ob.lib"),
	("po", "po.lib"),
	("ps", "ps.lib"),
	("raw", "raw.lib"),
	("rtl", "ntosrtl.lib"),
	("se", "se.lib"),
	("vdm", "vdm.lib"),
	("verifier", "verifier.lib"),
	("wmi", "wmi.lib"),
	("perf", "perf.lib"),
	("ex", "ex.lib"),
]

# Component-specific extra defines / include dirs beyond sources.inc.
COMP_EXTRA_DEFINES: dict[str, list[str]] = {
	"arb": ["-DNTOS_KERNEL"],
	"init": ['-DKERNEL_NAME="ntkrnlmp.exe"'],
	"rtl": ["-DNTOS_KERNEL_RUNTIME=1", "-DUSE_RTL_ASSERT2=1"],
	"wmi": ["-DUNICODE"],
}

COMP_EXTRA_INCLUDES: dict[str, list[str]] = {
	"config": ["base/ntos/ke", "base/ntos/mm"],
	"ex": ["base/ntos/ke", "base/ntos/kd64", "base/fs/fastfat"],
	"io": ["base/ntos/io/pnpmgr", "base/ntos/io/iomgr"],
	"io/iomgr": ["base/ntos/io", "base/ntos/io/pnpmgr"],
	"io/pnpmgr": ["base/ntos/io", "base/ntos/io/iomgr"],
	"kd64": ["base/ntos/ke", "base/ntos/mm"],
	"mm": ["base/ntos/ke", "base/ntos/kd64"],
	"perf": ["base/ntos/mm", "base/ntos/ke"],
	"ps": ["base/ntos/ke"],
	"rtl": ["base/ntos/ke"],
	"verifier": ["base/ntos/ke"],
	"wmi": ["base/win32/inc"],
}


def resolve_ci(path: Path) -> Path:
	if path.exists():
		return path
	parent = path.parent
	if not parent.exists():
		return path
	target = path.name.lower()
	for entry in parent.iterdir():
		if entry.name.lower() == target:
			return entry
	return path


def parse_sources(path: Path) -> dict[str, list[str]]:
	raw_lines = path.read_text(errors="replace").splitlines()
	logical: list[str] = []
	buf = ""
	for line in raw_lines:
		stripped = line.rstrip()
		if stripped.endswith("\\"):
			buf += stripped[:-1] + " "
		else:
			logical.append(buf + stripped)
			buf = ""
	if buf:
		logical.append(buf)

	res: dict[str, list[str]] = {"SOURCES": [], "PPC_SOURCES": []}
	cond: list[tuple[bool, bool]] = []

	def active() -> bool:
		return all(a for a, _ in cond)

	for line in logical:
		s = line.strip()
		if not s or s.startswith("#"):
			continue
		if s.startswith("!"):
			body = s[1:].strip()
			low = body.lower()
			if low.startswith("if "):
				# Treat !if $(PPC) as true and all other arch/0 guards as false.
				val = ("ppc" in low) and ("!" not in low)
				cond.append((active() and val, val))
			elif low.startswith("ifdef "):
				cond.append((False, False))
			elif low.startswith("ifndef "):
				cond.append((active(), True))
			elif low.startswith("else"):
				if cond:
					_, saw = cond.pop()
					cond.append((active() and not saw, True))
			elif low.startswith("endif"):
				if cond:
					cond.pop()
			elif low.startswith("include ") and active():
				inc_rel = body[8:].strip().replace("\\", "/")
				if "$" not in inc_rel:
					inc_path = resolve_ci(Path(os.path.normpath(path.parent / inc_rel)))
					if inc_path.exists():
						sub = parse_sources(inc_path)
						for k in res:
							res[k].extend(sub[k])
			continue
		if not active() or "=" not in s:
			continue
		key, val = s.split("=", 1)
		key = key.strip()
		if key in ("SOURCES", "PPC_SOURCES"):
			tokens = [t.replace("\\", "/") for t in val.split() if t and not t.startswith("$(")]
			res[key].extend(tokens)
	return res


def collect_component(comp: str, include_ppc: bool = True) -> tuple[list[Path], list[Path], list[str]]:
	comp_dir = SRC_DIR / "base/ntos" / comp
	mp_dir = comp_dir / "mp"
	manifest = SRC_DIR / "base/ntos/init/up/sources.cmn" if comp == "init" else (mp_dir / "sources")
	parsed = parse_sources(manifest)

	ppc_list: list[str] = []
	if include_ppc:
		for ppc_src in (mp_dir / "ppc/sources", comp_dir / "ppc/sources"):
			if ppc_src.exists():
				p = parse_sources(ppc_src)
				ppc_list.extend(p["PPC_SOURCES"])
				ppc_list.extend(p["SOURCES"])

	raw = ppc_list + parsed["PPC_SOURCES"] + parsed["SOURCES"]
	seen: set[Path] = set()
	sources: list[Path] = []
	base_dir = mp_dir if comp != "init" else (SRC_DIR / "base/ntos/init/up")
	for rel in raw:
		low = rel.lower()
		if low.endswith((".rc", ".mc", ".h")):
			continue
		cand = resolve_ci(Path(os.path.normpath(base_dir / rel)))
		if not cand.exists():
			alt = resolve_ci(Path(os.path.normpath(comp_dir / rel.removeprefix("../"))))
			if alt.exists():
				cand = alt
		if cand.exists() and cand not in seen:
			seen.add(cand)
			sources.append(cand)

	inc_dirs: list[Path] = [comp_dir / "ppc", comp_dir]
	if comp == "rtl":
		inc_dirs.insert(0, GEN_DIR / "rtl")
	for extra_rel in COMP_EXTRA_INCLUDES.get(comp, []):
		inc_dirs.append(SRC_DIR / extra_rel)
	return sources, inc_dirs, COMP_EXTRA_DEFINES.get(comp, [])


def ninja_esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def ninja_flags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_ninja(include_ppc: bool = True) -> Path:
	OUT_DIR.mkdir(parents=True, exist_ok=True)
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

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

	all_libs: list[str] = []
	for comp, lib_name in COMPONENTS:
		sources, inc_dirs, extra_defs = collect_component(comp, include_ppc=include_ppc)
		if comp == "ke" and include_ppc:
			for gen_s in (GEN_DIR / "syscalls/sysstubs.s", GEN_DIR / "syscalls/systable.s"):
				if gen_s.exists():
					sources.append(gen_s)
		tag = comp.replace("/", "_")
		flags = extra_defs + kernel_include_flags(inc_dirs)
		lines.append(f"cflags_{tag} = {ninja_flags(flags)}")
		if any(s.suffix.lower() == ".s" for s in sources):
			lines.append(f"asflags_{tag} = {ninja_flags(extra_defs + kernel_include_flags(inc_dirs))}")
		objs: list[str] = []
		for src in sources:
			stem = f"ppc_{src.stem}" if src.parent.name == "ppc" else src.stem
			obj = str((OBJ_DIR / tag / f"{stem}.obj").relative_to(OUT_DIR))
			objs.append(obj)
			rule = "as" if src.suffix.lower() == ".s" else "cc"
			fvar = f"$asflags_{tag}" if rule == "as" else f"$cflags_{tag}"
			lines.append(f"build {ninja_esc(obj)}: {rule} {ninja_esc(str(src))}")
			lines.append(f"  extra_flags = {fvar}")
		lib_rel = str((LIB_DIR / lib_name).relative_to(OUT_DIR))
		all_libs.append(lib_rel)
		lines.append(f"build {ninja_esc(lib_rel)}: lib {' '.join(ninja_esc(o) for o in objs)}")
		lines.append(f"build {tag}: phony {ninja_esc(lib_rel)}")
		lines.append("")

	# sdbapint.lib
	sdb_dir = SRC_DIR / "windows/appcompat/sdbapi"
	sdb_srcs = [
		sdb_dir / f
		for f in (
			"sdbapi.c", "read.c", "findtag.c", "hash.c", "dbaccess.c",
			"attributes.c", "index.c", "guid.c", "ntbase.c", "ntver.c", "kmode/ntkmode.c",
		)
	]
	sdb_flags = ["-DKERNEL_MODE", "-DNT_SYSTEM=1", "-D_NTSYSTEM_=1"] + kernel_include_flags([sdb_dir])
	lines.append(f"cflags_sdbapint = {ninja_flags(sdb_flags)}")
	sdb_objs: list[str] = []
	for src in sdb_srcs:
		obj = str((OBJ_DIR / "sdbapint" / f"{src.stem}.obj").relative_to(OUT_DIR))
		sdb_objs.append(obj)
		lines.append(f"build {ninja_esc(obj)}: cc {ninja_esc(str(src))}")
		lines.append("  extra_flags = $cflags_sdbapint")
	sdb_lib = str((LIB_DIR / "sdbapint.lib").relative_to(OUT_DIR))
	all_libs.append(sdb_lib)
	lines.append(f"build {ninja_esc(sdb_lib)}: lib {' '.join(ninja_esc(o) for o in sdb_objs)}")
	lines.append(f"build sdbapint: phony {ninja_esc(sdb_lib)}")
	lines.append("")

	# lsakrnlp.lib
	lsa_src = SRC_DIR / "ds/security/base/lsa/client/austub.c"
	lsa_flags = ["-D_NTSYSTEM_=1"] + kernel_include_flags([SRC_DIR / "ds/security/base/lsa/inc", SRC_DIR / "ds/security/base/lsa/client"])
	lsa_obj = str((OBJ_DIR / "lsakrnlp/austub.obj").relative_to(OUT_DIR))
	lsa_lib = str((LIB_DIR / "lsakrnlp.lib").relative_to(OUT_DIR))
	all_libs.append(lsa_lib)
	lines.append(f"build {ninja_esc(lsa_obj)}: cc {ninja_esc(str(lsa_src))}")
	lines.append(f"  extra_flags = {ninja_flags(lsa_flags)}")
	lines.append(f"build {ninja_esc(lsa_lib)}: lib {ninja_esc(lsa_obj)}")
	lines.append(f"build lsakrnlp: phony {ninja_esc(lsa_lib)}")
	lines.append("")

	lines.append(f"build libs: phony {' '.join(ninja_esc(l) for l in all_libs)}")
	lines.append("default libs")

	ninja_path = OUT_DIR / "build.ninja"
	ninja_path.write_text("\n".join(lines) + "\n")
	return ninja_path


def sync_ppc_files() -> None:
	if not PPC_DIR.exists():
		return
	for src in PPC_DIR.rglob("*"):
		if src.is_dir():
			continue
		rel = src.relative_to(PPC_DIR)
		dst = SRC_DIR / rel
		dst.parent.mkdir(parents=True, exist_ok=True)
		if dst.is_symlink():
			if dst.resolve() == src.resolve():
				continue
			dst.unlink()
		elif dst.exists():
			dst.unlink()
		dst.symlink_to(src)


def prepare_tree(clean: bool = False) -> None:
	if clean and SRC_DIR.exists():
		shutil.rmtree(SRC_DIR)
	if not SRC_DIR.exists():
		print("[prepare] creating symlink forest in out/src...")
		SRC_DIR.mkdir(parents=True, exist_ok=True)
		for rel in XP_SYMLINK_SUBTREES:
			symlink_tree(rel)
		for alias_rel, target in CASE_ALIASES:
			link_path = SRC_DIR / alias_rel
			if not link_path.exists() and not link_path.is_symlink():
				link_path.parent.mkdir(parents=True, exist_ok=True)
				os.symlink(target, link_path)
	for alias_rel, target in CASE_ALIASES:
		link_path = SRC_DIR / alias_rel
		if not link_path.exists() and not link_path.is_symlink():
			link_path.parent.mkdir(parents=True, exist_ok=True)
			os.symlink(target, link_path)
	apply_xp_overlays()
	sync_ppc_files()


def patch_empty_mc_bodies(mc_path: Path, out_path: Path) -> None:
	lines = mc_path.read_text(errors="replace").splitlines(keepends=True)
	fixed: list[str] = []
	prev_lang = False
	for line in lines:
		stripped = line.strip()
		if prev_lang and stripped == ".":
			fixed.append(" \n")
		fixed.append(line)
		prev_lang = "language=" in stripped.lower()
	out_path.write_text("".join(fixed))


def generate_mc(mc_src: Path, out_dir: Path, name: str) -> None:
	outputs = [out_dir / f"{name}.h", out_dir / f"{name}.rc", out_dir / "MSG00001.bin"]
	if not is_stale(outputs, [mc_src]):
		return
	out_dir.mkdir(parents=True, exist_ok=True)
	patched_mc = out_dir / f"{name}.mc"
	patch_empty_mc_bodies(mc_src, patched_mc)
	res = run(
		["x86_64-w64-mingw32-windmc", "-a", "-A", "-h", str(out_dir), "-r", str(out_dir), str(patched_mc)],
		check=False,
	)
	if res.returncode != 0:
		print(f"[gen] windmc failed for {name}:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
		sys.exit(1)


def kernel_include_flags(extra: list[Path] | None = None) -> list[str]:
	dirs = [
		GEN_DIR / "inc",
		GEN_DIR / "bugcodes",
		GEN_DIR / "ntiologc",
		*(extra or []),
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/inc",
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


def generate_genppc() -> tuple[Path, Path]:
	inc_dir = GEN_DIR / "inc"
	inc_dir.mkdir(parents=True, exist_ok=True)
	ksppc = inc_dir / "ksppc.h"
	halppc = inc_dir / "halppc.h"
	genppc_c = SRC_DIR / "base/ntos/ke/ppc/genppc.c"
	inputs = [
		genppc_c,
		SRC_DIR / "base/ntos/ke/genxx.h",
		SRC_DIR / "base/ntos/ke/genxx.inc",
		SRC_DIR / "base/ntos/inc/ppc.h",
		SRC_DIR / "base/ntos/inc/ke.h",
		SRC_DIR / "public/internal/base/inc/arc.h",
	]
	if not is_stale([ksppc, halppc], inputs):
		return ksppc, halppc

	gen_obj = GEN_DIR / "genppc.obj"
	cmd = [
		str(CLANG),
		*COMMON_C_FLAGS,
		*kernel_include_flags([SRC_DIR / "base/ntos/ke/ppc", SRC_DIR / "base/ntos/ke"]),
		"-c",
		str(genppc_c),
		"-o",
		str(gen_obj),
	]
	res = run(cmd, check=False)
	if res.returncode != 0:
		print(f"[gen] genppc.c compile failed:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)

	blob = gen_obj.read_bytes()
	marker = b"This is the genxx marker string.\x00"
	pos = blob.find(marker)
	if pos < 16:
		raise RuntimeError("genxx marker string not found in genppc.obj")
	offset = pos - 16

	SEF_HAL = 0x100
	SEF_KERNEL = 0x200
	SEF_TYPE_MASK = 0xFF
	SEF_EQUATE = 0
	SEF_EQUATE64 = 1
	SEF_COMMENT = 2
	SEF_STRING = 3
	SEF_SETMASK = 0x10
	SEF_CLRMASK = 0x11
	SEF_END = 0x12
	SEF_START = 0x13

	ks_lines = ["/* Auto-generated by build.py from target-compiled genppc.obj */\n"]
	hal_lines = ["/* Auto-generated by build.py from target-compiled genppc.obj */\n"]
	mask = SEF_KERNEL

	def emit(line: str) -> None:
		if mask & SEF_KERNEL:
			ks_lines.append(line)
		if mask & SEF_HAL:
			hal_lines.append(line)

	count = 0
	while offset + 144 <= len(blob):
		flags, equate, raw_name = struct.unpack_from("<QQ128s", blob, offset)
		offset += 144
		etype = flags & SEF_TYPE_MASK
		name = raw_name.split(b"\x00", 1)[0].decode("ascii", errors="replace")
		if etype == SEF_START:
			continue
		if etype == SEF_END:
			break
		if etype == SEF_SETMASK:
			mask |= int(equate)
		elif etype == SEF_CLRMASK:
			mask &= ~int(equate)
		elif etype == SEF_COMMENT:
			emit(f"\n//\n// {name}\n//\n\n")
		elif etype == SEF_STRING:
			emit(name)
		elif etype == SEF_EQUATE:
			val = equate & 0xFFFFFFFF
			emit(f"#define {name} 0x{val:x}\n")
			count += 1
		elif etype == SEF_EQUATE64:
			emit(f"#define {name} 0x{equate:x}\n")
			count += 1
		else:
			raise RuntimeError(f"Unsupported STRUC_ELEMENT type {etype:#x} for {name!r}")

	ksppc.write_text("".join(ks_lines))
	halppc.write_text("".join(hal_lines))
	print(f"[gen] ksppc.h & halppc.h generated ({count} equates)")
	return ksppc, halppc


def generate_syscalls() -> tuple[Path, Path, Path]:
	gen_srv_dir = GEN_DIR / "syscalls"
	gen_srv_dir.mkdir(parents=True, exist_ok=True)
	sysstubs = gen_srv_dir / "sysstubs.s"
	systable = gen_srv_dir / "systable.s"
	usrstubs = gen_srv_dir / "usrstubs.s"
	tab_path = SRC_DIR / "base/ntos/ke/services.tab"
	srv_stb = SRC_DIR / "base/ntos/ke/ppc/services.stb"
	tbl_stb = SRC_DIR / "base/ntos/ke/ppc/table.stb"
	if not is_stale([sysstubs, systable, usrstubs], [tab_path, srv_stb, tbl_stb]):
		return sysstubs, systable, usrstubs

	entries: list[tuple[str, int]] = []
	for line in tab_path.read_text(errors="replace").splitlines():
		line = line.strip()
		if not line or line.startswith("//") or line.startswith("#"):
			continue
		name, argc_s = [p.strip() for p in line.split(",", 1)]
		entries.append((name, int(argc_s)))

	stb_lines = srv_stb.read_text(errors="replace")
	tbl_raw = tbl_stb.read_text(errors="replace").splitlines(keepends=True)
	inreg = int(tbl_raw[0].split()[0])
	tbl_header = "".join(tbl_raw[1:])

	# Kernel Zw stubs
	ks = [stb_lines, "\n"]
	us = [stb_lines, "\n"]
	tb = [tbl_header, "\n"]
	arg_bytes: list[int] = []
	max_extra = 0

	for idx, (name, argc) in enumerate(entries):
		extra = max(0, argc - inreg)
		bias = 1 if extra > 0 else 0
		max_extra = max(max_extra, extra)
		arg_bytes.append(extra * 4)
		for step in range(1, 9):
			ks.append(f"SYSSTUBS_ENTRY{step}( {idx}, {name}, {extra} )\n")
			us.append(f"USRSTUBS_ENTRY{step}( {idx}, {name}, {extra} )\n")
		tb.append(f"TABLE_ENTRY( {name}, {bias}, {extra} )\n")

	ks.append("\nSTUBS_END\n")
	us.append("\nSTUBS_END\n")
	tb.append(f"\nTABLE_END( {len(entries) - 1} )\n\nARGTBL_BEGIN\n")
	while len(arg_bytes) % 8 != 0:
		arg_bytes.append(0)
	for i in range(0, len(arg_bytes), 8):
		row = ",".join(str(b) for b in arg_bytes[i : i + 8])
		tb.append(f"ARGTBL_ENTRY({row})\n")
	tb.append("\nARGTBL_END\n")

	sysstubs.write_text("".join(ks))
	usrstubs.write_text("".join(us))
	systable.write_text("".join(tb))
	print(f"[gen] syscalls generated: {len(entries)} services, max stack copy = {max_extra * 4} bytes")
	return sysstubs, systable, usrstubs


def generate_rtl_error_h() -> Path:
	err_dir = GEN_DIR / "rtl"
	err_dir.mkdir(parents=True, exist_ok=True)
	err_h = err_dir / "error.h"
	generr_c = SRC_DIR / "base/ntos/rtl/generr.c"
	if not is_stale([err_h], [generr_c]):
		return err_h

	generr_obj = err_dir / "generr.obj"
	cmd = [
		str(CLANG),
		*COMMON_C_FLAGS,
		*kernel_include_flags([SRC_DIR / "base/ntos/rtl", SRC_DIR / "base/ntos/ke"]),
		"-Wno-multichar",
		"-c",
		str(generr_c),
		"-o",
		str(generr_obj),
	]
	res = run(cmd, check=False)
	if res.returncode != 0:
		print(f"[gen] generr.c compile failed:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)

	blob = generr_obj.read_bytes()
	marker = struct.pack("<4I", 0x42656769, 0x6E206765, 0x6E657272, 0x2074626C)
	pos = blob.find(marker)
	if pos < 0:
		raise RuntimeError("generr CodePairs marker not found in generr.obj")

	pairs: list[tuple[int, int]] = []
	off = pos + 16
	while off + 8 <= len(blob):
		st, dos = struct.unpack_from("<II", blob, off)
		off += 8
		if st == 0xFFFFFFFF:
			break
		pairs.append((st, dos))
	pairs.sort(key=lambda p: p[0])

	runs: list[tuple[int, int, int]] = []
	status_words: list[int] = []
	i = 0
	n = len(pairs)
	while i < n:
		base = pairs[i][0]
		j = i + 1
		while j < n and pairs[j][0] == pairs[j - 1][0] + 1:
			j += 1
		length = j - i
		code_size = 2 if any((pairs[k][1] >> 16) != 0 for k in range(i, j)) else 1
		runs.append((base, length, code_size))
		for k in range(i, j):
			v = pairs[k][1]
			if code_size == 1:
				status_words.append(v & 0xFFFF)
			else:
				status_words.append(v & 0xFFFF)
				status_words.append((v >> 16) & 0xFFFF)
		i = j

	out = [
		"typedef struct _RUN_ENTRY {\n",
		"    ULONG BaseCode;\n",
		"    USHORT RunLength;\n",
		"    USHORT CodeSize;\n",
		"} RUN_ENTRY, *PRUN_ENTRY;\n\n",
		"CONST USHORT RtlpStatusTable[] = {\n",
	]
	for k in range(0, len(status_words), 8):
		chunk = ", ".join(f"0x{w:04x}" for w in status_words[k : k + 8])
		out.append(f"    {chunk},\n")
	out.append("    0x0};\n\nCONST RUN_ENTRY RtlpRunTable[] = {\n")
	for base, length, csize in runs:
		out.append(f"    {{0x{base:08x}, 0x{length:04x}, 0x{csize:04x}}},\n")
	out.append("    {0x0, 0x0, 0x0}};\n")
	err_h.write_text("".join(out))
	print(f"[gen] rtl/error.h generated ({len(pairs)} pairs, {len(runs)} runs)")
	return err_h


def generate_def() -> Path:
	def_dir = GEN_DIR / "def"
	def_dir.mkdir(parents=True, exist_ok=True)
	def_out = def_dir / "ntkrnlmp.def"
	ntoskrnl_src = SRC_DIR / "base/ntos/init/ntoskrnl.src"
	ppcdef_src = SRC_DIR / "base/ntos/init/ppcdef.src"
	if not is_stale([def_out], [ntoskrnl_src, ppcdef_src]):
		return def_out

	pp_in = def_dir / "ntkrnlmp.pp"
	pp_in.write_text(ntoskrnl_src.read_text(errors="replace") + "\n" + ppcdef_src.read_text(errors="replace") + "\n")
	res = run(
		[
			str(CLANG),
			"--target=powerpcle-pc-windows-msvc",
			"-E",
			"-P",
			"-x",
			"c",
			"-D_PPC_=1",
			"-DPPC=1",
			"-D_M_PPC=1",
			"-D_NTSYSTEM_",
			"-DDEVL=1",
			"-DWINNT=1",
			f"-I{SRC_DIR / 'base/ntos/inc'}",
			f"-I{SRC_DIR / 'public/sdk/inc'}",
			str(pp_in),
			"-o",
			str(def_out),
		],
		check=False,
	)
	if res.returncode != 0:
		print(f"[gen] DEF preprocess failed:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)
	# Strip stray trailing semicolons on export names (e.g. ntoskrnl.src:615 KeSetTimeUpdateNotifyRoutine;).
	cleaned_lines = []
	for line in def_out.read_text().splitlines():
		s = line.strip()
		if s.endswith(";") and not s.startswith(";"):
			line = line[: line.rfind(";")]
		cleaned_lines.append(line)
	def_out.write_text("\n".join(cleaned_lines) + "\n")
	exports = [l.strip() for l in cleaned_lines if l.strip() and not l.strip().startswith(("NAME", "VERSION", "DESCRIPTION", "EXPORTS", ";"))]
	print(f"[gen] ntkrnlmp.def generated ({len(exports)} export lines)")
	return def_out


def generate_res() -> Path:
	res_dir = GEN_DIR / "res"
	res_dir.mkdir(parents=True, exist_ok=True)
	res_out = res_dir / "ntoskrnl.res"
	rc_in = SRC_DIR / "base/ntos/init/ntoskrnl.rc"
	inputs = [
		rc_in,
		GEN_DIR / "bugcodes/bugcodes.rc",
		GEN_DIR / "bugcodes/MSG00001.bin",
		SRC_DIR / "public/sdk/inc/ntverp.h",
	]
	if not is_stale([res_out], inputs):
		return res_out

	res = run(
		[
			str(LLVM_RC),
			"/C",
			"1252",
			f"/I{GEN_DIR / 'bugcodes'}",
			f"/I{SRC_DIR / 'base/ntos/init'}",
			f"/I{SRC_DIR / 'base/ntos/inc'}",
			f"/I{SRC_DIR / 'public/sdk/inc'}",
			f"/I{SRC_DIR / 'public/sdk/inc/crt'}",
			f"/I{SRC_DIR / 'public/oak/inc'}",
			"/D_PPC_=1",
			"/DPPC=1",
			"/DWINNT=1",
			"/DKERNEL_NAME=ntkrnlmp.exe",
			"/U_WIN64",
			f"/FO{res_out}",
			str(rc_in),
		],
		check=False,
	)
	if res.returncode != 0:
		print(f"[gen] llvm-rc failed:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
		sys.exit(1)
	print(f"[gen] ntoskrnl.res compiled ({res_out.stat().st_size} B)")
	return res_out


def generate_all() -> None:
	generate_mc(SRC_DIR / "base/ntos/nls/bugcodes.mc", GEN_DIR / "bugcodes", "bugcodes")
	generate_mc(SRC_DIR / "drivers/nlsmsg/ntiologc.mc", GEN_DIR / "ntiologc", "ntiologc")
	ntiologc_alias = GEN_DIR / "ntiologc/NtIoLogc.h"
	if not ntiologc_alias.exists() and not ntiologc_alias.is_symlink():
		os.symlink("ntiologc.h", ntiologc_alias)
	generate_genppc()
	sysstubs, systable, usrstubs = generate_syscalls()
	generate_rtl_error_h()
	generate_def()
	generate_res()

	# Verify sysstubs.s, systable.s, and usrstubs.s assemble cleanly to PPC COFF.
	asm_dir = OBJ_DIR / "gen_verify"
	asm_dir.mkdir(parents=True, exist_ok=True)
	for sfile in (sysstubs, systable, usrstubs):
		obj = asm_dir / f"{sfile.stem}.obj"
		cmd = [str(CLANG), *COMMON_ASM_FLAGS, *kernel_include_flags([SRC_DIR / "base/ntos/ke/ppc"]), "-c", str(sfile), "-o", str(obj)]
		res = run(cmd, check=False)
		if res.returncode != 0:
			print(f"[gen] assemble FAILED for {sfile.name}:\n{res.stderr}", file=sys.stderr)
			sys.exit(1)
		print(f"[gen] assembled {sfile.name} -> {obj.name} ({obj.stat().st_size} B)")

	# Cross-check generated ksppc.h offsets directly against target C structs.
	check_c = """
#include "ki.h"
#include <stddef.h>
#define KSPPC_CHECK
#include "ksppc.h"
_Static_assert(TF_BASE == offsetof(KEXCEPTION_STACK_FRAME, TrapFrame), "TF_BASE");
_Static_assert(TF_BASE == 0x60, "TF_BASE == 0x60");
_Static_assert(EF_BASE == offsetof(KEXCEPTION_STACK_FRAME, ExceptionFrame), "EF_BASE");
_Static_assert(STACK_DELTA == sizeof(KEXCEPTION_STACK_FRAME), "STACK_DELTA");
_Static_assert(PcCurrentThread == offsetof(KPCR, CurrentThread), "PcCurrentThread");
_Static_assert(PcPrcb == offsetof(KPCR, Prcb), "PcPrcb");
_Static_assert(PbLockQueue == offsetof(KPRCB, LockQueue), "PbLockQueue");
_Static_assert(PbDpcStack == offsetof(KPRCB, DpcStack), "PbDpcStack");
_Static_assert(ThPreviousMode == offsetof(KTHREAD, PreviousMode), "ThPreviousMode");
_Static_assert(ThServiceTable == offsetof(KTHREAD, ServiceTable), "ThServiceTable");
_Static_assert(ThWin32Thread == offsetof(KTHREAD, Win32Thread), "ThWin32Thread");
_Static_assert(PrProcessPid == offsetof(KPROCESS, ProcessPid), "PrProcessPid");
_Static_assert(LpbExtension == offsetof(LOADER_PARAMETER_BLOCK, Extension), "LpbExtension");
_Static_assert(LpbPcrPage == offsetof(LOADER_PARAMETER_BLOCK, u.Ppc.PcrPage), "LpbPcrPage");
"""
	# Filter out kxppc.h include for C syntax check by writing a tiny helper or compiling a preprocessed check.
	ks_defines = "\n".join(l for l in (GEN_DIR / "inc/ksppc.h").read_text().splitlines() if l.startswith("#define "))
	full_check = '#include "ki.h"\n#include <stddef.h>\n' + ks_defines + "\n" + check_c.split('#include "ksppc.h"\n', 1)[1]
	res = subprocess.run(
		[str(CLANG), *COMMON_C_FLAGS, *kernel_include_flags([SRC_DIR / "base/ntos/ke"]), "-fsyntax-only", "-x", "c", "-"],
		input=full_check,
		text=True,
		capture_output=True,
	)
	if res.returncode != 0:
		print(f"[gen] ksppc.h cross-check FAILED:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)
	print("[gen] OK all 14 ksppc.h vs C offset cross-checks passed!")


def run_step1_probe() -> None:
	generate_mc(SRC_DIR / "base/ntos/nls/bugcodes.mc", GEN_DIR / "bugcodes", "bugcodes")
	generate_mc(SRC_DIR / "drivers/nlsmsg/ntiologc.mc", GEN_DIR / "ntiologc", "ntiologc")
	ntiologc_alias = GEN_DIR / "ntiologc/NtIoLogc.h"
	if not ntiologc_alias.exists() and not ntiologc_alias.is_symlink():
		os.symlink("ntiologc.h", ntiologc_alias)

	probe_dir = OBJ_DIR / "probe"
	probe_dir.mkdir(parents=True, exist_ok=True)

	targets = [
		("base/ntos/ke/eventobj.c", [SRC_DIR / "base/ntos/ke/ppc", SRC_DIR / "base/ntos/ke"], probe_dir / "eventobj.obj"),
		("base/ntos/mm/miglobal.c", [SRC_DIR / "base/ntos/mm/ppc", SRC_DIR / "base/ntos/mm", SRC_DIR / "base/ntos/ke"], probe_dir / "miglobal.obj"),
	]
	for src_rel, extra_inc, obj in targets:
		cmd = [str(CLANG), *COMMON_C_FLAGS, *kernel_include_flags(extra_inc), "-c", str(SRC_DIR / src_rel), "-o", str(obj)]
		res = run(cmd, check=False)
		if res.returncode != 0:
			print(f"[probe] FAILED {src_rel}:\n{res.stderr}", file=sys.stderr)
			sys.exit(1)
		magic = obj.read_bytes()[:2]
		if magic != b"\xf0\x01":
			raise RuntimeError(f"Expected PPC COFF magic 0x01f0 for {obj}, got {magic!r}")
		undef = run([str(LLVM_NM), "--undefined-only", str(obj)], check=True).stdout.splitlines()
		print(f"[probe] OK {src_rel} -> {obj.name} ({obj.stat().st_size} B, {len(undef)} undef syms)")

	# Layout assertions verifying pointer widths, KPCR/KPRCB/KEXCEPTION_STACK_FRAME/LOADER_PARAMETER_BLOCK.
	assert_src = """
#include "ki.h"
#include <stddef.h>
_Static_assert(sizeof(void *) == 4, "32-bit PPC");
_Static_assert(sizeof(PFN_NUMBER) == 4, "32-bit PFN_NUMBER");
_Static_assert(sizeof(CONTEXT) == 464, "CONTEXT size");
_Static_assert(offsetof(KEXCEPTION_STACK_FRAME, TrapFrame) == 0x60, "TF_BASE aligned for 17+ word syscalls");
_Static_assert((offsetof(KTRAP_FRAME, Fpr0) & 7) == 0, "Fpr0 8-byte aligned");
_Static_assert((offsetof(KEXCEPTION_FRAME, Fpr14) & 7) == 0, "Fpr14 8-byte aligned");
_Static_assert(offsetof(LOADER_PARAMETER_BLOCK, Extension) == 0x58, "LPB Extension");
_Static_assert(offsetof(LOADER_PARAMETER_BLOCK, u) == 0x5C, "LPB u.Ppc");
_Static_assert(sizeof(LOADER_PARAMETER_EXTENSION) == 64, "LPB Extension size");
_Static_assert(sizeof(KLDR_DATA_TABLE_ENTRY) == 76, "KLDR_DATA_TABLE_ENTRY size");
"""
	cmd = [str(CLANG), *COMMON_C_FLAGS, *kernel_include_flags([SRC_DIR / "base/ntos/ke"]), "-fsyntax-only", "-x", "c", "-"]
	res = subprocess.run(cmd, input=assert_src, text=True, capture_output=True)
	if res.returncode != 0:
		print(f"[probe] layout asserts FAILED:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)
	print("[probe] OK all 10 PPC XP layout assertions passed!")


def compile_support_dll_objs() -> None:
	"""Recompile hal_mac99, bootvid, and kdcom objects whenever sources are newer."""
	mac_inc = Path("/home/lucy/Code/random-bs/maciNTosh/inc")
	dll_flags = [
		*[f for f in COMMON_C_FLAGS if f != "-D_NTSYSTEM_"],
		"-D_NTHAL_",
		"-D_NTHALDLL_",
		f"-I{mac_inc}",
		*kernel_include_flags([
			HARNESS_DIR / "hal_mac99",
			HARNESS_DIR / "drivers/inc",
			SRC_DIR / "base/boot/bootvid",
			SRC_DIR / "base/hals/halx86/i386",
		]),
	]
	units: list[tuple[Path, Path]] = []
	for src in sorted((HARNESS_DIR / "hal_mac99").glob("*.c")):
		if src.stem == "drivesup":
			continue
		units.append((src, OBJ_DIR / "hal_mac99" / f"{src.stem}.obj"))
	units.append((HARNESS_DIR / "bootvid/bootvid.c", OBJ_DIR / "bootvid/bootvid.obj"))
	units.append((SRC_DIR / "base/boot/bootvid/bootdata.c", OBJ_DIR / "bootvid/bootdata.obj"))
	units.append((HARNESS_DIR / "kdcom/kdcom.c", OBJ_DIR / "kdcom/kdcom.obj"))

	for src, obj in units:
		obj.parent.mkdir(parents=True, exist_ok=True)
		if obj.exists() and obj.stat().st_mtime >= src.stat().st_mtime:
			continue
		print(f"[dll] CC {src.relative_to(HARNESS_DIR) if src.is_relative_to(HARNESS_DIR) else src.name}")
		res = subprocess.run([str(CLANG), *dll_flags, "-c", str(src), "-o", str(obj)], text=True, capture_output=True)
		if res.returncode != 0:
			print(res.stderr, file=sys.stderr)
			raise RuntimeError(f"Failed compiling {src}")


def link_kernel_and_dlls() -> int:
	compile_support_dll_objs()
	# Ensure CRT and DLL import libs exist.
	for needed in ("libcntpr.lib", "hal.lib", "bootvid.lib", "kdcom.lib"):
		if not (LIB_DIR / needed).exists():
			print(f"[link] missing required library: {LIB_DIR / needed}", file=sys.stderr)
			return 1

	ntos_libs = [str(LIB_DIR / lib_name) for _, lib_name in COMPONENTS]
	extra_libs = [
		str(LIB_DIR / "sdbapint.lib"),
		str(LIB_DIR / "lsakrnlp.lib"),
		str(LIB_DIR / "libcntpr.lib"),
		str(LIB_DIR / "hal.lib"),
		str(LIB_DIR / "bootvid.lib"),
		str(LIB_DIR / "kdcom.lib"),
	]
	kernel_out = OUT_DIR / "ntkrnlmp.exe"
	ntos_implib = LIB_DIR / "ntoskrnl.lib"
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0x80010000",
		"/align:0x40",
		"/entry:KiSystemStartup",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/merge:.rdata=.text",
		"/merge:PAGECONST=PAGE",
		"/merge:INITCONST=INIT",
		"/merge:INITDATA=INIT",
		"/merge:PAGELKCONST=PAGELK",
		"/merge:PAGEVRFY_CONST=PAGEVRFY",
		"/section:.text,erp",
		"/section:.data,rwp",
		"/section:.pdata,rp",
		"/section:INIT,erwd",
		f"/def:{GEN_DIR / 'def/ntkrnlmp.def'}",
		f"/implib:{ntos_implib}",
		f"/map:{OUT_DIR / 'ntkrnlmp.map'}",
		f"/out:{kernel_out}",
		str(GEN_DIR / "res/ntoskrnl.res"),
		*ntos_libs,
		*extra_libs,
	]
	print("[link] linking out/ntkrnlmp.exe...")
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout)
	if res.stderr:
		print(res.stderr, file=sys.stderr)
	if res.returncode != 0:
		return res.returncode
	print(f"[link] OK {kernel_out} ({kernel_out.stat().st_size:,} bytes)")

	# Link hal.dll, bootvid.dll, kdcom.dll against out/lib/ntoskrnl.lib
	hal_objs = [str(p) for p in sorted((OBJ_DIR / "hal_mac99").glob("*.obj")) if p.stem != "drivesup"]
	dll_specs = [
		("hal.dll", HARNESS_DIR / "hal_mac99/hal.def", "HalInitSystem", "0x80010000", hal_objs, [str(ntos_implib), str(LIB_DIR / "libcntpr.lib")]),
		("bootvid.dll", HARNESS_DIR / "bootvid/bootvid.def", "DriverEntry", "0x80010000", [str(OBJ_DIR / "bootvid/bootvid.obj"), str(OBJ_DIR / "bootvid/bootdata.obj")], [str(ntos_implib), str(LIB_DIR / "hal.lib"), str(LIB_DIR / "libcntpr.lib")]),
		("kdcom.dll", HARNESS_DIR / "kdcom/kdcom.def", "DriverEntry", "0x80010000", [str(OBJ_DIR / "kdcom/kdcom.obj")], [str(ntos_implib), str(LIB_DIR / "hal.lib"), str(LIB_DIR / "libcntpr.lib")]),
	]
	for name, def_path, entry, base, objs, libs in dll_specs:
		out_dll = OUT_DIR / name
		dcmd = [
			str(LLD_LINK),
			"/machine:ppc",
			"/nodefaultlib",
			"/dll",
			"/subsystem:native,5.01",
			"/version:5.01",
			f"/base:{base}",
			f"/entry:{entry}",
			"/dynamicbase:no",
			"/nxcompat:no",
			"/tsaware:no",
			f"/def:{def_path}",
			f"/out:{out_dll}",
			*objs,
			*libs,
		]
		print(f"[link] linking out/{name}...")
		dres = subprocess.run(dcmd, text=True, capture_output=True)
		if dres.stdout:
			print(dres.stdout)
		if dres.stderr:
			print(dres.stderr, file=sys.stderr)
		if dres.returncode != 0:
			return dres.returncode
		print(f"[link] OK {out_dll} ({out_dll.stat().st_size:,} bytes)")
	return 0


def main() -> int:
	parser = argparse.ArgumentParser(description="XP SP1 PowerPC kernel build harness")
	parser.add_argument("--clean", action="store_true", help="Rebuild out/src symlink forest")
	parser.add_argument("--probe", action="store_true", help="Compile Step 1 probe files and layout asserts")
	parser.add_argument("--gen", action="store_true", help="Run all Step 2 generators and verify outputs")
	parser.add_argument("--build-libs", action="store_true", help="Generate build.ninja and compile all kernel libs")
	parser.add_argument("--link", action="store_true", help="Build all kernel libs and link ntkrnlmp.exe + hal/bootvid/kdcom")
	parser.add_argument("-k", type=int, default=1, help="Ninja keep-going limit (0 = unlimited)")
	parser.add_argument("targets", nargs="*", help="Optional ninja targets")
	args = parser.parse_args()

	prepare_tree(clean=args.clean)
	if args.probe:
		run_step1_probe()
	if args.gen or args.build_libs or args.link:
		generate_all()
	if args.build_libs or args.link:
		write_ninja(include_ppc=True)
		cmd = ["ninja", "-C", str(OUT_DIR), "-k", str(args.k), *args.targets]
		rc = subprocess.run(cmd).returncode
		if rc != 0:
			return rc
	if args.link:
		return link_kernel_and_dlls()
	return 0


if __name__ == "__main__":
	sys.exit(main())
