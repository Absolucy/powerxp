#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for full Wine/ReactOS msxml3.dll (with static libxml2, libxslt, zlib, win_iconv) on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ie_common import (
	stage_support,
	publish,
	BASE_DEFINES,
	CLANG,
	COMMON_WARNINGS,
	IE_DIR,
	LIB_DIR,
	LLD_LINK,
	OUT_DIR,
	XP_ROOT,
	compile_rc,
	esc,
	qflags,
	standard_sdk_includes,
	verify_imports,
	write_if_changed,
)

MOD_DIR = IE_DIR / "msxml3"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = GEN_DIR / "inc"

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
MSXML3_SRC = REACTOS_ROOT / "dll/win32/msxml3"
LIBXML2_SRC = REACTOS_ROOT / "sdk/lib/3rdparty/libxml2"
LIBXSLT_SRC = REACTOS_ROOT / "dll/3rdparty/libxslt"
LIBXSLT_PUB_INC = REACTOS_ROOT / "sdk/include/reactos/libs/libxslt"
ZLIB_SRC = REACTOS_ROOT / "sdk/lib/3rdparty/zlib"
ZLIB_PUB_INC = REACTOS_ROOT / "sdk/include/reactos/libs/zlib"
ICONV_SRC = REACTOS_ROOT / "sdk/lib/3rdparty/libwin-iconv"
REACTOS_WINE_INC = REACTOS_ROOT / "sdk/include/wine"
REACTOS_PSDK_INC = REACTOS_ROOT / "sdk/include/psdk"
REACTOS_DXSDK_INC = REACTOS_ROOT / "sdk/include/dxsdk"

ZLIB_SOURCES = [
	"adler32.c", "compress.c", "crc32.c", "deflate.c",
	"gzclose.c", "gzlib.c", "gzread.c", "gzwrite.c",
	"infback.c", "inffast.c", "inflate.c", "inftrees.c",
	"trees.c", "uncompr.c", "zutil.c",
]

LIBXML2_SOURCES = [
	"buf.c", "catalog.c", "chvalid.c", "debugXML.c", "dict.c",
	"encoding.c", "entities.c", "error.c", "globals.c", "hash.c",
	"HTMLparser.c", "HTMLtree.c", "list.c", "parser.c",
	"parserInternals.c", "pattern.c", "relaxng.c", "SAX.c", "SAX2.c",
	"threads.c", "tree.c", "uri.c", "valid.c", "xinclude.c",
	"xmlIO.c", "xmlmemory.c", "xmlreader.c", "xmlregexp.c",
	"xmlsave.c", "xmlschemas.c", "xmlschemastypes.c", "xmlunicode.c",
	"xpath.c", "xpointer.c", "xmlstring.c",
]

LIBXSLT_SOURCES = [
	"attributes.c", "attrvt.c", "documents.c", "extensions.c",
	"extra.c", "functions.c", "imports.c", "keys.c", "namespaces.c",
	"numbers.c", "pattern.c", "preproc.c", "security.c", "templates.c",
	"transform.c", "variables.c", "xslt.c", "xsltlocale.c", "xsltutils.c",
]

MSXML3_SOURCES = [
	"attribute.c", "bsc.c", "cdata.c", "comment.c", "dispex.c",
	"docfrag.c", "doctype.c", "domdoc.c", "domimpl.c", "element.c",
	"entityref.c", "factory.c", "httprequest.c", "main.c",
	"mxnamespace.c", "mxwriter.c", "node.c", "nodelist.c", "nodemap.c",
	"parseerror.c", "pi.c", "reactos.c", "saxreader.c", "schema.c",
	"selection.c", "stylesheet.c", "text.c", "uuid.c", "xdr.c",
	"xmldoc.c", "xmlelem.c", "xmlparser.c", "xmlview.c",
]

def stage_shims() -> None:
	sources = stage_support("msxml3", GEN_DIR)
	wine_dir = INC_DIR / "wine"
	write_if_changed(wine_dir / "list.h", f'#include "{REACTOS_WINE_INC / "list.h"}"\n')
	for name in ("rbtree.h", "unicode.h"):
		write_if_changed(wine_dir / name, f'#include "{REACTOS_WINE_INC / name}"\n')
	write_if_changed(INC_DIR / "msxml2did.h", f'#include "{REACTOS_PSDK_INC / "msxml2did.h"}"\n')
	write_if_changed(INC_DIR / "oleauto.h", f'#include "{REACTOS_ROOT / "sdk/include/vcruntime/sal.h"}"\n#include "{REACTOS_PSDK_INC / "oleauto.h"}"\n')
	xslt_inc_link = INC_DIR / "libxslt"
	if not xslt_inc_link.exists():
		xslt_inc_link.symlink_to(LIBXSLT_PUB_INC)
	publish(sources / "@reactos/dll/win32/msxml3/mxwriter.c", GEN_DIR / "mxwriter_patched.c")


def run_bison(y_file: Path, out_c: Path, prefix: str) -> None:
	out_h = out_c.with_suffix(".h")
	if out_c.exists() and out_h.exists() and out_c.stat().st_mtime >= y_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(["bison", "-p", prefix, "-d", "-o", str(out_c), str(y_file)], check=True)


def run_flex(l_file: Path, out_c: Path) -> None:
	if out_c.exists() and out_c.stat().st_mtime >= l_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(["flex", "-o", str(out_c), str(l_file)], check=True)


def run_widl_header(idl_file: Path, out_h: Path) -> None:
	if out_h.exists() and out_h.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-h", "-H", str(out_h),
			f"-I{MSXML3_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def run_widl_uuids(idl_file: Path, out_c: Path) -> None:
	if out_c.exists() and out_c.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-u", "-U", str(out_c),
			f"-I{MSXML3_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def run_widl_typelib(idl_file: Path, out_tlb: Path) -> None:
	if out_tlb.exists() and out_tlb.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-t", "-o", str(out_tlb),
			f"-L{OUT_DIR}",
			f"-I{MSXML3_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "zlib").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "libxml2").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "libxslt").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "msxml3").mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	stage_shims()
	run_bison(MSXML3_SRC / "xslpattern.y", GEN_DIR / "xslpattern.tab.c", "xslpattern_")
	run_flex(MSXML3_SRC / "xslpattern.l", GEN_DIR / "xslpattern.yy.c")
	run_widl_header(REACTOS_PSDK_INC / "asptlb.idl", GEN_DIR / "asptlb.h")
	run_widl_header(REACTOS_PSDK_INC / "urlmon.idl", GEN_DIR / "urlmon.h")
	run_widl_header(REACTOS_PSDK_INC / "msxml.idl", GEN_DIR / "msxml.h")
	run_widl_uuids(REACTOS_PSDK_INC / "msxml.idl", GEN_DIR / "msxml_i.c")
	run_widl_header(REACTOS_PSDK_INC / "msxml2.idl", GEN_DIR / "msxml2.h")
	run_widl_header(REACTOS_PSDK_INC / "msxml6.idl", GEN_DIR / "msxml6.h")
	run_widl_header(MSXML3_SRC / "xmlparser.idl", GEN_DIR / "xmlparser.h")
	run_widl_typelib(MSXML3_SRC / "msxml3_v1.idl", GEN_DIR / "msxml3_v1.tlb")

	common_cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2", "-ffunction-sections", "-fdata-sections",
		"-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-fms-extensions", "-fms-compatibility",
		"-std=gnu99", "-fasync-exceptions",
		*BASE_DEFINES,
		"-include", str(INC_DIR / "msxml3_compat.h"),
		*COMMON_WARNINGS,
		"-Wno-incompatible-library-redeclaration",
		"-Wno-deprecated-non-prototype",
	]

	zlib_cflags = [
		*common_cflags,
		"-DNO_VIZ",
		"-Dopen=_open", "-Dread=_read", "-Dclose=_close", "-Dwrite=_write",
		f"-I{ZLIB_PUB_INC}",
		f"-I{ZLIB_SRC}",
		*standard_sdk_includes(),
	]

	iconv_cflags = [
		*common_cflags,
		f"-I{ICONV_SRC}",
		*standard_sdk_includes(),
	]

	xml2_cflags = [
		*common_cflags,
		"-DLIBXML_STATIC",
		"-D_REENTRANT",
		"-D_MBCS",
		"-D_WINDOWS",
		"-DHAVE_CONFIG_H",
		"-DICONV_CONST=const",
		"-Dopen=_open", "-Dread=_read", "-Dclose=_close", "-Dwrite=_write", "-Dgetcwd=_getcwd",
		"-include", str(INC_DIR / "xml2_posix.h"),
		f"-I{LIBXML2_SRC / 'include'}",
		f"-I{LIBXML2_SRC / 'include/libxml'}",
		f"-I{ICONV_SRC}",
		f"-I{ZLIB_PUB_INC}",
		f"-I{INC_DIR}",
		*standard_sdk_includes(),
	]

	xslt_cflags = [
		*common_cflags,
		"-DLIBXML_STATIC",
		"-DLIBXSLT_STATIC",
		"-DIN_LIBXSLT",
		"-DHAVE_CONFIG_H",
		"-DHAVE_WIN32_THREADS",
		"-D_REENTRANT",
		"-D_MBCS",
		"-D_WINDOWS",
		"-include", str(INC_DIR / "xml2_posix.h"),
		f"-I{LIBXSLT_SRC}",
		f"-I{LIBXSLT_PUB_INC}",
		f"-I{LIBXML2_SRC / 'include'}",
		f"-I{INC_DIR}",
		*standard_sdk_includes(),
	]

	msxml_cflags = [
		*common_cflags,
		"-D__REACTOS__=1",
		"-D_WINE",
		"-DLIBXML_STATIC",
		"-DLIBXSLT_STATIC",
		"-DCOM_NO_WINDOWS_H",
		"-D__WINE_ALLOC_SIZE(x)=",
		"-include", str(MSXML3_SRC / "msvc.h"),
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{MSXML3_SRC}",
		f"-I{LIBXML2_SRC / 'include'}",
		f"-I{LIBXSLT_PUB_INC}",
		*standard_sdk_includes(),
	]

	ninja = [
		f"cc = {CLANG}",
		f"zlib_cflags = {qflags(zlib_cflags)}",
		f"iconv_cflags = {qflags(iconv_cflags)}",
		f"xml2_cflags = {qflags(xml2_cflags)}",
		f"xslt_cflags = {qflags(xslt_cflags)}",
		f"msxml_cflags = {qflags(msxml_cflags)}",
		"",
		"rule cc_zlib",
		"  command = $cc $zlib_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(zlib) $out",
		"rule cc_iconv",
		"  command = $cc $iconv_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(iconv) $out",
		"rule cc_xml2",
		"  command = $cc $xml2_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(libxml2) $out",
		"rule cc_xslt",
		"  command = $cc $xslt_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(libxslt) $out",
		"rule cc_msxml",
		"  command = $cc $msxml_cflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(msxml3) $out",
		"",
	]

	objs: list[Path] = []
	for s in ZLIB_SOURCES:
		src = ZLIB_SRC / s
		obj = OBJ_DIR / "zlib" / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_zlib {esc(str(src))}")

	iconv_obj = OBJ_DIR / "zlib" / "win_iconv.obj"
	objs.append(iconv_obj)
	ninja.append(f"build {esc(str(iconv_obj))}: cc_iconv {esc(str(ICONV_SRC / 'win_iconv.c'))}")

	for s in LIBXML2_SOURCES:
		src = LIBXML2_SRC / s
		obj = OBJ_DIR / "libxml2" / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_xml2 {esc(str(src))}")

	for s in LIBXSLT_SOURCES:
		src = LIBXSLT_SRC / s
		obj = OBJ_DIR / "libxslt" / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_xslt {esc(str(src))}")

	msxml_all: list[Path] = [
		*(
			GEN_DIR / "mxwriter_patched.c" if s == "mxwriter.c"
			else MSXML3_SRC / s
			for s in MSXML3_SOURCES
		),
		GEN_DIR / "xslpattern.tab.c",
		GEN_DIR / "xslpattern.yy.c",
		GEN_DIR / "msxml_i.c",
		GEN_DIR / "msxml3_extra.c",
		GEN_DIR / "msxml3_guids.c",
	]
	for src in msxml_all:
		obj = OBJ_DIR / "msxml3" / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc_msxml {esc(str(src))}")
		if src.name in ("msxml3_guids.c", "msxml3_extra.c"):
			ninja.append("  extra = -UCOM_NO_WINDOWS_H")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "msxml3.res"
	if not res_out.exists() or res_out.stat().st_mtime < (GEN_DIR / "msxml3_rsrc.rc").stat().st_mtime:
		compile_rc(
			GEN_DIR / "msxml3_rsrc.rc",
			res_out,
			[
				GEN_DIR,
				MSXML3_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501"],
		)

	out_dll = OUT_DIR / "msxml3.dll"
	out_lib = LIB_DIR / "msxml3.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73800000", "/entry:DllMain",
		f"/def:{GEN_DIR / 'msxml3.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(LIB_DIR / "urlmon.lib"),
		str(LIB_DIR / "wininet.lib"),
		str(LIB_DIR / "ws2_32.lib"),
		str(LIB_DIR / "shlwapi.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] msxml3.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in msxml3.dll: {missing}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)
	return 0


if __name__ == "__main__":
	sys.exit(main())
