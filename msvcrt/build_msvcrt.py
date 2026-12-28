#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC user-mode CRT (msvcrt.dll + msvcrt.lib)."""

from __future__ import annotations

import argparse
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import prepare_sources, publish

MSVCRT_DIR = Path(__file__).resolve().parent
BUILD_ROOT = MSVCRT_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_PPC_DIR = BUILD_ROOT / "crt" / "ppc"
CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
LOCAL_INC_DIR = MSVCRT_DIR / "inc"
LOCAL_PPC_DIR = MSVCRT_DIR / "ppc"
OBJ_DIR = MSVCRT_DIR / "obj"
GEN_LOCAL_DIR = MSVCRT_DIR / "gen"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
NT5_CRTS = XP_ROOT / "base/crts"
CRTW32 = NT5_CRTS / "crtw32"
FPW32 = NT5_CRTS / "fpw32"
LANGAPI = NT5_CRTS / "langapi"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_DLL = OUT_DIR / "msvcrt.dll"
OUT_IMP_LIB = OBJ_DIR / "msvcrt_imp.lib"
OUT_LIB = LIB_DIR / "msvcrt.lib"

BASE_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32",
	"-DWIN32_LEAN_AND_MEAN",
	"-DNDEBUG",
	"-DWINNT=1",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-D_ThrowInfo=ThrowInfo",
	"-DDEVL=1",
	"-DFPO=1",
	"-DLITTLEENDIAN=1",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-DNT_BUILD",
	"-D_CRTBLD",
	"-DWINHEAP=1",
	"-D_SYSCRT",
	"-D_MT",
	"-D_MBCS",
	"-D_MB_MAP_DIRECT",
	"-D_KANJI",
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
	"-Wno-writable-strings",
	"-Wno-c++11-narrowing",
	"-Wno-reserved-user-defined-literal",
	"-Wno-microsoft-exception-spec",
	"-Wno-inconsistent-dllimport",
	"-Wno-dllimport-static-field-def",
	"-Wno-deprecated-declarations",
	"-Wno-switch",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = ["-fexceptions", "-fcxx-exceptions", "-frtti", "-fno-sized-deallocation"]

ASM_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-D_NTSDK",
	"-DDEVL=1",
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

USER_INCLUDES = [
	GEN_LOCAL_DIR / "inc",
	LOCAL_INC_DIR,
	CRT_INC_DIR,
	CRTW32 / "h",
	CRTW32 / "stdhpp",
	GEN_DIR / "inc",
	SRC_DIR / "base/ntos/inc",
	SRC_DIR / "base/inc",
	SRC_DIR / "public/internal/base/inc",
	SRC_DIR / "public/sdk/inc",
	SRC_DIR / "public/oak/inc",
]

FP_INCLUDES = [
	LOCAL_INC_DIR,
	CRT_INC_DIR,
	FPW32 / "include",
	FPW32 / "inc",
	CRTW32 / "h",
	GEN_DIR / "inc",
	SRC_DIR / "base/ntos/inc",
	SRC_DIR / "base/inc",
	SRC_DIR / "public/internal/base/inc",
	SRC_DIR / "public/sdk/inc",
	SRC_DIR / "public/oak/inc",
]

ASM_INCLUDES = [
	GEN_DIR / "inc",
	SRC_DIR / "base/ntos/inc",
	SRC_DIR / "public/sdk/inc",
]

# --- DLL sources (mirror base/crts/crtw32/*/dll/sources and fpw32/*/dll/sources) ---

DLL_GROUPS: dict[str, list[str]] = {
	"convert": [
		"_ctype.c", "_fptostr.c", "_mbslen.c", "_wctype.c", "atof.c", "atox.c",
		"fcvt.c", "gcvt.c", "isctype.c", "iswctype.c", "mblen.c", "mbstowcs.c",
		"mbtowc.c", "strtod.c", "strtol.c", "strtoq.c", "swab.c", "tolower.c",
		"toupper.c", "towlower.c", "towupper.c", "wchtodig.c", "wcstod.c",
		"wcstol.c", "wcstoq.c", "wcstombs.c", "wctomb.c", "wtof.c", "wtox.c",
		"xtoa.c", "xtow.c",
	],
	"direct": [
		"drivemap.c", "drivfree.c", "findfile.c", "findfi64.c", "findf64.c",
		"seterrm.c", "slbeep.c", "wfindfil.c", "wfndfi64.c", "wfndf64.c",
	],
	"dllstuff": [
		"crtlib.c",
	],
	"dos": [
		"access.c", "chmod.c", "chdir.c", "dosmap.c", "drive.c", "fullpath.c",
		"getcwd.c", "getpid.c", "mkdir.c", "mterrno.c", "rename.c", "rmdir.c",
		"stat.c", "stat64.c", "stati64.c", "unlink.c", "waccess.c", "wchdir.c",
		"wchmod.c", "wfullpat.c", "wgetcwd.c", "wmkdir.c", "wrename.c",
		"wrmdir.c", "wstat.c", "wstat64.c", "wstati64.c", "wunlink.c",
	],
	"eh": [
		"ehvcccvb.cpp", "ehvccctr.cpp", "ehvecctr.cpp", "ehvecdtr.cpp",
		"ehveccvb.cpp", "hooks.cpp", "rtti.cpp", "stdexcpt.cpp", "throw.cpp",
		"typinfo.cpp", "typname.cpp", "unhandld.cpp", "user.cpp",
		"validate.cpp", "xundname.cpp", "frame.cpp",
	],
	"exec": [
		"cenvarg.c", "fileinfo.c", "dospawn.c", "execl.c", "execle.c",
		"execlp.c", "execlpe.c", "execv.c", "execve.c", "execvp.c",
		"execvpe.c", "getproc.c", "loaddll.c", "spawnl.c", "spawnle.c",
		"spawnlp.c", "spawnlpe.c", "spawnv.c", "spawnve.c", "spawnvp.c",
		"spawnvpe.c", "system.c", "wait.c", "wcenvarg.c", "wdospawn.c",
		"wexecl.c", "wexecle.c", "wexeclp.c", "wexeclpe.c", "wexecv.c",
		"wexecve.c", "wexecvp.c", "wexecvpe.c", "wspawnl.c", "wspawnle.c",
		"wspawnlp.c", "wspwnlpe.c", "wspawnv.c", "wspawnve.c", "wspawnvp.c",
		"wspwnvpe.c", "wsystem.c",
	],
	"heap": [
		"align.c", "badalloc.cpp", "calloc.c", "delete.cpp", "delete2.cpp",
		"expand.c", "free.c", "handler.cpp", "heapadd.c", "heapchk.c",
		"heapinit.c", "heapmin.c", "heapused.c", "heapwalk.c", "hpabort.c",
		"malloc.c", "msize.c", "new.cpp", "new2.cpp", "new_mode.cpp",
		"oldnew.c", "_newmode.c", "realloc.c", "resetstk.c", "sbheap.c",
		"setnewh.cpp",
	],
	"helper": [
		"empty.c",
	],
	"lowio": [
		"cgets.c", "cgetws.c", "chsize.c", "close.c", "commit.c", "cputs.c",
		"creat.c", "dup.c", "dup2.c", "eof.c", "flength.c", "fleni64.c",
		"fstat.c", "fstat64.c", "fstati64.c", "getch.c", "getwch.c",
		"initcon.c", "ioinit.c", "isatty.c", "locking.c", "lseek.c",
		"lseeki64.c", "mktemp.c", "open.c", "osfinfo.c", "pipe.c", "putch.c",
		"putwch.c", "read.c", "setmode.c", "tell.c", "telli64.c", "txtmode.c",
		"wcreat.c", "wmktemp.c", "wopen.c", "write.c",
	],
	"mbstring": [
		"ismbalnm.c", "ismbalph.c", "ismbbyte.c", "ismbdgt.c", "ismbgrph.c",
		"ismbknj.c", "ismblgl.c", "ismblwr.c", "ismbprn.c", "ismbpunc.c",
		"ismbsle.c", "ismbspc.c", "ismbstr.c", "ismbupr.c", "mbbtype.c",
		"mbccpy.c", "mbclen.c", "mbclevel.c", "mbctype.c", "mbsbtype.c",
		"mbschr.c", "mbscmp.c", "mbscoll.c", "mbscspn.c", "mbsdec.c",
		"mbsicmp.c", "mbsicoll.c", "mbsinc.c", "mbslen.c", "mbslwr.c",
		"mbsnbcat.c", "mbsnbcmp.c", "mbsnbcnt.c", "mbsnbcol.c", "mbsnbcpy.c",
		"mbsnbicm.c", "mbsnbico.c", "mbsnbset.c", "mbsncat.c", "mbsnccnt.c",
		"mbsncmp.c", "mbsncoll.c", "mbsncpy.c", "mbsnextc.c", "mbsnicmp.c",
		"mbsnicol.c", "mbsninc.c", "mbsnset.c", "mbspbrk.c", "mbsrchr.c",
		"mbsrev.c", "mbsset.c", "mbsspn.c", "mbsspnp.c", "mbsstr.c",
		"mbstok.c", "mbsupr.c", "mbtohira.c", "mbtokata.c", "mbtolwr.c",
		"mbtoupr.c", "tojisjms.c", "tombbmbc.c",
	],
	"misc": [
		"a_cmp.c", "a_env.c", "a_loc.c", "a_map.c", "a_str.c", "abort.c",
		"abs.c", "assert.c", "aw_com.c", "bsearch.c", "charmax.c",
		"cmiscdat.c", "convrtcp.c", "crtmbox.c", "ctype.c", "div.c",
		"dbgheap.c", "dbghook.c", "dbgdel.cpp", "dbgnew.cpp", "dbgrpt.c",
		"errmode.c", "getenv.c", "getpath.c", "getqloc.c", "initcoll.c",
		"initcrit.c", "initctyp.c", "inithelp.c", "initmon.c", "initnum.c",
		"inittime.c", "labs.c", "lcnvinit.c", "lconv.c", "ldiv.c", "lfind.c",
		"lsearch.c", "makepath.c", "mbtowenv.c", "onexit.c", "nlsdata1.c",
		"nlsdata2.c", "nlsdata3.c", "perror.c", "purevirt.c", "putenv.c",
		"qsort.c", "rand.c", "rotl.c", "rotr.c", "searchen.c", "setenv.c",
		"setlocal.c", "splitpat.c", "_strerr.c", "strerror.c", "syserr.c",
		"umask.c", "w_cmp.c", "w_env.c", "w_loc.c", "w_map.c", "w_str.c",
		"_wcserr.c", "wcserror.c", "winsig.c", "winxfltr.c", "wgetenv.c",
		"wgetpath.c", "wmakepat.c", "wperror.c", "wputenv.c", "wsearche.c",
		"wsetenv.c", "wsetloca.c", "wsplitpa.c", "wrt2err.c", "wtombenv.c",
	],
	"startup": [
		"_setargv.c", "_wstargv.c", "crt0dat.c", "crt0fp.c", "crt0init.c",
		"crt0msg.c", "mlock.c", "stdargv.c", "stdenvp.c", "thread.c",
		"threadex.c", "tidtable.c", "wild.c", "wstdargv.c", "wstdenvp.c",
		"wwild.c",
	],
	"stdio": [
		"_filbuf.c", "_file.c", "_filwbuf.c", "_flsbuf.c", "_flswbuf.c",
		"_freebuf.c", "_getbuf.c", "_open.c", "_sftbuf.c", "_wopen.c",
		"clearerr.c", "closeall.c", "cprintf.c", "cscanf.c", "cwprintf.c",
		"cwscanf.c", "fclose.c", "fdopen.c", "feoferr.c", "fflush.c",
		"fgetc.c", "fgetchar.c", "fgetpos.c", "fgets.c", "fgetwc.c",
		"fgetwchr.c", "fgetws.c", "fileno.c", "fopen.c", "fprintf.c",
		"fputc.c", "fputchar.c", "fputs.c", "fputwc.c", "fputwchr.c",
		"fputws.c", "fread.c", "freopen.c", "fscanf.c", "fseek.c",
		"fseeki64.c", "fsetpos.c", "ftell.c", "ftelli64.c", "fwprintf.c",
		"fwrite.c", "fwscanf.c", "gets.c", "getw.c", "getws.c", "input.c",
		"ncommode.c", "output.c", "popen.c", "printf.c", "puts.c", "putw.c",
		"putws.c", "rewind.c", "rmtmp.c", "scanf.c", "setbuf.c", "setmaxf.c",
		"setvbuf.c", "snprintf.c", "snscanf.c", "snwprint.c", "snwscanf.c",
		"sprintf.c", "sscanf.c", "stream.c", "swprintf.c", "swscanf.c",
		"tempnam.c", "tmpfile.c", "ungetc.c", "ungetwc.c", "vfprintf.c",
		"vfwprint.c", "vprintf.c", "vsnprint.c", "vsnwprnt.c", "vsprintf.c",
		"vswprint.c", "vwprintf.c", "wfdopen.c", "wfopen.c", "wfreopen.c",
		"winput.c", "woutput.c", "wpopen.c", "wprintf.c", "wscanf.c",
		"wtempnam.c", "wtmpfile.c",
	],
	"string": [
		"strcoll.c", "strdup.c", "stricoll.c", "strlwr.c", "strncoll.c",
		"strnicol.c", "strtok.c", "strupr.c", "strxfrm.c", "wcscat.c",
		"wcschr.c", "wcscmp.c", "wcscoll.c", "wcscspn.c", "wcsdup.c",
		"wcsicmp.c", "wcsicoll.c", "wcslen.c", "wcslwr.c", "wcsncat.c",
		"wcsncmp.c", "wcsncpy.c", "wcsnicmp.c", "wcsncoll.c", "wcsnicol.c",
		"wcsnset.c", "wcspbrk.c", "wcsrchr.c", "wcsrev.c", "wcsset.c",
		"wcsspn.c", "wcsstr.c", "wcstok.c", "wcsupr.c", "wcsxfrm.c",
		"memccpy.c", "memchr.c", "memcmp.c", "memcpy.c", "memicmp.c",
		"memmove.c", "memset.c", "strcat.c", "strchr.c", "strcmp.c",
		"strcspn.c", "stricmp.c", "strlen.c", "strncat.c", "strncmp.c",
		"strncpy.c", "strnicmp.c", "strnset.c", "strpbrk.c", "strrchr.c",
		"strrev.c", "strset.c", "strspn.c", "strstr.c",
	],
	"time": [
		"asctime.c", "clock.c", "ctime.c", "days.c", "difftime.c",
		"dtoxtime.c", "ftime.c", "gmtime.c", "localtim.c", "mktime.c",
		"strftime.c", "strdate.c", "strtime.c", "systime.c", "time.c",
		"timeset.c", "tzset.c", "utime.c", "wcsftime.c", "wasctime.c",
		"wctime.c", "wstrdate.c", "wstrtime.c", "wutime.c",
		"ctime64.c", "dtoxtm64.c", "ftime64.c", "gmtime64.c", "loctim64.c",
		"mktime64.c", "time64.c", "utime64.c", "wctime64.c", "wutime64.c",
	],
}

FP_CONV_SRCS = [
	"cfin.c", "cfout.c", "constpow.c", "cvt.c", "fltinf.c", "fpinit.c",
	"intrncvt.c", "mantold.c", "strgtold.c", "tenpow.c", "x10fout.c",
]

FP_TRAN_SRCS = [
	"bessel.c", "fpexcept.c", "frexp.c", "ieeemisc.c", "matherr.c", "util.c",
	"asincos.c", "atan.c", "ceil.c", "exp.c", "fabs.c", "floor.c", "fmod.c",
	"hypot.c", "ldexp.c", "log.c", "modf.c", "pow.c", "powhlp.c", "sincos.c",
	"sincosh.c", "sqrt.c", "tan.c", "tanh.c",
]

# --- DLLLIB static objects merged into msvcrt.lib ---

DLLLIB_GROUPS: dict[str, tuple[list[str], list[str]]] = {
	"dllstuff": (
		[
			"atonexit.c", "cinitexe.c", "crtdll.c", "crtexe.c", "crtexew.c",
			"dll_argv.c", "dllargv.c", "merr.c", "ti_inst.cpp", "wcrtexe.c",
			"wcrtexew.c", "wdll_av.c", "wdllargv.c", "wildcard.c",
			"amd64/dllsupp.c",
		],
		[],
	),
	"eh": (
		[
			"ehvcccvb.cpp", "ehvccctr.cpp", "ehvecctr.cpp", "ehvecdtr.cpp",
			"ehveccvb.cpp",
		],
		[f"-I{LANGAPI / 'include'}", f"-I{LANGAPI / 'undname'}"],
	),
	"heap": (["_newmode.c"], []),
	"lowio": (["txtmode.c"], ["-DSPECIAL_CRTEXE"]),
	"misc": (["charmax.c"], ["-D_BUILD_DLL_LIB_=1"]),
	"startup": (["dllmain.c", "tlssup.c"], []),
	"stdio": (["ncommode.c"], ["-DSPECIAL_CRTEXE"]),
}

NO_MS_BUILTIN_FILES = {
	("misc", "rotl.c"),
	("misc", "rotr.c"),
}


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def generate_def(pre_src: Path, out_def: Path) -> None:
	"""Preprocess the PPC export list and remove comments and empty lines."""
	res = subprocess.run(
		[
			str(CLANG),
			"-E",
			"-P",
			"-x",
			"c",
			"-DLIBRARYNAME=msvcrt",
			"-D_M_PPC=1",
			"-DNT_BUILD=1",
			"-D_fpieee_flt=",
			str(pre_src),
		],
		text=True,
		capture_output=True,
		check=True,
	)

	# Strip ';' comments and empty lines cleanly
	out_lines = []
	for line in res.stdout.splitlines():
		s = line.strip()
		if not s or s.startswith(";"):
			continue
		out_lines.append(line)

	text = "\n".join(out_lines) + "\n"
	if not out_def.exists() or out_def.read_text() != text:
		out_def.write_text(text)


def main() -> int:
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC msvcrt.dll and msvcrt.lib")
	parser.add_argument("--clean", action="store_true")
	parser.add_argument("--regen-only", action="store_true")
	args = parser.parse_args()

	if args.clean:
		for p in (OBJ_DIR, GEN_LOCAL_DIR):
			if p.exists():
				shutil.rmtree(p)

	required = [LIB_DIR / "kernel32.lib", LIB_DIR / "ntdll.lib"]
	missing = [str(p) for p in required if not p.exists()]
	if missing:
		print(f"[msvcrt] missing prerequisites: {missing}", file=sys.stderr)
		return 1

	# _filwbuf.c includes "_filbuf.c" and must see its patched sibling.
	tree = OUT_DIR / "components/msvcrt"
	aliases = [("base/crts/crtw32/stdio/_filwbuf.c", str(CRTW32 / "stdio/_filwbuf.c"))]
	prepare_sources(BUILD_ROOT, XP_ROOT, tree, [], aliases, args.clean, layers=("crt", "msvcrt"))
	patched = tree / "base/crts/crtw32"
	for name in ("tchar.h", "ehassert.h"):
		publish(patched / "h" / name, GEN_LOCAL_DIR / "inc" / name)

	def_path = GEN_LOCAL_DIR / "msvcrt.def"
	generate_def(tree / "base/crts/libw32/msvcrt.src", def_path)

	ninja_lines = [
		"# Auto-generated by build_msvcrt.py",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"lib = {LLVM_LIB}",
		f"link = {LLD_LINK}",
		"",
		"rule cc",
		"  command = $cc $flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule cxx",
		"  command = $cxx $flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"",
		"rule asm",
		"  command = $cc $flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = ASM $out",
		"",
		"rule ar",
		"  command = rm -f $out && $lib /machine:ppc /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in_newline",
		"  description = LIB $out",
		"",
		"rule link_dll",
		"  command = $link $lflags @$rsp /out:$out",
		"  rspfile = $rsp",
		"  rspfile_content = $in_newline",
		"  description = LINK $out",
		"",
	]

	dll_objs: list[Path] = []
	dlllib_objs: list[Path] = []

	def add_compile(src: Path, obj: Path, flags: list[str], kind: str) -> None:
		obj.parent.mkdir(parents=True, exist_ok=True)
		ninja_lines.append(f"build {esc(str(obj))}: {kind} {esc(str(src))}")
		ninja_lines.append(f"  flags = {qflags(flags)}")

	inc_user_flags = [f"-I{d}" for d in USER_INCLUDES]
	inc_fp_flags = [f"-I{d}" for d in FP_INCLUDES]
	inc_asm_flags = [f"-I{d}" for d in ASM_INCLUDES]

	dll_defs = ["-DCRTDLL", "-D_CRTIMP="]
	dlllib_defs = ["-D_DLL", "-DCRTDLL"]

	# 1. crtw32 DLL objects
	for group, files in DLL_GROUPS.items():
		extra = []
		if group == "eh":
			extra = [f"-I{LANGAPI / 'include'}", f"-I{LANGAPI / 'undname'}", "-D_CRTIMP2="]
		elif group == "mbstring":
			extra = [f"-I{CRTW32 / 'string/i386'}"]
		elif group == "string":
			extra = [f"-I{CRTW32 / 'string'}"]
		elif group == "stdio":
			extra = [f"-I{patched / 'stdio'}"]
		extra.append(f"-I{CRTW32 / group}")

		for fname in files:
			src = patched / group / fname
			if not src.is_file():
				src = CRTW32 / group / fname
			is_cxx = fname.endswith(".cpp")
			cur_dll_defs = ["-DCRTDLL", "-D_CRTIMP=__declspec(dllexport)"] if (group == "eh" and fname == "stdexcpt.cpp") else dll_defs
			cxx_flags = [f for f in CXX_ONLY_FLAGS if f != "-frtti"] + ["-fno-rtti"] if (group == "eh" and fname == "typinfo.cpp") else CXX_ONLY_FLAGS
			flags = BASE_FLAGS + cur_dll_defs + (cxx_flags if is_cxx else C_ONLY_FLAGS) + inc_user_flags + extra
			if (group, fname) in NO_MS_BUILTIN_FILES:
				flags = flags + ["-fno-ms-extensions", "-fno-ms-compatibility", "-D__int64=long long"]
			obj = OBJ_DIR / "dll" / group / f"{Path(fname).stem}.obj"
			add_compile(src, obj, flags, "cxx" if is_cxx else "cc")
			dll_objs.append(obj)

	# 2. fpw32/conv and fpw32/tran DLL objects
	for fname in FP_CONV_SRCS:
		src = FPW32 / "conv" / fname
		flags = BASE_FLAGS + dll_defs + C_ONLY_FLAGS + inc_fp_flags + [f"-I{FPW32 / 'conv'}"]
		obj = OBJ_DIR / "dll" / "fp_conv" / f"{Path(fname).stem}.obj"
		add_compile(src, obj, flags, "cc")
		dll_objs.append(obj)

	for fname in FP_TRAN_SRCS:
		src = FPW32 / "tran" / fname
		flags = BASE_FLAGS + dll_defs + C_ONLY_FLAGS + inc_fp_flags + [f"-I{FPW32 / 'tran'}"]
		obj = OBJ_DIR / "dll" / "fp_tran" / f"{Path(fname).stem}.obj"
		add_compile(src, obj, flags, "cc")
		dll_objs.append(obj)

	# 3. PowerPC arch-specific DLL objects (reusing crt/ppc + new msvcrt/ppc C++ EH)
	for fname in ("i64div.c", "chandler.c"):
		src = CRT_PPC_DIR / fname
		flags = BASE_FLAGS + dll_defs + C_ONLY_FLAGS + inc_user_flags
		obj = OBJ_DIR / "dll" / "ppc" / f"{Path(fname).stem}.obj"
		add_compile(src, obj, flags, "cc")
		dll_objs.append(obj)

	for fname in ("fpctrl.c", "ieee.c", "frnd.c", "huge.c"):
		src = CRT_PPC_DIR / fname
		flags = BASE_FLAGS + dll_defs + C_ONLY_FLAGS + inc_fp_flags
		obj = OBJ_DIR / "dll" / "ppc" / f"{Path(fname).stem}.obj"
		add_compile(src, obj, flags, "cc")
		dll_objs.append(obj)

	for fname in ("setjmp.s", "longjmp.s", "jmpuwind.s", "miscasm.s", "chkstk.s"):
		src = CRT_PPC_DIR / fname
		flags = ASM_FLAGS + inc_asm_flags
		obj = OBJ_DIR / "dll" / "ppc" / f"{Path(fname).stem}.obj"
		add_compile(src, obj, flags, "asm")
		dll_objs.append(obj)

	setjmpex_obj = OBJ_DIR / "dll" / "ppc" / "setjmpex.obj"
	add_compile(LOCAL_PPC_DIR / "setjmpex.s", setjmpex_obj, ASM_FLAGS + inc_asm_flags, "asm")
	dll_objs.append(setjmpex_obj)

	eh_ppc_flags = (
		BASE_FLAGS + dll_defs + CXX_ONLY_FLAGS + inc_user_flags
		+ [f"-I{LANGAPI / 'include'}", f"-I{LANGAPI / 'undname'}", f"-I{CRTW32 / 'eh'}"]
	)
	for fname in ("ehstate.cpp", "trnsctrl.cpp"):
		src = LOCAL_PPC_DIR / fname
		obj = OBJ_DIR / "dll" / "ppc" / f"{Path(fname).stem}.obj"
		add_compile(src, obj, eh_ppc_flags, "cxx")
		dll_objs.append(obj)

	handlers_obj = OBJ_DIR / "dll" / "ppc" / "handlers.obj"
	add_compile(LOCAL_PPC_DIR / "handlers.s", handlers_obj, ASM_FLAGS + inc_asm_flags, "asm")
	dll_objs.append(handlers_obj)

	# 4. DLLLIB objects (statically merged into msvcrt.lib for client EXEs/DLLs)
	for group, (files, extra) in DLLLIB_GROUPS.items():
		for fname in files:
			src = CRTW32 / group / fname
			is_cxx = fname.endswith(".cpp")
			cxx_flags = [f for f in CXX_ONLY_FLAGS if f != "-frtti"] + ["-fno-rtti"] if fname == "ti_inst.cpp" else CXX_ONLY_FLAGS
			flags = (
				BASE_FLAGS + dlllib_defs + (cxx_flags if is_cxx else C_ONLY_FLAGS)
				+ inc_user_flags + [f"-I{CRTW32 / group}"] + extra
			)
			obj = OBJ_DIR / "dlllib" / group / f"{Path(fname).stem}.obj"
			add_compile(src, obj, flags, "cxx" if is_cxx else "cc")
			dlllib_objs.append(obj)

	# Include PPC runtime helpers (_chkstk, 64-bit div/rem) in msvcrt.lib too
	for fname in ("chkstk.s", "miscasm.s"):
		obj = OBJ_DIR / "dlllib" / "ppc" / f"{Path(fname).stem}.obj"
		add_compile(CRT_PPC_DIR / fname, obj, ASM_FLAGS + inc_asm_flags, "asm")
		dlllib_objs.append(obj)
	i64_lib_obj = OBJ_DIR / "dlllib" / "ppc" / "i64div.obj"
	add_compile(CRT_PPC_DIR / "i64div.c", i64_lib_obj, BASE_FLAGS + dlllib_defs + C_ONLY_FLAGS + inc_user_flags, "cc")
	dlllib_objs.append(i64_lib_obj)

	# 5. Archive DLL objects into intermediate static lib to keep link fast & clean, then link msvcrt.dll
	dll_ar = OBJ_DIR / "msvcrt_objs.lib"
	ninja_lines.append(f"build {esc(str(dll_ar))}: ar " + " ".join(esc(str(o)) for o in dll_objs))

	lflags = [
		"/machine:ppc",
		"/dll",
		"/nodefaultlib",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/base:0x77b00000",
		"/entry:_CRTDLL_INIT",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{def_path}",
		f"/implib:{OUT_IMP_LIB}",
		f"/map:{OUT_DIR / 'msvcrt.map'}",
		"/ignore:4006",
		"/ignore:4102",
	]
	link_inputs = [dll_ar, LIB_DIR / "kernel32.lib", LIB_DIR / "ntdll.lib"]
	ninja_lines.append(
		f"build {esc(str(OUT_DLL))} | {esc(str(OUT_IMP_LIB))}: link_dll "
		+ " ".join(esc(str(p)) for p in link_inputs)
		+ f" | {esc(str(def_path))}"
	)
	ninja_lines.append(f"  lflags = {qflags(lflags)}")
	ninja_lines.append(f"  rsp = {esc(str(OBJ_DIR / 'msvcrt.link.rsp'))}")

	# 6. Merge DLLLIB objects + import lib -> out/lib/msvcrt.lib
	final_lib_inputs = dlllib_objs + [OUT_IMP_LIB]
	ninja_lines.append(f"build {esc(str(OUT_LIB))}: ar " + " ".join(esc(str(p)) for p in final_lib_inputs))
	ninja_lines.append(f"default {esc(str(OUT_DLL))} {esc(str(OUT_LIB))}")

	build_ninja = MSVCRT_DIR / "build.ninja"
	build_ninja.write_text("\n".join(ninja_lines) + "\n")

	if args.regen_only:
		print(f"[msvcrt] wrote {build_ninja}")
		return 0

	res = subprocess.run(["ninja", "-f", str(build_ninja)], cwd=MSVCRT_DIR)
	if res.returncode != 0:
		return res.returncode

	print(f"[msvcrt] OK: {OUT_DLL} ({OUT_DLL.stat().st_size:,} bytes), {OUT_LIB} ({OUT_LIB.stat().st_size:,} bytes)")
	return 0


if __name__ == "__main__":
	sys.exit(main())
