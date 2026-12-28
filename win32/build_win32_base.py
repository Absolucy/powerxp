#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC base Win32 subsystem binaries.

Builds:
  - out/csrsrv.dll   + out/lib/csrsrv.lib
  - out/csrss.exe
  - out/basesrv.dll  + out/lib/basesrv.lib
  - out/kernel32.dll + out/lib/kernel32.lib + out/lib/kernl32p.lib
  - out/win32probe.exe
"""

from __future__ import annotations

import argparse
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import prepare_sources

WIN32_DIR = Path(__file__).resolve().parent
BUILD_ROOT = WIN32_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_KERNEL_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")

PPC_DIR = WIN32_DIR / "ppc"
LOCAL_SRC_DIR = WIN32_DIR / "src"
OVERLAY_DIR = WIN32_DIR / "overlay"
GEN_DIR = WIN32_DIR / "gen"
OBJ_DIR = WIN32_DIR / "obj"
LOCAL_LIB_DIR = WIN32_DIR / "lib"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_NM = LLVM_BIN / "llvm-nm"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_CSRSRV = OUT_DIR / "csrsrv.dll"
OUT_CSRSRV_LIB = LIB_DIR / "csrsrv.lib"
OUT_CSRSS = OUT_DIR / "csrss.exe"
OUT_BASESRV = OUT_DIR / "basesrv.dll"
OUT_BASESRV_LIB = LIB_DIR / "basesrv.lib"
OUT_KERNEL32 = OUT_DIR / "kernel32.dll"
OUT_KERNEL32_LIB = LIB_DIR / "kernel32.lib"
OUT_KERNL32P_LIB = LIB_DIR / "kernl32p.lib"
OUT_WIN32PROBE = OUT_DIR / "win32probe.exe"

BASE_COMMON_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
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

BASE_C_FLAGS = BASE_COMMON_FLAGS + ["-std=gnu89"]

BASE_CXX_FLAGS = [
	f
	for f in BASE_COMMON_FLAGS
	if f
	not in (
		"-Wno-implicit-function-declaration",
		"-Wno-implicit-int",
		"-Wno-pointer-sign",
		"-Wno-incompatible-pointer-types",
		"-Wno-incompatible-function-pointer-types",
		"-Wno-int-conversion",
	)
] + [
	"-x",
	"c++",
	"-fno-exceptions",
	"-fno-rtti",
	"-fpermissive",
	"-Wno-writable-strings",
	"-Wno-c++11-narrowing",
	"-Wno-register",
	"-Wno-invalid-offsetof",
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

CSRSRV_C_SRCS = [
	"srvinit.c",
	"srvloadr.c",
	"sbinit.c",
	"sbreqst.c",
	"sbapi.c",
	"apiinit.c",
	"apireqst.c",
	"session.c",
	"process.c",
	"csrdebug.c",
	"wait.c",
]

BASESRV_C_SRCS = [
	"srvinit.c",
	"srvtask.c",
	"srvvdm.c",
	"srvnls.c",
	"srvini.c",
	"srvacces.c",
	"srvsxs.c",
	"mmapstm.c",
]

KERNEL32_CLIENT_SRCS = [
	"alignstr.c",
	"backup.c",
	"beep.c",
	"compname.c",
	"copylz.c",
	"curdir.c",
	"datetime.c",
	"debug.c",
	"dir.c",
	"dllatom.c",
	"dllini.c",
	"dosdev.c",
	"error.c",
	"filefind.c",
	"filehops.c",
	"filemap.c",
	"filemisc.c",
	"fileopcr.c",
	"firmware.c",
	"gmem.c",
	"handle.c",
	"baseinit.c",
	"lcompat.c",
	"lmem.c",
	"mailslot.c",
	"message.c",
	"module.c",
	"namepipe.c",
	"numa.c",
	"pathmisc.c",
	"perfctr.c",
	"pipe.c",
	"power.c",
	"process.c",
	"res.c",
	"sessdev.c",
	"support.c",
	"synch.c",
	"termutil.c",
	"thread.c",
	"toolhelp.c",
	"ustubs.c",
	"winlzexp.c",
	"comm.c",
	"vdm.c",
	"volmount.c",
	"updrsrc.cpp",
	"blddcb.c",
	"tapeapi.c",
	"job.c",
	"winlinks.c",
	"w98stubs.c",
	"sxs.c",
	"sxsfind.c",
	"csrsxs.c",
	"compsup.c",
	"ahcache.c",
]

WINNLS_C_SRCS = [
	"ansi.c",
	"csrlocal.c",
	"csrtables.c",
	"datetime.c",
	"enum.c",
	"geo.c",
	"init.c",
	"jamo.c",
	"locale.c",
	"map.c",
	"mbcs.c",
	"number.c",
	"section.c",
	"string.c",
	"tables.c",
	"utf.c",
	"util.c",
	"security.c",
]

# Deduplicated from windows/core/ntcon/client/daytona/sources (ctrlc.c was listed twice).
NTCON_C_SRCS = [
	"cmdline.c",
	"ctrlc.c",
	"dllinit.c",
	"iostubs.c",
	"private.c",
	"stream.c",
	"getset.c",
	"convdm.c",
	"dbcs.c",
]

WINLZA_C_SRCS = [
	"buffers.c",
	"compress.c",
	"expand.c",
	"header.c",
	"init.c",
	"lzcommon.c",
	"lzcomp.c",
	"lzexp.c",
	"utils.c",
	"shstart.c",
	"utilsnls.c",
]

# NT4 PPC kernel32.src forwarders present in out/ntdll.dll.
PPC_KERNEL32_EXTRA_FORWARDERS = [
	"RtlLookupFunctionEntry = NTDLL.RtlLookupFunctionEntry",
	"RtlVirtualUnwind = NTDLL.RtlVirtualUnwind",
	"RtlCopyMemory = NTDLL.RtlCopyMemory",
]


def run_cmd(cmd: list[str], check: bool = True) -> subprocess.CompletedProcess[str]:
	return subprocess.run(cmd, text=True, capture_output=True, check=check)


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if not path.exists() or path.read_text(errors="replace") != text:
		path.write_text(text)


def generate_overlays(clean: bool = False) -> None:
	# Keep the shared include path used by IE. Quoted includes in string.c
	# must see the same NLS header as the patched conversion routines.
	aliases = [
		("inc/ntpsapi.h", "../public/sdk/inc/ntpsapi.h"),
		("inc/ntrtl.h", "../@prepared/public/sdk/inc/ntrtl.h"),
		("inc/SxsApi.h", str(SRC_DIR / "public/internal/base/inc/sxsapi.h")),
		("base/win32/winnls/string.c", str(XP_ROOT / "base/win32/winnls/string.c")),
	]
	prepare_sources(BUILD_ROOT, XP_ROOT, OVERLAY_DIR, [], aliases, clean, layers=("win32-headers", "win32"))


def include_flags(extra: list[Path] | None = None) -> list[str]:
	dirs = [
		OVERLAY_DIR / "inc",
		GEN_KERNEL_DIR / "inc",
		GEN_KERNEL_DIR / "rtl",
		GEN_KERNEL_DIR / "bugcodes",
		GEN_KERNEL_DIR / "ntiologc",
		*(extra or []),
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/inc",
		XP_ROOT / "base/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/internal/ds/inc",
		SRC_DIR / "public/internal/net/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/sdktools/inc",
		XP_ROOT / "public/internal/termsrv/inc",
		SRC_DIR / "public/halkit/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
	]
	return [f"-I{d}" for d in dirs]


def preprocess_def(src_path: Path, extra_defs: list[str], extra_lines: list[str] | None = None) -> str:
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
		*extra_defs,
		str(src_path),
	]
	res = run_cmd(cmd)
	out_lines: list[str] = []
	for raw in res.stdout.splitlines():
		line = raw.split(";", 1)[0].strip()
		if not line:
			continue
		out_lines.append(line)
	if extra_lines:
		for line in extra_lines:
			if line not in out_lines:
				out_lines.append(line)
	return "\n".join(out_lines) + "\n"


def generate_defs() -> dict[str, Path]:
	defs: dict[str, Path] = {}

	csrsrv_def = GEN_DIR / "csrsrv.def"
	write_if_changed(csrsrv_def, preprocess_def(XP_ROOT / "base/subsys/csr/server/csrsrv.src", []))
	defs["csrsrv"] = csrsrv_def

	basesrv_def = GEN_DIR / "basesrv.def"
	write_if_changed(basesrv_def, preprocess_def(XP_ROOT / "base/win32/server/basesrv.def", []))
	defs["basesrv"] = basesrv_def

	kernel32_def = GEN_DIR / "kernel32.def"
	write_if_changed(
		kernel32_def,
		preprocess_def(
			XP_ROOT / "base/win32/client/kernel32.src",
			[],
			PPC_KERNEL32_EXTRA_FORWARDERS,
		),
	)
	defs["kernel32"] = kernel32_def

	# kernl32p.def strips PRIVATE so kernl32p.lib exposes private APIs for user32/winsrv.
	kernl32p_def = GEN_DIR / "kernl32p.def"
	write_if_changed(
		kernl32p_def,
		preprocess_def(
			XP_ROOT / "base/win32/client/kernel32.src",
			["-DPRIVATE="],
			PPC_KERNEL32_EXTRA_FORWARDERS,
		),
	)
	defs["kernl32p"] = kernl32p_def

	return defs


def ninja_esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def ninja_flags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def rel_or_abs(p: Path) -> str:
	try:
		return str(p.relative_to(WIN32_DIR))
	except ValueError:
		return str(p)


def write_ninja(defs: dict[str, Path]) -> Path:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	LOCAL_LIB_DIR.mkdir(parents=True, exist_ok=True)

	ntdll_lib = LIB_DIR / "ntdll.lib"
	smdll_lib = LIB_DIR / "smdll.lib"
	libcntpr_lib = LIB_DIR / "libcntpr.lib"

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"llvm_lib = {LLVM_LIB}",
		f"lld_link = {LLD_LINK}",
		f"base_cflags = {ninja_flags(BASE_C_FLAGS)}",
		f"base_cxxflags = {ninja_flags(BASE_CXX_FLAGS)}",
		f"base_asflags = {ninja_flags(ASM_FLAGS)}",
		"",
		"rule cc",
		"  command = $clang $base_cflags $extra_flags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule cxx",
		"  command = $clang $base_cxxflags $extra_flags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"",
		"rule as",
		"  command = $clang $base_asflags $extra_flags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = AS $out",
		"",
		"rule lib",
		"  command = rm -f $out && $llvm_lib /out:$out /machine:ppc @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in",
		"  description = LIB $out",
		"",
		"rule implib",
		"  command = rm -f $out && $llvm_lib /out:$out /machine:ppc /def:$in",
		"  description = IMPLIB $out",
		"",
		"rule link_dll",
		"  command = $lld_link /machine:ppc /nodefaultlib /dll /dynamicbase:no /nxcompat:no /tsaware:no /merge:.reldata=.rdata $link_flags /def:$def_file /implib:$implib /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in",
		"  description = LINK $out",
		"",
		"rule link_exe",
		"  command = $lld_link /machine:ppc /nodefaultlib /dynamicbase:no /nxcompat:no /tsaware:no /merge:.reldata=.rdata $link_flags /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in",
		"  description = LINK $out",
		"",
	]

	def emit_compile_group(
		tag: str,
		srcs: list[Path],
		extra_defs: list[str],
		extra_incs: list[Path],
		asm_extra_incs: list[Path] | None = None,
	) -> list[str]:
		cflags = extra_defs + include_flags(extra_incs)
		lines.append(f"cflags_{tag} = {ninja_flags(cflags)}")
		if asm_extra_incs is not None:
			lines.append(f"asflags_{tag} = {ninja_flags(include_flags(asm_extra_incs))}")
		objs: list[str] = []
		for src in srcs:
			stem = src.stem
			if src.parent == PPC_DIR:
				stem = f"ppc_{stem}"
			obj_path = OBJ_DIR / tag / f"{stem}.obj"
			obj_path.parent.mkdir(parents=True, exist_ok=True)
			obj_rel = rel_or_abs(obj_path)
			objs.append(obj_rel)
			suf = src.suffix.lower()
			if suf == ".s":
				rule = "as"
				flag_var = f"$asflags_{tag}" if asm_extra_incs is not None else f"$cflags_{tag}"
			elif suf in (".cpp", ".cxx"):
				rule = "cxx"
				flag_var = f"$cflags_{tag}"
			else:
				rule = "cc"
				flag_var = f"$cflags_{tag}"
			lines.append(f"build {ninja_esc(obj_rel)}: {rule} {ninja_esc(str(src))} | overlay.layers")
			lines.append(f"  extra_flags = {flag_var}")
		lines.append("")
		return objs

	def source(directory: Path, name: str) -> Path:
		patched = OVERLAY_DIR / directory.relative_to(XP_ROOT) / name
		return patched if patched.is_file() else directory / name

	# 1. csrsrv.dll + csrsrv.lib
	csrsrv_dir = XP_ROOT / "base/subsys/csr/server"
	csrsrv_srcs = [source(csrsrv_dir, f) for f in CSRSRV_C_SRCS]
	csrsrv_objs = emit_compile_group(
		"csrsrv",
		csrsrv_srcs,
		["-D_CSRSRV_", "-D_NTDRIVER_"],
		[
			OVERLAY_DIR / "base/subsys/csr/server",
			csrsrv_dir,
			XP_ROOT / "base/subsys/csr/inc",
			XP_ROOT / "base/subsys/sm/inc",
		],
	)
	csrsrv_inputs = [*csrsrv_objs, str(smdll_lib), str(ntdll_lib), str(libcntpr_lib)]
	lines.append(
		f"build {ninja_esc(str(OUT_CSRSRV))} | {ninja_esc(str(OUT_CSRSRV_LIB))}: link_dll "
		f"{' '.join(ninja_esc(x) for x in csrsrv_inputs)} | {ninja_esc(str(defs['csrsrv']))}"
	)
	lines.append(f"  def_file = {ninja_esc(str(defs['csrsrv']))}")
	lines.append(f"  implib = {ninja_esc(str(OUT_CSRSRV_LIB))}")
	lines.append("  link_flags = /subsystem:native,5.01 /version:5.01 /base:0x4C400000 /noentry")
	lines.append(f"build csrsrv: phony {ninja_esc(str(OUT_CSRSRV))} {ninja_esc(str(OUT_CSRSRV_LIB))}")
	lines.append("")

	# 2. csrss.exe
	csrss_srcs = [
		source(XP_ROOT / "base/subsys/csr/csrss", "csrss.c"),
		XP_ROOT / "base/urtl/startup.c",
	]
	csrss_objs = emit_compile_group(
		"csrss",
		csrss_srcs,
		["-ffreestanding", "-D_CSRSRV_"],
		[
			OVERLAY_DIR / "base/subsys/csr/csrss",
			XP_ROOT / "base/subsys/csr/csrss",
			csrsrv_dir,
			XP_ROOT / "base/subsys/csr/inc",
		],
	)
	csrss_inputs = [*csrss_objs, str(OUT_CSRSRV_LIB), str(ntdll_lib), str(libcntpr_lib)]
	lines.append(
		f"build {ninja_esc(str(OUT_CSRSS))}: link_exe {' '.join(ninja_esc(x) for x in csrss_inputs)}"
	)
	lines.append(
		"  link_flags = /subsystem:native,5.01 /version:5.01 /base:0x4A680000 "
		"/entry:NtProcessStartup /stack:262144,12288"
	)
	lines.append(f"build csrss: phony {ninja_esc(str(OUT_CSRSS))}")
	lines.append("")

	# 3. basesrv.dll + basesrv.lib
	basesrv_dir = XP_ROOT / "base/win32/server"
	basesrv_srcs = [source(basesrv_dir, f) for f in BASESRV_C_SRCS] + [
		PPC_DIR / "basesrv_guid.c",
		PPC_DIR / "interlocked.c",
	]
	basesrv_objs = emit_compile_group(
		"basesrv",
		basesrv_srcs,
		[
			"-DNOWINBASEINTERLOCK",
			"-DRTL_DECLARE_STREAMS=1",
			"-DRTL_DECLARE_MEMORY_STREAM=1",
			'-DSYSTEM_COMPATIBLE_ASSEMBLY_NAME="Microsoft.Windows.SystemCompatible"',
			'-DLSYSTEM_COMPATIBLE_ASSEMBLY_NAME=L"Microsoft.Windows.SystemCompatible"',
			"-D_NTDRIVER_",
		],
		[
			OVERLAY_DIR / "base/win32/server",
			basesrv_dir,
			XP_ROOT / "base/win32/inc",
			XP_ROOT / "windows/core/w32inc",
		],
	)
	basesrv_inputs = [*basesrv_objs, str(OUT_CSRSRV_LIB), str(ntdll_lib), str(libcntpr_lib)]
	lines.append(
		f"build {ninja_esc(str(OUT_BASESRV))} | {ninja_esc(str(OUT_BASESRV_LIB))}: link_dll "
		f"{' '.join(ninja_esc(x) for x in basesrv_inputs)} | {ninja_esc(str(defs['basesrv']))}"
	)
	lines.append(f"  def_file = {ninja_esc(str(defs['basesrv']))}")
	lines.append(f"  implib = {ninja_esc(str(OUT_BASESRV_LIB))}")
	lines.append("  link_flags = /subsystem:native,5.01 /version:5.01 /base:0x4C580000 /noentry")
	lines.append(f"build basesrv: phony {ninja_esc(str(OUT_BASESRV))} {ninja_esc(str(OUT_BASESRV_LIB))}")
	lines.append("")

	# 4a. nlslib.lib (base/win32/winnls)
	winnls_dir = XP_ROOT / "base/win32/winnls"
	winnls_srcs = [source(winnls_dir, f) for f in WINNLS_C_SRCS]
	winnls_objs = emit_compile_group(
		"winnls",
		winnls_srcs,
		["-DUNICODE", "-D_KERNEL32_"],
		[
			OVERLAY_DIR / "base/win32/winnls",
			winnls_dir,
			XP_ROOT / "base/win32/inc",
		],
	)
	nlslib_path = rel_or_abs(LOCAL_LIB_DIR / "nlslib.lib")
	lines.append(f"build {ninja_esc(nlslib_path)}: lib {' '.join(ninja_esc(o) for o in winnls_objs)}")
	lines.append("")

	# 4b. conlibk.lib (windows/core/ntcon/client)
	ntcon_dir = XP_ROOT / "windows/core/ntcon/client"
	ntcon_srcs = [source(ntcon_dir, f) for f in NTCON_C_SRCS]
	ntcon_objs = emit_compile_group(
		"ntcon",
		ntcon_srcs,
		["-D_KERNEL32_", "-DFE_SB", "-DFE_IME"],
		[
			OVERLAY_DIR / "windows/core/ntcon/client",
			ntcon_dir,
			XP_ROOT / "windows/core/ntcon/inc",
			XP_ROOT / "windows/core/w32inc",
			XP_ROOT / "base/win32/inc",
		],
	)
	conlibk_path = rel_or_abs(LOCAL_LIB_DIR / "conlibk.lib")
	lines.append(f"build {ninja_esc(conlibk_path)}: lib {' '.join(ninja_esc(o) for o in ntcon_objs)}")
	lines.append("")

	# 4c. winlza.lib (base/win32/lz32/winlza)
	winlza_dir = XP_ROOT / "base/win32/lz32/winlza"
	winlza_srcs = [source(winlza_dir, f) for f in WINLZA_C_SRCS]
	winlza_objs = emit_compile_group(
		"winlza",
		winlza_srcs,
		["-DWIN32", "-DLZA_DLL", "-D_KERNEL32_"],
		[
			OVERLAY_DIR / "base/win32/lz32/winlza",
			winlza_dir,
			XP_ROOT / "base/win32/lz32",
			SRC_DIR / "public/sdk/inc/crt",
		],
	)
	winlza_path = rel_or_abs(LOCAL_LIB_DIR / "winlza.lib")
	lines.append(f"build {ninja_esc(winlza_path)}: lib {' '.join(ninja_esc(o) for o in winlza_objs)}")
	lines.append("")

	# 4d. kernel32.dll + kernel32.lib + kernl32p.lib
	client_dir = XP_ROOT / "base/win32/client"
	client_srcs = [source(client_dir, f) for f in KERNEL32_CLIENT_SRCS] + [
		PPC_DIR / "context.c",
		PPC_DIR / "thunk.s",
		PPC_DIR / "interlocked.c",
		PPC_DIR / "dload.c",
	]
	client_objs = emit_compile_group(
		"kernel32",
		client_srcs,
		["-D_KERNEL32_", "-DFE_SB", "-DFE_IME"],
		[
			OVERLAY_DIR / "base/win32/client",
			client_dir,
			XP_ROOT / "base/win32/inc",
			XP_ROOT / "base/win32/lz32/winlza",
			XP_ROOT / "windows/core/w32inc",
		],
		asm_extra_incs=[SRC_DIR / "base/ntos/ke/ppc"],
	)
	kernel32_inputs = [
		*client_objs,
		conlibk_path,
		nlslib_path,
		winlza_path,
		str(ntdll_lib),
		str(libcntpr_lib),
	]
	lines.append(
		f"build {ninja_esc(str(OUT_KERNEL32))} | {ninja_esc(str(OUT_KERNEL32_LIB))}: link_dll "
		f"{' '.join(ninja_esc(x) for x in kernel32_inputs)} | {ninja_esc(str(defs['kernel32']))}"
	)
	lines.append(f"  def_file = {ninja_esc(str(defs['kernel32']))}")
	lines.append(f"  implib = {ninja_esc(str(OUT_KERNEL32_LIB))}")
	lines.append(
		"  link_flags = /subsystem:console,5.01 /version:5.01 /base:0x77E60000 /entry:BaseDllInitialize"
	)
	lines.append(f"build {ninja_esc(str(OUT_KERNL32P_LIB))}: implib {ninja_esc(str(defs['kernl32p']))}")
	lines.append(
		f"build kernel32: phony {ninja_esc(str(OUT_KERNEL32))} "
		f"{ninja_esc(str(OUT_KERNEL32_LIB))} {ninja_esc(str(OUT_KERNL32P_LIB))}"
	)
	lines.append("")

	# 5. win32probe.exe
	probe_objs = emit_compile_group(
		"win32probe",
		[LOCAL_SRC_DIR / "win32probe.c"],
		[],
		[],
	)
	probe_inputs = [*probe_objs, str(OUT_KERNEL32_LIB), str(ntdll_lib)]
	lines.append(
		f"build {ninja_esc(str(OUT_WIN32PROBE))}: link_exe {' '.join(ninja_esc(x) for x in probe_inputs)}"
	)
	lines.append(
		"  link_flags = /subsystem:windows,5.01 /version:5.01 /base:0x01000000 /entry:Win32ProbeStartup"
	)
	lines.append(f"build win32probe: phony {ninja_esc(str(OUT_WIN32PROBE))}")
	lines.append("")

	lines.append("build all: phony csrsrv csrss basesrv kernel32 win32probe")
	lines.append("default all")

	ninja_path = WIN32_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(lines) + "\n")
	return ninja_path


def parse_pe_info(pe_path: Path) -> dict:
	res = run_cmd([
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

	code_va = toc_va = 0
	if entry_rva != 0:
		sec_off = opt_off + opt_size
		for i in range(num_sections):
			s_off = sec_off + i * 40
			vsize, vrva, rsize, rptr = struct.unpack_from("<IIII", blob, s_off + 8)
			if vrva <= entry_rva < vrva + max(vsize, rsize):
				file_off = rptr + (entry_rva - vrva)
				code_va, toc_va = struct.unpack_from("<II", blob, file_off)
				break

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
			sym = s.split()[1]
			imports[cur_dll].append(sym)

	exports: dict[str, str | None] = {}
	in_export = False
	exp_name: str | None = None
	exp_fwd: str | None = None
	for line in text.splitlines():
		s = line.strip()
		if s == "Export {":
			in_export = True
			exp_name = None
			exp_fwd = None
			continue
		if in_export and s == "}":
			if exp_name is not None:
				exports[exp_name] = exp_fwd
			in_export = False
			continue
		if in_export and s.startswith("Name:"):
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
		"code_va": code_va,
		"toc_va": toc_va,
		"imports": imports,
		"exports": exports,
	}


def verify_outputs() -> None:
	ntdll_info = parse_pe_info(OUT_DIR / "ntdll.dll")
	csrsrv_info = parse_pe_info(OUT_CSRSRV)
	csrss_info = parse_pe_info(OUT_CSRSS)
	basesrv_info = parse_pe_info(OUT_BASESRV)
	kernel32_info = parse_pe_info(OUT_KERNEL32)
	probe_info = parse_pe_info(OUT_WIN32PROBE)

	dll_exports = {
		"ntdll.dll": set(ntdll_info["exports"].keys()),
		"csrsrv.dll": set(csrsrv_info["exports"].keys()),
		"basesrv.dll": set(basesrv_info["exports"].keys()),
		"kernel32.dll": set(kernel32_info["exports"].keys()),
	}

	checks = [
		(csrsrv_info, False, {"ntdll.dll"}),
		(csrss_info, True, {"csrsrv.dll", "ntdll.dll"}),
		(basesrv_info, False, {"csrsrv.dll", "ntdll.dll"}),
		(kernel32_info, True, {"ntdll.dll"}),
		(probe_info, True, {"kernel32.dll", "ntdll.dll"}),
	]

	for info, expect_entry, allowed_dlls in checks:
		name = info["path"].name
		if info["machine"] != 0x01F0:
			raise RuntimeError(f"{name}: expected machine 0x01F0, got {info['machine']:#x}")
		if expect_entry:
			if info["entry_rva"] == 0:
				raise RuntimeError(f"{name}: expected non-zero AddressOfEntryPoint")
			base = info["image_base"]
			limit = base + info["size_of_image"]
			# PPC PE/COFF biases TOC (r2) by +0x8000 from the start of .toc.
			if not (base <= info["code_va"] < limit and base <= info["toc_va"] < limit + 0x8000):
				raise RuntimeError(
					f"{name}: invalid PPC entry descriptor code={info['code_va']:#x} toc={info['toc_va']:#x}"
				)
		else:
			if info["entry_rva"] != 0:
				raise RuntimeError(f"{name}: expected /noentry (0), got {info['entry_rva']:#x}")

		imp_dlls = set(info["imports"].keys())
		unexpected = imp_dlls - allowed_dlls
		if unexpected:
			raise RuntimeError(f"{name}: unexpected imported DLLs: {sorted(unexpected)}")
		for dll, syms in info["imports"].items():
			missing = [s for s in syms if s not in dll_exports[dll]]
			if missing:
				raise RuntimeError(f"{name}: missing imports from {dll}: {missing[:10]}")

		fwd_count = 0
		for exp_name, fwd in info["exports"].items():
			if fwd and "." in fwd:
				fwd_count += 1
				f_dll, f_sym = fwd.split(".", 1)
				f_dll_key = f"{f_dll.lower()}.dll"
				if f_dll_key not in dll_exports or f_sym not in dll_exports[f_dll_key]:
					raise RuntimeError(f"{name}: broken forwarder {exp_name} -> {fwd}")

		imp_summary = ", ".join(f"{d}({len(syms)})" for d, syms in sorted(info["imports"].items()))
		fwd_note = f" ({fwd_count} forwarded)" if fwd_count else ""
		print(
			f"[verify] OK {name}: {info['size']:,} B, base=0x{info['image_base']:08X} "
			f"(size=0x{info['size_of_image']:X}), exports={len(info['exports'])}{fwd_note}, "
			f"imports=[{imp_summary}]"
		)

	# Verify kernel32.dll does not overlap ntdll.dll at 0x77F50000.
	k32_end = kernel32_info["image_base"] + kernel32_info["size_of_image"]
	ntdll_base = ntdll_info["image_base"]
	if k32_end > ntdll_base:
		print(
			f"[verify] WARNING: kernel32.dll end 0x{k32_end:08X} overlaps ntdll.dll base 0x{ntdll_base:08X}",
			file=sys.stderr,
		)

	# Verify kernl32p.lib exposes private exports missing from public kernel32.lib.
	k32p_nm = run_cmd([str(LLVM_NM), "--defined-only", str(OUT_KERNL32P_LIB)]).stdout
	for priv in ("CreateProcessInternalW", "OpenConsoleW", "DelayLoadFailureHook"):
		if f"__imp_{priv}" not in k32p_nm:
			raise RuntimeError(f"kernl32p.lib missing private import stub for {priv}")
	print(
		f"[verify] OK kernl32p.lib: {OUT_KERNL32P_LIB.stat().st_size:,} B "
		f"(kernel32.lib: {OUT_KERNEL32_LIB.stat().st_size:,} B)"
	)


def main() -> int:
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC Win32 base binaries")
	parser.add_argument("--clean", action="store_true", help="Clean win32/obj, lib, gen, overlay")
	parser.add_argument("-k", type=int, default=0, help="Ninja keep-going limit (0 = unlimited)")
	parser.add_argument("targets", nargs="*", help="Optional Ninja targets (default: all)")
	args = parser.parse_args()

	if args.clean:
		for d in (OBJ_DIR, LOCAL_LIB_DIR, GEN_DIR):
			if d.exists():
				shutil.rmtree(d)

	for req in (LIB_DIR / "ntdll.lib", LIB_DIR / "smdll.lib", LIB_DIR / "libcntpr.lib", GEN_KERNEL_DIR / "inc/ksppc.h"):
		if not req.exists():
			print(f"[win32] missing prerequisite: {req}", file=sys.stderr)
			return 1

	generate_overlays(clean=args.clean)
	defs = generate_defs()
	write_ninja(defs)

	ninja_cmd = ["ninja", "-C", str(WIN32_DIR), "-k", str(args.k), *args.targets]
	rc = subprocess.run(ninja_cmd).returncode
	if rc != 0:
		return rc

	if not args.targets or "all" in args.targets:
		verify_outputs()
	return 0


if __name__ == "__main__":
	sys.exit(main())
