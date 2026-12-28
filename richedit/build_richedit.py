#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for XP SP1 PowerPC riched20.dll and riched32.dll."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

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
PATCHED_DIR = RICHED_DIR / "patched"

RE30_SRC = XP_ROOT / "windows/richedit/re30"
RE32_SRC = XP_ROOT / "windows/richedit/re32wrap"

RE30_PATCHES: dict[str, list[tuple[str, str]]] = {
	"_common.h": [
		(
			"inline int     min(int     v1, int     v2)\t{return __min(v1, v2);}\n"
			"inline UINT    min(UINT    v1, UINT    v2)\t{return __min(v1, v2);}\n"
			"inline float   min(float   v1, float   v2)\t{return __min(v1, v2);}\n"
			"inline double  min(double  v1, double  v2)\t{return __min(v1, v2);}\n"
			"inline __int64 min(__int64 v1, __int64 v2)\t{return __min(v1, v2);}",
			"template<typename T, typename U>\n"
			"inline auto min(T v1, U v2) -> decltype(v1 < v2 ? +v1 : +v2) { return v1 < v2 ? v1 : v2; }",
		),
		(
			"inline int     max(int     v1, int     v2)\t{return __max(v1, v2);}\n"
			"inline UINT    max(UINT    v1, UINT    v2)\t{return __max(v1, v2);}\n"
			"inline float   max(float   v1, float   v2)\t{return __max(v1, v2);}\n"
			"inline double  max(double  v1, double  v2)\t{return __max(v1, v2);}\n"
			"inline __int64 max(__int64 v1, __int64 v2)\t{return __max(v1, v2);}",
			"template<typename T, typename U>\n"
			"inline auto max(T v1, U v2) -> decltype(v1 > v2 ? +v1 : +v2) { return v1 > v2 ? v1 : v2; }",
		),
		(
			"inline __int64 abs(__int64 v)\t{return __abs(v);}",
			"inline LONG    abs(LONG    v)\t{return __abs(v);}\n"
			"inline DWORD   abs(DWORD   v)\t{return v;}\n"
			"inline __int64 abs(__int64 v)\t{return __abs(v);}",
		),
	],
	"_w32sys.h": [
		("HKL\t   g_hkl[];", "extern HKL\t   g_hkl[];"),
	],
	"_dispml.h": [
		(
			"\tfriend BOOL CTxtEdit::OnDisplayBand(const RECT *prc, BOOL fPrintFromDraw);",
			"\tfriend class CTxtEdit;",
		),
	],
	"disp.cpp": [
		(
			"const yScroll = ConvertYPosToScrollPos(GetYScroll());",
			"const LONG yScroll = ConvertYPosToScrollPos(GetYScroll());",
		),
		(
			"const xScroll = ConvertXPosToScrollPos(GetXScroll());",
			"const LONG xScroll = ConvertXPosToScrollPos(GetXScroll());",
		),
	],
	"ols.cpp": [
		(
			"for(LONG cpLs = cpRe; cpLs >= *pcp; pcp++)",
			"LONG cpLs;\n\tfor(cpLs = cpRe; cpLs >= *pcp; pcp++)",
		),
		(
			"for(int dcp = 0; cpLs > *pcp; pcp++)",
			"int dcp;\n\tfor(dcp = 0; cpLs > *pcp; pcp++)",
		),
		(
			"\nCLsrun::IsSelected(void)",
			"\nBOOL CLsrun::IsSelected(void)",
		),
		(
			"for (int ichunk = 0; cchunk && ichunk < cchunk; ichunk++)",
			"int ichunk;\n\tfor (ichunk = 0; cchunk && ichunk < cchunk; ichunk++)",
		),
	],
	"olsole.cpp": [
		(
			"for(DWORD i = 0; ur <= urColumnMax; i++)",
			"DWORD i;\n\tfor(i = 0; ur <= urColumnMax; i++)",
		),
	],
	"range.cpp": [
		(
			"for(LONG d = 1; d < n; d <<= 4)",
			"LONG d;\n    for(d = 1; d < n; d <<= 4)",
		),
	],
	"reinit.cpp": [
		(
			"memcpy(pitdDst, pitdSrc, CountOfImports(pitdDst) * sizeof IMAGE_THUNK_DATA);",
			"memcpy(pitdDst, pitdSrc, CountOfImports(pitdDst) * sizeof(IMAGE_THUNK_DATA));",
		),
		(
			"void OurUnloadDelayLoadedDlls(void)\n{\n    PUnloadInfo pui = __puiHead;",
			"void OurUnloadDelayLoadedDlls(void)\n{\n    return;\n    PUnloadInfo pui = NULL;",
		),
	],
	"rtfread2.cpp": [
		(
			"for (SHORT i = 0; i < iFont; ++i)",
			"SHORT i;\n\tfor (i = 0; i < iFont; ++i)",
		),
	],
	"textserv.cpp": [
		(
			"for (int i = 0; i < iMax; i++)",
			"int i;\n            for (i = 0; i < iMax; i++)",
		),
	],
	"tomsel.cpp": [
		("return Homer(Unit, Extend, pDelta, End);", "return Homer(Unit, Extend, pDelta, &CTxtSelection::End);"),
		("return Homer(Unit, Extend, pDelta, Home);", "return Homer(Unit, Extend, pDelta, &CTxtSelection::Home);"),
	],
	"txtbrk.cpp": [
		("\nCTxtBreaker::CanBreakCp(", "\nBOOL CTxtBreaker::CanBreakCp("),
	],
	"urlsup.cpp": [
		(
			"for (LONG i = 0; (i < cchvalid); ++i)",
			"LONG i;\n\t\tfor (i = 0; (i < cchvalid); ++i)",
		),
	],
	"w32sys.cpp": [
		(
			"for (int i = 0; i < cCpgCharSet; i++, ++pcpgchar)",
			"int i;\n\tfor (i = 0; i < cCpgCharSet; i++, ++pcpgchar)",
		),
	],
	"w32win32.cpp": [
		(
			"for(UINT i = 0;",
			"UINT i;\n\t\tfor(i = 0;",
		),
		(
			"for (DWORD pos = 0; pos < cchLength; pos++, lpBuffer++)\n\t\t*lpBuffer =  (WCHAR)CharChangeCase((LPWSTR)*lpBuffer, CharLowerA);",
			"DWORD pos;\n\tfor (pos = 0; pos < cchLength; pos++, lpBuffer++)\n\t\t*lpBuffer =  (WCHAR)CharChangeCase((LPWSTR)*lpBuffer, CharLowerA);",
		),
		(
			"for (DWORD pos = 0; pos < cchLength; pos++, lpBuffer++)\n\t\t*lpBuffer =  (WCHAR)CharChangeCase((LPWSTR)*lpBuffer, CharUpperA);",
			"DWORD pos;\n\tfor (pos = 0; pos < cchLength; pos++, lpBuffer++)\n\t\t*lpBuffer =  (WCHAR)CharChangeCase((LPWSTR)*lpBuffer, CharUpperA);",
		),
	],
}


def stage_patched_re30() -> dict[str, Path]:
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	out: dict[str, Path] = {}
	for src in RE30_SRC.iterdir():
		if not src.is_file() or src.name in RE30_PATCHES:
			continue
		dst = PATCHED_DIR / src.name
		if dst.is_symlink():
			if dst.resolve() != src.resolve():
				dst.unlink()
				dst.symlink_to(src)
		elif not dst.exists():
			dst.symlink_to(src)
	for fname, edits in RE30_PATCHES.items():
		src_text = (RE30_SRC / fname).read_text(errors="replace")
		for old, new in edits:
			if old not in src_text:
				raise RuntimeError(f"riched20 patch mismatch in {fname}: {old!r}")
			src_text = src_text.replace(old, new, 1)
		dst = PATCHED_DIR / fname
		if dst.is_symlink():
			dst.unlink()
		write_if_changed(dst, src_text)
		out[fname] = dst
	return out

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

	patched = stage_patched_re30()

	re30_flags = [
		*common_cxx,
		"-DDLL", "-D_WINDOWS", "-DUNICODE", "-D_UNICODE", "-DNT_BUILD",
		f"-I{PATCHED_DIR}",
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
		src = PATCHED_DIR / name
		obj = re30_obj_dir / f"{src.stem}.obj"
		re30_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx_re30 {esc(str(src))}")

	re32_obj = re32_obj_dir / "wrapinit.obj"
	ninja.append(f"build {esc(str(re32_obj))}: cxx_re32 {esc(str(RE32_SRC / 'wrapinit.cpp'))}")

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
