#!/usr/bin/env python3
"""Out-of-tree Clang/LLVM + Ninja build harness for Windows NT 5.1 (XP SP1) PowerPC."""

from __future__ import annotations

import argparse
import os
import shlex
import struct
import subprocess
import sys
from pathlib import Path

HARNESS_DIR = Path(__file__).resolve().parent
# Keep the repository root off sys.path (-P) so msvcrt/ cannot mask the stdlib.
sys.path.insert(0, str(HARNESS_DIR / "tools"))
from edit_patch import edit_patch
from sources import LAYERS, check_component_layers, prepare_sources, stage_component

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
NT4_ROOT = Path("/home/lucy/Code/sources/misc/winnt4")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_DLLTOOL = LLVM_BIN / "llvm-dlltool"
LLVM_NM = LLVM_BIN / "llvm-nm"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
OBJ_DIR = OUT_DIR / "obj"
LIB_DIR = OUT_DIR / "lib"

# Symlink only the subtrees we actually read so out/src stays tiny and fast.
XP_SYMLINK_SUBTREES = [
	"base/ntos",
	"base/boot",
	"base/crts",
	"base/hals",
	"base/published",
	"base/inc",
	"base/urtl",
	"base/fs/fastfat",
	"base/win32/inc",
	"drivers/nlsmsg",
	"drivers/storage/ramdisk",
	"ds/security/base/lsa",
	"windows/appcompat/sdbapi",
	"public/sdk/inc",
	"public/ddk/inc",
	"public/halkit/inc",
	"public/oak/inc",
	"public/internal/base/inc",
	"public/internal/ds/inc",
	"public/internal/net/inc",
	"public/internal/windows/inc",
	"public/internal/sdktools/inc",
	"sdktools/gensrv",
]

# Linux case-sensitivity aliases needed by XP headers and sources.
CASE_ALIASES = [
	("public/sdk/inc/NtRtlStringAndBuffer.h", "ntrtlstringandbuffer.h"),
	("public/sdk/inc/NtRtlPath.h", "ntrtlpath.h"),
	("public/sdk/inc/NtDdFt.h", "ntddft.h"),
	("public/sdk/inc/IoEvent.h", "ioevent.h"),
	("base/inc/NtdllTrc.h", "ntdlltrc.h"),
	("base/ntos/inc/FsRtl.h", "fsrtl.h"),
	("base/ntos/fsrtl/FsRtlP.h", "fsrtlp.h"),
	("base/ntos/raw/RawProcs.h", "rawprocs.h"),
	("base/ntos/raw/RawStruc.h", "rawstruc.h"),
	("base/ntos/io/pnpmgr/IopFileUtil.h", "iopfileutil.h"),
]

# Note: do NOT pass -DNT_UP=0; XP checks #ifdef NT_UP, so MP leaves NT_UP undefined.
COMMON_C_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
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
	"-D_NTSYSTEM_",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
	"-DLANGUAGE_C",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Werror=jump-seh-finally",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-implicit-int",
	"-Wno-return-type",
	"-Wno-microsoft-enum-forward-reference",
	"-Wno-visibility",
	"-Wno-gnu-folding-constant",
	"-Wno-comment",
	"-Wno-dangling-else",
	"-Wno-invalid-token-paste",
]

COMMON_ASM_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-D_NTSDK",
	"-DDEVL=1",
	"-D_NTSYSTEM_",
	"-DWINNT=1",
	"-D_WIN32_WINNT=0x0501",
	"-DPPC=1",
	"-D_PPC_=1",
	"-fdollars-in-identifiers",
	"-x",
	"assembler-with-cpp",
]


def run(cmd: list[str], cwd: Path | None = None, check: bool = True) -> subprocess.CompletedProcess[str]:
	return subprocess.run(cmd, cwd=cwd, text=True, capture_output=True, check=check)


def is_stale(outputs: list[Path], inputs: list[Path]) -> bool:
	if not all(p.exists() and p.stat().st_size > 0 for p in outputs):
		return True
	oldest_out = min(p.stat().st_mtime for p in outputs)
	return any(p.exists() and p.stat().st_mtime > oldest_out for p in [*inputs, OUT_DIR / "src.layers"])


# Component archive link order from base/ntos/init/up/sources.cmn.
COMPONENTS: list[tuple[str, str]] = [
	("arb", "arb.lib"),
	("cache", "cache.lib"),
	("config", "config.lib"),
	("dbgk", "dbgk.lib"),
	("fsrtl", "FsRtl.lib"),
	("fstub", "FStub.lib"),
	("init", "init.lib"),
	("io", "io.lib"),
	("io/iomgr", "iomgr.lib"),
	("io/pnpmgr", "pnpmgr.lib"),
	("kd64", "kd.lib"),
	("ke", "ke.lib"),
	("lpc", "lpc.lib"),
	("mm", "mm.lib"),
	("ob", "ob.lib"),
	("po", "po.lib"),
	("ps", "ps.lib"),
	("raw", "raw.lib"),
	("rtl", "ntosrtl.lib"),
	("se", "se.lib"),
	("vdm", "vdm.lib"),
	("verifier", "verifier.lib"),
	("wmi", "wmi.lib"),
	("perf", "perf.lib"),
	("ex", "ex.lib"),
]

# Component-specific extra defines / include dirs beyond sources.inc.
COMP_EXTRA_DEFINES: dict[str, list[str]] = {
	"arb": ["-DNTOS_KERNEL"],
	"init": ['-DKERNEL_NAME="ntkrnlmp.exe"'],
	"rtl": ["-DNTOS_KERNEL_RUNTIME=1", "-DUSE_RTL_ASSERT2=1"],
	"wmi": ["-DUNICODE"],
}

COMP_EXTRA_INCLUDES: dict[str, list[str]] = {
	"config": ["base/ntos/ke", "base/ntos/mm"],
	"ex": ["base/ntos/ke", "base/ntos/kd64", "base/fs/fastfat"],
	"io": ["base/ntos/io/pnpmgr", "base/ntos/io/iomgr"],
	"io/iomgr": ["base/ntos/io", "base/ntos/io/pnpmgr"],
	"io/pnpmgr": ["base/ntos/io", "base/ntos/io/iomgr"],
	"kd64": ["base/ntos/ke", "base/ntos/mm"],
	"mm": ["base/ntos/ke", "base/ntos/kd64"],
	"perf": ["base/ntos/mm", "base/ntos/ke"],
	"ps": ["base/ntos/ke"],
	"rtl": ["base/ntos/ke"],
	"verifier": ["base/ntos/ke"],
	"wmi": ["base/win32/inc"],
}


def resolve_ci(path: Path) -> Path:
	if path.exists():
		return path
	parent = path.parent
	if not parent.exists():
		return path
	target = path.name.lower()
	for entry in parent.iterdir():
		if entry.name.lower() == target:
			return entry
	return path


def parse_sources(path: Path) -> dict[str, list[str]]:
	raw_lines = path.read_text(errors="replace").splitlines()
	logical: list[str] = []
	buf = ""
	for line in raw_lines:
		stripped = line.rstrip()
		if stripped.endswith("\\"):
			buf += stripped[:-1] + " "
		else:
			logical.append(buf + stripped)
			buf = ""
	if buf:
		logical.append(buf)

	res: dict[str, list[str]] = {"SOURCES": [], "PPC_SOURCES": []}
	cond: list[tuple[bool, bool]] = []

	def active() -> bool:
		return all(a for a, _ in cond)

	for line in logical:
		s = line.strip()
		if not s or s.startswith("#"):
			continue
		if s.startswith("!"):
			body = s[1:].strip()
			low = body.lower()
			if low.startswith("if "):
				# Treat !if $(PPC) as true and all other arch/0 guards as false.
				val = ("ppc" in low) and ("!" not in low)
				cond.append((active() and val, val))
			elif low.startswith("ifdef "):
				cond.append((False, False))
			elif low.startswith("ifndef "):
				cond.append((active(), True))
			elif low.startswith("else"):
				if cond:
					_, saw = cond.pop()
					cond.append((active() and not saw, True))
			elif low.startswith("endif"):
				if cond:
					cond.pop()
			elif low.startswith("include ") and active():
				inc_rel = body[8:].strip().replace("\\", "/")
				if "$" not in inc_rel:
					inc_path = resolve_ci(Path(os.path.normpath(path.parent / inc_rel)))
					if inc_path.exists():
						sub = parse_sources(inc_path)
						for k in res:
							res[k].extend(sub[k])
			continue
		if not active() or "=" not in s:
			continue
		key, val = s.split("=", 1)
		key = key.strip()
		if key in ("SOURCES", "PPC_SOURCES"):
			tokens = [t.replace("\\", "/") for t in val.split() if t and not t.startswith("$(")]
			res[key].extend(tokens)
	return res


def collect_component(comp: str, include_ppc: bool = True) -> tuple[list[Path], list[Path], list[str]]:
	comp_dir = SRC_DIR / "base/ntos" / comp
	mp_dir = comp_dir / "mp"
	manifest = SRC_DIR / "base/ntos/init/up/sources.cmn" if comp == "init" else (mp_dir / "sources")
	parsed = parse_sources(manifest)

	ppc_list: list[str] = []
	if include_ppc:
		for ppc_src in (mp_dir / "ppc/sources", comp_dir / "ppc/sources"):
			if ppc_src.exists():
				p = parse_sources(ppc_src)
				ppc_list.extend(p["PPC_SOURCES"])
				ppc_list.extend(p["SOURCES"])

	raw = ppc_list + parsed["PPC_SOURCES"] + parsed["SOURCES"]
	seen: set[Path] = set()
	sources: list[Path] = []
	base_dir = mp_dir if comp != "init" else (SRC_DIR / "base/ntos/init/up")
	for rel in raw:
		low = rel.lower()
		if low.endswith((".rc", ".mc", ".h")):
			continue
		cand = resolve_ci(Path(os.path.normpath(base_dir / rel)))
		if not cand.exists():
			alt = resolve_ci(Path(os.path.normpath(comp_dir / rel.removeprefix("../"))))
			if alt.exists():
				cand = alt
		if cand.exists() and cand not in seen:
			seen.add(cand)
			sources.append(cand)

	inc_dirs: list[Path] = [comp_dir / "ppc", comp_dir]
	if comp == "rtl":
		inc_dirs.insert(0, GEN_DIR / "rtl")
	for extra_rel in COMP_EXTRA_INCLUDES.get(comp, []):
		inc_dirs.append(SRC_DIR / extra_rel)
	return sources, inc_dirs, COMP_EXTRA_DEFINES.get(comp, [])


def ninja_esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def ninja_flags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_ninja(include_ppc: bool = True) -> Path:
	OUT_DIR.mkdir(parents=True, exist_ok=True)
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"llvm_lib = {LLVM_LIB}",
		f"common_cflags = {ninja_flags(COMMON_C_FLAGS)}",
		f"common_asflags = {ninja_flags(COMMON_ASM_FLAGS)}",
		"",
		"rule cc",
		"  command = $clang $common_cflags $extra_flags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule as",
		"  command = $clang $common_asflags $extra_flags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = AS $out",
		"",
		"rule lib",
		"  command = rm -f $out && $llvm_lib /out:$out /machine:ppc $in",
		"  description = LIB $out",
		"",
	]

	all_libs: list[str] = []
	for comp, lib_name in COMPONENTS:
		sources, inc_dirs, extra_defs = collect_component(comp, include_ppc=include_ppc)
		if comp == "ke" and include_ppc:
			for gen_s in (GEN_DIR / "syscalls/sysstubs.s", GEN_DIR / "syscalls/systable.s"):
				if gen_s.exists():
					sources.append(gen_s)
		tag = comp.replace("/", "_")
		flags = extra_defs + kernel_include_flags(inc_dirs)
		lines.append(f"cflags_{tag} = {ninja_flags(flags)}")
		if any(s.suffix.lower() == ".s" for s in sources):
			lines.append(f"asflags_{tag} = {ninja_flags(extra_defs + kernel_include_flags(inc_dirs))}")
		objs: list[str] = []
		for src in sources:
			stem = f"ppc_{src.stem}" if src.parent.name == "ppc" else src.stem
			obj = str((OBJ_DIR / tag / f"{stem}.obj").relative_to(OUT_DIR))
			objs.append(obj)
			rule = "as" if src.suffix.lower() == ".s" else "cc"
			fvar = f"$asflags_{tag}" if rule == "as" else f"$cflags_{tag}"
			lines.append(f"build {ninja_esc(obj)}: {rule} {ninja_esc(str(src))} | src.layers")
			lines.append(f"  extra_flags = {fvar}")
		lib_rel = str((LIB_DIR / lib_name).relative_to(OUT_DIR))
		all_libs.append(lib_rel)
		lines.append(f"build {ninja_esc(lib_rel)}: lib {' '.join(ninja_esc(o) for o in objs)}")
		lines.append(f"build {tag}: phony {ninja_esc(lib_rel)}")
		lines.append("")

	# sdbapint.lib
	sdb_dir = SRC_DIR / "windows/appcompat/sdbapi"
	sdb_srcs = [
		sdb_dir / f
		for f in (
			"sdbapi.c", "read.c", "findtag.c", "hash.c", "dbaccess.c",
			"attributes.c", "index.c", "guid.c", "ntbase.c", "ntver.c", "kmode/ntkmode.c",
		)
	]
	sdb_flags = ["-DKERNEL_MODE", "-DNT_SYSTEM=1", "-D_NTSYSTEM_=1"] + kernel_include_flags([sdb_dir])
	lines.append(f"cflags_sdbapint = {ninja_flags(sdb_flags)}")
	sdb_objs: list[str] = []
	for src in sdb_srcs:
		obj = str((OBJ_DIR / "sdbapint" / f"{src.stem}.obj").relative_to(OUT_DIR))
		sdb_objs.append(obj)
		lines.append(f"build {ninja_esc(obj)}: cc {ninja_esc(str(src))} | src.layers")
		lines.append("  extra_flags = $cflags_sdbapint")
	sdb_lib = str((LIB_DIR / "sdbapint.lib").relative_to(OUT_DIR))
	all_libs.append(sdb_lib)
	lines.append(f"build {ninja_esc(sdb_lib)}: lib {' '.join(ninja_esc(o) for o in sdb_objs)}")
	lines.append(f"build sdbapint: phony {ninja_esc(sdb_lib)}")
	lines.append("")

	# lsakrnlp.lib
	lsa_src = SRC_DIR / "ds/security/base/lsa/client/austub.c"
	lsa_flags = ["-D_NTSYSTEM_=1"] + kernel_include_flags([SRC_DIR / "ds/security/base/lsa/inc", SRC_DIR / "ds/security/base/lsa/client"])
	lsa_obj = str((OBJ_DIR / "lsakrnlp/austub.obj").relative_to(OUT_DIR))
	lsa_lib = str((LIB_DIR / "lsakrnlp.lib").relative_to(OUT_DIR))
	all_libs.append(lsa_lib)
	lines.append(f"build {ninja_esc(lsa_obj)}: cc {ninja_esc(str(lsa_src))} | src.layers")
	lines.append(f"  extra_flags = {ninja_flags(lsa_flags)}")
	lines.append(f"build {ninja_esc(lsa_lib)}: lib {ninja_esc(lsa_obj)}")
	lines.append(f"build lsakrnlp: phony {ninja_esc(lsa_lib)}")
	lines.append("")

	lines.append(f"build libs: phony {' '.join(ninja_esc(l) for l in all_libs)}")
	lines.append("default libs")

	ninja_path = OUT_DIR / "build.ninja"
	ninja_path.write_text("\n".join(lines) + "\n")
	return ninja_path


def patch_empty_mc_bodies(mc_path: Path, out_path: Path) -> None:
	lines = mc_path.read_text(errors="replace").splitlines(keepends=True)
	fixed: list[str] = []
	prev_lang = False
	for line in lines:
		stripped = line.strip()
		if prev_lang and stripped == ".":
			fixed.append(" \n")
		fixed.append(line)
		prev_lang = "language=" in stripped.lower()
	out_path.write_text("".join(fixed))


def generate_mc(mc_src: Path, out_dir: Path, name: str) -> None:
	outputs = [out_dir / f"{name}.h", out_dir / f"{name}.rc", out_dir / "MSG00001.bin"]
	if not is_stale(outputs, [mc_src]):
		return
	out_dir.mkdir(parents=True, exist_ok=True)
	patched_mc = out_dir / f"{name}.mc"
	patch_empty_mc_bodies(mc_src, patched_mc)
	res = run(
		["x86_64-w64-mingw32-windmc", "-a", "-A", "-h", str(out_dir), "-r", str(out_dir), str(patched_mc)],
		check=False,
	)
	if res.returncode != 0:
		print(f"[gen] windmc failed for {name}:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
		sys.exit(1)


def kernel_include_flags(extra: list[Path] | None = None) -> list[str]:
	dirs = [
		GEN_DIR / "inc",
		GEN_DIR / "bugcodes",
		GEN_DIR / "ntiologc",
		*(extra or []),
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/internal/ds/inc",
		SRC_DIR / "public/internal/net/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/sdktools/inc",
		SRC_DIR / "public/halkit/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
	]
	return [f"-I{d}" for d in dirs]


def generate_genppc(layer_headers: list[Path]) -> tuple[Path, Path]:
	inc_dir = GEN_DIR / "inc"
	inc_dir.mkdir(parents=True, exist_ok=True)
	ksppc = inc_dir / "ksppc.h"
	halppc = inc_dir / "halppc.h"
	genppc_c = SRC_DIR / "base/ntos/ke/ppc/genppc.c"
	inputs = [
		genppc_c,
		SRC_DIR / "base/ntos/ke/genxx.h",
		SRC_DIR / "base/ntos/ke/genxx.inc",
		*layer_headers,
	]
	if not is_stale([ksppc, halppc], inputs):
		return ksppc, halppc

	gen_obj = GEN_DIR / "genppc.obj"
	cmd = [
		str(CLANG),
		*COMMON_C_FLAGS,
		*kernel_include_flags([SRC_DIR / "base/ntos/ke/ppc", SRC_DIR / "base/ntos/ke"]),
		"-c",
		str(genppc_c),
		"-o",
		str(gen_obj),
	]
	res = run(cmd, check=False)
	if res.returncode != 0:
		print(f"[gen] genppc.c compile failed:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)

	blob = gen_obj.read_bytes()
	marker = b"This is the genxx marker string.\x00"
	pos = blob.find(marker)
	if pos < 16:
		raise RuntimeError("genxx marker string not found in genppc.obj")
	offset = pos - 16

	SEF_HAL = 0x100
	SEF_KERNEL = 0x200
	SEF_TYPE_MASK = 0xFF
	SEF_EQUATE = 0
	SEF_EQUATE64 = 1
	SEF_COMMENT = 2
	SEF_STRING = 3
	SEF_SETMASK = 0x10
	SEF_CLRMASK = 0x11
	SEF_END = 0x12
	SEF_START = 0x13

	ks_lines = ["/* Auto-generated by build.py from target-compiled genppc.obj */\n"]
	hal_lines = ["/* Auto-generated by build.py from target-compiled genppc.obj */\n"]
	mask = SEF_KERNEL

	def emit(line: str) -> None:
		if mask & SEF_KERNEL:
			ks_lines.append(line)
		if mask & SEF_HAL:
			hal_lines.append(line)

	count = 0
	while offset + 144 <= len(blob):
		flags, equate, raw_name = struct.unpack_from("<QQ128s", blob, offset)
		offset += 144
		etype = flags & SEF_TYPE_MASK
		name = raw_name.split(b"\x00", 1)[0].decode("ascii", errors="replace")
		if etype == SEF_START:
			continue
		if etype == SEF_END:
			break
		if etype == SEF_SETMASK:
			mask |= int(equate)
		elif etype == SEF_CLRMASK:
			mask &= ~int(equate)
		elif etype == SEF_COMMENT:
			emit(f"\n//\n// {name}\n//\n\n")
		elif etype == SEF_STRING:
			emit(name)
		elif etype == SEF_EQUATE:
			val = equate & 0xFFFFFFFF
			emit(f"#define {name} 0x{val:x}\n")
			count += 1
		elif etype == SEF_EQUATE64:
			emit(f"#define {name} 0x{equate:x}\n")
			count += 1
		else:
			raise RuntimeError(f"Unsupported STRUC_ELEMENT type {etype:#x} for {name!r}")

	ksppc.write_text("".join(ks_lines))
	halppc.write_text("".join(hal_lines))
	print(f"[gen] ksppc.h & halppc.h generated ({count} equates)")
	return ksppc, halppc


def generate_syscalls() -> tuple[Path, Path, Path]:
	gen_srv_dir = GEN_DIR / "syscalls"
	gen_srv_dir.mkdir(parents=True, exist_ok=True)
	sysstubs = gen_srv_dir / "sysstubs.s"
	systable = gen_srv_dir / "systable.s"
	usrstubs = gen_srv_dir / "usrstubs.s"
	tab_path = SRC_DIR / "base/ntos/ke/services.tab"
	srv_stb = SRC_DIR / "base/ntos/ke/ppc/services.stb"
	tbl_stb = SRC_DIR / "base/ntos/ke/ppc/table.stb"
	if not is_stale([sysstubs, systable, usrstubs], [tab_path, srv_stb, tbl_stb]):
		return sysstubs, systable, usrstubs

	entries: list[tuple[str, int]] = []
	for line in tab_path.read_text(errors="replace").splitlines():
		line = line.strip()
		if not line or line.startswith("//") or line.startswith("#"):
			continue
		name, argc_s = [p.strip() for p in line.split(",", 1)]
		entries.append((name, int(argc_s)))

	stb_lines = srv_stb.read_text(errors="replace")
	tbl_raw = tbl_stb.read_text(errors="replace").splitlines(keepends=True)
	inreg = int(tbl_raw[0].split()[0])
	tbl_header = "".join(tbl_raw[1:])

	# Kernel Zw stubs
	ks = [stb_lines, "\n"]
	us = [stb_lines, "\n"]
	tb = [tbl_header, "\n"]
	arg_bytes: list[int] = []
	max_extra = 0

	for idx, (name, argc) in enumerate(entries):
		extra = max(0, argc - inreg)
		bias = 1 if extra > 0 else 0
		max_extra = max(max_extra, extra)
		arg_bytes.append(extra * 4)
		for step in range(1, 9):
			ks.append(f"SYSSTUBS_ENTRY{step}( {idx}, {name}, {extra} )\n")
			us.append(f"USRSTUBS_ENTRY{step}( {idx}, {name}, {extra} )\n")
		tb.append(f"TABLE_ENTRY( {name}, {bias}, {extra} )\n")

	ks.append("\nSTUBS_END\n")
	us.append("\nSTUBS_END\n")
	tb.append(f"\nTABLE_END( {len(entries) - 1} )\n\nARGTBL_BEGIN\n")
	while len(arg_bytes) % 8 != 0:
		arg_bytes.append(0)
	for i in range(0, len(arg_bytes), 8):
		row = ",".join(str(b) for b in arg_bytes[i : i + 8])
		tb.append(f"ARGTBL_ENTRY({row})\n")
	tb.append("\nARGTBL_END\n")

	sysstubs.write_text("".join(ks))
	usrstubs.write_text("".join(us))
	systable.write_text("".join(tb))
	print(f"[gen] syscalls generated: {len(entries)} services, max stack copy = {max_extra * 4} bytes")
	return sysstubs, systable, usrstubs


def generate_rtl_error_h() -> Path:
	err_dir = GEN_DIR / "rtl"
	err_dir.mkdir(parents=True, exist_ok=True)
	err_h = err_dir / "error.h"
	generr_c = SRC_DIR / "base/ntos/rtl/generr.c"
	if not is_stale([err_h], [generr_c]):
		return err_h

	generr_obj = err_dir / "generr.obj"
	cmd = [
		str(CLANG),
		*COMMON_C_FLAGS,
		*kernel_include_flags([SRC_DIR / "base/ntos/rtl", SRC_DIR / "base/ntos/ke"]),
		"-Wno-multichar",
		"-c",
		str(generr_c),
		"-o",
		str(generr_obj),
	]
	res = run(cmd, check=False)
	if res.returncode != 0:
		print(f"[gen] generr.c compile failed:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)

	blob = generr_obj.read_bytes()
	marker = struct.pack("<4I", 0x42656769, 0x6E206765, 0x6E657272, 0x2074626C)
	pos = blob.find(marker)
	if pos < 0:
		raise RuntimeError("generr CodePairs marker not found in generr.obj")

	pairs: list[tuple[int, int]] = []
	off = pos + 16
	while off + 8 <= len(blob):
		st, dos = struct.unpack_from("<II", blob, off)
		off += 8
		if st == 0xFFFFFFFF:
			break
		pairs.append((st, dos))
	pairs.sort(key=lambda p: p[0])

	runs: list[tuple[int, int, int]] = []
	status_words: list[int] = []
	i = 0
	n = len(pairs)
	while i < n:
		base = pairs[i][0]
		j = i + 1
		while j < n and pairs[j][0] == pairs[j - 1][0] + 1:
			j += 1
		length = j - i
		code_size = 2 if any((pairs[k][1] >> 16) != 0 for k in range(i, j)) else 1
		runs.append((base, length, code_size))
		for k in range(i, j):
			v = pairs[k][1]
			if code_size == 1:
				status_words.append(v & 0xFFFF)
			else:
				status_words.append(v & 0xFFFF)
				status_words.append((v >> 16) & 0xFFFF)
		i = j

	out = [
		"typedef struct _RUN_ENTRY {\n",
		"    ULONG BaseCode;\n",
		"    USHORT RunLength;\n",
		"    USHORT CodeSize;\n",
		"} RUN_ENTRY, *PRUN_ENTRY;\n\n",
		"CONST USHORT RtlpStatusTable[] = {\n",
	]
	for k in range(0, len(status_words), 8):
		chunk = ", ".join(f"0x{w:04x}" for w in status_words[k : k + 8])
		out.append(f"    {chunk},\n")
	out.append("    0x0};\n\nCONST RUN_ENTRY RtlpRunTable[] = {\n")
	for base, length, csize in runs:
		out.append(f"    {{0x{base:08x}, 0x{length:04x}, 0x{csize:04x}}},\n")
	out.append("    {0x0, 0x0, 0x0}};\n")
	err_h.write_text("".join(out))
	print(f"[gen] rtl/error.h generated ({len(pairs)} pairs, {len(runs)} runs)")
	return err_h


def generate_def() -> Path:
	def_dir = GEN_DIR / "def"
	def_dir.mkdir(parents=True, exist_ok=True)
	def_out = def_dir / "ntkrnlmp.def"
	ntoskrnl_src = SRC_DIR / "base/ntos/init/ntoskrnl.src"
	ppcdef_src = SRC_DIR / "base/ntos/init/ppcdef.src"
	if not is_stale([def_out], [ntoskrnl_src, ppcdef_src]):
		return def_out

	pp_in = def_dir / "ntkrnlmp.pp"
	pp_in.write_text(ntoskrnl_src.read_text(errors="replace") + "\n" + ppcdef_src.read_text(errors="replace") + "\n")
	res = run(
		[
			str(CLANG),
			"--target=powerpcle-pc-windows-msvc",
			"-E",
			"-P",
			"-x",
			"c",
			"-D_PPC_=1",
			"-DPPC=1",
			"-D_M_PPC=1",
			"-D_NTSYSTEM_",
			"-DDEVL=1",
			"-DWINNT=1",
			f"-I{SRC_DIR / 'base/ntos/inc'}",
			f"-I{SRC_DIR / 'public/sdk/inc'}",
			str(pp_in),
			"-o",
			str(def_out),
		],
		check=False,
	)
	if res.returncode != 0:
		print(f"[gen] DEF preprocess failed:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)
	# Strip stray trailing semicolons on export names (e.g. ntoskrnl.src:615 KeSetTimeUpdateNotifyRoutine;).
	cleaned_lines = []
	for line in def_out.read_text().splitlines():
		s = line.strip()
		if s.endswith(";") and not s.startswith(";"):
			line = line[: line.rfind(";")]
		cleaned_lines.append(line)
	def_out.write_text("\n".join(cleaned_lines) + "\n")
	exports = [l.strip() for l in cleaned_lines if l.strip() and not l.strip().startswith(("NAME", "VERSION", "DESCRIPTION", "EXPORTS", ";"))]
	print(f"[gen] ntkrnlmp.def generated ({len(exports)} export lines)")
	return def_out


def generate_res() -> Path:
	res_dir = GEN_DIR / "res"
	res_dir.mkdir(parents=True, exist_ok=True)
	res_out = res_dir / "ntoskrnl.res"
	rc_in = SRC_DIR / "base/ntos/init/ntoskrnl.rc"
	inputs = [
		rc_in,
		GEN_DIR / "bugcodes/bugcodes.rc",
		GEN_DIR / "bugcodes/MSG00001.bin",
		SRC_DIR / "public/sdk/inc/ntverp.h",
	]
	if not is_stale([res_out], inputs):
		return res_out

	res = run(
		[
			str(LLVM_RC),
			"/C",
			"1252",
			f"/I{GEN_DIR / 'bugcodes'}",
			f"/I{SRC_DIR / 'base/ntos/init'}",
			f"/I{SRC_DIR / 'base/ntos/inc'}",
			f"/I{SRC_DIR / 'public/sdk/inc'}",
			f"/I{SRC_DIR / 'public/sdk/inc/crt'}",
			f"/I{SRC_DIR / 'public/oak/inc'}",
			"/D_PPC_=1",
			"/DPPC=1",
			"/DWINNT=1",
			"/DKERNEL_NAME=ntkrnlmp.exe",
			"/U_WIN64",
			f"/FO{res_out}",
			str(rc_in),
		],
		check=False,
	)
	if res.returncode != 0:
		print(f"[gen] llvm-rc failed:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
		sys.exit(1)
	print(f"[gen] ntoskrnl.res compiled ({res_out.stat().st_size} B)")
	return res_out


def generate_all(layer_headers: list[Path]) -> None:
	generate_mc(SRC_DIR / "base/ntos/nls/bugcodes.mc", GEN_DIR / "bugcodes", "bugcodes")
	generate_mc(SRC_DIR / "drivers/nlsmsg/ntiologc.mc", GEN_DIR / "ntiologc", "ntiologc")
	ntiologc_alias = GEN_DIR / "ntiologc/NtIoLogc.h"
	if not ntiologc_alias.exists() and not ntiologc_alias.is_symlink():
		os.symlink("ntiologc.h", ntiologc_alias)
	generate_genppc(layer_headers)
	sysstubs, systable, usrstubs = generate_syscalls()
	generate_rtl_error_h()
	generate_def()
	generate_res()

	# Verify sysstubs.s, systable.s, and usrstubs.s assemble cleanly to PPC COFF.
	asm_dir = OBJ_DIR / "gen_verify"
	asm_dir.mkdir(parents=True, exist_ok=True)
	for sfile in (sysstubs, systable, usrstubs):
		obj = asm_dir / f"{sfile.stem}.obj"
		cmd = [str(CLANG), *COMMON_ASM_FLAGS, *kernel_include_flags([SRC_DIR / "base/ntos/ke/ppc"]), "-c", str(sfile), "-o", str(obj)]
		res = run(cmd, check=False)
		if res.returncode != 0:
			print(f"[gen] assemble FAILED for {sfile.name}:\n{res.stderr}", file=sys.stderr)
			sys.exit(1)
		print(f"[gen] assembled {sfile.name} -> {obj.name} ({obj.stat().st_size} B)")

	# Cross-check generated ksppc.h offsets directly against target C structs.
	check_c = """
#include "ki.h"
#include <stddef.h>
#define KSPPC_CHECK
#include "ksppc.h"
_Static_assert(TF_BASE == offsetof(KEXCEPTION_STACK_FRAME, TrapFrame), "TF_BASE");
_Static_assert(TF_BASE == 0x60, "TF_BASE == 0x60");
_Static_assert(EF_BASE == offsetof(KEXCEPTION_STACK_FRAME, ExceptionFrame), "EF_BASE");
_Static_assert(STACK_DELTA == sizeof(KEXCEPTION_STACK_FRAME), "STACK_DELTA");
_Static_assert(PcCurrentThread == offsetof(KPCR, CurrentThread), "PcCurrentThread");
_Static_assert(PcPrcb == offsetof(KPCR, Prcb), "PcPrcb");
_Static_assert(PbLockQueue == offsetof(KPRCB, LockQueue), "PbLockQueue");
_Static_assert(PbDpcStack == offsetof(KPRCB, DpcStack), "PbDpcStack");
_Static_assert(ThPreviousMode == offsetof(KTHREAD, PreviousMode), "ThPreviousMode");
_Static_assert(ThServiceTable == offsetof(KTHREAD, ServiceTable), "ThServiceTable");
_Static_assert(ThWin32Thread == offsetof(KTHREAD, Win32Thread), "ThWin32Thread");
_Static_assert(PrProcessPid == offsetof(KPROCESS, ProcessPid), "PrProcessPid");
_Static_assert(LpbExtension == offsetof(LOADER_PARAMETER_BLOCK, Extension), "LpbExtension");
_Static_assert(LpbPcrPage == offsetof(LOADER_PARAMETER_BLOCK, u.Ppc.PcrPage), "LpbPcrPage");
"""
	# Filter out kxppc.h include for C syntax check by writing a tiny helper or compiling a preprocessed check.
	ks_defines = "\n".join(l for l in (GEN_DIR / "inc/ksppc.h").read_text().splitlines() if l.startswith("#define "))
	full_check = '#include "ki.h"\n#include <stddef.h>\n' + ks_defines + "\n" + check_c.split('#include "ksppc.h"\n', 1)[1]
	res = subprocess.run(
		[str(CLANG), *COMMON_C_FLAGS, *kernel_include_flags([SRC_DIR / "base/ntos/ke"]), "-fsyntax-only", "-x", "c", "-"],
		input=full_check,
		text=True,
		capture_output=True,
	)
	if res.returncode != 0:
		print(f"[gen] ksppc.h cross-check FAILED:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)
	print("[gen] OK all 14 ksppc.h vs C offset cross-checks passed!")


def run_step1_probe() -> None:
	generate_mc(SRC_DIR / "base/ntos/nls/bugcodes.mc", GEN_DIR / "bugcodes", "bugcodes")
	generate_mc(SRC_DIR / "drivers/nlsmsg/ntiologc.mc", GEN_DIR / "ntiologc", "ntiologc")
	ntiologc_alias = GEN_DIR / "ntiologc/NtIoLogc.h"
	if not ntiologc_alias.exists() and not ntiologc_alias.is_symlink():
		os.symlink("ntiologc.h", ntiologc_alias)

	probe_dir = OBJ_DIR / "probe"
	probe_dir.mkdir(parents=True, exist_ok=True)

	targets = [
		("base/ntos/ke/eventobj.c", [SRC_DIR / "base/ntos/ke/ppc", SRC_DIR / "base/ntos/ke"], probe_dir / "eventobj.obj"),
		("base/ntos/mm/miglobal.c", [SRC_DIR / "base/ntos/mm/ppc", SRC_DIR / "base/ntos/mm", SRC_DIR / "base/ntos/ke"], probe_dir / "miglobal.obj"),
	]
	for src_rel, extra_inc, obj in targets:
		cmd = [str(CLANG), *COMMON_C_FLAGS, *kernel_include_flags(extra_inc), "-c", str(SRC_DIR / src_rel), "-o", str(obj)]
		res = run(cmd, check=False)
		if res.returncode != 0:
			print(f"[probe] FAILED {src_rel}:\n{res.stderr}", file=sys.stderr)
			sys.exit(1)
		magic = obj.read_bytes()[:2]
		if magic != b"\xf0\x01":
			raise RuntimeError(f"Expected PPC COFF magic 0x01f0 for {obj}, got {magic!r}")
		undef = run([str(LLVM_NM), "--undefined-only", str(obj)], check=True).stdout.splitlines()
		print(f"[probe] OK {src_rel} -> {obj.name} ({obj.stat().st_size} B, {len(undef)} undef syms)")

	# Layout assertions verifying pointer widths, KPCR/KPRCB/KEXCEPTION_STACK_FRAME/LOADER_PARAMETER_BLOCK.
	assert_src = """
#include "ki.h"
#include <stddef.h>
_Static_assert(sizeof(void *) == 4, "32-bit PPC");
_Static_assert(sizeof(PFN_NUMBER) == 4, "32-bit PFN_NUMBER");
_Static_assert(sizeof(CONTEXT) == 464, "CONTEXT size");
_Static_assert(offsetof(KEXCEPTION_STACK_FRAME, TrapFrame) == 0x60, "TF_BASE aligned for 17+ word syscalls");
_Static_assert((offsetof(KTRAP_FRAME, Fpr0) & 7) == 0, "Fpr0 8-byte aligned");
_Static_assert((offsetof(KEXCEPTION_FRAME, Fpr14) & 7) == 0, "Fpr14 8-byte aligned");
_Static_assert(offsetof(LOADER_PARAMETER_BLOCK, Extension) == 0x58, "LPB Extension");
_Static_assert(offsetof(LOADER_PARAMETER_BLOCK, u) == 0x5C, "LPB u.Ppc");
_Static_assert(sizeof(LOADER_PARAMETER_EXTENSION) == 64, "LPB Extension size");
_Static_assert(sizeof(KLDR_DATA_TABLE_ENTRY) == 76, "KLDR_DATA_TABLE_ENTRY size");
"""
	cmd = [str(CLANG), *COMMON_C_FLAGS, *kernel_include_flags([SRC_DIR / "base/ntos/ke"]), "-fsyntax-only", "-x", "c", "-"]
	res = subprocess.run(cmd, input=assert_src, text=True, capture_output=True)
	if res.returncode != 0:
		print(f"[probe] layout asserts FAILED:\n{res.stderr}", file=sys.stderr)
		sys.exit(1)
	print("[probe] OK all 10 PPC XP layout assertions passed!")


def compile_support_dll_objs(layer_headers: list[Path]) -> None:
	"""Recompile hal_mac99, bootvid, and kdcom objects whenever sources are newer."""
	mac_inc = Path("/home/lucy/Code/random-bs/maciNTosh/inc")
	ddk = stage_component(HARNESS_DIR, XP_ROOT, "driver-headers") / "public/ddk/inc"
	dll_flags = [
		*[f for f in COMMON_C_FLAGS if f != "-D_NTSYSTEM_"],
		"-D_NTHAL_",
		"-D_NTHALDLL_",
		f"-I{mac_inc}",
		*kernel_include_flags([
			HARNESS_DIR / "hal_mac99",
			ddk,
			HARNESS_DIR / "drivers/inc",
			SRC_DIR / "base/boot/bootvid",
			SRC_DIR / "base/hals/halx86/i386",
		]),
	]
	units: list[tuple[Path, Path]] = []
	for src in sorted((HARNESS_DIR / "hal_mac99").glob("*.c")):
		if src.stem == "drivesup":
			continue
		units.append((src, OBJ_DIR / "hal_mac99" / f"{src.stem}.obj"))
	units.append((HARNESS_DIR / "bootvid/bootvid.c", OBJ_DIR / "bootvid/bootvid.obj"))
	units.append((SRC_DIR / "base/boot/bootvid/bootdata.c", OBJ_DIR / "bootvid/bootdata.obj"))
	units.append((HARNESS_DIR / "kdcom/kdcom.c", OBJ_DIR / "kdcom/kdcom.obj"))

	for src, obj in units:
		obj.parent.mkdir(parents=True, exist_ok=True)
		if not is_stale([obj], [src, *ddk.glob("*.h"), *layer_headers]):
			continue
		print(f"[dll] CC {src.relative_to(HARNESS_DIR) if src.is_relative_to(HARNESS_DIR) else src.name}")
		res = subprocess.run([str(CLANG), *dll_flags, "-c", str(src), "-o", str(obj)], text=True, capture_output=True)
		if res.returncode != 0:
			print(res.stderr, file=sys.stderr)
			raise RuntimeError(f"Failed compiling {src}")


def link_kernel_and_dlls(layer_headers: list[Path]) -> int:
	compile_support_dll_objs(layer_headers)
	if not (LIB_DIR / "libcntpr.lib").exists():
		print("[link] run python3 -P crt/build_crt.py first", file=sys.stderr)
		return 1

	# Bootstrap the circular imports on a clean build. The DLLs need ntoskrnl.lib.
	for definition in ("hal_mac99/hal.def", "bootvid/bootvid.def", "kdcom/kdcom.def"):
		src = HARNESS_DIR / definition
		lib = LIB_DIR / f"{src.stem}.lib"
		if not lib.exists() or src.stat().st_mtime_ns > lib.stat().st_mtime_ns:
			print(f"[link] generating {lib.name} from {definition}")
			subprocess.run([str(LLVM_LIB), "/machine:ppc", f"/def:{src}", f"/out:{lib}"], check=True)

	ntos_libs = [str(LIB_DIR / lib_name) for _, lib_name in COMPONENTS]
	extra_libs = [
		str(LIB_DIR / "sdbapint.lib"),
		str(LIB_DIR / "lsakrnlp.lib"),
		str(LIB_DIR / "libcntpr.lib"),
		str(LIB_DIR / "hal.lib"),
		str(LIB_DIR / "bootvid.lib"),
		str(LIB_DIR / "kdcom.lib"),
	]
	kernel_out = OUT_DIR / "ntkrnlmp.exe"
	ntos_implib = LIB_DIR / "ntoskrnl.lib"
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0x80010000",
		"/align:0x40",
		"/entry:KiSystemStartup",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/merge:.rdata=.text",
		"/merge:PAGECONST=PAGE",
		"/merge:INITCONST=INIT",
		"/merge:INITDATA=INIT",
		"/merge:PAGELKCONST=PAGELK",
		"/merge:PAGEVRFY_CONST=PAGEVRFY",
		"/section:.text,erp",
		"/section:.data,rwp",
		"/section:.pdata,rp",
		"/section:INIT,erwd",
		f"/def:{GEN_DIR / 'def/ntkrnlmp.def'}",
		f"/implib:{ntos_implib}",
		f"/map:{OUT_DIR / 'ntkrnlmp.map'}",
		f"/out:{kernel_out}",
		str(GEN_DIR / "res/ntoskrnl.res"),
		*ntos_libs,
		*extra_libs,
	]
	print("[link] linking out/ntkrnlmp.exe...")
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout)
	if res.stderr:
		print(res.stderr, file=sys.stderr)
	if res.returncode != 0:
		return res.returncode
	print(f"[link] OK {kernel_out} ({kernel_out.stat().st_size:,} bytes)")

	# Link hal.dll, bootvid.dll, kdcom.dll against out/lib/ntoskrnl.lib
	hal_objs = [str(p) for p in sorted((OBJ_DIR / "hal_mac99").glob("*.obj")) if p.stem != "drivesup"]
	dll_specs = [
		("hal.dll", HARNESS_DIR / "hal_mac99/hal.def", "HalInitSystem", "0x80010000", hal_objs, [str(ntos_implib), str(LIB_DIR / "libcntpr.lib")]),
		("bootvid.dll", HARNESS_DIR / "bootvid/bootvid.def", "DriverEntry", "0x80010000", [str(OBJ_DIR / "bootvid/bootvid.obj"), str(OBJ_DIR / "bootvid/bootdata.obj")], [str(ntos_implib), str(LIB_DIR / "hal.lib"), str(LIB_DIR / "libcntpr.lib")]),
		("kdcom.dll", HARNESS_DIR / "kdcom/kdcom.def", "DriverEntry", "0x80010000", [str(OBJ_DIR / "kdcom/kdcom.obj")], [str(ntos_implib), str(LIB_DIR / "hal.lib"), str(LIB_DIR / "libcntpr.lib")]),
	]
	for name, def_path, entry, base, objs, libs in dll_specs:
		out_dll = OUT_DIR / name
		dcmd = [
			str(LLD_LINK),
			"/machine:ppc",
			"/nodefaultlib",
			"/dll",
			"/subsystem:native,5.01",
			"/version:5.01",
			f"/base:{base}",
			f"/entry:{entry}",
			"/dynamicbase:no",
			"/nxcompat:no",
			"/tsaware:no",
			f"/def:{def_path}",
			f"/out:{out_dll}",
			*objs,
			*libs,
		]
		print(f"[link] linking out/{name}...")
		dres = subprocess.run(dcmd, text=True, capture_output=True)
		if dres.stdout:
			print(dres.stdout)
		if dres.stderr:
			print(dres.stderr, file=sys.stderr)
		if dres.returncode != 0:
			return dres.returncode
		print(f"[link] OK {out_dll} ({out_dll.stat().st_size:,} bytes)")
	return 0


def main() -> int:
	parser = argparse.ArgumentParser(description="XP SP1 PowerPC kernel build harness")
	parser.add_argument("--clean", action="store_true", help="Rebuild out/src symlink forest")
	edit = parser.add_mutually_exclusive_group()
	edit.add_argument("--check-patches", action="store_true", help="Replay every patch series and check overlay collisions")
	edit.add_argument("--edit-patch", type=Path, metavar="FILE", help="Check out patch sources into out/edit/ for editing")
	edit.add_argument("--refresh-patch", type=Path, metavar="FILE", help="Regenerate a patch from out/edit/ and validate the series")
	parser.add_argument("--probe", action="store_true", help="Compile Step 1 probe files and layout asserts")
	parser.add_argument("--gen", action="store_true", help="Run all Step 2 generators and verify outputs")
	parser.add_argument("--build-libs", action="store_true", help="Generate build.ninja and compile all kernel libs")
	parser.add_argument("--link", action="store_true", help="Build all kernel libs and link ntkrnlmp.exe + hal/bootvid/kdcom")
	parser.add_argument("-k", type=int, default=1, help="Ninja keep-going limit (0 = unlimited)")
	parser.add_argument("targets", nargs="*", help="Ninja targets or extra XP-relative sources for --edit-patch")
	args = parser.parse_args()

	try:
		if args.edit_patch or args.refresh_patch:
			if args.clean or args.probe or args.gen or args.build_libs or args.link:
				parser.error("Run patch editing and building separately")
			patch = args.edit_patch or args.refresh_patch
			# Component edits can target @prepared headers produced by the kernel series.
			if patch.parent.name not in LAYERS:
				prepare_sources(HARNESS_DIR, XP_ROOT, SRC_DIR, XP_SYMLINK_SUBTREES, CASE_ALIASES)
			edit_patch(HARNESS_DIR, XP_ROOT, patch, args.targets, bool(args.refresh_patch))
			return 0
		layer_headers = prepare_sources(HARNESS_DIR, XP_ROOT, SRC_DIR, XP_SYMLINK_SUBTREES, CASE_ALIASES, args.clean)
		if args.check_patches:
			check_component_layers(HARNESS_DIR, XP_ROOT)
	except (OSError, RuntimeError) as exc:
		print(f"[prepare] {exc}", file=sys.stderr)
		return 1
	if args.probe:
		run_step1_probe()
	if args.gen or args.build_libs or args.link:
		generate_all(layer_headers)
	if args.build_libs or args.link:
		write_ninja(include_ppc=True)
		cmd = ["ninja", "-C", str(OUT_DIR), "-k", str(args.k), *args.targets]
		rc = subprocess.run(cmd).returncode
		if rc != 0:
			return rc
	if args.link:
		return link_kernel_and_dlls(layer_headers)
	return 0


if __name__ == "__main__":
	sys.exit(main())
