#!/usr/bin/env python3
"""Clang/LLVM builder for Windows XP SP1 PowerPC iexplore.exe."""

from __future__ import annotations

import subprocess
from pathlib import Path

from ie_common import (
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
	preprocess_def,
	standard_sdk_includes,
	verify_imports,
	write_if_changed,
)

MOD_DIR = IE_DIR / "iexplore"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
IEXPLORE_SRC = XP_ROOT / "shell/iexplore"


def build() -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)

	write_if_changed(
		GEN_DIR / "shdocvw.h",
		"#include <shlobjp.h>\n"
		f'#include "{(XP_ROOT / "shell/inc/shdocvw.h").resolve()}"\n',
	)

	incs = [
		f"-I{GEN_DIR}",
		f"-I{IEXPLORE_SRC}",
		f"-I{XP_ROOT / 'shell/inc'}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		*standard_sdk_includes(),
	]
	common = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DNOT_UNICODE=1",
		*COMMON_WARNINGS,
		*incs,
	]

	obj_debug = OBJ_DIR / "debug.obj"
	obj_main = OBJ_DIR / "mainloop.obj"
	subprocess.run([str(CLANG), *common, *C_ONLY_FLAGS, "-c", str(IEXPLORE_SRC / "debug.c"), "-o", str(obj_debug)], check=True)
	subprocess.run([str(CLANGXX), *common, *CXX_ONLY_FLAGS, "-c", str(IEXPLORE_SRC / "mainloop.cpp"), "-o", str(obj_main)], check=True)

	manifest = GEN_DIR / "iexplore.manifest"
	write_if_changed(
		manifest,
		'<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\r\n'
		'<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">\r\n'
		'<assemblyIdentity\r\n'
		'    name="Microsoft.Windows.InternetExplorer"\r\n'
		'    processorArchitecture="ppc"\r\n'
		'    version="6.0.0.0"\r\n'
		'    type="win32"/>\r\n'
		'<description>Internet Explorer</description>\r\n'
		'<dependency>\r\n'
		'    <dependentAssembly>\r\n'
		'        <assemblyIdentity\r\n'
		'            type="win32"\r\n'
		'            name="Microsoft.Windows.Common-Controls"\r\n'
		'            version="6.0.0.0"\r\n'
		'            processorArchitecture="ppc"\r\n'
		'            publicKeyToken="6595b64144ccf1df"\r\n'
		'            language="*"\r\n'
		'        />\r\n'
		'    </dependentAssembly>\r\n'
		'</dependency>\r\n'
		'</assembly>\r\n',
	)
	rc_wrap = GEN_DIR / "iexplore_wrap.rc"
	write_if_changed(
		rc_wrap,
		'#include "iexplore.rc"\n'
		'1 24 "iexplore.manifest"\n',
	)
	res_out = OBJ_DIR / "iexplore.res"
	compile_rc(
		rc_wrap,
		res_out,
		[
			GEN_DIR, IEXPLORE_SRC, XP_ROOT / "shell/inc",
			XP_ROOT / "public/internal/shell/inc",
			XP_ROOT / "public/internal/windows/inc",
			XP_ROOT / "public/internal/base/inc",
			XP_ROOT / "public/internal/inetcore/inc",
			XP_ROOT / "public/sdk/inc",
			XP_ROOT / "public/sdk/inc/crt",
		],
		["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
		cwd=IEXPLORE_SRC,
	)

	def_out = GEN_DIR / "iexplore.def"
	preprocess_def(IEXPLORE_SRC / "iexplore.def", def_out)
	# lld-link dislikes bare NAME with spaces/casing; keep EXPORTS only
	def_lines = [l for l in def_out.read_text().splitlines() if not l.strip().upper().startswith("NAME")]
	write_if_changed(def_out, "\n".join(def_lines) + "\n")

	out_exe = OUT_DIR / "iexplore.exe"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x00400000", "/stack:1048576,4096",
		"/entry:ModuleEntry",
		f"/def:{def_out}",
		f"/out:{out_exe}",
		str(obj_debug),
		str(obj_main),
		str(res_out),
		str(SH32_DIR / "obj/lib_stock.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "shdocvw.lib"),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "shlwapi.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total_imp, missing = verify_imports(out_exe)
	print(f"[ok] iexplore.exe ({out_exe.stat().st_size:,} bytes) - {total_imp - len(missing)}/{total_imp} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in iexplore.exe: {missing}")


if __name__ == "__main__":
	build()
