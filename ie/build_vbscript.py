#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Wine/ReactOS vbscript.dll on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ie_common import (
	stage_support,
	publish,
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

MOD_DIR = IE_DIR / "vbscript"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = GEN_DIR / "inc"

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
VBSCRIPT_SRC = REACTOS_ROOT / "dll/win32/vbscript"
REACTOS_WINE_INC = REACTOS_ROOT / "sdk/include/wine"
REACTOS_PSDK_INC = REACTOS_ROOT / "sdk/include/psdk"
REACTOS_DXSDK_INC = REACTOS_ROOT / "sdk/include/dxsdk"

VBSCRIPT_SOURCES = [
	"compile.c",
	"global.c",
	"guid.c",
	"interp.c",
	"lex.c",
	"regexp.c",
	"utils.c",
	"vbdisp.c",
	"vbregexp.c",
	"vbscript.c",
	"vbscript_main.c",
]

def stage_shims() -> None:
	sources = stage_support("vbscript", GEN_DIR)
	wine_dir = INC_DIR / "wine"
	write_if_changed(wine_dir / "list.h", f'#include "{REACTOS_WINE_INC / "list.h"}"\n')
	write_if_changed(wine_dir / "rbtree.h", f'#include "{REACTOS_WINE_INC / "rbtree.h"}"\n')
	write_if_changed(INC_DIR / "oleauto.h", f'#include "{REACTOS_ROOT / "sdk/include/vcruntime/sal.h"}"\n#include "{REACTOS_PSDK_INC / "oleauto.h"}"\n')
	for name in ("vbscript_main", "global"):
		publish(sources / f"@reactos/dll/win32/vbscript/{name}.c", GEN_DIR / f"{name}_patched.c")


def run_bison(y_file: Path, out_c: Path) -> None:
	out_h = out_c.with_suffix(".h")
	if out_c.exists() and out_h.exists() and out_c.stat().st_mtime >= y_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(["bison", "-d", "-o", str(out_c), str(y_file)], check=True)


def run_widl_header(idl_file: Path, out_h: Path) -> None:
	if out_h.exists() and out_h.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-h", "-H", str(out_h),
			f"-I{VBSCRIPT_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def run_widl_typelib(idl_file: Path, out_tlb: Path) -> None:
	if out_tlb.exists() and out_tlb.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-t", "-o", str(out_tlb),
			f"-L{OUT_DIR}",
			f"-I{VBSCRIPT_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	stage_shims()
	run_bison(VBSCRIPT_SRC / "parser.y", GEN_DIR / "parser.tab.c")
	run_widl_header(REACTOS_PSDK_INC / "activscp.idl", GEN_DIR / "activscp.h")
	run_widl_header(VBSCRIPT_SRC / "vbscript_classes.idl", GEN_DIR / "vbscript_classes.h")
	run_widl_header(VBSCRIPT_SRC / "vbsglobal.idl", GEN_DIR / "vbsglobal.h")
	run_widl_header(VBSCRIPT_SRC / "vbsregexp55.idl", GEN_DIR / "vbsregexp55.h")
	run_widl_typelib(VBSCRIPT_SRC / "vbsglobal.idl", GEN_DIR / "vbsglobal.tlb")
	run_widl_typelib(VBSCRIPT_SRC / "vbsregexp10.idl", GEN_DIR / "vbsregexp10.tlb")
	run_widl_typelib(VBSCRIPT_SRC / "vbsregexp55.idl", GEN_DIR / "vbsregexp55.tlb")

	cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2", "-ffunction-sections", "-fdata-sections",
		"-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-fms-extensions", "-fms-compatibility",
		"-std=gnu99", "-fasync-exceptions",
		*BASE_DEFINES,
		"-D__REACTOS__=1",
		"-D__WINE_ALLOC_SIZE(x)=",
		"-include", str(INC_DIR / "vbscript_compat.h"),
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{VBSCRIPT_SRC}",
		*standard_sdk_includes(),
		*COMMON_WARNINGS,
		"-Wno-incompatible-library-redeclaration",
	]

	ninja = [
		f"cc = {CLANG}",
		f"cflags = {qflags(cflags)}",
		"",
		"rule cc",
		"  command = $cc $cflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
	]

	objs: list[Path] = []
	all_sources: list[Path] = [
		*(
			GEN_DIR / "vbscript_main_patched.c" if s == "vbscript_main.c"
			else GEN_DIR / "global_patched.c" if s == "global.c"
			else VBSCRIPT_SRC / s
			for s in VBSCRIPT_SOURCES
		),
		GEN_DIR / "parser.tab.c",
		GEN_DIR / "vbscript_extra.c",
		GEN_DIR / "vbscript_guids.c",
	]
	for src in all_sources:
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")
		if src.name == "guid.c":
			ninja.append("  extra = -include windows.h")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "vbscript.res"
	if not res_out.exists() or res_out.stat().st_mtime < (GEN_DIR / "vbscript_rsrc.rc").stat().st_mtime:
		compile_rc(
			GEN_DIR / "vbscript_rsrc.rc",
			res_out,
			[
				GEN_DIR,
				VBSCRIPT_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501"],
		)

	out_dll = OUT_DIR / "vbscript.dll"
	out_lib = LIB_DIR / "vbscript.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73700000", "/entry:DllMain",
		f"/def:{GEN_DIR / 'vbscript.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] vbscript.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in vbscript.dll: {missing}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)
	return 0


if __name__ == "__main__":
	sys.exit(main())
