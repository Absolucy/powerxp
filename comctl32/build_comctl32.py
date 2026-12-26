#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC comctl32.dll (v5.82)."""

from __future__ import annotations

import argparse
import os
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

CC_DIR = Path(__file__).resolve().parent
BUILD_ROOT = CC_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
OBJ_DIR = CC_DIR / "obj"
GEN_LOCAL_DIR = CC_DIR / "gen"
PATCHED_DIR = CC_DIR / "patched"
INC_DIR = CC_DIR / "inc"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
V5_SRC = XP_ROOT / "shell/comctl32/v5"
SHELL_INC = XP_ROOT / "shell/inc"
SHELL_LIB = XP_ROOT / "shell/lib"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_DLL = OUT_DIR / "comctl32.dll"
OUT_IMP = LIB_DIR / "comctl32.lib"
OUT_PRIV_IMP = LIB_DIR / "comctlp.lib"

NTC_SOURCES = [
	"animate.c",
	"comboex.c",
	"commctrl.c",
	"cstrings.c",
	"cutils.c",
	"da.c",
	"draglist.c",
	"flat_sb.c",
	"header.c",
	"hotkey.c",
	"image.cpp",
	"ipaddr.c",
	"listview.c",
	"lvicon.c",
	"lvlist.c",
	"lvrept.c",
	"lvsmall.c",
	"mem.c",
	"menuhelp.c",
	"monthcal.c",
	"mru.c",
	"notify.c",
	"os.c",
	"progress.c",
	"prsht.c",
	"prpage.c",
	"reader.c",
	"rebar.c",
	"rlefile.cpp",
	"scdttime.c",
	"status.c",
	"strings.c",
	"subclass.c",
	"treeview.c",
	"tab.c",
	"tbcust.c",
	"thunk.c",
	"toolbar.c",
	"tooltips.c",
	"trackbar.c",
	"trackme.c",
	"tvmem.c",
	"tvpaint.c",
	"tvscroll.c",
	"updown.c",
	"mirror.c",
]

NTCPP_SOURCES = [
	"ddproxy.cpp",
	"dlgcvt.cpp",
	"pager.cpp",
	"dlgcset.cpp",
	"selrange.cpp",
	"fontlink.cpp",
	"unicwrap.cpp",
]

DLL_SOURCES = [
	"olestuff.cpp",
]

NT5API_SOURCES = [
	"apithk.c",
]

BASE_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32",
	"-DWIN32",
	"-DNT",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-D_MT",
	"-D_DLL",
	"-DUNICODE",
	"-D_UNICODE",
	"-DFE_IME",
	"-DDBCS",
	"-DWINDOWS_ME",
	"-DUSE_PRIVATE_VERSION_NUMBER",
	"-DFONT_LINK",
	"-DUSE_MIRRORING",
	"-D_WIN32_IE=0x0501",
	"-D_WIN32_WINNT=0x0400",
	"-DWINVER=0x0400",
	"-D_WIN32_WINDOWS=0x0400",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Werror=jump-seh-finally",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-implicit-int",
	"-Wno-return-type",
	"-Wno-microsoft-enum-forward-reference",
	"-Wno-visibility",
	"-Wno-gnu-folding-constant",
	"-Wno-comment",
	"-Wno-dangling-else",
	"-Wno-invalid-token-paste",
	"-Wno-parentheses",
	"-Wno-pointer-sign",
	"-Wno-unsequenced",
	"-Wno-macro-redefined",
	"-Wno-writable-strings",
	"-Wno-c++11-narrowing",
	"-Wno-reserved-user-defined-literal",
	"-Wno-microsoft-exception-spec",
	"-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations",
	"-Wno-switch",
	"-Wno-register",
	"-Wno-microsoft-goto",
	"-Wno-format-security",
	"-Wno-extra-tokens",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = ["-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation", "-fno-assume-sane-operator-new", "-fcheck-new"]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def preprocess_def(src: Path, dst: Path, extra_defs: list[str]) -> None:
	cmd = [
		str(CLANG),
		"-E",
		"-P",
		"-x",
		"c",
		"-DWINNT=1",
		"-DFONT_LINK=1",
		*extra_defs,
		str(src),
	]
	r = subprocess.run(cmd, capture_output=True, text=True, check=True)
	lines = []
	for line in r.stdout.splitlines():
		s = line.strip()
		if not s or s.startswith(";"):
			continue
		lines.append(line)
	dst.write_text("\n".join(lines) + "\n")


def stage_generated() -> tuple[Path, Path, Path]:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)

	# Copy selfreg.inx -> selfreg_comctl32.inf for commctrl.rc
	inf_dst = GEN_LOCAL_DIR / "selfreg_comctl32.inf"
	shutil.copy2(V5_SRC / "selfreg.inx", inf_dst)

	# Generate public and private .def files from comctl32.src
	pub_def = GEN_LOCAL_DIR / "comctl32.def"
	priv_def = GEN_LOCAL_DIR / "comctlp.def"
	preprocess_def(V5_SRC / "comctl32.src", pub_def, ["-DULTRAPRIVATE=PRIVATE"])
	preprocess_def(V5_SRC / "comctl32.src", priv_def, ["-DPRIVATE=", "-DULTRAPRIVATE=PRIVATE"])

	# Small Clang/llvm-rc compatibility overlays generated from nt5src
	rcids_txt = (V5_SRC / "rcids.h").read_text(errors="replace")
	rcids_txt = rcids_txt.replace(
		"#define MH_SYSMENU      (0x8000U - MINSYSCOMMAND)\n"
		"#define IDS_SYSMENU     (MH_SYSMENU-16)\n"
		"#define IDS_HEADER      (MH_SYSMENU-15)\n"
		"#define IDS_HEADERADJ   (MH_SYSMENU-14)\n"
		"#define IDS_TOOLBARADJ  (MH_SYSMENU-13)",
		"#define MH_SYSMENU      (0x8000 - MINSYSCOMMAND)\n"
		"#define IDS_SYSMENU     0x8FF0\n"
		"#define IDS_HEADER      0x8FF1\n"
		"#define IDS_HEADERADJ   0x8FF2\n"
		"#define IDS_TOOLBARADJ  0x8FF3",
	)
	(INC_DIR / "rcids.h").write_text(rcids_txt)

	pager_txt = (V5_SRC / "pager.h").read_text(errors="replace")
	(INC_DIR / "pager.h").write_text(pager_txt.replace("inline _GetButtonSize();", "inline int _GetButtonSize();"))
	shutil.copy2(V5_SRC / "pager.cpp", PATCHED_DIR / "pager.cpp")
	shutil.copy2(V5_SRC / "commctrl.rc", GEN_LOCAL_DIR / "commctrl.rc")

	image_txt = (V5_SRC / "image.cpp").read_text(errors="replace")
	image_txt = image_txt.replace('../CommonImageList.h', 'commonimagelist.h').replace('CommonControls.h', 'commoncontrols.h')
	(PATCHED_DIR / "image.cpp").write_text(image_txt)

	cc_txt = (V5_SRC / "commctrl.c").read_text(errors="replace")
	cc_txt = cc_txt.replace(
		"DECLARE_DELAYED_FUNC(BOOL, ImmSetCompositionStringA, (HIMC himc, DWORD dw1, LPCVOID p1, DWORD dw2, LPCVOID p2, DWORD dw3)",
		"DECLARE_DELAYED_FUNC(BOOL, ImmSetCompositionStringA, (HIMC himc, DWORD dw1, LPVOID p1, DWORD dw2, LPVOID p2, DWORD dw3)",
	).replace(
		"DECLARE_DELAYED_FUNC(BOOL, ImmSetCompositionStringW, (HIMC himc, DWORD dw1, LPCVOID p1, DWORD dw2, LPCVOID p2, DWORD dw3)",
		"DECLARE_DELAYED_FUNC(BOOL, ImmSetCompositionStringW, (HIMC himc, DWORD dw1, LPVOID p1, DWORD dw2, LPVOID p2, DWORD dw3)",
	)
	(PATCHED_DIR / "commctrl.c").write_text(cc_txt)

	prp_txt = (V5_SRC / "prpage.c").read_text(errors="replace")
	prp_txt = prp_txt.replace(
		"ppi->pfd.PointSize = *((short *)pszT)++;",
		"ppi->pfd.PointSize = *(short *)pszT; pszT += sizeof(short);",
	).replace(
		"((short *)pszT)++;",
		"pszT += sizeof(short);",
	)
	(PATCHED_DIR / "prpage.c").write_text(prp_txt)

	cutils_patched = PATCHED_DIR / "cutils.c"
	if cutils_patched.exists():
		cutils_patched.unlink()

	return pub_def, priv_def, inf_dst


def resolve_src(name: str) -> Path:
	p = PATCHED_DIR / name
	if p.exists():
		return p
	return V5_SRC / name


def build(jobs: int, keep_going: int) -> int:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	pub_def, priv_def, _ = stage_generated()

	incs = [
		INC_DIR,
		GEN_LOCAL_DIR,
		V5_SRC,
		V5_SRC.parent,
		SHELL_INC,
		SHELL_INC / "stubs",
		CRT_INC_DIR,
		MSVCRT_GEN_INC,
		GEN_DIR / "inc",
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/base/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "base/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
	]
	inc_flags = [f"-I{d}" for d in incs]

	cflags = BASE_FLAGS + C_ONLY_FLAGS + inc_flags
	cxxflags = BASE_FLAGS + CXX_ONLY_FLAGS + inc_flags
	nt5_cflags = [
		f for f in BASE_FLAGS
		if not f.startswith("-D_WIN32_WINNT=") and not f.startswith("-DWINVER=") and not f.startswith("-D_WIN32_WINDOWS=")
	] + ["-D_WIN32_WINNT=0x0500", "-DWINVER=0x0500", "-D_WIN32_WINDOWS=0x0500"] + C_ONLY_FLAGS + inc_flags

	rc_flags = [
		"/nologo",
		"/c1252",
		"/DWIN32",
		"/DWINNT=1",
		"/DUNICODE",
		"/D_UNICODE",
		"/DFONT_LINK",
		"/DUSE_PRIVATE_VERSION_NUMBER",
		f"/I{INC_DIR}",
		f"/I{GEN_LOCAL_DIR}",
		f"/I{V5_SRC}",
		f"/I{SHELL_INC}",
		f"/I{XP_ROOT / 'public/internal/shell/inc'}",
		f"/I{XP_ROOT / 'public/internal/windows/inc'}",
		f"/I{SRC_DIR / 'public/sdk/inc'}",
		f"/I{XP_ROOT / 'public/sdk/inc'}",
	]

	link_libs = [
		LIB_DIR / "user32p.lib",
		LIB_DIR / "user32.lib",
		LIB_DIR / "gdi32.lib",
		LIB_DIR / "advapi32.lib",
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "ntdll.lib",
		LIB_DIR / "msvcrt.lib",
	]

	lflags = [
		"/machine:ppc",
		"/dll",
		"/nodefaultlib",
		"/subsystem:windows,4.00",
		"/version:5.82",
		"/base:0x77300000",
		"/entry:_DllMainCRTStartup",
		f"/def:{pub_def}",
		f"/implib:{OUT_IMP}",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/opt:ref",
		"/opt:noicf",
	]

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"clangxx = {CLANGXX}",
		f"lld_link = {LLD_LINK}",
		f"llvm_lib = {LLVM_LIB}",
		f"llvm_rc = {LLVM_RC}",
		f"cflags = {qflags(cflags)}",
		f"cxxflags = {qflags(cxxflags)}",
		f"nt5_cflags = {qflags(nt5_cflags)}",
		f"rcflags = {qflags(rc_flags)}",
		f"lflags = {qflags(lflags)}",
		"",
		"rule cc",
		"  command = $clang $cflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule cc_nt5",
		"  command = $clang $nt5_cflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(NT5) $out",
		"",
		"rule cxx",
		"  command = $clangxx $cxxflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"",
		"rule rc",
		"  command = $llvm_rc $rcflags /fo $out $in",
		"  description = RC $out",
		"",
		"rule link_dll",
		"  command = $lld_link $lflags /out:$out @$rsp",
		"  rspfile = $rsp",
		"  rspfile_content = $in_newline $libs",
		"  description = LINK $out",
		"",
		"rule implib",
		"  command = $llvm_lib /nologo /machine:ppc /def:$in /out:$out",
		"  description = IMPLIB $out",
		"",
	]

	objs: list[Path] = []
	for name in NTC_SOURCES + NTCPP_SOURCES + DLL_SOURCES:
		src = resolve_src(name)
		obj = OBJ_DIR / (Path(name).stem + ".obj")
		rule = "cxx" if name.endswith(".cpp") else "cc"
		lines.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")
		objs.append(obj)

	for name in NT5API_SOURCES:
		src = resolve_src(name)
		obj = OBJ_DIR / (Path(name).stem + ".obj")
		lines.append(f"build {esc(str(obj))}: cc_nt5 {esc(str(src))}")
		objs.append(obj)

	# Helper / stub C files under comctl32/stubs/ if present
	stubs_dir = CC_DIR / "stubs"
	if stubs_dir.exists():
		for src in sorted(stubs_dir.glob("*.c")):
			obj = OBJ_DIR / (src.stem + ".obj")
			lines.append(f"build {esc(str(obj))}: cc {esc(str(src))}")
			objs.append(obj)
		for src in sorted(stubs_dir.glob("*.cpp")):
			obj = OBJ_DIR / (src.stem + ".obj")
			lines.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")
			objs.append(obj)

	res = OBJ_DIR / "commctrl.res"
	lines.append(f"build {esc(str(res))}: rc {esc(str(GEN_LOCAL_DIR / 'commctrl.rc'))}")
	objs.append(res)

	in_str = " ".join(esc(str(o)) for o in objs)
	libs_str = " ".join(esc(str(l)) for l in link_libs)
	lines.append(
		f"build {esc(str(OUT_DLL))} | {esc(str(OUT_IMP))}: link_dll {in_str} | {esc(str(pub_def))} {libs_str}"
	)
	lines.append(f"  rsp = {OBJ_DIR / 'comctl32.rsp'}")
	lines.append(f"  libs = {libs_str}")
	lines.append(f"build {esc(str(OUT_PRIV_IMP))}: implib {esc(str(priv_def))}")
	lines.append(f"default {esc(str(OUT_DLL))} {esc(str(OUT_PRIV_IMP))}")

	(CC_DIR / "build.ninja").write_text("\n".join(lines) + "\n")

	cmd = ["ninja", "-C", str(CC_DIR)]
	if jobs > 0:
		cmd += ["-j", str(jobs)]
	if keep_going > 0:
		cmd += ["-k", str(keep_going)]
	rc = subprocess.run(cmd).returncode
	if rc == 0:
		print(f"[comctl32] OK {OUT_DLL} ({OUT_DLL.stat().st_size:,} B)")
	return rc


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("-k", "--keep-going", type=int, default=0)
	args = ap.parse_args()
	return build(args.jobs, args.keep_going)


if __name__ == "__main__":
	sys.exit(main())
