#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC inetcpl.cpl + inetcplc.dll."""

from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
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
	esc,
	qflags,
	stage_ci_headers,
	standard_sdk_includes,
	verify_imports,
	win_path,
	write_if_changed,
)

MOD_DIR = IE_DIR / "inetcpl"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"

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

MANIFEST_XML = (
	'<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\r\n'
	'<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">\r\n'
	'<assemblyIdentity\r\n'
	'    name="Microsoft.Windows.Shell.inetcpl"\r\n'
	'    processorArchitecture="ppc"\r\n'
	'    version="5.1.0.0"\r\n'
	'    type="win32"/>\r\n'
	'<description>Internet Options</description>\r\n'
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
	'</assembly>\r\n'
)

STUBS_C = """\
#include <windows.h>

/* advpack.dll is delay-loaded in inetcpl only for DllInstall (RegInstall). */
HRESULT WINAPI RegInstall(HMODULE hm, LPCSTR pszSection, const void *pstTable) {
	(void)hm;
	(void)pszSection;
	(void)pstTable;
	return E_NOTIMPL;
}
"""

GUIDS_C = """\
#include <windows.h>
#include <initguid.h>
#include "pdlgguid.h"
"""


def stage_sources() -> dict[str, Path]:
	INC_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)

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

	write_if_changed(GEN_DIR / "inetcpl.manifest", MANIFEST_XML)
	write_if_changed(GEN_DIR / "inetcpl_stubs.c", STUBS_C)
	write_if_changed(GEN_DIR / "inetcpl_guids.c", GUIDS_C)

	# Strip MSVC6 default arguments on function-pointer typedefs in cleanoc.h.
	cleanoc = (XP_ROOT / "public/internal/shell/inc/cleanoc.h").read_text(errors="replace")
	for old, new in [
		("typedef LONG (WINAPI *FINDFIRSTCONTROL)(\n                     HANDLE& hFindHandle,\n                     HANDLE& hControlHandle, \n                     LPCTSTR lpszCachePath = NULL\n                     );",
		 "typedef LONG (WINAPI *FINDFIRSTCONTROL)(\n                     HANDLE& hFindHandle,\n                     HANDLE& hControlHandle, \n                     LPCTSTR lpszCachePath\n                     );"),
		("typedef LONG (WINAPI *GETCONTROLDEPENDENTFILE)(\n             int iFile,\n             HANDLE hControlHandle,\n             LPTSTR lpszFile,\n             LPDWORD lpdwSize,\n             BOOL bToUpper = FALSE\n             );",
		 "typedef LONG (WINAPI *GETCONTROLDEPENDENTFILE)(\n             int iFile,\n             HANDLE hControlHandle,\n             LPTSTR lpszFile,\n             LPDWORD lpdwSize,\n             BOOL bToUpper\n             );"),
		("typedef HRESULT (WINAPI *REMOVECONTROLBYHANDLE)(\n             HANDLE hControlHandle,\n             BOOL bForceRemove = FALSE\n             );",
		 "typedef HRESULT (WINAPI *REMOVECONTROLBYHANDLE)(\n             HANDLE hControlHandle,\n             BOOL bForceRemove\n             );"),
		("typedef HRESULT (WINAPI *REMOVECONTROLBYNAME)(\n             LPCTSTR lpszFile,\n             LPCTSTR lpszCLSID,\n             LPCTSTR lpszTypeLibID,\n             BOOL bForceRemove = FALSE,\n             DWORD dwIsDistUnit = FALSE\n             );",
		 "typedef HRESULT (WINAPI *REMOVECONTROLBYNAME)(\n             LPCTSTR lpszFile,\n             LPCTSTR lpszCLSID,\n             LPCTSTR lpszTypeLibID,\n             BOOL bForceRemove,\n             DWORD dwIsDistUnit\n             );"),
		("typedef HRESULT (WINAPI *SWEEPCONTROLSBYLASTACCESSDATE)(\n                              SYSTEMTIME *pLastAccessTime = NULL,\n                              PFNDOBEFOREREMOVAL pfnDoBefore = NULL,\n                              PFNDOAFTERREMOVAL pfnDoAfter = NULL,\n                              DWORD dwSizeLimit = 0\n                              );",
		 "typedef HRESULT (WINAPI *SWEEPCONTROLSBYLASTACCESSDATE)(\n                              SYSTEMTIME *pLastAccessTime,\n                              PFNDOBEFOREREMOVAL pfnDoBefore,\n                              PFNDOAFTERREMOVAL pfnDoAfter,\n                              DWORD dwSizeLimit\n                              );"),
	]:
		cleanoc = cleanoc.replace("\r\n", "\n")
		assert old in cleanoc, f"cleanoc.h patch target not found: {old[:60]!r}"
		cleanoc = cleanoc.replace(old, new)
	write_if_changed(INC_DIR / "cleanoc.h", cleanoc)

	# connectn.cpp guards WS_EX_LAYOUTRTL with an #error when winuser.h already defines it.
	connectn = (INETCPL_SRC / "connectn.cpp").read_text(errors="replace").replace("\r\n", "\n")
	old_err = '#error "WS_EX_LAYOUTRTL is already defined in winuser.h"'
	assert old_err in connectn
	connectn = connectn.replace(old_err, "/* already defined in winuser.h */")
	connectn_out = PATCHED_DIR / "connectn.cpp"
	write_if_changed(connectn_out, connectn)

	return {"connectn.cpp": connectn_out}


def build(clean: bool = False, jobs: int = 8) -> None:
	if clean:
		for d in (OBJ_DIR, GEN_DIR, INC_DIR, PATCHED_DIR):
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
	if not res_cpl.exists():
		rc_lines = []
		for line in (INETCPL_SRC / "inetcpl.rc").read_text(errors="replace").splitlines():
			s = line.strip()
			if s.lower().startswith("rcinclude "):
				rc_lines.append(f'#include "{s.split(None, 1)[1].strip()}"')
			else:
				rc_lines.append(line)
		mpath = win_path(GEN_DIR / "inetcpl.manifest").replace("\\", "\\\\")
		rc_lines.append(f'123 24 "{mpath}"')
		wrap_rc = GEN_DIR / "inetcpl_wrap.rc"
		write_if_changed(wrap_rc, "\n".join(rc_lines) + "\n")
		print("[rc] inetcpl.rc -> inetcpl.res")
		compile_rc(wrap_rc, res_cpl, rc_incs, rc_defs, cwd=INETCPL_SRC)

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
