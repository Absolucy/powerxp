#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC comdlg32.dll."""

from __future__ import annotations

import argparse
import os
import shlex
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import publish, stage_component

CD_DIR = Path(__file__).resolve().parent
BUILD_ROOT = CD_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
OBJ_DIR = CD_DIR / "obj"
GEN_LOCAL_DIR = CD_DIR / "gen"
INC_DIR = CD_DIR / "inc"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
CD_SRC = XP_ROOT / "shell/comdlg32"
SHELL_INC = XP_ROOT / "shell/inc"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_DLL = OUT_DIR / "comdlg32.dll"
OUT_IMP = LIB_DIR / "comdlg32.lib"

C_SOURCES = [
	"color.c",
	"color2.c",
	"data.c",
	"dlgs.c",
	"fileopen.c",
	"find.c",
	"font.c",
	"init.c",
	"parse.c",
	"prnsetup.c",
	"debug.c",
]

BASE_FLAGS = [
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
	"-D_WIN32",
	"-DWIN32",
	"-DNT",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-D_MT",
	"-D_DLL",
	"-DUNICODE",
	"-D_UNICODE",
	"-DLANGUAGE_C",
	"-D_WIN32_IE=0x0600",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DUSE_MIRRORING",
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
	"-Wno-parentheses",
	"-Wno-pointer-sign",
	"-Wno-unsequenced",
	"-Wno-macro-redefined",
	"-Wno-writable-strings",
	"-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations",
	"-Wno-switch",
	"-Wno-extra-tokens",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def preprocess_def(src: Path, dst: Path) -> None:
	cmd = [str(CLANG), "-E", "-P", "-x", "c", "-DWINNT=1", str(src)]
	r = subprocess.run(cmd, capture_output=True, text=True, check=True)
	lines = []
	for line in r.stdout.splitlines():
		s = line.strip()
		if not s or s.startswith(";"):
			continue
		lines.append(line)
	dst.write_text("\n".join(lines) + "\n")


def stage_generated() -> tuple[Path, Path]:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	def_out = GEN_LOCAL_DIR / "comdlg32.def"
	preprocess_def(CD_SRC / "comdlg32.def", def_out)
	stage = stage_component(BUILD_ROOT, XP_ROOT, "comdlg32")
	for name in ("fileopen.dlg", "color.dlg"):
		publish(stage / "public/sdk/inc" / name, INC_DIR / name)

	return def_out, stage / "shell/comdlg32"


def resolve_src(patched: Path, name: str) -> Path:
	p = patched / name
	if p.exists():
		return p
	return CD_SRC / name


def build(jobs: int, keep_going: int) -> int:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	def_out, patched = stage_generated()

	incs = [
		INC_DIR,
		GEN_LOCAL_DIR,
		CD_SRC,
		SHELL_INC,
		SHELL_INC / "stubs",
		CRT_INC_DIR,
		MSVCRT_GEN_INC,
		GEN_DIR / "inc",
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/printscan/inc",
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "public/internal/base/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "base/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
	]
	cflags = BASE_FLAGS + [f"-I{d}" for d in incs]

	rc_flags = [
		"/nologo",
		"/c1252",
		"/DWIN32",
		"/DWINNT=1",
		"/DUNICODE",
		"/D_UNICODE",
		f"/I{INC_DIR}",
		f"/I{GEN_LOCAL_DIR}",
		f"/I{CD_SRC}",
		f"/I{SHELL_INC}",
		f"/I{XP_ROOT / 'public/internal/shell/inc'}",
		f"/I{XP_ROOT / 'public/internal/windows/inc'}",
		f"/I{XP_ROOT / 'public/internal/printscan/inc'}",
		f"/I{XP_ROOT / 'public/internal/net/inc'}",
		f"/I{SRC_DIR / 'public/sdk/inc'}",
		f"/I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"/I{XP_ROOT / 'public/sdk/inc'}",
		f"/I{XP_ROOT / 'public/sdk/inc/crt'}",
	]

	link_libs = [
		LIB_DIR / "comctlp.lib",
		LIB_DIR / "comctl32.lib",
		LIB_DIR / "user32p.lib",
		LIB_DIR / "user32.lib",
		LIB_DIR / "gdi32.lib",
		LIB_DIR / "advapi32.lib",
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "ntdll.lib",
		LIB_DIR / "msvcrt.lib",
	]

	lflags = [
		"/machine:ppc",
		"/dll",
		"/nodefaultlib",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/base:0x763B0000",
		"/entry:_DllMainCRTStartup",
		f"/def:{def_out}",
		f"/implib:{OUT_IMP}",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/opt:ref",
		"/opt:noicf",
	]

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"lld_link = {LLD_LINK}",
		f"llvm_rc = {LLVM_RC}",
		f"cflags = {qflags(cflags)}",
		f"rcflags = {qflags(rc_flags)}",
		f"lflags = {qflags(lflags)}",
		"",
		"rule cc",
		"  command = $clang $cflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule rc",
		"  command = $llvm_rc $rcflags /fo $out $in",
		"  description = RC $out",
		"",
		"rule link_dll",
		"  command = $lld_link $lflags /out:$out @$rsp",
		"  rspfile = $rsp",
		"  rspfile_content = $in_newline $libs",
		"  description = LINK $out",
		"",
	]

	objs: list[Path] = []
	for name in C_SOURCES:
		src = resolve_src(patched, name)
		obj = OBJ_DIR / (Path(name).stem + ".obj")
		lines.append(f"build {esc(str(obj))}: cc {esc(str(src))}")
		objs.append(obj)

	stubs_dir = CD_DIR / "stubs"
	if stubs_dir.exists():
		for src in sorted(stubs_dir.glob("*.c")):
			obj = OBJ_DIR / (src.stem + ".obj")
			lines.append(f"build {esc(str(obj))}: cc {esc(str(src))}")
			objs.append(obj)

	res = OBJ_DIR / "comdlg32.res"
	lines.append(f"build {esc(str(res))}: rc {esc(str(CD_SRC / 'comdlg32.rc'))} | {esc(str(INC_DIR / 'color.dlg'))} {esc(str(INC_DIR / 'fileopen.dlg'))}")
	objs.append(res)

	in_str = " ".join(esc(str(o)) for o in objs)
	libs_str = " ".join(esc(str(l)) for l in link_libs)
	lines.append(
		f"build {esc(str(OUT_DLL))} | {esc(str(OUT_IMP))}: link_dll {in_str} | {esc(str(def_out))} {libs_str}"
	)
	lines.append(f"  rsp = {OBJ_DIR / 'comdlg32.rsp'}")
	lines.append(f"  libs = {libs_str}")
	lines.append(f"default {esc(str(OUT_DLL))}")

	(CD_DIR / "build.ninja").write_text("\n".join(lines) + "\n")

	cmd = ["ninja", "-C", str(CD_DIR)]
	if jobs > 0:
		cmd += ["-j", str(jobs)]
	if keep_going > 0:
		cmd += ["-k", str(keep_going)]
	rc = subprocess.run(cmd).returncode
	if rc == 0:
		print(f"[comdlg32] OK {OUT_DLL} ({OUT_DLL.stat().st_size:,} B)")
	return rc


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("-k", "--keep-going", type=int, default=0)
	args = ap.parse_args()
	return build(args.jobs, args.keep_going)


if __name__ == "__main__":
	sys.exit(main())
