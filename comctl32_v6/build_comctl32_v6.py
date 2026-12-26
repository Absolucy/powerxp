#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC comctl32.dll (v6.0, WinSxS)."""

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
V6_SRC = XP_ROOT / "shell/comctl32/v6"
SHELL_INC = XP_ROOT / "shell/inc"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_DLL = OUT_DIR / "comctl32_v6.dll"

NTC_SOURCES = [
	"animate.c",
	"button.c",
	"combo.c",
	"combodir.c",
	"comboex.c",
	"comboini.c",
	"commctrl.c",
	"cstrings.c",
	"cutils.c",
	"da.c",
	"draglist.c",
	"edit.c",
	"editml.c",
	"editrare.c",
	"editsl.c",
	"flat_sb.c",
	"header.c",
	"hotkey.c",
	"image.cpp",
	"imagestream.cpp",
	"ipaddr.c",
	"listbox.c",
	"listbox_ctl1.c",
	"listbox_ctl2.c",
	"listbox_ctl3.c",
	"listview.c",
	"lvicon.c",
	"lvlist.c",
	"lvrept.c",
	"lvsmall.c",
	"lvtile.c",
	"mem.c",
	"menuhelp.c",
	"mirror.c",
	"monthcal.c",
	"mru.c",
	"notify.c",
	"os.c",
	"progress.c",
	"prsht.c",
	"prpage.c",
	"reader.c",
	"readermode.c",
	"scdttime.c",
	"static.c",
	"status.c",
	"strings.c",
	"subclass.c",
	"treeview.c",
	"tab.c",
	"tbcust.c",
	"thunk.c",
	"trackbar.c",
	"tvmem.c",
	"tvpaint.c",
	"tvscroll.c",
	"updown.c",
	"usrctl32.c",
]

NTCPP_SOURCES = [
	"blur.cpp",
	"dlgcset.cpp",
	"dlgcvt.cpp",
	"ddproxy.cpp",
	"fontlink.cpp",
	"markup.cpp",
	"pager.cpp",
	"rebar.cpp",
	"rlefile.cpp",
	"selrange.cpp",
	"scroll.cpp",
	"toolbar.cpp",
	"tooltips.cpp",
	"link.cpp",
	"bmimgctx.cpp",
	"crtfree.cpp",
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
	"-DUXCTRL_VERSION=0x0100",
	"-DFONT_LINK",
	"-DUSE_MIRRORING",
	"-D_WIN32_IE=0x0600",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-D_WIN32_WINDOWS=0x0501",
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
	"-Wno-missing-declarations",
	"-Wno-undefined-bool-conversion",
	"-Wno-unused-value",
	"-Wno-extern-initializer",
	"-Wno-int-to-pointer-cast",
	"-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-cast",
	"-Wno-microsoft-template",
	"-Wno-microsoft-include",
	"-Wno-unused-comparison",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = [
	"-fno-exceptions",
	"-fno-rtti",
	"-fno-sized-deallocation",
	"-fno-assume-sane-operator-new",
	"-fcheck-new",
]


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
		"-DUXCTRL_VERSION=0x0100",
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


def stage_generated() -> Path:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)

	# selfreg_comctlv6.inf for commctrl.rc
	inf_dst = GEN_LOCAL_DIR / "selfreg_comctlv6.inf"
	selfreg_src = V6_SRC / "selfreg.inx"
	if selfreg_src.exists():
		shutil.copy2(selfreg_src, inf_dst)
	else:
		inf_dst.write_text("[Version]\nSignature=\"$Windows NT$\"\n")

	pub_def = GEN_LOCAL_DIR / "comctl32.def"
	preprocess_def(V6_SRC / "comctl32.src", pub_def, ["-DULTRAPRIVATE=PRIVATE"])
	# Keep ordinals 327/328/329/332 exported by name as well as ordinal so modules
	# linked against comctlp.lib resolve both by-name and by-ordinal imports.
	def_txt = pub_def.read_text()
	for sym_ord in (
		"DSA_DeleteAllItems @327",
		"DPA_Create @328",
		"DPA_Destroy @329",
		"DPA_GetPtr @332",
	):
		def_txt = def_txt.replace(f"{sym_ord} NONAME PRIVATE", f"{sym_ord} PRIVATE")
	pub_def.write_text(def_txt)

	# Case-sensitive header wrappers for Linux filesystem
	for alias, target in [
		("SchemaDef.h", "schemadef.h"),
		("TmSchema.h", "tmschema.h"),
		("UxTheme.h", "uxtheme.h"),
		("UxThemep.h", "uxthemep.h"),
		("CommonControls.h", "commoncontrols.h"),
		("CommonImageList.h", "commonimagelist.h"),
		("Combo.h", "combo.h"),
		("Listbox.h", "listbox.h"),
		("UsrCtl32.h", "usrctl32.h"),
	]:
		(INC_DIR / alias).write_text(f'#include "{target}"\n')

	# Stage V6_SRC into PATCHED_DIR via symlinks so local "#include \"foo.h\""
	# picks up our tiny Clang compatibility patches without modifying nt5src.
	for item in V6_SRC.iterdir():
		if item.is_file():
			dst = PATCHED_DIR / item.name
			if dst.is_symlink() or dst.exists():
				dst.unlink()
			dst.symlink_to(item)

	def patch_file(name: str, edits: list[tuple[str, str]]) -> None:
		txt = (V6_SRC / name).read_text(errors="replace")
		for old, new in edits:
			if old not in txt:
				raise RuntimeError(f"comctl32_v6 patch mismatch in {name}: {old!r}")
			txt = txt.replace(old, new, 1)
		dst = PATCHED_DIR / name
		if dst.is_symlink() or dst.exists():
			dst.unlink()
		dst.write_text(txt)

	patch_file("rcids.h", [(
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
	)])
	patch_file("usrctl32.h", [("// See windows\x06\n\\core\\ntuser\\inc\\user.h", "// See windows\\core\\ntuser\\inc\\user.h")])
	patch_file("combo.h", [("VOID    ComboBox_NcDestroyHandler(PWND, PCBOX);", "VOID    ComboBox_NcDestroyHandler(HWND, PCBOX);")])
	patch_file("listview.h", [("int ListView_RYHitTest(plv, cy);", "int ListView_RYHitTest(LV* plv, int cy);")])
	patch_file("pager.h", [("inline _GetButtonSize();", "inline int _GetButtonSize();")])
	patch_file("image.h", [('#include "../CommonImageList.h"', '#include "commonimagelist.h"')])
	patch_file("commctrl.c", [
		("DECLARE_DELAYED_FUNC(BOOL, ImmSetCompositionStringA, (HIMC himc, DWORD dw1, LPCVOID p1, DWORD dw2, LPCVOID p2, DWORD dw3)",
		 "DECLARE_DELAYED_FUNC(BOOL, ImmSetCompositionStringA, (HIMC himc, DWORD dw1, LPVOID p1, DWORD dw2, LPVOID p2, DWORD dw3)"),
		("DECLARE_DELAYED_FUNC(BOOL, ImmSetCompositionStringW, (HIMC himc, DWORD dw1, LPCVOID p1, DWORD dw2, LPCVOID p2, DWORD dw3)",
		 "DECLARE_DELAYED_FUNC(BOOL, ImmSetCompositionStringW, (HIMC himc, DWORD dw1, LPVOID p1, DWORD dw2, LPVOID p2, DWORD dw3)"),
	])
	patch_file("cutils.c", [
		("#elif defined(_AMD64_)\n#define CC_SIDEBYSIDE TEXT(\"\\\\amd64_comctl32_6.0.0.0_0000\")",
		 "#elif defined(_AMD64_)\n#define CC_SIDEBYSIDE TEXT(\"\\\\amd64_comctl32_6.0.0.0_0000\")\n#elif defined(_PPC_)\n#define CC_SIDEBYSIDE TEXT(\"\\\\ppc_comctl32_6.0.0.0_0000\")"),
	])
	patch_file("listbox_ctl1.c", [
		("WCSToMB(lpItemText, cchText+1, &((LPSTR)lpbuffer), cchText+1, FALSE);",
		 "{ LPSTR lpBufA = (LPSTR)lpbuffer; WCSToMB(lpItemText, cchText+1, &lpBufA, cchText+1, FALSE); }"),
	])
	patch_file("prpage.c", [
		("ppi->pfd.PointSize = *((short *)pszT)++;", "ppi->pfd.PointSize = *(short *)pszT; pszT += sizeof(short);"),
		("((short *)pszT)++;", "pszT += sizeof(short);"),
	])
	patch_file("edit.c", [
		("__inline LRESULT Edit_ShowBalloonTipWrap(HWND hwnd, DWORD dwTitleId, DWORD dwMsgId, DWORD dwIconId)",
		 "LRESULT Edit_ShowBalloonTipWrap(HWND hwnd, DWORD dwTitleId, DWORD dwMsgId, DWORD dwIconId)"),
	])
	patch_file("edit.h", [
		("__inline LRESULT Edit_ShowBalloonTipWrap(HWND, DWORD, DWORD, DWORD);",
		 "LRESULT Edit_ShowBalloonTipWrap(HWND, DWORD, DWORD, DWORD);"),
	])

	shutil.copy2(V6_SRC / "commctrl.rc", GEN_LOCAL_DIR / "commctrl.rc")

	return pub_def


def resolve_src(name: str) -> Path:
	return PATCHED_DIR / name


def build(jobs: int, keep_going: int) -> int:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	pub_def = stage_generated()

	incs = [
		INC_DIR,
		GEN_LOCAL_DIR,
		V6_SRC,
		V6_SRC.parent,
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

	rc_flags = [
		"/nologo",
		"/c1252",
		"/DWIN32",
		"/DWINNT=1",
		"/DUNICODE",
		"/D_UNICODE",
		"/DFONT_LINK",
		"/DUSE_PRIVATE_VERSION_NUMBER",
		"/DUXCTRL_VERSION=0x0100",
		f"/I{PATCHED_DIR}",
		f"/I{INC_DIR}",
		f"/I{GEN_LOCAL_DIR}",
		f"/I{V6_SRC}",
		f"/I{SHELL_INC}",
		f"/I{XP_ROOT / 'public/internal/shell/inc'}",
		f"/I{XP_ROOT / 'public/internal/windows/inc'}",
		f"/I{SRC_DIR / 'public/sdk/inc'}",
		f"/I{XP_ROOT / 'public/sdk/inc'}",
	]

	link_libs = [
		LIB_DIR / "uxthemep.lib",
		LIB_DIR / "shlwapip.lib",
		LIB_DIR / "ole32.lib",
		LIB_DIR / "oleaut32.lib",
		LIB_DIR / "user32p.lib",
		LIB_DIR / "user32.lib",
		LIB_DIR / "gdi32p.lib",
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
		"/subsystem:windows,5.01",
		"/version:6.00",
		"/base:0x71A00000",
		"/entry:_DllMainCRTStartup",
		f"/def:{pub_def}",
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
		f"llvm_rc = {LLVM_RC}",
		f"cflags = {qflags(cflags)}",
		f"cxxflags = {qflags(cxxflags)}",
		f"rcflags = {qflags(rc_flags)}",
		f"lflags = {qflags(lflags)}",
		"",
		"rule cc",
		"  command = $clang $cflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule cc_shfusion",
		f"  command = $clang $cflags -DNOCOMCTL32 -I{esc(str(XP_ROOT / 'shell/lib'))} -I{esc(str(XP_ROOT / 'shell/lib/shfusion'))} -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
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
	]

	objs: list[Path] = []
	for name in NTC_SOURCES + NTCPP_SOURCES:
		src = resolve_src(name)
		obj = OBJ_DIR / (Path(name).stem + ".obj")
		rule = "cxx" if name.endswith(".cpp") else "cc"
		lines.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")
		objs.append(obj)

	shfusion_src = XP_ROOT / "shell/lib/shfusion/shfusion.c"
	shfusion_obj = OBJ_DIR / "shfusion.obj"
	lines.append(f"build {esc(str(shfusion_obj))}: cc_shfusion {esc(str(shfusion_src))}")
	objs.append(shfusion_obj)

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
	if not res.exists():
		def win_path(p: Path) -> str:
			return "Z:" + str(p).replace("/", "\\")

		env = os.environ.copy()
		env["DISPLAY"] = ""
		env["WINEDEBUG"] = "-all"
		env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
		rc_cmd = [
			"wine", str(XP_ROOT / "tools/x86/rc.exe"), "/r",
			"/dWIN32", "/dWINNT=1", "/dUNICODE", "/d_UNICODE",
			"/dFONT_LINK", "/dUSE_PRIVATE_VERSION_NUMBER", "/dUXCTRL_VERSION=0x0100",
			f"/i{win_path(PATCHED_DIR)}",
			f"/i{win_path(INC_DIR)}",
			f"/i{win_path(GEN_LOCAL_DIR)}",
			f"/i{win_path(V6_SRC)}",
			f"/i{win_path(SHELL_INC)}",
			f"/i{win_path(XP_ROOT / 'public/internal/shell/inc')}",
			f"/i{win_path(XP_ROOT / 'public/internal/windows/inc')}",
			f"/i{win_path(SRC_DIR / 'public/sdk/inc')}",
			f"/i{win_path(XP_ROOT / 'public/sdk/inc')}",
			"/fo", win_path(res),
			win_path(GEN_LOCAL_DIR / "commctrl.rc"),
		]
		r = subprocess.run(rc_cmd, env=env, capture_output=True, text=True)
		if r.returncode != 0:
			print(r.stdout + r.stderr, file=sys.stderr)
			return r.returncode
		raw = res.read_bytes()
		if len(raw) % 4 != 0:
			res.write_bytes(raw + b"\x00" * (4 - (len(raw) % 4)))
	objs.append(res)

	in_str = " ".join(esc(str(o)) for o in objs)
	libs_str = " ".join(esc(str(l)) for l in link_libs)
	lines.append(
		f"build {esc(str(OUT_DLL))}: link_dll {in_str} | {esc(str(pub_def))} {libs_str}"
	)
	lines.append(f"  rsp = {OBJ_DIR / 'comctl32_v6.rsp'}")
	lines.append(f"  libs = {libs_str}")
	lines.append(f"default {esc(str(OUT_DLL))}")

	(CC_DIR / "build.ninja").write_text("\n".join(lines) + "\n")

	cmd = ["ninja", "-C", str(CC_DIR)]
	if jobs > 0:
		cmd += ["-j", str(jobs)]
	if keep_going != 1:
		cmd += ["-k", str(keep_going)]
	rc = subprocess.run(cmd).returncode
	if rc == 0 and OUT_DLL.exists():
		print(f"[comctl32_v6] OK {OUT_DLL} ({OUT_DLL.stat().st_size:,} B)")
	return rc


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("-k", "--keep-going", type=int, default=1)
	args = ap.parse_args()
	return build(args.jobs, args.keep_going)


if __name__ == "__main__":
	sys.exit(main())
