#!/usr/bin/env python3
"""Ninja-driven Clang/LLVM builder for XP SP1 PowerPC video stack (macfb/framebuf + r128mp/r128disp)."""

from __future__ import annotations

import argparse
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import stage_component

VIDEO_DIR = Path(__file__).resolve().parent
HARNESS_DIR = VIDEO_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
MACINTOSH_DIR = Path("/home/lucy/Code/random-bs/maciNTosh")
MACINTOSH_INC = MACINTOSH_DIR / "inc"
R128DRV_SRC = MACINTOSH_DIR / "r128drv/source"
R128_GAMMA_PY = MACINTOSH_DIR / "r128disp/gamma.py"
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"
DRV_INC = HARNESS_DIR / "drivers/inc"
OBJ_DIR = VIDEO_DIR / "obj"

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

FRAMEBUF_SRCS = [
	"macfb_disp.c",
]

R128DISP_SRCS = [
	VIDEO_DIR / "r128disp/enable.c",
	VIDEO_DIR / "r128disp/heap.c",
	VIDEO_DIR / "r128disp/draw.c",
	VIDEO_DIR / "r128disp/accel.c",
	VIDEO_DIR / "r128disp/accel3d.c",
	VIDEO_DIR / "r128disp/ddraw.c",
	VIDEO_DIR / "r128disp/d3d.c",
	VIDEO_DIR / "r128disp/pointer.c",
]

R128_CCE_FW_ZST = Path("/usr/lib/firmware/r128/r128_cce.bin.zst")
R128_CCE_FW_RAW = Path("/usr/lib/firmware/r128/r128_cce.bin")


def ninja_esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def ninja_flags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def ensure_gamma_header() -> Path:
	gamma_h = OBJ_DIR / "r128disp/gamma.h"
	gamma_h.parent.mkdir(parents=True, exist_ok=True)
	if not gamma_h.exists() or gamma_h.stat().st_mtime < R128_GAMMA_PY.stat().st_mtime:
		out = subprocess.check_output([sys.executable, str(R128_GAMMA_PY)], text=True)
		gamma_h.write_text(out)
	return gamma_h


def ensure_cce_ucode_header() -> Path:
	import struct

	ucode_h = OBJ_DIR / "r128mp/r128_cce_ucode.h"
	ucode_h.parent.mkdir(parents=True, exist_ok=True)
	if ucode_h.exists():
		return ucode_h
	if R128_CCE_FW_ZST.exists():
		blob = subprocess.check_output(["zstd", "-dc", str(R128_CCE_FW_ZST)])
	elif R128_CCE_FW_RAW.exists():
		blob = R128_CCE_FW_RAW.read_bytes()
	else:
		raise FileNotFoundError("Missing /usr/lib/firmware/r128/r128_cce.bin[.zst]")
	if len(blob) != 256 * 8:
		raise RuntimeError(f"Unexpected r128_cce.bin size: {len(blob)}")
	words = struct.unpack(">512I", blob)
	lines = [
		"// Generated from /usr/lib/firmware/r128/r128_cce.bin (256 x 64-bit DATAH/DATAL pairs).",
		"#pragma once",
		"#define R128_CCE_UCODE_ENTRIES 256u",
		"static const ULONG s_R128CceUcode[512] = {",
	]
	for i in range(0, 512, 8):
		chunk = ", ".join(f"0x{w:08X}u" for w in words[i : i + 8])
		lines.append(f"\t{chunk},")
	lines.append("};")
	ucode_h.write_text("\n".join(lines) + "\n")
	return ucode_h


def write_ninja(build_display_dlls: bool, build_test_exe: bool, gamma_h: Path, ucode_h: Path) -> Path:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)

	headers = stage_component(HARNESS_DIR, XP_ROOT, "driver-headers")
	base_incs = [
		headers / "public/ddk/inc",
		headers / "public/ifskit/inc",
		DRV_INC,
		GEN_DIR / "inc",
		HARNESS_DIR / "hal_mac99",
		MACINTOSH_INC,
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/ddk/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/halkit/inc",
	]
	inc_flags = [f"-I{d}" for d in base_incs]
	r128mp_inc_flags = [f"-I{VIDEO_DIR}", f"-I{ucode_h.parent}", f"-I{R128DRV_SRC}"] + inc_flags
	r128disp_inc_flags = [
		f"-I{VIDEO_DIR}",
		f"-I{VIDEO_DIR / 'r128disp'}",
		f"-I{gamma_h.parent}",
		f"-I{R128DRV_SRC}",
	] + inc_flags + [
		f"-I{XP_ROOT / 'public/oak/inc'}",
		f"-I{XP_ROOT / 'public/ddk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
	]

	macfb_cflags = COMMON_C_FLAGS + ["-D_NTDRIVER_=1"] + inc_flags
	r128mp_cflags = COMMON_C_FLAGS + ["-D_NTDRIVER_=1"] + r128mp_inc_flags
	fb_cflags = COMMON_C_FLAGS + ["-D_NTDRIVER_=1"] + inc_flags
	r128disp_cflags = COMMON_C_FLAGS + ["-D_NTDRIVER_=1", "-DDIRECT3D_VERSION=0x0800"] + r128disp_inc_flags

	sys_link = [
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/entry:DriverEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
	]
	fb_link = [
		"/machine:ppc",
		"/nodefaultlib",
		"/dll",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/entry:DrvEnableDriver",
		"/base:0xBFA00000",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/export:DrvEnableDriver",
	]
	r128disp_link = [
		"/machine:ppc",
		"/nodefaultlib",
		"/dll",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/entry:DrvEnableDriver",
		"/base:0xBFA20000",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/export:DrvEnableDriver",
	]
	test_cflags = COMMON_C_FLAGS + [
		f"-I{SRC_DIR / 'public/sdk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'public/sdk/inc/crt'}",
	]
	test_link = [
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:console,5.01",
		"/version:5.01",
		"/entry:mainCRTStartup",
		"/stack:1048576,1048576",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
	]

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"lld_link = {LLD_LINK}",
		f"macfb_cflags = {ninja_flags(macfb_cflags)}",
		f"r128mp_cflags = {ninja_flags(r128mp_cflags)}",
		f"fb_cflags = {ninja_flags(fb_cflags)}",
		f"r128disp_cflags = {ninja_flags(r128disp_cflags)}",
		f"sys_lflags = {ninja_flags(sys_link)}",
		f"fb_lflags = {ninja_flags(fb_link)}",
		f"r128disp_lflags = {ninja_flags(r128disp_link)}",
		f"test_cflags = {ninja_flags(test_cflags)}",
		f"test_lflags = {ninja_flags(test_link)}",
		"",
		"rule cc",
		"  command = $clang $cflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule link",
		"  command = $lld_link $lflags /out:$out $in $libs",
		"  description = LINK $out",
		"",
	]

	sys_libs = f"{ninja_esc(str(LIB_DIR / 'ntoskrnl.lib'))} {ninja_esc(str(LIB_DIR / 'hal.lib'))} {ninja_esc(str(LIB_DIR / 'libcntpr.lib'))}"

	macfb_obj = OBJ_DIR / "macfb/macfb.obj"
	macfb_obj.parent.mkdir(parents=True, exist_ok=True)
	macfb_out = OUT_DIR / "macfb.sys"

	r128mp_obj = OBJ_DIR / "r128mp/r128mp.obj"
	r128mp_obj.parent.mkdir(parents=True, exist_ok=True)
	r128mp_out = OUT_DIR / "r128mp.sys"

	lines += [
		f"build {ninja_esc(str(macfb_obj))}: cc {ninja_esc(str(VIDEO_DIR / 'macfb.c'))}",
		"  cflags = $macfb_cflags",
		f"build {ninja_esc(str(macfb_out))}: link {ninja_esc(str(macfb_obj))} | {sys_libs}",
		"  lflags = $sys_lflags",
		f"  libs = {sys_libs}",
		"",
		f"build {ninja_esc(str(r128mp_obj))}: cc {ninja_esc(str(VIDEO_DIR / 'r128mp.c'))} | {ninja_esc(str(ucode_h))}",
		"  cflags = $r128mp_cflags",
		f"build {ninja_esc(str(r128mp_out))}: link {ninja_esc(str(r128mp_obj))} | {sys_libs}",
		"  lflags = $sys_lflags",
		f"  libs = {sys_libs}",
		"",
	]

	defaults = [ninja_esc(str(macfb_out)), ninja_esc(str(r128mp_out))]

	if build_display_dlls:
		disp_libs = f"{ninja_esc(str(LIB_DIR / 'win32k.lib'))} {ninja_esc(str(LIB_DIR / 'libcntpr.lib'))}"

		fb_objs: list[str] = []
		(OBJ_DIR / "framebuf").mkdir(parents=True, exist_ok=True)
		for fname in FRAMEBUF_SRCS:
			obj = OBJ_DIR / "framebuf" / f"{Path(fname).stem}.obj"
			fb_objs.append(ninja_esc(str(obj)))
			lines += [
				f"build {ninja_esc(str(obj))}: cc {ninja_esc(str(VIDEO_DIR / fname))}",
				"  cflags = $fb_cflags",
			]
		fb_out = OUT_DIR / "framebuf.dll"
		lines += [
			f"build {ninja_esc(str(fb_out))}: link {' '.join(fb_objs)} | {disp_libs}",
			"  lflags = $fb_lflags",
			f"  libs = {disp_libs}",
			"",
		]
		defaults.append(ninja_esc(str(fb_out)))

		r128_objs: list[str] = []
		(OBJ_DIR / "r128disp").mkdir(parents=True, exist_ok=True)
		for src in R128DISP_SRCS:
			obj = OBJ_DIR / "r128disp" / f"{src.stem}.obj"
			r128_objs.append(ninja_esc(str(obj)))
			implicit = f" | {ninja_esc(str(gamma_h))}" if src.name == "enable.c" else ""
			lines += [
				f"build {ninja_esc(str(obj))}: cc {ninja_esc(str(src))}{implicit}",
				"  cflags = $r128disp_cflags",
			]
		r128_out = OUT_DIR / "r128disp.dll"
		lines += [
			f"build {ninja_esc(str(r128_out))}: link {' '.join(r128_objs)} | {disp_libs}",
			"  lflags = $r128disp_lflags",
			f"  libs = {disp_libs}",
			"",
		]
		defaults.append(ninja_esc(str(r128_out)))

	if build_test_exe:
		test_obj = OBJ_DIR / "r128test/r128test.obj"
		test_obj.parent.mkdir(parents=True, exist_ok=True)
		test_out = OUT_DIR / "r128test.exe"
		test_libs = " ".join(
			ninja_esc(str(LIB_DIR / name))
			for name in ("gdi32.lib", "user32.lib", "msimg32.lib", "kernel32.lib", "ntdll.lib", "msvcrt.lib", "libcntpr.lib")
		)
		lines += [
			f"build {ninja_esc(str(test_obj))}: cc {ninja_esc(str(VIDEO_DIR / 'r128test.c'))}",
			"  cflags = $test_cflags",
			f"build {ninja_esc(str(test_out))}: link {ninja_esc(str(test_obj))} | {test_libs}",
			"  lflags = $test_lflags",
			f"  libs = {test_libs}",
			"",
		]
		defaults.append(ninja_esc(str(test_out)))

	lines.append(f"default {' '.join(defaults)}")
	ninja_path = VIDEO_DIR / "build.ninja"
	ninja_path.write_text("\n".join(lines) + "\n")
	return ninja_path


def main() -> int:
	ap = argparse.ArgumentParser(description="Build XP SP1 PowerPC video stack (macfb/framebuf + r128mp/r128disp)")
	ap.add_argument("--clean", action="store_true")
	args = ap.parse_args()

	if args.clean and OBJ_DIR.exists():
		shutil.rmtree(OBJ_DIR)

	gamma_h = ensure_gamma_header()
	ucode_h = ensure_cce_ucode_header()
	has_win32k_lib = (LIB_DIR / "win32k.lib").exists()
	has_test_libs = all((LIB_DIR / n).exists() for n in ("gdi32.lib", "user32.lib", "msimg32.lib", "kernel32.lib"))
	write_ninja(build_display_dlls=has_win32k_lib, build_test_exe=has_test_libs, gamma_h=gamma_h, ucode_h=ucode_h)
	rc = subprocess.run(["ninja", "-C", str(VIDEO_DIR)]).returncode
	if rc != 0:
		return rc

	targets = [OUT_DIR / "macfb.sys", OUT_DIR / "r128mp.sys"]
	if has_win32k_lib:
		targets += [OUT_DIR / "framebuf.dll", OUT_DIR / "r128disp.dll"]
	else:
		print("[video] note: out/lib/win32k.lib not built yet; skipping framebuf.dll and r128disp.dll for now")
	if has_test_libs:
		targets.append(OUT_DIR / "r128test.exe")

	for t in targets:
		info = subprocess.check_output([str(LLVM_READOBJ), "--file-headers", "--coff-imports", str(t)], text=True)
		if "Machine: IMAGE_FILE_MACHINE_POWERPC" not in info:
			raise RuntimeError(f"{t} is not PowerPC PE!")
		print(f"[video] OK {t} ({t.stat().st_size:,} bytes)")
	return 0


if __name__ == "__main__":
	sys.exit(main())
