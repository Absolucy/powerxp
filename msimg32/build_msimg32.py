#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC msimg32.dll."""

from __future__ import annotations

import shlex
import subprocess
import sys
from pathlib import Path

MOD_DIR = Path(__file__).resolve().parent
BUILD_ROOT = MOD_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"
OBJ_DIR = MOD_DIR / "obj"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
LLD_LINK = LLVM_BIN / "lld-link"

OUT_DLL = OUT_DIR / "msimg32.dll"
OUT_IMP = LIB_DIR / "msimg32.lib"


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def main() -> int:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

	cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-std=gnu89", "-O2",
		"-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-D_WIN32", "-DWIN32", "-DNT", "-DWINNT=1",
		"-DPPC=1", "-D_PPC_=1", "-D_M_PPC=1",
		"-DUNICODE", "-D_UNICODE", "-DLANGUAGE_C",
		"-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501",
		"-D__stdcall=", "-D__cdecl=", "-D__fastcall=",
		"-Wno-pragma-pack", "-Wno-ignored-attributes", "-Wno-unknown-pragmas",
		"-Wno-macro-redefined", "-Wno-inconsistent-dllimport",
		"-I", str(GEN_DIR),
		"-I", str(SRC_DIR / "public/sdk/inc"),
		"-I", str(XP_ROOT / "public/sdk/inc"),
		"-I", str(XP_ROOT / "public/sdk/inc/crt"),
	]

	def_path = XP_ROOT / "windows/core/ntgdi/image/msimg32.def"
	src_path = MOD_DIR / "msimg32.c"
	obj_path = OBJ_DIR / "msimg32.obj"

	link_flags = [
		"-MACHINE:PPC",
		"-DLL",
		"-NODEFAULTLIB",
		"-SUBSYSTEM:WINDOWS,5.01",
		"-OSVERSION:5.01",
		"-BASE:0x76380000",
		"-ENTRY:DllInitialize",
		f"-DEF:{def_path}",
		f"-IMPLIB:{OUT_IMP}",
		f"-OUT:{OUT_DLL}",
		str(obj_path),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "gdi32p.lib"),
	]

	ninja_text = "\n".join([
		"ninja_required_version = 1.5",
		"",
		"rule cc",
		f"  command = {shlex.quote(str(CLANG))} {qflags(cflags)} -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $in",
		"",
		"rule link",
		f"  command = {shlex.quote(str(LLD_LINK))} {qflags(link_flags)}",
		"  description = LINK msimg32.dll",
		"",
		f"build {esc(str(obj_path))}: cc {esc(str(src_path))}",
		f"build {esc(str(OUT_DLL))} | {esc(str(OUT_IMP))}: link {esc(str(obj_path))} {esc(str(def_path))}",
		f"default {esc(str(OUT_DLL))}",
		"",
	])

	ninja_file = MOD_DIR / "build.ninja"
	ninja_file.write_text(ninja_text)
	subprocess.run(["ninja", "-f", str(ninja_file)], check=True)
	print(f"[msimg32] built {OUT_DLL} ({OUT_DLL.stat().st_size} bytes)")
	return 0


if __name__ == "__main__":
	sys.exit(main())
