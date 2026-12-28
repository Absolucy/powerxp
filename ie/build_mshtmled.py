#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC mshtmled.dll."""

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
	preprocess_def,
	qflags,
	stage_ci_headers,
	standard_sdk_includes,
	verify_imports,
	win_path,
	write_if_changed,
)

MOD_DIR = IE_DIR / "mshtmled"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"

MSHTML_MOD_DIR = IE_DIR / "mshtml"
MSHTML_OBJ_DIR = MSHTML_MOD_DIR / "obj"
MSHTML_GEN_DIR = MSHTML_MOD_DIR / "gen"
MSHTML_INC_DIR = MSHTML_MOD_DIR / "inc"

MSHTML_ROOT = XP_ROOT / "inetcore/mshtml"
MSHTML_SRC = MSHTML_ROOT / "src"
EDIT_SRC = MSHTML_SRC / "edit"
EDUTIL_SRC = MSHTML_SRC / "edutil"
ATL21_INC = XP_ROOT / "public/sdk/inc/atl21"

EDIT_SOURCES = [
	"stdafx.cxx",
	"htmled.cxx",
	"libmain.cxx",
	"dlghelpr.cxx",
	"mshtmled.cxx",
	"sload.cxx",
	"edutil.cxx",
	"edcmd.cxx",
	"charcmd.cxx",
	"blockcmd.cxx",
	"dlgcmd.cxx",
	"inscmd.cxx",
	"delcmd.cxx",
	"misccmd.cxx",
	"selcmd.cxx",
	"selman.cxx",
	"edtrack.cxx",
	"edadorn.cxx",
	"ime.cxx",
	"isclist.cxx",
	"cutcmd.cxx",
	"copycmd.cxx",
	"pastecmd.cxx",
	"edundo.cxx",
	"autourl.cxx",
	"cartrack.cxx",
	"seltrack.cxx",
	"ctltrack.cxx",
	"imedesgn.cxx",
	"formcmd.cxx",
	"selserv.cxx",
]

EDUTIL_SOURCES = [
	"flatptr.cxx",
	"edevent.cxx",
	"edcom.cxx",
	"edunhlpr.cxx",
	"edunits.cxx",
	"edptr.cxx",
]

MSHTML_DEFINES = [
	"-DTREE_SYNC", "-DNDHACKS", "-DACCURATEZOOM", "-DADORNERS",
	"-DFOCUS_ADORNER", "-DMULTI_LAYOUT", "-DNO_DEBUG_HOOK",
	"-D_WCTYPE_INLINE_DEFINED", "-DNASHVILLE", "-DSTRICT",
	"-DUNICODE", "-D_UNICODE", "-DOLEDBVER=0x0200",
	"-D_USRDLL",
]

PPC_ATLTHUNK_ASM = """\
# PowerPC Windows NT ATL WndProc thunk.
# _stdcallthunk is a valid PPC function descriptor: { .._AtlPpcWndProcThunk, &m_proc }.
# On entry r2 = &m_proc (m_proc at 0(r2), m_this at 4(r2)); r3 = hWnd (replaced by m_this).
	.text
	.globl .._AtlPpcWndProcThunk
	.align 2
.._AtlPpcWndProcThunk:
	lwz 11, 0(2)
	lwz 3, 4(2)
	lwz 12, 0(11)
	lwz 2, 4(11)
	mtctr 12
	bctr
"""


def _wine_env() -> dict[str, str]:
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	return env


def generate_optshold() -> None:
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	out_h = GEN_DIR / "OptsHold.h"
	out_i = GEN_DIR / "OptsHold_i.c"
	out_tlb = GEN_DIR / "OptsHold.tlb"
	idl = EDIT_SRC / "optshold.idl"
	if not (out_h.exists() and out_i.exists() and out_tlb.exists() and out_h.stat().st_mtime >= idl.stat().st_mtime):
		cmd = [
			"wine", str(XP_ROOT / "tools/x86/midl.exe"),
			"/env", "win32", "/Oicf", "/Zp8", "/oldnames", "/char", "unsigned",
			"/ms_ext", "/c_ext", "/DMIDL_PASS", "/DWIN32=300", "/D_M_PPC", "/D_PPC_=1",
			"/I", win_path(EDIT_SRC),
			"/I", win_path(XP_ROOT / "public/sdk/inc"),
			"/header", win_path(out_h),
			"/iid", win_path(out_i),
			"/tlb", win_path(out_tlb),
			"/proxy", "nul",
			"/dlldata", "nul",
			win_path(idl),
		]
		r = subprocess.run(cmd, cwd=GEN_DIR, env=_wine_env(), capture_output=True, text=True)
		if r.returncode != 0:
			sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
			raise SystemExit("midl failed for optshold.idl")
	write_if_changed(GEN_DIR / "optshold.h", '#include "OptsHold.h"\n')
	write_if_changed(GEN_DIR / "optshold_i.c", '#include "OptsHold_i.c"\n')


def stage_headers() -> None:
	INC_DIR.mkdir(parents=True, exist_ok=True)

	# Patch atlwin.h to support _M_PPC function-descriptor WndProc thunks
	atlwin = (ATL21_INC / "atlwin.h").read_text(errors="replace")
	old_err = "#else\n#error Only AMD64, IA64, and X86 supported\n#endif"
	ppc_block = (
		"#elif defined(_M_PPC)\n"
		'extern "C" void _AtlPpcWndProcThunk(void);\n'
		"struct _stdcallthunk\n"
		"{\n"
		"\tDWORD m_code;\n"
		"\tDWORD m_toc;\n"
		"\tDWORD m_proc;\n"
		"\tvoid *m_this;\n"
		"\tvoid Init(DWORD_PTR proc, void *pThis)\n"
		"\t{\n"
		"\t\textern void *_AtlPpcWndProcThunk_code __asm__(\".._AtlPpcWndProcThunk\");\n"
		"\t\tm_code = (DWORD)(DWORD_PTR)&_AtlPpcWndProcThunk_code;\n"
		"\t\tm_toc = (DWORD)(DWORD_PTR)&m_proc;\n"
		"\t\tm_proc = (DWORD)proc;\n"
		"\t\tm_this = pThis;\n"
		"\t}\n"
		"};\n"
		"#else\n"
		"#error Only AMD64, IA64, and X86 supported\n"
		"#endif"
	)
	assert old_err in atlwin, "atlwin.h #error marker not found"
	write_if_changed(INC_DIR / "atlwin.h", atlwin.replace(old_err, ppc_block, 1))

	# Patch ATL21 MSVC6 for-loop scope leaks
	atlctl = (ATL21_INC / "atlctl.cpp").read_text(errors="replace")
	old_ac = "    int nCnt = 0;\n    // Get count of unique pages\n    for(int i = 0; pMap[i].pclsidPropPage != NULL; i++)"
	new_ac = "    int nCnt = 0;\n    int i;\n    // Get count of unique pages\n    for(i = 0; pMap[i].pclsidPropPage != NULL; i++)"
	assert old_ac in atlctl
	write_if_changed(INC_DIR / "atlctl.cpp", atlctl.replace(old_ac, new_ac, 1))

	atlwin_cpp = (ATL21_INC / "atlwin.cpp").read_text(errors="replace")
	old_aw = "// first search for an existing entry\n\n\tfor(int i = 0; i < m_nEntries; i++)"
	new_aw = "// first search for an existing entry\n\n\tint i;\n\tfor(i = 0; i < m_nEntries; i++)"
	assert old_aw in atlwin_cpp
	write_if_changed(INC_DIR / "atlwin.cpp", atlwin_cpp.replace(old_aw, new_aw, 1))

	stage_ci_headers(
		[EDIT_SRC, EDUTIL_SRC],
		[GEN_DIR, EDIT_SRC, EDUTIL_SRC, ATL21_INC, MSHTML_GEN_DIR, MSHTML_SRC / "site/include", MSHTML_SRC / "core/include"],
		INC_DIR,
	)


def stage_patches() -> dict[str, Path]:
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	patched: dict[str, Path] = {}

	def _patch(src: Path, reps: list[tuple[str, str]]) -> Path:
		txt = src.read_text(errors="replace")
		for old, new in reps:
			assert old in txt, f"Patch pattern not found in {src.name}: {old!r}"
			txt = txt.replace(old, new)
		dst = PATCHED_DIR / src.name
		write_if_changed(dst, txt)
		return dst

	patched["ctltrack.cxx"] = _patch(EDIT_SRC / "ctltrack.cxx", [
		("    for (int iCtrl = 0 ; iCtrl < _aryControlElements.Size() ; iCtrl++)",
		 "    int iCtrl;\n    for (iCtrl = 0 ; iCtrl < _aryControlElements.Size() ; iCtrl++)"),
	])
	patched["dlghelpr.cxx"] = _patch(EDIT_SRC / "dlghelpr.cxx", [
		("    static fLoaded = FALSE;", "    static BOOL fLoaded = FALSE;"),
	])
	patched["edcom.cxx"] = _patch(EDUTIL_SRC / "edcom.cxx", [
		("    for(int i = 0; i < nNumElem; i++)",
		 "    int i;\n    for(i = 0; i < nNumElem; i++)"),
	])
	return patched


def build(jobs: int) -> None:
	if not (MSHTML_OBJ_DIR / "lib_trirt.lib").exists():
		raise SystemExit("Run ie/build_mshtml.py first so mshtml static libs/objs exist")

	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)

	generate_optshold()
	stage_headers()
	patched = stage_patches()

	asm_path = MOD_DIR / "ppc_atlthunk.s"
	write_if_changed(asm_path, PPC_ATLTHUNK_ASM)

	mshtml_inc = [
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{ATL21_INC}",
		f"-I{EDIT_SRC}",
		f"-I{EDUTIL_SRC}",
		f"-I{MSHTML_INC_DIR}",
		f"-I{MSHTML_MOD_DIR / 'site_inc'}",
		f"-I{MSHTML_GEN_DIR}",
		f"-I{MSHTML_SRC / 'f3/include'}",
		f"-I{MSHTML_SRC / 'site/include'}",
		f"-I{MSHTML_SRC / 'site/base'}",
		f"-I{MSHTML_SRC / 'site/builtin'}",
		f"-I{MSHTML_SRC / 'site/dbind'}",
		f"-I{MSHTML_SRC / 'site/display'}",
		f"-I{MSHTML_SRC / 'site/download'}",
		f"-I{MSHTML_SRC / 'site/layout'}",
		f"-I{MSHTML_SRC / 'site/misc'}",
		f"-I{MSHTML_SRC / 'site/miscelem'}",
		f"-I{MSHTML_SRC / 'site/miscsite'}",
		f"-I{MSHTML_SRC / 'site/ole'}",
		f"-I{MSHTML_SRC / 'site/print'}",
		f"-I{MSHTML_SRC / 'site/style'}",
		f"-I{MSHTML_SRC / 'site/table'}",
		f"-I{MSHTML_SRC / 'site/text'}",
		f"-I{MSHTML_SRC / 'site/util'}",
		f"-I{MSHTML_SRC / 'site/view'}",
		f"-I{MSHTML_SRC / 'site/acc'}",
		f"-I{MSHTML_SRC / 'site/encode'}",
		f"-I{MSHTML_SRC / 'other/include'}",
		f"-I{MSHTML_SRC / 'other/htmldlg'}",
		f"-I{MSHTML_SRC / 'other/htmlapp'}",
		f"-I{MSHTML_SRC / 'other/moniker'}",
		f"-I{MSHTML_SRC / 'other/proppage'}",
		f"-I{MSHTML_SRC / 'dlay/include'}",
		f"-I{MSHTML_SRC / 'core/include'}",
		f"-I{MSHTML_SRC / 'core/cdutil'}",
		f"-I{MSHTML_SRC / 'core/cdbase'}",
		f"-I{MSHTML_SRC / 'core/dlc'}",
		f"-I{MSHTML_SRC / 'intl/include'}",
		f"-I{MSHTML_SRC / 'intl/intlcore'}",
		f"-I{MSHTML_SRC / 'intl/fontlinkcore'}",
		f"-I{MSHTML_ROOT / 'external/inc'}",
		f"-I{MSHTML_ROOT / 'external/inc/msls'}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		f"-I{XP_ROOT / 'shell/inc'}",
		f"-I{XP_ROOT / 'public/internal/termsrv/inc'}",
		f"-I{XP_ROOT / 'public/sdk/amovie/inc'}",
		*standard_sdk_includes(),
	]

	mshtml_base_defs = [
		d for d in BASE_DEFINES
		if not d.startswith(("-D_WIN32_WINNT=", "-DWINVER=", "-D_WIN32_IE="))
	] + ["-D_WIN32_WINNT=0x0400", "-DWINVER=0x0400", "-D_WIN32_IE=0x0400"]

	base_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-ivfsoverlay", str(MSHTML_MOD_DIR / "vfs_overlay.json"),
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-fno-delete-null-pointer-checks", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*mshtml_base_defs,
		*MSHTML_DEFINES,
		*COMMON_WARNINGS,
		"-Wno-c++20-extensions",
		"-Wno-inline-new-delete",
		"-Wno-null-dereference",
		"-Wno-delete-abstract-non-virtual-dtor",
		"-Wno-microsoft-union-member-reference",
		"-Wno-undefined-inline",
		*mshtml_inc,
	]
	c_flags = base_flags + C_ONLY_FLAGS
	cxx_flags = base_flags + CXX_ONLY_FLAGS

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"cflags = {qflags(c_flags)}",
		f"cxxflags = {qflags(cxx_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		"  command = $cxx $cxxflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule asm",
		"  command = $cc --target=powerpcle-pc-windows-msvc -c $in -o $out",
		"  description = ASM $out",
		"",
	]

	objs: list[Path] = []
	for name in EDIT_SOURCES:
		src = patched.get(name, EDIT_SRC / name)
		obj = OBJ_DIR / f"edit_{src.stem.lower()}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")

	for name in EDUTIL_SOURCES:
		src = patched.get(name, EDUTIL_SRC / name)
		obj = OBJ_DIR / f"edutil_{src.stem.lower()}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")

	asm_obj = OBJ_DIR / "ppc_atlthunk.obj"
	objs.append(asm_obj)
	ninja.append(f"build {esc(str(asm_obj))}: asm {esc(str(asm_path))}")

	na_obj = OBJ_DIR / "new_array.obj"
	objs.append(na_obj)
	ninja.append(f"build {esc(str(na_obj))}: cxx {esc(str(SH32_DIR / 'stubs/new_array.cpp'))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "mshtmled.res"
	if not res_out.exists() or res_out.stat().st_mtime < (EDIT_SRC / "mshtmled.rc").stat().st_mtime:
		compile_rc(
			EDIT_SRC / "mshtmled.rc",
			res_out,
			[
				GEN_DIR, EDIT_SRC,
				XP_ROOT / "public/internal/base/inc",
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE", "NASHVILLE"],
			cwd=EDIT_SRC,
		)

	def_out = GEN_DIR / "mshtmled.def"
	preprocess_def(EDIT_SRC / "mshtmled.def", def_out)

	out_dll = OUT_DIR / "mshtmled.dll"
	out_lib = LIB_DIR / "mshtmled.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73300000", "/entry:_DllMainStartup",
		f"/def:{def_out}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(MSHTML_OBJ_DIR / "cdutil_memutils.obj"),
		str(MSHTML_OBJ_DIR / "cdutil_vmem.obj"),
		str(MSHTML_OBJ_DIR / "cdutil_cstr.obj"),
		str(MSHTML_OBJ_DIR / "cdutil_formsary.obj"),
		str(MSHTML_OBJ_DIR / "cdbase_colorval.obj"),
		str(MSHTML_OBJ_DIR / "siteutil_switches.obj"),
		str(MSHTML_OBJ_DIR / "text_util.obj"),
		str(MSHTML_OBJ_DIR / "text_slist.obj"),
		str(MSHTML_OBJ_DIR / "text_segment.obj"),
		str(MSHTML_OBJ_DIR / "sitebase_rtftohtm.obj"),
		str(MSHTML_OBJ_DIR / "lib_trirt.lib"),
		str(MSHTML_OBJ_DIR / "lib_wrappers.lib"),
		str(MSHTML_OBJ_DIR / "lib_coremisc.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "urlmon.lib"),
		str(LIB_DIR / "comdlg32.lib"),
		str(LIB_DIR / "shlwapip.lib"),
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
	print(f"[ok] mshtmled.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in mshtmled.dll: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
