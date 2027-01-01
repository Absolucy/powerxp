#!/usr/bin/env python3
"""Build XP's Event Log service DLL, local and remote RPC client and Win32 API."""
import argparse
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "lsass"))
from build_security_deps import parse_def_exports, verify_dll
from midl import generated_stub
from sources import publish, stage_component

XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
OUT = ROOT / "out"
SRC = OUT / "src"
ELF = OUT / "components/eventlog/base/eventlog"
SERVER = ELF / "server"
CLIENT = ELF / "elfclnt"
ADVAPI = XP / "mergedcomponents/advapi32"
LLVM = Path("/opt/llvm-ppc-nt/bin")
OBJ = HERE / "obj"
GEN = HERE / "gen"


def winpath(path: Path) -> str:
	return "Z:" + str(path).replace("/", "\\")


def esc(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def generate() -> None:
	raw = GEN / "midl"
	raw.mkdir(parents=True, exist_ok=True)
	sdk = XP / "public/sdk/inc"
	inputs = [ELF / name for name in ("elf.idl", "elf.acf", "event.h", "imports.idl", "imports.h")]
	stamp = max(p.stat().st_mtime_ns for p in inputs + [sdk / "nt.h", sdk / "windef.h", Path(__file__)])
	if not all(p.exists() and p.stat().st_mtime_ns >= stamp for p in
	           (raw / "elf.h", raw / "elf_s.c", raw / "elf_c.c")):
		# The stock nt.h imported by elf.idl has no PPC target. Generate
		# Win32 NDR32 with explicit /Os marshalling, then compile for PPC.
		env = dict(os.environ, DISPLAY="", WINEDEBUG="-all", WINEPATH=winpath(XP / "tools/x86"))
		subprocess.run([
			"wine", str(XP / "tools/x86/midl.exe"), "/env", "win32", "/Os", "/oldnames",
			"/ms_ext", "/c_ext", "/DNTENV", "/D_X86_=1", "/Di386=1", "/DWIN32", "/D_WIN32",
			"/I", winpath(sdk), "/I", winpath(sdk / "crt"), "/out", winpath(raw), "elf.idl",
		], cwd=ELF, env=env, check=True)
	publish(raw / "elf.h", GEN / "elf.h")
	for name in ("elf_s.c", "elf_c.c"):
		text = generated_stub(raw / name)
		# MIDL uses pointer typedefs in cast-lvalue initializers.
		text = re.sub(r"^(\s*)\( P\w+ +\)(\w+) = 0;", r"\1\2 = 0;", text, flags=re.MULTILINE)
		path = GEN / name
		if not path.exists() or path.read_text() != text:
			path.write_text(text)

	mc = SERVER / "elfmsg.mc"
	if not all(p.exists() and p.stat().st_mtime_ns >= mc.stat().st_mtime_ns for p in
	           (GEN / "elfmsg.h", GEN / "elfmsg.rc", GEN / "MSG00001.bin")):
		subprocess.run(["x86_64-w64-mingw32-windmc", "-a", "-U", "-h", str(GEN), "-r", str(GEN), str(mc)],
		               cwd=GEN, check=True)


def build(jobs: int, clean: bool) -> int:
	if clean:
		for directory in (OBJ, GEN):
			if directory.exists():
				shutil.rmtree(directory)
	stage_component(ROOT, XP, "eventlog", subtrees=["base/eventlog"])
	headers = stage_component(ROOT, XP, "win32-headers")
	generate()
	OBJ.mkdir(exist_ok=True)
	includes = [
		GEN, ELF, SERVER, CLIENT, ROOT / "msvcrt/gen/inc", ROOT / "crt/inc", OUT / "gen/inc",
		*[XP / f"public/internal/{d}/inc" for d in ("base", "com", "net", "ds", "windows", "admin")],
		SRC / "public/internal/windows/inc", SRC / "public/internal/base/inc", SRC / "base/inc",
		headers / "@prepared/public/sdk/inc",
		SRC / "public/sdk/inc", SRC / "public/sdk/inc/crt", XP / "public/ddk/inc",
		XP / "public/sdk/inc", XP / "public/sdk/inc/crt", XP / "base/ntos/inc",
	]
	flags = [
		"--target=powerpcle-pc-windows-msvc", "-mcpu=603", "-O2", "-fms-extensions", "-fms-compatibility",
		"-fms-compatibility-version=13.00", "-fasync-exceptions", "-fno-builtin", "-std=gnu89",
		"-ffunction-sections", "-fdata-sections", "-fno-strict-aliasing", "-DLANGUAGE_C", "-DINCL_32=",
		"-D_M_PPC", "-D_PPC_=1", "-DWIN32=100", "-D_WIN32=1", "-DWINNT=1",
		"-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501", "-DNT", "-DNTENV", "-DNDEBUG=1",
		"-DRPC_NO_WINDOWS_H", "-D__RPC_WIN32__",
		"-Werror=implicit-function-declaration", "-Werror=jump-seh-finally",
		"-Wno-nonportable-include-path", "-Wno-ignored-attributes", "-Wno-pragma-pack",
		"-Wno-microsoft-include", "-Wno-macro-redefined", "-Wno-extra-tokens", "-Wno-comment",
		"-Wno-microsoft-anon-tag", "-Wno-tautological-constant-out-of-range-compare",
		"-Wno-ignored-pragma-intrinsic", "-Wno-invalid-source-encoding",
		*[f"-I{d}" for d in includes],
	]
	lines = [
		"flags = " + shlex.join(flags).replace("$", "$$"),
		"rule cc", f"  command = {LLVM}/clang $flags $extra -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d", "  deps = gcc", "  description = CC $out",
		"rule rc",
		f"  command = {LLVM}/llvm-rc /c 1252 /I{esc(GEN)} /I{XP}/public/sdk/inc /I{XP}/public/internal/base/inc /fo $out $in",
		"  description = RC $out",
		"rule link",
		f"  command = {LLVM}/lld-link /machine:ppc /subsystem:windows,5.01 /version:5.01 /dll /noentry "
		f"/nodefaultlib /noimplib /opt:ref /merge:.reldata=.rdata /base:$base /map:{esc(OUT)}/$name.map /out:$out /def:$exports $in",
		"  description = LINK $out",
	]
	common_libs = ["ntdll", "kernl32p", "rpcrt4", "msvcrt"]
	server = [*sorted(SERVER.glob("*.c")), GEN / "elf_s.c", SERVER / "eventlog.rc",
	          XP / "sdktools/psapi/module.c", HERE / "alert_api.c"]
	client = [*sorted(CLIENT.glob("*.c")), GEN / "elf_c.c", ADVAPI / "eventapi.c", XP / "com/rpcutil/client.c",
	          XP / "com/rpcutil/midluser.c"]
	for src in server + client:
		obj = OBJ / (src.stem + (".res" if src.suffix == ".rc" else ".obj"))
		if src.suffix == ".rc":
			deps = [GEN / "elfmsg.rc", GEN / "MSG00001.bin", XP / "public/sdk/inc/common.ver", XP / "public/sdk/inc/ntverp.h"]
			lines.append(f"build {esc(obj)}: rc {esc(src)} | {' '.join(map(esc, deps))}")
		else:
			lines.append(f"build {esc(obj)}: cc {esc(src)} | {esc(OUT)}/components/eventlog.layers {esc(OUT)}/components/win32-headers.layers")
			if src in client:
				lines.append("  extra = -D_ADVAPI32_")
			elif src.parent == SERVER:
				lines.append("  extra = -DUNICODE -D_UNICODE -D_WINSOCKAPI_")
	for name, base, units, libs in [
		("eventlog", "0x67900000", server, ["advapi32", "user32p", "ws2_32"]),
		("elfclient", "0x67a00000", client, []),
	]:
		exports = HERE / (name + ".def")
		objects = [OBJ / (p.stem + (".res" if p.suffix == ".rc" else ".obj")) for p in units]
		objects += [OUT / "lib" / (lib + ".lib") for lib in libs + common_libs]
		lines += [f"build {esc(OUT)}/{name}.dll: link {' '.join(map(esc, objects))} | {esc(exports)}",
		          f"  name = {name}", f"  base = {base}", f"  exports = {esc(exports)}"]
	(HERE / "build.ninja").write_text("\n".join(lines) + "\n")
	rc = subprocess.run(["ninja", "-k", "0", "-j", str(jobs)], cwd=HERE).returncode
	if rc == 0:
		for name in ("eventlog", "elfclient"):
			verify_dll(OUT / f"{name}.dll", parse_def_exports(HERE / f"{name}.def"))
	return rc


if __name__ == "__main__":
	parser = argparse.ArgumentParser()
	parser.add_argument("-j", "--jobs", type=int, default=8)
	parser.add_argument("--clean", action="store_true", help="Regenerate and rebuild all Event Log objects")
	args = parser.parse_args()
	sys.exit(build(args.jobs, args.clean))
