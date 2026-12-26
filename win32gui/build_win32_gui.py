#!/usr/bin/env python3
"""Repeatable Clang/LLVM + Ninja build script for XP SP1 PowerPC user-mode Win32 GUI DLLs.

Builds:
  - out/gdi32.dll  + out/lib/gdi32.lib  + out/lib/gdi32p.lib
  - out/user32.dll + out/lib/user32.lib + out/lib/user32p.lib
  - out/winsrv.dll
  - out/kbdus.dll
"""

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

GUI_DIR = Path(__file__).resolve().parent
HARNESS_DIR = GUI_DIR.parent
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
OUT_LIB_DIR = OUT_DIR / "lib"

WIN32K_DIR = HARNESS_DIR / "win32k"
WIN32K_GEN_DIR = WIN32K_DIR / "gen"
WIN32K_EFLOAT_LIB = WIN32K_DIR / "lib/efloat.lib"
WIN32K_KBDTOOL = WIN32K_GEN_DIR / "kbdtool_host/kbdtool"

PPC_DIR = GUI_DIR / "ppc"
OVERLAY_DIR = GUI_DIR / "overlay"
OV_CORE = OVERLAY_DIR / "windows/core"
GEN_DIR = GUI_DIR / "gen"
OBJ_DIR = GUI_DIR / "obj"
LOCAL_LIB_DIR = GUI_DIR / "lib"

OUT_GDI32 = OUT_DIR / "gdi32.dll"
OUT_GDI32_LIB = OUT_LIB_DIR / "gdi32.lib"
OUT_GDI32P_LIB = OUT_LIB_DIR / "gdi32p.lib"
OUT_USER32 = OUT_DIR / "user32.dll"
OUT_USER32_LIB = OUT_LIB_DIR / "user32.lib"
OUT_USER32P_LIB = OUT_LIB_DIR / "user32p.lib"
OUT_WINSRV = OUT_DIR / "winsrv.dll"
OUT_KBDUS = OUT_DIR / "kbdus.dll"

# Must match win32k.sys feature defines so shared structs and dispatch tables agree.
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
	"-D_JANUS_",
]

# Never pass -DNT_UP=0; XP checks #ifdef NT_UP, so MP leaves NT_UP undefined.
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
	"-DWIN32_LEAN_AND_MEAN=1",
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

# Keep C++ EH disabled (-fno-exceptions) while preserving async SEH via -Xclang -fasync-exceptions.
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

CORE_SYMLINK_SUBTREES = [
	"windows/core/w32inc",
	"windows/core/rtl",
	"windows/core/ntgdi/inc",
	"windows/core/ntgdi/client",
	"windows/core/ntgdi/math",
	"windows/core/ntgdi/icm/inc",
	"windows/core/ntuser/inc",
	"windows/core/ntuser/client",
	"windows/core/ntuser/rtl",
	"windows/core/ntuser/server",
	"windows/core/ntcon/inc",
	"windows/core/ntcon/server",
	"windows/core/winsrv",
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
		dirnames[:] = [d for d in dirnames if d.lower() not in ("obj", "objfre", "objchk", "wow64", "wow6432", "keizon", "gdiplus")]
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


def listmung(list_text: str, tpl_text: str) -> str:
	"""Python port of XP sdktools/listmung/listmung.c."""
	raw_lines = [l.rstrip("\r\n") for l in list_text.splitlines()]
	lines = [l for l in raw_lines if l and not l.startswith(" ")]

	def is_translate_tag(s: str) -> bool:
		low = s.lower()
		return low.startswith("begintranslate") or low.startswith("endtranslate")

	def is_comment_or_tag(s: str) -> bool:
		return s.startswith(";") or is_translate_tag(s)

	def fmt_line(tpl_line: str, item: str, idx: int, upper_pad: bool = False) -> str:
		s = tpl_line.replace("%%FOR_ALL_UPPER%%", f"{item:<45}", 1) if upper_pad else tpl_line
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
					out.append(fmt_line(tline, item.upper(), idx, upper_pad=True))
					if not is_translate_tag(item):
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


def prepare_overlays(clean: bool = False) -> None:
	if clean and OVERLAY_DIR.exists():
		shutil.rmtree(OVERLAY_DIR)
	OVERLAY_DIR.mkdir(parents=True, exist_ok=True)
	for sub in CORE_SYMLINK_SUBTREES:
		symlink_tree(sub)

	ov_inc = OVERLAY_DIR / "inc"
	ov_inc.mkdir(parents=True, exist_ok=True)

	# 1. overlay/inc/ntdef.h: enable DECLSPEC_IMPORT on _M_PPC for DLL data imports.
	ntdef_src = SRC_DIR / "public/sdk/inc/ntdef.h"
	write_if_changed(
		ov_inc / "ntdef.h",
		replace_once(
			ntdef_src.read_text(errors="replace"),
			"#if (defined(_M_IX86) || defined(_M_IA64) || defined(_M_AMD64)) && !defined(MIDL_PASS)\n#define DECLSPEC_IMPORT __declspec(dllimport)",
			"#if (defined(_M_IX86) || defined(_M_IA64) || defined(_M_AMD64) || defined(_M_PPC)) && !defined(MIDL_PASS)\n#define DECLSPEC_IMPORT __declspec(dllimport)",
			"ntdef.h PPC DECLSPEC_IMPORT",
		),
	)

	# 2. overlay/inc/ntpsapi.h: do not define WX86 on _PPC_.
	ntpsapi_src = SRC_DIR / "public/sdk/inc/ntpsapi.h"
	write_if_changed(
		ov_inc / "ntpsapi.h",
		replace_once(
			ntpsapi_src.read_text(errors="replace"),
			"#if !defined(_X86_) && !defined(_IA64_) && !defined(_AMD64_)\n#define WX86\n#endif",
			"#if !defined(_X86_) && !defined(_IA64_) && !defined(_AMD64_) && !defined(_PPC_)\n#define WX86\n#endif",
			"ntpsapi.h PPC WX86 guard",
		),
	)

	# 3. overlay/inc/ntrtl.h: declare NlsMbCodePageTag/NlsMbOemCodePageTag as dllimport data.
	ntrtl_src = SRC_DIR / "public/sdk/inc/ntrtl.h"
	write_if_changed(
		ov_inc / "ntrtl.h",
		replace_once(
			ntrtl_src.read_text(errors="replace"),
			"#ifdef _NTSYSTEM_\n"
			"\n"
			"#define NLS_MB_CODE_PAGE_TAG NlsMbCodePageTag\n"
			"#define NLS_MB_OEM_CODE_PAGE_TAG NlsMbOemCodePageTag\n"
			"\n"
			"#else\n"
			"\n"
			"#define NLS_MB_CODE_PAGE_TAG (*NlsMbCodePageTag)\n"
			"#define NLS_MB_OEM_CODE_PAGE_TAG (*NlsMbOemCodePageTag)\n"
			"\n"
			"#endif // _NTSYSTEM_\n"
			"\n"
			"extern BOOLEAN NLS_MB_CODE_PAGE_TAG;     // TRUE -> Multibyte CP, FALSE -> Singlebyte\n"
			"extern BOOLEAN NLS_MB_OEM_CODE_PAGE_TAG; // TRUE -> Multibyte CP, FALSE -> Singlebyte",
			"#ifdef _NTSYSTEM_\n"
			"\n"
			"#define NLS_MB_CODE_PAGE_TAG NlsMbCodePageTag\n"
			"#define NLS_MB_OEM_CODE_PAGE_TAG NlsMbOemCodePageTag\n"
			"extern BOOLEAN NLS_MB_CODE_PAGE_TAG;     // TRUE -> Multibyte CP, FALSE -> Singlebyte\n"
			"extern BOOLEAN NLS_MB_OEM_CODE_PAGE_TAG; // TRUE -> Multibyte CP, FALSE -> Singlebyte\n"
			"\n"
			"#else\n"
			"\n"
			"extern __declspec(dllimport) BOOLEAN NlsMbCodePageTag;\n"
			"extern __declspec(dllimport) BOOLEAN NlsMbOemCodePageTag;\n"
			"#define NLS_MB_CODE_PAGE_TAG NlsMbCodePageTag\n"
			"#define NLS_MB_OEM_CODE_PAGE_TAG NlsMbOemCodePageTag\n"
			"\n"
			"#endif // _NTSYSTEM_",
			"ntrtl.h NlsMb* dllimport",
		),
	)

	# 4. overlay/inc/ntgdistr.h: enable portable IEEE EFLOAT_S / EFLOAT_* constants on _PPC_.
	ntgdistr_src = SRC_DIR / "public/internal/windows/inc/ntgdistr.h"
	write_if_changed(
		ov_inc / "ntgdistr.h",
		replace_once(
			ntgdistr_src.read_text(errors="replace"),
			"#if defined(_AMD64_) || defined(_IA64_) || defined(BUILD_WOW6432)",
			"#if defined(_AMD64_) || defined(_IA64_) || defined(BUILD_WOW6432) || defined(_PPC_)",
			"ntgdistr.h PPC EFLOAT",
		),
	)

	# 5. ntgdi/client/csxobj.{hxx,cxx}: portable IEEE EFLOAT on _PPC_ matching efloat.lib + win32k.sys.
	write_overlay(
		"windows/core/ntgdi/client/csxobj.hxx",
		lambda t: replace_once(
			t,
			"#if defined(_AMD64_)\n#include \"..\\math\\daytona\\amd64\\efloat.hxx\"\n",
			"#if defined(_AMD64_) || defined(_PPC_)\n#include \"..\\math\\daytona\\amd64\\efloat.hxx\"\n",
			"csxobj.hxx PPC efloat.hxx",
		),
	)
	write_overlay(
		"windows/core/ntgdi/client/csxobj.cxx",
		lambda t: replace_once(
			t,
			"#if defined(_AMD64_) || defined(_IA64_) || defined(BUILD_WOW6432)",
			"#if defined(_AMD64_) || defined(_IA64_) || defined(BUILD_WOW6432) || defined(_PPC_)",
			"csxobj.cxx PPC vSetTo1Over16",
		),
	)

	# 6. ntgdi/client/metarec.cxx: 32-bit PPC EXTLOGPEN already matches EXTLOGPEN32 (only shrink on _WIN64).
	write_overlay(
		"windows/core/ntgdi/client/metarec.cxx",
		lambda t: replace_once(
			t,
			"#if !defined(_X86_)\n                // Adjust the elp to be EXTLOGPEN32 for IA64",
			"#if defined(_WIN64)\n                // Adjust the elp to be EXTLOGPEN32 for IA64",
			"metarec.cxx 32-bit PPC EXTLOGPEN",
		),
	)

	# 7. windows/core/rtl/debug.c: dump PPC context registers (Iar/Gpr1/Lr) in debug 'i' command.
	write_overlay(
		"windows/core/rtl/debug.c",
		lambda t: replace_once(
			t,
			"#elif defined(_AMD64_)\n"
			"            /*\n"
			"             * rip = instruction pointer\n"
			"             * rsp = stack pointer\n"
			"             * rbp = stack frame pointer\n"
			"             */\n"
			"            KdPrint((\"rip = %lx\\n\", pexi->ContextRecord->Rip));\n"
			"            KdPrint((\"rsp = %lx\\n\", pexi->ContextRecord->Rsp));\n"
			"            KdPrint((\"rbp = %lx\\n\", pexi->ContextRecord->Rbp));\n",
			"#elif defined(_AMD64_)\n"
			"            KdPrint((\"rip = %lx\\n\", pexi->ContextRecord->Rip));\n"
			"            KdPrint((\"rsp = %lx\\n\", pexi->ContextRecord->Rsp));\n"
			"            KdPrint((\"rbp = %lx\\n\", pexi->ContextRecord->Rbp));\n"
			"#elif defined(_PPC_)\n"
			"            KdPrint((\"iar = %lx\\n\", pexi->ContextRecord->Iar));\n"
			"            KdPrint((\"sp  = %lx\\n\", pexi->ContextRecord->Gpr1));\n"
			"            KdPrint((\"lr  = %lx\\n\", pexi->ContextRecord->Lr));\n",
			"rtl/debug.c PPC context dump",
		),
	)

	# 8. ntcon/server/input.c: PPC ntdll critsect uses RecursionCount == 1 on first acquire (like x86/amd64).
	write_overlay(
		"windows/core/ntcon/server/input.c",
		lambda t: replace_once(
			t,
			"#if defined(_X86_) || defined(_AMD64_)\n    if (Console->ConsoleLock.RecursionCount == 1) {",
			"#if defined(_X86_) || defined(_AMD64_) || defined(_PPC_)\n    if (Console->ConsoleLock.RecursionCount == 1) {",
			"ntcon/server/input.c PPC RecursionCount",
		),
	)

	# 9. ntuser/inc/ntcb.h: fix MSVC lvalue cast in CALC_SIZE_STRING_OUT (same as win32k).
	write_overlay(
		"windows/core/ntuser/inc/ntcb.h",
		lambda t: replace_once(
			t,
			"CALC_SIZE_STRING_OUT((LONG)retval);",
			"{ LONG _cchOut = (LONG)retval; CALC_SIZE_STRING_OUT(_cchOut); retval = (LRESULT)_cchOut; }",
			"ntcb.h CALC_SIZE_STRING_OUT",
		),
	)

	# 10. ntgdi/client headers: remove lvalue cast in RESETUSERPOLLCOUNT, add missing C++ return types and friend decls.
	write_overlay(
		"windows/core/ntgdi/client/local.h",
		lambda t: replace_once(
			replace_once(
				replace_once(
					t,
					"#define RESETUSERPOLLCOUNT() ((DWORD)NtCurrentTebShared()->Win32ClientInfo[WIN32_CLIENT_INFO_SPIN_COUNT] = 0)",
					"#define RESETUSERPOLLCOUNT() (NtCurrentTebShared()->Win32ClientInfo[WIN32_CLIENT_INFO_SPIN_COUNT] = 0)",
					"local.h RESETUSERPOLLCOUNT",
				),
				"extern WINAPI NamedEscape(HDC,LPWSTR,int,int,LPCSTR,int,LPSTR);",
				"extern int WINAPI NamedEscape(HDC,LPWSTR,int,int,LPCSTR,int,LPSTR);",
				"local.h NamedEscape return type",
			),
			"extern gbLpk;",
			"extern BOOL gbLpk;",
			"local.h gbLpk type",
		),
	)
	write_overlay(
		"windows/core/ntgdi/client/cliumpd.h",
		lambda t: replace_once(
			t,
			"\nUnloadUserModePrinterDriver(\n",
			"\nBOOL\nUnloadUserModePrinterDriver(\n",
			"cliumpd.h UnloadUserModePrinterDriver",
		),
	)
	write_overlay(
		"windows/core/ntgdi/client/mfdc.hxx",
		lambda t: replace_once(
			replace_once(
				t,
				"class MDC\n{",
				"class MDC;\n"
				"MDC * pmdcAllocMDC(HDC hdcRef, LPCWSTR pwszFilename, LPCWSTR pwszDescription, HANDLE hEMFSpool);\n"
				"VOID vFreeMDC(MDC *pmdc);\n"
				"ULONG imheAllocMHE(HDC hdc, HANDLE lhObject);\n"
				"VOID vFreeMHE(HDC hdc, ULONG imhe);\n\n"
				"class MDC\n{",
				"mfdc.hxx MDC friend decls",
			),
			"class MF\n{",
			"class MF;\n"
			"MF * pmfAllocMF(ULONG fl, CONST UNALIGNED DWORD *pb, LPCWSTR pwszFilename, HANDLE hFile, UINT64 fileOffset, HANDLE hExtra);\n"
			"VOID vFreeMF(MF *pmf);\n"
			"VOID vFreeMFAlt(MF *pmf, BOOL bAllocBuffer);\n"
			"BOOL bInternalPlayEMF(HDC hdc, HENHMETAFILE hemf, ENHMFENUMPROC pfn, LPVOID pv, CONST RECTL *prcl);\n\n"
			"class MF\n{",
			"mfdc.hxx MF friend decls",
		),
	)

	# 11. ntgdi/client C overlays (lvalue casts and prototype match).
	for rel in (
		"windows/core/ntgdi/client/xform.c",
		"windows/core/ntgdi/client/mfplay16.c",
		"windows/core/ntgdi/client/region.c",
	):
		write_overlay(rel, lambda t: t.replace("PSHARED_GET_VALIDATE((PVOID)", "PSHARED_GET_VALIDATE("))

	write_overlay(
		"windows/core/ntgdi/client/bitmap.c",
		lambda t: replace_once(
			t,
			"pjBits = (PVOID)pulBits = pvBitsIcm;",
			"pulBits = (PULONG)pvBitsIcm;\n                    pjBits = (PBYTE)pulBits;",
			"bitmap.c pulBits cast",
		),
	)
	for rel in (
		"windows/core/ntgdi/client/object.c",
		"windows/core/ntgdi/client/pal.c",
	):
		write_overlay(
			rel,
			lambda t: replace_once(
				t,
				"pml16->pv = (PVOID)(((ULONG_PTR)pml16->pv)++);",
				"pml16->pv = (PVOID)((ULONG_PTR)pml16->pv + 1);",
				f"{rel} pml16->pv increment",
			),
		)
	write_overlay(
		"windows/core/ntgdi/client/icm.c",
		lambda t: replace_once(
			t,
			"BOOL\nIcmDeleteColorTransform(\n    PCACHED_COLORTRANSFORM pCXform,\n    BOOL                   bForceDelete\n    )\n{\n    BOOL bStatus = TRUE;",
			"BOOL\nIcmDeleteColorTransform(\n    HANDLE                 hcmXformToBeDeleted,\n    BOOL                   bForceDelete\n    )\n{\n    PCACHED_COLORTRANSFORM pCXform = (PCACHED_COLORTRANSFORM)hcmXformToBeDeleted;\n    BOOL bStatus = TRUE;",
			"icm.c IcmDeleteColorTransform prototype",
		),
	)

	# 12. ntuser/rtl + ntuser/client C overlays (lvalue/rvalue casts and prototype matches).
	write_overlay(
		"windows/core/ntuser/rtl/wow.c",
		lambda t: replace_once(
			t,
			"(KPBYTE)phk -= pci->ulClientDelta;",
			"phk = (PHOOK)((KPBYTE)phk - pci->ulClientDelta);",
			"ntuser/rtl/wow.c phk rebase",
		),
	)
	write_overlay(
		"windows/core/ntuser/client/clenum.c",
		lambda t: t.replace("&(PVOID)phwndCache", "(PVOID *)&phwndCache"),
	)
	write_overlay(
		"windows/core/ntuser/client/client.c",
		lambda t: replace_once(
			replace_once(
				t,
				"WCSToMB(pvInfoW, -1, &(PCHAR)pvInfo, nLength, FALSE);",
				"WCSToMB(pvInfoW, -1, (PCHAR *)&pvInfo, nLength, FALSE);",
				"client.c pvInfo addr",
			),
			"ATOM\nWINAPI\nRegisterClassWOWA(\n    WNDCLASSA *lpWndClass,\n    LPDWORD pdwWOWstuff)\n{\n    WNDCLASSEXA wc;",
			"ATOM\nWINAPI\nRegisterClassWOWA(\n    PVOID lpWndClassArg,\n    LPDWORD pdwWOWstuff)\n{\n    WNDCLASSA *lpWndClass = (WNDCLASSA *)lpWndClassArg;\n    WNDCLASSEXA wc;",
			"client.c RegisterClassWOWA prototype",
		),
	)
	write_overlay(
		"windows/core/ntuser/client/clmenu.c",
		lambda t: replace_once(
			replace_once(
				t,
				"menuTemplateVersion = *((WORD *)lpMenuTemplate)++;",
				"menuTemplateVersion = *(WORD *)lpMenuTemplate; lpMenuTemplate += sizeof(WORD);",
				"clmenu.c menuTemplateVersion",
			),
			"menuTemplateHeaderSize = *((WORD *)lpMenuTemplate)++;",
			"menuTemplateHeaderSize = *(WORD *)lpMenuTemplate; lpMenuTemplate += sizeof(WORD);",
			"clmenu.c menuTemplateHeaderSize",
		),
	)
	write_overlay(
		"windows/core/ntuser/client/clres.c",
		lambda t: replace_once(
			replace_once(
				replace_once(
					replace_once(
						replace_once(
							t,
							"(ULONG_PTR)hMod <<= 4;\n            (ULONG_PTR)hMod += digit;",
							"hMod = (HANDLE)(((ULONG_PTR)hMod << 4) + digit);",
							"clres.c hMod shift",
						),
						"while (*((PWCHAR)pb)++ != 0);",
						"{ PWCHAR _pw = (PWCHAR)pb; while (*_pw++ != 0); pb = (LPBYTE)_pw; }",
						"clres.c SkipIDorString",
					),
					"HCURSOR WINAPI CreateCursor(\n    HINSTANCE hModule,\n    int       iXhotspot,\n    int       iYhotspot,\n    int       iWidth,\n    int       iHeight,\n    LPBYTE    lpANDplane,\n    LPBYTE    lpXORplane)\n{\n    CURSORDATA cur;",
					"HCURSOR WINAPI CreateCursor(\n    HINSTANCE hModule,\n    int       iXhotspot,\n    int       iYhotspot,\n    int       iWidth,\n    int       iHeight,\n    CONST VOID *lpANDplaneArg,\n    CONST VOID *lpXORplaneArg)\n{\n    LPBYTE lpANDplane = (LPBYTE)lpANDplaneArg;\n    LPBYTE lpXORplane = (LPBYTE)lpXORplaneArg;\n    CURSORDATA cur;",
					"clres.c CreateCursor prototype",
				),
				"cColors = HowManyColors(lpbih, FALSE, &(LPBYTE)lpColorTable);",
				"cColors = HowManyColors(lpbih, FALSE, (LPBYTE *)&lpColorTable);",
				"clres.c HowManyColors addr",
			),
			"cur.xHotspot = (short)(int)*(((LPWORD)lpbih)++);\n        cur.yHotspot = (short)(int)*(((LPWORD)lpbih)++);",
			"cur.xHotspot = (short)(int)*(LPWORD)lpbih;\n"
			"        lpbih = (LPBITMAPINFOHEADER)((LPWORD)lpbih + 1);\n"
			"        cur.yHotspot = (short)(int)*(LPWORD)lpbih;\n"
			"        lpbih = (LPBITMAPINFOHEADER)((LPWORD)lpbih + 1);",
			"clres.c hotspot increment",
		),
	)
	write_overlay(
		"windows/core/ntuser/client/dlgbegin.c",
		lambda t: replace_once(
			replace_once(
				t,
				"fheight = fontheight = (SHORT)(*((WORD *) *lplpstr)++);",
				"fheight = fontheight = (SHORT)(*(WORD *)(*lplpstr)); *lplpstr = (LPWORD)((LPBYTE)(*lplpstr) + sizeof(WORD));",
				"dlgbegin.c fheight",
			),
			"LogFont.lfWeight  = *((WORD FAR *) *lplpstr)++;\n"
			"        LogFont.lfItalic  = *((BYTE FAR *) *lplpstr)++;\n"
			"        LogFont.lfCharSet = *((BYTE FAR *) *lplpstr)++;",
			"LogFont.lfWeight  = *(WORD *)(*lplpstr); *lplpstr = (LPWORD)((LPBYTE)(*lplpstr) + sizeof(WORD));\n"
			"        LogFont.lfItalic  = *(BYTE *)(*lplpstr); *lplpstr = (LPWORD)((LPBYTE)(*lplpstr) + sizeof(BYTE));\n"
			"        LogFont.lfCharSet = *(BYTE *)(*lplpstr); *lplpstr = (LPWORD)((LPBYTE)(*lplpstr) + sizeof(BYTE));",
			"dlgbegin.c DIALOGEX font fields",
		),
	)
	write_overlay(
		"windows/core/ntuser/client/lboxctl3.c",
		lambda t: replace_once(t, "*((LPWSTR)lpchFile)++ = ch;", "*lpchFile++ = ch;", "lboxctl3.c lpchFile"),
	)
	write_overlay(
		"windows/core/ntuser/client/lboxctl1.c",
		lambda t: t.replace("&((LPSTR)lpbuffer)", "(LPSTR *)&lpbuffer"),
	)
	write_overlay(
		"windows/core/ntuser/client/menuddc.c",
		lambda t: replace_once(t, "&((FARPROC)pfnOLEOleInitialize)", "(FARPROC *)&pfnOLEOleInitialize", "menuddc.c gpi"),
	)
	write_overlay(
		"windows/core/ntuser/client/mngrayc.c",
		lambda t: replace_once(t, "&(LPWSTR)lpwstr", "(LPWSTR *)&lpwstr", "mngrayc.c lpwstr"),
	)
	write_overlay(
		"windows/core/ntuser/client/stdptcl.c",
		lambda t: replace_once(
			t,
			"(ULONG_PTR)hDataReturn &= ~DDE_FACKRESERVED;",
			"hDataReturn = (HDDEDATA)((ULONG_PTR)hDataReturn & ~DDE_FACKRESERVED);",
			"stdptcl.c hDataReturn",
		),
	)

	# 13. ntcon/server C overlays (lvalue/rvalue casts).
	write_overlay(
		"windows/core/ntcon/server/link.c",
		lambda t: replace_once(
			t,
			"(LPBYTE)lpExtraData += dwSize",
			"lpExtraData = (LPNT_CONSOLE_PROPS)((LPBYTE)lpExtraData + dwSize)",
			"link.c lpExtraData",
		),
	)
	write_overlay(
		"windows/core/ntcon/server/private.c",
		lambda t: replace_once(
			t,
			"(PFONT_CACHE_INFORMATION)ScreenInfo->Console->FontCacheInformation = FontCache;",
			"ScreenInfo->Console->FontCacheInformation = FontCache;",
			"private.c FontCacheInformation",
		),
	)
	write_overlay(
		"windows/core/ntcon/server/_stream.h",
		lambda t: replace_once(
			replace_once(
				t,
				"&(char)RealUnicodeChar,",
				"(PCHAR)&RealUnicodeChar,",
				"_stream.h RealUnicodeChar",
			),
			"(PCHAR)a->BufPtr += (NumBytes1 / sizeof(WCHAR));",
			"a->BufPtr = (PCHAR)a->BufPtr + (NumBytes1 / sizeof(WCHAR));",
			"_stream.h BufPtr",
		),
	)
	write_overlay(
		"windows/core/ntcon/server/srvinit.c",
		lambda t: replace_once(
			replace_once(
				t,
				"(PBYTE)ConsoleTitle += cbSystemRoot;",
				"ConsoleTitle = (LPWSTR)((PBYTE)ConsoleTitle + cbSystemRoot);",
				"srvinit.c ConsoleTitle",
			),
			"(PBYTE)TranslatedConsoleTitle += cbSystemRoot;",
			"TranslatedConsoleTitle = (LPWSTR)((PBYTE)TranslatedConsoleTitle + cbSystemRoot);",
			"srvinit.c TranslatedConsoleTitle",
		),
	)
	write_overlay(
		"windows/core/ntcon/server/eudc.c",
		lambda t: replace_once(
			t,
			"&(PFONT_CACHE_INFORMATION)EudcInfo->EudcFontCacheInformation",
			"(PFONT_CACHE_INFORMATION *)&EudcInfo->EudcFontCacheInformation",
			"eudc.c EudcFontCacheInformation",
		),
	)

	# 14. Resource overlays for Linux llvm-rc (forward-slash paths, numeric RT_FONT=8, explicit MENUEX separators).
	write_overlay(
		"windows/core/winsrv/winsrv.rc",
		lambda t: t
			.replace('1001    FONT    ".\\\\vgasys.fnt"', '1001    8       "vgasys.fnt"')
			.replace('1002    FONT    ".\\\\vgaoem.fnt"', '1002    8       "vgaoem.fnt"'),
	)
	write_overlay(
		"windows/core/ntuser/client/res.rc",
		lambda t: t
			.replace("MENUITEM MFT_SEPARATOR", 'MENUITEM "", 0, MFT_SEPARATOR')
			.replace(",,", ", 0,")
			.replace('"rcscale\\\\', '"rcscale/')
			.replace('"rc96dpi\\\\', '"rc96dpi/')
			.replace('"rc120dpi\\\\', '"rc120dpi/')
			.replace('"cursicon\\\\', '"cursicon/'),
	)


def generate_mc_strid(mc_src: Path, out_dir: Path, uppercase_bin_alias: bool = False) -> None:
	"""Generate strid.h, strid.rc, and Unicode MSG00001.bin from an XP .mc file via windmc -U."""
	strid_h = out_dir / "strid.h"
	strid_rc = out_dir / "strid.rc"
	msg_bin = out_dir / "MSG00001.bin"
	if not is_stale([strid_h, strid_rc, msg_bin], [mc_src]):
		return
	out_dir.mkdir(parents=True, exist_ok=True)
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

	res = run(
		["x86_64-w64-mingw32-windmc", "-a", "-U", "-h", str(out_dir), "-r", str(out_dir), str(patched_mc)],
		check=False,
	)
	if res.returncode != 0:
		raise RuntimeError(f"windmc failed on {mc_src}:\n{res.stdout}\n{res.stderr}")
	msg_lc = out_dir / "msg00001.bin"
	if msg_bin.exists() and not msg_lc.exists():
		msg_lc.symlink_to("MSG00001.bin")
	if uppercase_bin_alias:
		msg_uc = out_dir / "MSG00001.BIN"
		if msg_bin.exists() and not msg_uc.exists():
			msg_uc.symlink_to("MSG00001.bin")


def preprocess_def(src_path: Path, dst_path: Path, extra_defs: list[str]) -> Path:
	if not is_stale([dst_path], [src_path, Path(__file__)]):
		return dst_path
	cmd = [
		str(CLANG),
		"-E",
		"-P",
		"-x",
		"c",
		"-DPPC=1",
		"-D_PPC_=1",
		"-U_X86_",
		"-U_AMD64_",
		"-UIA64",
		"-U_IA64_",
		"-U_WIN64",
		"-UBUILD_WOW6432",
		"-UDBG",
		"-UREDIRECTION",
		"-ULATER",
		*extra_defs,
		str(src_path),
	]
	res = run(cmd, check=False)
	if res.returncode != 0:
		raise RuntimeError(f"Preprocessing {src_path} failed:\n{res.stderr}")
	out_lines: list[str] = []
	for raw in res.stdout.splitlines():
		line = raw.split(";", 1)[0].strip()
		if line:
			out_lines.append(line)
	write_if_changed(dst_path, "\n".join(out_lines) + "\n")
	return dst_path


def generate_sources_and_defs() -> dict[str, Path]:
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	generated: dict[str, Path] = {}

	# 1. dispcb.c from ntuser/client/dispcb.tpl + win32k/gen/cb.lst
	cb_lst = WIN32K_GEN_DIR / "cb.lst"
	dispcb_tpl = OV_CORE / "ntuser/client/dispcb.tpl"
	dispcb_c = GEN_DIR / "dispcb.c"
	if is_stale([dispcb_c], [cb_lst, dispcb_tpl]):
		write_if_changed(dispcb_c, listmung(cb_lst.read_text(errors="replace"), dispcb_tpl.read_text(errors="replace")))
	generated["dispcb.c"] = dispcb_c

	# 2. strid.h / strid.rc / MSG00001.bin for user32 and usersrv
	generate_mc_strid(OV_CORE / "ntuser/client/strid.mc", GEN_DIR / "user32_strid")
	generate_mc_strid(OV_CORE / "ntuser/server/strid.mc", GEN_DIR / "usersrv_strid", uppercase_bin_alias=True)

	# 3. kbdus.c / kbdus.h / kbdus.rc / kbdus.def from kbdus.txt via host kbdtool (user-mode DLL mode)
	kbd_txt = XP_ROOT / "windows/core/ntuser/kbd/txt/kbdus.txt"
	kbd_dir = GEN_DIR / "kbdus"
	kbd_c = kbd_dir / "kbdus.c"
	kbd_h = kbd_dir / "kbdus.h"
	kbd_rc = kbd_dir / "kbdus.rc"
	kbd_def = kbd_dir / "kbdus.def"
	if is_stale([kbd_c, kbd_h, kbd_rc, kbd_def], [kbd_txt, WIN32K_KBDTOOL]):
		kbd_dir.mkdir(parents=True, exist_ok=True)
		res = run([str(WIN32K_KBDTOOL), str(kbd_txt)], cwd=kbd_dir, check=False)
		if res.returncode != 0:
			raise RuntimeError(f"kbdtool kbdus.txt failed:\n{res.stdout}\n{res.stderr}")
		for name in ("kbdus.c", "kbdus.h", "kbdus.rc", "kbdus.def"):
			p = kbd_dir / name
			if not p.exists():
				for cand in kbd_dir.iterdir():
					if cand.name.lower() == name:
						cand.rename(p)
						break
	# kbdtool writes #include "kbdUS.h" inside kbdus.c.
	kbd_us_alias = kbd_dir / "kbdUS.h"
	if not kbd_us_alias.exists() and not kbd_us_alias.is_symlink():
		kbd_us_alias.symlink_to("kbdus.h")
	generated["kbdus.c"] = kbd_c
	generated["kbdus.rc"] = kbd_rc
	generated["kbdus.def"] = kbd_def

	# 4. Preprocessed .def files (public + private for gdi32 and user32, plus winsrv)
	generated["gdi32.def"] = preprocess_def(
		OV_CORE / "ntgdi/client/gdi32.def",
		GEN_DIR / "gdi32.def",
		["-D_DAYTONA_"],
	)
	generated["gdi32p.def"] = preprocess_def(
		OV_CORE / "ntgdi/client/gdi32.def",
		GEN_DIR / "gdi32p.def",
		["-DPRIVATE=", "-D_DAYTONA_"],
	)
	generated["user32.def"] = preprocess_def(
		OV_CORE / "ntuser/client/user32.def",
		GEN_DIR / "user32.def",
		[*CORE_FEATURE_DEFINES],
	)
	generated["user32p.def"] = preprocess_def(
		OV_CORE / "ntuser/client/user32.def",
		GEN_DIR / "user32p.def",
		[*CORE_FEATURE_DEFINES, "-DPRIVATE="],
	)
	generated["winsrv.def"] = preprocess_def(
		OV_CORE / "winsrv/winsrv.src",
		GEN_DIR / "winsrv.def",
		[],
	)

	return generated


def parse_sources_list(path: Path, base_dir: Path) -> list[Path]:
	"""Extract SOURCES entries from an XP sources / sources.inc file."""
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
				continue
			tok = tok.replace("\\", "/")
			if tok.lower().endswith(".rc"):
				continue
			p = Path(os.path.normpath(base_dir / tok))
			if p not in files:
				files.append(p)
	return files


def common_include_dirs() -> list[Path]:
	return [
		OVERLAY_DIR / "inc",
		WIN32K_GEN_DIR,
		KERNEL_GEN_DIR / "inc",
		KERNEL_GEN_DIR / "bugcodes",
		KERNEL_GEN_DIR / "ntiologc",
		OV_CORE / "w32inc",
		OV_CORE / "ntuser/inc",
		OV_CORE / "ntgdi/inc",
		OV_CORE / "ntcon/inc",
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/inc",
		XP_ROOT / "base/inc",
		SRC_DIR / "base/win32/inc",
		XP_ROOT / "base/win32/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/internal/ds/inc",
		SRC_DIR / "public/internal/net/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/sdktools/inc",
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/qfe/inc",
		XP_ROOT / "public/internal/multimedia/inc",
		XP_ROOT / "public/internal/termsrv/inc",
		SRC_DIR / "public/halkit/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
	]


def ninja_esc(p: Path | str) -> str:
	return str(p).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def ninja_flags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_ninja(gen: dict[str, Path]) -> Path:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	LOCAL_LIB_DIR.mkdir(parents=True, exist_ok=True)

	base_incs = [f"-I{d}" for d in common_include_dirs()]

	lines: list[str] = [
		"ninja_required_version = 1.7",
		f"clang = {CLANG}",
		f"llvm_lib = {LLVM_LIB}",
		f"llvm_rc = {LLVM_RC}",
		f"lld_link = {LLD_LINK}",
		"",
		"rule cc",
		"  command = $clang $flags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $desc",
		"",
		"rule cxx",
		"  command = $clang $flags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $desc",
		"",
		"rule rc",
		"  command = $llvm_rc $rcflags /FO$out $in",
		"  description = RC $desc",
		"",
		"rule ar",
		"  command = rm -f $out && $llvm_lib /machine:ppc /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in",
		"  description = LIB $desc",
		"",
		"rule implib",
		"  command = rm -f $out && $llvm_lib /machine:ppc /def:$in /out:$out",
		"  description = IMPLIB $desc",
		"",
		"rule link_dll",
		"  command = $lld_link /machine:ppc /nodefaultlib /dll /dynamicbase:no /nxcompat:no /tsaware:no $link_flags /def:$def_file /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in",
		"  description = LINK $desc",
		"",
	]

	def emit_objs(
		tag: str,
		srcs: list[Path],
		defs: list[str],
		extra_incs: list[Path],
		per_file_defs: dict[str, list[str]] | None = None,
	) -> list[Path]:
		inc_flags = [f"-I{d}" for d in extra_incs] + base_incs
		c_flags = ninja_flags([*COMMON_C_FLAGS, *defs, *inc_flags])
		cxx_flags = ninja_flags([*COMMON_CXX_FLAGS, *defs, *inc_flags])
		lines.append(f"cflags_{tag} = {c_flags}")
		if any(s.suffix.lower() in (".cxx", ".cpp") for s in srcs):
			lines.append(f"cxxflags_{tag} = {cxx_flags}")
		objs: list[Path] = []
		seen: set[str] = set()
		for src in srcs:
			if not src.exists():
				raise FileNotFoundError(f"[{tag}] missing source: {src}")
			stem = src.stem
			if stem in seen:
				stem = f"{src.parent.name}_{stem}"
			seen.add(stem)
			obj = OBJ_DIR / tag / f"{stem}.obj"
			obj.parent.mkdir(parents=True, exist_ok=True)
			objs.append(obj)
			is_cxx = src.suffix.lower() in (".cxx", ".cpp")
			rule = "cxx" if is_cxx else "cc"
			if per_file_defs and src.name in per_file_defs:
				base = COMMON_CXX_FLAGS if is_cxx else COMMON_C_FLAGS
				flag_expr = ninja_flags([*base, *defs, *per_file_defs[src.name], *inc_flags])
			else:
				flag_expr = f"$cxxflags_{tag}" if is_cxx else f"$cflags_{tag}"
			lines.append(f"build {ninja_esc(obj)}: {rule} {ninja_esc(src)}")
			lines.append(f"  flags = {flag_expr}")
			lines.append(f"  desc = {tag}/{src.name}")
		lines.append("")
		return objs

	def emit_rc(tag: str, rc_in: Path, res_out: Path, inc_dirs: list[Path], extra_defs: list[str], deps: list[Path]) -> Path:
		rc_flags = [
			"/C",
			"1252",
			*[f"/I{d}" for d in inc_dirs],
			"/D_PPC_=1",
			"/DPPC=1",
			"/D_M_PPC=1",
			"/DWINNT=1",
			"/DWIN32_LEAN_AND_MEAN=1",
			"/U_WIN64",
			"/U_M_AMD64",
			"/U_AMD64_",
			"/U_M_IX86",
			"/U_X86_",
			*extra_defs,
		]
		dep_str = (" | " + " ".join(ninja_esc(d) for d in deps)) if deps else ""
		lines.append(f"build {ninja_esc(res_out)}: rc {ninja_esc(rc_in)}{dep_str}")
		lines.append(f"  rcflags = {ninja_flags(rc_flags)}")
		lines.append(f"  desc = {tag}/{rc_in.name}")
		lines.append("")
		return res_out

	# Pass 1: Pre-build import libs for gdi32 / user32 to break circular dependency.
	for lib_out, def_in in (
		(OUT_GDI32_LIB, gen["gdi32.def"]),
		(OUT_GDI32P_LIB, gen["gdi32p.def"]),
		(OUT_USER32_LIB, gen["user32.def"]),
		(OUT_USER32P_LIB, gen["user32p.def"]),
	):
		lines.append(f"build {ninja_esc(lib_out)}: implib {ninja_esc(def_in)}")
		lines.append(f"  desc = {lib_out.name}")
	lines.append("")

	# Shared stub object for optional delayloaded DLLs & TS spooler.
	stub_objs = emit_objs("ppc_stubs", [PPC_DIR / "delay_stubs.c"], [*CORE_FEATURE_DEFINES], [])
	user32_ab_objs = emit_objs("ppc_stubs", [PPC_DIR / "user32_alphablend.c"], [*CORE_FEATURE_DEFINES], [])

	# --- 1. gdi32.dll ---
	gdi_srcs = parse_sources_list(OV_CORE / "ntgdi/client/sources.inc", OV_CORE / "ntgdi/client/daytona")
	gdi_objs = emit_objs(
		"gdi32",
		gdi_srcs,
		[
			*CORE_FEATURE_DEFINES,
			"-D_GDI32_",
			"-DGL_METAFILE",
			"-DLANGPACK",
			"-DDS_ENABLE_OLD_STUFF=0",
		],
		[
			OV_CORE / "ntgdi/client",
			OV_CORE / "ntgdi/inc",
			OV_CORE / "ntgdi/icm/inc",
			OV_CORE / "ntgdi/math/daytona/amd64",
		],
	)
	gdi_res = emit_rc(
		"gdi32",
		OV_CORE / "ntgdi/client/gdi.rc",
		GEN_DIR / "gdi.res",
		[
			OV_CORE / "ntgdi/client",
			SRC_DIR / "public/sdk/inc",
			SRC_DIR / "public/sdk/inc/crt",
			SRC_DIR / "public/oak/inc",
		],
		[],
		[],
	)
	gdi_link_inputs = [
		gdi_res,
		*gdi_objs,
		*stub_objs,
		OUT_LIB_DIR / "w32umode.lib",
		WIN32K_EFLOAT_LIB,
		OUT_USER32P_LIB,
		OUT_LIB_DIR / "kernel32.lib",
		OUT_LIB_DIR / "advapi32.lib",
		OUT_LIB_DIR / "ntdll.lib",
		OUT_LIB_DIR / "libcntpr.lib",
	]
	lines.append(
		f"build {ninja_esc(OUT_GDI32)}: link_dll "
		f"{' '.join(ninja_esc(x) for x in gdi_link_inputs)} | {ninja_esc(gen['gdi32.def'])}"
	)
	lines.append(f"  def_file = {ninja_esc(gen['gdi32.def'])}")
	# 0x77C00000..0x77C7E000 leaves clean headroom below user32.dll (0x77CC0000) and advapi32.dll (0x77DD0000).
	lines.append(f"  link_flags = /subsystem:windows,5.01 /version:5.01 /base:0x77C00000 /noentry /merge:.reldata=.rdata /noimplib")
	lines.append("  desc = gdi32.dll")
	lines.append("")

	# --- 2. user32.dll (+ userrtl.lib + w32crtl.lib) ---
	userrtl_srcs = parse_sources_list(OV_CORE / "ntuser/rtl/sources.inc", OV_CORE / "ntuser/rtl/client/daytona")
	userrtl_objs = emit_objs(
		"userrtl",
		userrtl_srcs,
		[*CORE_FEATURE_DEFINES, "-DUNICODE", "-D_UNICODE", "-D_USER32_"],
		[
			OV_CORE / "ntuser/rtl",
			OV_CORE / "ntuser/rtl/client",
			OV_CORE / "ntuser/client",
			OV_CORE / "ntuser/inc",
		],
	)
	userrtl_lib = LOCAL_LIB_DIR / "userrtl.lib"
	lines.append(f"build {ninja_esc(userrtl_lib)}: ar {' '.join(ninja_esc(o) for o in userrtl_objs)}")
	lines.append("  desc = userrtl.lib")
	lines.append("")

	w32crtl_srcs = parse_sources_list(OV_CORE / "rtl/sources.inc", OV_CORE / "rtl/client")
	w32crtl_objs = emit_objs(
		"w32crtl",
		w32crtl_srcs,
		[*CORE_FEATURE_DEFINES, "-DUNICODE", "-D_UNICODE"],
		[OV_CORE / "rtl", OV_CORE / "rtl/client"],
	)
	w32crtl_lib = LOCAL_LIB_DIR / "w32crtl.lib"
	lines.append(f"build {ninja_esc(w32crtl_lib)}: ar {' '.join(ninja_esc(o) for o in w32crtl_objs)}")
	lines.append("  desc = w32crtl.lib")
	lines.append("")

	user_srcs = parse_sources_list(OV_CORE / "ntuser/client/sources.inc", OV_CORE / "ntuser/client/daytona")
	user_srcs.append(gen["dispcb.c"])
	user_objs = emit_objs(
		"user32",
		user_srcs,
		[*CORE_FEATURE_DEFINES, "-D_USER32_", "-DUNICODE", "-DSURROGATE"],
		[
			GEN_DIR / "user32_strid",
			OV_CORE / "ntuser/client",
			OV_CORE / "ntuser/inc",
		],
		per_file_defs={
			"clienta.c": ["-UUNICODE"],
			"csenda.c": ["-UUNICODE"],
		},
	)
	user_res = emit_rc(
		"user32",
		OV_CORE / "ntuser/client/res.rc",
		GEN_DIR / "user32.res",
		[
			GEN_DIR / "user32_strid",
			WIN32K_GEN_DIR,
			OV_CORE / "ntuser/client",
			OV_CORE / "ntuser/inc",
			OV_CORE / "w32inc",
			SRC_DIR / "public/internal/base/inc",
			SRC_DIR / "public/internal/windows/inc",
			SRC_DIR / "public/sdk/inc",
			SRC_DIR / "public/sdk/inc/crt",
			SRC_DIR / "public/oak/inc",
		],
		["/D_USER32_", "/DRC_INVOKED"],
		[GEN_DIR / "user32_strid/strid.rc", GEN_DIR / "user32_strid/MSG00001.bin"],
	)
	user_link_inputs = [
		user_res,
		*user_objs,
		*stub_objs,
		*user32_ab_objs,
		OUT_LIB_DIR / "w32umode.lib",
		userrtl_lib,
		w32crtl_lib,
		OUT_GDI32P_LIB,
		OUT_LIB_DIR / "kernl32p.lib",
		OUT_LIB_DIR / "advapi32.lib",
		OUT_LIB_DIR / "ntdll.lib",
		OUT_LIB_DIR / "libcntpr.lib",
	]
	lines.append(
		f"build {ninja_esc(OUT_USER32)}: link_dll "
		f"{' '.join(ninja_esc(x) for x in user_link_inputs)} | {ninja_esc(gen['user32.def'])}"
	)
	lines.append(f"  def_file = {ninja_esc(gen['user32.def'])}")
	# PPC user32.dll is ~0xEE000 bytes; 0x77CC0000 avoids overlapping advapi32.dll at 0x77DD0000.
	lines.append(
		"  link_flags = /subsystem:windows,5.01 /version:5.01 /base:0x77CC0000 "
		"/entry:UserClientDllInitialize /merge:.reldata=.rdata /noimplib"
	)
	lines.append("  desc = user32.dll")
	lines.append("")

	# --- 3. winsrv.dll (usersrvl.lib + consrvl.lib + winsrv.rc) ---
	usersrv_srcs = parse_sources_list(OV_CORE / "ntuser/server/sources.inc", OV_CORE / "ntuser/server/daytona")
	for extra_name in ("api.c", "icadis.c", "icamsg.c", "command.c", "sendmsg.c"):
		p = OV_CORE / "ntuser/server" / extra_name
		if p not in usersrv_srcs:
			usersrv_srcs.append(p)
	usersrv_objs = emit_objs(
		"usersrvl",
		usersrv_srcs,
		[*CORE_FEATURE_DEFINES, "-DUNICODE", "-DNEW_MINLOOK", "-D_USER32_"],
		[
			GEN_DIR / "usersrv_strid",
			OV_CORE / "ntuser/server",
			OV_CORE / "ntuser/client",
			OV_CORE / "ntuser/inc",
		],
	)
	usersrv_lib = LOCAL_LIB_DIR / "usersrvl.lib"
	lines.append(f"build {ninja_esc(usersrv_lib)}: ar {' '.join(ninja_esc(o) for o in usersrv_objs)}")
	lines.append("  desc = usersrvl.lib")
	lines.append("")

	consrv_srcs = parse_sources_list(OV_CORE / "ntcon/server/sources.inc", OV_CORE / "ntcon/server/daytona")
	consrv_objs = emit_objs(
		"consrvl",
		consrv_srcs,
		[*CORE_FEATURE_DEFINES, "-DUNICODE", "-DNEW_MINLOOK", "-D_NTDRIVER_"],
		[
			GEN_DIR / "usersrv_strid",
			OV_CORE / "ntcon/server",
			OV_CORE / "ntcon/inc",
			OV_CORE / "ntuser/server",
			OV_CORE / "ntuser/inc",
		],
	)
	consrv_lib = LOCAL_LIB_DIR / "consrvl.lib"
	lines.append(f"build {ninja_esc(consrv_lib)}: ar {' '.join(ninja_esc(o) for o in consrv_objs)}")
	lines.append("  desc = consrvl.lib")
	lines.append("")

	winsrv_res = emit_rc(
		"winsrv",
		OV_CORE / "winsrv/winsrv.rc",
		GEN_DIR / "winsrv.res",
		[
			GEN_DIR / "usersrv_strid",
			WIN32K_GEN_DIR,
			OV_CORE / "winsrv",
			OV_CORE / "ntuser/server",
			OV_CORE / "ntcon/server",
			OV_CORE / "ntuser/inc",
			OV_CORE / "w32inc",
			XP_ROOT / "public/internal/shell/inc",
			SRC_DIR / "public/internal/base/inc",
			SRC_DIR / "public/internal/windows/inc",
			SRC_DIR / "public/sdk/inc",
			SRC_DIR / "public/sdk/inc/crt",
			SRC_DIR / "public/oak/inc",
		],
		["/DRC_INVOKED"],
		[GEN_DIR / "usersrv_strid/MSG00001.BIN"],
	)
	winsrv_link_inputs = [
		winsrv_res,
		*stub_objs,
		OUT_LIB_DIR / "w32umode.lib",
		usersrv_lib,
		consrv_lib,
		w32crtl_lib,
		OUT_USER32P_LIB,
		OUT_GDI32P_LIB,
		OUT_LIB_DIR / "basesrv.lib",
		OUT_LIB_DIR / "csrsrv.lib",
		OUT_LIB_DIR / "kernl32p.lib",
		OUT_LIB_DIR / "kernel32.lib",
		OUT_LIB_DIR / "advapi32.lib",
		OUT_LIB_DIR / "ntdll.lib",
		OUT_LIB_DIR / "libcntpr.lib",
	]
	lines.append(
		f"build {ninja_esc(OUT_WINSRV)}: link_dll "
		f"{' '.join(ninja_esc(x) for x in winsrv_link_inputs)} | {ninja_esc(gen['winsrv.def'])}"
	)
	lines.append(f"  def_file = {ninja_esc(gen['winsrv.def'])}")
	lines.append(
		"  link_flags = /subsystem:native,5.01 /version:5.01 /base:0x4C680000 "
		"/noentry /merge:.reldata=.rdata /noimplib"
	)
	lines.append("  desc = winsrv.dll")
	lines.append("")

	# --- 4. kbdus.dll ---
	kbd_objs = emit_objs("kbdus", [gen["kbdus.c"]], [], [GEN_DIR / "kbdus", OV_CORE / "ntuser/inc"])
	kbd_res = emit_rc(
		"kbdus",
		gen["kbdus.rc"],
		GEN_DIR / "kbdus/kbdus.res",
		[
			GEN_DIR / "kbdus",
			SRC_DIR / "public/sdk/inc",
			SRC_DIR / "public/sdk/inc/crt",
			SRC_DIR / "public/oak/inc",
		],
		[],
		[],
	)
	kbd_inputs = [*kbd_objs, kbd_res]
	lines.append(
		f"build {ninja_esc(OUT_KBDUS)}: link_dll "
		f"{' '.join(ninja_esc(x) for x in kbd_inputs)} | {ninja_esc(gen['kbdus.def'])}"
	)
	lines.append(f"  def_file = {ninja_esc(gen['kbdus.def'])}")
	# win32k!ReadLayoutFile copies ONLY the .data section from kbdus.dll, so merge code/rodata/exports into .data.
	lines.append(
		"  link_flags = /subsystem:native,5.01 /version:5.01 /base:0x5FE00000 /noentry /noimplib "
		"/merge:.rdata=.data /merge:.reldata=.data /merge:.text=.data /merge:.bss=.data "
		"/section:.data,re"
	)
	lines.append("  desc = kbdus.dll")
	lines.append("")

	lines.append(
		"build all: phony "
		+ " ".join(
			ninja_esc(p)
			for p in (
				OUT_GDI32,
				OUT_GDI32_LIB,
				OUT_GDI32P_LIB,
				OUT_USER32,
				OUT_USER32_LIB,
				OUT_USER32P_LIB,
				OUT_WINSRV,
				OUT_KBDUS,
			)
		)
	)
	lines.append("default all")

	ninja_path = GUI_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(lines) + "\n")
	return ninja_path


def parse_pe_info(pe_path: Path) -> dict:
	res = run([
		str(LLVM_READOBJ),
		"--file-headers",
		"--sections",
		"--coff-imports",
		"--coff-exports",
		str(pe_path),
	])
	text = res.stdout

	blob = pe_path.read_bytes()
	pe_off = struct.unpack_from("<I", blob, 0x3C)[0]
	machine, num_sections, _, _, _, opt_size, _ = struct.unpack_from("<HHIIIHH", blob, pe_off + 4)
	opt_off = pe_off + 24
	entry_rva = struct.unpack_from("<I", blob, opt_off + 16)[0]
	image_base = struct.unpack_from("<I", blob, opt_off + 28)[0]
	size_of_image = struct.unpack_from("<I", blob, opt_off + 56)[0]
	subsystem = struct.unpack_from("<H", blob, opt_off + 68)[0]

	sections: dict[str, tuple[int, int, int, int]] = {}
	code_va = toc_va = 0
	sec_off = opt_off + opt_size
	for i in range(num_sections):
		s_off = sec_off + i * 40
		sname = blob[s_off : s_off + 8].rstrip(b"\x00").decode(errors="replace")
		vsize, vrva, rsize, rptr = struct.unpack_from("<IIII", blob, s_off + 8)
		sections[sname] = (vrva, vsize, rptr, rsize)
		if entry_rva != 0 and vrva <= entry_rva < vrva + max(vsize, rsize):
			file_off = rptr + (entry_rva - vrva)
			code_va, toc_va = struct.unpack_from("<II", blob, file_off)

	imports: dict[str, list[str]] = {}
	cur_dll: str | None = None
	in_import = False
	for line in text.splitlines():
		s = line.strip()
		if s == "Import {":
			in_import = True
			cur_dll = None
			continue
		if in_import and s == "}":
			in_import = False
			cur_dll = None
			continue
		if in_import and s.startswith("Name:"):
			cur_dll = s.split()[1].lower()
			imports.setdefault(cur_dll, [])
		elif in_import and cur_dll is not None and s.startswith("Symbol:"):
			imports[cur_dll].append(s.split()[1])

	exports: dict[str, tuple[int, str | None]] = {}
	in_export = False
	exp_name: str | None = None
	exp_ord = 0
	exp_fwd: str | None = None
	for line in text.splitlines():
		s = line.strip()
		if s == "Export {":
			in_export = True
			exp_name = None
			exp_ord = 0
			exp_fwd = None
			continue
		if in_export and s == "}":
			if exp_name is not None:
				exports[exp_name] = (exp_ord, exp_fwd)
			in_export = False
			continue
		if in_export and s.startswith("Ordinal:"):
			exp_ord = int(s.split()[1])
		elif in_export and s.startswith("Name:"):
			exp_name = s.split()[1]
		elif in_export and s.startswith("ForwardedTo:"):
			exp_fwd = s.split()[1]

	return {
		"path": pe_path,
		"size": len(blob),
		"machine": machine,
		"image_base": image_base,
		"size_of_image": size_of_image,
		"entry_rva": entry_rva,
		"subsystem": subsystem,
		"code_va": code_va,
		"toc_va": toc_va,
		"sections": sections,
		"imports": imports,
		"exports": exports,
		"readobj_text": text,
	}


def verify_outputs() -> int:
	# Gather export tables of all shipped user-mode DLLs in out/.
	base_dlls = ("ntdll.dll", "kernel32.dll", "advapi32.dll", "csrsrv.dll", "basesrv.dll")
	gui_dlls = ("gdi32.dll", "user32.dll", "winsrv.dll", "kbdus.dll")

	infos: dict[str, dict] = {}
	for name in (*base_dlls, *gui_dlls):
		infos[name] = parse_pe_info(OUT_DIR / name)

	dll_exports = {name: set(info["exports"].keys()) for name, info in infos.items()}
	allowed_import_dlls = {"ntdll.dll", "kernel32.dll", "advapi32.dll", "csrsrv.dll", "basesrv.dll", "gdi32.dll", "user32.dll"}

	# (name, expect_entry, expected_subsystem, expect_rsrc, allowed_imports, required_exports)
	# PE Subsystem: 1 = NATIVE, 2 = WINDOWS_GUI
	checks = [
		("gdi32.dll", False, 2, True, allowed_import_dlls, ["GdiDllInitialize", "CreateDCW", "BitBlt", "GdiAlphaBlend"]),
		("user32.dll", True, 2, True, allowed_import_dlls, ["UserClientDllInitialize", "CreateWindowExW", "MessageBoxW", "CtxInitUser32"]),
		("winsrv.dll", False, 1, True, allowed_import_dlls, [
			"ConServerDllInitialization",
			"UserServerDllInitialization",
			"_UserSoundSentry",
			"_UserTestTokenForInteractive",
		]),
		("kbdus.dll", False, 1, True, set(), ["KbdLayerDescriptor"]),
	]

	ok = True
	for name, expect_entry, expect_subsys, expect_rsrc, allowed_dlls, req_exports in checks:
		info = infos[name]
		if info["machine"] != 0x01F0:
			print(f"[verify] FAIL {name}: expected machine 0x01F0, got {info['machine']:#x}", file=sys.stderr)
			ok = False
		if info["subsystem"] != expect_subsys:
			print(f"[verify] FAIL {name}: expected subsystem {expect_subsys}, got {info['subsystem']}", file=sys.stderr)
			ok = False
		if expect_entry:
			if info["entry_rva"] == 0:
				print(f"[verify] FAIL {name}: expected non-zero AddressOfEntryPoint", file=sys.stderr)
				ok = False
			else:
				base = info["image_base"]
				limit = base + info["size_of_image"]
				if not (base <= info["code_va"] < limit and base <= info["toc_va"] < limit + 0x8000):
					print(f"[verify] FAIL {name}: invalid PPC entry descriptor code={info['code_va']:#x} toc={info['toc_va']:#x}", file=sys.stderr)
					ok = False
		elif info["entry_rva"] != 0:
			print(f"[verify] FAIL {name}: expected /noentry (0), got {info['entry_rva']:#x}", file=sys.stderr)
			ok = False

		if expect_rsrc:
			rsrc = info["sections"].get(".rsrc")
			if not rsrc or rsrc[1] == 0:
				print(f"[verify] FAIL {name}: missing or empty .rsrc section", file=sys.stderr)
				ok = False
			elif name in ("user32.dll", "winsrv.dll"):
				rsrc_dump = run([str(LLVM_READOBJ), "--coff-resources", str(info["path"])]).stdout
				req_types = (
					("CURSOR (ID 1)", "ICON (ID 3)", "MENU (ID 4)", "DIALOG (ID 5)", "STRINGTABLE (ID 6)", "MESSAGETABLE (ID 11)")
					if name == "user32.dll"
					else ("FONT (ID 8)", "ICON (ID 3)", "DIALOG (ID 5)", "STRINGTABLE (ID 6)", "MESSAGETABLE (ID 11)")
				)
				missing_rsrc = [rt for rt in req_types if f"Type: {rt}" not in rsrc_dump]
				if missing_rsrc:
					print(f"[verify] FAIL {name}: missing expected resource types {missing_rsrc}", file=sys.stderr)
					ok = False

		missing_exp = [e for e in req_exports if e not in info["exports"]]
		if missing_exp:
			print(f"[verify] FAIL {name}: missing required exports {missing_exp}", file=sys.stderr)
			ok = False

		if name == "kbdus.dll":
			if ".data" not in info["sections"]:
				print("[verify] FAIL kbdus.dll: missing .data section required by win32k!ReadLayoutFile", file=sys.stderr)
				ok = False
			ord_val, _ = info["exports"].get("KbdLayerDescriptor", (0, None))
			if ord_val != 1:
				print(f"[verify] FAIL kbdus.dll: KbdLayerDescriptor ordinal is {ord_val}, expected 1", file=sys.stderr)
				ok = False

		imp_dlls = set(info["imports"].keys())
		unexpected = imp_dlls - allowed_dlls
		if unexpected:
			print(f"[verify] FAIL {name}: unexpected imported DLLs: {sorted(unexpected)}", file=sys.stderr)
			ok = False
		for dll, syms in info["imports"].items():
			if dll not in dll_exports:
				print(f"[verify] FAIL {name}: imports unshipped DLL {dll}", file=sys.stderr)
				ok = False
				continue
			missing_imp = [s for s in syms if s not in dll_exports[dll]]
			if missing_imp:
				print(f"[verify] FAIL {name}: missing imports from {dll}: {missing_imp[:15]}", file=sys.stderr)
				ok = False

		bad_fwds: list[tuple[str, str]] = []
		for exp_name, (_, fwd) in info["exports"].items():
			if fwd and "." in fwd:
				f_dll, f_sym = fwd.split(".", 1)
				f_key = f"{f_dll.lower()}.dll"
				if f_key not in dll_exports or f_sym not in dll_exports[f_key]:
					bad_fwds.append((exp_name, fwd))
		if bad_fwds:
			print(f"[verify] FAIL {name}: broken forwarders: {bad_fwds[:10]}", file=sys.stderr)
			ok = False

		# Verify zero __CxxFrameHandler references in imports/exports/unwinds/binary strings.
		if b"__CxxFrameHandler" in info["path"].read_bytes():
			print(f"[verify] FAIL {name}: contains __CxxFrameHandler reference", file=sys.stderr)
			ok = False

		imp_summary = ", ".join(f"{d}({len(syms)})" for d, syms in sorted(info["imports"].items()))
		rsrc_sz = info["sections"].get(".rsrc", (0, 0, 0, 0))[1]
		print(
			f"[verify] OK {name:10s}: {info['size']:>9,} B, base=0x{info['image_base']:08X}..0x{info['image_base']+info['size_of_image']:08X} "
			f"(size=0x{info['size_of_image']:X}), .rsrc={rsrc_sz:,} B, exports={len(info['exports'])}, imports=[{imp_summary}]"
		)

	# Verify non-overlapping image bases across all user-mode DLLs in out/.
	ranges = sorted(
		(infos[n]["image_base"], infos[n]["image_base"] + infos[n]["size_of_image"], n)
		for n in (*base_dlls, *gui_dlls)
	)
	for (s1, e1, n1), (s2, e2, n2) in zip(ranges, ranges[1:]):
		if e1 > s2:
			print(f"[verify] FAIL overlap: {n1} (0x{s1:08X}..0x{e1:08X}) overlaps {n2} (0x{s2:08X}..0x{e2:08X})", file=sys.stderr)
			ok = False

	# Verify zero __CxxFrameHandler across all compiled win32gui object files.
	for obj in sorted(OBJ_DIR.rglob("*.obj")):
		nm = run([str(LLVM_NM), "-u", str(obj)], check=False).stdout
		if "__CxxFrameHandler" in nm:
			print(f"[verify] FAIL {obj}: undefined __CxxFrameHandler", file=sys.stderr)
			ok = False

	# Verify public vs private import libs.
	for lib_path, must_have in (
		(OUT_GDI32_LIB, ["__imp_BitBlt", "__imp_CreateDCW"]),
		(OUT_GDI32P_LIB, ["__imp_GdiDllInitialize", "__imp_GdiAlphaBlend", "__imp_GdiProcessSetup"]),
		(OUT_USER32_LIB, ["__imp_CreateWindowExW", "__imp_MessageBoxW"]),
		(OUT_USER32P_LIB, ["__imp_UserClientDllInitialize", "__imp_CtxInitUser32", "__imp_UserRealizePalette"]),
	):
		nm = run([str(LLVM_NM), "--defined-only", str(lib_path)]).stdout
		missing = [s for s in must_have if s not in nm]
		if missing:
			print(f"[verify] FAIL {lib_path.name}: missing {missing}", file=sys.stderr)
			ok = False
	print(
		f"[verify] OK implibs: gdi32.lib={OUT_GDI32_LIB.stat().st_size:,} B, "
		f"gdi32p.lib={OUT_GDI32P_LIB.stat().st_size:,} B, "
		f"user32.lib={OUT_USER32_LIB.stat().st_size:,} B, "
		f"user32p.lib={OUT_USER32P_LIB.stat().st_size:,} B"
	)
	return 0 if ok else 1


def main() -> int:
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC Win32 GUI DLLs")
	parser.add_argument("--clean", action="store_true", help="Clean win32gui obj/lib/gen/overlay")
	parser.add_argument("--no-verify", action="store_true", help="Skip PE/import verification")
	parser.add_argument("-k", type=int, default=1, help="Ninja keep-going limit (0 = unlimited)")
	parser.add_argument("targets", nargs="*", help="Optional Ninja targets")
	args = parser.parse_args()

	if args.clean:
		for d in (OBJ_DIR, LOCAL_LIB_DIR, GEN_DIR, OVERLAY_DIR):
			if d.exists():
				shutil.rmtree(d)

	for req in (
		OUT_LIB_DIR / "ntdll.lib",
		OUT_LIB_DIR / "kernel32.lib",
		OUT_LIB_DIR / "kernl32p.lib",
		OUT_LIB_DIR / "csrsrv.lib",
		OUT_LIB_DIR / "basesrv.lib",
		OUT_LIB_DIR / "advapi32.lib",
		OUT_LIB_DIR / "w32umode.lib",
		OUT_LIB_DIR / "libcntpr.lib",
		WIN32K_EFLOAT_LIB,
		WIN32K_KBDTOOL,
		WIN32K_GEN_DIR / "cb.lst",
	):
		if not req.exists():
			print(f"[win32gui] missing prerequisite: {req}", file=sys.stderr)
			return 1

	prepare_overlays(clean=args.clean)
	gen = generate_sources_and_defs()
	write_ninja(gen)

	rc = subprocess.run(["ninja", "-C", str(GUI_DIR), "-k", str(args.k), *args.targets]).returncode
	if rc != 0:
		return rc
	if not args.no_verify and (not args.targets or "all" in args.targets):
		return verify_outputs()
	return 0


if __name__ == "__main__":
	sys.exit(main())
