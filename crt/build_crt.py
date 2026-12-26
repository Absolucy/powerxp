#!/usr/bin/env python3
"""Standalone Clang/LLVM builder for Windows XP SP1 PowerPC kernel CRT (libcntpr.lib)."""

from __future__ import annotations

import argparse
import concurrent.futures
import os
import shutil
import subprocess
import sys
from pathlib import Path

CRT_DIR = Path(__file__).resolve().parent
BUILD_ROOT = CRT_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
OBJ_DIR = CRT_DIR / "obj"
OUT_LIB = OUT_DIR / "lib" / "libcntpr.lib"

NT5_CRTS = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT/base/crts")
CRTW32 = NT5_CRTS / "crtw32"
FPW32 = NT5_CRTS / "fpw32"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
LLVM_LIB = LLVM_BIN / "llvm-lib"

COMMON_C_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
	"-fno-builtin",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32",
	"-DWIN32_LEAN_AND_MEAN",
	"-DWINNT=1",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DPPC=1",
	"-D_PPC_=1",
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
	"-Wno-parentheses",
	"-Wno-pointer-sign",
	"-Wno-unsequenced",
	"-Wno-macro-redefined",
]

CRTW32_DEFINES = [
	"-D_NTSUBSET_",
	"-D_NTSYSTEM_",
	"-DNT_BUILD",
	"-D_CRTBLD",
	"-DWINHEAP",
	"-D_SYSCRT",
	"-D_MBCS",
	"-D_MB_MAP_DIRECT",
	"-D_KANJI",
]

FPW32_DEFINES = [
	"-D_NTSUBSET_=1",
	"-D_NTSYSTEM_=1",
	"-DNT_BUILD",
	"-D_CRTBLD",
	"-D_SYSCRT",
]

COMMON_ASM_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-D_NTSDK",
	"-DDEVL=1",
	"-D_NTSYSTEM_",
	"-D_NTSUBSET_",
	"-DNT_BUILD",
	"-D_CRTBLD",
	"-D_SYSCRT",
	"-D_WIN32",
	"-DWINNT=1",
	"-D_WIN32_WINNT=0x0501",
	"-DPPC=1",
	"-D_PPC_=1",
	"-fdollars-in-identifiers",
	"-x",
	"assembler-with-cpp",
]

KERNEL_INCLUDES = [
	GEN_DIR / "inc",
	SRC_DIR / "base/ntos/inc",
	SRC_DIR / "base/inc",
	SRC_DIR / "public/internal/base/inc",
	SRC_DIR / "public/sdk/inc",
	SRC_DIR / "public/oak/inc",
	SRC_DIR / "public/ddk/inc",
]

# Source lists mirror base/crts/libw32/lib/sources.nt (CRTLIBTYPE=NT -> libcntpr.lib)
CONVERT_SRCS = [
	"_ctype.c",
	"_fptostr.c",
	"_mbslen.c",
	"_wctype.c",
	"atof.c",
	"atox.c",
	"fcvt.c",
	"gcvt.c",
	"isctype.c",
	"iswctype.c",
	"mblen.c",
	"mbstowcs.c",
	"mbtowc.c",
	"strtod.c",
	"strtol.c",
	"strtoq.c",
	"swab.c",
	"tolower.c",
	"toupper.c",
	"towlower.c",
	"towupper.c",
	"wchtodig.c",
	"wcstod.c",
	"wcstol.c",
	"wcstoq.c",
	"wcstombs.c",
	"wctomb.c",
	"wtof.c",
	"wtox.c",
	"xtoa.c",
	"xtow.c",
]

HACK_SRCS = [
	"stubs.c",
]

HELPER_SRCS = [
	"empty.c",
]

MISC_SRCS = [
	"abs.c",
	"bsearch.c",
	"cmiscdat.c",
	"ctype.c",
	"div.c",
	"ldiv.c",
	"labs.c",
	"lcnvinit.c",
	"lconv.c",
	"lfind.c",
	"lsearch.c",
	"makepath.c",
	"nlsdata1.c",
	"nlsdata2.c",
	"nlsdata3.c",
	"qsort.c",
	"rand.c",
	"rotl.c",
	"rotr.c",
	"setlocal.c",
	"splitpat.c",
]

STARTUP_SRCS = [
	"crt0fp.c",
]

STDIO_SRCS = [
	"_filbuf.c",
	"_filwbuf.c",
	"_flsbuf.c",
	"_flswbuf.c",
	"_getbuf.c",
	"fgetwc.c",
	"fgetwchr.c",
	"fputwc.c",
	"fputwchr.c",
	"input.c",
	"output.c",
	"snprintf.c",
	"snscanf.c",
	"snwprint.c",
	"snwscanf.c",
	"sprintf.c",
	"sscanf.c",
	"swprintf.c",
	"swscanf.c",
	"ungetc.c",
	"vsnprint.c",
	"vsnwprnt.c",
	"vsprintf.c",
	"vswprint.c",
	"winput.c",
	"woutput.c",
]

STRING_SRCS = [
	# Common SOURCES
	"strcoll.c",
	"strdup.c",
	"stricoll.c",
	"strlwr.c",
	"strncoll.c",
	"strnicol.c",
	"strtok.c",
	"strupr.c",
	"strxfrm.c",
	"wcscat.c",
	"wcschr.c",
	"wcscmp.c",
	"wcscoll.c",
	"wcscspn.c",
	"wcsdup.c",
	"wcsicmp.c",
	"wcsicoll.c",
	"wcslen.c",
	"wcslwr.c",
	"wcsncat.c",
	"wcsncmp.c",
	"wcsncpy.c",
	"wcsnicmp.c",
	"wcsncoll.c",
	"wcsnicol.c",
	"wcsnset.c",
	"wcspbrk.c",
	"wcsrchr.c",
	"wcsrev.c",
	"wcsset.c",
	"wcsspn.c",
	"wcsstr.c",
	"wcstok.c",
	"wcsupr.c",
	"wcsxfrm.c",
	# Portable C memory/string routines (AMD64_SOURCES equivalent)
	"memccpy.c",
	"memchr.c",
	"memcmp.c",
	"memcpy.c",
	"memicmp.c",
	"memmove.c",
	"memset.c",
	"strcat.c",
	"strchr.c",
	"strcmp.c",
	"strcspn.c",
	"stricmp.c",
	"strlen.c",
	"strncat.c",
	"strncmp.c",
	"strncpy.c",
	"strnicmp.c",
	"strnset.c",
	"strpbrk.c",
	"strrchr.c",
	"strrev.c",
	"strset.c",
	"strspn.c",
	"strstr.c",
]

FP_TRAN_SRCS = [
	"asincos.c",
	"atan.c",
	"bessel.c",
	"ceil.c",
	"exp.c",
	"fabs.c",
	"floor.c",
	"fmod.c",
	"fpexcept.c",
	"frexp.c",
	"hypot.c",
	"ieeemisc.c",
	"ldexp.c",
	"log.c",
	"matherr.c",
	"modf.c",
	"pow.c",
	"powhlp.c",
	"sincos.c",
	"sincosh.c",
	"sqrt.c",
	"tan.c",
	"tanh.c",
	"util.c",
]

PPC_CRT_C_SRCS = [
	"i64div.c",
	"chandler.c",
]

PPC_FP_C_SRCS = [
	"fpctrl.c",
	"ieee.c",
	"frnd.c",
	"huge.c",
]

PPC_ASM_SRCS = [
	"setjmp.s",
	"setjmpex.s",
	"longjmp.s",
	"jmpuwind.s",
	"miscasm.s",
	"chkstk.s",
]


def inc_flags(dirs: list[Path]) -> list[str]:
	return [f"-I{d}" for d in dirs]


def stage_patched(src: Path, replacements: list[tuple[str, str]]) -> Path:
	"""Write a minimally Clang-adapted copy under crt/obj/patched/ without touching nt5src."""
	dst = OBJ_DIR / "patched" / src.parent.name / src.name
	text = src.read_text(errors="replace")
	for old, new in replacements:
		if old not in text:
			raise RuntimeError(f"Expected snippet not found in {src}: {old!r}")
		text = text.replace(old, new)
	dst.parent.mkdir(parents=True, exist_ok=True)
	if not dst.exists() or dst.read_text(errors="replace") != text:
		dst.write_text(text)
	return dst


PATCHED_FILES: dict[tuple[str, str], list[tuple[str, str]]] = {
	("stdio", "fgetwc.c"): [
		(
			"return *((wchar_t *)(stream->_ptr))++;",
			"{ wchar_t _wc = *(wchar_t *)stream->_ptr; stream->_ptr += sizeof(wchar_t); return _wc; }",
		),
	],
	("stdio", "fputwc.c"): [
		(
			"return (wint_t) (0xffff & (*((wchar_t *)(str->_ptr))++ = (wchar_t)ch));",
			"{ *(wchar_t *)str->_ptr = (wchar_t)ch; str->_ptr += sizeof(wchar_t); return (wint_t)(0xffff & ch); }",
		),
	],
	("misc", "makepath.c"): [
		("_TSCHAR", "char"),
	],
	("misc", "splitpat.c"): [
		("_TSCHAR", "char"),
	],
}

NO_MS_BUILTIN_FILES = {
	("misc", "rotl.c"),
	("misc", "rotr.c"),
}


def build_jobs() -> list[tuple[Path, Path, list[str]]]:
	jobs: list[tuple[Path, Path, list[str]]] = []

	crtw32_incs = [CRT_DIR / "inc", CRTW32 / "h"] + KERNEL_INCLUDES
	fpw32_incs = [CRT_DIR / "inc", FPW32 / "include", FPW32 / "inc", CRTW32 / "h"] + KERNEL_INCLUDES
	asm_incs = [GEN_DIR / "inc", SRC_DIR / "base/ntos/inc", SRC_DIR / "public/sdk/inc"]

	def add_crtw32(group: str, files: list[str], extra: list[str] | None = None) -> None:
		base_flags = COMMON_C_FLAGS + CRTW32_DEFINES + (extra or []) + inc_flags(crtw32_incs + [CRTW32 / group])
		for fname in files:
			src = CRTW32 / group / fname
			flags = base_flags
			if (group, fname) in PATCHED_FILES:
				src = stage_patched(src, PATCHED_FILES[(group, fname)])
			if (group, fname) in NO_MS_BUILTIN_FILES:
				flags = base_flags + ["-fno-ms-extensions", "-fno-ms-compatibility", "-D__int64=long long"]
			obj = OBJ_DIR / group / f"{Path(fname).stem}.obj"
			jobs.append((src, obj, flags))

	add_crtw32("convert", CONVERT_SRCS)
	add_crtw32("hack", HACK_SRCS)
	add_crtw32("helper", HELPER_SRCS)
	add_crtw32("misc", MISC_SRCS)
	add_crtw32("startup", STARTUP_SRCS)
	add_crtw32("stdio", STDIO_SRCS)
	add_crtw32("string", STRING_SRCS, ["-DLIBCNTPR"])

	fp_flags = COMMON_C_FLAGS + FPW32_DEFINES + inc_flags(fpw32_incs)
	for fname in FP_TRAN_SRCS:
		src = FPW32 / "tran" / fname
		obj = OBJ_DIR / "fp_tran" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, fp_flags))

	ppc_crt_flags = COMMON_C_FLAGS + CRTW32_DEFINES + inc_flags(crtw32_incs)
	for fname in PPC_CRT_C_SRCS:
		src = CRT_DIR / "ppc" / fname
		obj = OBJ_DIR / "ppc" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, ppc_crt_flags))

	for fname in PPC_FP_C_SRCS:
		src = CRT_DIR / "ppc" / fname
		obj = OBJ_DIR / "ppc" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, fp_flags))

	asm_flags = COMMON_ASM_FLAGS + inc_flags(asm_incs)
	for fname in PPC_ASM_SRCS:
		src = CRT_DIR / "ppc" / fname
		obj = OBJ_DIR / "ppc" / f"{Path(fname).stem}.obj"
		jobs.append((src, obj, asm_flags))

	return jobs


def compile_one(job: tuple[Path, Path, list[str]]) -> tuple[Path, Path, int, str]:
	src, obj, flags = job
	obj.parent.mkdir(parents=True, exist_ok=True)
	cmd = [str(CLANG), *flags, "-c", str(src), "-o", str(obj)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	output = (res.stdout + res.stderr).strip()
	return src, obj, res.returncode, output


def main() -> int:
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC kernel CRT (libcntpr.lib)")
	parser.add_argument("--clean", action="store_true", help="Remove crt/obj and out/lib/libcntpr.lib before building")
	parser.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4, help="Parallel compile jobs")
	args = parser.parse_args()

	if args.clean:
		if OBJ_DIR.exists():
			shutil.rmtree(OBJ_DIR)
		if OUT_LIB.exists():
			OUT_LIB.unlink()

	jobs = build_jobs()
	print(f"[crt] compiling {len(jobs)} source files with {args.jobs} workers...")

	failures: list[tuple[Path, str]] = []
	objs: list[Path] = []
	with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
		for src, obj, rc, output in pool.map(compile_one, jobs):
			if rc != 0:
				failures.append((src, output))
			else:
				objs.append(obj)

	if failures:
		print(f"[crt] FAILED: {len(failures)}/{len(jobs)} files failed to compile:", file=sys.stderr)
		for src, out in failures:
			print(f"\n--- {src} ---\n{out}", file=sys.stderr)
		return 1

	OUT_LIB.parent.mkdir(parents=True, exist_ok=True)
	if OUT_LIB.exists():
		OUT_LIB.unlink()

	rsp = OBJ_DIR / "libcntpr.rsp"
	rsp.write_text("\n".join(str(o) for o in objs) + "\n")

	print(f"[crt] archiving {len(objs)} object files -> {OUT_LIB}")
	res = subprocess.run(
		[str(LLVM_LIB), f"/out:{OUT_LIB}", "/machine:ppc", f"@{rsp}"],
		text=True,
		capture_output=True,
	)
	if res.returncode != 0:
		print(f"[crt] llvm-lib FAILED:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
		return 1

	size = OUT_LIB.stat().st_size
	print(f"[crt] OK: {OUT_LIB} ({size:,} bytes, {len(objs)} objects)")
	return 0


if __name__ == "__main__":
	sys.exit(main())
