#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for XP SP1 PowerPC riched20.dll and riched32.dll."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import stage_component

RICHED_DIR = Path(__file__).resolve().parent
BUILD_ROOT = RICHED_DIR.parent
sys.path.insert(0, str(BUILD_ROOT / "ie"))

from ie_common import (
	BASE_DEFINES,
	CLANGXX,
	COMMON_WARNINGS,
	CXX_ONLY_FLAGS,
	LIB_DIR,
	LLD_LINK,
	OUT_DIR,
	XP_ROOT,
	compile_rc,
	esc,
	preprocess_def,
	qflags,
	stage_ci_headers,
	standard_sdk_includes,
	verify_imports,
	write_if_changed,
)

OBJ_DIR = RICHED_DIR / "obj"
GEN_DIR = RICHED_DIR / "gen"
INC_DIR = RICHED_DIR / "inc"

RE30_SRC = XP_ROOT / "windows/richedit/re30"
RE32_SRC = XP_ROOT / "windows/richedit/re32wrap"

RE30_SOURCES = [
	"antievt.cpp", "array.cpp", "callmgr.cpp", "cbhost.cpp", "cfpf.cpp",
	"clasifyc.cpp", "cmsgflt.cpp", "coleobj.cpp", "debug.cpp", "devdsc.cpp",
	"dfreeze.cpp", "disp.cpp", "dispml.cpp", "dispprt.cpp", "dispsl.cpp",
	"doc.cpp", "dragdrp.cpp", "dxfrobj.cpp", "edit.cpp", "font.cpp",
	"format.cpp", "frunptr.cpp", "hash.cpp", "host.cpp", "iaccess.cpp",
	"ime.cpp", "lbhost.cpp", "ldte.cpp", "line.cpp", "m_undo.cpp",
	"magellan.cpp", "measure.cpp", "notmgr.cpp", "object.cpp", "objmgr.cpp",
	"ols.cpp", "olsole.cpp", "osdc.cpp", "propchg.cpp", "range.cpp",
	"reinit.cpp", "render.cpp", "rtext.cpp", "rtflex.cpp", "rtfread.cpp",
	"rtfread2.cpp", "rtfwrit.cpp", "rtfwrit2.cpp", "runptr.cpp", "select.cpp",
	"text.cpp", "textserv.cpp", "tomdoc.cpp", "tomfmt.cpp", "tomrange.cpp",
	"tomsel.cpp", "txtbrk.cpp", "urlsup.cpp", "uspi.cpp", "util.cpp",
	"uuid.cpp", "w32sys.cpp",
]


def build(jobs: int, regen_rc: bool = False) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	re30_obj_dir = OBJ_DIR / "re30"
	re32_obj_dir = OBJ_DIR / "re32"
	re30_obj_dir.mkdir(parents=True, exist_ok=True)
	re32_obj_dir.mkdir(parents=True, exist_ok=True)

	stage_ci_headers(
		[RE30_SRC, RE32_SRC],
		[
			RE30_SRC,
			XP_ROOT / "windows/richedit/inc30",
			XP_ROOT / "windows/richedit/lsinc",
			XP_ROOT / "windows/richedit/tom",
			XP_ROOT / "public/sdk/inc",
			XP_ROOT / "public/internal/windows/inc",
		],
		INC_DIR,
	)

	common_cxx = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fdelayed-template-parsing",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		*COMMON_WARNINGS,
		*CXX_ONLY_FLAGS,
	]

	re30 = stage_component(BUILD_ROOT, XP_ROOT, "richedit", subtrees=["windows/richedit/re30"]) / "windows/richedit/re30"

	re30_flags = [
		*common_cxx,
		"-DDLL", "-D_WINDOWS", "-DUNICODE", "-D_UNICODE", "-DNT_BUILD",
		f"-I{re30}",
		f"-I{INC_DIR}",
		f"-I{RE30_SRC}",
		f"-I{XP_ROOT / 'windows/richedit/inc30'}",
		f"-I{XP_ROOT / 'windows/richedit/lsinc'}",
		f"-I{XP_ROOT / 'windows/richedit/tom'}",
		*standard_sdk_includes(),
	]

	re32_flags = [
		*common_cxx,
		"-D_WINDOWS", "-DUNICODE", "-D_UNICODE",
		f"-I{INC_DIR}",
		f"-I{RE32_SRC}",
		*standard_sdk_includes(),
	]

	layout = esc(str(OUT_DIR / "components/richedit.layers"))
	ninja = [
		"ninja_required_version = 1.5",
		f"cxx = {CLANGXX}",
		f"re30_flags = {qflags(re30_flags)}",
		f"re32_flags = {qflags(re32_flags)}",
		"",
		"rule cxx_re30",
		"  command = $cxx $re30_flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(riched20) $out",
		"rule cxx_re32",
		"  command = $cxx $re32_flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(riched32) $out",
		"",
	]

	re30_objs: list[Path] = []
	for name in RE30_SOURCES:
		src = re30 / name
		obj = re30_obj_dir / f"{src.stem}.obj"
		re30_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx_re30 {esc(str(src))} | {layout}")

	# Forward new[]/delete[] to w32sys.cpp's W32->PvAlloc/FreePv scalar operators.
	na_obj = re30_obj_dir / "new_array.obj"
	re30_objs.append(na_obj)
	ninja.append(f"build {esc(str(na_obj))}: cxx_re30 {esc(str(BUILD_ROOT / 'shell32/stubs/new_array.cpp'))} | {layout}")

	re32_obj = re32_obj_dir / "wrapinit.obj"
	ninja.append(f"build {esc(str(re32_obj))}: cxx_re32 {esc(str(RE32_SRC / 'wrapinit.cpp'))} | {layout}")

	ninja_path = RICHED_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	# Resources
	re30_res = re30_obj_dir / "richedit.res"
	if regen_rc or not re30_res.exists():
		compile_rc(
			RE30_SRC / "richedit.rc",
			re30_res,
			[
				RE30_SRC,
				XP_ROOT / "windows/richedit/inc30",
				XP_ROOT / "public/sdk/inc/mfc42",
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/internal/base/inc",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE", "AFX_TARG_ENU"],
		)

	re32_res = re32_obj_dir / "wrapper.res"
	if regen_rc or not re32_res.exists():
		compile_rc(
			RE32_SRC / "wrapper.rc",
			re32_res,
			[
				RE32_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/internal/base/inc",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100"],
		)

	# Link riched20.dll
	re30_def = GEN_DIR / "riched20.def"
	preprocess_def(RE30_SRC / "riched20.def", re30_def)

	re30_dll = OUT_DIR / "riched20.dll"
	re30_lib = LIB_DIR / "riched20.lib"
	re30_rsp = GEN_DIR / "riched20.link.rsp"
	re30_rsp_args = [
		"/machine:ppc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01",
		"/base:0x74E30000", "/entry:DllMain",
		"/opt:ref", "/opt:icf",
		"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{re30_def}",
		f"/out:{re30_dll}",
		f"/implib:{re30_lib}",
		*(str(o) for o in re30_objs),
		str(re30_res),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "usp10.lib"),
		str(LIB_DIR / "msls31.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	write_if_changed(re30_rsp, "\n".join(re30_rsp_args) + "\n")
	subprocess.run([str(LLD_LINK), f"@{re30_rsp}"], check=True)
	n_imp, miss = verify_imports(re30_dll)
	print(f"[riched20] OK {re30_dll} ({re30_dll.stat().st_size:,} B), {n_imp} imports, {len(miss)} missing")
	if miss:
		raise SystemExit(f"riched20.dll missing imports: {miss}")

	# Link riched32.dll
	re32_def = GEN_DIR / "riched32.def"
	preprocess_def(RE32_SRC / "riched32.def", re32_def)

	re32_dll = OUT_DIR / "riched32.dll"
	re32_lib = LIB_DIR / "riched32.lib"
	re32_rsp = GEN_DIR / "riched32.link.rsp"
	re32_rsp_args = [
		"/machine:ppc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01",
		"/base:0x732E0000", "/entry:DllMain",
		"/opt:ref", "/opt:icf",
		"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{re32_def}",
		f"/out:{re32_dll}",
		f"/implib:{re32_lib}",
		str(re32_obj),
		str(re32_res),
		str(re30_lib),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "kernel32.lib"),
	]
	write_if_changed(re32_rsp, "\n".join(re32_rsp_args) + "\n")
	subprocess.run([str(LLD_LINK), f"@{re32_rsp}"], check=True)
	n_imp, miss = verify_imports(re32_dll)
	print(f"[riched32] OK {re32_dll} ({re32_dll.stat().st_size:,} B), {n_imp} imports, {len(miss)} missing")
	if miss:
		raise SystemExit(f"riched32.dll missing imports: {miss}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("--regen-rc", action="store_true")
	args = ap.parse_args()
	build(args.jobs, regen_rc=args.regen_rc)
	return 0


if __name__ == "__main__":
	raise SystemExit(main())
