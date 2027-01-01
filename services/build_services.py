#!/usr/bin/env python3
"""Build the XP SP1 service controller for PowerPC."""
import argparse
from pathlib import Path
import shlex
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "tools"))
from idl import XP, generate
from events import event_formats
from sources import stage_component

OUT = ROOT / "out"
SRC = OUT / "src"
LIB = OUT / "lib"
LLVM = Path("/opt/llvm-ppc-nt/bin")
OBJ = HERE / "obj"


def esc(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def build(jobs: int, clean: bool) -> int:
	# MIDL outputs are shared with scclient. Only remove private objects.
	if clean and OBJ.exists():
		shutil.rmtree(OBJ)
	gen = generate()
	OBJ.mkdir(exist_ok=True)
	sc = stage_component(ROOT, XP, "services", subtrees=["base/screg/sc"]) / "base/screg/sc"
	server = sc / "server"
	formats = event_formats(server)
	table = gen / "events.inc"
	if not table.exists() or table.read_text() != formats:
		table.write_text(formats)
	for name in ("ScLastGood.h", "ScpLastGood.h", "NCEvents.h"):
		alias = gen / name
		if not alias.is_symlink():
			alias.symlink_to(server / name.lower())
	includes = [
		gen, HERE, server, sc / "inc", XP / "base/pnp/inc", XP / "base/screg/inc",
		ROOT / "msvcrt/gen/inc", ROOT / "crt/inc", OUT / "gen/inc",
		*[XP / f"public/internal/{d}/inc" for d in ("base", "com", "net", "ds", "windows", "admin")],
		SRC / "public/internal/windows/inc", SRC / "public/internal/base/inc", SRC / "base/inc",
		SRC / "public/sdk/inc", SRC / "public/sdk/inc/crt", XP / "public/ddk/inc",
		XP / "public/sdk/inc", XP / "public/sdk/inc/crt", XP / "base/ntos/inc",
	]
	flags = [
		"--target=powerpcle-pc-windows-msvc", "-mcpu=603", "-O2", "-fms-extensions", "-fms-compatibility",
		"-fms-compatibility-version=13.00", "-fasync-exceptions", "-fno-builtin",
		"-ffunction-sections", "-fdata-sections",
		"-D_M_PPC", "-D_PPC_=1", "-DWIN32=100", "-D_WIN32=1", "-DWINNT=1",
		"-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501", "-DNT", "-DNTENV", "-DNDEBUG=1",
		"-DPOWERXP_LOCAL_SCM", "-DUNICODE", "-D_UNICODE", "-DRPC_NO_WINDOWS_H", "-D__RPC_WIN32__",
		"-Wno-nonportable-include-path", "-Wno-inline-new-delete", "-Wno-main",
		"-Wno-ignored-attributes", "-Wno-pragma-pack", "-Wno-microsoft-goto", "-Wno-microsoft-anon-tag",
		"-Wno-microsoft-include", "-Wno-writable-strings", "-Wno-macro-redefined",
		"-Wno-extra-tokens", "-Wno-comment", "-Wno-ignored-pragma-intrinsic",
		"-Wno-invalid-source-encoding", "-Wno-microsoft-extra-qualification",
		*[f"-I{d}" for d in includes],
	]
	cxx_flags = ["-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation", "-fno-threadsafe-statics",
	             "-Xclang", "-fno-wchar", "-std=c++98"]
	lines = [
		"flags = " + shlex.join(flags).replace("$", "$$"),
		"rule cxx", f"  command = {LLVM}/clang++ $flags {shlex.join(cxx_flags)} $extra -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d", "  deps = gcc", "  description = CXX $out",
		"rule cc", f"  command = {LLVM}/clang $flags $extra -std=gnu89 -DLANGUAGE_C -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d", "  deps = gcc", "  description = CC $out",
		"rule rc",
		f"  command = {LLVM}/llvm-rc /c 1252 /I{esc(server)} /I{XP}/public/sdk/inc /I{XP}/public/internal/base/inc /fo $out $in",
		"  description = RC $out",
		"rule link",
		f"  command = {LLVM}/lld-link /machine:ppc /subsystem:windows,5.01 /version:5.01 /entry:mainCRTStartup "
		f"/stack:1048576,8192 /nodefaultlib /opt:ref /map:{esc(OUT)}/services.map /out:$out $in",
		"  description = LINK $out",
	]
	objects = []
	units = [
		*sorted(server.glob("*.cxx")), *sorted((sc / "lib").glob("*.cxx")),
		*sorted((sc / "svcslib").glob("*.cxx")), gen / "svcctl_s.c",
		XP / "com/rpcutil/midluser.c", XP / "com/rpcutil/server.c", server / "services.rc", HERE / "local.cxx",
	]
	for src in units:
		if src.name in ("ncevents.cxx", "sccrypt.cxx"):
			continue
		obj = OBJ / (src.stem + (".res" if src.suffix == ".rc" else ".obj"))
		rule = {".cxx": "cxx", ".c": "cc", ".rc": "rc"}[src.suffix]
		deps = [OUT / "components/services.layers"]
		if rule == "rc":
			deps.extend([server / "resource.h", XP / "public/sdk/inc/common.ver", XP / "public/sdk/inc/ntverp.h"])
		lines.append(f"build {esc(obj)}: {rule} {esc(src)} | {' '.join(map(esc, deps))}")
		if src == XP / "com/rpcutil/server.c":
			lines.append("  extra = -Wno-incompatible-pointer-types")
		if src.parent == sc / "lib":
			lines.append("  extra = -D_ADVAPI32_")
		objects.append(esc(obj))
	libs = ["ntdll", "kernl32p", "advapi32", "rpcrt4", "user32p", "msvcrt"]
	inputs = " ".join(objects + [esc(LIB / (lib + ".lib")) for lib in libs])
	lines.append(f"build {esc(OUT)}/services.exe: link {inputs}")
	(HERE / "build.ninja").write_text("\n".join(lines) + "\n")
	return subprocess.run(["ninja", "-k", "0", "-j", str(jobs)], cwd=HERE).returncode


if __name__ == "__main__":
	parser = argparse.ArgumentParser()
	parser.add_argument("-j", "--jobs", type=int, default=8)
	parser.add_argument("--clean", action="store_true", help="Recompile all service controller objects")
	args = parser.parse_args()
	sys.exit(build(args.jobs, args.clean))
