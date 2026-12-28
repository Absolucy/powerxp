#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC browseui.dll + browselc.dll."""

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
CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"

OBJ_DIR = MOD_DIR / "obj"
GEN_LOCAL_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"
STUBS_DIR = MOD_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
SHELL_ROOT = XP_ROOT / "shell"
BUI_SRC = SHELL_ROOT / "browseui"
SHDOC_SRC = SHELL_ROOT / "shdocvw"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"

OUT_DLL = OUT_DIR / "browseui.dll"
OUT_LC_DLL = OUT_DIR / "browselc.dll"
OUT_IMP = LIB_DIR / "browseui.lib"
OUT_PRIV_IMP = LIB_DIR / "browseuip.lib"

COMMON_DEFINES = [
	"-D_M_PPC", "-D_PPC_=1", "-DPPC=1",
	"-DWIN32=100", "-D_WIN32=1", "-DWINNT=1", "-DNT",
	"-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501", "-D_WIN32_IE=0x0600",
	"-DUNICODE", "-D_UNICODE",
	"-DIN_SHDOCVW", "-DFAVORITESTOSHDOCVW",
	"-DMLUI_SUPPORT", "-DMLUI_MESSAGEBOX",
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


def parse_sources(src_file: Path, base_dir: Path) -> list[Path]:
	lines = src_file.read_text(errors="replace").splitlines()
	skip_stack: list[bool] = []
	in_sources = False
	resolved: list[Path] = []
	seen: set[str] = set()
	for line in lines:
		s = line.strip()
		if s.startswith("#"):
			continue
		su = s.upper()
		if su.startswith("!IF"):
			cond = su[3:].strip()
			skip = any(k in cond for k in [
				"$(386)", "$(WIN64)", "$(IA64)", "$(AMD64)", "$(ALPHA)",
				"TARGET_WIN95", "WIN95", "FREEBUILD)==0", 'FREEBUILD" == "0"',
			])
			if cond == "0":
				skip = True
			if "!" in cond and any(k in cond for k in ["$(386)", "$(WIN64)", "TARGET_WIN95", "WIN95"]):
				skip = False
			skip_stack.append(skip)
			in_sources = False
			continue
		if su.startswith("!ELSE"):
			if skip_stack:
				skip_stack[-1] = not skip_stack[-1]
			in_sources = False
			continue
		if su.startswith("!ENDIF"):
			if skip_stack:
				skip_stack.pop()
			in_sources = False
			continue
		if any(skip_stack):
			continue
		if not in_sources:
			m = re.match(r"^SOURCES\s*=\s*(.*)$", s, re.IGNORECASE)
			if not m:
				continue
			rest = m.group(1).strip()
			in_sources = rest.endswith("\\")
			rest = rest.rstrip("\\").strip()
		else:
			in_sources = s.endswith("\\")
			rest = s.rstrip("\\").strip()
		for tok in rest.split():
			if tok.startswith("$") or tok.lower().endswith((".rc", ".mc", ".idl", ".asm")):
				continue
			rel = tok.replace("\\", "/")
			p = (base_dir / rel).resolve()
			if not p.exists():
				p2 = resolve_ci(p.parent, p.name)
				if p2 is not None:
					p = p2.resolve()
			if p.exists() and p.suffix.lower() in (".c", ".cpp", ".cxx"):
				key = str(p).lower()
				if key not in seen:
					seen.add(key)
					resolved.append(p)
	return resolved


def preprocess_def(src: Path, dst: Path, extra_defs: list[str]) -> None:
	cmd = [
		str(CLANG), "-E", "-P", "-x", "c",
		"-DWINNT=1", "-D_M_PPC", "-D_PPC_=1",
		*extra_defs,
		str(src),
	]
	r = subprocess.run(cmd, capture_output=True, text=True, check=True)
	lines = []
	for line in r.stdout.splitlines():
		s = line.strip()
		if not s or s.startswith(";") or s.upper() == "SECTIONS":
			continue
		lines.append(line)
	write_if_changed(dst, "\n".join(lines) + "\n")


def generate_implibs() -> tuple[Path, Path]:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

	pub_def = GEN_LOCAL_DIR / "browseui.def"
	priv_def = GEN_LOCAL_DIR / "browseuip.def"
	preprocess_def(BUI_SRC / "browseui.src", pub_def, ["-DULTRAPRIVATE=PRIVATE"])
	preprocess_def(BUI_SRC / "browseui.src", priv_def, ["-DPRIVATE=", "-DULTRAPRIVATE=PRIVATE"])
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{pub_def}", f"/out:{OUT_IMP}", "/name:BROWSEUI.dll"], check=True)
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{priv_def}", f"/out:{OUT_PRIV_IMP}", "/name:BROWSEUI.dll"], check=True)

	# Pre-generate shdocvw.lib + shdocvwp.lib so browseui can link before shdocvw.dll is linked
	sh_pub_def = GEN_LOCAL_DIR / "shdocvw.def"
	sh_priv_def = GEN_LOCAL_DIR / "shdocvwp.def"
	preprocess_def(SHDOC_SRC / "shdocvw.src", sh_pub_def, ["-DULTRAPRIVATE=PRIVATE"])
	preprocess_def(SHDOC_SRC / "shdocvw.src", sh_priv_def, ["-DPRIVATE=", "-DULTRAPRIVATE=PRIVATE"])
	if not (LIB_DIR / "shdocvw.lib").exists():
		subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{sh_pub_def}", f"/out:{LIB_DIR / 'shdocvw.lib'}", "/name:SHDOCVW.dll"], check=True)
	if not (LIB_DIR / "shdocvwp.lib").exists():
		subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{sh_priv_def}", f"/out:{LIB_DIR / 'shdocvwp.lib'}", "/name:SHDOCVW.dll"], check=True)

	return pub_def, priv_def


def generate_rc_inputs() -> None:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	inf_dst = GEN_LOCAL_DIR / "selfreg_browseui.inf"
	if not inf_dst.exists():
		shutil.copy2(BUI_SRC / "selfreg.inx", inf_dst)

	tlb = GEN_LOCAL_DIR / "brdispp.tlb"
	hdr = GEN_LOCAL_DIR / "brdispp.h"
	if not tlb.exists() or not hdr.exists():
		env = os.environ.copy()
		env["DISPLAY"] = ""
		env["WINEDEBUG"] = "-all"
		env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
		cmd = [
			"wine", str(XP_ROOT / "tools/x86/midl.exe"),
			"/env", "win32", "/Oicf", "/Zp8", "/oldnames", "/char", "unsigned",
			"/ms_ext", "/c_ext", "/DMIDL_PASS",
			"/DWIN32=300", "/D_WIN32=1", "/D_M_PPC", "/D_PPC_=1",
			"/I", win_path(XP_ROOT / "shell/published/inc"),
			"/I", win_path(XP_ROOT / "public/sdk/inc"),
			"/I", win_path(XP_ROOT / "public/internal/shell/inc"),
			"/I", win_path(XP_ROOT / "public/internal/inetcore/inc"),
			"/header", win_path(hdr), "/iid", "nul", "/proxy", "nul", "/dlldata", "nul",
			"/tlb", win_path(tlb),
			"brdispp.idl",
		]
		print("[midl] brdispp.idl -> brdispp.tlb")
		r = subprocess.run(cmd, cwd=XP_ROOT / "shell/published/inc", env=env, capture_output=True, text=True)
		if r.returncode != 0:
			sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
			raise SystemExit("midl failed for brdispp.idl")


def stage_headers() -> dict[Path, Path]:
	INC_DIR.mkdir(parents=True, exist_ok=True)
	STUBS_DIR.mkdir(parents=True, exist_ok=True)
	header_index: dict[str, Path] = {}
	for d in (
		BUI_SRC, BUI_SRC / "legacy", BUI_SRC / "emclient",
		SHELL_ROOT / "inc", SHELL_ROOT / "lib",
		XP_ROOT / "public/sdk/inc", XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc", XP_ROOT / "public/internal/inetcore/inc",
		XP_ROOT / "public/sdk/inc/wtl10",
	):
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in (".h", ".hxx", ".hpp", ".inl"):
				header_index.setdefault(f.name.lower(), f.resolve())

	inc_re = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.MULTILINE)
	for d in (BUI_SRC, BUI_SRC / "legacy", BUI_SRC / "emclient"):
		if not d.exists():
			continue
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

	pub_def, priv_def = generate_implibs()
	generate_rc_inputs()
	patched = stage_headers()
	OBJ_DIR.mkdir(parents=True, exist_ok=True)

	base_inc = [
		f"-I{INC_DIR}",
		f"-I{GEN_LOCAL_DIR}",
		f"-I{BUI_SRC}",
		f"-I{BUI_SRC / 'legacy'}",
		f"-I{BUI_SRC / 'emclient'}",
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
		f"-I{XP_ROOT / 'public/internal/base/inc'}",
		f"-I{XP_ROOT / 'public/internal/com/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc'}",
		f"-I{XP_ROOT / 'public/internal/net/inc'}",
		f"-I{XP_ROOT / 'public/internal/termsrv/inc'}",
		f"-I{XP_ROOT / 'public/internal/inetcore/inc'}",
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
	archive_groups: dict[str, list[Path]] = {}

	def add_obj(src: Path, tag: str, rule: str, extra: str = "", archive: str | None = None) -> None:
		obj = OBJ_DIR / f"{tag}.obj"
		if archive:
			archive_groups.setdefault(archive, []).append(obj)
		else:
			direct_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))} | {layout}")
		ninja.append(f"  extra = {extra}")

	for group, sfile, bdir, xtra in [
		("srcc", BUI_SRC / "srcc/sources", BUI_SRC / "srcc", ""),
		("srccpp", BUI_SRC / "srccpp/sources", BUI_SRC / "srccpp", ""),
		("apithk", BUI_SRC / "apithk.inc", BUI_SRC / "nt5api", "-UUNICODE -U_UNICODE"),
		("emclient", BUI_SRC / "emclient/sources", BUI_SRC / "emclient", ""),
		("legacy", BUI_SRC / "legacy/sources", BUI_SRC / "legacy", ""),
	]:
		for src in parse_sources(sfile, bdir):
			if src.name.lower() == "unixstuff.cpp":
				continue
			src = patched.get(src.relative_to(BUI_SRC), src)
			rule = "cc" if src.suffix.lower() == ".c" else "cxx"
			add_obj(src, f"{group}_{src.stem.lower()}", rule, xtra, archive=None if group in ("srcc", "srccpp") else group)

	add_obj(SH32_DIR / "stubs/atl_ppc.s", "stub_atl_ppc", "asm")
	add_obj(SH32_DIR / "stubs/new_array.cpp", "stub_new_array", "cxx")
	add_obj(STUBS_DIR / "browseui_delay_stubs.c", "stub_delay", "cc")

	# Compile browseui.rc and browselc.rc via XP rc.exe
	res_bui = OBJ_DIR / "browseui.res"
	res_lc = OBJ_DIR / "browselc.res"
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	bui_manifest = GEN_LOCAL_DIR / "browseui.manifest"
	for rc_src, res_out, rc_wrap_name in [
		(BUI_SRC / "browseui.rc", res_bui, "browseui_wrap.rc"),
		(BUI_SRC / "browselc.rc", res_lc, "browselc_wrap.rc"),
	]:
		rc_wrap = GEN_LOCAL_DIR / rc_wrap_name
		if not res_out.exists() or any(p.stat().st_mtime_ns > res_out.stat().st_mtime_ns for p in (rc_wrap, bui_manifest)):
			rc_cmd = [
				"wine", str(XP_ROOT / "tools/x86/rc.exe"), "/r",
				"/dWINNT=1", "/d_M_PPC", "/d_PPC_=1", "/dWIN32=100", "/dUNICODE", "/d_UNICODE",
				"/d_WIN32_WINNT=0x0501", "/dWINVER=0x0501", "/d_WIN32_IE=0x0600",
				"/dUXCTRL_VERSION=0x0100", "/dIN_SHDOCVW", "/dMLUI_SUPPORT", "/dUSE_MIRRORING",
				"/i", win_path(GEN_LOCAL_DIR),
				"/i", win_path(XP_ROOT / "public/sdk/lib/i386"),
				"/i", win_path(BUI_SRC),
				"/i", win_path(BUI_SRC / "legacy"),
				"/i", win_path(SHELL_ROOT / "inc"),
				"/i", win_path(XP_ROOT / "public/internal/shell/inc"),
				"/i", win_path(XP_ROOT / "public/internal/windows/inc"),
				"/i", win_path(XP_ROOT / "public/internal/base/inc"),
				"/i", win_path(XP_ROOT / "public/internal/inetcore/inc"),
				"/i", win_path(XP_ROOT / "public/sdk/inc"),
				"/i", win_path(XP_ROOT / "public/sdk/inc/crt"),
				"/fo", win_path(res_out),
				win_path(rc_wrap),
			]
			print(f"[rc] {rc_src.name} -> {res_out.name}")
			r_rc = subprocess.run(rc_cmd, cwd=BUI_SRC, env=env, capture_output=True, text=True)
			if r_rc.returncode != 0:
				sys.stderr.write(r_rc.stdout + "\n" + r_rc.stderr + "\n")
				raise SystemExit(f"rc.exe failed for {rc_src.name}")
			raw = res_out.read_bytes()
			if len(raw) % 4 != 0:
				res_out.write_bytes(raw + b"\x00" * (4 - (len(raw) % 4)))

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	total_objs = len(direct_objs) + sum(len(v) for v in archive_groups.values())
	print(f"[gen] {total_objs} object targets ({len(direct_objs)} direct + {len(archive_groups)} archives)")

	r = subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)])
	if r.returncode != 0:
		raise SystemExit(r.returncode)

	arch_libs: list[Path] = []
	for group, grp_objs in sorted(archive_groups.items()):
		lib_p = OBJ_DIR / f"lib_{group}.lib"
		subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/out:{lib_p}", *[str(o) for o in grp_objs]], check=True)
		arch_libs.append(lib_p)

	# Link resource-only browselc.dll
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/noentry",
		"/base:0x71600000", f"/out:{OUT_LC_DLL}", str(res_lc),
	], check=True)
	print(f"[ok] {OUT_LC_DLL} ({OUT_LC_DLL.stat().st_size:,} bytes)")

	link_cmd = [
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/opt:ref", "/errorlimit:0", "/base:0x71000000",
		"/entry:_DllMainCRTStartup",
		f"/def:{pub_def}",
		f"/out:{OUT_DLL}",
		f"/implib:{OUT_IMP}",
		*[str(o) for o in direct_objs],
		str(res_bui),
		*[str(l) for l in arch_libs],
		str(SH32_DIR / "obj/lib_stock.lib"),
		str(SH32_DIR / "obj/lib_shfusion.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "shdocvwp.lib"),
		str(LIB_DIR / "shell32p.lib"),
		str(LIB_DIR / "wininet.lib"),
		str(LIB_DIR / "urlmonp.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "uxtheme.lib"),
		str(LIB_DIR / "msimg32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32p.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
		str(LIB_DIR / "msvcrt.lib"),
	]
	print("[link] browseui.dll")
	subprocess.run(link_cmd, check=True)
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{priv_def}", f"/out:{OUT_PRIV_IMP}", "/name:BROWSEUI.dll"], check=True)
	print(f"[ok] {OUT_DLL} ({OUT_DLL.stat().st_size:,} bytes)")


def main() -> None:
	ap = argparse.ArgumentParser()
	modes = ap.add_mutually_exclusive_group()
	modes.add_argument("--clean", action="store_true")
	modes.add_argument("--implibs-only", action="store_true", help="Prepare browseui and shdocvw import libraries for the first shell32 link")
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	if args.implibs_only:
		generate_implibs()
		return
	build(args.clean, args.j)


if __name__ == "__main__":
	main()
