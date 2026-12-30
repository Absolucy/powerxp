#!/usr/bin/env python3
"""Build Windows XP SP1 PowerPC ksecdd.sys export driver and import library."""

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
OBJ = HERE / "obj"
XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM = Path("/opt/llvm-ppc-nt/bin")

sys.path.insert(0, str(ROOT / "tools"))
from sources import stage_component

KSECDD_SOURCES = [
	"ds/security/base/lsa/security/credapi.cxx",
	"ds/security/base/lsa/security/ctxtapi.cxx",
	"ds/security/base/lsa/security/misc.cxx",
	"ds/security/base/lsa/security/util.cxx",
	"ds/security/base/lsa/security/driver/spmlpc.cxx",
	"ds/security/base/lsa/security/efsp.cxx",
	"ds/security/base/lsa/security/driver/ksecdd.cxx",
	"ds/security/base/lsa/security/driver/stubs.cxx",
	"ds/security/base/lsa/security/driver/support.cxx",
	"ds/security/base/lsa/security/driver/userstub.cxx",
	"ds/security/base/lsa/security/driver/extapi.cxx",
	"ds/security/base/lsa/security/driver/connmgr.cxx",
	"ds/security/base/lsa/security/driver/negapi.cxx",
	"ds/security/base/lsa/security/driver/efs.cxx",
	"ds/security/base/lsa/security/driver/context.cxx",
	"ds/security/base/lsa/security/driver/defer.c",
	"ds/security/base/lsa/security/driver/spn.cxx",
	"ds/security/base/lsa/security/driver/encmem.cxx",
	"ds/security/base/lsa/security/driver/lsamem.cxx",
]

RANDLIBK_SOURCES = [
	"ds/win32/ntcrypto/randlib/randlib.c",
	"ds/win32/ntcrypto/randlib/vlhash.c",
	"ds/win32/ntcrypto/randlib/circhash.c",
	"ds/win32/ntcrypto/randlib/cpu.c",
	"ds/win32/ntcrypto/randlib/seed.c",
	"ds/win32/ntcrypto/randlib/rc4safe.c",
	"ds/win32/ntcrypto/randlib/umkm.c",
]

CRYPTK_SOURCES = [
	"ds/security/common/cryptdll/cryptdll.c",
	"ds/security/common/cryptdll/cryptmgr.c",
	"ds/security/common/cryptdll/csummgr.c",
	"ds/security/common/cryptdll/deswrap.c",
	"ds/security/common/cryptdll/mdwrap.c",
	"ds/security/common/cryptdll/nullcs.c",
	"ds/security/common/cryptdll/rng.c",
	"ds/security/common/cryptdll/rc4cwrap.c",
	"ds/security/common/cryptdll/rc4crypt.c",
	"ds/security/common/cryptdll/crc32.c",
	"ds/security/common/cryptdll/shawrap.c",
]

KERBKRNL_SOURCES = [
	"ds/security/protocols/kerberos/kernel/ctxtmgr.cxx",
	"ds/security/protocols/kerberos/kernel/kerblist.cxx",
	"ds/security/protocols/kerberos/kernel/krnlapi.cxx",
	"ds/security/protocols/kerberos/kernel/cpgssutl.cxx",
]

NTLMKRNL_SOURCES = [
	"ds/security/protocols/msv_sspi/kernel/krnlapi.cxx",
	"ds/security/protocols/msv_sspi/crc32.c",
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


def verify_ksecdd(sys_path: Path, def_path: Path) -> None:
	res = subprocess.run(
		[str(LLVM / "llvm-readobj"), "--file-headers", "--sections", "--coff-imports", str(sys_path)],
		text=True, capture_output=True, check=True,
	)
	text = res.stdout
	for needle in (
		"Machine: IMAGE_FILE_MACHINE_POWERPC (0x1F0)",
		"SectionAlignment: 4096",
		"Subsystem: IMAGE_SUBSYSTEM_NATIVE",
	):
		if needle not in text:
			raise RuntimeError(f"{sys_path.name}: missing expected PE header field {needle!r}")

	export_tables = {
		"ntoskrnl.exe": read_exports(OUT / "ntkrnlmp.exe"),
		"hal.dll": read_exports(OUT / "hal.dll"),
	}
	imports: dict[str, list[str]] = {}
	cur_dll: str | None = None
	for line in text.splitlines():
		s = line.strip()
		if s.startswith("Name: ") and s.lower().endswith((".exe", ".dll", ".sys")):
			cur_dll = s[6:].strip()
			imports.setdefault(cur_dll, [])
		elif s.startswith("Symbol: ") and cur_dll is not None:
			imports[cur_dll].append(s[8:].split(" (", 1)[0].strip())

	missing: list[str] = []
	total = 0
	for dll, syms in imports.items():
		total += len(syms)
		known = export_tables.get(dll.lower())
		if known is None:
			missing.append(f"{dll}: unknown module")
			continue
		for sym in syms:
			if sym not in known:
				missing.append(f"{dll}!{sym}")
	if missing:
		raise RuntimeError(f"{sys_path.name}: unresolved imports:\n  " + "\n  ".join(missing))

	# Check all exports listed in ksecdd.def are present.
	want_exports: set[str] = set()
	in_exports = False
	for raw in def_path.read_text().splitlines():
		line = raw.split(";", 1)[0].strip()
		if not line:
			continue
		if line.upper() == "EXPORTS":
			in_exports = True
			continue
		if in_exports:
			want_exports.add(line.split()[0])
	actual_exports = read_exports(sys_path)
	missing_exports = sorted(want_exports - actual_exports)
	if missing_exports:
		raise RuntimeError(f"{sys_path.name}: missing exports: {missing_exports}")

	summary = ", ".join(f"{dll} ({len(syms)})" for dll, syms in imports.items())
	print(
		f"[verify] OK {sys_path.name}: PPC/4096/NATIVE, {len(actual_exports)}/{len(want_exports)} exports, "
		f"{total} imports verified -> {summary}"
	)


def build(jobs: int, clean: bool) -> int:
	if clean and OBJ.exists():
		shutil.rmtree(OBJ)
	OBJ.mkdir(parents=True, exist_ok=True)

	stage_component(ROOT, XP, "driver-headers")
	has_layer = any((ROOT / kind / "ksecdd").is_dir() for kind in ("patches", "overlays"))
	layer = stage_component(ROOT, XP, "ksecdd") if has_layer else None
	layer_deps = [OUT / "components/driver-headers.layers"]
	if has_layer:
		layer_deps.append(OUT / "components/ksecdd.layers")

	def resolve(rel: str) -> Path:
		if layer is not None:
			candidate = layer / rel
			if candidate.exists():
				return candidate
		return XP / rel

	ddk_inc = OUT / "components/driver-headers/public/ddk/inc"
	ifs_inc = OUT / "components/driver-headers/public/ifskit/inc"
	drv_inc = ROOT / "drivers/inc"
	gen_inc = OBJ / "inc"
	gen_inc.mkdir(parents=True, exist_ok=True)
	gss_alias = gen_inc / "gssapiP.h"
	gss_want = XP / "ds/security/protocols/kerberos/client2/gssapip.h"
	if not gss_alias.is_symlink() or gss_alias.resolve() != gss_want.resolve():
		gss_alias.unlink(missing_ok=True)
		gss_alias.symlink_to(gss_want)

	base_includes = [
		HERE / "inc",
		gen_inc,
		ddk_inc,
		ifs_inc,
		drv_inc,
		GEN / "inc",
		GEN / "bugcodes",
		GEN / "ntiologc",
		SRC / "base/ntos/inc",
		SRC / "base/inc",
		SRC / "public/internal/base/inc",
		XP / "public/internal/drivers/inc",
		XP / "public/internal/ds/inc",
		XP / "public/internal/ds/inc/crypto",
		XP / "public/internal/net/inc",
		XP / "public/internal/enduser/inc",
		XP / "ds/inc",
		XP / "ds/security/inc",
		XP / "ds/security/base/lsa/inc",
		SRC / "public/sdk/inc",
		SRC / "public/sdk/inc/crt",
		SRC / "public/oak/inc",
		SRC / "public/ddk/inc",
		XP / "public/ddk/inc",
		XP / "public/ddk/inc/wdm",
	]

	common_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603",
		"-mhard-float",
		"-fno-builtin",
		"-fno-strict-aliasing",
		"-ftrivial-auto-var-init=zero",
		"-fasync-exceptions",
		"-O2",
		"-D_WIN32_WINNT=0x0501",
		"-DWINVER=0x0501",
		"-DNTDDI_VERSION=0x05010100",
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

	ksec_def = resolve("ds/security/base/lsa/security/driver/ksecdd.def")
	ksec_rc = resolve("ds/security/base/lsa/security/driver/res.rc")
	out_sys = OUT / "ksecdd.sys"
	out_lib = LIB / "ksecdd.lib"

	link_flags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/dll",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/entry:DriverEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/base:0x10000",
		"/section:INIT,erd",
		"/merge:PAGER32C=PAGEMSG",
		"/merge:PAGER32R=PAGEMSG",
		f"/def:{ksec_def}",
		f"/implib:{out_lib}",
		f"/map:{OBJ / 'ksecdd.map'}",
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
		f"  command = {LLVM}/llvm-rc /C 1252 /I{esc(ksec_rc.parent)} "
		f"/I{esc(SRC / 'public/sdk/inc')} /I{esc(SRC / 'public/sdk/inc/crt')} "
		f"/I{esc(SRC / 'public/oak/inc')} /D_PPC_=1 /DPPC=1 /DWINNT=1 /U_WIN64 /FO$out $in",
		"  description = RC $out",
		"rule link",
		f"  command = {LLVM}/lld-link {qflags(link_flags)} /out:$out $in",
		"  description = LINK $out",
	]

	dep_str = " ".join(esc(d) for d in layer_deps)
	objects: list[Path] = []

	def add_group(group: str, rels: list[str], extra: list[str]) -> None:
		extra_s = qflags(extra)
		for rel in rels:
			src = resolve(rel)
			obj = OBJ / group / f"{src.stem}.obj"
			obj.parent.mkdir(parents=True, exist_ok=True)
			rule = "cxx" if src.suffix.lower() in (".cxx", ".cpp") else "cc"
			lines.append(f"build {esc(obj)}: {rule} {esc(src)} | {dep_str}")
			if extra_s:
				lines.append(f"  extra = {extra_s}")
			objects.append(obj)

	ksec_extra = [
		"-DSEC_KMODE",
		"-D_NTDRIVER_",
		f"-I{XP / 'ds/security/base/lsa/security/driver'}",
		f"-I{XP / 'ds/security/base/lsa/security'}",
		f"-I{XP / 'ds/security/base/lsa/security/ntlm'}",
		f"-I{XP / 'ds/security/base/lsa/security/h'}",
	]
	add_group("ksecdd", KSECDD_SOURCES, ksec_extra)

	randlib_extra = [
		"-DKMODE_RNG",
		"-D_NTDRIVER_",
		f"-I{XP / 'ds/win32/ntcrypto/randlib'}",
		f"-I{XP / 'ds/win32/ntcrypto/inc'}",
	]
	add_group("randlibk", RANDLIBK_SOURCES, randlib_extra)

	cryptk_extra = [
		"-DUNICODE",
		"-DSECURITY_WIN32",
		"-DKERNEL_MODE",
		"-D_NTDRIVER_",
		f"-I{XP / 'ds/security/common/cryptdll'}",
	]
	add_group("cryptk", CRYPTK_SOURCES, cryptk_extra)

	kerb_extra = [
		"-DRPC_NO_WINDOWS_H",
		"-DSECURITY_WIN32",
		"-DUNICODE",
		"-D_NTDRIVER_",
		f"-I{XP / 'ds/security/protocols/kerberos/kernel'}",
		f"-I{XP / 'ds/security/protocols/kerberos'}",
		f"-I{XP / 'ds/security/protocols/kerberos/inc'}",
		f"-I{XP / 'ds/security/protocols/kerberos/idl'}",
		f"-I{XP / 'ds/security/protocols/kerberos/client2'}",
		f"-I{XP / 'ds/netapi/inc'}",
	]
	add_group("kerbkrnl", KERBKRNL_SOURCES, kerb_extra)

	ntlm_extra = [
		"-DRPC_NO_WINDOWS_H",
		"-DSECURITY_WIN32",
		"-DKMODE_NTLM",
		"-D_NTDRIVER_",
		f"-I{XP / 'ds/security/protocols/msv_sspi/kernel'}",
		f"-I{XP / 'ds/security/protocols/msv_sspi'}",
	]
	add_group("ntlmkrnl", NTLMKRNL_SOURCES, ntlm_extra)

	# PowerPC clean-room rsa32k crypto primitives + compiler intrinsics.
	for name, src_path in (("rsa32k", HERE / "rsa32k.c"), ("ppc_intrinsics", ROOT / "drivers/ppc_intrinsics.c")):
		obj = OBJ / f"{name}.obj"
		lines.append(f"build {esc(obj)}: cc {esc(src_path)} | {dep_str}")
		lines.append("  extra = -D_NTDRIVER_")
		objects.append(obj)

	res_obj = OBJ / "res.res"
	lines.append(f"build {esc(res_obj)}: rc {esc(ksec_rc)}")
	objects.append(res_obj)

	libs = [LIB / "ntoskrnl.lib", LIB / "hal.lib", LIB / "libcntpr.lib"]
	link_inputs = " ".join(esc(p) for p in [*objects, *libs])
	lines.append(f"build {esc(out_sys)} | {esc(out_lib)}: link {link_inputs} | {esc(ksec_def)}")
	lines.append(f"default {esc(out_sys)}")

	(HERE / "build.ninja").write_text("\n".join(lines) + "\n")
	rc = subprocess.run(["ninja", "-k", "0", "-j", str(jobs)], cwd=HERE).returncode
	if rc != 0:
		return rc
	print(f"[ksecdd] OK {out_sys} ({out_sys.stat().st_size:,} bytes)")
	verify_ksecdd(out_sys, ksec_def)
	return 0


if __name__ == "__main__":
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC ksecdd.sys")
	parser.add_argument("-j", "--jobs", type=int, default=8)
	parser.add_argument("--clean", action="store_true", help="Recompile all objects")
	args = parser.parse_args()
	sys.exit(build(args.jobs, args.clean))
