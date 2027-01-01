#!/usr/bin/env python3
"""Build XP's shared service host and optionally its test services for PowerPC."""
import argparse
from pathlib import Path
import shlex
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "services"))
from idl import SC, XP

OUT = ROOT / "out"
SRC = OUT / "src"
HOST = SC / "svchost"
LLVM = Path("/opt/llvm-ppc-nt/bin")


def esc(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def build(args: argparse.Namespace) -> int:
	obj = HERE / "obj"
	if args.clean and obj.exists():
		shutil.rmtree(obj)
	obj.mkdir(exist_ok=True)
	includes = [
		HOST, SC / "inc", ROOT / "msvcrt/gen/inc", ROOT / "crt/inc", OUT / "gen/inc",
		SRC / "public/internal/base/inc", SRC / "base/inc", XP / "public/internal/com/inc",
		XP / "public/internal/net/inc", XP / "public/internal/ds/inc", XP / "public/internal/windows/inc",
		SRC / "public/sdk/inc", SRC / "public/sdk/inc/crt", XP / "public/sdk/inc", XP / "public/sdk/inc/crt",
	]
	flags = [
		"--target=powerpcle-pc-windows-msvc", "-mcpu=603", "-O2", "-fms-extensions", "-fms-compatibility",
		"-fms-compatibility-version=13.00", "-fasync-exceptions", "-fno-builtin", "-ffunction-sections", "-fdata-sections",
		"-D_M_PPC", "-D_PPC_=1", "-DWIN32=100", "-DWINNT=1", "-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501",
		"-DNT", "-DNTENV", "-DUNICODE", "-D_UNICODE", "-DRPC_NO_WINDOWS_H", "-D__RPC_WIN32__",
		"-Wno-macro-redefined", "-Wno-pragma-pack", "-Wno-ignored-attributes", "-Wno-unknown-pragmas",
		"-Wno-microsoft-anon-tag", "-Wno-ignored-pragma-intrinsic", "-Werror=implicit-function-declaration",
		"-Wno-nonportable-include-path", "-Wno-comment",
		*[f"-I{directory}" for directory in includes],
	]
	ninja = [
		f"flags = {shlex.join(flags).replace('$', '$$')}",
		"rule compile",
		f"  command = {LLVM}/clang $flags $extra -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule rc",
		f"  command = {LLVM}/llvm-rc /c 1252 /I{esc(HOST)} /I{esc(XP / 'public/sdk/inc')} /fo $out $in",
		"  description = RC $out",
		"rule link",
		f"  command = {LLVM}/lld-link /machine:ppc /subsystem:windows,5.01 /version:5.01 /nodefaultlib "
		"/opt:ref /merge:.reldata=.rdata $linkflags /out:$out $in",
		"  description = LINK $out",
	]
	units = [
		*sorted(HOST.glob("*.c")), XP / "com/rpcutil/server.c", SC / "lib/scseclib.cxx", HERE / "delay.c",
	]
	objects = []
	for src in units:
		target = f"obj/{src.stem}.obj"
		ninja.append(f"build {target}: compile {esc(src)}")
		if src.suffix == ".cxx":
			ninja.append("  extra = -std=c++98 -fno-exceptions -fno-rtti -Xclang -fno-wchar -Wno-writable-strings")
		else:
			extra = "-Wno-incompatible-pointer-types" if src.name == "server.c" else "-D_OLE32_"
			ninja.append("  extra = -std=gnu89 -DLANGUAGE_C " + extra)
		objects.append(target)
	rc_inputs = [HOST / "version.h", XP / "public/sdk/inc/common.ver", XP / "public/sdk/inc/ntverp.h"]
	libs = " ".join(esc(OUT / f"lib/{name}.lib") for name in ("kernl32p", "advapi32", "ntdll", "rpcrt4"))
	ninja += [
		f"build obj/svchost.res: rc {esc(HOST / 'svchost.rc')} | {' '.join(map(esc, rc_inputs))}",
		f"build {esc(OUT / 'svchost.exe')}: link {' '.join(objects)} obj/svchost.res {libs}",
		f"  linkflags = /entry:wmainCRTStartup /stack:1048576,16384 /map:{esc(OUT / 'svchost.map')}",
	]
	if args.test:
		ninja += [
			"build obj/test_dll.obj: compile test_dll.c",
			"  extra = -std=gnu89",
			f"build {esc(OUT / 'svctest.dll')}: link obj/test_dll.obj {libs}",
			"  linkflags = /dll /noentry /noimplib /base:0x67b00000",
		]
	(HERE / "build.ninja").write_text("\n".join(ninja) + "\n")
	return subprocess.run(["ninja", "-k", "0", "-j", str(args.jobs)], cwd=HERE).returncode


if __name__ == "__main__":
	parser = argparse.ArgumentParser()
	parser.add_argument("-j", "--jobs", type=int, default=8)
	parser.add_argument("--clean", action="store_true", help="Recompile all host objects")
	parser.add_argument("--test", action="store_true", help="Also build svctest.dll for the shared service tests")
	sys.exit(build(parser.parse_args()))
