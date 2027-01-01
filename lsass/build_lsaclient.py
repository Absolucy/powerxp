#!/usr/bin/env python3
"""Build XP's real LSA RPC client DLL (lsaclient.dll) forwarded from advapi32."""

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
OBJ = HERE / "obj_lsaclient"
XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM = Path("/opt/llvm-ppc-nt/bin")

sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(HERE))
from build_security_deps import verify_dll
from idl import generate as generate_idl
from sources import stage_component


def esc(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return shlex.join(flags).replace("$", "$$")


def forwarded_exports() -> list[str]:
	names: list[str] = []
	for line in (ROOT / "advapi32/advapi32.def").read_text().splitlines():
		_, sep, rhs = line.partition("=lsaclient.")
		if sep:
			names.append(rhs.strip())
	if not names:
		raise RuntimeError("Missing lsaclient forwarders in advapi32/advapi32.def")
	return list(dict.fromkeys(names))


def build(jobs: int, clean: bool) -> int:
	if clean and OBJ.exists():
		shutil.rmtree(OBJ)
	OBJ.mkdir(parents=True, exist_ok=True)

	idl_gen = generate_idl()
	stage_component(ROOT, XP, "win32-headers")
	has_layer = any((ROOT / kind / "lsaclient").is_dir() for kind in ("patches", "overlays"))
	layer = stage_component(ROOT, XP, "lsaclient") if has_layer else None
	layer_deps = [OUT / "components/win32-headers.layers"]
	if layer is not None:
		layer_deps.append(OUT / "components/lsaclient.layers")

	def resolve(rel: str) -> Path:
		if layer is not None:
			cand = layer / rel
			if cand.exists():
				return cand
		return XP / rel

	includes = [
		idl_gen,
		XP / "ds/security/base/lsa/uclient",
		XP / "ds/security/base/lsa/inc",
		XP / "ds/security/base/lsa/idl",
		XP / "ds/security/inc",
		XP / "ds/inc",
		XP / "ds/netapi/inc",
		XP / "com/inc",
		GEN / "inc",
		SRC / "base/ntos/inc",
		SRC / "public/internal/base/inc",
		XP / "public/internal/ds/inc",
		XP / "public/internal/ds/inc/crypto",
		XP / "public/internal/drivers/inc",
		XP / "public/internal/com/inc",
		XP / "public/internal/net/inc",
		OUT / "components/win32-headers/@prepared/public/sdk/inc",
		SRC / "public/sdk/inc",
		SRC / "public/sdk/inc/crt",
		SRC / "public/oak/inc",
		XP / "public/sdk/inc",
		XP / "public/sdk/inc/crt",
	]

	flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603",
		"-mhard-float",
		"-std=gnu89",
		"-fcommon",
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
		"-DLANGUAGE_C",
		"-DUNICODE",
		"-D_UNICODE",
		"-DRPC_NO_WINDOWS_H",
		"-D_ADVAPI32_",
		"-D__stdcall=",
		"-D__cdecl=",
		"-D__fastcall=",
		"-Werror=jump-seh-finally",
		"-Wno-pragma-pack",
		"-Wno-nonportable-include-path",
		"-Wno-microsoft-anon-tag",
		"-Wno-ignored-attributes",
		"-Wno-unknown-pragmas",
		"-Wno-visibility",
		"-Wno-comment",
		"-Wno-macro-redefined",
		"-Wno-writable-strings",
		"-Wno-ignored-pragma-intrinsic",
		"-Wno-incompatible-pointer-types",
		"-Wno-incompatible-function-pointer-types",
		"-Wno-int-conversion",
		"-Wno-implicit-function-declaration",
		"-Wno-implicit-int",
		"-Wno-return-type",
		"-Wno-extra-tokens",
		*[f"-I{d}" for d in includes],
	]

	sources = [
		resolve("ds/security/base/lsa/uclient/crclient.c"),
		resolve("ds/security/base/lsa/uclient/rpcapi.c"),
		resolve("ds/security/base/lsa/uclient/rpcapi2.c"),
		resolve("ds/security/base/lsa/uclient/rpcbind.c"),
		resolve("ds/security/base/lsa/uclient/rpcclimm.c"),
		resolve("ds/security/base/lsa/common/cr.c"),
		resolve("ds/security/base/lsa/common/lsaprtl.c"),
		resolve("com/rpcutil/client.c"),
		# XP's account lookup wrappers call the LSA client directly. Keep
		# them here to avoid importing RPCRT4 in early Advapi32 clients.
		resolve("mergedcomponents/advapi32/security.c"),
		idl_gen / "lsarpc_c.c",
		HERE / "lsaclient_stubs.c",
		ROOT / "ksecdd/rsa32k.c",
	]

	exports = forwarded_exports()
	export_flags = " ".join(f"/export:{name}" for name in exports)

	lines = [
		"ninja_required_version = 1.5",
		f"cflags = {qflags(flags)}",
		"rule cc",
		f"  command = {LLVM}/clang $cflags $extra -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule link",
		f"  command = {LLVM}/lld-link /machine:ppc /nodefaultlib /dll /noentry /noimplib /opt:ref /errorlimit:0 "
		f"/subsystem:windows,5.01 /version:5.01 /base:0x75C00000 /dynamicbase:no /nxcompat:no /tsaware:no "
		f"/merge:.reldata=.rdata {export_flags} /out:$out $in",
		"  description = LINK $out",
	]

	dep_str = " | " + " ".join(esc(d) for d in layer_deps)
	objs: list[Path] = []
	for src in sources:
		obj = OBJ / f"{src.stem}.obj"
		lines.append(f"build {esc(obj)}: cc {esc(src)}{dep_str}")
		if src.name == "security.c":
			lines.append("  extra = -Wno-pointer-sign")
		objs.append(obj)

	out_dll = OUT / "lsaclient.dll"
	libs = [LIB / n for n in ("rpcrt4.lib", "advapi32.lib", "kernel32.lib", "msvcrt.lib", "ntdll.lib")]
	lines.append(f"build {esc(out_dll)}: link {' '.join(esc(p) for p in [*objs, *libs])}")
	lines.append(f"default {esc(out_dll)}")

	(HERE / "build_lsaclient.ninja").write_text("\n".join(lines) + "\n")
	rc = subprocess.run(["ninja", "-f", "build_lsaclient.ninja", "-k", "0", "-j", str(jobs)], cwd=HERE).returncode
	if rc != 0:
		return rc
	verify_dll(out_dll, set(exports))
	return 0


if __name__ == "__main__":
	parser = argparse.ArgumentParser(description="Build XP lsaclient.dll")
	parser.add_argument("-j", "--jobs", type=int, default=8)
	parser.add_argument("--clean", action="store_true")
	args = parser.parse_args()
	sys.exit(build(args.jobs, args.clean))
