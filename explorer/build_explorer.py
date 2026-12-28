#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC explorer.exe."""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "shell32"))
from shell_inputs import stage_shell_inputs

MOD_DIR = Path(__file__).resolve().parent
BUILD_ROOT = MOD_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

SH32_DIR = BUILD_ROOT / "shell32"
BUI_DIR = BUILD_ROOT / "browseui"
CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"

OBJ_DIR = MOD_DIR / "obj"
GEN_LOCAL_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"
STUBS_DIR = MOD_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
SHELL_ROOT = XP_ROOT / "shell"
EXP_SRC = SHELL_ROOT / "explorer"
DV2_SRC = EXP_SRC / "desktop2"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"

OUT_EXE = OUT_DIR / "explorer.exe"

EXP_SOURCES = [
	"bandsite.cpp",
	"classfac.cpp",
	"debug.cpp",
	"dllload.c",
	"initcab.cpp",
	"libx.cpp",
	"mixer.cpp",
	"muext.c",
	"ssomgr.cpp",
	"startmnu.cpp",
	"taskband.cpp",
	"taskbar.cpp",
	"tray.cpp",
	"trayclok.cpp",
	"traycmn.cpp",
	"trayitem.cpp",
	"trayreg.cpp",
	"traynot.cpp",
	"trayprop.cpp",
	"util.cpp",
]

# Real XP 2-column Start Menu host (excluding DirectUI-only pidlbutton.cpp & startpage.cpp)
DV2_SOURCES = [
	"deskhost.cpp",
	"hostutil.cpp",
	"logoff.cpp",
	"moreprog.cpp",
	"proglist.cpp",
	"sfthost.cpp",
	"specfldr.cpp",
	"userpane.cpp",
	"wrapctl.cpp",
]

COMMON_DEFINES = [
	"-D_M_PPC", "-D_PPC_=1", "-DPPC=1",
	"-DWIN32=100", "-D_WIN32=1", "-DWINNT=1", "-DNT",
	"-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501", "-D_WIN32_IE=0x0600",
	"-DUNICODE", "-D_UNICODE",
	"-DUXCTRL_VERSION=0x0100", "-DUSE_MIRRORING",
	"-DPOSTSPLIT", "-DNASHVILLE", "-DFEATURE_IE40", "-DNASH",
	"-D_USRDLL", "-D_MT", "-D_DLL", "-D_NTSDK",
	"-DSTD_CALL", "-DCONDITION_HANDLING=1", "-DNT_INST=0",
	"-DDEVL=1", "-DNDEBUG=1", "-D__RPC_WIN32__",
	"-D_ATL_STATIC_REGISTRY", "-D_ATL_MIN_CRT", "-D_ATL_NO_EXCEPTIONS",
	"-D__stdcall=", "-D__cdecl=", "-D__fastcall=",
]

COMMON_WARNINGS = [
	"-Wno-pragma-pack", "-Wno-ignored-attributes", "-Wno-ignored-pragma-intrinsic",
	"-Wno-unknown-pragmas", "-Wno-microsoft-include", "-Wno-microsoft-anon-tag",
	"-Wno-microsoft-enum-value", "-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-template", "-Wno-microsoft-cast",
	"-Wno-microsoft-explicit-constructor-call", "-Wno-nonportable-include-path",
	"-Wno-macro-redefined", "-Wno-parentheses", "-Wno-unused-value",
	"-Wno-unused-variable", "-Wno-unused-function", "-Wno-pointer-sign",
	"-Wno-int-conversion", "-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types", "-Wno-implicit-function-declaration",
	"-Wno-implicit-int", "-Wno-return-type", "-Wno-comment",
	"-Wno-uninitialized", "-Wno-sometimes-uninitialized", "-Wno-enum-conversion",
	"-Wno-writable-strings", "-Wno-c++11-narrowing", "-Wno-delete-incomplete",
	"-Wno-invalid-offsetof", "-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations", "-Wno-switch", "-Wno-register",
	"-Wno-microsoft-goto", "-Wno-format-security", "-Wno-extra-tokens",
	"-Wno-invalid-source-encoding", "-Wno-tautological-compare",
	"-Wno-logical-op-parentheses", "-Wno-bitwise-op-parentheses",
	"-Wno-invalid-token-paste", "-Wno-duplicate-decl-specifier",
	"-Wno-nontrivial-memcall", "-Wno-microsoft-enum-forward-reference",
	"-Wno-missing-declarations", "-Wno-undefined-bool-conversion",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C", "-fasync-exceptions"]
CXX_ONLY_FLAGS = [
	"-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation",
	"-fno-assume-sane-operator-new", "-fcheck-new",
	"-fno-threadsafe-statics", "-Xclang", "-fno-wchar", "-fno-operator-names",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.is_symlink():
		path.unlink()
	if path.exists() and path.read_text(errors="replace") == text:
		return
	path.write_text(text)


def win_path(p: Path) -> str:
	return "Z:" + str(p.resolve()).replace("/", "\\")


def resolve_ci(directory: Path, name: str) -> Path:
	p = directory / name
	if p.exists():
		return p
	nl = name.lower()
	for c in directory.iterdir():
		if c.name.lower() == nl:
			return c
	raise FileNotFoundError(f"{name} not found in {directory}")


def stage_headers() -> dict[Path, Path]:
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	STUBS_DIR.mkdir(parents=True, exist_ok=True)

	header_index: dict[str, Path] = {}
	for d in (
		EXP_SRC, DV2_SRC, SHELL_ROOT / "inc", SHELL_ROOT / "lib",
		XP_ROOT / "public/sdk/inc", XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc", XP_ROOT / "public/internal/ds/inc",
		XP_ROOT / "public/internal/inetcore/inc", XP_ROOT / "public/internal/multimedia/inc",
		XP_ROOT / "public/internal/termsrv/inc", XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "public/sdk/inc/wtl10",
	):
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in (".h", ".hxx", ".hpp", ".inl"):
				header_index.setdefault(f.name.lower(), f.resolve())

	inc_re = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.MULTILINE)
	for d in (EXP_SRC, DV2_SRC):
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in (".h", ".hxx", ".c", ".cpp"):
				txt = f.read_text(errors="replace")
				for m in inc_re.finditer(txt):
					ref = m.group(1).replace("\\", "/")
					if "/" in ref:
						continue
					target = header_index.get(ref.lower())
					if target and target.name != ref and ref != "AtlMisc.h":
						write_if_changed(INC_DIR / ref, f'#include "{target}"\n')

	return stage_shell_inputs(BUILD_ROOT, XP_ROOT, MOD_DIR.name, INC_DIR, PATCHED_DIR, GEN_LOCAL_DIR)


def build(clean: bool = False, jobs: int = 8) -> None:
	if clean:
		for d in (OBJ_DIR, GEN_LOCAL_DIR, INC_DIR, PATCHED_DIR):
			if d.exists():
				shutil.rmtree(d)

	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	patched = stage_headers()

	base_inc = [
		f"-I{INC_DIR}",
		f"-I{GEN_LOCAL_DIR}",
		f"-I{BUI_DIR / 'gen'}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		f"-I{SH32_DIR / 'gen'}",
		f"-I{SHELL_ROOT / 'inc'}",
		f"-I{SHELL_ROOT / 'inc/win95'}",
		f"-I{SHELL_ROOT / 'inc/stubs'}",
		f"-I{SHELL_ROOT / 'lib'}",
		f"-I{SH32_DIR / 'patched/atl30'}",
		f"-I{XP_ROOT / 'public/sdk/inc/atl30'}",
		f"-I{XP_ROOT / 'public/sdk/inc/wtl10'}",
		f"-I{MSVCRT_GEN_INC}",
		f"-I{CRT_INC_DIR}",
		f"-I{GEN_DIR / 'inc'}",
		f"-I{XP_ROOT / 'public/internal/shell/inc'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc'}",
		f"-I{SH32_DIR / 'patched/duser'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc/duser'}",
		f"-I{XP_ROOT / 'public/internal/base/inc'}",
		f"-I{XP_ROOT / 'public/internal/com/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc'}",
		f"-I{XP_ROOT / 'public/internal/net/inc'}",
		f"-I{XP_ROOT / 'public/internal/termsrv/inc'}",
		f"-I{XP_ROOT / 'public/internal/inetcore/inc'}",
		f"-I{XP_ROOT / 'public/internal/multimedia/inc'}",
		f"-I{XP_ROOT / 'public/internal/qfe/inc'}",
		f"-I{SRC_DIR / 'public/internal/windows/inc'}",
		f"-I{SRC_DIR / 'public/internal/base/inc'}",
		f"-I{SRC_DIR / 'base/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'public/ddk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'base/ntos/inc'}",
	]

	base_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*COMMON_DEFINES,
		*COMMON_WARNINGS,
		*base_inc,
	]
	c_flags = base_flags + C_ONLY_FLAGS
	cxx_flags = base_flags + CXX_ONLY_FLAGS

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"cflags = {qflags(c_flags)}",
		f"cxxflags = {qflags(cxx_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		"  command = $cxx $cxxflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule asm",
		"  command = $cc --target=powerpcle-pc-windows-msvc -c $in -o $out",
		"  description = ASM $out",
		"",
	]

	# A changed header set can expose older files on the XP include path.
	layout = esc(str(GEN_LOCAL_DIR / "shell-inputs.list"))
	shell_layout = OUT_DIR / "components/shell32.layers"
	if shell_layout.is_file():
		layout += " " + esc(str(shell_layout))
	direct_objs: list[Path] = []
	dv2_objs: list[Path] = []

	for name in EXP_SOURCES:
		src = patched.get(Path(name)) or resolve_ci(EXP_SRC, name)
		rule = "cc" if src.suffix.lower() == ".c" else "cxx"
		obj = OBJ_DIR / f"exp_{Path(name).stem.lower()}.obj"
		direct_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))} | {layout}")
		ninja.append(f"  extra = -I{EXP_SRC}")

	for name in DV2_SOURCES:
		src = patched.get(Path("desktop2") / name) or resolve_ci(DV2_SRC, name)
		obj = OBJ_DIR / f"dv2_{Path(name).stem.lower()}.obj"
		dv2_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))} | {layout}")
		ninja.append(f"  extra = -I{DV2_SRC} -I{EXP_SRC}")

	atl_obj = OBJ_DIR / "stub_atl_ppc.obj"
	direct_objs.append(atl_obj)
	ninja.append(f"build {esc(str(atl_obj))}: asm {esc(str(SH32_DIR / 'stubs/atl_ppc.s'))}")

	new_arr_obj = OBJ_DIR / "stub_new_array.obj"
	direct_objs.append(new_arr_obj)
	ninja.append(f"build {esc(str(new_arr_obj))}: cxx {esc(str(SH32_DIR / 'stubs/new_array.cpp'))} | {layout}")
	ninja.append("  extra = ")

	delay_obj = OBJ_DIR / "stub_delay.obj"
	direct_objs.append(delay_obj)
	ninja.append(f"build {esc(str(delay_obj))}: cc {esc(str(STUBS_DIR / 'explorer_delay_stubs.c'))} | {layout}")
	ninja.append("  extra = ")

	# Compile explorer.rc via XP rc.exe (including WinSxS manifest IDs 1 and 123)
	exp_manifest = GEN_LOCAL_DIR / "explorer.manifest"
	res_exp = OBJ_DIR / "explorer.res"
	rc_wrap = GEN_LOCAL_DIR / "explorer_wrap.rc"
	if not res_exp.exists() or any(p.stat().st_mtime_ns > res_exp.stat().st_mtime_ns for p in (rc_wrap, exp_manifest)):
		env = os.environ.copy()
		env["DISPLAY"] = ""
		env["WINEDEBUG"] = "-all"
		env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
		rc_cmd = [
			"wine", str(XP_ROOT / "tools/x86/rc.exe"), "/r",
			"/dWINNT=1", "/d_M_PPC", "/d_PPC_=1", "/dWIN32=100", "/dUNICODE", "/d_UNICODE",
			"/d_WIN32_WINNT=0x0501", "/dWINVER=0x0501", "/d_WIN32_IE=0x0600",
			"/dUXCTRL_VERSION=0x0100", "/dUSE_MIRRORING",
			"/i", win_path(GEN_LOCAL_DIR),
			"/i", win_path(EXP_SRC),
			"/i", win_path(DV2_SRC),
			"/i", win_path(XP_ROOT / "public/sdk/inc/wtl10"),
			"/i", win_path(XP_ROOT / "public/sdk/inc/atl30"),
			"/i", win_path(SRC_DIR / "public/sdk/inc"),
			"/i", win_path(SRC_DIR / "public/internal/base/inc"),
			"/i", win_path(SRC_DIR / "public/internal/windows/inc"),
			"/i", win_path(SHELL_ROOT / "inc"),
			"/i", win_path(XP_ROOT / "public/internal/shell/inc"),
			"/i", win_path(XP_ROOT / "public/internal/windows/inc"),
			"/i", win_path(XP_ROOT / "public/internal/base/inc"),
			"/i", win_path(XP_ROOT / "public/internal/ds/inc"),
			"/i", win_path(XP_ROOT / "public/internal/inetcore/inc"),
			"/i", win_path(XP_ROOT / "public/internal/termsrv/inc"),
			"/i", win_path(XP_ROOT / "public/sdk/inc"),
			"/i", win_path(XP_ROOT / "public/sdk/inc/crt"),
			"/fo", win_path(res_exp),
			win_path(rc_wrap),
		]
		print("[rc] explorer.rc -> explorer.res")
		r_rc = subprocess.run(rc_cmd, cwd=EXP_SRC, env=env, capture_output=True, text=True)
		if r_rc.returncode != 0:
			sys.stderr.write(r_rc.stdout + "\n" + r_rc.stderr + "\n")
			raise SystemExit("rc.exe failed for explorer.rc")
		raw = res_exp.read_bytes()
		if len(raw) % 4 != 0:
			res_exp.write_bytes(raw + b"\x00" * (4 - (len(raw) % 4)))

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	print(f"[gen] {len(direct_objs) + len(dv2_objs)} object targets")

	r = subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)])
	if r.returncode != 0:
		raise SystemExit(r.returncode)

	dv2_lib = OBJ_DIR / "dv2host.lib"
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/out:{dv2_lib}", *[str(o) for o in dv2_objs]], check=True)

	link_cmd = [
		str(LLD_LINK), "/nologo", "/machine:powerpc",
		"/subsystem:windows,5.01", "/osversion:5.01",
		"/nodefaultlib", "/opt:ref", "/errorlimit:0",
		"/fixed:no", "/stack:0x100000,0xE000",
		"/base:0x01000000",
		"/entry:ModuleEntry",
		f"/out:{OUT_EXE}",
		*[str(o) for o in direct_objs],
		str(res_exp),
		str(dv2_lib),
		str(SH32_DIR / "obj/lib_stock.lib"),
		# Resolve common controls before shfusion pulls in delaycc.obj.
		# Explorer already defines DelayLoadCC in its delay-load stubs.
		str(LIB_DIR / "comctlp.lib"),
		str(SH32_DIR / "obj/lib_shfusion.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "shell32p.lib"),
		str(LIB_DIR / "shdocvwp.lib"),
		str(LIB_DIR / "browseuip.lib"),
		str(LIB_DIR / "comdlg32.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "uxthemep.lib"),
		str(LIB_DIR / "msimg32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32p.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernl32p.lib"),
		str(LIB_DIR / "ntdll.lib"),
		str(LIB_DIR / "msvcrt.lib"),
	]
	print("[link] explorer.exe")
	subprocess.run(link_cmd, check=True)
	print(f"[ok] {OUT_EXE} ({OUT_EXE.stat().st_size:,} bytes)")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("--clean", action="store_true")
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.clean, args.j)


if __name__ == "__main__":
	main()
