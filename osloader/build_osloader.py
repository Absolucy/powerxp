#!/usr/bin/env python3
"""Repeatable Clang/LLVM + Ninja build script for XP SP1 PowerPC osloader.exe."""

from __future__ import annotations

import argparse
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import stage_component

OSLOADER_DIR = Path(__file__).resolve().parent
HARNESS_DIR = OSLOADER_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_KERNEL_DIR = OUT_DIR / "gen"
KERNEL_LIB_DIR = OUT_DIR / "lib"

INC_DIR = OSLOADER_DIR / "inc"
PPC_DIR = OSLOADER_DIR / "ppc"
GEN_DIR = OSLOADER_DIR / "gen"
OBJ_DIR = OSLOADER_DIR / "obj"
LIB_DIR = OSLOADER_DIR / "lib"

COMMON_C_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
	"-fno-builtin",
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
	"-D_WANT_MACHINE_IDENTIFICATION",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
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
	return any(p.exists() and p.stat().st_mtime > oldest_out for p in inputs)


def patch_empty_mc_bodies(mc_path: Path, out_path: Path) -> None:
	raw = mc_path.read_bytes().replace(b"\r\n", b"\n")
	lines = raw.splitlines(keepends=True)
	fixed: list[bytes] = []
	prev_lang = False
	for line in lines:
		stripped = line.strip()
		low = stripped.lower()
		if low.startswith(b"messageid="):
			line = b"MessageId=" + line[len(b"messageid=") :]
		if prev_lang and stripped == b".":
			fixed.append(b" \n")
		fixed.append(line)
		prev_lang = b"language=" in low
	out_path.write_bytes(b"".join(fixed))


def generate_msg_and_res() -> tuple[Path, Path]:
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	msg_src = SRC_DIR / "base/boot/bldr/msg.usa"
	msg_mc = GEN_DIR / "msg.mc"
	msg_h = GEN_DIR / "msg.h"
	msg_rc = GEN_DIR / "msg.rc"
	msg_bin = GEN_DIR / "MSG00001.bin"
	res_out = GEN_DIR / "osloader.res"

	if is_stale([msg_h, msg_rc, msg_bin], [msg_src]):
		patch_empty_mc_bodies(msg_src, msg_mc)
		res = run(
			["x86_64-w64-mingw32-windmc", "-a", "-A", "-h", str(GEN_DIR), "-r", str(GEN_DIR), str(msg_mc)],
			check=False,
		)
		if res.returncode != 0:
			print(f"[gen] windmc failed:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
			sys.exit(1)
		print(f"[gen] msg.h + msg.rc + MSG00001.bin generated ({msg_bin.stat().st_size} B)")

	rc_in = SRC_DIR / "base/boot/bldr/osloader.rc"
	if is_stale([res_out], [rc_in, msg_rc, msg_bin, SRC_DIR / "public/sdk/inc/ntverp.h"]):
		res = run(
			[
				str(LLVM_RC),
				"/C",
				"1252",
				f"/I{GEN_DIR}",
				f"/I{SRC_DIR / 'base/boot/bldr'}",
				f"/I{SRC_DIR / 'base/boot/inc'}",
				f"/I{SRC_DIR / 'base/ntos/inc'}",
				f"/I{SRC_DIR / 'public/sdk/inc'}",
				f"/I{SRC_DIR / 'public/sdk/inc/crt'}",
				f"/I{SRC_DIR / 'public/oak/inc'}",
				"/D_PPC_=1",
				"/DPPC=1",
				"/DWINNT=1",
				"/U_WIN64",
				f"/FO{res_out}",
				str(rc_in),
			],
			check=False,
		)
		if res.returncode != 0:
			print(f"[gen] llvm-rc failed:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
			sys.exit(1)
		print(f"[gen] osloader.res compiled ({res_out.stat().st_size} B)")

	return msg_h, res_out


def include_flags(extra: list[Path] | None = None) -> list[str]:
	dirs = [
		INC_DIR,
		GEN_DIR,
		GEN_KERNEL_DIR / "inc",
		GEN_KERNEL_DIR / "bugcodes",
		GEN_KERNEL_DIR / "ntiologc",
		*(extra or []),
		SRC_DIR / "base/boot/inc",
		SRC_DIR / "base/boot/lib",
		SRC_DIR / "base/boot/bldr",
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/ntos/config",
		SRC_DIR / "base/ntos/ke",
		SRC_DIR / "base/inc",
		SRC_DIR / "base/fs/fastfat",
		XP_ROOT / "base/fs/cdfs",
		XP_ROOT / "base/fs/ntfs",
		XP_ROOT / "base/fs/udfs",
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


def ninja_esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def ninja_flags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_ninja(boot: Path) -> tuple[Path, list[Path]]:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

	bldr_dir = SRC_DIR / "base/boot/bldr"
	boot_lib_dir = SRC_DIR / "base/boot/lib"
	cfg_dir = SRC_DIR / "base/ntos/config"
	rtl_dir = SRC_DIR / "base/ntos/rtl"

	groups: list[tuple[str, str, list[Path], list[str], list[Path]]] = [
		(
			"bldr",
			"bldr.lib",
			[
				boot / "bldr/osloader.c",
				bldr_dir / "dcmpstub.c",
				bldr_dir / "regboot.c",
				boot / "bldr/advboot.c",
				bldr_dir / "bootstat.c",
			],
			[],
			[bldr_dir],
		),
		(
			"boot",
			"boot.lib",
			[
				boot_lib_dir / "arcdisk.c",
				boot / "lib/blmemory.c",
				boot_lib_dir / "blbind.c",
				boot_lib_dir / "blconfig.c",
				boot_lib_dir / "blgpt.c",
				boot / "lib/blio.c",
				boot / "lib/blload.c",
				boot / "lib/blres.c",
				boot_lib_dir / "debug.c",
				boot_lib_dir / "fatboot.c",
				boot_lib_dir / "ntfsboot.c",
				boot_lib_dir / "cdfsboot.c",
				boot_lib_dir / "udfsboot.c",
				boot_lib_dir / "nlsboot.c",
				boot_lib_dir / "parseini.c",
				boot / "lib/peldr.c",
				boot_lib_dir / "bllog.c",
				boot_lib_dir / "blmisc.c",
				boot / "lib/blcache.c",
				boot_lib_dir / "blrange.c",
				boot / "lib/ramdisk.c",
				PPC_DIR / "ntsetup.c",
				PPC_DIR / "stubs.c",
				PPC_DIR / "zstd_ramdisk.c",
				PPC_DIR / "query.s",
				PPC_DIR / "xxchkstk.s",
			],
			[],
			[boot_lib_dir, boot / "lib", PPC_DIR],
		),
		(
			"zstd",
			"zstd.lib",
			[
				PPC_DIR / "zstd_core.c",
			],
			["-std=gnu99", "-fbuiltin", "-O3", "-Wno-unused-function", "-Wno-unused-variable"],
			[],
		),
		(
			"bconfig",
			"bconfig.lib",
			[
				cfg_dir / f
				for f in (
					"cmboot.c",
					"cmchek.c",
					"cmdat.c",
					"cmdat2.c",
					"cmindex.c",
					"cmname.c",
					"cmvalue.c",
					"cmtree.c",
					"hivecell.c",
					"hivechek.c",
					"hiveinit.c",
					"hivesum.c",
					"hivemap.c",
				)
			],
			["-D_CM_LDR_"],
			[cfg_dir, SRC_DIR / "base/ntos/mm"],
		),
		(
			"bldrrtl",
			"bldrrtl.lib",
			[
				rtl_dir / f
				for f in (
					"assert.c",
					"bitmap.c",
					"cnvint.c",
					"debug.c",
					"imagedir.c",
					"checksum.c",
					"compress.c",
					"ldrreloc.c",
					"lznt1.c",
					"time.c",
					"nlsxlat.c",
					"xdecode.c",
					"sertl.c",
					"ppc/byteswap.c",
					"ppc/miscc.c",
					"ppc/debugstb.s",
					"ppc/largeint.s",
					"ppc/movemem.s",
				)
			]
			+ [SRC_DIR / "base/ntos/ke/config.c"],
			["-DBLDR_KERNEL_RUNTIME=1"],
			[GEN_KERNEL_DIR / "rtl", rtl_dir / "ppc", rtl_dir],
		),
	]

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

	libs_out: list[Path] = []
	for tag, lib_name, srcs, extra_defs, extra_incs in groups:
		cflags = extra_defs + include_flags(extra_incs)
		lines.append(f"cflags_{tag} = {ninja_flags(cflags)}")
		objs: list[str] = []
		for src in srcs:
			stem = f"ppc_{src.stem}" if src.parent.name == "ppc" else src.stem
			obj_path = OBJ_DIR / tag / f"{stem}.obj"
			obj_path.parent.mkdir(parents=True, exist_ok=True)
			obj_rel = str(obj_path.relative_to(OSLOADER_DIR))
			objs.append(obj_rel)
			rule = "as" if src.suffix.lower() == ".s" else "cc"
			lines.append(f"build {ninja_esc(obj_rel)}: {rule} {ninja_esc(str(src))}")
			lines.append(f"  extra_flags = $cflags_{tag}")
		lib_path = LIB_DIR / lib_name
		libs_out.append(lib_path)
		lib_rel = str(lib_path.relative_to(OSLOADER_DIR))
		lines.append(f"build {ninja_esc(lib_rel)}: lib {' '.join(ninja_esc(o) for o in objs)}")
		lines.append(f"build {tag}: phony {ninja_esc(lib_rel)}")
		lines.append("")

	all_rels = " ".join(ninja_esc(str(p.relative_to(OSLOADER_DIR))) for p in libs_out)
	lines.append(f"build libs: phony {all_rels}")
	lines.append("default libs")

	ninja_path = OSLOADER_DIR / "build.ninja"
	ninja_path.write_text("\n".join(lines) + "\n")
	return ninja_path, libs_out


def verify_pe(exe_path: Path) -> None:
	run([str(LLVM_READOBJ), "--file-headers", "--sections", str(exe_path)], check=True)

	# Parse DOS/PE headers directly to verify arcunin loader invariants and BlOsLoader descriptor.
	blob = exe_path.read_bytes()
	if blob[:2] != b"MZ":
		raise RuntimeError("Missing MZ signature")
	pe_off = struct.unpack_from("<I", blob, 0x3C)[0]
	if blob[pe_off : pe_off + 4] != b"PE\0\0":
		raise RuntimeError("Missing PE signature")

	machine, num_sections, _, _, _, opt_size, _ = struct.unpack_from("<HHIIIHH", blob, pe_off + 4)
	opt_off = pe_off + 24
	entry_rva = struct.unpack_from("<I", blob, opt_off + 16)[0]
	image_base = struct.unpack_from("<I", blob, opt_off + 28)[0]
	size_of_image = struct.unpack_from("<I", blob, opt_off + 56)[0]
	size_of_headers = struct.unpack_from("<I", blob, opt_off + 60)[0]
	import_rva, import_size = struct.unpack_from("<II", blob, opt_off + 96 + 8)
	rsrc_rva, rsrc_size = struct.unpack_from("<II", blob, opt_off + 96 + 16)

	if machine != 0x01F0:
		raise RuntimeError(f"Expected PPC machine 0x01F0, got {machine:#x}")
	if image_base != 0x80600000:
		raise RuntimeError(f"Expected ImageBase 0x80600000, got {image_base:#x}")
	if size_of_headers > 1024:
		raise RuntimeError(f"SizeOfHeaders {size_of_headers} exceeds arcunin 1024-byte header read")
	if import_size != 0:
		raise RuntimeError(f"Expected zero external imports, got ImportTableSize={import_size:#x}")
	if rsrc_size == 0:
		raise RuntimeError("Missing .rsrc message table section")

	# Locate entry descriptor in its section and verify {code_ptr, toc_ptr}.
	sec_off = opt_off + opt_size
	entry_sec_name = None
	code_ptr = toc_ptr = 0
	for i in range(num_sections):
		s_off = sec_off + i * 40
		name = blob[s_off : s_off + 8].split(b"\0", 1)[0].decode("ascii", errors="replace")
		vsize, vrva, rsize, rptr = struct.unpack_from("<IIII", blob, s_off + 8)
		if vrva <= entry_rva < vrva + max(vsize, rsize):
			entry_sec_name = name
			file_off = rptr + (entry_rva - vrva)
			code_ptr, toc_ptr = struct.unpack_from("<II", blob, file_off)
			break

	if entry_sec_name is None:
		raise RuntimeError(f"AddressOfEntryPoint {entry_rva:#x} does not fall in any section")
	if not (image_base <= code_ptr < image_base + size_of_image):
		raise RuntimeError(f"Invalid entry code_ptr {code_ptr:#x}")
	if not (image_base <= toc_ptr < image_base + size_of_image):
		raise RuntimeError(f"Invalid entry toc_ptr {toc_ptr:#x}")

	print(
		f"[verify] OK {exe_path} ({len(blob):,} B): machine=0x{machine:04X} base=0x{image_base:08X} "
		f"hdrs={size_of_headers} B sections={num_sections} imports=0 rsrc=0x{rsrc_rva:X}({rsrc_size} B)"
	)
	print(
		f"[verify] BlOsLoader descriptor at RVA 0x{entry_rva:X} ({entry_sec_name}): "
		f"code=0x{code_ptr:08X} toc=0x{toc_ptr:08X}"
	)


def link_osloader(libs: list[Path], res_path: Path) -> Path:
	crt_lib = KERNEL_LIB_DIR / "libcntpr.lib"
	if not crt_lib.exists():
		raise RuntimeError(f"Missing {crt_lib}; build kernel libs first")

	out_exe = OUT_DIR / "osloader.exe"
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0x80600000",
		"/filealign:0x200",
		"/fixed",
		"/entry:BlOsLoader",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/opt:ref",
		"/opt:noicf",
		f"/out:{out_exe}",
		str(res_path),
		*[str(lib) for lib in libs],
		str(crt_lib),
	]
	print("[link] linking out/osloader.exe...")
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout)
	if res.stderr:
		print(res.stderr, file=sys.stderr)
	if res.returncode != 0:
		sys.exit(res.returncode)
	print(f"[link] OK {out_exe} ({out_exe.stat().st_size:,} bytes)")
	return out_exe


def main() -> int:
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC osloader.exe")
	parser.add_argument("--clean", action="store_true", help="Clean osloader/obj, lib, gen")
	parser.add_argument("-k", type=int, default=0, help="Ninja keep-going limit (0 = unlimited)")
	args = parser.parse_args()

	if args.clean:
		for d in (OBJ_DIR, LIB_DIR, GEN_DIR):
			if d.exists():
				shutil.rmtree(d)

	boot = stage_component(HARNESS_DIR, XP_ROOT, "osloader") / "base/boot"
	_, res_path = generate_msg_and_res()
	_, libs = write_ninja(boot)

	rc = subprocess.run(["ninja", "-C", str(OSLOADER_DIR), "-k", str(args.k)]).returncode
	if rc != 0:
		return rc

	exe_path = link_osloader(libs, res_path)
	verify_pe(exe_path)
	return 0


if __name__ == "__main__":
	sys.exit(main())
