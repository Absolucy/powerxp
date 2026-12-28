#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Wine/ReactOS usp10.dll on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ie_common import (
	stage_support,
	BASE_DEFINES,
	CLANG,
	COMMON_WARNINGS,
	IE_DIR,
	LIB_DIR,
	LLD_LINK,
	OUT_DIR,
	XP_ROOT,
	compile_rc,
	esc,
	qflags,
	standard_sdk_includes,
	verify_imports,
	write_if_changed,
)

MOD_DIR = IE_DIR / "usp10"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = GEN_DIR / "inc"

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
USP10_SRC = REACTOS_ROOT / "dll/win32/usp10"
REACTOS_WINE_INC = REACTOS_ROOT / "sdk/include/wine"
REACTOS_PSDK_INC = REACTOS_ROOT / "sdk/include/psdk"

USP10_SOURCES = [
	"bidi.c",
	"bracket.c",
	"breaking.c",
	"direction.c",
	"indic.c",
	"indicsyllable.c",
	"linebreak.c",
	"mirror.c",
	"opentype.c",
	"shape.c",
	"shaping.c",
	"usp10.c",
]

def stage_shims() -> None:
	stage_support("usp10", GEN_DIR)
	wine_dir = INC_DIR / "wine"
	write_if_changed(wine_dir / "list.h", f'#include "{REACTOS_WINE_INC / "list.h"}"\n')
	write_if_changed(INC_DIR / "usp10.h", f'#include "{REACTOS_ROOT / "sdk/include/vcruntime/sal.h"}"\n#include "{REACTOS_PSDK_INC / "usp10.h"}"\n')


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	stage_shims()

	cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2", "-ffunction-sections", "-fdata-sections",
		"-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-fms-extensions", "-fms-compatibility",
		"-std=gnu99", "-fasync-exceptions",
		*BASE_DEFINES,
		"-D__REACTOS__=1",
		"-include", str(INC_DIR / "usp10_compat.h"),
		f"-I{INC_DIR}",
		f"-I{USP10_SRC}",
		*standard_sdk_includes(),
		*COMMON_WARNINGS,
		"-Wno-incompatible-library-redeclaration",
	]

	ninja = [
		f"cc = {CLANG}",
		f"cflags = {qflags(cflags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
	]

	objs: list[Path] = []
	all_sources: list[Path] = [
		*(USP10_SRC / s for s in USP10_SOURCES),
		GEN_DIR / "usp10_extra.c",
	]
	for src in all_sources:
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "usp10.res"
	if not res_out.exists() or res_out.stat().st_mtime < (GEN_DIR / "usp10_rsrc.rc").stat().st_mtime:
		compile_rc(
			GEN_DIR / "usp10_rsrc.rc",
			res_out,
			[
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501"],
		)

	out_dll = OUT_DIR / "usp10.dll"
	out_lib = LIB_DIR / "usp10.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73600000", "/entry:DllMain",
		f"/def:{GEN_DIR / 'usp10.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] usp10.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in usp10.dll: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
