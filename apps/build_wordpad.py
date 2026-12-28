#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for WordPad (riched20.dll consumer) on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

APPS_DIR = Path(__file__).resolve().parent
BUILD_ROOT = APPS_DIR.parent
sys.path.insert(0, str(BUILD_ROOT / "ie"))

from ie_common import (
	stage_support,
	BASE_DEFINES,
	C_ONLY_FLAGS,
	CLANG,
	COMMON_WARNINGS,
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

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
WP_SRC = REACTOS_ROOT / "base/applications/wordpad"
MOD_DIR = APPS_DIR / "wordpad"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = GEN_DIR / "inc"

WP_SOURCES = ["olecallback.c", "print.c", "registry.c", "wordpad.c"]

def build(jobs: int, regen_rc: bool = False) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	stage_support("wordpad", GEN_DIR)

	c_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DUNICODE", "-D_UNICODE", "-D_WIN32_IE=0x0500", "-DCOBJMACROS",
		*COMMON_WARNINGS,
		*C_ONLY_FLAGS,
		f"-include{INC_DIR / 'wp_compat.h'}",
		f"-I{INC_DIR}",
		f"-I{WP_SRC}",
		*standard_sdk_includes(),
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cflags = {qflags(c_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(wordpad) $out",
		"",
	]

	objs: list[Path] = []
	for name in WP_SOURCES:
		src = WP_SRC / name
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")
	for extra in ("wp_iids.c", "wp_crt.c"):
		src = GEN_DIR / extra
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "wordpad.res"
	if regen_rc or not res_out.exists() or any(
		(GEN_DIR / name).stat().st_mtime_ns > res_out.stat().st_mtime_ns
		for name in ("wordpad.rc", "wordpad.manifest")
	):
		compile_rc(
			GEN_DIR / "wordpad.rc",
			res_out,
			[
				GEN_DIR,
				WP_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/internal/base/inc",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE", "LANGUAGE_EN_US"],
			cwd=WP_SRC,
		)

	out_exe = OUT_DIR / "wordpad.exe"
	rsp = GEN_DIR / "wordpad.link.rsp"
	rsp_args = [
		"/machine:ppc", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01",
		"/base:0x01000000", "/entry:WinMainCRTStartup",
		"/stack:1048576,16384",
		"/opt:ref", "/opt:icf",
		"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/out:{out_exe}",
		*(str(o) for o in objs),
		str(res_out),
		str(LIB_DIR / "comdlg32.lib"),
		str(LIB_DIR / "comctl32.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "shell32.lib"),
		str(LIB_DIR / "shlwapi.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	write_if_changed(rsp, "\n".join(rsp_args) + "\n")
	subprocess.run([str(LLD_LINK), f"@{rsp}"], check=True)
	n_imp, miss = verify_imports(out_exe)
	print(f"[wordpad] OK {out_exe} ({out_exe.stat().st_size:,} B), {n_imp} imports, {len(miss)} missing")
	if miss:
		raise SystemExit(f"wordpad.exe missing imports: {miss}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("--regen-rc", action="store_true")
	args = ap.parse_args()
	build(args.jobs, regen_rc=args.regen_rc)
	return 0


if __name__ == "__main__":
	raise SystemExit(main())
