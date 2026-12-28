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

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import prepare_sources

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


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.is_symlink():
		path.unlink()
	if not path.exists() or path.read_text(errors="replace") != text:
		path.write_text(text)


def prepare_overlays(clean: bool = False) -> None:
	scaler = "windows/core/ntgdi/fondrv/tt/scaler"
	aliases = [
		("inc/ntdef.h", "../@prepared/public/sdk/inc/ntdef.h"),
		("inc/ntgdistr.h", "../public/internal/windows/inc/ntgdistr.h"),
		("inc/winDDIts.h", str(XP_ROOT / "public/internal/termsrv/inc/winddits.h")),
	]
	aliases.extend((f"{scaler}/{hdr.name.upper()}", hdr.name) for hdr in sorted((XP_ROOT / scaler).glob("*.h")))
	prepare_sources(
		HARNESS_DIR, XP_ROOT, OVERLAY_DIR, CORE_SYMLINK_SUBTREES, aliases, clean,
		layers=("win32-gdi", "win32k"),
	)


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
	host_inc = OVERLAY_DIR / "sdktools/kbdtool/host"
	inputs = [src_c, getopt_c, kbdx_h, winuser_h, winuserp_h, host_inc / "windef.h", host_inc / "winuserp.h"]
	if not is_stale([kbdtool_bin], inputs):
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

	windows_shim = '#pragma once\n#include "windef.h"\n' + "\n".join(vk_lines) + "\n"
	write_if_changed(host_dir / "windows.h", windows_shim)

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
			f"-I{host_inc}",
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
			lines.append(f"build {ninja_escape(obj)}: {rule} {ninja_escape(src)} | overlay.layers\n")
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
		lines.append(f"build {ninja_escape(obj)}: {kind} {ninja_escape(src)} | overlay.layers\n")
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
