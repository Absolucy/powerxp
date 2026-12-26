#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC Control Panel Applets.

Builds:
  - out/main.cpl       (Mouse & Keyboard Properties + Fonts/Admin Tools icons)
  - out/access.cpl     (Accessibility Options)
  - out/intl.cpl       (Regional and Language Options)
  - out/sysdm.cpl      (System Properties)
  - out/mmsys.cpl      (Sounds and Audio Devices)
  - out/themeui.dll    (Display Themes / Appearance / Screen Saver / Settings UI)
  - out/desk.cpl       (Display Properties)
  - out/powrprof.dll   (Power Profile Helper)
  - out/powercfg.cpl   (Power Options)
"""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

APPS_DIR = Path(__file__).resolve().parent
BUILD_ROOT = APPS_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
STUBS_DIR = APPS_DIR / "stubs"
OBJ_DIR = APPS_DIR / "obj" / "cpls"
GEN_LOCAL_DIR = APPS_DIR / "gen" / "cpls"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
SH32_DIR = BUILD_ROOT / "shell32"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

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
	"-DDEVL=1",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-D_WIN32_IE=0x0600",
	"-DNTDDI_VERSION=0x05010100",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-D_MT",
	"-D_DLL",
	"-DLITTLEENDIAN=1",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Werror=jump-seh-finally",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-microsoft-include",
	"-Wno-microsoft-cast",
	"-Wno-microsoft-enum-value",
	"-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-template",
	"-Wno-microsoft-explicit-constructor-call",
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
	"-Wno-enum-conversion",
	"-Wno-invalid-source-encoding",
	"-Wno-duplicate-decl-specifier",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = [
	"-fms-extensions",
	"-fms-compatibility",
	"-fms-compatibility-version=13.00",
	"-fno-exceptions",
	"-fno-rtti",
	"-fno-sized-deallocation",
	"-fno-assume-sane-operator-new",
	"-fcheck-new",
	"-fno-threadsafe-statics",
	"-Xclang", "-fno-wchar",
	"-fno-operator-names",
]

SDK_INCLUDES = [
	SH32_DIR / "inc",
	SH32_DIR / "inc/fwd",
	SH32_DIR / "gen",
	SH32_DIR / "patched/atl30",
	MSVCRT_GEN_INC,
	CRT_INC_DIR,
	GEN_DIR / "inc",
	SRC_DIR / "base/inc",
	XP_ROOT / "shell/inc",
	XP_ROOT / "shell/lib",
	SRC_DIR / "public/internal/base/inc",
	SRC_DIR / "public/internal/windows/inc",
	SRC_DIR / "public/internal/shell/inc",
	XP_ROOT / "public/internal/shell/inc",
	XP_ROOT / "public/internal/windows/inc",
	XP_ROOT / "public/internal/base/inc",
	XP_ROOT / "public/internal/multimedia/inc",
	XP_ROOT / "public/internal/ds/inc",
	XP_ROOT / "public/internal/termsrv/inc",
	XP_ROOT / "public/internal/admin/inc",
	XP_ROOT / "public/internal/inetcore/inc",
	XP_ROOT / "public/internal/com/inc",
	SRC_DIR / "public/sdk/inc",
	SRC_DIR / "public/sdk/inc/crt",
	XP_ROOT / "public/sdk/inc",
	XP_ROOT / "public/sdk/inc/crt",
	XP_ROOT / "public/sdk/inc/atl30",
	SRC_DIR / "public/oak/inc",
	XP_ROOT / "public/oak/inc",
	XP_ROOT / "public/ddk/inc",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def win_path(p: Path) -> str:
	return "Z:" + str(p).replace("/", "\\")


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if not path.exists() or path.read_text(errors="replace") != text:
		path.write_text(text)


def make_comctl_v6_manifest(name: str, desc: str) -> str:
	return (
		'<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\r\n'
		'<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">\r\n'
		'<assemblyIdentity\r\n'
		f'    name="{name}"\r\n'
		'    processorArchitecture="ppc"\r\n'
		'    version="5.1.0.0"\r\n'
		'    type="win32"/>\r\n'
		f'<description>{desc}</description>\r\n'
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


def compile_rc_wine(
	rc_in: Path,
	res_out: Path,
	inc_dirs: list[Path],
	defs: list[str] | None = None,
	cwd: Path | None = None,
) -> None:
	res_out.parent.mkdir(parents=True, exist_ok=True)
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	cmd = ["wine", str(XP_ROOT / "tools/x86/rc.exe"), "/r", "/d_PPC_=1", "/d_M_PPC=1", "/dPPC=1"]
	for d in (defs or []):
		cmd.append(f"/d{d}")
	for inc in inc_dirs:
		cmd.append(f"/i{win_path(inc)}")
	cmd += ["/fo", win_path(res_out), win_path(rc_in)]
	r = subprocess.run(cmd, env=env, cwd=cwd, capture_output=True, text=True)
	if r.returncode != 0:
		raise RuntimeError(f"rc.exe failed for {rc_in}:\n{r.stdout}\n{r.stderr}")
	raw = res_out.read_bytes()
	if len(raw) % 4 != 0:
		res_out.write_bytes(raw + b"\x00" * (4 - (len(raw) % 4)))


def rc_sdk_incs() -> list[Path]:
	return [
		XP_ROOT / "shell/inc",
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/base/inc",
		XP_ROOT / "public/internal/multimedia/inc",
		XP_ROOT / "public/internal/ds/inc",
		XP_ROOT / "public/internal/termsrv/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
		XP_ROOT / "public/oak/inc",
		XP_ROOT / "public/ddk/inc",
	]


def build_wrapped_rc(
	tag: str,
	rc_src: Path,
	res_out: Path,
	extra_incs: list[Path],
	defs: list[str],
	manifest_spec: tuple[str, str, int] | None = None,
	force: bool = False,
	preamble: str = "",
) -> None:
	if res_out.exists() and not force:
		return
	gdir = GEN_LOCAL_DIR / tag
	gdir.mkdir(parents=True, exist_ok=True)
	lines = []
	if preamble:
		lines.append(preamble)
	rc_text = rc_src.read_text(errors="replace")
	for line in rc_text.splitlines():
		stripped = line.strip()
		if stripped.lower().startswith("rcinclude "):
			inc_target = stripped.split(None, 1)[1].strip().strip('"')
			lines.append(f'#include "{inc_target}"')
		else:
			lines.append(line)
	if manifest_spec is not None:
		asm_name, desc, res_id = manifest_spec
		mpath = gdir / f"{tag}.manifest"
		write_if_changed(mpath, make_comctl_v6_manifest(asm_name, desc))
		lines.append(f'{res_id} 24 "{win_path(mpath).replace(chr(92), chr(92) * 2)}"')
	wrap_rc = gdir / f"{tag}_wrap.rc"
	write_if_changed(wrap_rc, "\n".join(lines) + "\n")
	compile_rc_wine(
		wrap_rc,
		res_out,
		[gdir, rc_src.parent] + extra_incs + rc_sdk_incs(),
		defs=defs,
		cwd=rc_src.parent,
	)


def verify_imports(binaries: list[Path]) -> int:
	exports_by_dll: dict[str, set[str]] = {}
	ordinals_by_dll: dict[str, set[int]] = {}
	for dll in sorted(OUT_DIR.glob("*.dll")):
		key = dll.name.lower()
		r = subprocess.run([str(LLVM_READOBJ), "--coff-exports", str(dll)], capture_output=True, text=True)
		names: set[str] = set()
		ords: set[int] = set()
		for line in r.stdout.splitlines():
			s = line.strip()
			if s.startswith("Name:"):
				n = s.split(":", 1)[1].strip()
				if n:
					names.add(n)
			elif s.startswith("Ordinal:"):
				try:
					ords.add(int(s.split(":", 1)[1].strip()))
				except ValueError:
					pass
		exports_by_dll[key] = names
		ordinals_by_dll[key] = ords

	bad = 0
	for b in binaries:
		r = subprocess.run([str(LLVM_READOBJ), "--coff-imports", str(b)], capture_output=True, text=True)
		cur_dll = None
		missing: list[str] = []
		total = 0
		for line in r.stdout.splitlines():
			s = line.strip()
			if s.startswith("Name:"):
				cur_dll = s.split(":", 1)[1].strip().lower()
			elif s.startswith("Symbol:") and cur_dll:
				total += 1
				sym = s.split(":", 1)[1].strip()
				if sym.startswith("(") and sym.endswith(")"):
					ord_num = int(sym[1:-1])
					if cur_dll not in exports_by_dll:
						missing.append(f"{cur_dll}!#{ord_num} (DLL missing)")
					elif ord_num not in ordinals_by_dll[cur_dll]:
						missing.append(f"{cur_dll}!#{ord_num}")
				else:
					sym_name = sym.split(" (", 1)[0].strip()
					if cur_dll not in exports_by_dll:
						missing.append(f"{cur_dll}!{sym_name} (DLL missing)")
					elif sym_name.startswith("#"):
						ord_num = int(sym_name[1:])
						if ord_num not in ordinals_by_dll[cur_dll]:
							missing.append(f"{cur_dll}!#{ord_num}")
					elif sym_name not in exports_by_dll[cur_dll]:
						missing.append(f"{cur_dll}!{sym_name}")
		if missing:
			bad += len(missing)
			print(f"[verify] FAIL {b.name}: {len(missing)}/{total} unresolved:")
			for m in missing[:25]:
				print(f"  - {m}")
		else:
			print(f"[verify] OK   {b.name} ({b.stat().st_size:,} bytes, {total}/{total} imports verified)")
	return bad


def main() -> int:
	parser = argparse.ArgumentParser(description="Build Windows XP SP1 PowerPC Control Panel Applets")
	parser.add_argument("--clean", action="store_true")
	parser.add_argument("--regen-rc", action="store_true")
	parser.add_argument("--only", nargs="*", help="Subset of targets (e.g. main access intl)")
	args = parser.parse_args()

	if args.clean:
		for p in (OBJ_DIR, GEN_LOCAL_DIR):
			if p.exists():
				shutil.rmtree(p)

	ninja_lines = [
		"# Auto-generated by build_cpls.py",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"link = {LLD_LINK}",
		"",
		"rule cc",
		"  command = $cc $flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule cxx",
		"  command = $cxx $flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"",
		"rule link_pe",
		"  command = $link $lflags @$rsp /out:$out",
		"  rspfile = $rsp",
		"  rspfile_content = $in_newline",
		"  description = LINK $out",
		"",
	]

	inc_sdk_flags = [f"-I{d}" for d in SDK_INCLUDES]

	def add_compile(src: Path, obj: Path, flags: list[str], kind: str) -> Path:
		obj.parent.mkdir(parents=True, exist_ok=True)
		ninja_lines.append(f"build {esc(str(obj))}: {kind} {esc(str(src))}")
		ninja_lines.append(f"  flags = {qflags(flags)}")
		return obj

	def add_link(
		out_path: Path,
		inputs: list[Path],
		lflags: list[str],
		rsp_name: str,
		extra_outs: list[Path] | None = None,
	) -> None:
		outs = esc(str(out_path))
		if extra_outs:
			outs += " | " + " ".join(esc(str(p)) for p in extra_outs)
		ins = " ".join(esc(str(p)) for p in inputs)
		ninja_lines.append(f"build {outs}: link_pe {ins}")
		ninja_lines.append(f"  lflags = {qflags(lflags)}")
		ninja_lines.append(f"  rsp = {esc(str(OBJ_DIR / rsp_name))}")

	cpl_stubs_obj = add_compile(
		STUBS_DIR / "cpl_stubs.c",
		OBJ_DIR / "cpl_stubs.obj",
		BASE_FLAGS + C_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE"] + inc_sdk_flags,
		"cc",
	)

	targets: dict[str, Path] = {}
	want = set(args.only) if args.only else None

	def enabled(name: str) -> bool:
		return want is None or name in want

	# --- 1. main.cpl (Mouse & Keyboard Properties) ---
	if enabled("main"):
		src_dir = XP_ROOT / "shell/cpls/main"
		res = OBJ_DIR / "main" / "main.res"
		build_wrapped_rc(
			"main",
			src_dir / "main.rc",
			res,
			[src_dir],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
			manifest_spec=("Microsoft.Windows.Shell.main", "Mouse and Keyboard Control Panel", 124),
			force=args.regen_rc,
		)
		main_gen = GEN_LOCAL_DIR / "main"
		main_h_txt = (src_dir / "main.h").read_text(errors="replace").replace(
			"#include <windows.h>",
			"#include <windows.h>\n#include <winuserp.h>",
			1,
		)
		write_if_changed(main_gen / "main.h", main_h_txt)
		flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", "-D_COMCTL32_", "-D_COMDLG32_", f"-I{main_gen}", f"-I{src_dir}", "-include", str(main_gen / "main.h")]
			+ inc_sdk_flags
		)
		objs = [
			add_compile(src_dir / f, OBJ_DIR / "main" / f"{Path(f).stem}.obj", flags, "cc")
			for f in [
				"drvaplet.c", "keybd.c", "keybdspd.c", "main.c",
				"mouse.c", "mousebut.c", "mousectl.c", "mousemov.c",
				"mouseptr.c", "mousewhl.c", "util.c",
			]
		]
		objs.append(cpl_stubs_obj)
		main_def = main_gen / "main.def"
		write_if_changed(main_def, "LIBRARY MAIN\nEXPORTS\n\tCPlApplet\n")
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6BB00000", "/entry:LibMain",
			f"/def:{main_def}",
			"/noimplib",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		out_cpl = OUT_DIR / "main.cpl"
		add_link(
			out_cpl,
			objs + [
				res,
				SH32_DIR / "obj/lib_shfusion.lib",
				SH32_DIR / "obj/lib_stock.lib",
				SH32_DIR / "obj/lib_guids.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shlwapip.lib",
				LIB_DIR / "shell32p.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"main.link.rsp",
		)
		targets["main"] = out_cpl

	# --- 2. access.cpl (Accessibility Options) ---
	if enabled("access"):
		src_dir = XP_ROOT / "shell/osshell/cpls/access"
		res = OBJ_DIR / "access" / "access.res"
		build_wrapped_rc(
			"access",
			src_dir / "access.rc",
			res,
			[src_dir],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE", "AFX_RESOURCE_DLL", "AFX_TARG_ENU"],
			manifest_spec=("Microsoft.Windows.Shell.access", "Accessibility Options", 123),
			force=args.regen_rc,
		)
		acc_gen = GEN_LOCAL_DIR / "access"
		acc_gen.mkdir(parents=True, exist_ok=True)
		acc_h = acc_gen / "Access.h"
		if not acc_h.exists():
			acc_h.symlink_to(src_dir / "access.h")
		flags = BASE_FLAGS + C_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE", f"-I{acc_gen}", f"-I{src_dir}"] + inc_sdk_flags
		objs = [
			add_compile(src_dir / f, OBJ_DIR / "access" / f"{Path(f).stem}.obj", flags, "cc")
			for f in [
				"access.c", "accrare.c", "display.c", "fltrkeys.c",
				"general.c", "keybd.c", "main.c", "mouse.c",
				"reg.c", "serlkey.c", "sound.c", "stkykey.c", "tgglkeys.c",
			]
		]
		objs.append(cpl_stubs_obj)
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6BC00000", "/entry:DllMain",
			f"/def:{src_dir / 'access.def'}",
			"/noimplib",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		out_cpl = OUT_DIR / "access.cpl"
		add_link(
			out_cpl,
			objs + [
				res,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "comctl32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"access.link.rsp",
		)
		targets["access"] = out_cpl

	# --- 3. intl.cpl (Regional and Language Options) ---
	if enabled("intl"):
		src_dir = XP_ROOT / "shell/osshell/cpls/intl"
		res = OBJ_DIR / "intl" / "intl.res"
		build_wrapped_rc(
			"intl",
			src_dir / "intl.rc",
			res,
			[src_dir],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.Intl", "Regional and Language Options", 123),
			force=args.regen_rc,
		)
		intl_gen = GEN_LOCAL_DIR / "intl"
		# util.c and intl.h contain CP1252 currency sign (0xA4) inside wide literals; convert to UTF-8.
		util_utf8 = intl_gen / "util.c"
		intl_h_utf8 = intl_gen / "intl.h"
		regdlg_c = intl_gen / "regdlg.c"
		write_if_changed(util_utf8, (src_dir / "util.c").read_bytes().decode("cp1252"))
		write_if_changed(intl_h_utf8, (src_dir / "intl.h").read_bytes().decode("cp1252"))
		# Fix XP SP1 bug in regdlg.c:680 (`while(dwIndex >= dwItemCount)` spins 2^32 times when list is empty).
		write_if_changed(
			regdlg_c,
			(src_dir / "regdlg.c").read_text(errors="replace").replace(
				"while(dwIndex >= dwItemCount)",
				"while(dwIndex < dwItemCount)",
				1,
			),
		)
		flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", f"-I{intl_gen}", f"-I{src_dir}"]
			+ inc_sdk_flags
		)
		objs = [
			add_compile(
				util_utf8 if f == "util.c" else (regdlg_c if f == "regdlg.c" else (src_dir / f)),
				OBJ_DIR / "intl" / f"{Path(f).stem}.obj",
				flags,
				"cc",
			)
			for f in [
				"advdlg.c", "curdlg.c", "datedlg.c", "intl.c",
				"langdlg.c", "numdlg.c", "regdlg.c", "sortdlg.c",
				"timedlg.c", "util.c",
			]
		]
		objs.append(cpl_stubs_obj)
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6BD00000", "/entry:LibMain",
			f"/def:{src_dir / 'intl.def'}",
			"/noimplib",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		out_cpl = OUT_DIR / "intl.cpl"
		add_link(
			out_cpl,
			objs + [
				res,
				SH32_DIR / "obj/lib_guids.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "comctl32.lib",
				LIB_DIR / "shlwapi.lib",
				LIB_DIR / "shell32.lib",
				LIB_DIR / "ole32.lib",
				LIB_DIR / "oleaut32.lib",
				LIB_DIR / "user32p.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernl32p.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"intl.link.rsp",
		)
		targets["intl"] = out_cpl

	# --- 4. sysdm.cpl (System Properties) ---
	if enabled("sysdm"):
		src_dir = XP_ROOT / "shell/cpls/system"
		res = OBJ_DIR / "sysdm" / "sysdm.res"
		build_wrapped_rc(
			"sysdm",
			src_dir / "sysdm.rc",
			res,
			[src_dir, XP_ROOT / "public/internal/admin/inc"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
			manifest_spec=("Microsoft.Windows.Shell.sysdm", "System Properties", 123),
			force=args.regen_rc,
		)
		sys_gen = GEN_LOCAL_DIR / "sysdm"
		sys_gen.mkdir(parents=True, exist_ok=True)
		syspart_c = sys_gen / "syspart.c"
		write_if_changed(
			syspart_c,
			(src_dir / "syspart.c").read_text(errors="replace")
			.replace("(PVOID)DriveLayout = p;", "DriveLayout = (PDRIVE_LAYOUT_INFORMATION)p;")
			.replace("(FARPROC)NtOpenSymLinkRoutine =", "NtOpenSymLinkRoutine = (PVOID)")
			.replace("(FARPROC)NtQuerSymLinkRoutine =", "NtQuerSymLinkRoutine = (PVOID)")
			.replace("(FARPROC)NtOpenDirRoutine =", "NtOpenDirRoutine = (PVOID)")
			.replace("(FARPROC)NtQuerDirRoutine =", "NtQuerDirRoutine = (PVOID)"),
		)
		virtual_c = sys_gen / "virtual.c"
		write_if_changed(
			virtual_c,
			(src_dir / "virtual.c").read_text(errors="replace").replace(
				"((LPBYTE) pCurrentPagefile) += pCurrentPagefile->NextEntryOffset;",
				"pCurrentPagefile = (PSYSTEM_PAGEFILE_INFORMATION)((LPBYTE)pCurrentPagefile + pCurrentPagefile->NextEntryOffset);",
			),
		)
		sys_incs = [f"-I{sys_gen}", f"-I{src_dir}"] + inc_sdk_flags
		c_flags = BASE_FLAGS + C_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE", "-D_WINSCARD_H_"] + sys_incs
		cxx_flags = BASE_FLAGS + CXX_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE", "-D_WINSCARD_H_"] + sys_incs
		objs = []
		for f in [
			"sysdm.c", "sid.c", "debug.c", "util.c", "hardware.c", "hwprof.c",
			"advanced.c", "perf.c", "virtual.c", "envvar.c", "edtenvar.c",
			"startup.c", "strtlst.c", "syspart.c", "crashdmp.c",
		]:
			src_f = syspart_c if f == "syspart.c" else (virtual_c if f == "virtual.c" else (src_dir / f))
			objs.append(add_compile(src_f, OBJ_DIR / "sysdm" / f"{Path(f).stem}.obj", c_flags, "cc"))
		for f in ["general.cpp", "profile.cpp", "netid.cpp", "pfrscpl.cpp", "srcfg.cpp", "visualfx.cpp"]:
			objs.append(add_compile(src_dir / f, OBJ_DIR / "sysdm" / f"{Path(f).stem}.obj", cxx_flags, "cxx"))
		objs.append(add_compile(SH32_DIR / "stubs/new_array.cpp", OBJ_DIR / "sysdm" / "new_array.obj", cxx_flags, "cxx"))
		objs.append(add_compile(STUBS_DIR / "sysdm_stubs.cpp", OBJ_DIR / "sysdm" / "sysdm_stubs.obj", cxx_flags, "cxx"))
		objs.append(cpl_stubs_obj)
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6BE00000", "/entry:DllInitialize",
			f"/def:{src_dir / 'sysdm.def'}",
			"/noimplib", "/errorlimit:0",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		out_cpl = OUT_DIR / "sysdm.cpl"
		add_link(
			out_cpl,
			objs + [
				res,
				SH32_DIR / "obj/lib_stock.lib",
				SH32_DIR / "obj/lib_guids.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shlwapip.lib",
				LIB_DIR / "comctlp.lib",
				LIB_DIR / "comdlg32.lib",
				LIB_DIR / "ole32.lib",
				LIB_DIR / "oleaut32.lib",
				LIB_DIR / "rpcrt4.lib",
				LIB_DIR / "shell32p.lib",
				LIB_DIR / "user32p.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"sysdm.link.rsp",
		)
		targets["sysdm"] = out_cpl

	# --- 5. mmsys.cpl (Sounds and Audio Devices) ---
	if enabled("mmsys"):
		src_dir = XP_ROOT / "shell/osshell/control/mmsys"
		mm_parent = src_dir.parent
		res = OBJ_DIR / "mmsys" / "mmse.res"
		build_wrapped_rc(
			"mmsys",
			src_dir / "mmse.rc",
			res,
			[src_dir, mm_parent / "h", mm_parent / "main", mm_parent / "multimed", XP_ROOT / "multimedia/inc"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE", "FIX_BUG_15451", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
			manifest_spec=("Microsoft.Windows.Shell.mmsys", "Sounds and Audio Devices", 123),
			force=args.regen_rc,
		)
		mm_gen = GEN_LOCAL_DIR / "mmsys"
		mm_gen.mkdir(parents=True, exist_ok=True)
		mm_incs = [
			f"-I{mm_gen}", f"-I{src_dir}",
			f"-I{mm_parent / 'h'}", f"-I{mm_parent / 'main'}", f"-I{mm_parent / 'multimed'}",
			f"-I{XP_ROOT / 'multimedia/inc'}",
		] + inc_sdk_flags
		c_flags = BASE_FLAGS + C_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE", "-DFIX_BUG_15451"] + mm_incs
		cxx_flags = BASE_FLAGS + CXX_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE", "-DFIX_BUG_15451"] + mm_incs
		mmse_c = mm_gen / "mmse.c"
		write_if_changed(
			mmse_c,
			(src_dir / "mmse.c").read_text(errors="replace").replace(
				"(LPSHELLPROPSHEETEXT)*ppvOut = &this->pse;",
				"*ppvOut = &this->pse;",
			),
		)
		objs = []
		for f in [
			"mmcpl.c", "scheme.c", "sound.c", "sndfile.c", "sndsel.c", "mmse.c",
			"utils.c", "dib.c", "dispfram.c", "video.c", "cdaudio.c", "midi.c",
			"class.c", "msacmcpl.c", "drivers.c", "mmdriver.c", "install.c",
			"remove.c", "add.c", "infparse.c", "copy.c", "filecopy.c",
			"dmproppg.c", "trayvol.c", "legcyinf.c", "debug.c", "volume.c",
			"multchan.c", "voicecpl.c",
		]:
			src_f = mmse_c if f == "mmse.c" else (src_dir / f)
			objs.append(add_compile(src_f, OBJ_DIR / "mmsys" / f"{Path(f).stem}.obj", c_flags, "cc"))
		for f in ["advaudio.cpp", "dslevel.cpp", "perfpage.cpp", "speakers.cpp", "roland.cpp", "effects.cpp", "gfxui.cpp"]:
			objs.append(add_compile(src_dir / f, OBJ_DIR / "mmsys" / f"{Path(f).stem}.obj", cxx_flags, "cxx"))
		objs.append(add_compile(SH32_DIR / "stubs/new_array.cpp", OBJ_DIR / "mmsys" / "new_array.obj", cxx_flags, "cxx"))
		objs.append(cpl_stubs_obj)
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6BF00000", "/entry:DllInitialize",
			f"/def:{src_dir / 'mmsys.def'}",
			"/noimplib", "/errorlimit:0",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		out_cpl = OUT_DIR / "mmsys.cpl"
		add_link(
			out_cpl,
			objs + [
				res,
				SH32_DIR / "obj/lib_stock.lib",
				SH32_DIR / "obj/lib_guids.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shlwapip.lib",
				LIB_DIR / "winmm.lib",
				LIB_DIR / "comctlp.lib",
				LIB_DIR / "comdlg32.lib",
				LIB_DIR / "ole32.lib",
				LIB_DIR / "oleaut32.lib",
				LIB_DIR / "shell32p.lib",
				LIB_DIR / "user32p.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"mmsys.link.rsp",
		)
		targets["mmsys"] = out_cpl

	# Helper: auto-generate case-insensitive header shims for mixed-case #include "..."
	def make_ci_shims(scan_dirs: list[Path], search_dirs: list[Path], shim_dir: Path) -> None:
		shim_dir.mkdir(parents=True, exist_ok=True)
		by_lower: dict[str, Path] = {}
		for d in search_dirs:
			if d.exists():
				for f in d.iterdir():
					if f.is_file() and f.name.lower() not in by_lower:
						by_lower[f.name.lower()] = f
		inc_re = re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]', re.MULTILINE)
		for sd in scan_dirs:
			if not sd.exists():
				continue
			for src in sd.iterdir():
				if src.is_file() and src.suffix.lower() in (".c", ".cpp", ".cxx", ".h", ".hxx", ".rc"):
					txt = src.read_text(errors="replace")
					for m in inc_re.finditer(txt):
						raw = m.group(1).replace("\\", "/")
						if "/" in raw:
							continue
						target = by_lower.get(raw.lower())
						if target is not None and target.name != raw:
							dst = shim_dir / raw
							if not dst.exists() and not dst.is_symlink():
								dst.symlink_to(target)

	# --- 6. desk.cpl (Display Properties) ---
	if enabled("desk"):
		src_dir = XP_ROOT / "shell/cpls/desknt5"
		desk_gen = GEN_LOCAL_DIR / "desk"
		desk_gen.mkdir(parents=True, exist_ok=True)
		make_ci_shims([src_dir], [src_dir, src_dir.parent / "common", XP_ROOT / "shell/inc"], desk_gen / "ci")
		res = OBJ_DIR / "desk" / "desk.res"
		build_wrapped_rc(
			"desk",
			src_dir / "desk.rc",
			res,
			[desk_gen / "ci", src_dir, src_dir.parent / "common"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
			manifest_spec=("Microsoft.Windows.Shell.desk", "Display Properties", 124),
			force=args.regen_rc,
		)
		# Preprocess desk.src -> desk.def
		desk_def = desk_gen / "desk.def"
		r_def = subprocess.run(
			[str(CLANG), "-E", "-P", "-x", "c", "-DWINNT=1", str(src_dir / "desk.src")],
			capture_output=True, text=True, check=True,
		)
		write_if_changed(desk_def, r_def.stdout)
		desk_incs = [
			f"-I{desk_gen / 'ci'}", f"-I{desk_gen}", f"-I{src_dir}",
			f"-I{src_dir.parent / 'common'}",
			f"-I{XP_ROOT / 'shell/inc/stubs'}",
		] + inc_sdk_flags
		cxx_flags = BASE_FLAGS + CXX_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE", "-D_COMCTL32_", "-D_COMDLG32_", "-D_WINSCARD_H_"] + desk_incs
		deskcmmn_wrap = desk_gen / "deskcmmn.cpp"
		write_if_changed(
			deskcmmn_wrap,
			f'#include "precomp.h"\n#include "{src_dir.parent / "common/deskcmmn.cpp"}"\n',
		)
		objs = [
			add_compile(
				deskcmmn_wrap if f == "deskcmmn.cpp" else (src_dir / f),
				OBJ_DIR / "desk" / f"{Path(f).stem}.obj",
				cxx_flags,
				"cxx",
			)
			for f in ["backdlg.cpp", "debug.cpp", "desk.cpp", "deskcmmn.cpp", "init.cpp", "install2.cpp", "ocpage.cpp", "util.cpp"]
		]
		objs.append(add_compile(SH32_DIR / "stubs/new_array.cpp", OBJ_DIR / "desk" / "new_array.obj", cxx_flags, "cxx"))
		objs.append(cpl_stubs_obj)
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6C000000", "/entry:DllInitialize",
			f"/def:{desk_def}",
			"/noimplib", "/errorlimit:0",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		out_cpl = OUT_DIR / "desk.cpl"
		add_link(
			out_cpl,
			objs + [
				res,
				SH32_DIR / "obj/lib_shfusion.lib",
				SH32_DIR / "obj/lib_stock.lib",
				SH32_DIR / "obj/lib_guids.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "ole32.lib",
				LIB_DIR / "oleaut32.lib",
				LIB_DIR / "shlwapip.lib",
				LIB_DIR / "shell32p.lib",
				LIB_DIR / "user32p.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"desk.link.rsp",
		)
		targets["desk"] = out_cpl

	# --- 7. themeui.dll (Display Properties Themes/Appearance/Screen Saver/Settings UI) ---
	if enabled("themeui"):
		src_dir = XP_ROOT / "shell/themes/themeui"
		tui_gen = GEN_LOCAL_DIR / "themeui"
		tui_gen.mkdir(parents=True, exist_ok=True)
		make_ci_shims(
			[src_dir],
			[
				src_dir, SH32_DIR / "gen", XP_ROOT / "shell/themes/inc",
				XP_ROOT / "shell/inc", XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/internal/ds/inc",
			],
			tui_gen / "ci",
		)
		# Generate theme.tlb via Wine midl.exe if missing
		theme_tlb = tui_gen / "theme.tlb"
		if not theme_tlb.exists():
			env = os.environ.copy()
			env["DISPLAY"] = ""
			env["WINEDEBUG"] = "-all"
			env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
			midl_cmd = [
				"wine", str(XP_ROOT / "tools/x86/midl.exe"),
				"/env", "win32", "/Oicf", "/Zp8", "/oldnames", "/char", "unsigned",
				"/ms_ext", "/c_ext", "/DMIDL_PASS",
				"/DWIN32=300", "/D_WIN32=1", "/D_M_PPC", "/D_PPC_=1",
				"/I", win_path(XP_ROOT / "shell/published/inc"),
				"/I", win_path(XP_ROOT / "public/sdk/inc"),
				"/I", win_path(XP_ROOT / "public/internal/shell/inc"),
				"/I", win_path(XP_ROOT / "public/internal/windows/inc"),
				"/header", "nul", "/iid", "nul", "/proxy", "nul", "/dlldata", "nul",
				"/tlb", win_path(theme_tlb),
				"theme.idl",
			]
			r_midl = subprocess.run(midl_cmd, cwd=XP_ROOT / "shell/published/inc", env=env, capture_output=True, text=True)
			if r_midl.returncode != 0:
				raise RuntimeError(f"midl failed for theme.idl:\n{r_midl.stdout}\n{r_midl.stderr}")
		# Copy selfreg.inx -> selfreg_themeui.inf for resource.rc
		inf_dst = tui_gen / "selfreg_themeui.inf"
		if not inf_dst.exists():
			shutil.copy2(src_dir / "selfreg.inx", inf_dst)
		res = OBJ_DIR / "themeui" / "resource.res"
		build_wrapped_rc(
			"themeui",
			src_dir / "resource.rc",
			res,
			[tui_gen, tui_gen / "ci", src_dir, XP_ROOT / "shell/themes/inc"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
			manifest_spec=("Microsoft.Windows.Shell.ThemeUI", "Windows Theme API", 124),
			force=args.regen_rc,
		)
		# Symlink-stage themeui sources so local patches to priv.h and 3 .cpp files take effect
		tui_stage = tui_gen / "src"
		tui_stage.mkdir(parents=True, exist_ok=True)
		tui_overrides = {
			"priv.h": (src_dir / "priv.h").read_text(errors="replace").replace(
				"#include <atlbase.h>",
				"#include <windows.h>\n#include <ole2.h>\n#include <cguid.h>\n#include <atlbase.h>",
				1,
			),
			"baseappearpg.cpp": (src_dir / "baseappearpg.cpp").read_text(errors="replace").replace(
				"        for (int nIndex = 0; nIndex < nCount; nIndex++)",
				"        int nIndex;\n        for (nIndex = 0; nIndex < nCount; nIndex++)",
				1,
			),
			"screensaverpg.cpp": (src_dir / "screensaverpg.cpp").read_text(errors="replace").replace(
				"    static idCtrls[] =",
				"    static int idCtrls[] =",
				1,
			),
			"settingspg.cpp": (src_dir / "settingspg.cpp").read_text(errors="replace").replace("\r\n", "\n").replace(
				"    int i;\n\n    for (ULONG iDevice = 0; iDevice < _NumDevices; iDevice++)",
				"    int i;\n    ULONG iDevice;\n\n    for (iDevice = 0; iDevice < _NumDevices; iDevice++)",
				1,
			).replace(
				"CSettingsPage::_HandleHScroll(HWND hwndTB, int iCode, int iPos)",
				"BOOL CSettingsPage::_HandleHScroll(HWND hwndTB, int iCode, int iPos)",
				1,
			),
			"themepg.cpp": (src_dir / "themepg.cpp").read_text(errors="replace").replace(
				"wnsprintf(szDisplayName, ARRAYSIZE(szDisplayName), szTemplate, bstrDisplayName);",
				"wnsprintf(szDisplayName, ARRAYSIZE(szDisplayName), szTemplate, (BSTR)bstrDisplayName);",
				1,
			).replace(
				"EMPTYSTR_FORNULL(bstrPath)",
				"EMPTYSTR_FORNULL((BSTR)bstrPath)",
			),
			"dllmain.cpp": (src_dir / "dllmain.cpp").read_text(errors="replace").replace(
				"    static s_hresOle = E_FAIL;",
				"    static HRESULT s_hresOle = E_FAIL;",
				1,
			),
		}
		ov_l = {k.lower() for k in tui_overrides}
		for e in src_dir.iterdir():
			if e.is_file() and e.name.lower() not in ov_l:
				dst = tui_stage / e.name
				if not dst.exists() and not dst.is_symlink():
					dst.symlink_to(e)
		for k, text in tui_overrides.items():
			write_if_changed(tui_stage / k, text)

		tui_incs = [
			f"-I{tui_gen / 'ci'}", f"-I{tui_stage}", f"-I{tui_gen}", f"-I{src_dir}",
			f"-I{XP_ROOT / 'shell/themes/inc'}",
			f"-I{XP_ROOT / 'shell/inc/stubs'}",
		] + inc_sdk_flags
		cxx_flags = (
			BASE_FLAGS + CXX_ONLY_FLAGS
			+ [
				"-DUNICODE", "-D_UNICODE", "-D_USRDLL",
				"-D_COMCTL32_", "-D_COMDLG32_",
				"-D_ATL_STATIC_REGISTRY", "-D_ATL_MIN_CRT", "-D_ATL_NO_EXCEPTIONS",
				"-D_WINSCARD_H_",
			]
			+ tui_incs
		)
		tui_sources = [
			"advappearpg.cpp", "advdlg.cpp", "appscheme.cpp", "appstyle.cpp", "appsize.cpp",
			"baseappearpg.cpp", "classfactory.cpp", "color2.cpp", "colorpic.cpp", "coverwnd.cpp",
			"custfont.cpp", "debug.cpp", "deskcmmn.cpp", "displaysettings.cpp", "dllreg.cpp",
			"dllmain.cpp", "dragsize.cpp", "effectsadvpg.cpp", "effectsbasepg.cpp", "enumunknown.cpp",
			"exe.cpp", "fake.cpp", "fontfix.cpp", "general.cpp", "guids.cpp", "ntreg.cpp",
			"previewsm.cpp", "previewth.cpp", "regutil.cpp", "screenresfixer.cpp", "screensaverpg.cpp",
			"settings.cpp", "settingspg.cpp", "stgtheme.cpp", "store.cpp", "themefile.cpp",
			"themepg.cpp", "themeutils.cpp", "thsettingspg.cpp", "thscheme.cpp", "thstyle.cpp",
			"thsize.cpp", "util.cpp",
		]
		objs = [
			add_compile(tui_stage / f, OBJ_DIR / "themeui" / f"{Path(f).stem}.obj", cxx_flags, "cxx")
			for f in tui_sources
		]
		objs.append(add_compile(SH32_DIR / "stubs/new_array.cpp", OBJ_DIR / "themeui" / "new_array.obj", cxx_flags, "cxx"))
		objs.append(SH32_DIR / "obj/stub_atl_ppc.obj")
		objs.append(cpl_stubs_obj)
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x71200000", "/entry:DllEntry",
			f"/def:{src_dir / 'themeui.def'}",
			"/noimplib", "/errorlimit:0",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		out_dll = OUT_DIR / "themeui.dll"
		add_link(
			out_dll,
			objs + [
				res,
				BUILD_ROOT / "uxtheme/obj/themeldr.lib",
				SH32_DIR / "obj/lib_shfusion.lib",
				SH32_DIR / "obj/lib_stock.lib",
				SH32_DIR / "obj/lib_guids.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "uxthemep.lib",
				LIB_DIR / "msimg32.lib",
				LIB_DIR / "winmm.lib",
				LIB_DIR / "ole32.lib",
				LIB_DIR / "oleaut32.lib",
				LIB_DIR / "shlwapip.lib",
				LIB_DIR / "shell32p.lib",
				LIB_DIR / "user32p.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"themeui.link.rsp",
		)
		targets["themeui"] = out_dll

	# --- 8. powrprof.dll (Power Profile Helper) ---
	powrprof_dll = OUT_DIR / "powrprof.dll"
	powrprof_lib = LIB_DIR / "powrprof.lib"
	if enabled("powrprof") or enabled("batmeter") or enabled("powercfg"):
		src_dir = XP_ROOT / "shell/osshell/cpls/powrprof"
		res = OBJ_DIR / "powrprof" / "powrprof.res"
		build_wrapped_rc(
			"powrprof",
			src_dir / "powrprof.rc",
			res,
			[src_dir],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE"],
			force=args.regen_rc,
		)
		flags = BASE_FLAGS + C_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE", "-D_WINSCARD_H_", f"-I{src_dir}"] + inc_sdk_flags
		objs = [
			add_compile(src_dir / f, OBJ_DIR / "powrprof" / f"{Path(f).stem}.obj", flags, "cc")
			for f in ["powrprof.c", "reghelp.c", "merge.c", "debug.c"]
		]
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6C100000", "/entry:DllInitialize",
			f"/def:{src_dir / 'powrprof.def'}",
			f"/implib:{powrprof_lib}",
			"/errorlimit:0",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		add_link(
			powrprof_dll,
			objs + [
				res,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"powrprof.link.rsp",
			extra_outs=[powrprof_lib],
		)
		if enabled("powrprof"):
			targets["powrprof"] = powrprof_dll

	# --- 9. batmeter.dll (Battery Meter Helper for Power Options) ---
	batmeter_dll = OUT_DIR / "batmeter.dll"
	batmeter_lib = LIB_DIR / "batmeter.lib"
	if enabled("batmeter") or enabled("powercfg"):
		src_dir = XP_ROOT / "shell/osshell/cpls/batmeter"
		bm_gen = GEN_LOCAL_DIR / "batmeter"
		bm_gen.mkdir(parents=True, exist_ok=True)
		res = OBJ_DIR / "batmeter" / "batmeter.res"
		build_wrapped_rc(
			"batmeter",
			src_dir / "batmeter.rc",
			res,
			[src_dir, XP_ROOT / "shell/osshell/cpls/powrprof"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.Shell.batmeter", "Battery Meter Helper DLL", 124),
			force=args.regen_rc,
		)
		bm_def = bm_gen / "batmeter.def"
		write_if_changed(bm_def, (src_dir / "batmeter.src").read_text(errors="replace"))
		pwrmn_link = bm_gen / "PwrMn_cs.h"
		if not pwrmn_link.exists():
			pwrmn_link.symlink_to(XP_ROOT / "shell/osshell/cpls/powercfg/pwrmn_cs.h")
		batmeter_c = bm_gen / "batmeter.c"
		write_if_changed(
			batmeter_c,
			(src_dir / "batmeter.c").read_text(errors="replace").replace(
				'#include "..\\powercfg\\PwrMn_cs.h"',
				'#include "PwrMn_cs.h"',
			).replace(
				"        else {\n"
				"            if (SystemParametersInfo(SPI_GETLOWPOWERACTIVE, 0, &dummy, 0)) {\n"
				"                return TRUE;\n"
				"            }\n"
				"        }\n"
				"    }\n"
				"    return FALSE;",
				"        return TRUE;\n"
				"    }\n"
				"    return FALSE;",
				1,
			),
		)
		flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", "-D_COMCTL32_", "-D_COMDLG32_", "-D_WINSCARD_H_", f"-I{bm_gen}", f"-I{src_dir}", f"-I{XP_ROOT / 'shell/osshell/cpls/powrprof'}"]
			+ inc_sdk_flags
		)
		objs = [
			add_compile(
				batmeter_c if f == "batmeter.c" else (src_dir / f),
				OBJ_DIR / "batmeter" / f"{Path(f).stem}.obj",
				flags,
				"cc",
			)
			for f in ["batmeter.c", "batstate.c", "details.c"]
		]
		objs.append(cpl_stubs_obj)
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6C200000", "/entry:DllInitialize",
			f"/def:{bm_def}",
			f"/implib:{batmeter_lib}",
			"/errorlimit:0",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		add_link(
			batmeter_dll,
			objs + [
				res,
				powrprof_lib,
				SH32_DIR / "obj/lib_shfusion.lib",
				SH32_DIR / "obj/lib_stock.lib",
				SH32_DIR / "obj/lib_guids.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shlwapi.lib",
				LIB_DIR / "shell32p.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"batmeter.link.rsp",
			extra_outs=[batmeter_lib],
		)
		if enabled("batmeter"):
			targets["batmeter"] = batmeter_dll

	# --- 10. powercfg.cpl (Power Options) ---
	if enabled("powercfg"):
		src_dir = XP_ROOT / "shell/osshell/cpls/powercfg"
		pc_gen = GEN_LOCAL_DIR / "powercfg"
		pc_gen.mkdir(parents=True, exist_ok=True)
		res = OBJ_DIR / "powercfg" / "powercfg.res"
		build_wrapped_rc(
			"powercfg",
			src_dir / "powercfg.rc",
			res,
			[src_dir, XP_ROOT / "shell/osshell/cpls/batmeter", XP_ROOT / "shell/osshell/cpls/powrprof"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
			manifest_spec=("Microsoft.Windows.Shell.powercfg", "Power Options", 124),
			force=args.regen_rc,
		)
		pc_def = pc_gen / "powercfg.def"
		write_if_changed(pc_def, (src_dir / "powercfg.src").read_text(errors="replace"))
		pwrmn_link2 = pc_gen / "PwrMn_cs.h"
		if not pwrmn_link2.exists():
			pwrmn_link2.symlink_to(src_dir / "pwrmn_cs.h")
		prshthlp_c = pc_gen / "prshthlp.c"
		write_if_changed(
			prshthlp_c,
			(src_dir / "prshthlp.c").read_text(errors="replace").replace(
				"(PPOWER_PAGES)psp.lParam    = &(PowerPages[uPage]);",
				"psp.lParam = (LPARAM)&(PowerPages[uPage]);",
			),
		)
		alarm_c = pc_gen / "alarm.c"
		write_if_changed(
			alarm_c,
			(src_dir / "alarm.c").read_text(errors="replace").replace(
				"&(IUnknown *)pITask",
				"(IUnknown **)&pITask",
			),
		)
		flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ [
				"-DUNICODE", "-D_UNICODE", "-D_COMCTL32_", "-D_COMDLG32_", "-D_WINSCARD_H_",
				f"-I{pc_gen}", f"-I{src_dir}", f"-I{src_dir / 'ups'}",
				f"-I{XP_ROOT / 'shell/osshell/cpls/batmeter'}",
				f"-I{XP_ROOT / 'shell/osshell/cpls/powrprof'}",
			]
			+ inc_sdk_flags
		)
		objs = [
			add_compile(
				prshthlp_c if f == "prshthlp.c" else (alarm_c if f == "alarm.c" else (src_dir / f)),
				OBJ_DIR / "powercfg" / f"{Path(f).stem}.obj",
				flags,
				"cc",
			)
			for f in [
				"powercfg.c", "alarm.c", "batmtrcf.c", "getset.c",
				"hibernat.c", "prshthlp.c", "pwrschem.c", "pwrswtch.c", "ntapm.c",
			]
		]
		objs.append(cpl_stubs_obj)
		lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6C300000", "/entry:DllInitialize",
			f"/def:{pc_def}",
			"/noimplib", "/errorlimit:0",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		out_cpl = OUT_DIR / "powercfg.cpl"
		add_link(
			out_cpl,
			objs + [
				res,
				powrprof_lib,
				batmeter_lib,
				SH32_DIR / "obj/lib_shfusion.lib",
				SH32_DIR / "obj/lib_stock.lib",
				SH32_DIR / "obj/lib_guids.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "oleaut32.lib",
				LIB_DIR / "shlwapi.lib",
				LIB_DIR / "shell32p.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			lflags,
			"powercfg.link.rsp",
		)
		targets["powercfg"] = out_cpl

	if not targets:
		print("[cpls] no targets selected", file=sys.stderr)
		return 1

	ninja_lines.append("default " + " ".join(esc(str(p)) for p in targets.values()))
	ninja_file = APPS_DIR / "cpls.ninja"
	ninja_file.write_text("\n".join(ninja_lines) + "\n")

	res = subprocess.run(["ninja", "-f", str(ninja_file), "-k", "0"], cwd=APPS_DIR)
	if res.returncode != 0:
		return res.returncode

	bad = verify_imports(list(targets.values()))
	return 1 if bad else 0


if __name__ == "__main__":
	sys.exit(main())
