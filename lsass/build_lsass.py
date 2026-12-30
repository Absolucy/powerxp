#!/usr/bin/env python3
"""Build the XP LSASS host, SamSs service dispatcher and local policy server."""

import shlex
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = ROOT / "out"
SDK = OUT / "src"
XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM = Path("/opt/llvm-ppc-nt/bin")

sys.path.insert(0, str(ROOT / "tools"))
from sources import stage_component


def ninja_path(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def main() -> int:
	layer = stage_component(ROOT, XP, "lsass")
	server = Path("ds/security/base/lsa/server")
	includes = [
		HERE, OUT / "gen/inc", SDK / "base/ntos/inc",
		SDK / "public/internal/base/inc", SDK / "public/sdk/inc",
		SDK / "public/sdk/inc/crt", SDK / "public/oak/inc",
		SDK / "public/internal/ds/inc", XP / server,
	]
	inputs = [
		XP / server / "dsexe/main.c", layer / server / "dsexe/lsass.c",
		layer / server / "cfiles/safemode.c", layer / server / "cfiles/services.c",
		layer / server / "cfiles/lsarm.c", HERE / "policy.c",
	]
	libs = [OUT / "lib" / (name + ".lib") for name in ("advapi32", "kernel32", "ntdll", "libcntpr")]
	flags = [
		"--target=powerpcle-pc-windows-msvc", "-mcpu=603", "-mhard-float", "-std=gnu89",
		"-fcommon", "-fno-builtin", "-fno-strict-aliasing", "-ffunction-sections", "-O2",
		"-ftrivial-auto-var-init=zero", "-fasync-exceptions", "-D_WIN32_WINNT=0x0501",
		"-DWINVER=0x0501", "-DNTDDI_VERSION=0x05010100", "-DWINNT=1", "-DPPC=1",
		"-D_PPC_=1", "-D_NTSDK", "-DDEVL=1", "-DFPO=1", "-DLANGUAGE_C",
		"-DPOWERXP_LOCAL_LSA", "-DUNICODE", "-D_UNICODE", "-D__stdcall=", "-D__cdecl=", "-D__fastcall=",
		"-Wno-pragma-pack", "-Wno-nonportable-include-path", "-Wno-microsoft-anon-tag",
		"-Wno-ignored-attributes", "-Wno-unknown-pragmas", "-Wno-visibility", "-Wno-comment",
		"-Werror=implicit-function-declaration", *[f"-I{path}" for path in includes],
	]
	link = [
		"/machine:ppc", "/nodefaultlib", "/subsystem:windows,5.01", "/version:5.01",
		"/entry:mainNoCRTStartup", "/stack:1048576,24576", "/largeaddressaware",
		"/dynamicbase:no", "/nxcompat:no", "/tsaware:no", "/merge:.reldata=.rdata",
		"/opt:ref", "/base:0x01000000", "/map:obj/lsass.map",
	]
	lines = [
		"ninja_required_version = 1.5",
		"rule cc",
		f"  command = {LLVM}/clang {shlex.join(flags).replace('$', '$$')} -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule link",
		f"  command = {LLVM}/lld-link {shlex.join(link)} /out:$out $in",
		"  description = LINK $out",
	]
	objects = [f"obj/{source.stem}.obj" for source in inputs]
	for obj, source in zip(objects, inputs, strict=True):
		lines.append(f"build {obj}: cc {ninja_path(source)}")
	link_inputs = [*objects, *map(ninja_path, libs)]
	lines.append(f"build {ninja_path(OUT)}/lsass.exe: link {' '.join(link_inputs)}")
	(HERE / "build.ninja").write_text("\n".join(lines) + "\n")
	return subprocess.run(["ninja", "-C", HERE], check=False).returncode


if __name__ == "__main__":
	sys.exit(main())
