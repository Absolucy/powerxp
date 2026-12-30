#!/usr/bin/env python3
"""Build the XP service API and dispatcher behind advapi32, plus the sc.exe client."""

from pathlib import Path
import shlex
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = ROOT / "out"
OBJ = HERE / "obj"
LLVM = Path("/opt/llvm-ppc-nt/bin")

sys.path.insert(0, str(ROOT / "services"))
sys.path.insert(0, str(ROOT / "tools"))
from idl import XP, generate
from sources import stage_component


def esc(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def service_exports() -> str:
	# Keep the forwarded names and the implementation in sync. scclient has
	# no other consumers and does not need a separate import library.
	exports = []
	for line in (ROOT / "advapi32/advapi32.def").read_text().splitlines():
		_, sep, name = line.partition("=scclient.")
		if sep:
			exports.append("/export:" + name.strip())
	if not exports:
		raise RuntimeError("Missing service API forwarders in advapi32.def")
	return " ".join(exports)


def main() -> int:
	gen = generate()
	stage = stage_component(ROOT, XP, "scclient", subtrees=["base/screg/sc"])
	sc = stage / "base/screg/sc"
	OBJ.mkdir(parents=True, exist_ok=True)
	include = [
		gen, sc / "inc", ROOT / "msvcrt/gen/inc", ROOT / "crt/inc",
		OUT / "gen/inc", OUT / "src/public/internal/base/inc", OUT / "src/base/inc",
		XP / "public/internal/com/inc", XP / "public/internal/net/inc",
		XP / "public/internal/ds/inc", XP / "public/internal/windows/inc",
		OUT / "src/public/sdk/inc", OUT / "src/public/sdk/inc/crt",
		XP / "public/sdk/inc", XP / "public/sdk/inc/crt",
	]
	flags = [
		"--target=powerpcle-pc-windows-msvc", "-mcpu=603", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fasync-exceptions", "-fno-builtin", "-ffunction-sections", "-fdata-sections",
		"-D_PPC_=1", "-DWIN32=100", "-DWINNT=1", "-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501",
		"-DNT", "-DNTENV", "-DDEVL=1",
		"-Wno-macro-redefined", "-Wno-writable-strings", "-Wno-pragma-pack", "-Wno-ignored-attributes",
		"-Wno-unknown-pragmas", "-Wno-microsoft-anon-tag",
		"-Wno-ignored-pragma-intrinsic", "-Werror=implicit-function-declaration",
		"-Wno-nonportable-include-path", "-Wno-comment",
		*[f"-I{d}" for d in include],
	]
	ninja = [
		f"clang = {LLVM / 'clang'}",
		f"lld = {LLVM / 'lld-link'}",
		f"flags = {shlex.join(flags).replace('$', '$$')}",
		"rule compile",
		"  command = $clang $flags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule rc",
		f"  command = {LLVM / 'llvm-rc'} /c 1252 /D_M_PPC /D_PPC_=1 /DWIN32 /I{esc(OUT / 'src/public/sdk/inc')} /fo $out $in",
		"  description = RC $out",
		"rule link",
		"  command = $lld /machine:ppc /nodefaultlib /opt:ref /version:5.01 /dynamicbase:no /nxcompat:no "
		"/merge:.reldata=.rdata $linkflags /out:$out $in",
		"  description = LINK $out",
	]
	inputs = [
		sc / "client/scapi.cxx", sc / "client/scwrap.cxx", sc / "client/scbind.cxx",
		sc / "lib/convert.cxx", sc / "lib/scseclib.cxx", sc / "lib/strarray.cxx",
		gen / "svcctl_c.c", XP / "com/rpcutil/midluser.c", HERE / "local.c",
	]
	objects = []
	for src in inputs:
		obj = esc(OBJ / (src.stem + ".obj"))
		objects.append(obj)
		ninja.append(f"build {obj}: compile {esc(src)} | {esc(stage.with_suffix('.layers'))}")
		ninja.append("  extra = -D_ADVAPI32_ -DRPC_NO_WINDOWS_H " + ("-std=gnu89" if src.suffix == ".c" else
			"-std=c++98 -fno-exceptions -fno-rtti -Xclang -fno-wchar"))
	libs = " ".join(esc(OUT / "lib" / (name + ".lib")) for name in ("kernel32", "advapi32", "ntdll"))
	ninja += [
		f"build {esc(OUT / 'scclient.dll')}: link {' '.join(objects)} {libs} {esc(OUT / 'lib/rpcrt4.lib')}",
		f"  linkflags = /dll /noentry /noimplib /base:0x75b00000 /subsystem:windows,5.01 {service_exports()}",
		f"build obj/sc.res: rc {esc(sc / 'sc/sc.rc')}",
		f"build obj/sc.obj: compile {esc(sc / 'sc/sc.c')} | {esc(stage.with_suffix('.layers'))}",
		"  extra = -std=gnu89 -DUNICODE -D_UNICODE -DPOWERXP_NO_SDDL "
		"-Wno-unused-value -Wno-incompatible-pointer-types-discards-qualifiers",
		"build obj/sc_start.obj: compile sc_start.c",
		"  extra = -std=gnu89 -DUNICODE -D_UNICODE",
		f"build {esc(OUT / 'sc.exe')}: link obj/sc.obj obj/sc_start.obj obj/sc.res {libs} {esc(OUT / 'lib/msvcrt.lib')}",
		"  linkflags = /entry:wmainCRTStartup /subsystem:console,5.01",
	]
	(HERE / "build.ninja").write_text("\n".join(ninja) + "\n")
	return subprocess.run(["ninja", "-k", "0"], cwd=HERE).returncode


if __name__ == "__main__":
	sys.exit(main())
