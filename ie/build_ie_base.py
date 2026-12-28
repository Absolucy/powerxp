#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for XP SP1 PowerPC version.dll and msls31.dll."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

from ie_common import (
	BASE_DEFINES,
	C_ONLY_FLAGS,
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

MOD_DIR = IE_DIR / "base"
OBJ_DIR = MOD_DIR / "obj"

VER_SRC = XP_ROOT / "shell/osshell/version"
MSLS_SRC = XP_ROOT / "windows/richedit/lssrc"

VER_SOURCES = [
	"ansi.c",
	"diamond.c",
	"filever.c",
	"ifhelp.c",
	"instfile.c",
	"version.c",
]

MSLS_SOURCES = [
	"autonum.c", "break.c", "chnutils.c", "dispmain.c", "dispmisc.c",
	"disptext.c", "dispul.c", "dnutils.c", "enumcore.c", "hih.c",
	"lscontxt.c", "lscrline.c", "lscrsubl.c", "lsdnfin.c", "lsdnset.c",
	"lsdntext.c", "lsdsply.c", "lsdssubl.c", "lsensubl.c", "lsenum.c",
	"lsfetch.c", "lsqcore.c", "lsqline.c", "lsqsubl.c", "lssetdoc.c",
	"lsstring.c", "lssubset.c", "lstfset.c", "lstxtbr1.c", "lstxtbrk.c",
	"lstxtbrs.c", "lstxtcmp.c", "lstxtfmt.c", "lstxtglf.c", "lstxtini.c",
	"lstxtjst.c", "lstxtmap.c", "lstxtmod.c", "lstxtnti.c", "lstxtqry.c",
	"lstxtscl.c", "lstxttab.c", "lstxtwrd.c", "ntiman.c", "objhelp.c",
	"prepdisp.c", "qheap.c", "robj.c", "ruby.c", "sobjhelp.c",
	"sublutil.c", "tabutils.c", "tatenak.c", "textenum.c", "warichu.c",
	"zqfromza.c",
]


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	ver_obj_dir = OBJ_DIR / "version"
	msls_obj_dir = OBJ_DIR / "msls31"
	ver_obj_dir.mkdir(parents=True, exist_ok=True)
	msls_obj_dir.mkdir(parents=True, exist_ok=True)

	base_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		*COMMON_WARNINGS,
		*C_ONLY_FLAGS,
	]

	ver_flags = [
		*base_flags,
		"-DUNICODE", "-D_UNICODE",
		f"-I{VER_SRC}",
		f"-I{XP_ROOT / 'shell/inc'}",
		*standard_sdk_includes(),
	]

	# Use natural alignment on PPC (NOT x86's /Zp1) so public structs match mshtml.dll
	# and PPC LE avoids alignment exceptions.
	msls_flags = [
		*base_flags,
		"-D_NO_WINDOWS",
		f"-I{XP_ROOT / 'windows/richedit/inci'}",
		f"-I{XP_ROOT / 'windows/richedit/lsinc'}",
		*standard_sdk_includes(),
	]

	msls_dllmain = MOD_DIR / "msls31_dllmain.c"
	write_if_changed(
		msls_dllmain,
		"int DllMain(void *h, unsigned long reason, void *res) { (void)h; (void)reason; (void)res; return 1; }\n",
	)

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"ver_cflags = {qflags(ver_flags)}",
		f"msls_cflags = {qflags(msls_flags)}",
		"",
		"rule cc_ver",
		"  command = $cc $ver_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(version) $out",
		"rule cc_msls",
		"  command = $cc $msls_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(msls31) $out",
		"",
	]

	ver_objs: list[Path] = []
	for name in VER_SOURCES:
		src = VER_SRC / name
		obj = ver_obj_dir / f"{src.stem}.obj"
		ver_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_ver {esc(str(src))}")

	msls_objs: list[Path] = []
	for name in MSLS_SOURCES:
		src = MSLS_SRC / name
		obj = msls_obj_dir / f"{src.stem}.obj"
		msls_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_msls {esc(str(src))}")
	dm_obj = msls_obj_dir / "msls31_dllmain.obj"
	msls_objs.append(dm_obj)
	ninja.append(f"build {esc(str(dm_obj))}: cc_msls {esc(str(msls_dllmain))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	# Resources
	ver_res = ver_obj_dir / "version.res"
	if not ver_res.exists():
		compile_rc(
			VER_SRC / "version.rc",
			ver_res,
			[VER_SRC, XP_ROOT / "shell/inc", XP_ROOT / "public/sdk/inc", XP_ROOT / "public/internal/base/inc"],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE"],
		)
	msls_res = msls_obj_dir / "msls.res"
	if not msls_res.exists():
		compile_rc(
			MSLS_SRC / "msls.rc",
			msls_res,
			[MSLS_SRC, XP_ROOT / "public/sdk/inc"],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100"],
		)

	# Link version.dll (quote VERSION so lld-link doesn't parse it as the VERSION directive)
	ver_def = MOD_DIR / "version.def"
	ver_def_txt = (VER_SRC / "version.def").read_text(errors="replace").replace("LIBRARY         VERSION", 'LIBRARY         "VERSION"')
	write_if_changed(ver_def, ver_def_txt)
	ver_dll = OUT_DIR / "version.dll"
	ver_lib = LIB_DIR / "version.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref",
		"/base:0x72000000", "/entry:LibMain",
		f"/def:{ver_def}",
		f"/out:{ver_dll}",
		f"/implib:{ver_lib}",
		*[str(o) for o in ver_objs],
		str(ver_res),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	# Link msls31.dll
	msls_def = MOD_DIR / "msls31.def"
	write_if_changed(msls_def, "LIBRARY MSLS31\n" + (MSLS_SRC / "msls31.def").read_text(errors="replace"))
	msls_dll = OUT_DIR / "msls31.dll"
	msls_lib = LIB_DIR / "msls31.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref",
		"/base:0x72100000", "/entry:DllMain",
		f"/def:{msls_def}",
		f"/out:{msls_dll}",
		f"/implib:{msls_lib}",
		*[str(o) for o in msls_objs],
		str(msls_res),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	for dll in (ver_dll, msls_dll):
		total, missing = verify_imports(dll)
		print(f"[ok] {dll.name} ({dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
		if missing:
			raise SystemExit(f"Missing imports in {dll.name}: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
