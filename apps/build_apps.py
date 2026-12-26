#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for classic Windows XP SP1 PowerPC user-mode apps.

Builds:
  - out/cmd.exe  (XP Command Processor, console subsystem)
  - out/calc.exe (XP Scientific/Standard Calculator + ratpak.lib, C++ with native EH)
"""

from __future__ import annotations

import argparse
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
OBJ_DIR = APPS_DIR / "obj"
GEN_LOCAL_DIR = APPS_DIR / "gen"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
CMD_SRC = XP_ROOT / "base/cmd"
CALC_SRC = XP_ROOT / "shell/osshell/accesory/calc"
RATPAK_SRC = XP_ROOT / "shell/osshell/accesory/ratpak"
NOTEPAD_SRC = XP_ROOT / "shell/osshell/accesory/notepad"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"
WINDMC = "x86_64-w64-mingw32-windmc"

OUT_CMD = OUT_DIR / "cmd.exe"
OUT_CALC = OUT_DIR / "calc.exe"
OUT_RATPAK = OBJ_DIR / "ratpak.lib"
OUT_NOTEPAD = OUT_DIR / "notepad.exe"

NOTEPAD_SRCS = [
	"notepad.c",
	"npinit.c",
	"npfile.c",
	"npmisc.c",
	"npprint.c",
	"npdate.c",
	"nputf.c",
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
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-D_MT",
	"-D_DLL",
	"-DUNICODE",
	"-D_UNICODE",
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
CXX_ONLY_FLAGS = ["-fexceptions", "-fcxx-exceptions", "-frtti", "-fno-sized-deallocation"]

SDK_INCLUDES = [
	CRT_INC_DIR,
	GEN_DIR / "inc",
	SRC_DIR / "base/inc",
	SRC_DIR / "public/internal/base/inc",
	SRC_DIR / "public/internal/windows/inc",
	SRC_DIR / "public/internal/shell/inc",
	XP_ROOT / "public/internal/shell/inc",
	XP_ROOT / "public/internal/windows/inc",
	SRC_DIR / "public/sdk/inc",
	SRC_DIR / "public/sdk/inc/crt",
	SRC_DIR / "public/oak/inc",
]

CMD_SRCS = [
	"cbatch.c", "cchcp.c", "cclock.c", "cdata.c", "cdebug.c", "cenv.c",
	"cext.c", "cfile.c", "cinfo.c", "cinit.c", "ckeys.c", "clex.c",
	"cmd.c", "cmem.c", "cop.c", "console.c", "cother.c", "cparse.c",
	"cpath.c", "cpparse.c", "cpwork.c", "csig.c", "ctools1.c", "ctools2.c",
	"ctools3.c", "del.c", "dir.c", "display.c", "ffirst.c", "hstoi.c",
	"start.c", "string.c", "tree.c", "uipriv.c", "readcon.c", "complete.c",
]

RATPAK_SRCS = [
	"rat.c", "num.c", "conv.c", "debug.c", "itrans.c", "trans.c",
	"transh.c", "itransh.c", "support.c", "logic.c", "fact.c", "basex.c",
	"exp.c",
]

CALC_SRCS = [
	"calc.c", "input.c", "scicomm.c", "scidisp.c", "scifunc.c", "scikeys.c",
	"scimath.c", "scimenu.c", "scioper.c", "sciproc.c", "sciset.c",
	"scistat.c", "unifunc.c", "wassert.c",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def generate_cmd_mc(out_dir: Path) -> Path:
	"""Compile cmdmsg.mc into cmdmsg.h, cmdmsg.rc, and Unicode MSG00001.bin."""
	mc_src = CMD_SRC / "cmdmsg.mc"
	cmdmsg_h = out_dir / "cmdmsg.h"
	cmdmsg_rc = out_dir / "cmdmsg.rc"
	msg_bin = out_dir / "MSG00001.bin"
	out_dir.mkdir(parents=True, exist_ok=True)
	if not (cmdmsg_h.exists() and cmdmsg_rc.exists() and msg_bin.exists()):
		lines = mc_src.read_text(errors="replace").splitlines(keepends=True)
		fixed: list[str] = []
		prev_lang = False
		for line in lines:
			s = line.strip()
			if prev_lang and s == ".":
				fixed.append(" \n")
			if line.startswith("MessageID="):
				line = "MessageId=" + line[len("MessageID="):]
			fixed.append(line)
			prev_lang = "language=" in s.lower()
		patched_mc = out_dir / "cmdmsg.mc"
		patched_mc.write_text("".join(fixed))
		res = subprocess.run(
			[WINDMC, "-a", "-U", "-h", str(out_dir), "-r", str(out_dir), str(patched_mc)],
			text=True,
			capture_output=True,
		)
		if res.returncode != 0:
			raise RuntimeError(f"windmc failed for cmdmsg.mc:\n{res.stdout}\n{res.stderr}")
	console_ico = out_dir / "console.ico"
	if not console_ico.exists():
		console_ico.symlink_to(CMD_SRC / "cmd.ico")
	return out_dir


def compile_rc(rc_in: Path, res_out: Path, inc_dirs: list[Path], defs: list[str] | None = None) -> None:
	res_out.parent.mkdir(parents=True, exist_ok=True)
	cmd = [str(LLVM_RC), "/c", "1252"]
	for d in (defs or []):
		cmd += ["/D", d]
	for inc in inc_dirs:
		cmd += ["/I", str(inc)]
	cmd += ["/FO", str(res_out), str(rc_in)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.returncode != 0:
		raise RuntimeError(f"llvm-rc failed for {rc_in}:\n{res.stdout}\n{res.stderr}")


def main() -> int:
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC cmd.exe and calc.exe")
	parser.add_argument("--clean", action="store_true")
	parser.add_argument("--regen-only", action="store_true")
	args = parser.parse_args()

	if args.clean:
		for p in (OBJ_DIR, GEN_LOCAL_DIR):
			if p.exists():
				shutil.rmtree(p)

	required = [
		LIB_DIR / "msvcrt.lib",
		LIB_DIR / "kernl32p.lib",
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "user32.lib",
		LIB_DIR / "gdi32.lib",
		LIB_DIR / "advapi32.lib",
		LIB_DIR / "ntdll.lib",
	]
	missing = [str(p) for p in required if not p.exists()]
	if missing:
		print(f"[apps] missing prerequisites: {missing}", file=sys.stderr)
		return 1

	cmd_gen = generate_cmd_mc(GEN_LOCAL_DIR / "cmd")
	cmd_res = OBJ_DIR / "cmd" / "cmd.res"
	rc_incs = [
		cmd_gen,
		CMD_SRC,
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/oak/inc",
	]
	# Stage cmd.rc with include-friendly RCINCLUDE -> #include
	cmd_rc_text = (CMD_SRC / "cmd.rc").read_text(errors="replace").replace("RCINCLUDE cmdmsg.rc", '#include "cmdmsg.rc"')
	cmd_rc_staged = cmd_gen / "cmd.rc"
	if not cmd_rc_staged.exists() or cmd_rc_staged.read_text() != cmd_rc_text:
		cmd_rc_staged.write_text(cmd_rc_text)
	compile_rc(cmd_rc_staged, cmd_res, rc_incs, defs=["WIN32", "UNICODE", "_UNICODE"])

	calc_res = OBJ_DIR / "calc" / "calc.res"
	calc_rc_incs = [
		CALC_SRC,
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/oak/inc",
	]
	calc_gen = GEN_LOCAL_DIR / "calc"
	calc_gen.mkdir(parents=True, exist_ok=True)
	calc_err_alias = calc_gen / "CalcErr.h"
	if not calc_err_alias.exists():
		calc_err_alias.symlink_to(RATPAK_SRC / "calcerr.h")
	calc_rc_text = (CALC_SRC / "calc.rc").read_text(errors="replace").replace("DIALOGEX 32768, 0,", "DIALOGEX -32768, 0,")
	calc_rc_staged = calc_gen / "calc.rc"
	if not calc_rc_staged.exists() or calc_rc_staged.read_text() != calc_rc_text:
		calc_rc_staged.write_text(calc_rc_text)
	compile_rc(calc_rc_staged, calc_res, calc_rc_incs, defs=["WIN32", "WINNT", "UNICODE", "_UNICODE", "USE_MIRRORING"])

	notepad_gen = GEN_LOCAL_DIR / "notepad"
	notepad_gen.mkdir(parents=True, exist_ok=True)
	np_dlg_txt = (
		(NOTEPAD_SRC / "notepad.dlg").read_text(errors="replace")
		.replace('FONT 8 "MS Shell Dlg"', 'FONT 8, "MS Shell Dlg"')
		.replace('defpushbutton "Cancel"   IDCANCEL', 'defpushbutton "Cancel",   IDCANCEL')
		.replace('"static" SS_LEFT', '"static", SS_LEFT')
	)
	(notepad_gen / "notepad.dlg").write_text(np_dlg_txt)
	np_rc_txt = (
		(NOTEPAD_SRC / "notepad.rc").read_text(errors="replace")
		.replace('"&Word Wrap"      M_WW', '"&Word Wrap",      M_WW')
		.replace("rcinclude notepad.dlg", '#include "notepad.dlg"')
	)
	np_rc_staged = notepad_gen / "notepad.rc"
	np_rc_staged.write_text(np_rc_txt)

	notepad_res = OBJ_DIR / "notepad.res"
	notepad_rc_incs = [
		notepad_gen,
		NOTEPAD_SRC,
		XP_ROOT / "shell/osshell/inc",
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
	]
	compile_rc(np_rc_staged, notepad_res, notepad_rc_incs, defs=["WIN32", "NT", "WINNT", "UNICODE", "_UNICODE"])

	ninja_lines = [
		"# Auto-generated by build_apps.py",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"lib = {LLVM_LIB}",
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
		"rule ar",
		"  command = rm -f $out && $lib /machine:ppc /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in_newline",
		"  description = LIB $out",
		"",
		"rule link_exe",
		"  command = $link $lflags @$rsp /out:$out",
		"  rspfile = $rsp",
		"  rspfile_content = $in_newline",
		"  description = LINK $out",
		"",
	]

	def add_compile(src: Path, obj: Path, flags: list[str], kind: str) -> None:
		obj.parent.mkdir(parents=True, exist_ok=True)
		ninja_lines.append(f"build {esc(str(obj))}: {kind} {esc(str(src))}")
		ninja_lines.append(f"  flags = {qflags(flags)}")

	inc_sdk_flags = [f"-I{d}" for d in SDK_INCLUDES]

	# --- 1. cmd.exe ---
	cmd_flags = BASE_FLAGS + C_ONLY_FLAGS + ["-DLANGPACK", "-DFE_SB", f"-I{cmd_gen}", f"-I{CMD_SRC}"] + inc_sdk_flags
	cmd_objs: list[Path] = []
	for fname in CMD_SRCS:
		src = CMD_SRC / fname
		if fname == "cbatch.c":
			patched = cmd_gen / "cbatch.c"
			text = src.read_text(errors="replace").replace(
				"cchNew = (int)(pch - AnsiBuf) + 2;",
				"cchNew = (int)((char *)pch - AnsiBuf) + 2;",
			)
			if not patched.exists() or patched.read_text(errors="replace") != text:
				patched.write_text(text)
			src = patched
		obj = OBJ_DIR / "cmd" / f"{Path(fname).stem}.obj"
		add_compile(src, obj, cmd_flags, "cc")
		cmd_objs.append(obj)
	cmd_stub_obj = OBJ_DIR / "cmd" / "cmd_stubs.obj"
	add_compile(STUBS_DIR / "cmd_stubs.c", cmd_stub_obj, cmd_flags, "cc")
	cmd_objs.append(cmd_stub_obj)

	cmd_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:console,5.01",
		"/version:5.01",
		"/entry:mainCRTStartup",
		"/stack:1048576,1048576",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
	]
	cmd_link_inputs = cmd_objs + [
		cmd_res,
		LIB_DIR / "msvcrt.lib",
		LIB_DIR / "kernl32p.lib",
		LIB_DIR / "user32.lib",
		LIB_DIR / "advapi32.lib",
		LIB_DIR / "ntdll.lib",
	]
	ninja_lines.append(f"build {esc(str(OUT_CMD))}: link_exe " + " ".join(esc(str(p)) for p in cmd_link_inputs))
	ninja_lines.append(f"  lflags = {qflags(cmd_lflags)}")
	ninja_lines.append(f"  rsp = {esc(str(OBJ_DIR / 'cmd.link.rsp'))}")

	# --- 2. ratpak.lib + calc.exe (compiled as C++ per sources USECXX_FLAG=/Tp) ---
	ratpak_flags = (
		BASE_FLAGS + CXX_ONLY_FLAGS
		+ ["-DW3", "-x", "c++", f"-I{calc_gen}", f"-I{RATPAK_SRC}"] + inc_sdk_flags
	)
	ratpak_objs: list[Path] = []
	for fname in RATPAK_SRCS:
		src = RATPAK_SRC / fname
		if fname == "support.c":
			patched = calc_gen / "support.c"
			text = src.read_text(errors="replace")
			text = text.replace(
				"static cbitsofprecision = RATIO_FOR_DECIMAL",
				"static int cbitsofprecision = RATIO_FOR_DECIMAL",
			)
			text = text.replace(
				"#define READRAWRAT(v) createrat(v); DUPNUM(v->pp,(&(init_p_##v))); \\\nDUPNUM(v->pq,(&(init_q_##v)));\n#define READRAWNUM(v) DUPNUM(v,(&(init_##v)))",
				"#define READRAWRAT(v) createrat(v); DUPNUM(v->pp,((PNUMBER)&(init_p_##v))); \\\nDUPNUM(v->pq,((PNUMBER)&(init_q_##v)));\n#define READRAWNUM(v) DUPNUM(v,((PNUMBER)&(init_##v)))",
			)
			text = text.replace(
				"#include <ratconst.h>",
				"typedef struct _number_init { long sign; long cdigit; long exp; MANTTYPE mant[8]; } _NUMBER_INIT;\n#define NUMBER _NUMBER_INIT\n#include <ratconst.h>\n#undef NUMBER",
			)
			if not patched.exists() or patched.read_text(errors="replace") != text:
				patched.write_text(text)
			src = patched
		obj = OBJ_DIR / "ratpak" / f"{Path(fname).stem}.obj"
		add_compile(src, obj, ratpak_flags, "cxx")
		ratpak_objs.append(obj)
	ninja_lines.append(f"build {esc(str(OUT_RATPAK))}: ar " + " ".join(esc(str(o)) for o in ratpak_objs))

	calc_flags = (
		BASE_FLAGS + CXX_ONLY_FLAGS
		+ ["-DW3", "-DUSE_MIRRORING", "-x", "c++", f"-I{calc_gen}", f"-I{RATPAK_SRC}", f"-I{CALC_SRC}"] + inc_sdk_flags
	)
	calc_objs: list[Path] = []
	for fname in CALC_SRCS:
		obj = OBJ_DIR / "calc" / f"{Path(fname).stem}.obj"
		add_compile(CALC_SRC / fname, obj, calc_flags, "cxx")
		calc_objs.append(obj)
	calc_stub_obj = OBJ_DIR / "calc" / "calc_stubs.obj"
	add_compile(STUBS_DIR / "calc_stubs.c", calc_stub_obj, BASE_FLAGS + C_ONLY_FLAGS + inc_sdk_flags, "cc")
	calc_objs.append(calc_stub_obj)

	calc_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/entry:WinMainCRTStartup",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
	]
	calc_link_inputs = calc_objs + [
		calc_res,
		OUT_RATPAK,
		LIB_DIR / "msvcrt.lib",
		LIB_DIR / "user32.lib",
		LIB_DIR / "gdi32.lib",
		LIB_DIR / "advapi32.lib",
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "ntdll.lib",
	]
	ninja_lines.append(f"build {esc(str(OUT_CALC))}: link_exe " + " ".join(esc(str(p)) for p in calc_link_inputs))
	ninja_lines.append(f"  lflags = {qflags(calc_lflags)}")
	ninja_lines.append(f"  rsp = {esc(str(OBJ_DIR / 'calc.link.rsp'))}")

	# --- 3. notepad.exe ---
	notepad_flags = (
		BASE_FLAGS + C_ONLY_FLAGS
		+ [f"-I{NOTEPAD_SRC}", f"-I{XP_ROOT / 'shell/osshell/inc'}"] + inc_sdk_flags
	)
	notepad_objs: list[Path] = []
	for fname in NOTEPAD_SRCS:
		src = NOTEPAD_SRC / fname
		if fname == "notepad.c":
			patched = notepad_gen / "notepad.c"
			text = src.read_text(errors="replace").replace(
				"if ((FARPROC) lpfnRegisterPenApp = GetProcAddress(",
				"if (lpfnRegisterPenApp = (void *)GetProcAddress(",
			)
			if not patched.exists() or patched.read_text(errors="replace") != text:
				patched.write_text(text)
			src = patched
		obj = OBJ_DIR / "notepad" / f"{Path(fname).stem}.obj"
		add_compile(src, obj, notepad_flags, "cc")
		notepad_objs.append(obj)
	notepad_stub_obj = OBJ_DIR / "notepad" / "notepad_stubs.obj"
	add_compile(STUBS_DIR / "notepad_stubs.c", notepad_stub_obj, notepad_flags, "cc")
	notepad_objs.append(notepad_stub_obj)

	notepad_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/entry:WinMainCRTStartup",
		"/stack:1048576,69632",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
	]
	notepad_link_inputs = notepad_objs + [
		notepad_res,
		LIB_DIR / "msvcrt.lib",
		LIB_DIR / "comdlg32.lib",
		LIB_DIR / "comctl32.lib",
		LIB_DIR / "user32.lib",
		LIB_DIR / "gdi32.lib",
		LIB_DIR / "advapi32.lib",
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "ntdll.lib",
	]
	ninja_lines.append(f"build {esc(str(OUT_NOTEPAD))}: link_exe " + " ".join(esc(str(p)) for p in notepad_link_inputs))
	ninja_lines.append(f"  lflags = {qflags(notepad_lflags)}")
	ninja_lines.append(f"  rsp = {esc(str(OBJ_DIR / 'notepad.link.rsp'))}")

	ninja_lines.append(f"default {esc(str(OUT_CMD))} {esc(str(OUT_CALC))} {esc(str(OUT_NOTEPAD))}")

	build_ninja = APPS_DIR / "build.ninja"
	build_ninja.write_text("\n".join(ninja_lines) + "\n")

	if args.regen_only:
		print(f"[apps] wrote {build_ninja}")
		return 0

	res = subprocess.run(["ninja", "-f", str(build_ninja)], cwd=APPS_DIR)
	if res.returncode != 0:
		return res.returncode

	print(
		f"[apps] OK: {OUT_CMD} ({OUT_CMD.stat().st_size:,} bytes), "
		f"{OUT_CALC} ({OUT_CALC.stat().st_size:,} bytes), "
		f"{OUT_NOTEPAD} ({OUT_NOTEPAD.stat().st_size:,} bytes)"
	)
	return 0


if __name__ == "__main__":
	sys.exit(main())
