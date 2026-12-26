#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC winmm.dll and macsnd.dll."""

from __future__ import annotations

import argparse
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

OBJ_DIR = MOD_DIR / "obj"
GEN_LOCAL_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
WINMM_SRC = XP_ROOT / "multimedia/media/winmm"
MACINTOSH_DIR = Path("/home/lucy/Code/random-bs/maciNTosh")
MACSND_DLL_SRC = MACINTOSH_DIR / "macsnddrv/dll"
MACSND_INC = MACINTOSH_DIR / "macsnddrv/inc"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_WINMM_DLL = OUT_DIR / "winmm.dll"
OUT_WINMM_IMP = LIB_DIR / "winmm.lib"
OUT_MACSND_DLL = OUT_DIR / "macsnd.dll"
OUT_SNDTEST_EXE = OUT_DIR / "sndtest.exe"

WINMM_C_SOURCES = [
	"regapi.c",
	"csrthrd.c",
	"auxout.c",
	"drvr.c",
	"drvrrare.c",
	"debug.c",
	"joy.c",
	"mixer.c",
	"mmwow32.c",
	"mmwowmci.c",
	"mci.c",
	"mciparse.c",
	"mcisys.c",
	"mmwnd.c",
	"mmio.c",
	"mmioriff.c",
	"mmiomisc.c",
	"midi.c",
	"midistrm.c",
	"playsnd.c",
	"playwav.c",
	"time.c",
	"task.c",
	"util.c",
	"winmm.c",
	"wave.c",
	"clock.c",
	"midiemu.c",
	"pref.c",
]

MACSND_DLL_SOURCES = [
	"drvproc.c",
	"wave.c",
	"mixer.c",
]

COMMON_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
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
	"-DLANGUAGE_C",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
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
	"-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations",
	"-Wno-switch",
	"-Wno-extra-tokens",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def preprocess_def(src: Path, dst: Path) -> None:
	cmd = [str(CLANG), "-E", "-P", "-x", "c", "-DWINNT=1", str(src)]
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

	def_out = GEN_LOCAL_DIR / "winmm.def"
	preprocess_def(WINMM_SRC / "winmm.def", def_out)

	# Case-alias Mcihwnd.ico -> mcihwnd.ico for llvm-rc on Linux.
	ico_dst = INC_DIR / "Mcihwnd.ico"
	if not ico_dst.exists():
		shutil.copy2(WINMM_SRC / "mcihwnd.ico", ico_dst)

	# llvm-rc rejects unary -1L inside RCDATA; 0xFFFFFFFFL is bit-identical.
	mci_rc = (WINMM_SRC / "mci.rc").read_text(errors="replace")
	mci_rc = mci_rc.replace('L"mapper\\0",         -1L,', 'L"mapper\\0",         0xFFFFFFFFL,')
	(INC_DIR / "mci.rc").write_text(mci_rc)
	shutil.copy2(WINMM_SRC / "winmm.rc", INC_DIR / "winmm.rc")

	# Patch MSVC lvalue casts and duplicate winioctl.h under INITGUID for Clang.
	mcip = (WINMM_SRC / "mciparse.c").read_text(errors="replace")
	for old, new in [
		("(LPBYTE)lpScan = (LPBYTE)lpScan + mciEatCommandEntry(lpScan, NULL, &wID);", "lpScan = (LPWSTR)((LPBYTE)lpScan + mciEatCommandEntry(lpScan, NULL, &wID));"),
		("(LPBYTE)lpScan = (LPBYTE)lpScan + wLen;", "lpScan = (LPWSTR)((LPBYTE)lpScan + wLen);"),
		("(LPBYTE)lpItem = (LPBYTE)lpItem +\n                     mciEatCommandEntry(lpItem, &dwValue, &wID);", "lpItem = (LPWSTR)((LPBYTE)lpItem + mciEatCommandEntry(lpItem, &dwValue, &wID));"),
		("(LPBYTE)lpItem = (LPBYTE)lpItem +\n                        mciEatCommandEntry (lpItem, &dwValue, &wID);", "lpItem = (LPWSTR)((LPBYTE)lpItem + mciEatCommandEntry (lpItem, &dwValue, &wID));"),
		("(LPBYTE)lpFirstCommandItem = (LPBYTE)lpFirstCommandItem + uLen;", "lpFirstCommandItem = (LPWSTR)((LPBYTE)lpFirstCommandItem + uLen);"),
		("(LPBYTE)lpOutputParams = (LPBYTE)lpOutputParams + wHeaderSize;", "lpOutputParams = (LPDWORD)((LPBYTE)lpOutputParams + wHeaderSize);"),
		("(LPBYTE)lpCurrentCommandItem = (LPBYTE)lpCurrentCommandItem + uLen;", "lpCurrentCommandItem = (LPWSTR)((LPBYTE)lpCurrentCommandItem + uLen);"),
		("(LPBYTE)lpCurrentCommandItem = (LPBYTE)lpCurrentCommandItem\n                           + mciEatCommandEntry (lpCurrentCommandItem, &dwValue, &wID);", "lpCurrentCommandItem = (LPWSTR)((LPBYTE)lpCurrentCommandItem + mciEatCommandEntry (lpCurrentCommandItem, &dwValue, &wID));"),
	]:
		if old not in mcip:
			raise RuntimeError(f"mciparse.c patch target not found: {old!r}")
		mcip = mcip.replace(old, new)
	(PATCHED_DIR / "mciparse.c").write_text(mcip)

	joy = (WINMM_SRC / "joy.c").read_text(errors="replace")
	joy = joy.replace("#include <winioctl.h>\n", "")
	joy = joy.replace("(void*)g_pdijc = (void*)g_pdi = NULL;", "g_pdijc = NULL; g_pdi = NULL;")
	joy = joy.replace("(void*)pdidTemp = NULL;", "pdidTemp = NULL;")
	(PATCHED_DIR / "joy.c").write_text(joy)

	wave = (WINMM_SRC / "wave.c").read_text(errors="replace")
	wave = wave.replace("(UINT_PTR)hwo = WAVE_MAPPER;", "hwo = (HWAVEOUT)(UINT_PTR)WAVE_MAPPER;")
	# Without msacm32.drv (wavemapper), WAVE_MAPPER must fall back to the first physical wave device.
	old_mapper = (
		"    if (WAVE_MAPPER == id)\n"
		"    {\n"
		"        id = 0;\n"
		"    \tfor (pwavedrv = pwavedrvZ->Next; pwavedrv != pwavedrvZ; pwavedrv = pwavedrv->Next)\n"
		"    \t{\n"
		"\t    if (pwavedrv->fdwDriver & MMDRV_MAPPER) break;\n"
		"\t}\n"
		"    } else {"
	)
	new_mapper = (
		"    if (WAVE_MAPPER == id)\n"
		"    {\n"
		"        id = 0;\n"
		"        for (pwavedrv = pwavedrvZ->Next; pwavedrv != pwavedrvZ; pwavedrv = pwavedrv->Next)\n"
		"        {\n"
		"            if (pwavedrv->fdwDriver & MMDRV_MAPPER) break;\n"
		"        }\n"
		"        if (pwavedrv == pwavedrvZ)\n"
		"        {\n"
		"            for (pwavedrv = pwavedrvZ->Next; pwavedrv != pwavedrvZ; pwavedrv = pwavedrv->Next)\n"
		"            {\n"
		"                if (pwavedrv->NumDevs > 0) break;\n"
		"            }\n"
		"        }\n"
		"    } else {"
	)
	if old_mapper not in wave:
		raise RuntimeError("wave.c WAVE_MAPPER fallback patch target not found")
	wave = wave.replace(old_mapper, new_mapper, 1)
	(PATCHED_DIR / "wave.c").write_text(wave)

	midi = (WINMM_SRC / "midiemu.c").read_text(errors="replace")
	midi = midi.replace("((LPBYTE)lpdwBuffer) += (x);", "lpdwBuffer = (LPDWORD)((LPBYTE)lpdwBuffer + (x));")
	(PATCHED_DIR / "midiemu.c").write_text(midi)

	return def_out


def verify_dll(dll_path: Path, expected_base: int, export_tables: dict[str, set[str]]) -> None:
	res = subprocess.run(
		[str(LLVM_READOBJ), "--file-headers", "--coff-imports", "--coff-exports", str(dll_path)],
		text=True,
		capture_output=True,
		check=True,
	)
	text = res.stdout
	if "Machine: IMAGE_FILE_MACHINE_POWERPC (0x1F0)" not in text:
		raise RuntimeError(f"{dll_path.name}: not PowerPC COFF")
	base_str = f"ImageBase: 0x{expected_base:X}"
	if base_str not in text:
		raise RuntimeError(f"{dll_path.name}: missing {base_str}")

	imports: dict[str, list[str]] = {}
	cur_dll: str | None = None
	in_exports = False
	export_count = 0
	for line in text.splitlines():
		s = line.strip()
		if s.startswith("Export {"):
			in_exports = True
			export_count += 1
			continue
		if in_exports:
			continue
		if s.startswith("Name: ") and s.lower().endswith((".dll", ".exe")):
			cur_dll = s[6:].strip()
			imports.setdefault(cur_dll, [])
		elif s.startswith("Symbol: ") and cur_dll is not None:
			sym = s[8:].split(" (", 1)[0].strip()
			imports[cur_dll].append(sym)

	missing: list[str] = []
	for dll, syms in imports.items():
		key = dll.lower()
		if key not in export_tables:
			missing.append(f"{dll}: unknown DLL")
			continue
		known = export_tables[key]
		for sym in syms:
			if sym not in known:
				missing.append(f"{dll}!{sym}")
	if missing:
		raise RuntimeError(f"{dll_path.name}: unresolved imports:\n  " + "\n  ".join(missing))
	summary = ", ".join(f"{dll} ({len(syms)})" for dll, syms in imports.items())
	print(f"[verify] OK {dll_path.name}: base=0x{expected_base:08X}, {export_count} exports, imports -> {summary}")


def read_exports(pe_path: Path) -> set[str]:
	res = subprocess.run([str(LLVM_READOBJ), "--coff-exports", str(pe_path)], text=True, capture_output=True, check=True)
	out: set[str] = set()
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name: "):
			out.add(s[6:].strip())
	return out


def main() -> int:
	parser = argparse.ArgumentParser(description="Build XP SP1 PPC winmm.dll and macsnd.dll")
	parser.add_argument("--force", action="store_true", help="Clean objects before building")
	args = parser.parse_args()

	if args.force and OBJ_DIR.exists():
		shutil.rmtree(OBJ_DIR)
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "winmm").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "macsnd").mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

	winmm_def = stage_generated()

	winmm_inc = [
		"-I", str(INC_DIR),
		"-I", str(WINMM_SRC),
		"-I", str(XP_ROOT / "multimedia/media/inc"),
		"-I", str(XP_ROOT / "multimedia/inc"),
		"-I", str(XP_ROOT / "public/internal/multimedia/inc"),
		"-I", str(XP_ROOT / "public/internal/termsrv/inc"),
		"-I", str(XP_ROOT / "public/internal/windows/inc"),
		"-I", str(XP_ROOT / "public/internal/base/inc"),
		"-I", str(GEN_DIR),
		"-I", str(SRC_DIR / "public/sdk/inc"),
		"-I", str(SRC_DIR / "public/ddk/inc"),
		"-I", str(XP_ROOT / "public/sdk/inc"),
		"-I", str(XP_ROOT / "public/ddk/inc"),
		"-I", str(XP_ROOT / "public/sdk/inc/crt"),
		"-I", str(BUILD_ROOT / "crt/inc"),
	]
	winmm_cflags = COMMON_FLAGS + [
		"-D_WINMM_",
		"-DAGFX_EXPORTS",
		"-Dtry=__try",
		"-Dexcept=__except",
		"-Dfinally=__finally",
		"-Dleave=__leave",
	] + winmm_inc

	macsnd_inc = [
		"-I", str(MACSND_DLL_SRC),
		"-I", str(MACSND_INC),
		"-I", str(GEN_DIR),
		"-I", str(SRC_DIR / "public/sdk/inc"),
		"-I", str(SRC_DIR / "public/ddk/inc"),
		"-I", str(XP_ROOT / "public/sdk/inc"),
		"-I", str(XP_ROOT / "public/ddk/inc"),
		"-I", str(XP_ROOT / "public/sdk/inc/crt"),
		"-I", str(BUILD_ROOT / "crt/inc"),
	]
	macsnd_cflags = COMMON_FLAGS + ["-DUNICODE", "-D_UNICODE", "-DMACSND_NO_SCM_INSTALL"] + macsnd_inc

	winmm_rc_pp = OBJ_DIR / "winmm/winmm.rc.pp"
	winmm_res = OBJ_DIR / "winmm/winmm.res"
	macsnd_rc_pp = OBJ_DIR / "macsnd/macsnd_dll.rc.pp"
	macsnd_res = OBJ_DIR / "macsnd/macsnd_dll.res"

	rc_defs = ["-DRC_INVOKED", "-D_WIN32", "-DWIN32", "-DNT", "-DWINNT=1", "-D_PPC_=1"]
	winmm_rc_flags = rc_defs + winmm_inc
	macsnd_rc_flags = rc_defs + macsnd_inc

	winmm_objs: list[Path] = []
	macsnd_objs: list[Path] = []
	ninja_lines = [
		"ninja_required_version = 1.5",
		"",
		"rule cc_winmm",
		f"  command = {shlex.quote(str(CLANG))} {qflags(winmm_cflags)} -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(winmm) $in",
		"",
		"rule cc_macsnd",
		f"  command = {shlex.quote(str(CLANG))} {qflags(macsnd_cflags)} -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(macsnd) $in",
		"",
		"rule rc_winmm",
		f"  command = {shlex.quote(str(CLANG))} -E -xc {qflags(winmm_rc_flags)} $in -o $pp && {shlex.quote(str(LLVM_RC))} /C 1252 /I {shlex.quote(str(INC_DIR))} /I {shlex.quote(str(WINMM_SRC))} /fo $out $pp",
		"  description = RC $in",
		"",
		"rule rc_macsnd",
		f"  command = {shlex.quote(str(CLANG))} -E -xc {qflags(macsnd_rc_flags)} $in -o $pp && {shlex.quote(str(LLVM_RC))} /C 1252 /I {shlex.quote(str(MACSND_DLL_SRC))} /fo $out $pp",
		"  description = RC $in",
		"",
		"rule link_winmm",
		f"  command = {shlex.quote(str(LLD_LINK))} /machine:ppc /nodefaultlib /dll /dynamicbase:no /nxcompat:no /tsaware:no /merge:.reldata=.rdata /subsystem:windows,5.01 /version:5.01 /base:0x76B40000 /entry:DllInstanceInit /def:$def /implib:$implib /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in_objs $libs",
		"  description = LINK winmm.dll",
		"",
		"rule link_macsnd",
		f"  command = {shlex.quote(str(LLD_LINK))} /machine:ppc /nodefaultlib /dll /dynamicbase:no /nxcompat:no /tsaware:no /merge:.reldata=.rdata /subsystem:windows,5.01 /version:5.01 /base:0x6BC00000 /entry:DllMain /def:$def /noimplib /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in_objs $libs",
		"  description = LINK macsnd.dll",
		"",
	]

	for fname in WINMM_C_SOURCES:
		src = (PATCHED_DIR / fname) if (PATCHED_DIR / fname).exists() else (WINMM_SRC / fname)
		obj = OBJ_DIR / "winmm" / (Path(fname).stem + ".obj")
		winmm_objs.append(obj)
		ninja_lines.append(f"build {esc(str(obj))}: cc_winmm {esc(str(src))}")

	stub_src = MOD_DIR / "audiosrv_stubs.c"
	stub_obj = OBJ_DIR / "winmm/audiosrv_stubs.obj"
	winmm_objs.append(stub_obj)
	ninja_lines.append(f"build {esc(str(stub_obj))}: cc_winmm {esc(str(stub_src))}")

	ninja_lines.append(f"build {esc(str(winmm_res))}: rc_winmm {esc(str(INC_DIR / 'winmm.rc'))}")
	ninja_lines.append(f"  pp = {shlex.quote(str(winmm_rc_pp))}")

	winmm_libs = [
		LIB_DIR / "user32p.lib",
		LIB_DIR / "gdi32.lib",
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "advapi32.lib",
		LIB_DIR / "ntdll.lib",
		LIB_DIR / "libcntpr.lib",
	]
	winmm_link_inputs = [str(o) for o in winmm_objs] + [str(winmm_res)]
	ninja_lines.append(
		f"build {esc(str(OUT_WINMM_DLL))} | {esc(str(OUT_WINMM_IMP))}: link_winmm "
		+ " ".join(esc(p) for p in winmm_link_inputs + [str(winmm_def)] + [str(l) for l in winmm_libs])
	)
	ninja_lines.append(f"  def = {shlex.quote(str(winmm_def))}")
	ninja_lines.append(f"  implib = {shlex.quote(str(OUT_WINMM_IMP))}")
	ninja_lines.append(f"  in_objs = {qflags(winmm_link_inputs)}")
	ninja_lines.append(f"  libs = {qflags([str(l) for l in winmm_libs])}")

	for fname in MACSND_DLL_SOURCES:
		src = MACSND_DLL_SRC / fname
		obj = OBJ_DIR / "macsnd" / (Path(fname).stem + ".obj")
		macsnd_objs.append(obj)
		ninja_lines.append(f"build {esc(str(obj))}: cc_macsnd {esc(str(src))}")

	ninja_lines.append(f"build {esc(str(macsnd_res))}: rc_macsnd {esc(str(MACSND_DLL_SRC / 'macsnd_dll.rc'))}")
	ninja_lines.append(f"  pp = {shlex.quote(str(macsnd_rc_pp))}")

	macsnd_libs = [
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "user32.lib",
		OUT_WINMM_IMP,
		LIB_DIR / "ntdll.lib",
		LIB_DIR / "libcntpr.lib",
	]
	macsnd_def = MACSND_DLL_SRC / "macsnd.def"
	macsnd_link_inputs = [str(o) for o in macsnd_objs] + [str(macsnd_res)]
	ninja_lines.append(
		f"build {esc(str(OUT_MACSND_DLL))}: link_macsnd "
		+ " ".join(esc(p) for p in macsnd_link_inputs + [str(macsnd_def)] + [str(l) for l in macsnd_libs])
	)
	ninja_lines.append(f"  def = {shlex.quote(str(macsnd_def))}")
	ninja_lines.append(f"  in_objs = {qflags(macsnd_link_inputs)}")
	ninja_lines.append(f"  libs = {qflags([str(l) for l in macsnd_libs])}")
	ninja_lines.extend([
		"rule link_sndtest",
		f"  command = {shlex.quote(str(LLD_LINK))} /machine:ppc /nodefaultlib /dynamicbase:no /nxcompat:no /tsaware:no /merge:.reldata=.rdata /subsystem:console,5.01 /version:5.01 /base:0x01000000 /entry:mainCRTStartup /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in_objs $libs",
		"  description = LINK sndtest.exe",
		"",
	])

	sndtest_src = MOD_DIR / "sndtest.c"
	sndtest_obj = OBJ_DIR / "macsnd/sndtest.obj"
	crt0_obj = BUILD_ROOT / "apps/obj/crt0_con.obj"
	sndtest_libs = [
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "msvcrt.lib",
		OUT_WINMM_IMP,
		LIB_DIR / "ntdll.lib",
		LIB_DIR / "libcntpr.lib",
	]
	ninja_lines.append(f"build {esc(str(sndtest_obj))}: cc_macsnd {esc(str(sndtest_src))}")
	sndtest_inputs = [str(sndtest_obj)] + ([str(crt0_obj)] if crt0_obj.exists() else [])
	ninja_lines.append(
		f"build {esc(str(OUT_SNDTEST_EXE))}: link_sndtest "
		+ " ".join(esc(p) for p in sndtest_inputs + [str(l) for l in sndtest_libs])
	)
	ninja_lines.append(f"  in_objs = {qflags(sndtest_inputs)}")
	ninja_lines.append(f"  libs = {qflags([str(l) for l in sndtest_libs])}")
	ninja_lines.append(f"default {esc(str(OUT_WINMM_DLL))} {esc(str(OUT_MACSND_DLL))} {esc(str(OUT_SNDTEST_EXE))}")
	ninja_lines.append("")

	ninja_file = MOD_DIR / "build.ninja"
	ninja_file.write_text("\n".join(ninja_lines))
	subprocess.run(["ninja", "-f", str(ninja_file)], check=True)

	export_tables = {
		"ntdll.dll": read_exports(OUT_DIR / "ntdll.dll"),
		"kernel32.dll": read_exports(OUT_DIR / "kernel32.dll"),
		"advapi32.dll": read_exports(OUT_DIR / "advapi32.dll"),
		"gdi32.dll": read_exports(OUT_DIR / "gdi32.dll"),
		"user32.dll": read_exports(OUT_DIR / "user32.dll"),
		"winmm.dll": read_exports(OUT_WINMM_DLL),
	}
	verify_dll(OUT_WINMM_DLL, 0x76B40000, export_tables)
	verify_dll(OUT_MACSND_DLL, 0x6BC00000, export_tables)
	print(f"[winmm] built {OUT_WINMM_DLL} ({OUT_WINMM_DLL.stat().st_size:,} bytes) + {OUT_MACSND_DLL} ({OUT_MACSND_DLL.stat().st_size:,} bytes)")
	return 0


if __name__ == "__main__":
	sys.exit(main())
