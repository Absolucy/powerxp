#!/usr/bin/env python3
"""Shared build helpers for Windows XP SP1 PowerPC Internet Explorer components."""

from __future__ import annotations

import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

IE_DIR = Path(__file__).resolve().parent
BUILD_ROOT = IE_DIR.parent
sys.path.insert(0, str(BUILD_ROOT / "tools"))
from sources import publish, stage_component

OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

SH32_DIR = BUILD_ROOT / "shell32"
CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"
WINDMC = "x86_64-w64-mingw32-windmc"

BASE_DEFINES = [
	"-D_M_PPC", "-D_PPC_=1", "-DPPC=1",
	"-DWIN32=100", "-D_WIN32=1", "-DWINNT=1", "-DNT",
	"-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501", "-D_WIN32_IE=0x0600",
	"-D_MT", "-D_DLL", "-D_NTSDK", "-D_WINNT",
	"-DSTD_CALL", "-DCONDITION_HANDLING=1", "-DNT_INST=0",
	"-DDEVL=1", "-DNDEBUG=1", "-D__RPC_WIN32__",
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
	"-Wno-dangling-else", "-Wno-multichar", "-Wno-unsequenced",
	"-Wno-visibility", "-Wno-gnu-folding-constant",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C", "-fasync-exceptions"]
CXX_ONLY_FLAGS = [
	"-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation",
	"-fno-assume-sane-operator-new", "-fcheck-new",
	"-fno-threadsafe-statics", "-Xclang", "-fno-wchar", "-fno-operator-names",
]


def stage_support(name: str, gen: Path) -> Path:
	"""Stage a component and colocate its support files with generated headers and resources."""
	sources = stage_component(BUILD_ROOT, XP_ROOT, name)
	support = sources / "support"
	for src in support.rglob("*"):
		if src.is_file():
			publish(src, gen / src.relative_to(support))
	return sources


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.exists() and path.read_text(errors="replace") == text:
		return
	path.write_text(text)


def win_path(p: Path) -> str:
	return "Z:" + str(p.resolve()).replace("/", "\\")


def resolve_ci(directory: Path, name: str) -> Path | None:
	p = directory / name
	if p.exists():
		return p
	if not directory.exists():
		return None
	nl = name.lower()
	for c in directory.iterdir():
		if c.name.lower() == nl:
			return c
	return None


def pad_res_4byte(res_path: Path) -> None:
	# lld-link rejects Wine rc.exe .res files whose trailing resource is not 4-byte aligned.
	data = res_path.read_bytes()
	rem = len(data) & 3
	if rem:
		res_path.write_bytes(data + b"\x00" * (4 - rem))


def compile_rc(
	rc_file: Path,
	res_out: Path,
	includes: list[Path],
	defines: list[str],
	cwd: Path | None = None,
) -> None:
	res_out.parent.mkdir(parents=True, exist_ok=True)
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	cmd = ["wine", str(XP_ROOT / "tools/x86/rc.exe"), "/r"]
	for d in defines:
		cmd.append(f"/d{d}")
	for inc in includes:
		cmd.extend(["/i", win_path(inc)])
	cmd.extend(["/fo", win_path(res_out), win_path(rc_file)])
	r = subprocess.run(cmd, cwd=cwd or rc_file.parent, env=env, capture_output=True, text=True)
	if r.returncode != 0:
		sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
		raise SystemExit(f"rc.exe failed for {rc_file}")
	pad_res_4byte(res_out)


def compile_mc(mc_file: Path, out_dir: Path, extra_flags: list[str] | None = None) -> None:
	out_dir.mkdir(parents=True, exist_ok=True)
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	cmd = [
		"wine", str(XP_ROOT / "tools/x86/mc.exe"),
		*(extra_flags or []),
		"-r", win_path(out_dir),
		"-h", win_path(out_dir),
		win_path(mc_file),
	]
	r = subprocess.run(cmd, cwd=mc_file.parent, env=env, capture_output=True, text=True)
	if r.returncode != 0:
		sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
		raise SystemExit(f"mc.exe failed for {mc_file}")


def preprocess_def(src: Path, dst: Path, extra_defs: list[str] | None = None) -> None:
	cmd = [
		str(CLANG), "-E", "-P", "-x", "c",
		"-DWINNT=1", "-D_M_PPC", "-D_PPC_=1", "-DPPC=1",
		*(extra_defs or []),
		str(src),
	]
	r = subprocess.run(cmd, capture_output=True, text=True, check=True)
	lines = []
	in_sections = False
	for line in r.stdout.splitlines():
		s = line.strip()
		if not s or s.startswith(";"):
			continue
		su = s.upper()
		if su == "SECTIONS":
			in_sections = True
			continue
		if su.startswith("EXPORTS") or su.startswith("LIBRARY") or su.startswith("NAME"):
			in_sections = False
		if in_sections:
			continue
		lines.append(line)
	write_if_changed(dst, "\n".join(lines) + "\n")


def stage_ci_headers(scan_dirs: list[Path], search_dirs: list[Path], out_inc: Path) -> None:
	out_inc.mkdir(parents=True, exist_ok=True)
	header_index: dict[str, Path] = {}
	for d in search_dirs:
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in (".h", ".hxx", ".hpp", ".inl", ".hdl"):
				header_index.setdefault(f.name.lower(), f.resolve())

	inc_re = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.MULTILINE)
	for d in scan_dirs:
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in (".h", ".hxx", ".hpp", ".c", ".cpp", ".cxx"):
				txt = f.read_text(errors="replace")
				for m in inc_re.finditer(txt):
					ref = m.group(1).replace("\\", "/")
					if "/" in ref:
						continue
					target = header_index.get(ref.lower())
					if target and target.name != ref:
						write_if_changed(out_inc / ref, f'#include "{target}"\n')


def standard_sdk_includes() -> list[str]:
	return [
		f"-I{MSVCRT_GEN_INC}",
		f"-I{CRT_INC_DIR}",
		f"-I{GEN_DIR / 'inc'}",
		f"-I{XP_ROOT / 'public/internal/inetcore/inc'}",
		f"-I{XP_ROOT / 'public/internal/shell/inc'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc'}",
		f"-I{XP_ROOT / 'public/internal/base/inc'}",
		f"-I{XP_ROOT / 'public/internal/com/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc/crypto'}",
		f"-I{XP_ROOT / 'public/internal/net/inc'}",
		f"-I{SRC_DIR / 'public/internal/windows/inc'}",
		f"-I{SRC_DIR / 'public/internal/base/inc'}",
		f"-I{SRC_DIR / 'base/inc'}",
		f"-I{BUILD_ROOT / 'win32/overlay/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'public/ddk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'base/ntos/inc'}",
	]


def _get_exports(dll_path: Path) -> tuple[set[str], set[int]]:
	r = subprocess.run([str(LLVM_READOBJ), "--coff-exports", str(dll_path)], capture_output=True, text=True, check=True)
	names: set[str] = set()
	ords: set[int] = set()
	for line in r.stdout.splitlines():
		m = re.match(r"\s*Name:\s*(\S+)", line)
		if m:
			names.add(m.group(1))
		m2 = re.match(r"\s*Ordinal:\s*(\d+)", line)
		if m2:
			ords.add(int(m2.group(1)))
	return names, ords


def verify_imports(pe_path: Path) -> tuple[int, list[str]]:
	r = subprocess.run([str(LLVM_READOBJ), "--coff-imports", str(pe_path)], capture_output=True, text=True, check=True)
	export_cache: dict[str, tuple[set[str], set[int]]] = {}
	cur_dll = ""
	total = 0
	missing: list[str] = []
	for line in r.stdout.splitlines():
		m_dll = re.match(r"\s*Name:\s*(\S+\.(?:dll|DLL|exe|EXE))", line)
		if m_dll:
			cur_dll = m_dll.group(1).lower()
			continue
		m_sym = re.match(r"\s*Symbol:\s*(\S+)\s*\(", line)
		if m_sym and cur_dll:
			total += 1
			sym = m_sym.group(1)
			if cur_dll not in export_cache:
				cand = resolve_ci(OUT_DIR, cur_dll)
				if cand is None:
					export_cache[cur_dll] = (set(), set())
					missing.append(f"{cur_dll} (DLL NOT IN out/)")
				else:
					export_cache[cur_dll] = _get_exports(cand)
			names, ords = export_cache[cur_dll]
			if sym.startswith("#"):
				if int(sym[1:]) not in ords:
					missing.append(f"{cur_dll}!{sym}")
			elif sym not in names:
				missing.append(f"{cur_dll}!{sym}")
	return total, missing
