#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for the Classic Windows XP SP1 PowerPC Desktop Pack.

Builds:
  Games:
    - out/cards.dll      (Card deck rendering helper DLL)
    - out/sol.exe        (Solitaire)
    - out/freecell.exe   (FreeCell)
    - out/winmine.exe    (Minesweeper)
  Accessories & Media:
    - out/winver.exe     (About Windows)
    - out/getuname.dll   (Unicode character name helper DLL)
    - out/charmap.exe    (Character Map)
    - out/sndvol32.exe   (Volume Control)
    - out/mplay32.exe    (Classic Media Player)
  Control Panel plumbing:
    - out/rundll32.exe   (Run a DLL as an App)
    - out/control.exe    (Control Panel launcher)
    - out/timedate.cpl   (Date and Time Control Panel applet)
"""

from __future__ import annotations

import argparse
import os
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
STUBS_DIR = APPS_DIR / "stubs"
OBJ_DIR = APPS_DIR / "obj" / "classic"
GEN_LOCAL_DIR = APPS_DIR / "gen" / "classic"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLD_LINK = LLVM_BIN / "lld-link"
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
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = [
	"-fexceptions",
	"-fcxx-exceptions",
	"-frtti",
	"-fno-sized-deallocation",
	"-fno-assume-sane-operator-new",
	"-fcheck-new",
]

SDK_INCLUDES = [
	CRT_INC_DIR,
	GEN_DIR / "inc",
	SRC_DIR / "base/inc",
	SRC_DIR / "public/internal/base/inc",
	SRC_DIR / "public/internal/windows/inc",
	SRC_DIR / "public/internal/shell/inc",
	XP_ROOT / "public/internal/shell/inc",
	XP_ROOT / "public/internal/windows/inc",
	XP_ROOT / "public/internal/base/inc",
	XP_ROOT / "public/internal/multimedia/inc",
	SRC_DIR / "public/sdk/inc",
	SRC_DIR / "public/sdk/inc/crt",
	XP_ROOT / "public/sdk/inc",
	XP_ROOT / "public/sdk/inc/crt",
	SRC_DIR / "public/oak/inc",
	XP_ROOT / "public/oak/inc",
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
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/base/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
		XP_ROOT / "public/oak/inc",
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
	# rc.exe's rcpp chokes on legacy `rcinclude` inside wrapped files; convert to #include
	patched_lines = []
	for line in rc_text.splitlines():
		stripped = line.strip()
		if stripped.lower().startswith("rcinclude "):
			inc_target = stripped.split(None, 1)[1].strip().strip('"')
			patched_lines.append(f'#include "{inc_target}"')
		else:
			patched_lines.append(line)
	lines.extend(patched_lines)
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
	"""Verify every DLL import of every built binary resolves against out/*.dll."""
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
	parser = argparse.ArgumentParser(description="Build Classic Windows XP SP1 PowerPC Desktop Pack")
	parser.add_argument("--clean", action="store_true")
	parser.add_argument("--regen-rc", action="store_true")
	parser.add_argument("--only", nargs="*", help="Subset of targets to build (e.g. cards sol freecell winmine)")
	args = parser.parse_args()

	if args.clean:
		for p in (OBJ_DIR, GEN_LOCAL_DIR):
			if p.exists():
				shutil.rmtree(p)

	ninja_lines = [
		"# Auto-generated by build_classic_pack.py",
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
		order_deps: list[Path] | None = None,
	) -> None:
		outs = esc(str(out_path))
		if extra_outs:
			outs += " | " + " ".join(esc(str(p)) for p in extra_outs)
		ins = " ".join(esc(str(p)) for p in inputs)
		if order_deps:
			ins += " | " + " ".join(esc(str(p)) for p in order_deps)
		ninja_lines.append(f"build {outs}: link_pe {ins}")
		ninja_lines.append(f"  lflags = {qflags(lflags)}")
		ninja_lines.append(f"  rsp = {esc(str(OBJ_DIR / rsp_name))}")

	# Shared stub objects
	stub_obj = add_compile(
		STUBS_DIR / "classic_stubs.c",
		OBJ_DIR / "classic_stubs.obj",
		BASE_FLAGS + C_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE"] + inc_sdk_flags,
		"cc",
	)
	ole_iids_obj = add_compile(
		STUBS_DIR / "ole_iids.c",
		OBJ_DIR / "ole_iids.obj",
		BASE_FLAGS + C_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE"] + inc_sdk_flags,
		"cc",
	)

	targets: dict[str, Path] = {}
	want = set(args.only) if args.only else None

	def enabled(name: str) -> bool:
		return want is None or name in want

	# --- 1. cards.dll ---
	cards_dll = OUT_DIR / "cards.dll"
	cards_lib = LIB_DIR / "cards.lib"
	if enabled("cards") or enabled("sol") or enabled("freecell"):
		cards_src = XP_ROOT / "shell/osshell/ep/carddll"
		cards_res = OBJ_DIR / "cards" / "res.res"
		build_wrapped_rc(
			"cards",
			cards_src / "res.rc",
			cards_res,
			[cards_src.parent],
			defs=["WIN32", "WINNT=1"],
			force=args.regen_rc,
		)
		cards_flags = BASE_FLAGS + C_ONLY_FLAGS + [f"-I{cards_src}", f"-I{cards_src.parent}"] + inc_sdk_flags
		cards_obj = add_compile(cards_src / "cards.c", OBJ_DIR / "cards" / "cards.obj", cards_flags, "cc")
		cards_lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x1D000000", "/entry:LibMain",
			f"/def:{cards_src / 'cards.def'}",
			f"/implib:{cards_lib}",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		add_link(
			cards_dll,
			[cards_obj, cards_res, LIB_DIR / "user32.lib", LIB_DIR / "gdi32.lib", LIB_DIR / "kernel32.lib", LIB_DIR / "ntdll.lib"],
			cards_lflags,
			"cards.link.rsp",
			extra_outs=[cards_lib],
		)
		if enabled("cards"):
			targets["cards"] = cards_dll

	# --- 2. sol.exe ---
	if enabled("sol"):
		sol_src = XP_ROOT / "shell/osshell/games/sol"
		cards_inc = XP_ROOT / "shell/osshell/ep/carddll"
		sol_res = OBJ_DIR / "sol" / "sol.res"
		build_wrapped_rc(
			"sol",
			sol_src / "sol_new.rc",
			sol_res,
			[cards_inc],
			defs=["WIN32", "WINNT=1", "WINVER_3", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.Accessories.Games.Solitaire", "Windows Solitaire", 1),
			force=args.regen_rc,
		)
		sol_gen = GEN_LOCAL_DIR / "sol"
		# Stage sol.h + patched game.h + thin wrappers in sol_gen so #include "game.h" picks up our fix
		write_if_changed(
			sol_gen / "game.h",
			(sol_src / "game.h").read_text(errors="replace").replace(
				"LRESULT (FAR *lpfnGmProc)(GM, INT, WPARAM, LPARAM);",
				"LRESULT (FAR *lpfnGmProc)(struct _gm *, INT, WPARAM, LPARAM);",
			),
		)
		write_if_changed(sol_gen / "sol.h", (sol_src / "sol.h").read_text(errors="replace"))
		sol_flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", "-DWINVER_3", f"-I{sol_gen}", f"-I{sol_src}", f"-I{cards_inc}"]
			+ inc_sdk_flags
		)
		sol_objs = []
		for f in ["sol.c", "util.c", "game.c", "col.c", "klond.c", "undo.c", "marq.c", "stat.c", "debug.c"]:
			staged_c = sol_gen / f
			write_if_changed(staged_c, (sol_src / f).read_text(errors="replace"))
			sol_objs.append(add_compile(staged_c, OBJ_DIR / "sol" / f"{Path(f).stem}.obj", sol_flags, "cc"))
		sol_objs.append(stub_obj)
		sol_lflags = [
			"/machine:ppc", "/nodefaultlib",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x01000000", "/entry:WinMainCRTStartup",
			"/stack:1048576,16384",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		sol_exe = OUT_DIR / "sol.exe"
		add_link(
			sol_exe,
			sol_objs + [
				sol_res,
				cards_lib,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shell32.lib",
				LIB_DIR / "comctl32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			sol_lflags,
			"sol.link.rsp",
		)
		targets["sol"] = sol_exe

	# --- 3. freecell.exe ---
	if enabled("freecell"):
		fc_src = XP_ROOT / "shell/osshell/ep/freecell"
		cards_inc = XP_ROOT / "shell/osshell/ep/carddll"
		fc_res = OBJ_DIR / "freecell" / "freecell.res"
		build_wrapped_rc(
			"freecell",
			fc_src / "freecell.rc",
			fc_res,
			[cards_inc, fc_src.parent],
			defs=["WIN32", "WINNT=1", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.Accessories.Games.FreeCell", "Windows FreeCell", 1),
			force=args.regen_rc,
		)
		fc_flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", f"-I{fc_src}", f"-I{cards_inc}", f"-I{fc_src.parent}"]
			+ inc_sdk_flags
		)
		fc_objs = [
			add_compile(fc_src / f, OBJ_DIR / "freecell" / f"{Path(f).stem}.obj", fc_flags, "cc")
			for f in ["freecell.c", "dialog.c", "display.c", "game.c", "game2.c", "glide.c", "transfer.c"]
		]
		fc_objs.append(stub_obj)
		fc_lflags = [
			"/machine:ppc", "/nodefaultlib",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x01000000", "/entry:WinMainCRTStartup",
			"/stack:1048576,16384",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		fc_exe = OUT_DIR / "freecell.exe"
		add_link(
			fc_exe,
			fc_objs + [
				fc_res,
				cards_lib,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shell32.lib",
				LIB_DIR / "comctl32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			fc_lflags,
			"freecell.link.rsp",
		)
		targets["freecell"] = fc_exe

	# --- 4. winmine.exe ---
	if enabled("winmine"):
		wm_src = XP_ROOT / "shell/osshell/ep/winmine"
		wm_res = OBJ_DIR / "winmine" / "res.res"
		build_wrapped_rc(
			"winmine",
			wm_src / "res.rc",
			wm_res,
			[wm_src.parent],
			defs=["WIN32", "WINNT=1", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.Accessories.Games.Winmine", "Windows Minesweeper", 1),
			force=args.regen_rc,
		)
		wm_flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", f"-I{wm_src}", f"-I{wm_src.parent}"]
			+ inc_sdk_flags
		)
		wm_objs = [
			add_compile(wm_src / f, OBJ_DIR / "winmine" / f"{Path(f).stem}.obj", wm_flags, "cc")
			for f in ["winmine.c", "grafix.c", "pref.c", "rtns.c", "sound.c", "util.c"]
		]
		wm_objs.append(stub_obj)
		wm_lflags = [
			"/machine:ppc", "/nodefaultlib",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x01000000", "/entry:WinMainCRTStartup",
			"/stack:1048576,16384",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		wm_exe = OUT_DIR / "winmine.exe"
		add_link(
			wm_exe,
			wm_objs + [
				wm_res,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shell32.lib",
				LIB_DIR / "winmm.lib",
				LIB_DIR / "comctl32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			wm_lflags,
			"winmine.link.rsp",
		)
		targets["winmine"] = wm_exe

	# --- 5. winver.exe ---
	if enabled("winver"):
		wv_src = XP_ROOT / "shell/osshell/winver"
		wv_res = OBJ_DIR / "winver" / "res.res"
		build_wrapped_rc(
			"winver",
			wv_src / "res.rc",
			wv_res,
			[XP_ROOT / "shell/osshell/inc"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.Shell.winver", "About Windows", 1),
			force=args.regen_rc,
		)
		wv_flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", f"-I{wv_src}", f"-I{XP_ROOT / 'shell/osshell/inc'}"]
			+ inc_sdk_flags
		)
		wv_obj = add_compile(wv_src / "winver.c", OBJ_DIR / "winver" / "winver.obj", wv_flags, "cc")
		wv_lflags = [
			"/machine:ppc", "/nodefaultlib",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x01000000", "/entry:ModuleEntry",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		wv_exe = OUT_DIR / "winver.exe"
		add_link(
			wv_exe,
			[
				wv_obj, wv_res,
				LIB_DIR / "shell32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			wv_lflags,
			"winver.link.rsp",
		)
		targets["winver"] = wv_exe

	# --- 6. getuname.dll ---
	getuname_dll = OUT_DIR / "getuname.dll"
	getuname_lib = LIB_DIR / "getuname.lib"
	if enabled("getuname") or enabled("charmap"):
		gu_src = XP_ROOT / "shell/osshell/accesory/uce/getuname"
		gu_res = OBJ_DIR / "getuname" / "getuname.res"
		build_wrapped_rc(
			"getuname",
			gu_src / "getuname.rc",
			gu_res,
			[gu_src.parent / "inc"],
			defs=["WIN32", "WINNT=1", "UNICODE", "_UNICODE"],
			force=args.regen_rc,
		)
		gu_flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", f"-I{gu_src}", f"-I{gu_src.parent / 'inc'}"]
			+ inc_sdk_flags
		)
		gu_obj = add_compile(gu_src / "getuname.c", OBJ_DIR / "getuname" / "getuname.obj", gu_flags, "cc")
		gu_lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6B800000", "/entry:DllMain",
			f"/def:{gu_src / 'getuname.def'}",
			f"/implib:{getuname_lib}",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		add_link(
			getuname_dll,
			[
				gu_obj, gu_res,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			gu_lflags,
			"getuname.link.rsp",
			extra_outs=[getuname_lib],
		)
		if enabled("getuname"):
			targets["getuname"] = getuname_dll

	# --- 7. charmap.exe ---
	if enabled("charmap"):
		cm_src = XP_ROOT / "shell/osshell/accesory/uce/uce"
		cm_res = OBJ_DIR / "charmap" / "uce.res"
		build_wrapped_rc(
			"charmap",
			cm_src / "uce.rc",
			cm_res,
			[cm_src.parent / "inc"],
			defs=["WIN32", "WINNT=1", "UNICODE", "_UNICODE", "AFX_RESOURCE_DLL", "AFX_TARG_ENU", "DISABLE_RICHEDIT"],
			manifest_spec=("Microsoft.Windows.CharMap", "Character Map", 1),
			force=args.regen_rc,
		)
		cm_gen = GEN_LOCAL_DIR / "charmap"
		cm_gen.mkdir(parents=True, exist_ok=True)
		uce_h_alias = cm_gen / "UCE.h"
		if not uce_h_alias.exists():
			uce_h_alias.symlink_to(cm_src / "uce.h")
		# uce.cxx/uce.rc already support DISABLE_RICHEDIT (standard Edit control),
		# except WinMain unconditionally calls LoadLibrary(L"RICHED20.DLL"); guard that call.
		uce_cxx_patched = cm_gen / "uce.cxx"
		uce_text = (cm_src / "uce.cxx").read_text(errors="replace").replace(
			'    if ((ghRichEditLib = LoadLibrary(L"RICHED20.DLL")) == NULL)\n'
			'        return FALSE;   // Rich edit control initialisation failed',
			'#ifndef DISABLE_RICHEDIT\n'
			'    if ((ghRichEditLib = LoadLibrary(L"RICHED20.DLL")) == NULL)\n'
			'        return FALSE;   // Rich edit control initialisation failed\n'
			'#endif',
		).replace(
			'    FreeLibrary(ghRichEditLib);',
			'    if (ghRichEditLib) FreeLibrary(ghRichEditLib);',
		)
		write_if_changed(uce_cxx_patched, uce_text)
		cm_common = ["-DUNICODE", "-D_UNICODE", "-DDISABLE_RICHEDIT", f"-I{cm_gen}", f"-I{cm_src}", f"-I{cm_src.parent / 'inc'}"] + inc_sdk_flags
		cm_cxx_flags = BASE_FLAGS + CXX_ONLY_FLAGS + cm_common
		cm_c_flags = BASE_FLAGS + C_ONLY_FLAGS + cm_common
		cm_objs = [
			add_compile(
				uce_cxx_patched if f == "uce.cxx" else (cm_src / f),
				OBJ_DIR / "charmap" / f"{Path(f).stem}.obj",
				cm_cxx_flags,
				"cxx",
			)
			for f in [
				"uce.cxx", "codepage.cxx", "utils.cxx", "kd.cxx", "font.cxx",
				"subset.cxx", "display.cxx", "ucefile.cxx", "gridlist.cxx",
				"cdataobj.cxx", "cdropsrc.cxx", "oleedit.cxx",
			]
		]
		cm_objs.append(add_compile(cm_src / "enumfetc.c", OBJ_DIR / "charmap" / "enumfetc.obj", cm_c_flags, "cc"))
		cm_objs.append(stub_obj)
		cm_lflags = [
			"/machine:ppc", "/nodefaultlib",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x01000000", "/entry:WinMainCRTStartup",
			"/stack:1048576,16384",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		cm_exe = OUT_DIR / "charmap.exe"
		add_link(
			cm_exe,
			cm_objs + [
				cm_res,
				getuname_lib,
				ole_iids_obj,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "comctl32.lib",
				LIB_DIR / "ole32.lib",
				LIB_DIR / "oleaut32.lib",
				LIB_DIR / "shell32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			cm_lflags,
			"charmap.link.rsp",
		)
		targets["charmap"] = cm_exe

	# --- 8. sndvol32.exe ---
	if enabled("sndvol32"):
		sv_src = XP_ROOT / "multimedia/media/mixerapp"
		sv_res = OBJ_DIR / "sndvol32" / "volume.res"
		build_wrapped_rc(
			"sndvol32",
			sv_src / "volume.rc",
			sv_res,
			[XP_ROOT / "multimedia/media/inc"],
			defs=["WIN32", "WINNT=1", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.Shell.sndvol32", "Volume Control", 1),
			force=args.regen_rc,
		)
		sv_flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", f"-I{sv_src}", f"-I{XP_ROOT / 'multimedia/media/inc'}"]
			+ inc_sdk_flags
		)
		sv_objs = [
			add_compile(sv_src / f, OBJ_DIR / "sndvol32" / f"{Path(f).stem}.obj", sv_flags, "cc")
			for f in ["volume.c", "dlg.c", "choice.c", "reg.c", "vu.c", "pvcd.c", "mixer.c", "nonmixer.c", "utils.c"]
		]
		sv_objs.append(stub_obj)
		sv_lflags = [
			"/machine:ppc", "/nodefaultlib",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x01000000", "/entry:WinMainCRTStartup",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		sv_exe = OUT_DIR / "sndvol32.exe"
		add_link(
			sv_exe,
			sv_objs + [
				sv_res,
				ole_iids_obj,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shell32.lib",
				LIB_DIR / "winmm.lib",
				LIB_DIR / "comctl32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			sv_lflags,
			"sndvol32.link.rsp",
		)
		targets["sndvol32"] = sv_exe

	# --- 9. mplay32.exe ---
	if enabled("mplay32"):
		mp_src = XP_ROOT / "multimedia/media/mplayer2"
		mp_res = OBJ_DIR / "mplay32" / "mplayer.res"
		build_wrapped_rc(
			"mplay32",
			mp_src / "mplayer.rc",
			mp_res,
			[XP_ROOT / "multimedia/media/inc", XP_ROOT / "multimedia/media/avi/inc"],
			defs=["WIN32", "WINNT=1", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.MediaPlayer", "Windows Media Player", 1),
			force=args.regen_rc,
		)
		mp_gen = GEN_LOCAL_DIR / "mplay32"
		mp_gen.mkdir(parents=True, exist_ok=True)
		win_h_alias = mp_gen / "Windows.h"
		if not win_h_alias.exists():
			win_h_alias.symlink_to(SRC_DIR / "public/sdk/inc/windows.h")
		# MSVC's `#define TS L"ws"L` relied on non-standard token pasting; C11 concatenates L"%" "ws" "..." cleanly
		write_if_changed(
			mp_gen / "mplayer.h",
			(mp_src / "mplayer.h").read_text(errors="replace").replace('#define TS  L"ws"L', '#define TS  "ws"'),
		)
		mp_flags = (
			BASE_FLAGS + ["-std=gnu11", "-fgnu89-inline", "-DLANGUAGE_C", "-DCOBJMACROS"]
			+ [
				"-DUNICODE", "-D_UNICODE",
				f"-I{mp_gen}",
				f"-I{mp_src}",
				f"-I{XP_ROOT / 'multimedia/media/inc'}",
				f"-I{XP_ROOT / 'multimedia/media/avi/inc'}",
			]
			+ inc_sdk_flags
		)
		mp_objs = []
		for f in [
			"alloc.c", "arrow.c", "avocado.c", "bltprop.c", "cdrag.c", "ctrls.c",
			"dlgs.c", "doverb.c", "dynalink.c", "errorbox.c", "fixreg.c", "framebox.c",
			"hatch.c", "init.c", "inplace.c", "mci.c", "mplayer.c", "obj.c",
			"objfdbk.c", "open.c", "persist.c", "registry.c", "server.c", "track.c",
			"trackmap.c", "unicode.c",
		]:
			src_f = mp_src / f
			if f in ("mplayer.c", "cdrag.c"):
				staged = mp_gen / f
				write_if_changed(staged, src_f.read_text(errors="replace"))
				src_f = staged
			mp_objs.append(add_compile(src_f, OBJ_DIR / "mplay32" / f"{Path(f).stem}.obj", mp_flags, "cc"))
		mp_objs.append(stub_obj)
		mp_lflags = [
			"/machine:ppc", "/nodefaultlib",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x01000000", "/entry:WinMainCRTStartup",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		mp_exe = OUT_DIR / "mplay32.exe"
		add_link(
			mp_exe,
			mp_objs + [
				mp_res,
				ole_iids_obj,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "comctl32.lib",
				LIB_DIR / "comdlg32.lib",
				LIB_DIR / "winmm.lib",
				LIB_DIR / "shell32.lib",
				LIB_DIR / "ole32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			mp_lflags,
			"mplay32.link.rsp",
		)
		targets["mplay32"] = mp_exe

	# --- 10. rundll32.exe ---
	if enabled("rundll32"):
		rd_src = XP_ROOT / "shell/osshell/rundll32"
		rd_res = OBJ_DIR / "rundll32" / "rundll.res"
		build_wrapped_rc(
			"rundll32",
			rd_src / "rundll.rc",
			rd_res,
			[],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.Shell.rundll32", "Run a DLL as an App", 1),
			force=args.regen_rc,
		)
		rd_flags = BASE_FLAGS + C_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE", f"-I{rd_src}"] + inc_sdk_flags
		rd_obj = add_compile(rd_src / "rundll.c", OBJ_DIR / "rundll32" / "rundll.obj", rd_flags, "cc")
		rd_lflags = [
			"/machine:ppc", "/nodefaultlib",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x01000000", "/entry:ModuleEntry",
			"/stack:1048576,49152",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		rd_exe = OUT_DIR / "rundll32.exe"
		add_link(
			rd_exe,
			[
				rd_obj, stub_obj, rd_res,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			rd_lflags,
			"rundll32.link.rsp",
		)
		targets["rundll32"] = rd_exe

	# --- 11. control.exe ---
	if enabled("control"):
		ctl_src = XP_ROOT / "shell/applets/control"
		ctl_res = OBJ_DIR / "control" / "control.res"
		build_wrapped_rc(
			"control",
			ctl_src / "control.rc",
			ctl_res,
			[XP_ROOT / "shell/inc"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE"],
			manifest_spec=("Microsoft.Windows.Shell.control", "Windows Control Panel", 1),
			force=args.regen_rc,
		)
		ctl_flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ ["-DUNICODE", "-D_UNICODE", f"-I{ctl_src}", f"-I{XP_ROOT / 'shell/inc'}"]
			+ inc_sdk_flags
		)
		ctl_objs = [
			add_compile(ctl_src / f, OBJ_DIR / "control" / f"{Path(f).stem}.obj", ctl_flags, "cc")
			for f in ["control.c", "init.c"]
		]
		ctl_objs.append(stub_obj)
		ctl_lflags = [
			"/machine:ppc", "/nodefaultlib",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x01000000", "/entry:ModuleEntry",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		ctl_exe = OUT_DIR / "control.exe"
		add_link(
			ctl_exe,
			ctl_objs + [
				ctl_res,
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shlwapip.lib",
				LIB_DIR / "shell32.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			ctl_lflags,
			"control.link.rsp",
		)
		targets["control"] = ctl_exe

	# --- 12. timedate.cpl ---
	if enabled("timedate"):
		td_src = XP_ROOT / "shell/cpls/utc"
		td_res = OBJ_DIR / "timedate" / "timedate.res"
		build_wrapped_rc(
			"timedate",
			td_src / "timedate.rc",
			td_res,
			[XP_ROOT / "shell/inc", XP_ROOT / "public/internal/ds/inc"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
			manifest_spec=("Microsoft.Windows.Shell.timedate", "Date and Time Control Panel Applet", 123),
			force=args.regen_rc,
		)
		td_gen = GEN_LOCAL_DIR / "timedate"
		td_gen.mkdir(parents=True, exist_ok=True)
		for alias_name, target_rel in [
			("DSGetDC.h", "public/sdk/inc/dsgetdc.h"),
			("Lm.h", "public/sdk/inc/lm.h"),
			("Lmjoin.h", "public/sdk/inc/lmjoin.h"),
		]:
			ap = td_gen / alias_name
			if not ap.exists():
				ap.symlink_to(XP_ROOT / target_rel)
		td_incs = [
			f"-I{td_gen}",
			f"-I{td_src}",
			f"-I{XP_ROOT / 'shell/inc'}",
			f"-I{XP_ROOT / 'public/internal/ds/inc'}",
			f"-I{XP_ROOT / 'public/internal/inetcore/inc'}",
		] + inc_sdk_flags
		td_c_flags = BASE_FLAGS + C_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE"] + td_incs
		td_cxx_flags = BASE_FLAGS + CXX_ONLY_FLAGS + ["-DUNICODE", "-D_UNICODE"] + td_incs
		td_objs = [
			add_compile(td_src / f, OBJ_DIR / "timedate" / f"{Path(f).stem}.obj", td_c_flags, "cc")
			for f in ["calendar.c", "clock.c", "date.c", "main.c", "mapctl.c", "worldmap.c"]
		]
		td_objs.append(add_compile(td_src / "inettime.cpp", OBJ_DIR / "timedate" / "inettime.obj", td_cxx_flags, "cxx"))
		td_objs.append(
			add_compile(
				BUILD_ROOT / "shell32/stubs/new_array.cpp",
				OBJ_DIR / "timedate" / "new_array.obj",
				td_cxx_flags,
				"cxx",
			)
		)
		td_objs.append(stub_obj)
		td_lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6B900000", "/entry:LibMain",
			f"/def:{td_src / 'timedate.def'}",
			"/noimplib",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		td_cpl = OUT_DIR / "timedate.cpl"
		add_link(
			td_cpl,
			td_objs + [
				td_res,
				ole_iids_obj,
				BUILD_ROOT / "shell32/obj/lib_stock.lib",
				BUILD_ROOT / "shell32/obj/lib_guids.lib",
				LIB_DIR / "msvcrt.lib",
				LIB_DIR / "shlwapip.lib",
				LIB_DIR / "comctlp.lib",
				LIB_DIR / "ole32.lib",
				LIB_DIR / "shell32p.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			td_lflags,
			"timedate.link.rsp",
		)
		targets["timedate"] = td_cpl

	# --- 13. mciwave.dll (MCI WaveAudio driver for mplay32.exe) ---
	if enabled("mciwave"):
		mw_src = XP_ROOT / "multimedia/media/mciwave"
		mw_res = OBJ_DIR / "mciwave" / "mciwave.res"
		build_wrapped_rc(
			"mciwave",
			mw_src / "mciwave.rc",
			mw_res,
			[XP_ROOT / "multimedia/inc", XP_ROOT / "multimedia/media/inc"],
			defs=["WIN32", "NT", "WINNT=1", "UNICODE", "_UNICODE"],
			force=args.regen_rc,
		)
		mw_flags = (
			BASE_FLAGS + C_ONLY_FLAGS
			+ [
				"-DUNICODE", "-D_UNICODE",
				f"-I{mw_src}",
				f"-I{XP_ROOT / 'multimedia/inc'}",
				f"-I{XP_ROOT / 'multimedia/media/inc'}",
			]
			+ inc_sdk_flags
		)
		mw_objs = [
			add_compile(mw_src / f, OBJ_DIR / "mciwave" / f"{Path(f).stem}.obj", mw_flags, "cc")
			for f in ["mwrec.c", "mwinfo.c", "mwplay.c", "mciwave.c", "drvproc.c", "debug.c", "config.c", "support.c"]
		]
		mw_lflags = [
			"/machine:ppc", "/nodefaultlib", "/dll",
			"/subsystem:windows,5.01", "/version:5.01",
			"/base:0x6BA00000", "/entry:DllInstanceInit",
			f"/def:{mw_src / 'mciwave.def'}",
			"/noimplib",
			"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
			"/merge:.reldata=.rdata",
		]
		mw_dll = OUT_DIR / "mciwave.dll"
		add_link(
			mw_dll,
			mw_objs + [
				mw_res,
				LIB_DIR / "winmm.lib",
				LIB_DIR / "user32.lib",
				LIB_DIR / "gdi32.lib",
				LIB_DIR / "advapi32.lib",
				LIB_DIR / "kernel32.lib",
				LIB_DIR / "ntdll.lib",
			],
			mw_lflags,
			"mciwave.link.rsp",
		)
		targets["mciwave"] = mw_dll

	if not targets:
		print("[classic] no targets selected", file=sys.stderr)
		return 1

	ninja_lines.append("default " + " ".join(esc(str(p)) for p in targets.values()))
	ninja_file = APPS_DIR / "classic_pack.ninja"
	ninja_file.write_text("\n".join(ninja_lines) + "\n")

	res = subprocess.run(["ninja", "-f", str(ninja_file)], cwd=APPS_DIR)
	if res.returncode != 0:
		return res.returncode

	bad = verify_imports(list(targets.values()))
	return 1 if bad else 0


if __name__ == "__main__":
	sys.exit(main())
