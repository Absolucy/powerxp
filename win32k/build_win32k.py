#!/usr/bin/env python3
"""Repeatable Clang/LLVM + Ninja build script for XP SP1 PowerPC win32k.sys and w32umode.lib."""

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

WIN32K_DIR = Path(__file__).resolve().parent
HARNESS_DIR = WIN32K_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_NM = LLVM_BIN / "llvm-nm"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"
LLVM_OBJDUMP = LLVM_BIN / "llvm-objdump"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
KERNEL_GEN_DIR = OUT_DIR / "gen"
KERNEL_LIB_DIR = OUT_DIR / "lib"

OUT_W32_GEN = KERNEL_GEN_DIR / "w32"
OUT_W32UMODE_LIB = KERNEL_LIB_DIR / "w32umode.lib"
OUT_WIN32K_SYS = OUT_DIR / "win32k.sys"
OUT_WIN32K_LIB = KERNEL_LIB_DIR / "win32k.lib"
OUT_WIN32K_MAP = OUT_DIR / "win32k.map"

PPC_DIR = WIN32K_DIR / "ppc"
OVERLAY_DIR = WIN32K_DIR / "overlay"
OV_CORE = OVERLAY_DIR / "windows/core"
GEN_DIR = WIN32K_DIR / "gen"
OBJ_DIR = WIN32K_DIR / "obj"
LIB_DIR = WIN32K_DIR / "lib"

# Defines from windows/core/core.inc + daytona (W32_SB=1 -> FE_SB, FE_IME).
CORE_FEATURE_DEFINES = [
	"-DGENERIC_INPUT",
	"-DSUBPIXEL_MOUSE",
	"-DHUNGAPP_GHOSTING",
	"-DIMM_PER_LOGON",
	"-DAUTORUN_CURSOR",
	"-DMOUSE_IP",
	"-DGI_SINK",
	"-DMESSAGE_PUMP_HOOK",
	"-DBUG365290",
	"-DCUAS_ENABLE",
	"-DFE_SB",
	"-DFE_IME",
]

# Note: never pass -DNT_UP=0; XP checks #ifdef NT_UP, so MP leaves NT_UP undefined.
BASE_COMMON_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-fno-delete-null-pointer-checks",
	"-ftrivial-auto-var-init=zero",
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
	"-Wno-pointer-sign",
	"-Wno-parentheses",
	"-Wno-switch",
	"-Wno-unused-value",
]

COMMON_C_FLAGS = BASE_COMMON_FLAGS + [
	"-std=gnu89",
	"-fasync-exceptions",
	"-DLANGUAGE_C",
]

# In C++ mode, passing -fasync-exceptions through the driver turns C++ EH (/EHa) back on
# and emits __CxxFrameHandler for every RAII object. Passing -fno-exceptions with
# -Xclang -fasync-exceptions preserves async SEH (__C_specific_handler) on raw memory
# probes inside __try/__except while keeping C++ EH completely disabled.
COMMON_CXX_FLAGS = BASE_COMMON_FLAGS + [
	"-x",
	"c++",
	"-std=gnu++98",
	"-fno-exceptions",
	"-Xclang",
	"-fasync-exceptions",
	"-fno-rtti",
	"-fms-extensions",
	"-fms-compatibility",
	"-D_huge=",
	"-Wno-writable-strings",
	"-Wno-narrowing",
	"-Wno-c++11-narrowing",
	"-Wno-register",
	"-Wno-invalid-offsetof",
	"-Wno-delete-non-virtual-dtor",
	"-Wno-microsoft-cast",
	"-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-template",
	"-Wno-microsoft-include",
	"-Wno-microsoft-unqualified-friend",
	"-Wno-extra-tokens",
	"-Wno-deprecated-declarations",
	"-Wno-conversion-null",
	"-Wno-return-type-c-linkage",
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

# Read-only subtrees of XP_ROOT/windows/core symlinked into win32k/overlay/windows/core.
CORE_SYMLINK_SUBTREES = [
	"windows/core/kmode",
	"windows/core/umode",
	"windows/core/w32inc",
	"windows/core/rtl",
	"windows/core/dxkernel/inc",
	"windows/core/ntcon/inc",
	"windows/core/ntuser/inc",
	"windows/core/ntuser/kernel",
	"windows/core/ntuser/rtl",
	"windows/core/ntgdi/inc",
	"windows/core/ntgdi/gre",
	"windows/core/ntgdi/math",
	"windows/core/ntgdi/fondrv/tt/scaler",
	"windows/core/ntgdi/fondrv/tt/ttfd",
	"windows/core/ntgdi/fondrv/bmfd",
	"windows/core/ntgdi/fondrv/vtfd",
	"windows/core/ntgdi/halftone/ht",
	"windows/core/ntgdi/halftone/inc",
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


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.is_symlink():
		path.unlink()
	if not path.exists() or path.read_text(errors="replace") != text:
		path.write_text(text)


def symlink_tree(rel: str) -> None:
	src_root = XP_ROOT / rel
	if not src_root.exists():
		return
	for dirpath, dirnames, filenames in os.walk(src_root):
		cur_src = Path(dirpath)
		rel_dir = cur_src.relative_to(XP_ROOT)
		cur_dst = OVERLAY_DIR / rel_dir
		cur_dst.mkdir(parents=True, exist_ok=True)
		dirnames[:] = [d for d in dirnames if d.lower() not in ("obj", "objfre", "objchk")]
		for fname in filenames:
			src_file = cur_src / fname
			dst_file = cur_dst / fname
			if dst_file.exists() or dst_file.is_symlink():
				continue
			dst_file.symlink_to(src_file)


def write_overlay(rel: str, transform) -> Path:
	src_path = XP_ROOT / rel
	dst_path = OVERLAY_DIR / rel
	original = src_path.read_text(errors="replace")
	updated = transform(original)
	if updated == original:
		raise RuntimeError(f"Overlay transform made no changes to {rel}")
	write_if_changed(dst_path, updated)
	return dst_path


def prepare_overlays(clean: bool = False) -> None:
	if clean and OVERLAY_DIR.exists():
		shutil.rmtree(OVERLAY_DIR)
	OVERLAY_DIR.mkdir(parents=True, exist_ok=True)
	for sub in CORE_SYMLINK_SUBTREES:
		symlink_tree(sub)

	# 1. windows/core/ntgdi/gre/engine.hxx: select portable IEEE efloat.hxx (amd64) on _PPC_.
	write_overlay(
		"windows/core/ntgdi/gre/engine.hxx",
		lambda t: replace_once(
			t,
			"#if defined(_AMD64_)\n#include \"..\\math\\daytona\\amd64\\efloat.hxx\"\n",
			"#if defined(_AMD64_) || defined(_PPC_)\n#include \"..\\math\\daytona\\amd64\\efloat.hxx\"\n",
			"engine.hxx PPC efloat.hxx",
		),
	)

	# 2. overlay/inc/ntdef.h: enable DECLSPEC_IMPORT on _M_PPC (required for kernel DATA imports like SeExports).
	ov_inc = OVERLAY_DIR / "inc"
	ov_inc.mkdir(parents=True, exist_ok=True)
	ntdef_src = SRC_DIR / "public/sdk/inc/ntdef.h"
	ntdef_txt = replace_once(
		ntdef_src.read_text(errors="replace"),
		"#if (defined(_M_IX86) || defined(_M_IA64) || defined(_M_AMD64)) && !defined(MIDL_PASS)\n#define DECLSPEC_IMPORT __declspec(dllimport)",
		"#if (defined(_M_IX86) || defined(_M_IA64) || defined(_M_AMD64) || defined(_M_PPC)) && !defined(MIDL_PASS)\n#define DECLSPEC_IMPORT __declspec(dllimport)",
		"ntdef.h PPC DECLSPEC_IMPORT",
	)
	write_if_changed(ov_inc / "ntdef.h", ntdef_txt)

	# 2b. overlay/inc/ntosp.h: forward to out/src ntosp.h and supply PPC Interlocked* + SList + KFLOATING_SAVE.
	# Map SList functions to ntkrnlmp's exported ExpInterlocked*SList BEFORE #include_next <ntosp.h>
	# so ntosp.h's inline lookaside list helpers (ExAllocateFromPagedLookasideList etc.) bind to them too.
	ntosp_wrap = """#ifndef _WIN32K_PPC_NTOSP_WRAP_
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
"""
	write_if_changed(ov_inc / "ntosp.h", ntosp_wrap)

	# Linux case-sensitivity alias for #include <winDDIts.h>
	winddits_alias = ov_inc / "winDDIts.h"
	if not winddits_alias.exists() and not winddits_alias.is_symlink():
		winddits_alias.symlink_to(XP_ROOT / "public/internal/termsrv/inc/winddits.h")

	# 3. overlay/inc/ntgdistr.h: enable portable IEEE EFLOAT_S / EFLOAT_* constants on _PPC_.
	ntgdistr_src = SRC_DIR / "public/internal/windows/inc/ntgdistr.h"
	ntgdistr_txt = replace_once(
		ntgdistr_src.read_text(errors="replace"),
		"#if defined(_AMD64_) || defined(_IA64_) || defined(BUILD_WOW6432)",
		"#if defined(_AMD64_) || defined(_IA64_) || defined(BUILD_WOW6432) || defined(_PPC_)",
		"ntgdistr.h PPC EFLOAT",
	)
	write_if_changed(ov_inc / "ntgdistr.h", ntgdistr_txt)

	# 4. Uppercase .H symlinks in tt/scaler for ttfd/tt.h (#include "FSERROR.H", etc.).
	scaler_dir = OV_CORE / "ntgdi/fondrv/tt/scaler"
	for hdr in list(scaler_dir.glob("*.h")):
		up = scaler_dir / hdr.name.upper()
		if not up.exists() and not up.is_symlink():
			up.symlink_to(hdr.name)

	# 5. bmfd/fdcvt.c: align pvView parameter type with fd.h (PVOID vs PBYTE).
	write_overlay(
		"windows/core/ntgdi/fondrv/bmfd/fdcvt.c",
		lambda t: replace_once(
			t,
			"BOOL bBmfdLoadFont    // forward declaration\n(\nHFF        iFile,\nPBYTE      pvView,\n",
			"BOOL bBmfdLoadFont    // forward declaration\n(\nHFF        iFile,\nPVOID      pvView,\n",
			"bmfd/fdcvt.c bBmfdLoadFont",
		),
	)

	# 6. gre/ntgdi.c: align pDriverInfo2 parameter type with ntgdi.h (VOID * vs DRIVER_INFO_2W *).
	write_overlay(
		"windows/core/ntgdi/gre/ntgdi.c",
		lambda t: replace_once(
			replace_once(
				t,
				"NtGdiResetDC(\n    HDC             hdc,\n    LPDEVMODEW      pdm,\n    BOOL           *pbBanding,\n    DRIVER_INFO_2W *pDriverInfo2,\n    PVOID           ppUMdhpdev\n    )\n{\n    LPDEVMODEW      pdmTmp = NULL;",
				"NtGdiResetDC(\n    HDC             hdc,\n    LPDEVMODEW      pdm,\n    BOOL           *pbBanding,\n    VOID           *pDriverInfo2Arg,\n    PVOID           ppUMdhpdev\n    )\n{\n    DRIVER_INFO_2W *pDriverInfo2 = (DRIVER_INFO_2W *)pDriverInfo2Arg;\n    LPDEVMODEW      pdmTmp = NULL;",
				"ntgdi.c NtGdiResetDC",
			),
			"NtGdiOpenDCW(\n    PUNICODE_STRING     pustrDevice,\n    DEVMODEW *          pdm,\n    PUNICODE_STRING     pustrLogAddr,\n    ULONG               iType,\n    HANDLE              hspool,\n    DRIVER_INFO_2W     *pDriverInfo2,\n    PVOID               ppUMdhpdev\n    )\n{\n    HDC             hdc = NULL;",
			"NtGdiOpenDCW(\n    PUNICODE_STRING     pustrDevice,\n    DEVMODEW *          pdm,\n    PUNICODE_STRING     pustrLogAddr,\n    ULONG               iType,\n    HANDLE              hspool,\n    VOID               *pDriverInfo2Arg,\n    PVOID               ppUMdhpdev\n    )\n{\n    DRIVER_INFO_2W     *pDriverInfo2 = (DRIVER_INFO_2W *)pDriverInfo2Arg;\n    HDC             hdc = NULL;",
			"ntgdi.c NtGdiOpenDCW",
		),
	)

	# 7. Enable IEEE float EFLOAT branch on _PPC_ across GDI and all font drivers (matching amd64/ia64).
	for rel in (
		"windows/core/ntgdi/gre/xformobj.cxx",
		"windows/core/ntgdi/gre/xformgdi.cxx",
		"windows/core/ntgdi/gre/trig.cxx",
		"windows/core/ntgdi/fondrv/vtfd/service.h",
		"windows/core/ntgdi/fondrv/vtfd/fdfc.c",
		"windows/core/ntgdi/fondrv/vtfd/fdquery.c",
		"windows/core/ntgdi/fondrv/bmfd/fd.h",
		"windows/core/ntgdi/fondrv/bmfd/cvt.h",
		"windows/core/ntgdi/fondrv/tt/ttfd/fd.h",
		"windows/core/ntgdi/fondrv/tt/ttfd/xform.h",
		"windows/core/ntgdi/fondrv/tt/ttfd/fdfc.c",
	):
		write_overlay(
			rel,
			lambda t: t.replace(
				"defined(_AMD64_) || defined(_IA64_)",
				"defined(_AMD64_) || defined(_IA64_) || defined(_PPC_)",
			),
		)

	# 8. gre C++98 standard compliance (MSVC for-init scope, friend lookup, temporary lvalue refs, implicit int).
	write_overlay(
		"windows/core/ntgdi/gre/alphablt.cxx",
		lambda t: replace_once(
			t,
			"((XCLIPOBJ *)pco)->vSetup(rmo.prgnGet(),(ERECTL)rclDstCopy);",
			"ERECTL rclDstTmp = rclDstCopy;\n                        ((XCLIPOBJ *)pco)->vSetup(rmo.prgnGet(), rclDstTmp);",
			"alphablt.cxx vSetup",
		),
	)
	write_overlay(
		"windows/core/ntgdi/gre/cache.cxx",
		lambda t: replace_once(
			t,
			"    for ( GLYPHPOS *pgp = pgpStart; pgp < pgpEnd; pgp += 1 )",
			"    GLYPHPOS *pgp;\n    for ( pgp = pgpStart; pgp < pgpEnd; pgp += 1 )",
			"cache.cxx for-scope pgp",
		),
	)
	write_overlay(
		"windows/core/ntgdi/gre/fntcache.cxx",
		lambda t: replace_once(t, 'extern "C"          gbJpn98FixPitch;', 'extern "C" BOOL     gbJpn98FixPitch;', "fntcache.cxx implicit int"),
	)
	write_overlay(
		"windows/core/ntgdi/gre/rgngdi.cxx",
		lambda t: replace_once(t, "\nGreExtSelectClipRgnLocked(", "\nint GreExtSelectClipRgnLocked(", "rgngdi.cxx return type"),
	)
	write_overlay(
		"windows/core/ntgdi/gre/umpd.cxx",
		lambda t: replace_once(t, "\nUMPD_ldevFillTable(", "\nBOOL UMPD_ldevFillTable(", "umpd.cxx return type"),
	)
	write_overlay(
		"windows/core/ntgdi/gre/pftobj.hxx",
		lambda t: replace_once(
			t,
			"class PFT\n{",
			"BOOL bInitPublicPFT();\nBOOL bInitPrivatePFT();\n"
			"class PFE *ppfeGetAMatch(class XDCOBJ&, ENUMLOGFONTEXDVW*, PWSZ, ULONG, FLONG, FLONG*, POINTL*, FLONG*, BOOL = FALSE);\n\n"
			"class PFT\n{",
			"pftobj.hxx friend forward decls",
		),
	)
	write_overlay(
		"windows/core/ntgdi/gre/drvsup.cxx",
		lambda t: replace_once(
			replace_once(
				t,
				"    for (ULONG v = 0;",
				"    ULONG v;\n    for (v = 0;",
				"drvsup.cxx for-scope v",
			),
			"    for (ULONG i = 0; i < pmdev1->chdev; i++)",
			"    ULONG i;\n    for (i = 0; i < pmdev1->chdev; i++)",
			"drvsup.cxx for-scope i",
		),
	)
	write_overlay(
		"windows/core/ntgdi/gre/drawstream.cxx",
		lambda t: replace_once(
			replace_once(
				replace_once(
					replace_once(
						replace_once(
							replace_once(
								t,
								"    SURFACE *pSurfDst = dcoDst.pSurface();",
								"    pSurfDst = dcoDst.pSurface();",
								"drawstream.cxx pSurfDst",
							),
							"    EBRUSHOBJ *pbo = NULL;",
							"    pbo = NULL;",
							"drawstream.cxx pbo",
						),
						"    ECLIPOBJ *pco = NULL;\n    BOOL      bForce = !erclDstClip.bContain(erclDstBounds);",
						"    pco = NULL;\n    bForce = !erclDstClip.bContain(erclDstBounds);",
						"drawstream.cxx pco/bForce",
					),
					"    ERECTL erclDstClip(*prclDstClip);\n"
					"    ERECTL erclDstBounds(*prclDstBounds);\n"
					"    EPOINTL eptlDstOffset(0,0);",
					"    ERECTL erclDstClip(*prclDstClip);\n"
					"    ERECTL erclDstBounds(*prclDstBounds);\n"
					"    EPOINTL eptlDstOffset(0,0);\n"
					"    SURFACE *pSurfDst = NULL;\n"
					"    EBRUSHOBJ *pbo = NULL;\n"
					"    ECLIPOBJ *pco = NULL;\n"
					"    BOOL bForce = FALSE;",
					"drawstream.cxx hoist locals above goto exit",
				),
				"    if(!gGreDrawStream)",
				"    ULONG * pul = NULL;\n\n    if(!gGreDrawStream)",
				"drawstream.cxx hoist pul",
			),
			"    ULONG * pul = (ULONG *) pvIn;\n\n    if(*pul++ != 'DrwS')",
			"    pul = (ULONG *) pvIn;\n\n    if(*pul++ != 'DrwS')",
			"drawstream.cxx GreDrawStream pul assign",
		),
	)
	write_overlay(
		"windows/core/ntgdi/gre/pathobj.hxx",
		lambda t: replace_once(
			t,
			"typedef PATHALLOC *PPATHALLOC;",
			"typedef PATHALLOC *PPATHALLOC;\nBOOL bInitPathAlloc();\nPATHALLOC *newpathalloc();\nVOID freepathalloc(PATHALLOC *);",
			"pathobj.hxx friend forward decls",
		),
	)
	write_overlay(
		"windows/core/ntgdi/gre/pathwide.cxx",
		lambda t: replace_once(
			replace_once(
				replace_once(
					replace_once(
						t,
						"    case ENDCAP_SQUARE:\n        EVECTORFX vecRight;\n        EVECTORFX vecLeft;\n\n        vecRight = vecInSquare();\n        vecLeft  = vecRight;\n\n        vecRight += vecInPerp();\n        vecLeft  -= vecInPerp();\n\n        vAddRight(vecRight);\n        vAddRight(vecLeft);\n        break;",
						"    case ENDCAP_SQUARE:\n        {\n            EVECTORFX vecRight;\n            EVECTORFX vecLeft;\n            vecRight = vecInSquare();\n            vecLeft  = vecRight;\n            vecRight += vecInPerp();\n            vecLeft  -= vecInPerp();\n            vAddRight(vecRight);\n            vAddRight(vecLeft);\n        }\n        break;",
						"pathwide.cxx endcap square",
					),
					"    case ENDCAP_BUTT:\n\tEVECTORFX vecInP;\n\n        vecInP = vecInPerp();\n        vAddRight(vecInP, FALSE);\n        vAddRight(vecInP, TRUE);\n        break;",
					"    case ENDCAP_BUTT:\n        {\n            EVECTORFX vecInP;\n            vecInP = vecInPerp();\n            vAddRight(vecInP, FALSE);\n            vAddRight(vecInP, TRUE);\n        }\n        break;",
					"pathwide.cxx endcap butt",
				),
				"    case ENDCAP_ROUND:\n        EVECTORFX vec;\n\n        if (bAllRound())\n            vec = vecInDraw();\n        else\n            vec = vecInPerp();\n\n        vAddRight(vec, FALSE);\n        wpen.vAddRoundEndCap(*this, *pldIn, FALSE, bAllRound());\n        vAddRight(vec, TRUE);\n        break;",
				"    case ENDCAP_ROUND:\n        {\n            EVECTORFX vec;\n            if (bAllRound())\n                vec = vecInDraw();\n            else\n                vec = vecInPerp();\n            vAddRight(vec, FALSE);\n            wpen.vAddRoundEndCap(*this, *pldIn, FALSE, bAllRound());\n            vAddRight(vec, TRUE);\n        }\n        break;",
				"pathwide.cxx endcap round",
			),
			"    case ENDCAP_BUTT:\n        EVECTORFX vecOutP;\n\n        vecOutP = vecOutPerp();\n        vAddRight(vecOutP, TRUE);\n        vAddRight(vecOutP, FALSE);\n        break;",
			"    case ENDCAP_BUTT:\n        {\n            EVECTORFX vecOutP;\n            vecOutP = vecOutPerp();\n            vAddRight(vecOutP, TRUE);\n            vAddRight(vecOutP, FALSE);\n        }\n        break;",
			"pathwide.cxx startcap butt",
		),
	)
	write_overlay(
		"windows/core/ntgdi/gre/pftobj.cxx",
		lambda t: replace_once(
			replace_once(
				t,
				"        for\n        (\n          HASHBUCKET **ppbkt = &pfh->apbkt[iBucket];",
				"        HASHBUCKET **ppbkt;\n        for\n        (\n          ppbkt = &pfh->apbkt[iBucket];",
				"pftobj.cxx ppbkt",
			),
			"        for ( HASHBUCKET *pbktProbe = phbkt;",
			"        HASHBUCKET *pbktProbe;\n        for ( pbktProbe = phbkt;",
			"pftobj.cxx pbktProbe",
		),
	)
	write_overlay(
		"windows/core/ntgdi/gre/sprite.cxx",
		lambda t: replace_once(
			replace_once(
				replace_once(
					t,
					"            (*((ERECTL *) prclDirty)) *=\n                ERECTL(0, 0, psurfSrc->sizl().cx, psurfSrc->sizl().cy);",
					"            ERECTL rclBounds(0, 0, psurfSrc->sizl().cx, psurfSrc->sizl().cy);\n            (*((ERECTL *) prclDirty)) *= rclBounds;",
					"sprite.cxx ERECTL temp ref",
				),
				"                for (ULONG i = 0; i < pState->cMultiMon; i++)",
				"                ULONG i;\n                for (i = 0; i < pState->cMultiMon; i++)",
				"sprite.cxx for-scope i",
			),
			"        for (ULONG iIndex = 0; iIndex < pStateMeta->cMultiMon; iIndex++)",
			"        ULONG iIndex;\n        for (iIndex = 0; iIndex < pStateMeta->cMultiMon; iIndex++)",
			"sprite.cxx for-scope iIndex",
		)
		.replace(
			"        for (METASPRITE *pTmp = pStateMeta->pListMeta;",
			"        METASPRITE *pTmp;\n        for (pTmp = pStateMeta->pListMeta;",
		)
		.replace(
			"        for (METASPRITE *pTmp = pStateOld->pListMeta;",
			"        METASPRITE *pTmp;\n        for (pTmp = pStateOld->pListMeta;",
		),
	)
	write_overlay(
		"windows/core/ntgdi/gre/ttgdi.cxx",
		lambda t: replace_once(
			t,
			"            for( UINT ii = 0; ii < prfnt->uiNumLinks; ii++ )",
			"            UINT ii;\n            for( ii = 0; ii < prfnt->uiNumLinks; ii++ )",
			"ttgdi.cxx for-scope ii",
		),
	)

	# 9. userk C overlays (lvalue casts, prototype mismatches, pointer switch case).
	write_overlay("windows/core/ntuser/kernel/acons.c", lambda t: t.replace("#define pacon ((PACON)pcur)", "#define pacon (*(PACON *)&(pcur))"))
	write_overlay(
		"windows/core/ntuser/kernel/desktop.c",
		lambda t: replace_once(
			t,
			"NTSTATUS ParseDesktop(\n    PVOID                        pContainerObject,\n    POBJECT_TYPE                 pObjectType,",
			"NTSTATUS ParseDesktop(\n    PVOID                        pContainerObject,\n    PVOID                        pObjectTypeArg,",
			"desktop.c ParseDesktop sig",
		).replace(
			"    PWINDOWSTATION  pwinsta = pContainerObject;",
			"    POBJECT_TYPE    pObjectType = (POBJECT_TYPE)pObjectTypeArg;\n    PWINDOWSTATION  pwinsta = pContainerObject;",
			1,
		),
	)
	write_overlay(
		"windows/core/ntuser/kernel/hooks.c",
		lambda t: replace_once(t, "(BYTE)pqmsg->msg.wParam = (BYTE)emsg.paramL;", "*(PBYTE)&pqmsg->msg.wParam = (BYTE)emsg.paramL;", "hooks.c lvalue cast"),
	)
	write_overlay(
		"windows/core/ntuser/kernel/init.c",
		lambda t: replace_once(
			replace_once(
				replace_once(t, "        switch (pcur->rt) {", "        switch ((ULONG_PTR)pcur->rt) {", "init.c switch"),
				"        case RT_ICON:",
				"        case (ULONG_PTR)RT_ICON:",
				"init.c RT_ICON",
			),
			"        case RT_CURSOR:",
			"        case (ULONG_PTR)RT_CURSOR:",
			"init.c RT_CURSOR",
		),
	)
	write_overlay(
		"windows/core/ntuser/kernel/ntinput.c",
		lambda t: replace_once(
			t,
			"VOID RawInputThread(\n    PRIT_INIT pInitData)\n{\n    KPRIORITY      Priority;",
			"VOID RawInputThread(\n    PVOID pInitDataArg)\n{\n    PRIT_INIT      pInitData = (PRIT_INIT)pInitDataArg;\n    KPRIORITY      Priority;",
			"ntinput.c RawInputThread",
		),
	)
	write_overlay(
		"windows/core/ntuser/kernel/ntstubs.c",
		lambda t: replace_once(
			replace_once(
				t,
				"BOOL NtUserSetObjectInformation(  // API SetUserObjectInformationA/W\n    IN HANDLE hObject,\n    IN int nIndex,\n    IN PVOID pvInfo,",
				"BOOL NtUserSetObjectInformation(  // API SetUserObjectInformationA/W\n    IN HANDLE hObject,\n    IN int nIndex,\n    IN LPCVOID pvInfo,",
				"ntstubs.c NtUserSetObjectInformation",
			),
			"(PBYTE)pData += cbWriteSize;",
			"*(PBYTE *)&pData += cbWriteSize;",
			"ntstubs.c lvalue cast",
		),
	)
	write_overlay("windows/core/ntuser/kernel/rare.c", lambda t: replace_once(t, "#define uDataRead ((UINT)fWinIniChanged)", "#define uDataRead (*(UINT *)&(fWinIniChanged))", "rare.c uDataRead"))
	write_overlay(
		"windows/core/ntuser/inc/ntcb.h",
		lambda t: replace_once(
			t,
			"CALC_SIZE_STRING_OUT((LONG)retval);",
			"{ LONG _cchOut = (LONG)retval; CALC_SIZE_STRING_OUT(_cchOut); retval = (LRESULT)_cchOut; }",
			"ntcb.h CALC_SIZE_STRING_OUT",
		),
	)
	write_overlay(
		"windows/core/ntuser/kernel/winsta.c",
		lambda t: replace_once(t, "(PBYTE)ccxpwchDest += pNameInfo->Name.Length;", "*(PBYTE *)&ccxpwchDest += pNameInfo->Name.Length;", "winsta.c lvalue cast"),
	)

	# 10. ttfd/fdfon.c lvalue casts (pdire is register-qualified, so assign directly).
	write_overlay(
		"windows/core/ntgdi/fondrv/tt/ttfd/fdfon.c",
		lambda t: t.replace("((PBYTE)pdire) += SIZE_DIR_ENTRY", "pdire = (sfnt_DirectoryEntry *)((PBYTE)pdire + SIZE_DIR_ENTRY)"),
	)

	# 11. halftone/ht MSVC lvalue-cast overlays
	write_overlay(
		"windows/core/ntgdi/halftone/ht/htalias.c",
		lambda t: replace_once(t, "(LONG)cAAData = cIn;", "cAAData = (DWORD)cIn;", "htalias.c cAAData"),
	)
	write_overlay(
		"windows/core/ntgdi/halftone/ht/htapi.c",
		lambda t: replace_once(
			replace_once(
				t,
				"#define _RegDataIdx     ((DWORD)(dwBuf[0]))\n"
				"#define _MaxMulDiv      ((FD6)(dwBuf[0]))\n"
				"#define _cC             ((DWORD)(dwBuf[1]))\n"
				"#define _cM             ((DWORD)(dwBuf[2]))\n"
				"#define _cY             ((DWORD)(dwBuf[3]))\n"
				"#define _MaxCMY         ((DWORD)(dwBuf[4]))\n"
				"#define _Idx            ((DWORD)(dwBuf[5]))",
				"#define _RegDataIdx     (*(DWORD *)&(dwBuf[0]))\n"
				"#define _MaxMulDiv      (*(FD6 *)&(dwBuf[0]))\n"
				"#define _cC             (*(DWORD *)&(dwBuf[1]))\n"
				"#define _cM             (*(DWORD *)&(dwBuf[2]))\n"
				"#define _cY             (*(DWORD *)&(dwBuf[3]))\n"
				"#define _MaxCMY         (*(DWORD *)&(dwBuf[4]))\n"
				"#define _Idx            (*(DWORD *)&(dwBuf[5]))",
				"htapi.c dwBuf macros",
			),
			"(LPBYTE)pOutputBuffer += (cbBufSize - cbBufScan);",
			"(*(LPBYTE *)&(pOutputBuffer)) += (cbBufSize - cbBufScan);",
			"htapi.c pOutputBuffer",
		),
	)
	write_overlay(
		"windows/core/ntgdi/halftone/ht/htmath.c",
		lambda t: replace_once(
			t,
			"#define NEG_U64(QH, QL)                                                     \\\n"
			"        (DWORD)(QH)=(DWORD)~(DWORD)(QH); (DWORD)(QL)=(DWORD)~(DWORD)(QL);   \\\n"
			"\tif (!(++((DWORD)(QL)))) { ++((DWORD)(QH)); }\n\n"
			"#define U64AddU64(QH, QL, Q0H, Q0L)                                         \\\n"
			"\tif (((DWORD)(QL)+=(DWORD)(Q0L))<(DWORD)(Q0L)) { ++((DWORD)(QH)); }  \\\n"
			"        (DWORD)(QH) += (DWORD)(Q0H)\n\n"
			"#define U64AddU32(QH, QL, uD)                                               \\\n"
			"\tif (((DWORD)(QL)+=(DWORD)(uD))<(DWORD)(uD)) { ++((DWORD)(QH)); }\n\n"
			"#define U64DivFD6_1(xH, xL, uD) {                                           \\\n"
			"        DWORD   xT;                                                         \\\n"
			"\tif (((DWORD)(xL)+=(DWORD)FD6_p5)<(DWORD)FD6_p5) { ++((DWORD)(xH)); }\\\n"
			"        (DWORD)(uD)=(DWORD)(((xT=(DWORD)((DWORD)(xH) << 12) |               \\\n"
			"                                 (DWORD)((DWORD)(xL) >> 20)) /              \\\n"
			"                             (DWORD)62500) << 16);                          \\\n"
			"        (DWORD)(uD)|=(DWORD)((DWORD)((DWORD)((xT % (DWORD)62500)<<16) |     \\\n"
			"                                     (DWORD)(((DWORD)(xL)>>4) & 0xffffL)) / \\\n"
			"                             (DWORD)62500);  }",
			"#define NEG_U64(QH, QL)                                                     \\\n"
			"        (*(DWORD *)&(QH))=~(DWORD)(QH); (*(DWORD *)&(QL))=~(DWORD)(QL);     \\\n"
			"\tif (!(++(*(DWORD *)&(QL)))) { ++(*(DWORD *)&(QH)); }\n\n"
			"#define U64AddU64(QH, QL, Q0H, Q0L)                                         \\\n"
			"\tif (((*(DWORD *)&(QL))+=(DWORD)(Q0L))<(DWORD)(Q0L)) { ++(*(DWORD *)&(QH)); } \\\n"
			"        (*(DWORD *)&(QH)) += (DWORD)(Q0H)\n\n"
			"#define U64AddU32(QH, QL, uD)                                               \\\n"
			"\tif (((*(DWORD *)&(QL))+=(DWORD)(uD))<(DWORD)(uD)) { ++(*(DWORD *)&(QH)); }\n\n"
			"#define U64DivFD6_1(xH, xL, uD) {                                           \\\n"
			"        DWORD   xT;                                                         \\\n"
			"\tif (((*(DWORD *)&(xL))+=(DWORD)FD6_p5)<(DWORD)FD6_p5) { ++(*(DWORD *)&(xH)); }\\\n"
			"        (*(DWORD *)&(uD))=(DWORD)(((xT=(DWORD)((DWORD)(xH) << 12) |         \\\n"
			"                                 (DWORD)((DWORD)(xL) >> 20)) /              \\\n"
			"                             (DWORD)62500) << 16);                          \\\n"
			"        (*(DWORD *)&(uD))|=(DWORD)((DWORD)((DWORD)((xT % (DWORD)62500)<<16) | \\\n"
			"                                     (DWORD)(((DWORD)(xL)>>4) & 0xffffL)) / \\\n"
			"                             (DWORD)62500);  }",
			"htmath.c U64 macros",
		),
	)
	write_overlay(
		"windows/core/ntgdi/halftone/ht/htsetbmp.h",
		lambda t: replace_once(
			t,
			"#define PPAT_NEXT(pCur, pEnd, cbWrap)                                       \\\n"
			"{                                                                           \\\n"
			"    if (((LPBYTE)(pCur) += SIZE_PER_PAT) >= (LPBYTE)(pEnd)) {               \\\n"
			"                                                                            \\\n"
			"        (LPBYTE)(pCur) += (cbWrap);                                         \\\n"
			"    }                                                                       \\\n"
			"}\n\n"
			"#define PPAT_NEXT_CONTINUE(pCur, pEnd, cbAdd, cbWrap)                       \\\n"
			"{                                                                           \\\n"
			"    if (((LPBYTE)(pCur) += (cbAdd)) < (LPBYTE)(pEnd)) {                     \\\n"
			"                                                                            \\\n"
			"        continue;                                                           \\\n"
			"    }                                                                       \\\n"
			"                                                                            \\\n"
			"    (LPBYTE)(pCur) += (cbWrap);                                             \\\n"
			"}",
			"#define PPAT_NEXT(pCur, pEnd, cbWrap)                                       \\\n"
			"{                                                                           \\\n"
			"    if (((*(LPBYTE *)&(pCur)) += SIZE_PER_PAT) >= (LPBYTE)(pEnd)) {         \\\n"
			"        (*(LPBYTE *)&(pCur)) += (cbWrap);                                   \\\n"
			"    }                                                                       \\\n"
			"}\n\n"
			"#define PPAT_NEXT_CONTINUE(pCur, pEnd, cbAdd, cbWrap)                       \\\n"
			"{                                                                           \\\n"
			"    if (((*(LPBYTE *)&(pCur)) += (cbAdd)) < (LPBYTE)(pEnd)) {               \\\n"
			"        continue;                                                           \\\n"
			"    }                                                                       \\\n"
			"    (*(LPBYTE *)&(pCur)) += (cbWrap);                                       \\\n"
			"}",
			"htsetbmp.h PPAT macros",
		),
	)
	write_overlay(
		"windows/core/ntgdi/halftone/ht/htgetbmp.h",
		lambda t: t
			.replace("*((LPDWORD)pbDst)++ = ~*((LPDWORD)pbSrc)++;", "*(LPDWORD)pbDst = ~*(LPDWORD)pbSrc; pbDst += sizeof(DWORD); pbSrc += sizeof(DWORD);")
			.replace("*((LPDWORD)pbDst)++ |= ~*((LPDWORD)pbSrc)++;", "*(LPDWORD)pbDst |= ~*(LPDWORD)pbSrc; pbDst += sizeof(DWORD); pbSrc += sizeof(DWORD);")
			.replace("*((LPDWORD)pbDst)++ |= *((LPDWORD)pbSrc)++;", "*(LPDWORD)pbDst |= *(LPDWORD)pbSrc; pbDst += sizeof(DWORD); pbSrc += sizeof(DWORD);"),
	)
	def patch_lpbyte_lvalue(t: str) -> str:
		t = t.replace("#define pbDst   ((LPBYTE)pDstBGR)", "#define pbDst   (*(LPBYTE *)&(pDstBGR))")
		t = t.replace("#define pbIn    ((LPBYTE)pIn)", "#define pbIn    (*(LPBYTE *)&(pIn))")
		t = t.replace("#define pwIn    ((LPWORD)pInCur)", "#define pwIn    (*(LPWORD *)&(pInCur))")
		t = t.replace("#define pbIB    ((LPBYTE)pInBuf)", "#define pbIB    (*(LPBYTE *)&(pInBuf))")
		t = t.replace("#define pbIB        ((LPBYTE)pInBuf)", "#define pbIB        (*(LPBYTE *)&(pInBuf))")
		t = t.replace("#define pwIn        ((LPWORD)pbIn)", "#define pwIn        (*(LPWORD *)&(pbIn))")
		t = t.replace("#define pdwIn       ((LPDWORD)pbIn)", "#define pdwIn       (*(LPDWORD *)&(pbIn))")
		return re.sub(r"\(LPBYTE\)([A-Za-z_][A-Za-z0-9_.\->]*)\s*(\+=|-=)", r"(*(LPBYTE *)&(\1)) \2", t)

	write_overlay(
		"windows/core/ntgdi/halftone/ht/htpat.h",
		lambda t: replace_once(
			t,
			"#define INC_PPAT(p,i)           (LPBYTE)(p) += (i * SIZE_PER_PAT)",
			"#define INC_PPAT(p,i)           (*(LPBYTE *)&(p)) += (i * SIZE_PER_PAT)",
			"htpat.h INC_PPAT",
		),
	)
	write_overlay(
		"windows/core/ntgdi/halftone/ht/htstret.h",
		lambda t: t.replace(
			"while (((LPBYTE)pDst += AAHdr.AABufInc) != (LPBYTE)AAHdr.pAABufEnd);",
			"while (((*(LPBYTE *)&(pDst)) += AAHdr.AABufInc) != (LPBYTE)AAHdr.pAABufEnd);",
		),
	)
	write_overlay(
		"windows/core/ntgdi/halftone/ht/htsetbmp.c",
		lambda t: t
			.replace("*((LPDWORD)pwDst)++ = GET_16BPP_COPY_DW_MASK(", "*(*(LPDWORD *)&(pwDst))++ = GET_16BPP_COPY_DW_MASK(")
			.replace("#define pW      ((LPWORD)pB)", "#define pW      (*(LPWORD *)&(pB))")
			.replace("#define pDW     ((LPDWORD)pB)", "#define pDW     (*(LPDWORD *)&(pB))"),
	)
	for rel in (
		"windows/core/ntgdi/halftone/ht/htgetbmp.c",
		"windows/core/ntgdi/halftone/ht/htpat.c",
		"windows/core/ntgdi/halftone/ht/htstret.c",
	):
		write_overlay(rel, patch_lpbyte_lvalue)

	# Allow win32k to boot cleanly without drivers\dxg.sys by wiring a safe 96-entry
	# no-op DRVFN table into gpDxFuncs when EngLoadImage(L"drivers\\dxg.sys") returns NULL.
	def patch_ddsup(t: str) -> str:
		noop_decl = (
			"static ULONG_PTR APIENTRY DxNoopFallback(VOID) { return 0; }\n"
			"static ULONG_PTR APIENTRY DxTrueFallback(VOID) { return 1; }\n"
			"static DRVFN gaNoopDxFuncs[96];\n"
			"static BOOLEAN gbNoopDxInit = FALSE;\n"
			"static VOID InitNoopDxFuncs(VOID)\n"
			"{\n"
			"    if (!gbNoopDxInit) {\n"
			"        for (ULONG i = 0; i < 96; i++) {\n"
			"            gaNoopDxFuncs[i].iFunc = i;\n"
			"            gaNoopDxFuncs[i].pfn = (PFN)DxNoopFallback;\n"
			"        }\n"
			"        gaNoopDxFuncs[INDEX_DxDdEnableDirectDraw].pfn = (PFN)DxTrueFallback;\n"
			"        gbNoopDxInit = TRUE;\n"
			"    }\n"
			"}\n"
		)
		t = replace_once(
			t,
			"DRVFN *gpDxFuncs = NULL;\n",
			"DRVFN *gpDxFuncs = NULL;\n" + noop_decl,
			"ddsup.cxx noop table decl",
		)
		t = replace_once(
			t,
			'        WARNING("Failed on loading dxg.sys");\n'
			'\n'
			'        //\n'
			'        // fall through to error handling code.\n'
			'        //\n'
			'        NtStatus = STATUS_DLL_NOT_FOUND;\n',
			'        WARNING("dxg.sys not present; using no-op DirectDraw fallback table");\n'
			'        InitNoopDxFuncs();\n'
			'        gpDxFuncs = gaNoopDxFuncs;\n'
			'        return STATUS_SUCCESS;\n',
			"ddsup.cxx optional dxg fallback",
		)
		return t

	write_overlay("windows/core/ntgdi/gre/ddsup.cxx", patch_ddsup)


def listmung(list_text: str, tpl_text: str) -> str:
	"""Python port of XP sdktools/listmung/listmung.c."""
	raw_lines = [l.rstrip("\r\n") for l in list_text.splitlines()]
	# myfgets skips empty lines and lines starting with a space.
	lines = [l for l in raw_lines if l and not l.startswith(" ")]

	def is_translate_tag(s: str) -> bool:
		low = s.lower()
		return low.startswith("begintranslate") or low.startswith("endtranslate")

	def is_comment_or_tag(s: str) -> bool:
		return s.startswith(";") or is_translate_tag(s)

	def fmt_line(tpl_line: str, item: str, idx: int, upper_pad: bool = False) -> str:
		if upper_pad:
			s = tpl_line.replace("%%FOR_ALL_UPPER%%", f"{item:<45}", 1)
		else:
			s = tpl_line
		if "%%INDEX%%" in s:
			s = s.replace("%%INDEX%%", str(idx), 1)
		return s

	out: list[str] = []
	for tline in tpl_text.splitlines():
		if "%%FOR_ALL_UPPER%%" in tline:
			idx = 0
			for item in lines:
				if item.startswith(";"):
					out.append(f"// {item}")
				else:
					up = item.upper()
					if is_translate_tag(item):
						out.append(fmt_line(tline, up, idx, upper_pad=True))
					else:
						out.append(fmt_line(tline, up, idx, upper_pad=True))
						idx += 1
		elif "%%FOR_ALL%%" in tline:
			idx = 0
			for item in lines:
				if not item.startswith(";"):
					s = tline.replace("%%FOR_ALL%%", item, 1)
					if "%%INDEX%%" in s:
						s = s.replace("%%INDEX%%", str(idx), 1)
					out.append(s)
					idx += 1
		elif "%%FOR_ALL_BUT_LAST%%" in tline:
			items = [x for x in lines if not is_comment_or_tag(x)]
			for idx, item in enumerate(items[:-1]):
				s = tline.replace("%%FOR_ALL_BUT_LAST%%", item, 1)
				if "%%INDEX%%" in s:
					s = s.replace("%%INDEX%%", str(idx), 1)
				out.append(s)
		elif "%%FOR_LAST%%" in tline:
			items = [x for x in lines if not is_comment_or_tag(x)]
			if items:
				idx = len(items) - 1
				s = tline.replace("%%FOR_LAST%%", items[-1], 1)
				if "%%INDEX%%" in s:
					s = s.replace("%%INDEX%%", str(idx), 1)
				out.append(s)
		else:
			out.append(tline)
	return "\n".join(out) + "\n"


def preprocess_list(src: Path, dst: Path, extra_defs: list[str] | None = None) -> None:
	if not is_stale([dst], [src]):
		return
	dst.parent.mkdir(parents=True, exist_ok=True)
	cmd = [
		str(CLANG),
		"--target=powerpcle-pc-windows-msvc",
		"-E",
		"-P",
		"-x",
		"c",
		"-D_PPC_=1",
		"-DPPC=1",
		"-DWINNT=1",
		"-D_WIN32_WINNT=0x0501",
		"-D_HYDRA_",
		*CORE_FEATURE_DEFINES,
		*(extra_defs or []),
		str(src),
		"-o",
		str(dst),
	]
	res = run(cmd, check=False)
	if res.returncode != 0:
		raise RuntimeError(f"Preprocess failed for {src}:\n{res.stderr}")


def generate_w32inc_headers() -> None:
	"""Generate ptag.h and dbgtag.h per windows/core/w32inc/makefile.inc."""
	GEN_DIR.mkdir(parents=True, exist_ok=True)

	# ptag.h
	ptag_lst = OV_CORE / "ntuser/kernel/ptag.lst"
	ptag_tpl = OV_CORE / "ntuser/kernel/ptag.tpl"
	ptag_h = GEN_DIR / "ptag.h"
	if is_stale([ptag_h], [ptag_lst, ptag_tpl]):
		munged = listmung(ptag_lst.read_text(errors="replace"), ptag_tpl.read_text(errors="replace"))
		rows: list[tuple[str, str, str]] = []
		for line in munged.splitlines():
			s = line.strip()
			if not s or s.startswith(";"):
				continue
			parts = s.split()
			if len(parts) >= 3:
				rows.append((parts[0], parts[1], parts[2]))
		out = [f"#define TAG_{name} DEFINE_POOLTAG(({ch}), {idx})" for name, ch, idx in rows]
		out.extend(f"DECLARE_POOLTAG({name}, ({ch}), {idx})" for name, ch, idx in rows)
		write_if_changed(ptag_h, "\n".join(out) + "\n")

	# dbgtag.h
	dbg_lst = OV_CORE / "w32inc/dbgtag.lst"
	dbg_tpl = OV_CORE / "w32inc/dbgtag.tpl"
	dbg_h = GEN_DIR / "dbgtag.h"
	if is_stale([dbg_h], [dbg_lst, dbg_tpl]):
		munged = listmung(dbg_lst.read_text(errors="replace"), dbg_tpl.read_text(errors="replace"))
		rows4: list[tuple[str, str, str, str]] = []
		for line in munged.splitlines():
			s = line.strip()
			if not s or s.startswith(";"):
				continue
			parts = [p.strip() for p in s.split(",", 3)]
			if len(parts) == 4:
				rows4.append((parts[0], parts[1], parts[2], parts[3]))
		out = [f"#define DBGTAG_{name} {idx}" for name, _, _, idx in rows4]
		out.extend(f"DECLARE_DBGTAG({name}, {desc}, {flags}, {idx})" for name, desc, flags, idx in rows4)
		write_if_changed(dbg_h, "\n".join(out) + "\n")


def generate_ntuser_lists() -> None:
	"""Generate cscall.h, callback.h, msgdef.h, and callcf.c."""
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	inc_dir = OV_CORE / "ntuser/inc"

	for stem, tpl_name, out_name in (
		("scf", "cscall.tpl", "cscall.h"),
		("cb", "callback.tpl", "callback.h"),
		("msgdef", "msgdef.tpl", "msgdef.h"),
	):
		lst_src = inc_dir / f"{stem}.lst"
		lst_pp = GEN_DIR / f"{stem}.lst"
		tpl_src = inc_dir / tpl_name
		out_path = GEN_DIR / out_name
		preprocess_list(lst_src, lst_pp)
		if is_stale([out_path], [lst_pp, tpl_src]):
			write_if_changed(out_path, listmung(lst_pp.read_text(errors="replace"), tpl_src.read_text(errors="replace")))

	callcf_tpl = OV_CORE / "ntuser/kernel/callcf.tpl"
	callcf_c = GEN_DIR / "callcf.c"
	scf_pp = GEN_DIR / "scf.lst"
	if is_stale([callcf_c], [scf_pp, callcf_tpl]):
		write_if_changed(callcf_c, listmung(scf_pp.read_text(errors="replace"), callcf_tpl.read_text(errors="replace")))


def generate_strid() -> None:
	"""Generate strid.h, strid.rc, and Unicode MSG00001.bin from ntuser/kernel/strid.mc."""
	mc_src = OV_CORE / "ntuser/kernel/strid.mc"
	out_dir = GEN_DIR / "strid"
	strid_h = out_dir / "strid.h"
	strid_rc = out_dir / "strid.rc"
	msg_bin = out_dir / "MSG00001.bin"
	msg_bin_lc = out_dir / "msg00001.bin"
	if not is_stale([strid_h, strid_rc, msg_bin], [mc_src]):
		return
	out_dir.mkdir(parents=True, exist_ok=True)
	# Normalize for GNU windmc: lowercase the 'D' in MessageID= and pad empty bodies.
	lines = mc_src.read_text(errors="replace").splitlines(keepends=True)
	fixed: list[str] = []
	prev_lang = False
	for line in lines:
		stripped = line.strip()
		if prev_lang and stripped == ".":
			fixed.append(" \n")
		if line.startswith("MessageID="):
			line = "MessageId=" + line[len("MessageID=") :]
		fixed.append(line)
		prev_lang = "language=" in stripped.lower()
	patched_mc = out_dir / "strid.mc"
	patched_mc.write_text("".join(fixed))

	# ntuser/kernel/makefile.inc passes -U (UTF-16LE message table for RtlLoadStringOrError).
	res = run(
		["x86_64-w64-mingw32-windmc", "-a", "-U", "-h", str(out_dir), "-r", str(out_dir), str(patched_mc)],
		check=False,
	)
	if res.returncode != 0:
		raise RuntimeError(f"windmc failed on strid.mc:\n{res.stdout}\n{res.stderr}")
	if msg_bin.exists() and not msg_bin_lc.exists():
		msg_bin_lc.symlink_to("MSG00001.bin")


def build_host_kbdtool() -> Path:
	"""Build XP sdktools/kbdtool natively on Linux using a tiny POSIX shim for VK_* + Win32 typedefs."""
	host_dir = GEN_DIR / "kbdtool_host"
	kbdtool_bin = host_dir / "kbdtool"
	src_c = XP_ROOT / "sdktools/kbdtool/kbdtxt2c.c"
	getopt_c = XP_ROOT / "sdktools/kbdtool/getopt.c"
	kbdx_h = XP_ROOT / "sdktools/kbdtool/kbdx.h"
	winuser_h = XP_ROOT / "public/sdk/inc/winuser.h"
	winuserp_h = XP_ROOT / "public/internal/windows/inc/winuserp.h"
	if not is_stale([kbdtool_bin], [src_c, getopt_c, kbdx_h]):
		return kbdtool_bin

	host_dir.mkdir(parents=True, exist_ok=True)
	# Extract VK_* #defines directly from XP winuser.h and winuserp.h so every constant matches XP exactly.
	vk_lines: list[str] = []
	seen: set[str] = set()
	for hdr in (winuser_h, winuserp_h):
		for line in hdr.read_text(errors="replace").splitlines():
			m = re.match(r"^\s*#define\s+(VK_[A-Z0-9_]+)\s+(.+)$", line)
			if m and m.group(1) not in seen:
				seen.add(m.group(1))
				vk_lines.append(f"#define {m.group(1)} {m.group(2)}")

	windef_shim = """#pragma once
#include <stdint.h>
#include <ctype.h>
#include <string.h>
#include <strings.h>
typedef void VOID;
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short USHORT, WORD, WCHAR;
typedef unsigned int UINT, DWORD;
typedef long LONG;
typedef unsigned long ULONG;
typedef char *LPSTR, *PSTR;
typedef const char *LPCSTR;
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif
#define LOBYTE(w) ((BYTE)((w) & 0xff))
#define max(a, b) (((a) > (b)) ? (a) : (b))
#define _stricmp strcasecmp
#define _strcmpi strcasecmp
#define _strnicmp strncasecmp
#define _strdup strdup
#define LCMAP_UPPERCASE 0x00000200
static inline int LCMapStringW(DWORD locale, DWORD flags, const WCHAR *src, int cchSrc, WCHAR *dst, int cchDst) {
	(void)locale; (void)flags;
	if (cchSrc <= 0 || cchDst <= 0) return 0;
	for (int i = 0; i < cchSrc && i < cchDst; i++) {
		WCHAR c = src[i];
		dst[i] = (c < 128) ? (WCHAR)toupper((int)c) : c;
	}
	return cchSrc < cchDst ? cchSrc : cchDst;
}
static inline char *_strupr(char *s) {
	for (char *p = s; *p; p++) *p = (char)toupper((unsigned char)*p);
	return s;
}
static inline char *_strlwr(char *s) {
	for (char *p = s; *p; p++) *p = (char)tolower((unsigned char)*p);
	return s;
}
"""
	windows_shim = '#pragma once\n#include "windef.h"\n' + "\n".join(vk_lines) + "\n"
	write_if_changed(host_dir / "windef.h", windef_shim)
	write_if_changed(host_dir / "windows.h", windows_shim)
	write_if_changed(host_dir / "winuserp.h", "#pragma once\n")

	# kbdtxt2c.c has a few MSVC-isms; -DWIN32 keeps getopt.c from pulling POSIX <unistd.h>.
	res = run(
		[
			"gcc",
			"-O2",
			"-DWIN32",
			"-D__cdecl=",
			"-D_cdecl=",
			"-Dstricmp=strcasecmp",
			"-Dstrnicmp=strncasecmp",
			"-Dstrupr=_strupr",
			"-Dstrlwr=_strlwr",
			"-w",
			f"-I{host_dir}",
			f"-I{XP_ROOT / 'sdktools/kbdtool'}",
			str(src_c),
			"-o",
			str(kbdtool_bin),
		],
		check=False,
	)
	if res.returncode != 0:
		raise RuntimeError(f"Host kbdtool build failed:\n{res.stdout}\n{res.stderr}")
	return kbdtool_bin


def generate_kbdus() -> Path:
	"""Generate win32k/gen/kbdus.c + kbdus.h from XP kbdus.txt via host kbdtool -k."""
	kbd_txt = XP_ROOT / "windows/core/ntuser/kbd/txt/kbdus.txt"
	kbd_dir = GEN_DIR / "kbd"
	kbdus_c = kbd_dir / "kbdus.c"
	kbdus_h = kbd_dir / "kbdus.h"
	kbdtool = build_host_kbdtool()
	if not is_stale([kbdus_c, kbdus_h], [kbd_txt, kbdtool]):
		return kbdus_c
	kbd_dir.mkdir(parents=True, exist_ok=True)
	res = run([str(kbdtool), "-k", str(kbd_txt)], cwd=kbd_dir, check=False)
	if res.returncode != 0:
		raise RuntimeError(f"kbdtool -k kbdus.txt failed:\n{res.stdout}\n{res.stderr}")
	# kbdtool writes uppercase or lowercase depending on input; normalize expected lowercase aliases.
	for name in ("kbdus.c", "kbdus.h"):
		p = kbd_dir / name
		if not p.exists():
			for cand in kbd_dir.iterdir():
				if cand.name.lower() == name:
					cand.rename(p)
					break
	if not kbdus_c.exists():
		raise RuntimeError(f"kbdtool did not produce {kbdus_c}")
	return kbdus_c


def parse_w32_services() -> list[tuple[str, int, int]]:
	"""Preprocess windows/core/kmode/services.tab and parse (name, numargs, err_ret)."""
	OUT_W32_GEN.mkdir(parents=True, exist_ok=True)
	raw_tab = OV_CORE / "kmode/services.tab"
	pp_tab = OUT_W32_GEN / "services.tab"
	preprocess_list(raw_tab, pp_tab)

	entries: list[tuple[str, int, int]] = []
	for line in pp_tab.read_text(errors="replace").splitlines():
		if not line or line[0] in (" ", "\t", "\r", "\n"):
			continue
		parts = [p.strip() for p in line.split(",")]
		if len(parts) < 2:
			continue
		name = parts[0]
		argc = int(parts[1])
		err_ret = int(parts[2]) if len(parts) >= 3 and parts[2] else 1
		entries.append((name, argc, err_ret))
	return entries


def generate_w32_syscalls() -> tuple[Path, Path, list[tuple[str, int, int]]]:
	"""Generate out/gen/w32/systable.s and out/gen/w32/w32stubs.s (+ out/lib/w32umode.lib)."""
	entries = parse_w32_services()
	systable_s = OUT_W32_GEN / "systable.s"
	w32stubs_s = OUT_W32_GEN / "w32stubs.s"
	pp_tab = OUT_W32_GEN / "services.tab"

	inreg = 8
	total_args = sum(argc for _, argc, _ in entries)
	count = len(entries)

	if is_stale([systable_s, w32stubs_s], [pp_tab, Path(__file__)]):
		# 1. Kernel dispatch table: W32pServiceTable with .long .toc at W32pServiceTable - 4.
		tb: list[str] = [
			"// Generated Win32k PPC system service dispatch table (from windows/core/kmode/services.tab).\n\n",
			"\t.rdata\n",
			"\t.align\t4\n",
			"\t.globl\tW32pServiceTable\n",
			"\t.long\t.toc\n",
			"W32pServiceTable:\n",
		]
		arg_bytes: list[int] = []
		for name, argc, _ in entries:
			extra = max(0, argc - inreg)
			bias = 1 if extra > 0 else 0
			arg_bytes.append(extra * 4)
			tb.append(f"\t.extern\t..Nt{name}\n")
			tb.append(f"\t.word\t..Nt{name}+{bias}\n")

		tb.extend([
			"\n\t.rdata\n",
			"\t.align\t2\n",
			"\t.globl\tgDispatchTableValues\n",
			"gDispatchTableValues:\n",
			f"\t.short\t{count}, {total_args & 0xFFFF}\n",
			"\n\t.data\n",
			"\t.align\t2\n",
			"\t.globl\tW32pServiceLimit\n",
			"W32pServiceLimit:\n",
			f"\t.word\t{count}\n",
			"\n\t.rdata\n",
			"\t.align\t4\n",
			"\t.globl\tW32pArgumentTable\n",
			"W32pArgumentTable:\n",
		])
		padded = list(arg_bytes)
		while len(padded) % 8 != 0:
			padded.append(0)
		for i in range(0, len(padded), 8):
			row = ",".join(str(b) for b in padded[i : i + 8])
			tb.append(f"\t.byte\t{row}\n")
		write_if_changed(systable_s, "".join(tb))

		# 2. User-mode stubs: ServiceNumber = 0x1000 + index, isolated glue _W32SysCallGlue / ..W32SysCallInstr.
		us: list[str] = [
			"// Generated Win32k PPC user-mode system service stubs (ServiceNumber = 0x1000 + index).\n\n",
			"#include <kxppc.h>\n\n",
			"\t.text\n",
			"\t.align\t5\n\n",
			"\tSPECIAL_ENTRY(_W32SysCallGlue)\n",
			"\tstw\tr.31, 4(r.sp)\n",
			"\tmflr\tr.31\n",
			"\tstw\tr.2, 8(r.sp)\n",
			"\tPROLOGUE_END(_W32SysCallGlue)\n",
			"\tori\tr.2, r.0, 0\n",
			"\tbl\t..W32SysCallInstr\n",
			"\tmtlr\tr.31\n",
			"\tlwz\tr.31, 4(r.sp)\n",
			"\tlwz\tr.2, 8(r.sp)\n",
			"\tSPECIAL_EXIT(_W32SysCallGlue)\n\n",
			"\t.text\n",
			"\t.align\t2\n",
			"\t.globl\t..W32SysCallInstr\n",
			"..W32SysCallInstr:\n",
			"\tsc\n",
			"\tblr\n\n",
		]
		for idx, (name, _, _) in enumerate(entries):
			svc = 0x1000 + idx
			us.append("\t.reldata\n")
			us.append("\t.align\t2\n")
			us.append(f"\t.globl\tZw{name}, Nt{name}, ..Nt{name}, ..Zw{name}\n")
			us.append(f"Zw{name}:\n")
			us.append(f"Nt{name}:\t.long\t..W32SysCallInstr, 0x{svc:x}\n")
			us.append("\t.text\n")
			us.append(f"..Zw{name}:\n")
			us.append(f"..Nt{name}:\tli\tr.0, 0x{svc:x}\n")
			us.append("\t\tb\t.._W32SysCallGlue\n")

		us.extend([
			"\n\t.rdata\n",
			"\t.align\t2\n",
			"\t.globl\tgDispatchTableValues\n",
			"gDispatchTableValues:\n",
			f"\t.short\t{count}, {total_args & 0xFFFF}\n",
		])
		write_if_changed(w32stubs_s, "".join(us))

	# Assemble w32stubs.s -> out/lib/w32umode.lib
	w32stubs_obj = OBJ_DIR / "umode/w32stubs.obj"
	if is_stale([OUT_W32UMODE_LIB], [w32stubs_s]):
		w32stubs_obj.parent.mkdir(parents=True, exist_ok=True)
		asm_inc = [
			f"-I{KERNEL_GEN_DIR / 'inc'}",
			f"-I{SRC_DIR / 'base/ntos/inc'}",
			f"-I{SRC_DIR / 'public/sdk/inc'}",
		]
		res = run([str(CLANG), *COMMON_ASM_FLAGS, *asm_inc, "-c", str(w32stubs_s), "-o", str(w32stubs_obj)], check=False)
		if res.returncode != 0:
			raise RuntimeError(f"Assembling w32stubs.s failed:\n{res.stderr}")
		res = run([str(LLVM_LIB), "/machine:ppc", f"/out:{OUT_W32UMODE_LIB}", str(w32stubs_obj)], check=False)
		if res.returncode != 0:
			raise RuntimeError(f"Archiving w32umode.lib failed:\n{res.stderr}")
		print(f"[gen] w32umode.lib built ({count} GUI syscalls, {OUT_W32UMODE_LIB.stat().st_size:,} B)")

	return systable_s, w32stubs_s, entries


def generate_win32k_def() -> Path:
	"""Preprocess windows/core/kmode/win32k.src + PPC runtime forwarders into win32k/gen/win32k.def."""
	def_src = OV_CORE / "kmode/win32k.src"
	def_out = GEN_DIR / "win32k.def"
	if not is_stale([def_out], [def_src, Path(__file__)]):
		return def_out
	GEN_DIR.mkdir(parents=True, exist_ok=True)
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
			"-D_HYDRA_",
			"-DWINNT=1",
			str(def_src),
		],
		check=False,
	)
	if res.returncode != 0:
		raise RuntimeError(f"Preprocessing win32k.src failed:\n{res.stderr}")

	lines = [l for l in res.stdout.splitlines() if l.strip()]
	# Add PPC display-driver forwarders (matching NT4 PPC win32k.src + XP IA64/AMD64 runtime forwarders).
	ppc_forwarders = [
		"    RtlCopyMemory                 = NTOSKRNL.RtlCopyMemory",
		"    RtlMoveMemory                 = NTOSKRNL.RtlMoveMemory",
		"    RtlFillMemory                 = NTOSKRNL.RtlFillMemory",
		"    RtlZeroMemory                 = NTOSKRNL.RtlZeroMemory",
		"    RtlPcToFileHeader             = NTOSKRNL.RtlPcToFileHeader",
		"    RtlLookupFunctionEntry        = NTOSKRNL.RtlLookupFunctionEntry",
		"    RtlVirtualUnwind              = NTOSKRNL.RtlVirtualUnwind",
		"    RtlUnwind2                    = NTOSKRNL.RtlUnwind2",
		"    memcpy                        = NTOSKRNL.memcpy",
		"    memset                        = NTOSKRNL.memset",
		"    memmove                       = NTOSKRNL.memmove",
		"    memcmp                        = NTOSKRNL.memcmp",
		"    __C_specific_handler          = NTOSKRNL.__C_specific_handler",
		"    __jump_unwind                 = NTOSKRNL.__jump_unwind",
	]
	lines.extend(ppc_forwarders)
	write_if_changed(def_out, "\n".join(lines) + "\n")
	return def_out


def generate_win32k_res() -> Path:
	"""Compile windows/core/kmode/daytona/w32rc.rc (version info + strid + grerc) to w32rc.res."""
	res_out = GEN_DIR / "w32rc.res"
	rc_in = OV_CORE / "kmode/daytona/w32rc.rc"
	inputs = [
		rc_in,
		OV_CORE / "kmode/w32rc.rc",
		OV_CORE / "ntgdi/gre/grerc.rc",
		OV_CORE / "ntgdi/gre/grerc.h",
		GEN_DIR / "strid/strid.rc",
		GEN_DIR / "strid/MSG00001.bin",
	]
	if not is_stale([res_out], inputs):
		return res_out
	# Note: w32rc.rc includes "..\ntgdi\gre\grerc.rc" relative to windows/core/kmode/!
	# Symlink win32k/gen/strid/strid.rc search via /I.
	res = run(
		[
			str(LLVM_RC),
			"/C",
			"1252",
			f"/I{GEN_DIR / 'strid'}",
			f"/I{OV_CORE / 'kmode/daytona'}",
			f"/I{OV_CORE / 'kmode'}",
			f"/I{OV_CORE / 'ntgdi/gre'}",
			f"/I{SRC_DIR / 'public/sdk/inc'}",
			f"/I{SRC_DIR / 'public/sdk/inc/crt'}",
			f"/I{SRC_DIR / 'public/oak/inc'}",
			"/D_PPC_=1",
			"/DPPC=1",
			"/DWINNT=1",
			"/D_HYDRA_",
			"/U_WIN64",
			f"/FO{res_out}",
			str(rc_in),
		],
		check=False,
	)
	if res.returncode != 0:
		raise RuntimeError(f"llvm-rc failed for w32rc.rc:\n{res.stdout}\n{res.stderr}")
	print(f"[gen] w32rc.res compiled ({res_out.stat().st_size:,} B)")
	return res_out


def common_include_dirs() -> list[Path]:
	return [
		OVERLAY_DIR / "inc",
		GEN_DIR,
		GEN_DIR / "strid",
		GEN_DIR / "kbd",
		KERNEL_GEN_DIR / "inc",
		KERNEL_GEN_DIR / "bugcodes",
		KERNEL_GEN_DIR / "ntiologc",
		OV_CORE / "w32inc",
		OV_CORE / "ntuser/inc",
		OV_CORE / "ntgdi/inc",
		OV_CORE / "dxkernel/inc",
		OV_CORE / "ntcon/inc",
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/inc",
		SRC_DIR / "base/win32/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/internal/ds/inc",
		SRC_DIR / "public/internal/net/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/sdktools/inc",
		XP_ROOT / "public/internal/drivers/inc",
		XP_ROOT / "public/internal/multimedia/inc",
		XP_ROOT / "public/internal/termsrv/inc",
		SRC_DIR / "public/halkit/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc/wdm",
	]


def parse_sources_list(path: Path, base_dir: Path) -> list[Path]:
	"""Extract SOURCES entries from a checked-in NT sources / sources.inc file."""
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

	files: list[Path] = []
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
			continue
		if not active() or "=" not in s:
			continue
		key, val = [x.strip() for x in s.split("=", 1)]
		if key != "SOURCES":
			continue
		for tok in val.split():
			if tok.startswith("$("):
				# Skip $(SOURCES) self-reference; handle generated $(O)\... explicitly by component.
				continue
			tok = tok.replace("\\", "/")
			if tok.lower().endswith(".rc"):
				continue
			p = Path(os.path.normpath(base_dir / tok))
			if p not in files:
				files.append(p)
	return files


def build_component_specs() -> list[dict]:
	"""Define all win32k component static libraries and top-level objects."""
	# 1. userk.lib
	userk_srcs = parse_sources_list(OV_CORE / "ntuser/kernel/sources.inc", OV_CORE / "ntuser/kernel/daytona")
	userk_srcs.append(OV_CORE / "ntuser/kernel/misc.c")
	userk_srcs.append(GEN_DIR / "callcf.c")
	userk_srcs.append(GEN_DIR / "kbd/kbdus.c")

	# 2. gre.lib (+ portable amd64/tiler.cxx)
	gre_srcs = parse_sources_list(OV_CORE / "ntgdi/gre/sources.inc", OV_CORE / "ntgdi/gre/daytona")
	gre_srcs.append(OV_CORE / "ntgdi/gre/amd64/tiler.cxx")

	# 3. efloat.lib (portable IEEE float: fontmath.cxx + amd64/math.cxx + amd64/xformer.cxx)
	efloat_srcs = [
		OV_CORE / "ntgdi/math/fontmath.cxx",
		OV_CORE / "ntgdi/math/daytona/amd64/math.cxx",
		OV_CORE / "ntgdi/math/daytona/amd64/xformer.cxx",
	]

	# 4. Font drivers
	fscaler_srcs = parse_sources_list(OV_CORE / "ntgdi/fondrv/tt/scaler/sources", OV_CORE / "ntgdi/fondrv/tt/scaler")
	ttfd_srcs = parse_sources_list(OV_CORE / "ntgdi/fondrv/tt/ttfd/sources.inc", OV_CORE / "ntgdi/fondrv/tt/ttfd/daytona")
	bmfd_srcs = parse_sources_list(OV_CORE / "ntgdi/fondrv/bmfd/sources", OV_CORE / "ntgdi/fondrv/bmfd")
	vtfd_srcs = parse_sources_list(OV_CORE / "ntgdi/fondrv/vtfd/sources", OV_CORE / "ntgdi/fondrv/vtfd")

	# 5. halftone.lib (portable C, -DNO_ASM)
	halftone_srcs = parse_sources_list(OV_CORE / "ntgdi/halftone/ht/sources", OV_CORE / "ntgdi/halftone/ht")

	# 6. RTL libs
	userkrtl_srcs = parse_sources_list(OV_CORE / "ntuser/rtl/sources.inc", OV_CORE / "ntuser/rtl/kernel/daytona")
	w32krtl_srcs = parse_sources_list(OV_CORE / "rtl/sources.inc", OV_CORE / "rtl/kernel")

	return [
		{
			"name": "userk",
			"lib": LIB_DIR / "userk.lib",
			"srcs": userk_srcs,
			"inc": [OV_CORE / "ntuser/kernel", OV_CORE / "ntuser/kernel/daytona"],
			"defs": [
				*CORE_FEATURE_DEFINES,
				"-DUNICODE",
				"-D_USER32_",
				"-D_HYDRA_",
				"-DNTOS_KERNEL_RUNTIME=1",
				"-D_NTDRIVER_",
				"-D_NTSYSTEM_DRIVER_",
				"-DNO_INTERLOCKED_INTRINSICS",
			],
		},
		{
			"name": "gre",
			"lib": LIB_DIR / "gre.lib",
			"srcs": gre_srcs,
			"inc": [OV_CORE / "ntgdi/gre", OV_CORE / "ntgdi/math/daytona/amd64"],
			"defs": [
				*CORE_FEATURE_DEFINES,
				"-DNTOS_KERNEL_RUNTIME=1",
				"-D_NTDRIVER_",
				"-D_HYDRA_",
				"-DNO_INTERLOCKED_INTRINSICS=1",
				"-DLANGPACK",
				"-D_NTSYSTEM_DRIVER_",
				"-DUSE_MIRRORING",
				"-DDS_ENABLE_OLD_STUFF=0",
				"-DOPENGL_MM",
				"-DDDI_WATCHDOG",
				"-DWATCHDOG_EXPORTS",
			],
		},
		{
			"name": "efloat",
			"lib": LIB_DIR / "efloat.lib",
			"srcs": efloat_srcs,
			"inc": [OV_CORE / "ntgdi/gre", OV_CORE / "ntgdi/math", OV_CORE / "ntgdi/math/daytona/amd64"],
			"defs": [
				*CORE_FEATURE_DEFINES,
				"-DNTOS_KERNEL_RUNTIME=1",
				"-D_NTDRIVER_",
				"-D_HYDRA_",
				"-DNO_INTERLOCKED_INTRINSICS=1",
				"-DLANGPACK",
				"-D_NTSYSTEM_DRIVER_",
				"-DWATCHDOG_EXPORTS",
			],
		},
		{
			"name": "fscaler",
			"lib": LIB_DIR / "fscaler.lib",
			"srcs": fscaler_srcs,
			"inc": [OV_CORE / "ntgdi/fondrv/tt/scaler"],
			"defs": [*CORE_FEATURE_DEFINES, "-D_NTDRIVER_", "-D_NTSYSTEM_DRIVER_"],
		},
		{
			"name": "ttfd",
			"lib": LIB_DIR / "ttfd.lib",
			"srcs": ttfd_srcs,
			"inc": [OV_CORE / "ntgdi/fondrv/tt/ttfd", OV_CORE / "ntgdi/fondrv/tt/scaler"],
			"defs": [*CORE_FEATURE_DEFINES, "-D_NTDRIVER_", "-D_NTSYSTEM_DRIVER_"],
		},
		{
			"name": "bmfd",
			"lib": LIB_DIR / "bmfd.lib",
			"srcs": bmfd_srcs,
			"inc": [OV_CORE / "ntgdi/fondrv/bmfd", OV_CORE / "ntgdi/gre"],
			"defs": [*CORE_FEATURE_DEFINES, "-DLANGPACK", "-D_NTDRIVER_", "-D_NTSYSTEM_DRIVER_"],
		},
		{
			"name": "vtfd",
			"lib": LIB_DIR / "vtfd.lib",
			"srcs": vtfd_srcs,
			"inc": [OV_CORE / "ntgdi/fondrv/vtfd"],
			"defs": [*CORE_FEATURE_DEFINES, "-DLANGPACK", "-D_NTDRIVER_", "-D_NTSYSTEM_DRIVER_"],
		},
		{
			"name": "halftone",
			"lib": LIB_DIR / "halftone.lib",
			"srcs": halftone_srcs,
			"inc": [OV_CORE / "ntgdi/halftone/ht", OV_CORE / "ntgdi/halftone/inc"],
			"defs": [*CORE_FEATURE_DEFINES, "-DNO_ASM", "-D_NTDRIVER_", "-D_NTSYSTEM_DRIVER_"],
		},
		{
			"name": "userkrtl",
			"lib": LIB_DIR / "userkrtl.lib",
			"srcs": userkrtl_srcs,
			"inc": [OV_CORE / "ntuser/rtl", OV_CORE / "ntuser/rtl/kernel", OV_CORE / "ntuser/kernel", OV_CORE / "ntuser/kernel/daytona"],
			"defs": [
				*CORE_FEATURE_DEFINES,
				"-DUNICODE",
				"-D_UNICODE",
				"-D_USER32_",
				"-D_USERK_",
				"-D_HYDRA_",
				"-DNTOS_KERNEL_RUNTIME=1",
				"-D_NTDRIVER_",
				"-D_NTSYSTEM_DRIVER_",
			],
		},
		{
			"name": "w32krtl",
			"lib": LIB_DIR / "w32krtl.lib",
			"srcs": w32krtl_srcs,
			"inc": [OV_CORE / "rtl", OV_CORE / "rtl/kernel"],
			"defs": [
				*CORE_FEATURE_DEFINES,
				"-DUNICODE",
				"-D_UNICODE",
				"-D_USERK_",
				"-D_HYDRA_",
				"-D_NTDRIVER_",
				"-D_NTSYSTEM_DRIVER_",
			],
		},
	]


def ninja_escape(path: Path | str) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def write_ninja() -> tuple[Path, list[dict], list[Path]]:
	"""Emit win32k/build.ninja for parallel compilation of all libraries and top-level objects."""
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

	specs = build_component_specs()
	base_inc_flags = [f"-I{d}" for d in common_include_dirs()]

	lines: list[str] = [
		"ninja_required_version = 1.7\n\n",
		f"clang = {CLANG}\n",
		f"llvm_lib = {LLVM_LIB}\n\n",
		"rule cc\n",
		"  command = $clang $flags -MD -MF $out.d -c $in -o $out\n",
		"  depfile = $out.d\n",
		"  deps = gcc\n",
		"  description = CC $desc\n\n",
		"rule cxx\n",
		"  command = $clang $flags -MD -MF $out.d -c $in -o $out\n",
		"  depfile = $out.d\n",
		"  deps = gcc\n",
		"  description = CXX $desc\n\n",
		"rule as\n",
		"  command = $clang $flags -c $in -o $out\n",
		"  description = AS $desc\n\n",
		"rule ar\n",
		"  command = $llvm_lib /machine:ppc /out:$out @$out.rsp\n",
		"  rspfile = $out.rsp\n",
		"  rspfile_content = $in\n",
		"  description = LIB $desc\n\n",
	]

	all_targets: list[Path] = []
	total_objs = 0

	for spec in specs:
		name = spec["name"]
		inc_flags = [f"-I{d}" for d in spec["inc"]] + base_inc_flags
		defs = spec["defs"]
		comp_objs: list[Path] = []
		seen_stems: set[str] = set()
		for src in spec["srcs"]:
			if not src.exists():
				raise FileNotFoundError(f"[{name}] missing source file: {src}")
			stem = src.stem
			if stem in seen_stems:
				stem = f"{src.parent.name}_{stem}"
			seen_stems.add(stem)
			obj = OBJ_DIR / name / f"{stem}.obj"
			obj.parent.mkdir(parents=True, exist_ok=True)
			comp_objs.append(obj)
			total_objs += 1

			is_cxx = src.suffix.lower() in (".cxx", ".cpp")
			rule = "cxx" if is_cxx else "cc"
			base_flags = COMMON_CXX_FLAGS if is_cxx else COMMON_C_FLAGS
			flags = shlex.join([*base_flags, *defs, *inc_flags])
			lines.append(f"build {ninja_escape(obj)}: {rule} {ninja_escape(src)}\n")
			lines.append(f"  flags = {flags}\n")
			lines.append(f"  desc = {name}/{src.name}\n")

		lib_path: Path = spec["lib"]
		obj_list = " ".join(ninja_escape(o) for o in comp_objs)
		lines.append(f"build {ninja_escape(lib_path)}: ar {obj_list}\n")
		lines.append(f"  desc = {lib_path.name}\n\n")
		all_targets.append(lib_path)

	# Top-level kmode objects: w32init.c, guids.c, systable.s, win32k_ppc.c
	kmode_inc = [f"-I{OV_CORE / 'kmode'}", f"-I{OV_CORE / 'ntuser/kernel/daytona'}", f"-I{OV_CORE / 'ntuser/kernel'}", *base_inc_flags]
	kmode_defs = [*CORE_FEATURE_DEFINES, "-D_HYDRA_", "-D_NTDRIVER_", "-D_NTSYSTEM_DRIVER_", "-DNTOS_KERNEL_RUNTIME=1"]
	kmode_objs: list[Path] = []
	for src, obj_name, kind in (
		(OV_CORE / "kmode/w32init.c", "w32init.obj", "cc"),
		(OV_CORE / "kmode/guids.c", "guids.obj", "cc"),
		(PPC_DIR / "win32k_ppc.c", "win32k_ppc.obj", "cc"),
		(OUT_W32_GEN / "systable.s", "systable.obj", "as"),
	):
		obj = OBJ_DIR / "kmode" / obj_name
		obj.parent.mkdir(parents=True, exist_ok=True)
		kmode_objs.append(obj)
		all_targets.append(obj)
		total_objs += 1
		if kind == "cc":
			flags = shlex.join([*COMMON_C_FLAGS, *kmode_defs, *kmode_inc])
		else:
			flags = shlex.join([*COMMON_ASM_FLAGS, *kmode_inc])
		lines.append(f"build {ninja_escape(obj)}: {kind} {ninja_escape(src)}\n")
		lines.append(f"  flags = {flags}\n")
		lines.append(f"  desc = kmode/{src.name}\n")

	lines.append("\ndefault " + " ".join(ninja_escape(t) for t in all_targets) + "\n")
	ninja_path = WIN32K_DIR / "build.ninja"
	write_if_changed(ninja_path, "".join(lines))
	print(f"[ninja] wrote {ninja_path} ({total_objs} translation units, {len(specs)} libs)")
	return ninja_path, specs, kmode_objs


def link_win32k(specs: list[dict], kmode_objs: list[Path], def_path: Path, res_path: Path) -> int:
	"""Link out/win32k.sys, out/lib/win32k.lib, and out/win32k.map."""
	for req in ("ntoskrnl.lib", "hal.lib", "libcntpr.lib"):
		if not (KERNEL_LIB_DIR / req).exists():
			print(f"[link] missing required kernel library: {KERNEL_LIB_DIR / req}", file=sys.stderr)
			return 1

	comp_libs = [str(s["lib"]) for s in specs]
	# Note: NO /align:0x20! Default 4096-byte section alignment is mandatory for NT drivers.
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0xBF800000",
		"/entry:DriverEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/merge:PAGECONST=PAGE",
		"/merge:INITCONST=INIT",
		"/merge:INITDATA=INIT",
		"/section:.text,erp",
		"/section:.data,rwp",
		"/section:.pdata,rp",
		"/section:INIT,erwd",
		f"/def:{def_path}",
		f"/implib:{OUT_WIN32K_LIB}",
		f"/map:{OUT_WIN32K_MAP}",
		f"/out:{OUT_WIN32K_SYS}",
		str(res_path),
		*[str(o) for o in kmode_objs],
		*comp_libs,
		str(KERNEL_LIB_DIR / "ntoskrnl.lib"),
		str(KERNEL_LIB_DIR / "hal.lib"),
		str(KERNEL_LIB_DIR / "libcntpr.lib"),
	]
	print("[link] linking out/win32k.sys...")
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout)
	if res.stderr:
		print(res.stderr, file=sys.stderr)
	if res.returncode != 0:
		return res.returncode
	print(f"[link] OK {OUT_WIN32K_SYS} ({OUT_WIN32K_SYS.stat().st_size:,} bytes)")
	return 0


def parse_pe_exports_detail(pe_path: Path) -> dict[str, str | None]:
	res = run([str(LLVM_READOBJ), "--coff-exports", str(pe_path)], check=True)
	exports: dict[str, str | None] = {}
	cur_name: str | None = None
	cur_fwd: str | None = None
	for line in res.stdout.splitlines():
		m = re.match(r"^\s*Name:\s+(\S+)", line)
		if m:
			if cur_name is not None:
				exports[cur_name] = cur_fwd
			cur_name = m.group(1)
			cur_fwd = None
			continue
		m_fwd = re.match(r"^\s*ForwardedTo:\s+(\S+)", line)
		if m_fwd:
			cur_fwd = m_fwd.group(1)
	if cur_name is not None:
		exports[cur_name] = cur_fwd
	return exports


def verify_outputs(entries: list[tuple[str, int, int]]) -> int:
	"""Verify machine, section alignment, exports/forwarders, imports, W32pServiceTable TOC/limit/bias, and w32umode.lib."""
	ok = True

	# 1. File headers
	hdr = run([str(LLVM_READOBJ), "--file-headers", str(OUT_WIN32K_SYS)], check=True).stdout
	if "IMAGE_FILE_MACHINE_POWERPC (0x1F0)" not in hdr:
		print("[verify] FAIL: win32k.sys is not Machine 0x01F0", file=sys.stderr)
		ok = False
	if "SectionAlignment: 4096" not in hdr:
		print("[verify] FAIL: win32k.sys SectionAlignment is not 4096", file=sys.stderr)
		ok = False

	# 2. Exports and forwarders
	w32_exports = parse_pe_exports_detail(OUT_WIN32K_SYS)
	ntos_exports = set(parse_pe_exports_detail(OUT_DIR / "ntkrnlmp.exe"))
	hal_exports = set(parse_pe_exports_detail(OUT_DIR / "hal.dll"))
	required_exports = [
		"EngBitBlt",
		"EngCreateBitmap",
		"EngAssociateSurface",
		"BRUSHOBJ_pvAllocRbrush",
		"CLIPOBJ_bEnum",
		"FONTOBJ_vGetInfo",
		"PATHOBJ_bEnum",
		"STROBJ_bEnum",
		"XLATEOBJ_iXlate",
		"PALOBJ_cGetColors",
		"XFORMOBJ_iGetXform",
		"WNDOBJ_bEnum",
		"HT_Get8BPPFormatPalette",
	]
	missing_exp = [e for e in required_exports if e not in w32_exports]
	if missing_exp:
		print(f"[verify] FAIL: missing required exports: {missing_exp}", file=sys.stderr)
		ok = False

	bad_fwds: list[tuple[str, str]] = []
	for name, fwd in w32_exports.items():
		if not fwd:
			continue
		dll, sym = fwd.split(".", 1)
		target_exp = ntos_exports if dll.upper() == "NTOSKRNL" else hal_exports
		if sym not in target_exp:
			bad_fwds.append((name, fwd))
	if bad_fwds:
		print(f"[verify] FAIL: broken export forwarders: {bad_fwds}", file=sys.stderr)
		ok = False

	# 3. Imports (ONLY ntoskrnl.exe and HAL.dll, and every symbol must exist in out/ntkrnlmp.exe or out/hal.dll!)
	imp_out = run([str(LLVM_READOBJ), "--coff-imports", str(OUT_WIN32K_SYS)], check=True).stdout
	imports_by_dll: dict[str, list[str]] = {}
	cur_dll: str | None = None
	for line in imp_out.splitlines():
		m_dll = re.match(r"^\s*Name:\s+(\S+\.(?:exe|dll|sys))", line, re.I)
		if m_dll:
			cur_dll = m_dll.group(1)
			imports_by_dll.setdefault(cur_dll, [])
			continue
		m_sym = re.match(r"^\s*Symbol:\s+(\S+)", line)
		if m_sym and cur_dll is not None:
			imports_by_dll[cur_dll].append(m_sym.group(1))

	allowed_dlls = {"ntoskrnl.exe", "hal.dll"}
	bad_dlls = [d for d in imports_by_dll if d.lower() not in allowed_dlls]
	if bad_dlls:
		print(f"[verify] FAIL: unexpected imported DLLs: {bad_dlls}", file=sys.stderr)
		ok = False

	for dll, syms in imports_by_dll.items():
		target_exp = ntos_exports if dll.lower() == "ntoskrnl.exe" else hal_exports
		missing_imp = [s for s in syms if s not in target_exp]
		if missing_imp:
			print(f"[verify] FAIL: {dll} missing {len(missing_imp)} imported symbols: {missing_imp[:20]}", file=sys.stderr)
			ok = False

	# 4. Binary check of W32pServiceTable - 4 == .toc, W32pServiceLimit, and bias-vs-argtable inside win32k.sys
	pe = OUT_WIN32K_SYS.read_bytes()
	pe_off = struct.unpack_from("<I", pe, 0x3C)[0]
	nsect = struct.unpack_from("<H", pe, pe_off + 6)[0]
	opt_sz = struct.unpack_from("<H", pe, pe_off + 20)[0]
	img_base = struct.unpack_from("<I", pe, pe_off + 24 + 28)[0]
	sect_off = pe_off + 24 + opt_sz
	sects: list[tuple[str, int, int, int, int]] = []
	for i in range(nsect):
		o = sect_off + i * 40
		sname = pe[o : o + 8].rstrip(b"\x00").decode(errors="replace")
		vsz, va, rsz, ra = struct.unpack_from("<4I", pe, o + 8)
		sects.append((sname, va, vsz, ra, rsz))

	def va_to_off(va: int) -> int:
		rva = va - img_base
		for _, sva, svsz, sra, srsz in sects:
			if sva <= rva < sva + max(svsz, srsz):
				return sra + (rva - sva)
		raise RuntimeError(f"VA {va:#x} not found in PE sections")

	map_syms: dict[str, int] = {}
	for line in OUT_WIN32K_MAP.read_text(errors="replace").splitlines():
		parts = line.split()
		if len(parts) >= 3 and ":" in parts[0]:
			try:
				map_syms[parts[1]] = int(parts[2], 16)
			except ValueError:
				pass

	va_tbl = map_syms.get("W32pServiceTable")
	va_lim = map_syms.get("W32pServiceLimit")
	va_arg = map_syms.get("W32pArgumentTable")
	va_toc = map_syms.get(".toc")
	if not (va_tbl and va_lim and va_arg and va_toc):
		print("[verify] FAIL: missing W32pService* or .toc in win32k.map", file=sys.stderr)
		ok = False
	else:
		toc_slot = struct.unpack_from("<I", pe, va_to_off(va_tbl - 4))[0]
		lim_val = struct.unpack_from("<I", pe, va_to_off(va_lim))[0]
		arg_bytes = pe[va_to_off(va_arg) : va_to_off(va_arg) + lim_val]
		if toc_slot != va_toc:
			print(f"[verify] FAIL: *(W32pServiceTable-4)={toc_slot:#x} != .toc {va_toc:#x}", file=sys.stderr)
			ok = False
		if lim_val != len(entries):
			print(f"[verify] FAIL: W32pServiceLimit={lim_val} != {len(entries)}", file=sys.stderr)
			ok = False
		for i in range(lim_val):
			ent = struct.unpack_from("<I", pe, va_to_off(va_tbl + i * 4))[0]
			if ((ent & 1) == 1) != (arg_bytes[i] > 0):
				print(f"[verify] FAIL: bias/argtable mismatch at index {i}", file=sys.stderr)
				ok = False
				break

	# 5. Verify w32umode.lib has all Nt<Name> stubs matching services.tab count
	nm_out = run([str(LLVM_NM), "--defined-only", str(OUT_W32UMODE_LIB)], check=True).stdout
	umode_syms = {line.split()[-1] for line in nm_out.splitlines() if line.strip() and not line.endswith(":")}
	missing_stubs = [f"Nt{n}" for n, _, _ in entries if f"Nt{n}" not in umode_syms or f"..Nt{n}" not in umode_syms]
	if missing_stubs:
		print(f"[verify] FAIL: w32umode.lib missing {len(missing_stubs)} stubs: {missing_stubs[:10]}", file=sys.stderr)
		ok = False
	if "gDispatchTableValues" not in umode_syms or "_W32SysCallGlue" not in umode_syms or "..W32SysCallInstr" not in umode_syms:
		print("[verify] FAIL: w32umode.lib missing glue or gDispatchTableValues", file=sys.stderr)
		ok = False

	print(
		f"[verify] win32k.sys: {OUT_WIN32K_SYS.stat().st_size:,} B, {len(w32_exports)} exports, "
		f"imports={{ {', '.join(f'{k}: {len(v)}' for k, v in imports_by_dll.items())} }}, "
		f"syscalls={len(entries)}, w32umode.lib={OUT_W32UMODE_LIB.stat().st_size:,} B"
	)
	if va_tbl and va_toc:
		print(f"[verify] W32pServiceTable @ 0x{va_tbl:08x}, *(tbl-4) == .toc @ 0x{va_toc:08x}")
	return 0 if ok else 1


def main() -> int:
	parser = argparse.ArgumentParser(description="XP SP1 PowerPC win32k.sys + w32umode.lib build script")
	parser.add_argument("--clean", action="store_true", help="Clean overlay/obj/lib/gen and rebuild")
	parser.add_argument("--gen-only", action="store_true", help="Run generators and w32umode.lib only")
	parser.add_argument("--no-link", action="store_true", help="Compile all libraries without linking")
	parser.add_argument("-k", type=int, default=1, help="Ninja keep-going limit (0 = unlimited)")
	parser.add_argument("targets", nargs="*", help="Optional ninja targets")
	args = parser.parse_args()

	if args.clean:
		for d in (OBJ_DIR, LIB_DIR, GEN_DIR):
			if d.exists():
				shutil.rmtree(d)

	prepare_overlays(clean=args.clean)
	generate_w32inc_headers()
	generate_ntuser_lists()
	generate_strid()
	generate_kbdus()
	_, _, entries = generate_w32_syscalls()
	def_path = generate_win32k_def()
	res_path = generate_win32k_res()

	if args.gen_only:
		print(f"[gen] OK ({len(entries)} GUI syscalls)")
		return 0

	_, specs, kmode_objs = write_ninja()
	rc = subprocess.run(["ninja", "-C", str(WIN32K_DIR), "-k", str(args.k), *args.targets]).returncode
	if rc != 0:
		return rc
	if args.no_link:
		return 0

	rc = link_win32k(specs, kmode_objs, def_path, res_path)
	if rc != 0:
		return rc
	return verify_outputs(entries)


if __name__ == "__main__":
	sys.exit(main())
