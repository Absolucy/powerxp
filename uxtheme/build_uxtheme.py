#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC uxtheme.dll."""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

MOD_DIR = Path(__file__).resolve().parent
BUILD_ROOT = MOD_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

SH32_DIR = BUILD_ROOT / "shell32"
CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"

OBJ_DIR = MOD_DIR / "obj"
GEN_LOCAL_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
THEME_ROOT = XP_ROOT / "shell/themes"
UX_SRC = THEME_ROOT / "uxtheme"
LDR_SRC = THEME_ROOT / "themeldr"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"

OUT_DLL = OUT_DIR / "uxtheme.dll"
OUT_IMP = LIB_DIR / "uxtheme.lib"
OUT_PRIV_IMP = LIB_DIR / "uxthemep.lib"

UX_SOURCES = [
	"appinfo.cpp", "bmpcache.cpp", "borderfill.cpp", "cache.cpp",
	"cachelist.cpp", "dllmain.cpp", "drawbase.cpp", "drawhelp.cpp",
	"filedump.cpp", "globals.cpp", "gradient.cpp", "handlers.cpp",
	"imagefile.cpp", "info.cpp", "loader.cpp", "MessageBroadcast.cpp",
	"nctheme.cpp", "ninegrid2.cpp", "render.cpp", "renderlist.cpp",
	"rgn.cpp", "scroll.cpp", "scrollp.cpp", "Services.cpp",
	"sethook.cpp", "textdraw.cpp", "themeldr.cpp", "ThemeFile.cpp",
	"ThemeSection.cpp", "ThemeServer.cpp", "Wrapper.cpp",
]

LDR_SOURCES = [
	"errors.cpp", "log.cpp", "parser.cpp", "scanner.cpp",
	"signing.cpp", "tmreg.cpp", "tmutils.cpp", "utils.cpp",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.exists() and path.read_text(errors="replace") == text:
		return
	path.write_text(text)


def win_path(p: Path) -> str:
	return "Z:" + str(p.resolve()).replace("/", "\\")


def preprocess_def(src: Path, dst: Path, extra_defs: list[str]) -> None:
	cmd = [
		str(CLANG), "-E", "-P", "-x", "c",
		"-DWINNT=1", "-D_M_PPC", "-D_PPC_=1",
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
	write_if_changed(dst, "\n".join(lines) + "\n")


def resolve_ci(directory: Path, name: str) -> Path:
	p = directory / name
	if p.exists():
		return p
	for c in directory.iterdir():
		if c.name.lower() == name.lower():
			return c
	raise FileNotFoundError(f"{name} not found in {directory}")


def build(clean: bool = False, jobs: int = 8) -> None:
	if clean:
		for d in (OBJ_DIR, GEN_LOCAL_DIR, INC_DIR):
			if d.exists():
				shutil.rmtree(d)

	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)

	pub_def = GEN_LOCAL_DIR / "uxtheme.def"
	priv_def = GEN_LOCAL_DIR / "uxthemep.def"
	preprocess_def(UX_SRC / "uxtheme.src", pub_def, [])
	preprocess_def(UX_SRC / "uxtheme.src", priv_def, ["-DPRIVATE="])

	# Auto-generate case-insensitive header shims for all #includes in uxtheme/themeldr/inc
	header_index: dict[str, Path] = {}
	for d in (THEME_ROOT / "inc", UX_SRC, LDR_SRC, XP_ROOT / "shell/inc", XP_ROOT / "public/sdk/inc", XP_ROOT / "public/internal/shell/inc", XP_ROOT / "public/internal/windows/inc"):
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in (".h", ".hxx", ".hpp", ".inl"):
				header_index.setdefault(f.name.lower(), f.resolve())

	inc_re = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.MULTILINE)
	for d in (THEME_ROOT / "inc", UX_SRC, LDR_SRC, XP_ROOT / "public/internal/shell/inc"):
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in (".h", ".hxx", ".c", ".cpp"):
				txt = f.read_text(errors="replace")
				for m in inc_re.finditer(txt):
					ref = m.group(1).replace("\\", "/")
					if "/" in ref:
						continue
					target = header_index.get(ref.lower())
					if target and target.name != ref:
						write_if_changed(INC_DIR / ref, f'#include "{target}"\n')

	# Expose internal XP wingdip.h / winuserp.h symbols (uxtheme links against gdi32p/user32p)
	write_if_changed(
		INC_DIR / "winuser.h",
		f'#include "{(SRC_DIR / "public/sdk/inc/winuser.h").resolve()}"\n'
		f'#include "{(XP_ROOT / "public/internal/windows/inc/winuserp.h").resolve()}"\n',
	)
	write_if_changed(
		INC_DIR / "wingdi.h",
		f'#include "{(SRC_DIR / "public/sdk/inc/wingdi.h").resolve()}"\n'
		f'#include "{(XP_ROOT / "public/internal/windows/inc/wingdip.h").resolve()}"\n',
	)
	# Avoid ATL::CSimpleArray colliding with shell/themes/inc/simpstr.h's global CSimpleArray
	write_if_changed(
		INC_DIR / "atlbase.h",
		"#define CSimpleArray ATL_CSimpleArray\n"
		f'#include "{(SH32_DIR / "patched/atl30/atlbase.h").resolve()}"\n'
		"#undef CSimpleArray\n",
	)

	# Patch MSVC6 for-loop scope + out-of-line __inline methods in themefile.cpp
	# + bypass RSA signature verification in signing.cpp (crypt_stubs.c has no CryptoAPI provider)
	# + 4-byte align TMT_PARTJUMPTABLE / TMT_STATEJUMPTABLE / TMT_RGNLIST counts and iSectionIndexOffset
	#   (original x86 layout placed a 1-byte count before int[] jump tables, putting every int[] entry
	#    at 4k+1 and breaking PowerPC LE unaligned accesses crossing 8-byte boundaries).
	patched_files: dict[str, Path] = {}
	for src_dir, fname in [
		(LDR_SRC, "log.cpp"),
		(LDR_SRC, "parser.cpp"),
		(LDR_SRC, "signing.cpp"),
		(UX_SRC, "loader.cpp"),
		(UX_SRC, "rgn.cpp"),
		(UX_SRC, "themefile.cpp"),
		(UX_SRC, "render.cpp"),
		(UX_SRC, "imagefile.cpp"),
		(UX_SRC, "services.cpp"),
		(UX_SRC, "filedump.cpp"),
	]:
		t = resolve_ci(src_dir, fname).read_text(errors="replace")
		if fname == "signing.cpp":
			old_sig = "HRESULT CThemeSignature::Verify(const WCHAR *pszFilename, bool fNoSFCCheck)\n{"
			if old_sig not in t:
				raise RuntimeError("uxtheme signing.cpp Verify signature mismatch")
			t = t.replace(old_sig, old_sig + "\n    return S_OK;", 1)
		lines = t.splitlines()
		out_lines = []
		for idx, ln in enumerate(lines, 1):
			if fname == "log.cpp" and idx in (623, 652):
				ln = ln.replace("for (i=", "for (int i=")
			elif fname == "parser.cpp" and idx in (235, 452, 748, 1611):
				ln = ln.replace("for (int i=", "int i; for (i=")
			elif fname == "parser.cpp" and idx == 2561:
				ln = ln.replace("for (int j=", "int j; for (j=")
			elif fname == "parser.cpp" and idx == 2653:
				ln = ln.replace("for (int h=", "int h; for (h=")
			elif fname == "parser.cpp" and idx in (633, 1772, 2599):
				ln = ln.replace("for (i=", "for (int i=")
			elif fname == "loader.cpp" and idx in (334, 735, 934, 976):
				ln = ln.replace("for (int i=", "int i; for (i=")
			elif fname == "loader.cpp" and idx == 800:
				ln = ln.replace("for (i=", "for (int i=")
			elif fname == "rgn.cpp" and idx == 636:
				ln = ln.replace("for (i=", "for (int i=")
			elif fname == "themefile.cpp" and ln.startswith("__inline bool CUxThemeFile::"):
				ln = ln.replace("__inline bool CUxThemeFile::", "bool CUxThemeFile::")
			out_lines.append(ln)
		out_txt = "\n".join(out_lines) + "\n"
		if fname == "loader.cpp":
			reps = [
				("AllocateThemeFileBytes(u.pb, 1 + statecnt * sizeof(int))",
				 "AllocateThemeFileBytes(u.pb, sizeof(int) + statecnt * sizeof(int))"),
				("*u.pb++ = (BYTE)statecnt;",
				 "*u.pi++ = statecnt;"),
				("AllocateThemeFileBytes(u.pb, 1 + (1 + partcnt) * sizeof(int))",
				 "AllocateThemeFileBytes(u.pb, (2 + partcnt) * sizeof(int))"),
				("*u.pb++ = (BYTE)partcnt;",
				 "*u.pi++ = partcnt;"),
				("    //---- write index header ----\n    hdr->iSectionIndexOffset = THEME_OFFSET(u.pb);",
				 "    //---- 4-byte align index header after WCHAR string table ----\n"
				 "    while (THEME_OFFSET(u.pb) & (ALIGN_FACTOR - 1)) {\n"
				 "        hr = AllocateThemeFileBytes(u.pb, 1);\n"
				 "        if (FAILED(hr)) goto exit;\n"
				 "        *u.pb++ = 0;\n"
				 "    }\n"
				 "    //---- write index header ----\n"
				 "    hdr->iSectionIndexOffset = THEME_OFFSET(u.pb);"),
				("AllocateThemeFileBytes(u.pb, 1 + cEntries * sizeof(int))",
				 "AllocateThemeFileBytes(u.pb, sizeof(int) + cEntries * sizeof(int))"),
				("*u.pb++ = static_cast<BYTE>(cEntries);",
				 "*u.pi++ = cEntries;"),
				("iPartCount = *u.pb++;",
				 "iPartCount = *u.pi++;"),
				("int iMaxState = (*u.pb++) - 1;",
				 "int iMaxState = (*u.pi++) - 1;"),
			]
			for old_s, new_s in reps:
				if old_s not in out_txt:
					raise RuntimeError(f"uxtheme loader.cpp anchor missing: {old_s!r}")
				out_txt = out_txt.replace(old_s, new_s)
		elif fname == "render.cpp":
			reps = [
				("        _iMaxPart = *u.pb - 1;\n        \n        u.pb++;\n        iPartOffsets = u.pi;",
				 "        _iMaxPart = (*u.pi++) - 1;\n        iPartOffsets = u.pi;"),
				("ppi->iMaxState = *u2.pb - 1;",
				 "ppi->iMaxState = (*u2.pi) - 1;"),
				("BYTE cnt = *u.pb++;",
				 "int cnt = *u.pi++;"),
			]
			for old_s, new_s in reps:
				if old_s not in out_txt:
					raise RuntimeError(f"uxtheme render.cpp anchor missing: {old_s!r}")
				out_txt = out_txt.replace(old_s, new_s)
		elif fname == "imagefile.cpp":
			old_s = "int iMaxState = (*u.pb++) - 1;"
			if old_s not in out_txt:
				raise RuntimeError("uxtheme imagefile.cpp anchor missing")
			out_txt = out_txt.replace(old_s, "int iMaxState = (*u.pi++) - 1;")
		elif fname == "services.cpp":
			old_s = "iLimit = *u.pb++;"
			if old_s not in out_txt:
				raise RuntimeError("uxtheme services.cpp anchor missing")
			out_txt = out_txt.replace(old_s, "iLimit = *u.pi++;")
		elif fname == "filedump.cpp":
			reps = [
				("int iStateCount = *u.pb;", "int iStateCount = *u.pi;"),
				("BYTE cnt = *u.pb++;", "int cnt = *u.pi++;"),
			]
			for old_s, new_s in reps:
				if old_s not in out_txt:
					raise RuntimeError(f"uxtheme filedump.cpp anchor missing: {old_s!r}")
				out_txt = out_txt.replace(old_s, new_s)
		out_p = PATCHED_DIR / f"{src_dir.name}_{fname}"
		write_if_changed(out_p, out_txt)
		patched_files[f"{src_dir.name}/{fname.lower()}"] = out_p

	common_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		"-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation",
		"-fno-assume-sane-operator-new", "-fcheck-new",
		"-fno-threadsafe-statics", "-Xclang", "-fno-wchar", "-fno-operator-names",
		"-D_M_PPC", "-D_PPC_=1", "-DPPC=1",
		"-DWIN32=100", "-D_WIN32=1", "-DWINNT=1", "-DNT",
		"-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501", "-D_WIN32_IE=0x0600",
		"-DUNICODE", "-D_UNICODE", "-D_USRDLL", "-D_MT", "-D_DLL",
		"-D_ATL_STATIC_REGISTRY", "-D_ATL_MIN_CRT", "-D_ATL_NO_EXCEPTIONS",
		"-DUXCTRL_VERSION=0x0100", "-DLAME_BUTTON", "-DUSE_MIRRORING",
		"-DCONDITION_HANDLING=1", "-DDEVL=1", "-DNDEBUG=1",
		"-D__stdcall=", "-D__cdecl=", "-D__fastcall=",
		"-Wno-pragma-pack", "-Wno-ignored-attributes", "-Wno-ignored-pragma-intrinsic",
		"-Wno-unknown-pragmas", "-Wno-microsoft-include", "-Wno-microsoft-anon-tag",
		"-Wno-microsoft-enum-value", "-Wno-microsoft-extra-qualification",
		"-Wno-microsoft-template", "-Wno-microsoft-cast",
		"-Wno-microsoft-explicit-constructor-call", "-Wno-nonportable-include-path",
		"-Wno-macro-redefined", "-Wno-parentheses", "-Wno-unused-value",
		"-Wno-unused-variable", "-Wno-unused-function", "-Wno-pointer-sign",
		"-Wno-int-conversion", "-Wno-incompatible-pointer-types",
		"-Wno-incompatible-function-pointer-types", "-Wno-return-type",
		"-Wno-comment", "-Wno-uninitialized", "-Wno-sometimes-uninitialized",
		"-Wno-enum-conversion", "-Wno-writable-strings", "-Wno-c++11-narrowing",
		"-Wno-delete-incomplete", "-Wno-invalid-offsetof", "-Wno-inconsistent-dllimport",
		"-Wno-deprecated-declarations", "-Wno-switch", "-Wno-register",
		"-Wno-microsoft-goto", "-Wno-format-security", "-Wno-extra-tokens",
		"-Wno-invalid-source-encoding", "-Wno-tautological-compare",
		"-Wno-logical-op-parentheses", "-Wno-bitwise-op-parentheses",
		"-Wno-invalid-token-paste", "-Wno-duplicate-decl-specifier",
		"-Wno-nontrivial-memcall", "-Wno-microsoft-enum-forward-reference",
		f"-I{INC_DIR}",
		f"-I{THEME_ROOT / 'inc'}",
		f"-I{THEME_ROOT / 'themedir'}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		f"-I{SH32_DIR / 'patched/atl30'}",
		f"-I{XP_ROOT / 'public/sdk/inc/atl30'}",
		f"-I{XP_ROOT / 'shell/inc'}",
		f"-I{MSVCRT_GEN_INC}",
		f"-I{CRT_INC_DIR}",
		f"-I{GEN_DIR / 'inc'}",
		f"-I{XP_ROOT / 'public/internal/shell/inc'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc'}",
		f"-I{XP_ROOT / 'public/internal/base/inc'}",
		f"-I{XP_ROOT / 'public/internal/com/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc/crypto'}",
		f"-I{SRC_DIR / 'public/internal/windows/inc'}",
		f"-I{SRC_DIR / 'public/internal/base/inc'}",
		f"-I{SRC_DIR / 'base/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'public/ddk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'base/ntos/inc'}",
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cxx = {CLANGXX}",
		f"cc = {CLANG}",
		f"cxxflags = {qflags(common_flags)}",
		"",
		"rule cxx",
		"  command = $cxx $extra $cxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule asm",
		"  command = $cc --target=powerpcle-pc-windows-msvc -c $in -o $out",
		"  description = ASM $out",
		"rule cc_stub",
		"  command = $cc --target=powerpcle-pc-windows-msvc -mcpu=603 -O2 -c $in -o $out",
		"  description = CC $out",
		"",
	]

	ux_objs: list[Path] = []
	ldr_objs: list[Path] = []

	for name in UX_SOURCES:
		src = patched_files.get(f"uxtheme/{name.lower()}", resolve_ci(UX_SRC, name))
		obj = OBJ_DIR / f"ux_{Path(name).stem.lower()}.obj"
		ux_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")
		ninja.append(f"  extra = -I{UX_SRC}")

	for name in LDR_SOURCES:
		src = patched_files.get(f"themeldr/{name.lower()}", resolve_ci(LDR_SRC, name))
		obj = OBJ_DIR / f"ldr_{Path(name).stem.lower()}.obj"
		ldr_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")
		ninja.append(f"  extra = -I{LDR_SRC}")

	atl_obj = OBJ_DIR / "stub_atl_ppc.obj"
	ux_objs.append(atl_obj)
	ninja.append(f"build {esc(str(atl_obj))}: asm {esc(str(SH32_DIR / 'stubs/atl_ppc.s'))}")

	new_arr_obj = OBJ_DIR / "stub_new_array.obj"
	ux_objs.append(new_arr_obj)
	ninja.append(f"build {esc(str(new_arr_obj))}: cxx {esc(str(SH32_DIR / 'stubs/new_array.cpp'))}")
	ninja.append("  extra = ")

	crypt_obj = OBJ_DIR / "stub_crypt.obj"
	ux_objs.append(crypt_obj)
	ninja.append(f"build {esc(str(crypt_obj))}: cc_stub {esc(str(MOD_DIR / 'crypt_stubs.c'))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")

	r = subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)])
	if r.returncode != 0:
		raise SystemExit(r.returncode)

	ldr_lib = OBJ_DIR / "themeldr.lib"
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/out:{ldr_lib}", *[str(o) for o in ldr_objs]], check=True)

	link_cmd = [
		str(LLD_LINK),
		"/nologo",
		"/machine:powerpc",
		"/dll",
		"/nodefaultlib",
		"/opt:ref",
		"/errorlimit:0",
		"/base:0x5AD70000",
		"/entry:DllMain",
		f"/def:{pub_def}",
		f"/out:{OUT_DLL}",
		f"/implib:{OUT_IMP}",
		*[str(o) for o in ux_objs],
		str(ldr_lib),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "user32p.lib"),
		str(LIB_DIR / "gdi32p.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "msimg32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	print("[link] uxtheme.dll")
	subprocess.run(link_cmd, check=True)
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{priv_def}", f"/out:{OUT_PRIV_IMP}", "/name:UXTHEME.dll"], check=True)
	print(f"[ok] {OUT_DLL} ({OUT_DLL.stat().st_size:,} bytes)")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("--clean", action="store_true")
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.clean, args.j)


if __name__ == "__main__":
	main()
