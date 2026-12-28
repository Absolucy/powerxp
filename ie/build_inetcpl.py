#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC inetcpl.cpl + inetcplc.dll."""

from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ie_common import (
	stage_support,
	publish,
	BASE_DEFINES,
	C_ONLY_FLAGS,
	CLANG,
	CLANGXX,
	COMMON_WARNINGS,
	CXX_ONLY_FLAGS,
	IE_DIR,
	LIB_DIR,
	LLD_LINK,
	OUT_DIR,
	SH32_DIR,
	XP_ROOT,
	compile_rc,
	esc,
	qflags,
	stage_ci_headers,
	standard_sdk_includes,
	verify_imports,
	write_if_changed,
)

MOD_DIR = IE_DIR / "inetcpl"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = GEN_DIR / "inc"

SHELL_ROOT = XP_ROOT / "shell"
INETCPL_SRC = SHELL_ROOT / "cpls/inetcpl"

OUT_CPL = OUT_DIR / "inetcpl.cpl"
OUT_LC_DLL = OUT_DIR / "inetcplc.dll"
OUT_IMP = LIB_DIR / "inetcpl.lib"

CPP_SOURCES = [
	"advanced.cpp",
	"cachecpl.cpp",
	"clsutil.cpp",
	"connectn.cpp",
	"content.cpp",
	"debug.cpp",
	"dlylddll.cpp",
	"fonts.cpp",
	"general.cpp",
	"inethelp.cpp",
	"init.cpp",
	"lang.cpp",
	"mainwnd.cpp",
	"process.cpp",
	"programs.cpp",
	"proxysup.cpp",
	"regutil.cpp",
	"security.cpp",
	"privacy.cpp",
	"util.cpp",
]

def stage_sources() -> dict[str, Path]:
	INC_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)

	stage_ci_headers(
		[INETCPL_SRC],
		[
			INETCPL_SRC,
			SHELL_ROOT / "inc",
			XP_ROOT / "public/internal/shell/inc",
			XP_ROOT / "public/internal/inetcore/inc",
			XP_ROOT / "public/internal/ds/inc",
			XP_ROOT / "public/sdk/inc",
		],
		INC_DIR,
	)

	inf_dst = GEN_DIR / "selfreg_inetcpl.inf"
	if not inf_dst.exists():
		shutil.copy2(INETCPL_SRC / "selfreg.inx", inf_dst)

	sources = stage_support("inetcpl", GEN_DIR)
	publish(sources / "public/internal/shell/inc/cleanoc.h", INC_DIR / "cleanoc.h")
	publish(sources / "shell/cpls/inetcpl/inetcpl.rc", GEN_DIR / "inetcpl.rc")
	return {"connectn.cpp": sources / "shell/cpls/inetcpl/connectn.cpp"}


def build(clean: bool = False, jobs: int = 8) -> None:
	if clean:
		for d in (OBJ_DIR, GEN_DIR):
			if d.exists():
				shutil.rmtree(d)

	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	patched = stage_sources()

	base_inc = [
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{INETCPL_SRC}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		f"-I{SH32_DIR / 'gen'}",
		f"-I{SHELL_ROOT / 'inc'}",
		f"-I{SHELL_ROOT / 'inc/win95'}",
		f"-I{SHELL_ROOT / 'inc/stubs'}",
		f"-I{SHELL_ROOT / 'lib'}",
		*standard_sdk_includes(),
	]

	common_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DMLUI_SUPPORT", "-DMLUI_MESSAGEBOX",
		"-DUXCTRL_VERSION=0x0100",
		"-D_COMCTL32_", "-D_COMDLG32_",
		"-D_USRDLL",
		*COMMON_WARNINGS,
		*base_inc,
	]

	cxx_flags = common_flags + ["-DUNICODE", "-D_UNICODE"] + CXX_ONLY_FLAGS
	c_ansi_flags = common_flags + C_ONLY_FLAGS

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"cxxflags = {qflags(cxx_flags)}",
		f"c_ansi_flags = {qflags(c_ansi_flags)}",
		"",
		"rule cxx",
		"  command = $cxx $cxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule cc_ansi",
		"  command = $cc $c_ansi_flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
	]

	objs: list[Path] = []

	for name in CPP_SOURCES:
		src = patched.get(name, INETCPL_SRC / name)
		obj = OBJ_DIR / f"{Path(name).stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")

	# apithk.c is built ANSI (NOT_UNICODE=1 in ntapi/sources).
	apithk_obj = OBJ_DIR / "apithk.obj"
	objs.append(apithk_obj)
	ninja.append(f"build {esc(str(apithk_obj))}: cc_ansi {esc(str(INETCPL_SRC / 'apithk.c'))}")

	for src, stem in [
		(GEN_DIR / "inetcpl_stubs.c", "inetcpl_stubs"),
		(GEN_DIR / "inetcpl_guids.c", "inetcpl_guids"),
	]:
		obj = OBJ_DIR / f"{stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_ansi {esc(str(src))}")

	# Forward new[]/delete[] to clsutil.cpp's crtfree LocalAlloc/LocalFree.
	new_arr_obj = OBJ_DIR / "new_array.obj"
	objs.append(new_arr_obj)
	ninja.append(f"build {esc(str(new_arr_obj))}: cxx {esc(str(SH32_DIR / 'stubs/new_array.cpp'))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")

	r = subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)])
	if r.returncode != 0:
		raise SystemExit(r.returncode)

	rc_incs = [
		GEN_DIR,
		INETCPL_SRC,
		SHELL_ROOT / "inc",
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/inetcore/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/base/inc",
		XP_ROOT / "public/internal/ds/inc",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
	]
	rc_defs = [
		"WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100",
		"UNICODE", "_UNICODE",
		"_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600",
		"MLUI_SUPPORT", "MLUI_MESSAGEBOX", "UXCTRL_VERSION=0x0100",
	]

	res_cpl = OBJ_DIR / "inetcpl.res"
	rc_src = GEN_DIR / "inetcpl.rc"
	if not res_cpl.exists() or any(
		src.stat().st_mtime_ns > res_cpl.stat().st_mtime_ns
		for src in (rc_src, GEN_DIR / "inetcpl.manifest")
	):
		print("[rc] inetcpl.rc -> inetcpl.res")
		compile_rc(rc_src, res_cpl, rc_incs, rc_defs, cwd=INETCPL_SRC)

	res_lc = OBJ_DIR / "inetcplc.res"
	if not res_lc.exists():
		print("[rc] inetcplc.rc -> inetcplc.res")
		compile_rc(INETCPL_SRC / "inetcplc.rc", res_lc, rc_incs, rc_defs + ["NOWINRES"], cwd=INETCPL_SRC)

	print("[link] inetcplc.dll")
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/noentry",
		"/subsystem:windows,5.01", "/version:5.01",
		"/base:0x73500000", f"/out:{OUT_LC_DLL}", str(res_lc),
	], check=True)
	print(f"[ok] {OUT_LC_DLL.name} ({OUT_LC_DLL.stat().st_size:,} bytes)")

	print("[link] inetcpl.cpl")
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01",
		"/opt:ref", "/errorlimit:0",
		"/base:0x73400000", "/entry:_DllMainCRTStartup",
		f"/def:{INETCPL_SRC / 'inetcpl.def'}",
		f"/out:{OUT_CPL}",
		f"/implib:{OUT_IMP}",
		*[str(o) for o in objs],
		str(res_cpl),
		str(SH32_DIR / "obj/lib_shfusion.lib"),
		str(SH32_DIR / "obj/lib_stock.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "shdocvwp.lib"),
		str(LIB_DIR / "shell32p.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
		str(LIB_DIR / "msvcrt.lib"),
	], check=True)

	total, missing = verify_imports(OUT_CPL)
	print(f"[ok] {OUT_CPL.name} ({OUT_CPL.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in {OUT_CPL.name}: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("--clean", action="store_true")
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.clean, args.j)


if __name__ == "__main__":
	main()
