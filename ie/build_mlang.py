#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC mlang.dll."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ie_common import (
	BUILD_ROOT,
	stage_component,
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

MOD_DIR = IE_DIR / "mlang"
OBJ_DIR = MOD_DIR / "obj"
INC_DIR = MOD_DIR / "gen/inc"
MLANG_SRC = XP_ROOT / "shell/ext/mlang"
SHELL_ROOT = XP_ROOT / "shell"

MLANG_SOURCES = [
	# SOURCES_ML
	"init.cpp", "mimedb.cpp", "mimereg.cpp", "rfc1766.cpp",
	"enumcp.cpp", "mlang.cpp", "dllload.cpp", "reg.cpp", "debug.c",
	# SOURCES_CC
	"utf8obj.cpp", "utf7obj.cpp", "ichrcnv.cpp", "convbase.cpp",
	"convinet.cpp", "detcbase.cpp", "kscobj.cpp", "eucjobj.cpp",
	"hzgbobj.cpp", "jisobj.cpp", "convobj.cpp",
	# SOURCES_MLX
	"mlflink.cpp", "mlstr.cpp", "mlstrw.cpp", "mlstra.cpp",
	"mlswalk.cpp", "mllbcons.cpp", "attrstr.cpp", "attrstrw.cpp",
	"attrstra.cpp", "attrloc.cpp", "util.cpp",
	# SOURCES_AUTO
	"fechauto.cpp", "fechmap.cpp", "jislex.cpp", "lcinit.cpp",
	"detcjpn.cpp", "detckrn.cpp", "cpdetect.cpp", "lcdetect.cpp",
	"validate.cpp",
]


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	stage_ci_headers(
		[MLANG_SRC],
		[
			MLANG_SRC, SHELL_ROOT / "inc", XP_ROOT / "public/sdk/inc/atl21",
			XP_ROOT / "public/internal/shell/inc", XP_ROOT / "public/internal/inetcore/inc",
			XP_ROOT / "public/sdk/inc",
		],
		INC_DIR,
	)
	patched = stage_component(BUILD_ROOT, XP_ROOT, "mlang") / "shell/ext/mlang"
	for name in ("private.h", "detect.h"):
		publish(patched / name, INC_DIR / name)

	base_inc = [
		f"-I{INC_DIR}",
		f"-I{MLANG_SRC}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		f"-I{SHELL_ROOT / 'inc'}",
		f"-I{SHELL_ROOT / 'inc/win95'}",
		f"-I{XP_ROOT / 'public/sdk/inc/atl21'}",
		*standard_sdk_includes(),
	]

	base_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-D_USRDLL", "-DNASHVILLE", "-DPOSTSPLIT", "-DUSE_MIRRORING",
		"-D_ATL_NO_EXCEPTIONS",
		*COMMON_WARNINGS,
		*base_inc,
	]
	c_flags = base_flags + C_ONLY_FLAGS
	cxx_flags = base_flags + CXX_ONLY_FLAGS

	guid_src = patched / "mlang_guids.c"

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"cflags = {qflags(c_flags)}",
		f"cxxflags = {qflags(cxx_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		"  command = $cxx $cxxflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"",
	]

	objs: list[Path] = []
	for name in MLANG_SOURCES:
		src = patched / name if (patched / name).is_file() else MLANG_SRC / name
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		rule = "cc" if src.suffix.lower() == ".c" else "cxx"
		extra = "" if rule == "cc" else f"-include {INC_DIR / 'private.h'}"
		ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")
		if extra:
			ninja.append(f"  extra = {extra}")

	gobj = OBJ_DIR / "mlang_guids.obj"
	objs.append(gobj)
	ninja.append(f"build {esc(str(gobj))}: cc {esc(str(guid_src))}")

	na_obj = OBJ_DIR / "new_array.obj"
	objs.append(na_obj)
	ninja.append(f"build {esc(str(na_obj))}: cxx {esc(str(SH32_DIR / 'stubs/new_array.cpp'))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "mlang.res"
	if not res_out.exists():
		compile_rc(
			MLANG_SRC / "mlang.rc",
			res_out,
			[
				MLANG_SRC, SHELL_ROOT / "inc",
				XP_ROOT / "public/internal/shell/inc",
				XP_ROOT / "public/internal/windows/inc",
				XP_ROOT / "public/internal/base/inc",
				XP_ROOT / "public/internal/inetcore/inc",
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
		)

	out_dll = OUT_DIR / "mlang.dll"
	out_lib = LIB_DIR / "mlang.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x72200000", "/entry:_DllMainCRTStartup",
		f"/def:{MLANG_SRC / 'mlang.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(SH32_DIR / "obj/lib_stock.lib"),
		str(SH32_DIR / "obj/lib_shfusion.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "version.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] mlang.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in mlang.dll: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
