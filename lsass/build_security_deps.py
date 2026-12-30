#!/usr/bin/env python3
"""Build XP SP1 PowerPC msasn1.dll, cryptdll.dll, and secur32.dll for lsasrv."""

from __future__ import annotations

import argparse
from pathlib import Path
import shlex
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = ROOT / "out"
SRC = OUT / "src"
GEN = OUT / "gen"
LIB = OUT / "lib"
OBJ = HERE / "obj_deps"
XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM = Path("/opt/llvm-ppc-nt/bin")

sys.path.insert(0, str(ROOT / "tools"))
from sources import stage_component

MSASN1_SOURCES = [
	"enduser/msasn1/berdecod.c",
	"enduser/msasn1/berencod.c",
	"enduser/msasn1/bit.c",
	"enduser/msasn1/char.c",
	"enduser/msasn1/cintern.c",
	"enduser/msasn1/compare.c",
	"enduser/msasn1/intx.c",
	"enduser/msasn1/perdecod.c",
	"enduser/msasn1/perencod.c",
	"enduser/msasn1/perfn.c",
	"enduser/msasn1/types.c",
	"enduser/msasn1/ms_ut.c",
	"enduser/msasn1/ms_core.c",
	"enduser/msasn1/ms_per.c",
	"enduser/msasn1/nm_ber.c",
	"enduser/msasn1/ms_utf8.c",
]

CRYPTDLL_SOURCES = [
	"ds/security/common/cryptdll/cryptdll.c",
	"ds/security/common/cryptdll/cryptmgr.c",
	"ds/security/common/cryptdll/csummgr.c",
	"ds/security/common/cryptdll/deswrap.c",
	"ds/security/common/cryptdll/mdwrap.c",
	"ds/security/common/cryptdll/lmwrap.c",
	"ds/security/common/cryptdll/nullcs.c",
	"ds/security/common/cryptdll/rng.c",
	"ds/security/common/cryptdll/rc4cwrap.c",
	"ds/security/common/cryptdll/rc4crypt.c",
	"ds/security/common/cryptdll/crc32.c",
	"ds/security/common/cryptdll/shawrap.c",
]

DSYSDBG_SOURCES = [
	"ds/security/common/debug/debuglib/debug.c",
	"ds/security/common/debug/debuglib/assert.c",
	"ds/security/common/debug/debuglib/except.c",
	"ds/security/common/debug/debuglib/safelock.c",
]

SECUR32_SOURCES = [
	"ds/security/base/lsa/security/austub.cxx",
	"ds/security/base/lsa/security/credapi.cxx",
	"ds/security/base/lsa/security/ctxtapi.cxx",
	"ds/security/base/lsa/security/misc.cxx",
	"ds/security/base/lsa/security/suppcred.cxx",
	"ds/security/base/lsa/security/util.cxx",
	"ds/security/base/lsa/security/spmlpc.cxx",
	"ds/security/base/lsa/security/efsp.cxx",
	"ds/security/base/lsa/security/lsap.cxx",
	"ds/security/base/lsa/security/dll/extapi.cxx",
	"ds/security/base/lsa/security/dll/stubs.cxx",
	"ds/security/base/lsa/security/dll/debug.cxx",
	"ds/security/base/lsa/security/dll/support.cxx",
	"ds/security/base/lsa/security/dll/userstub.cxx",
	"ds/security/base/lsa/security/dll/package.cxx",
	"ds/security/base/lsa/security/dll/lsastubs.cxx",
	"ds/security/base/lsa/security/dll/newstubs.cxx",
	"ds/security/base/lsa/security/dll/negstubs.cxx",
	"ds/security/base/lsa/security/dll/sasl.cxx",
	"ds/security/base/lsa/security/dll/xlate.cxx",
]


def esc(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return shlex.join(flags).replace("$", "$$")


def read_exports(pe_path: Path) -> set[str]:
	res = subprocess.run(
		[str(LLVM / "llvm-readobj"), "--coff-exports", str(pe_path)],
		text=True, capture_output=True, check=True,
	)
	exports: set[str] = set()
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name: "):
			exports.add(s[6:].strip())
	return exports


def verify_dll(pe_path: Path, expected_exports: set[str]) -> None:
	res = subprocess.run(
		[str(LLVM / "llvm-readobj"), "--file-headers", "--coff-imports", str(pe_path)],
		text=True, capture_output=True, check=True,
	)
	text = res.stdout
	if "Machine: IMAGE_FILE_MACHINE_POWERPC (0x1F0)" not in text:
		raise RuntimeError(f"{pe_path.name}: not PowerPC PE")

	export_cache: dict[str, set[str]] = {}
	imports: dict[str, list[str]] = {}
	cur_dll: str | None = None
	for line in text.splitlines():
		s = line.strip()
		if s.startswith("Name: ") and s.lower().endswith((".dll", ".exe", ".sys")):
			cur_dll = s[6:].strip()
			imports.setdefault(cur_dll, [])
		elif s.startswith("Symbol: ") and cur_dll is not None:
			imports[cur_dll].append(s[8:].split(" (", 1)[0].strip())

	missing: list[str] = []
	total = 0
	for dll, syms in imports.items():
		total += len(syms)
		key = dll.lower()
		if key not in export_cache:
			cand = OUT / key
			if not cand.exists():
				missing.append(f"{dll}: DLL missing in out/")
				continue
			export_cache[key] = read_exports(cand)
		known = export_cache[key]
		for sym in syms:
			if sym not in known:
				missing.append(f"{dll}!{sym}")
	if missing:
		raise RuntimeError(f"{pe_path.name}: unresolved imports:\n  " + "\n  ".join(missing))

	actual_exports = read_exports(pe_path)
	missing_exports = sorted(expected_exports - actual_exports)
	if missing_exports:
		raise RuntimeError(f"{pe_path.name}: missing exports: {missing_exports}")

	summary = ", ".join(f"{dll} ({len(syms)})" for dll, syms in imports.items())
	print(
		f"[verify] OK {pe_path.name}: {len(actual_exports)}/{len(expected_exports)} exports, "
		f"{total} imports -> {summary}"
	)


def parse_def_exports(def_path: Path) -> set[str]:
	out: set[str] = set()
	in_exp = False
	for raw in def_path.read_text().splitlines():
		line = raw.split(";", 1)[0].strip()
		if not line:
			continue
		if line.upper() == "EXPORTS":
			in_exp = True
			continue
		if in_exp:
			tok = line.split()[0]
			out.add(tok.split("=", 1)[0])
	return out


def build(jobs: int, clean: bool) -> int:
	if clean and OBJ.exists():
		shutil.rmtree(OBJ)
	OBJ.mkdir(parents=True, exist_ok=True)

	stage_component(ROOT, XP, "win32-headers")
	has_layer = any((ROOT / kind / "security-deps").is_dir() for kind in ("patches", "overlays"))
	layer = stage_component(ROOT, XP, "security-deps") if has_layer else None
	layer_deps = [OUT / "components/win32-headers.layers"]
	if has_layer:
		layer_deps.append(OUT / "components/security-deps.layers")

	def resolve(rel: str) -> Path:
		if layer is not None:
			cand = layer / rel
			if cand.exists():
				return cand
		return XP / rel

	# Generate public and private .def files for secur32 from secur32.src.
	sec_src_def = resolve("ds/security/base/lsa/security/dll/secur32.src").read_text()
	secur32_def = OBJ / "secur32.def"
	secur32p_def = OBJ / "secur32p.def"
	secur32_def.write_text(sec_src_def)
	secur32p_def.write_text(sec_src_def.replace("PRIVATE", ""))

	base_includes = [
		GEN / "inc",
		SRC / "base/ntos/inc",
		SRC / "public/internal/base/inc",
		XP / "public/internal/ds/inc",
		XP / "public/internal/ds/inc/crypto",
		XP / "public/internal/drivers/inc",
		XP / "public/internal/enduser/inc",
		XP / "public/internal/com/inc",
		XP / "public/internal/net/inc",
		XP / "ds/inc",
		XP / "ds/security/inc",
		XP / "ds/security/base/lsa/inc",
		OUT / "components/win32-headers/@prepared/public/sdk/inc",
		SRC / "public/sdk/inc",
		SRC / "public/sdk/inc/crt",
		SRC / "public/oak/inc",
		XP / "public/sdk/inc",
		XP / "public/sdk/inc/crt",
	]

	common_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603",
		"-mhard-float",
		"-fno-builtin",
		"-fno-strict-aliasing",
		"-ftrivial-auto-var-init=zero",
		"-fasync-exceptions",
		"-ffunction-sections",
		"-fdata-sections",
		"-O2",
		"-D_WIN32_WINNT=0x0501",
		"-DWINVER=0x0501",
		"-DNTDDI_VERSION=0x05010100",
		"-DWIN32=100",
		"-DWINNT=1",
		"-DPPC=1",
		"-D_PPC_=1",
		"-D_M_PPC",
		"-DDEVL=1",
		"-D_NTSDK",
		"-DFPO=1",
		"-D__stdcall=",
		"-D__cdecl=",
		"-D__fastcall=",
		"-Werror=jump-seh-finally",
		"-Wno-pragma-pack",
		"-Wno-nonportable-include-path",
		"-Wno-microsoft-anon-tag",
		"-Wno-ignored-attributes",
		"-Wno-unknown-pragmas",
		"-Wno-microsoft-enum-forward-reference",
		"-Wno-visibility",
		"-Wno-gnu-folding-constant",
		"-Wno-comment",
		"-Wno-dangling-else",
		"-Wno-invalid-token-paste",
		"-Wno-multichar",
		"-Wno-extra-tokens",
		"-Wno-macro-redefined",
		"-Wno-writable-strings",
		"-Wno-ignored-pragma-intrinsic",
		"-Wno-invalid-source-encoding",
		"-Wno-dll-attribute-on-redeclaration",
	]
	c_flags = [
		"-std=gnu89",
		"-fcommon",
		"-DLANGUAGE_C",
		"-Wno-incompatible-pointer-types",
		"-Wno-incompatible-function-pointer-types",
		"-Wno-int-conversion",
		"-Wno-implicit-function-declaration",
		"-Wno-implicit-int",
		"-Wno-return-type",
	]
	cxx_flags = [
		"-std=c++98",
		"-fms-extensions",
		"-fms-compatibility",
		"-fms-compatibility-version=13.00",
		"-fno-exceptions",
		"-fno-rtti",
		"-fno-sized-deallocation",
		"-fno-threadsafe-statics",
		"-Xclang",
		"-fno-wchar",
		"-Wno-microsoft-goto",
		"-Wno-microsoft-include",
		"-Wno-microsoft-extra-qualification",
		"-Wno-inline-new-delete",
		"-Wno-c++11-narrowing",
		"-Wno-register",
	]

	lines = [
		"ninja_required_version = 1.5",
		f"common = {qflags(common_flags)}",
		f"base_inc = {qflags([f'-I{d}' for d in base_includes])}",
		"rule cc",
		f"  command = {LLVM}/clang $common {qflags(c_flags)} $extra $base_inc -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		f"  command = {LLVM}/clang++ $common {qflags(cxx_flags)} $extra $base_inc -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule rc",
		f"  command = {LLVM}/llvm-rc /C 1252 $rcinc /I{esc(SRC / 'public/sdk/inc')} /I{esc(SRC / 'public/sdk/inc/crt')} /I{esc(SRC / 'public/oak/inc')} /D_PPC_=1 /DPPC=1 /DWINNT=1 /U_WIN64 /FO$out $in",
		"  description = RC $out",
		"rule link",
		f"  command = {LLVM}/lld-link /machine:ppc /nodefaultlib /dll /opt:ref /subsystem:windows,5.01 /version:5.01 /dynamicbase:no /nxcompat:no /tsaware:no /merge:.reldata=.rdata $lflags /out:$out $in",
		"  description = LINK $out",
		"rule implib",
		f"  command = {LLVM}/llvm-lib /machine:ppc /def:$def /out:$out",
		"  description = IMPLIB $out",
	]

	dep_str = (" | " + " ".join(esc(d) for d in layer_deps)) if layer_deps else ""

	def add_group(group: str, rels: list[str], extra: list[str]) -> list[Path]:
		extra_s = qflags(extra)
		objs: list[Path] = []
		for rel in rels:
			src = resolve(rel)
			obj = OBJ / group / f"{src.stem}.obj"
			obj.parent.mkdir(parents=True, exist_ok=True)
			rule = "cxx" if src.suffix.lower() in (".cxx", ".cpp") else "cc"
			lines.append(f"build {esc(obj)}: {rule} {esc(src)}{dep_str}")
			if extra_s:
				lines.append(f"  extra = {extra_s}")
			objs.append(obj)
		return objs

	# 1. msasn1.dll
	msasn1_extra = [
		"-D_WINDOWS", "-DNT5BUILD", "-DENABLE_ALL",
		f"-I{XP / 'enduser/msasn1'}",
	]
	msasn1_objs = add_group("msasn1", MSASN1_SOURCES, msasn1_extra)
	msasn1_res = OBJ / "msasn1/msasn1.res"
	msasn1_rc = resolve("enduser/msasn1/msasn1.rc")
	lines.append(f"build {esc(msasn1_res)}: rc {esc(msasn1_rc)}")
	lines.append(f"  rcinc = /I{esc(msasn1_rc.parent)}")
	msasn1_def = resolve("enduser/msasn1/msasn1.def")
	msasn1_dll = OUT / "msasn1.dll"
	msasn1_lib = LIB / "msasn1.lib"
	msasn1_libs = [LIB / "kernel32.lib", LIB / "user32.lib", LIB / "msvcrt.lib", LIB / "ntdll.lib"]
	lines.append(
		f"build {esc(msasn1_dll)} | {esc(msasn1_lib)}: link "
		f"{' '.join(esc(p) for p in [*msasn1_objs, msasn1_res, *msasn1_libs])} | {esc(msasn1_def)}"
	)
	lines.append(
		f"  lflags = /base:0x75900000 /entry:DllMain /def:{esc(msasn1_def)} /implib:{esc(msasn1_lib)}"
	)

	# 2. cryptdll.dll (reusing our PowerPC clean-room rsa32 primitives)
	crypt_extra = [
		"-DUNICODE", "-D_UNICODE", "-DSECURITY_WIN32",
		f"-I{XP / 'ds/security/common/cryptdll'}",
	]
	crypt_objs = add_group("cryptdll", CRYPTDLL_SOURCES, crypt_extra)
	rsa32_obj = OBJ / "cryptdll/rsa32k.obj"
	lines.append(f"build {esc(rsa32_obj)}: cc {esc(ROOT / 'ksecdd/rsa32k.c')}")
	lines.append("  extra = -DUNICODE")
	crypt_objs.append(rsa32_obj)
	crypt_res = OBJ / "cryptdll/res.res"
	crypt_rc = resolve("ds/security/common/cryptdll/res.rc")
	lines.append(f"build {esc(crypt_res)}: rc {esc(crypt_rc)}")
	lines.append(f"  rcinc = /I{esc(crypt_rc.parent)}")
	crypt_def = resolve("ds/security/common/cryptdll/cryptdll.def")
	crypt_dll = OUT / "cryptdll.dll"
	crypt_lib = LIB / "cryptdll.lib"
	crypt_libs = [LIB / "kernel32.lib", LIB / "advapi32.lib", LIB / "msvcrt.lib", LIB / "ntdll.lib"]
	lines.append(
		f"build {esc(crypt_dll)} | {esc(crypt_lib)}: link "
		f"{' '.join(esc(p) for p in [*crypt_objs, crypt_res, *crypt_libs])} | {esc(crypt_def)}"
	)
	lines.append(
		f"  lflags = /base:0x75A00000 /entry:DllMain /def:{esc(crypt_def)} /implib:{esc(crypt_lib)}"
	)

	# 3. secur32.dll (+ secur32.lib + secur32p.lib)
	dsysdbg_objs = add_group("dsysdbg", DSYSDBG_SOURCES, [
		"-DUNICODE", "-D_UNICODE",
		f"-I{XP / 'ds/security/common/debug/inc'}",
		f"-I{XP / 'ds/security/common/debug/debuglib'}",
	])
	sec_extra = [
		"-DUNICODE", "-D_UNICODE", "-DSECURITY_WIN32", "-DSECURITY_USERMODE",
		f"-I{XP / 'ds/security/base/lsa/security/dll'}",
		f"-I{XP / 'ds/security/base/lsa/security'}",
		f"-I{XP / 'ds/security/base/lsa/security/h'}",
		f"-I{XP / 'ds/security/base/lsa/inc'}",
	]
	sec_objs = add_group("secur32", SECUR32_SOURCES, sec_extra)
	sec_stub_obj = OBJ / "secur32/secur32_stubs.obj"
	lines.append(f"build {esc(sec_stub_obj)}: cc {esc(HERE / 'secur32_stubs.c')}")
	lines.append("  extra = -DUNICODE")
	sec_objs.append(sec_stub_obj)
	sec_res = OBJ / "secur32/res.res"
	sec_rc = resolve("ds/security/base/lsa/security/dll/res.rc")
	lines.append(f"build {esc(sec_res)}: rc {esc(sec_rc)}")
	lines.append(f"  rcinc = /I{esc(sec_rc.parent)}")
	sec_dll = OUT / "secur32.dll"
	sec_lib = LIB / "secur32.lib"
	secp_lib = LIB / "secur32p.lib"
	sec_libs = [LIB / "kernel32.lib", LIB / "advapi32.lib", LIB / "ntdll.lib"]
	lines.append(
		f"build {esc(sec_dll)} | {esc(secp_lib)}: link "
		f"{' '.join(esc(p) for p in [*sec_objs, *dsysdbg_objs, sec_res, *sec_libs])} | {esc(secur32p_def)}"
	)
	lines.append(
		f"  lflags = /base:0x75800000 /entry:DllMain /def:{esc(secur32p_def)} /implib:{esc(secp_lib)}"
	)
	lines.append(f"build {esc(sec_lib)}: implib | {esc(secur32_def)}")
	lines.append(f"  def = {esc(secur32_def)}")

	# 4. msprivs.dll (resource-only privilege display name DLL required by dbpriv.c)
	msprivs_usa = (XP / "ds/security/base/lsa/msprivs/res/msprivs2.usa").read_bytes().decode("utf-16")
	msprivs_rc_gen = OBJ / "msprivs/msprivs_all.rc"
	msprivs_rc_gen.parent.mkdir(parents=True, exist_ok=True)
	msprivs_rc_gen.write_text(
		'#include <windows.h>\n'
		'#include <ntverp.h>\n'
		'#define VER_FILETYPE VFT_DLL\n'
		'#define VER_FILESUBTYPE VFT2_UNKNOWN\n'
		'#define VER_FILEDESCRIPTION_STR "Microsoft Privilege Translations"\n'
		'#define VER_INTERNALNAME_STR "msprivs.dll"\n'
		'#include "common.ver"\n'
		'#include "msprivs2.h"\n'
		+ msprivs_usa + '\n'
	)
	msprivs_res = OBJ / "msprivs/msprivs.res"
	msprivs_dll = OUT / "msprivs.dll"
	lines.append(f"build {esc(msprivs_res)}: rc {esc(msprivs_rc_gen)}")
	lines.append(f"  rcinc = /I{esc(XP / 'ds/security/base/lsa/msprivs')}")
	lines.append(f"build {esc(msprivs_dll)}: link {esc(msprivs_res)}")
	lines.append("  lflags = /base:0x75D00000 /noentry /noimplib")

	lines.append(f"default {esc(msasn1_dll)} {esc(crypt_dll)} {esc(sec_dll)} {esc(sec_lib)} {esc(msprivs_dll)}")

	(HERE / "build_deps.ninja").write_text("\n".join(lines) + "\n")
	rc = subprocess.run(["ninja", "-f", "build_deps.ninja", "-k", "0", "-j", str(jobs)], cwd=HERE).returncode
	if rc != 0:
		return rc

	verify_dll(msasn1_dll, parse_def_exports(msasn1_def))
	verify_dll(crypt_dll, parse_def_exports(crypt_def))
	verify_dll(sec_dll, parse_def_exports(secur32p_def))
	return 0


if __name__ == "__main__":
	parser = argparse.ArgumentParser(description="Build msasn1, cryptdll, secur32")
	parser.add_argument("-j", "--jobs", type=int, default=8)
	parser.add_argument("--clean", action="store_true")
	args = parser.parse_args()
	sys.exit(build(args.jobs, args.clean))
