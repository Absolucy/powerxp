#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for XP SP1 PowerPC gdiplus.dll and gdiplus.lib."""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

GDIP_DIR = Path(__file__).resolve().parent
BUILD_ROOT = GDIP_DIR.parent
sys.path.insert(0, str(BUILD_ROOT / "ie"))

from ie_common import (
	BASE_DEFINES,
	C_ONLY_FLAGS,
	CLANG,
	CLANGXX,
	COMMON_WARNINGS,
	CXX_ONLY_FLAGS,
	LIB_DIR,
	LLVM_LIB,
	LLD_LINK,
	OUT_DIR,
	XP_ROOT,
	compile_rc,
	esc,
	preprocess_def,
	qflags,
	standard_sdk_includes,
	verify_imports,
	write_if_changed,
)

OBJ_DIR = GDIP_DIR / "obj"
GEN_DIR = GDIP_DIR / "gen"
INC_DIR = GDIP_DIR / "inc"
COMPAT_DIR = GDIP_DIR / "compat"
SHIMS_DIR = GDIP_DIR / "shims"
TREE_DIR = GDIP_DIR / "tree"

GDIP_ROOT = XP_ROOT / "windows/advcore/gdiplus"
TREE_GDIP = TREE_DIR / "windows/advcore/gdiplus"
ENGINE = TREE_GDIP / "engine"
IMG = ENGINE / "imaging"

# All translation units grouped by their local include & define requirements.
GROUPS: dict[str, dict] = {
	"common": {
		"dir": ENGINE / "common",
		"files": [
			"globals.cpp", "dynarrayimpl.cpp", "engine.cpp", "matrix.cpp",
			"rasterizer.cpp", "guid.c", "monitors.cpp", "testcontrol.cpp",
		],
		"inc": [ENGINE / "common", ENGINE / "runtime", TREE_GDIP / "ddkinc"],
	},
	"runtime": {
		"dir": ENGINE / "runtime",
		"files": [
			"debug.cpp", "unicode.cpp", "osinfo.cpp", "runtime.cpp",
			"real.cpp", "critsec.cpp", "mem.cpp",
		],
		"inc": [ENGINE / "runtime", ENGINE / "common"],
	},
	"ddi": {
		"dir": ENGINE / "ddi",
		"files": [
			"context.cpp", "dpdriver.cpp", "dpdriverdata.cpp", "dpregion.cpp",
			"pathiterator.cpp", "transform.cpp", "dppath.cpp",
		],
		"inc": [ENGINE / "ddi", ENGINE / "common", ENGINE / "runtime", TREE_GDIP / "ddkinc"],
	},
	"gpmf3216": {
		"dir": ENGINE / "gpmf3216",
		"files": [
			"beziers.c", "bitmaps.c", "colors.c", "conics.c", "fonts.c",
			"lines.c", "misc.c", "objects.c", "paths.c", "polygons.c",
			"rects.c", "regions.c", "text.c", "win16api.c", "xforms.c",
			"preamble.c", "emit.c", "parser.c", "apientry.c", "handlers.c",
			"metafile.cpp", "gdippathflatten.cpp",
		],
		"inc": [
			ENGINE / "gpmf3216", ENGINE / "common", ENGINE / "runtime",
			XP_ROOT / "windows/core/w32inc",
			XP_ROOT / "windows/core/ntgdi/inc",
			XP_ROOT / "windows/core/ntgdi/client",
			XP_ROOT / "windows/core/ntgdi/gre",
		],
	},
	"entry": {
		"dir": ENGINE / "entry",
		"files": [
			"fontable.cpp", "fontlinking.cpp", "gdipfontstubs.cpp", "font.cpp",
			"family.cpp", "fontfilecache.cpp", "facerealization.cpp",
			"fontcollection.cpp", "brush.cpp", "create.cpp", "customlinecap.cpp",
			"device.cpp", "dpbitmap.cpp", "fontfileplus.cpp", "gpbitmap.cpp",
			"imageattr.cpp", "graphicsclip.cpp", "graphicsfill.cpp",
			"graphicsimage.cpp", "graphics.cpp", "graphicsstroke.cpp",
			"graphicstext.cpp", "drvtextout.cpp", "initialize.cpp",
			"metarecord.cpp", "metaplay.cpp", "metawmf.cpp", "metaemf.cpp",
			"ntfsstream.cpp", "object.cpp", "path.cpp",
			"pathselfintersectremover.cpp", "pathwidener.cpp", "pen.cpp",
			"quadtransforms.cpp", "region.cpp", "stringformat.cpp",
			"xbezier.cpp", "xpath.cpp", "dispnotify.cpp", "aatext.cpp",
			"regiontopath.cpp", "compatibledib.cpp", "cachedbitmap.cpp",
			"geometry.cpp", "endcap.cpp",
		],
		"inc": [ENGINE / "entry", ENGINE / "common", ENGINE / "runtime", TREE_GDIP / "ddkinc"],
	},
	"render": {
		"dir": ENGINE / "render",
		"files": [
			"aarasterizer.cpp", "solidfill.cpp", "gradientfill.cpp",
			"texturefill.cpp", "line.cpp", "aaline.cpp", "drawimage.cpp",
			"drawcachedbitmap.cpp", "bicubic.cpp", "nearestneighbor.cpp",
			"alphablender.cpp", "formatconverter.cpp", "httables.cpp",
			"scanoperation.cpp", "cpuspecificops.cpp", "soalphamultiply.cpp",
			"soblend.cpp", "soctblend.cpp", "soconvert.cpp", "socopy.cpp",
			"sodither.cpp", "sogammaconvert.cpp", "sohalftone.cpp",
			"halftone.cpp", "soquantize.cpp", "soreadrmw.cpp", "sowritermw.cpp",
			"srgb.cpp", "palettemap.cpp", "scan.cpp", "scandci.cpp",
			"scandib.cpp", "vgahash.cpp",
		],
		"inc": [ENGINE / "render", ENGINE / "common", ENGINE / "runtime", TREE_GDIP / "ddkinc"],
	},
	"fscaler": {
		"dir": ENGINE / "fondrv/tt/scaler",
		"files": [
			"fnterr.c", "fontmath.c", "fscaler.c", "fsglue.c", "interp.c",
			"scale.c", "scanlist.c", "scbitmap.c", "scendpt.c", "scentry.c",
			"scline.c", "scmemory.c", "scspline.c", "sfntaccs.c",
			"subpixel.c", "sbit.c",
		],
		"inc": [ENGINE / "fondrv/tt/scaler", ENGINE / "fondrv/inc"],
	},
	"ttfd": {
		"dir": ENGINE / "fondrv/tt/ttfd",
		"files": [
			"fdfon.c", "gdistubs.c", "fdfc.c", "fd_query.c", "fontfile.c",
			"service.c", "fd_poly.c", "vdmx.c", "dbg.c",
		],
		"inc": [
			ENGINE / "fondrv/tt/ttfd",
			XP_ROOT / "windows/core/ntgdi/inc",
			ENGINE / "fondrv/tt/scaler",
			ENGINE / "common",
			ENGINE / "runtime",
		],
		"defs": ["-D_CRTIMP="],
		"extra_c": [f"-include{ENGINE / 'fondrv/tt/ttfd/crthack.h'}"],
	},
	"gpotls": {
		"dir": ENGINE / "text/otls",
		"files": [
			"altersub.cpp", "apply.cpp", "base.cpp", "chaining.cpp",
			"classdef.cpp", "common.cpp", "context.cpp", "coverage.cpp",
			"cursipos.cpp", "device.cpp", "features.cpp", "gdef.cpp",
			"gpos.cpp", "gsub.cpp", "ligasub.cpp", "measure.cpp",
			"mkbaspos.cpp", "mkligpos.cpp", "mkmkpos.cpp", "multisub.cpp",
			"otllib.cpp", "pairpos.cpp", "resource.cpp", "scrilang.cpp",
			"singlpos.cpp", "singlsub.cpp",
		],
		"inc": [ENGINE / "text/otls/gpotls", ENGINE / "text/otls", ENGINE / "text/inc", ENGINE / "runtime"],
		"defs": ["-DUSE_MIRRORING"],
	},
	"unilib": {
		"dir": ENGINE / "text/unilib",
		"files": [
			"unipart.cxx", "unidir.cxx", "linebreakclass.cxx",
			"mirror.cxx", "classify.cxx", "secondaryclassification.cpp",
		],
		"inc": [ENGINE / "text/unilib", ENGINE / "text/inc", ENGINE / "runtime"],
	},
	"textimager": {
		"dir": ENGINE / "text/imager",
		"files": [
			"span.cpp", "cmap.cpp", "hmtx.cpp", "splittransform.cpp",
			"lineservicesowner.cpp", "lineservicescallbacks.cpp",
			"builtline.cpp", "itemizer.cpp", "fasttext.cpp",
			"fulltextimager.cpp", "driverstringimager.cpp", "imager.cpp",
			"bidianalysis.cpp", "digitsubstitution.cpp", "glyphplacement.cpp",
		],
		"inc": [
			ENGINE / "text/imager", ENGINE, ENGINE / "common", ENGINE / "entry",
			ENGINE / "runtime", ENGINE / "text/inc",
			XP_ROOT / "windows/richedit/lsinc",
			XP_ROOT / "windows/richedit/inci",
		],
		"defs": ["-DUSE_MIRRORING", "-DSURROGATE"],
	},
	"shims": {
		"dir": SHIMS_DIR,
		"files": ["shaping_shim.cpp"],
		"inc": [
			ENGINE / "text/imager", ENGINE, ENGINE / "common", ENGINE / "entry",
			ENGINE / "runtime", ENGINE / "text/inc",
			XP_ROOT / "windows/richedit/lsinc",
			XP_ROOT / "windows/richedit/inci",
		],
		"defs": ["-DUSE_MIRRORING", "-DSURROGATE"],
	},
	"img_api": {
		"dir": IMG / "api",
		"files": [
			"imginit.cpp", "decodedimg.cpp", "bitmap.cpp", "basicops.cpp",
			"pointops.cpp", "imgfactory.cpp", "codecmgr.cpp", "convertfmt.cpp",
			"colorpal.cpp", "recolor.cpp", "resample.cpp", "imgutils.cpp",
			"imgguids.cpp", "memstream.cpp", "filestream.cpp",
			"propertyutil.cpp", "mmx.cpp", "icmdll.cpp",
		],
		"inc": [IMG / "api", IMG, IMG / "jpeg/libjpeg", IMG / "png/inc", ENGINE / "runtime", ENGINE / "common"],
	},
	"img_bmp": {
		"dir": IMG / "bmp",
		"files": ["bmpdecoder.cpp", "bmpencoder.cpp", "bmpcodec.cpp"],
		"inc": [IMG / "bmp", IMG / "api", IMG, ENGINE / "runtime", ENGINE / "common"],
	},
	"img_emf": {
		"dir": IMG / "emf",
		"files": ["emfdecoder.cpp", "emfcodec.cpp"],
		"inc": [IMG / "emf", IMG / "api", IMG, ENGINE / "runtime", ENGINE / "common"],
	},
	"img_wmf": {
		"dir": IMG / "wmf",
		"files": ["wmfdecoder.cpp", "wmfcodec.cpp"],
		"inc": [IMG / "wmf", IMG / "api", IMG, ENGINE / "runtime", ENGINE / "common"],
	},
	"img_ico": {
		"dir": IMG / "ico",
		"files": ["icodecoder.cpp", "icocodec.cpp"],
		"inc": [IMG / "ico", IMG / "api", IMG, ENGINE / "runtime", ENGINE / "common"],
	},
	"img_gif": {
		"dir": IMG / "gif",
		"files": [
			"gifdecoder.cpp", "gifencoder.cpp", "gifcodec.cpp",
			"gifbuffer.cpp", "gifframecache.cpp", "gifproc.cpp",
		],
		"inc": [IMG / "gif", IMG / "gif/liblzw", IMG / "api", IMG, ENGINE / "runtime", ENGINE / "common"],
	},
	"img_liblzw": {
		"dir": IMG / "gif/liblzw",
		"files": ["lzwimage.cpp", "lzwread.cpp", "lzwwrite.cpp"],
		"inc": [IMG / "gif/liblzw", IMG / "api", IMG, ENGINE / "runtime", ENGINE / "common"],
	},
	"img_jpeg": {
		"dir": IMG / "jpeg",
		"files": [
			"jpgdecoder.cpp", "jpgencoder.cpp", "jpgcodec.cpp",
			"adobethum.cpp", "exif.cpp", "appproc.cpp", "jerror.c",
			"jpgmemmgr.cpp",
		],
		"inc": [IMG / "jpeg", IMG / "jpeg/libjpeg", IMG / "api", IMG, ENGINE / "runtime", ENGINE / "common"],
	},
	"img_libjpeg": {
		"dir": IMG / "jpeg/libjpeg",
		"files": [
			"jcapimin.c", "jcapistd.c", "jccoefct.c", "jccolor.c",
			"jcdctmgr.c", "jchuff.c", "jcinit.c", "jcmainct.c",
			"jcmarker.c", "jcmaster.c", "jcomapi.c", "jcparam.c",
			"jcphuff.c", "jcprepct.c", "jcsample.c", "jctrans.c",
			"jdapimin.c", "jdapistd.c", "jdcoefct.c", "jdcolor.c",
			"jddctmgr.c", "jdhuff.c", "jdinput.c", "jdmainct.c",
			"jdmarker.c", "jdmaster.c", "jdmerge.c", "jdphuff.c",
			"jdpostct.c", "jdsample.c", "jdtrans.c", "jfdctflt.c",
			"jfdctfst.c", "jfdctint.c", "jidctflt.c", "jidctfst.c",
			"jidctint.c", "jidctred.c", "jquant1.c", "jquant2.c",
			"jutils.c", "jmemmgr.c", "pfint.c", "piint.c",
			"mfint.c", "miint.c", "mcbcr.c", "transupp.c",
		],
		"inc": [IMG / "jpeg/libjpeg", IMG / "api", IMG, ENGINE / "runtime"],
		"defs": ["-DJINTERNAL=1"],
	},
	"img_png": {
		"dir": IMG / "png",
		"files": ["pngdecoder.cpp", "pngnoncrit.cpp", "pngencoder.cpp", "pngcodec.cpp"],
		"inc": [IMG / "png", IMG / "png/libpng", IMG / "png/inc", IMG / "api", IMG, ENGINE / "runtime", ENGINE / "common"],
	},
	"img_libpng": {
		"dir": IMG / "png/libpng",
		"files": [
			"avgmmxdefilter.cpp", "paethmmxdefilter.cpp", "spngclib.cpp",
			"spngcolorimetry.cpp", "spngdefilter.cpp", "spngdeinterlace.cpp",
			"spngicc.cpp", "spnginterlace.cpp", "spnginternal.cpp",
			"spngread.cpp", "spngreadrow.cpp", "spngreadzlib.cpp",
			"spngsite.cpp", "spngthousands.cpp", "spngutf8.cpp",
			"spngwrite.cpp", "spngwritebkgd.cpp", "spngwritechrm.cpp",
			"spngwritechunk.cpp", "spngwritefilter.cpp", "spngwritegama.cpp",
			"spngwritegifx.cpp", "spngwriteicc.cpp", "spngwriteimage.cpp",
			"spngwritemso.cpp", "spngwritephys.cpp", "spngwriteplte.cpp",
			"spngwritesbit.cpp", "spngwritesrgb.cpp", "spngwritetext.cpp",
			"spngwritetime.cpp", "spngwritetrns.cpp", "spngwritezlib.cpp",
			"submmxdefilter.cpp", "upmmxdefilter.cpp",
		],
		"inc": [IMG / "png/libpng", IMG / "png/inc", IMG / "api", IMG, ENGINE / "runtime"],
		"extra_cxx": [f"-include{ENGINE / 'runtime/mem.h'}"],
	},
	"img_zlib": {
		"dir": IMG / "png/zlib",
		"files": [
			"adler32.c", "compress.c", "crc32.c", "deflate.c", "infblock.c",
			"infcodes.c", "inffast.c", "inflate.c", "inftrees.c", "infutil.c",
			"trees.c", "uncompr.c", "zutil.c",
		],
		"inc": [IMG / "png/zlib", IMG / "png/inc", IMG / "api", IMG, ENGINE / "runtime"],
		"defs": ["-DZINTERNAL"],
		"extra_c": [f"-include{ENGINE / 'runtime/mem.h'}"],
	},
	"flat": {
		"dir": ENGINE / "flat",
		"files": ["flatapi.cpp", "flatddi.cpp"],
		"inc": [ENGINE / "flat", ENGINE, ENGINE / "entry", ENGINE / "common", ENGINE / "runtime", IMG / "api", TREE_GDIP / "ddkinc"],
	},
	"flat_dll": {
		"dir": ENGINE / "flat/dll",
		"files": ["dllentry.cpp"],
		"inc": [ENGINE / "flat/dll", ENGINE / "flat", ENGINE, ENGINE / "entry", ENGINE / "common", ENGINE / "runtime", IMG / "api", TREE_GDIP / "ddkinc"],
	},
}


def ensure_symlink(dst: Path, target: Path) -> None:
	dst.parent.mkdir(parents=True, exist_ok=True)
	if dst.is_symlink():
		if os.readlink(dst) == str(target):
			return
		dst.unlink()
	elif dst.exists():
		return
	dst.symlink_to(target)


def stage_tree() -> None:
	"""Mirror gdiplus source tree with symlinks + mixed-case aliases + small Clang patches."""
	# 1. Mirror windows/advcore/gdiplus/{engine,sdkinc,ddkinc,privinc} as directories of file symlinks
	for sub in ("engine", "sdkinc", "ddkinc", "privinc"):
		src_root = GDIP_ROOT / sub
		dst_root = TREE_GDIP / sub
		for dirpath, dirnames, filenames in os.walk(src_root):
			rel = Path(dirpath).relative_to(src_root)
			out_d = dst_root / rel
			out_d.mkdir(parents=True, exist_ok=True)
			for fn in filenames:
				ensure_symlink(out_d / fn, Path(dirpath) / fn)

	# 2. Link windows/core (and windows/Core) so gpmf3216's ..\..\..\..\Core\ntgdi\client\mf16.h resolves
	ensure_symlink(TREE_DIR / "windows/core", XP_ROOT / "windows/core")
	ensure_symlink(TREE_DIR / "windows/Core", XP_ROOT / "windows/core")

	# 3. Link PDrivers / Pdrivers compat headers under engine/
	ensure_symlink(ENGINE / "PDrivers", COMPAT_DIR / "PDrivers")
	ensure_symlink(ENGINE / "Pdrivers", COMPAT_DIR / "PDrivers")

	# 4. Scan all #include directives in tree to create mixed-case relative/local symlink aliases
	inc_re = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.MULTILINE)
	dir_entries_cache: dict[Path, dict[str, str]] = {}

	def ci_lookup(parent: Path, part: str) -> str | None:
		if part in (".", ".."):
			return part
		if parent not in dir_entries_cache:
			if not parent.is_dir():
				dir_entries_cache[parent] = {}
			else:
				dir_entries_cache[parent] = {c.name.lower(): c.name for c in parent.iterdir()}
		return dir_entries_cache[parent].get(part.lower())

	def create_ci_path(base: Path, rel_str: str) -> None:
		parts = [p for p in rel_str.replace("\\", "/").split("/") if p]
		cur = base
		for p in parts:
			if p == "..":
				cur = cur.parent
				continue
			if p == ".":
				continue
			if (cur / p).exists():
				cur = cur / p
				continue
			real_name = ci_lookup(cur, p)
			if not real_name:
				return
			# Only create aliases inside TREE_DIR (never mutate XP_ROOT)
			try:
				cur.resolve().relative_to(TREE_DIR.resolve())
			except ValueError:
				return
			alias = cur / p
			if not alias.exists() and not alias.is_symlink():
				alias.symlink_to(real_name)
				dir_entries_cache.pop(cur, None)
			cur = alias

	for dirpath, _, filenames in os.walk(TREE_GDIP):
		d = Path(dirpath)
		for fn in filenames:
			if Path(fn).suffix.lower() not in (".c", ".cpp", ".cxx", ".h", ".hpp", ".hxx", ".inl", ".inc"):
				continue
			fp = d / fn
			txt = fp.read_text(errors="replace")
			for m in inc_re.finditer(txt):
				ref = m.group(1)
				if "/" in ref or "\\" in ref:
					create_ci_path(d, ref)
				else:
					create_ci_path(d, ref)
					create_ci_path(ENGINE / "entry", ref)
					create_ci_path(ENGINE / "common", ref)
					create_ci_path(ENGINE / "runtime", ref)
					create_ci_path(ENGINE / "fondrv/tt/scaler", ref)
					create_ci_path(ENGINE / "text/inc", ref)
					create_ci_path(TREE_GDIP / "sdkinc", ref)
					create_ci_path(TREE_GDIP / "ddkinc", ref)
					create_ci_path(TREE_GDIP / "privinc", ref)

	# 5. Also alias common mixed-case CRT/SDK/OTLS/LS headers in INC_DIR
	INC_DIR.mkdir(parents=True, exist_ok=True)
	for alias, target in {
		"Math.h": "math.h",
		"Windows.h": "windows.h",
		"Stdlib.h": "stdlib.h",
		"String.h": "string.h",
		"Stdio.h": "stdio.h",
		"Limits.h": "limits.h",
		"gdiplusImaging.h": "gdiplusimaging.h",
		"GDEF.h": "gdef.h",
		"GSUB.h": "gsub.h",
		"GPOS.h": "gpos.h",
		"lsstinfo.H": "lsstinfo.h",
		"lsulinfo.H": "lsulinfo.h",
		"USP10.h": "usp10.h",
	}.items():
		write_if_changed(INC_DIR / alias, f"#include <{target}>\n")

	# Patch cliumpd.h & local.h in INC_DIR for missing C++ return types when included by gpmf3216/metafile.cpp
	for rel_h, old, new in [
		(
			"cliumpd.h",
			"\nUnloadUserModePrinterDriver(",
			"\nBOOL UnloadUserModePrinterDriver(",
		),
		(
			"local.h",
			"extern WINAPI NamedEscape(",
			"extern int WINAPI NamedEscape(",
		),
	]:
		src_h = XP_ROOT / "windows/core/ntgdi/client" / rel_h
		txt_h = src_h.read_text(errors="replace")
		if old not in txt_h:
			raise RuntimeError(f"gdiplus header patch mismatch in {rel_h}")
		write_if_changed(INC_DIR / rel_h, txt_h.replace(old, new, 1))

	# 6. Apply targeted Clang/C++ compatibility patches to files inside TREE_GDIP
	def patch_file(rel_path: str, edits: list[tuple[str, str]]) -> None:
		src = GDIP_ROOT / rel_path
		dst = TREE_GDIP / rel_path
		txt = src.read_text(errors="replace")
		for old, new in edits:
			if old not in txt:
				raise RuntimeError(f"gdiplus patch mismatch in {rel_path}: {old!r}")
			txt = txt.replace(old, new, 1)
		if dst.is_symlink():
			dst.unlink()
		write_if_changed(dst, txt)

	# runtime/mem.h + runtime/mem.cpp: non-static global operator new/delete
	patch_file("engine/runtime/mem.h", [
		(
			"static inline void* __cdecl operator new(size_t size)\n"
			"{\n"
			"    return GpMalloc(size);\n"
			"}\n"
			"\n"
			"static inline void __cdecl operator delete(void* p)\n"
			"{\n"
			"    GpFree(p);\n"
			"}\n"
			"\n"
			"static inline void* __cdecl operator new[](size_t size)\n"
			"{\n"
			"    return GpMalloc(size);\n"
			"}\n"
			"\n"
			"static inline void __cdecl operator delete[](void* p)\n"
			"{\n"
			"    GpFree(p);\n"
			"}\n"
			"\n"
			"static inline void* __cdecl operator new(size_t size, GpTag tag, int bApi)",
			"void* __cdecl operator new(size_t size);\n"
			"void __cdecl operator delete(void* p);\n"
			"void* __cdecl operator new[](size_t size);\n"
			"void __cdecl operator delete[](void* p);\n"
			"\n"
			"inline void* __cdecl operator new(size_t size, GpTag tag, int bApi)",
		),
		(
			"static inline void* __cdecl operator new[](size_t size, GpTag tag, int bApi)",
			"inline void* __cdecl operator new[](size_t size, GpTag tag, int bApi)",
		),
	])
	mem_cpp_src = (GDIP_ROOT / "engine/runtime/mem.cpp").read_text(errors="replace")
	mem_cpp_dst = TREE_GDIP / "engine/runtime/mem.cpp"
	if mem_cpp_dst.is_symlink():
		mem_cpp_dst.unlink()
	write_if_changed(
		mem_cpp_dst,
		mem_cpp_src
		+ "\nvoid* __cdecl operator new(size_t size) { return GpMalloc(size); }\n"
		+ "void __cdecl operator delete(void* p) { GpFree(p); }\n"
		+ "void* __cdecl operator new[](size_t size) { return GpMalloc(size); }\n"
		+ "void __cdecl operator delete[](void* p) { GpFree(p); }\n",
	)

	# fondrv/tt/ttfd/fdfon.c: avoid lvalue cast
	patch_file("engine/fondrv/tt/ttfd/fdfon.c", [
		("((PBYTE)pdire) += SIZE_DIR_ENTRY", "pdire = (void *)((PBYTE)pdire + SIZE_DIR_ENTRY)"),
		("((PBYTE)pdire) += SIZE_DIR_ENTRY", "pdire = (void *)((PBYTE)pdire + SIZE_DIR_ENTRY)"),
	])

	# imaging/png/libpng/spngwritetrns.cpp: for-loop scope
	patch_file("engine/imaging/png/libpng/spngwritetrns.cpp", [
		("for (int i=0; i<cIndex; ++i)", "int i;\n\t\tfor (i=0; i<cIndex; ++i)"),
	])

	# imaging/wmf/wmfdecoder.cpp: fix stray leading comment lines ending in backslash
	patch_file("engine/imaging/wmf/wmfdecoder.cpp", [
		(
			"/**************************************************************************\\\n"
			"/**************************************************************************\\\n"
			"/**************************************************************************\\\n"
			"/**************************************************************************\\\n"
			"/**************************************************************************\\\n"
			"/**************************************************************************\\",
			"/**************************************************************************",
		),
	])

	# imaging/api/codecmgr.cpp: omit stripped off_tiff codec
	patch_file("engine/imaging/api/codecmgr.cpp", [
		('#include "off_tiff\\tiffcodec.hpp"', '// off_tiff stripped from nt5src'),
		(
			"HRESULT CreateTiffCodecInstance(REFIID iid, VOID** codec)\n"
			"{\n"
			"    HRESULT hr;\n"
			"    GpTiffCodec *tiffCodec = new GpTiffCodec();\n"
			"\n"
			"    if ( tiffCodec != NULL )\n"
			"    {\n"
			"        hr = tiffCodec->QueryInterface(iid, codec);\n"
			"        tiffCodec->Release();\n"
			"    }\n"
			"    else\n"
			"    {\n"
			"        hr = E_OUTOFMEMORY;\n"
			"        *codec = NULL;\n"
			"    }\n"
			"\n"
			"    return hr;\n"
			"}",
			"HRESULT CreateTiffCodecInstance(REFIID iid, VOID** codec)\n"
			"{\n"
			"    (void)iid;\n"
			"    if (codec) *codec = NULL;\n"
			"    return CLASS_E_CLASSNOTAVAILABLE;\n"
			"}",
		),
	])

	# flat/gdiplus.rc: drop stripped Thai wordbreak binary resources
	patch_file("engine/flat/gdiplus.rc", [
		('SIAMMAIN    SIAMDB      "..\\\\Text\\\\Uniscribe\\\\siammain.bin"', '// SIAMMAIN omitted'),
		('SIAMSPL     SIAMDB      "..\\\\Text\\\\Uniscribe\\\\siamspl.bin"', '// SIAMSPL omitted'),
	])

	# entry/precomp.hpp: define DrawGlyphData before graphics.hpp uses it by value
	patch_file("engine/entry/precomp.hpp", [
		(
			'#include "graphics.hpp"\n\n#include "TextImager.hpp"\n#include "DrawGlyphData.hpp"',
			'#include "DrawGlyphData.hpp"\n#include "graphics.hpp"\n\n#include "TextImager.hpp"',
		),
	])

	# text/imager/imager.hpp: drop qualified forward decl inside class
	patch_file("engine/text/imager/imager.hpp", [
		("    struct lsrun::Adjustment;", "    // struct lsrun::Adjustment already declared in run.hpp"),
	])

	# imaging/png/pngcodec.hpp: missing int specifier
	patch_file("engine/imaging/png/pngcodec.hpp", [
		("const   k_ChromaticityTableLength = 8;", "const int k_ChromaticityTableLength = 8;"),
	])

	# ddi/dpregion.cpp: missing BOOL return type
	patch_file("engine/ddi/dpregion.cpp", [
		("\nDpRegion::GetOutlinePoints(DynPointArray& points,", "\nBOOL DpRegion::GetOutlinePoints(DynPointArray& points,"),
	])

	# runtime/unicode.cpp: for-loop scope
	patch_file("engine/runtime/unicode.cpp", [
		("for (UINT i = 0; (i < count) && (*src != NULL); i++)", "UINT i;\n    for (i = 0; (i < count) && (*src != NULL); i++)"),
	])

	# flat/flatapi.cpp: missing return type + for-loop scope
	patch_file("engine/flat/flatapi.cpp", [
		("static inline\nEmptyString(const WCHAR * string, INT length)", "static inline BOOL\nEmptyString(const WCHAR * string, INT length)"),
		(
			"   if(!pointsF) return OutOfMemory;\n\n   for (INT i=0; i<count; i++)\n   {\n       pointsF[i].X = TOREAL(points[i].X);\n       pointsF[i].Y = TOREAL(points[i].Y);\n   }\n\n   matrix->VectorTransform(pointsF, count);",
			"   if(!pointsF) return OutOfMemory;\n\n   INT i;\n   for (i=0; i<count; i++)\n   {\n       pointsF[i].X = TOREAL(points[i].X);\n       pointsF[i].Y = TOREAL(points[i].Y);\n   }\n\n   matrix->VectorTransform(pointsF, count);",
		),
	])

	# entry/brush.cpp: lvalue cast, temp ref, for-loop scope
	patch_file("engine/entry/brush.cpp", [
		(
			"const_cast<GpColor*>(DeviceBrush.ColorsPtr) = (GpColor*) GpRealloc((VOID*)DeviceBrush.ColorsPtr,",
			"*const_cast<GpColor**>(&DeviceBrush.ColorsPtr) = (GpColor*) GpRealloc((VOID*)DeviceBrush.ColorsPtr,",
		),
		(
			"for (UINT32 i = 0; i < brushData->SurroundingColorCount; i++)\n"
			"        {\n"
			"            SetSurroundColor(GpColor(surroundingColors[i]), i);\n"
			"        }",
			"UINT32 i;\n"
			"        for (i = 0; i < brushData->SurroundingColorCount; i++)\n"
			"        {\n"
			"            GpColor tmpColor(surroundingColors[i]);\n"
			"            SetSurroundColor(tmpColor, i);\n"
			"        }",
		),
	])

	# entry/cachedbitmap.cpp, facerealization.cpp, graphicsfill.cpp, metaplay.cpp, path*.cpp, graphicstext.cpp
	patch_file("engine/entry/cachedbitmap.cpp", [
		("for(INT x = 0; x < DeviceCachedBitmap.Width; x++)", "INT x;\n        for(x = 0; x < DeviceCachedBitmap.Width; x++)"),
	])
	patch_file("engine/entry/facerealization.cpp", [
		("\nGpFaceRealization::ReuseRealizedFace()", "\nBOOL GpFaceRealization::ReuseRealizedFace()"),
		("\nGpFaceRealization::DeleteRealizedFace()", "\nBOOL GpFaceRealization::DeleteRealizedFace()"),
		("for (GpGlyphAABits * cur = glyphData->GlyphAABits; cur != 0; cur = cur->Next)", "GpGlyphAABits * cur;\n    for (cur = glyphData->GlyphAABits; cur != 0; cur = cur->Next)"),
	])
	patch_file("engine/entry/initialize.cpp", [
		("for (UINT c = 0; c < systemSubstrLength && c < MAX_PATH; c++)", "UINT c;\n                for (c = 0; c < systemSubstrLength && c < MAX_PATH; c++)"),
	])
	patch_file("engine/text/otls/apply.cpp", [
		("const lookupTypeGSUBExtension=7;", "const int lookupTypeGSUBExtension=7;"),
		("const lookupTypeGPOSExtension=9;", "const int lookupTypeGPOSExtension=9;"),
	])
	patch_file("engine/text/otls/pairpos.h", [
		("static size(USHORT grfFormat1, USHORT grfFormat2)", "static int size(USHORT grfFormat1, USHORT grfFormat2)"),
		("static size(USHORT grfFormat1, USHORT grfFormat2)", "static int size(USHORT grfFormat1, USHORT grfFormat2)"),
	])
	patch_file("engine/entry/graphicsfill.cpp", [
		("const stackCount = 30;", "const INT stackCount = 30;"),
		("const stackCount = 30;", "const INT stackCount = 30;"),
	])
	patch_file("engine/entry/metaplay.cpp", [
		("PLAYRECORDFUNC RecordPlayFuncs[];", "extern PLAYRECORDFUNC RecordPlayFuncs[];"),
	])
	patch_file("engine/entry/path.cpp", [
		(
			"status = imager->AddToPath(this, &PointF(layoutRect->X, layoutRect->Y));",
			"PointF tmpOrigin(layoutRect->X, layoutRect->Y);\n    status = imager->AddToPath(this, &tmpOrigin);",
		),
	])
	patch_file("engine/entry/pathselfintersectremover.cpp", [
		("for(int i = 0; i < count-1; i++)", "int i;\n    for(i = 0; i < count-1; i++)"),
		("for(int i = 0; i < count-1; i++)", "for(i = 0; i < count-1; i++)"),
	])
	patch_file("engine/entry/pathwidener.cpp", [
		("for(INT i = 0; i < count - 1; i++)", "INT i;\n        for(i = 0; i < count - 1; i++)"),
	])
	patch_file("engine/entry/graphicstext.cpp", [
		(
			"status = imager->Draw(this, &PointF(layoutRect->X, layoutRect->Y));",
			"PointF tmpOrigin(layoutRect->X, layoutRect->Y);\n    status = imager->Draw(this, &tmpOrigin);",
		),
		(
			"        status = DrawLine(\n"
			"            &GpPen(\n"
			"                brush,\n"
			"                drawingParams[i].Y,\n"
			"                UnitPixel\n"
			"            ),\n"
			"            points[0],\n"
			"            points[1]\n"
			"        );",
			"        GpPen tmpPen(brush, drawingParams[i].Y, UnitPixel);\n"
			"        status = DrawLine(&tmpPen, points[0], points[1]);",
		),
	])
	patch_file("engine/text/imager/driverstringimager.cpp", [
		(
			"        status = Graphics->DrawFontStyleLine(\n"
			"            &PointF(\n"
			"                baseline.X,\n"
			"                baseline.Y\n"
			"            ),",
			"        PointF tmpBaseline(baseline.X, baseline.Y);\n"
			"        status = Graphics->DrawFontStyleLine(\n"
			"            &tmpBaseline,",
		),
	])
	patch_file("engine/text/imager/lineservicescallbacks.cpp", [
		(
			"        status = imager->Graphics->DrawLines(\n"
			"            &GpPen(brush, penWidth, UnitPixel),\n"
			"            origins,\n"
			"            2\n"
			"        );",
			"        GpPen tmpPen(brush, penWidth, UnitPixel);\n"
			"        status = imager->Graphics->DrawLines(&tmpPen, origins, 2);",
		),
	])

	# render/: explicit &Class::Method member function pointers + template<>
	patch_file("engine/render/line.cpp", [
		(
			"    OnePixelLineDDAAliased::DrawXMajor, \n"
			"    OnePixelLineDDAAliased::DrawYMajor, \n"
			"    OnePixelLineDDAAliased::DrawXMajorClip, \n"
			"    OnePixelLineDDAAliased::DrawYMajorClip, ",
			"    &OnePixelLineDDAAliased::DrawXMajor, \n"
			"    &OnePixelLineDDAAliased::DrawYMajor, \n"
			"    &OnePixelLineDDAAliased::DrawXMajorClip, \n"
			"    &OnePixelLineDDAAliased::DrawYMajorClip, ",
		),
	])
	patch_file("engine/render/aarasterizer.cpp", [
		("(EpFillerFunction) (EpAntialiasedFiller::FillEdgesAlternate)", "(EpFillerFunction) (&EpAntialiasedFiller::FillEdgesAlternate)"),
		("(EpFillerFunction) (EpAntialiasedFiller::FillEdgesWinding)", "(EpFillerFunction) (&EpAntialiasedFiller::FillEdgesWinding)"),
		("(EpFillerFunction) (EpAliasedFiller::FillEdgesAlternate)", "(EpFillerFunction) (&EpAliasedFiller::FillEdgesAlternate)"),
		("(EpFillerFunction) (EpAliasedFiller::FillEdgesWinding)", "(EpFillerFunction) (&EpAliasedFiller::FillEdgesWinding)"),
	])
	patch_file("engine/render/scan.cpp", [
		("(NEXTBUFFERFUNCTION) EpScanEngine::NextBuffer;", "(NEXTBUFFERFUNCTION) &EpScanEngine::NextBuffer;"),
		("(NEXTBUFFERFUNCTION) EpScanBitmap::NextBufferNative;", "(NEXTBUFFERFUNCTION) &EpScanBitmap::NextBufferNative;"),
		("(SCANENDFUNCTION) EpScanBitmap::EndNative;", "(SCANENDFUNCTION) &EpScanBitmap::EndNative;"),
		("(NEXTBUFFERFUNCTION) EpScanBitmap::NextBuffer32ARGB;", "(NEXTBUFFERFUNCTION) &EpScanBitmap::NextBuffer32ARGB;"),
		("(SCANENDFUNCTION) EpScanBitmap::End32ARGB;", "(SCANENDFUNCTION) &EpScanBitmap::End32ARGB;"),
	])
	patch_file("engine/render/scandib.cpp", [
		("for (INT xPos = startX; xPos < endX; xPos++)", "INT xPos;\n        for (xPos = startX; xPos < endX; xPos++)"),
		("for (INT xPos = startX; xPos < endX; xPos++)", "INT xPos;\n        for (xPos = startX; xPos < endX; xPos++)"),
		("(NEXTBUFFERFUNCTION) EpScanDIB::NextBufferFuncAlpha;", "(NEXTBUFFERFUNCTION) &EpScanDIB::NextBufferFuncAlpha;"),
		("(NEXTBUFFERFUNCTION) EpScanDIB::NextBufferFuncOpaque;", "(NEXTBUFFERFUNCTION) &EpScanDIB::NextBufferFuncOpaque;"),
		("(NEXTBUFFERFUNCTION) EpScanDIB::NextBufferFuncZeroOut;", "(NEXTBUFFERFUNCTION) &EpScanDIB::NextBufferFuncZeroOut;"),
		("(NEXTBUFFERFUNCTION) NextBufferFunc32bpp;", "(NEXTBUFFERFUNCTION) &EpScanDIB::NextBufferFunc32bpp;"),
		("(NEXTBUFFERFUNCTION) NextBufferFunc32bppOver;", "(NEXTBUFFERFUNCTION) &EpScanDIB::NextBufferFunc32bppOver;"),
		("(NEXTBUFFERFUNCTION) NextBufferFunc24bppOver;", "(NEXTBUFFERFUNCTION) &EpScanDIB::NextBufferFunc24bppOver;"),
		("(NEXTBUFFERFUNCTION) NextBufferFunc24bppBleed;", "(NEXTBUFFERFUNCTION) &EpScanDIB::NextBufferFunc24bppBleed;"),
		("(NEXTBUFFERFUNCTION) NextBufferFunc24bpp;", "(NEXTBUFFERFUNCTION) &EpScanDIB::NextBufferFunc24bpp;"),
	])
	patch_file("engine/render/scandci.cpp", [
		("(NEXTBUFFERFUNCTION) EpScanGdiDci::NextBuffer;", "(NEXTBUFFERFUNCTION) &EpScanGdiDci::NextBuffer;"),
	])
	patch_file("engine/render/stretch.inc", [
		("void DpOutputSpanStretch<HighQualityBilinear>::StretchMiddleScanline2_MMX(", "template<>\nvoid DpOutputSpanStretch<HighQualityBilinear>::StretchMiddleScanline2_MMX("),
		("void DpOutputSpanStretch<HighQualityBicubic>::StretchMiddleScanline2_MMX(", "template<>\nvoid DpOutputSpanStretch<HighQualityBicubic>::StretchMiddleScanline2_MMX("),
	])

	# imaging/api/resample.cpp: member fn ptr + for-loop scope
	patch_file("engine/imaging/api/resample.cpp", [
		("xscaleProc = ScaleLineBilinear;", "xscaleProc = &GpBitmapScaler::ScaleLineBilinear;"),
		("xscaleProc = ScaleLineBilinear;", "xscaleProc = &GpBitmapScaler::ScaleLineBilinear;"),
		("xscaleProc = ScaleLineAveraging;", "xscaleProc = &GpBitmapScaler::ScaleLineAveraging;"),
		("xscaleProc = ScaleLineBicubic;", "xscaleProc = &GpBitmapScaler::ScaleLineBicubic;"),
		("xscaleProc = ScaleLineNearestNeighbor;", "xscaleProc = &GpBitmapScaler::ScaleLineNearestNeighbor;"),
		("pushSrcLineProc = PushSrcLineAveraging;", "pushSrcLineProc = &GpBitmapScaler::PushSrcLineAveraging;"),
		("pushSrcLineProc = PushSrcLineBicubic;", "pushSrcLineProc = &GpBitmapScaler::PushSrcLineBicubic;"),
		("pushSrcLineProc = PushSrcLineNearestNeighbor;", "pushSrcLineProc = &GpBitmapScaler::PushSrcLineNearestNeighbor;"),
		("pushSrcLineProc = PushSrcLineBilinear;", "pushSrcLineProc = &GpBitmapScaler::PushSrcLineBilinear;"),
		("for (INT j=i+1; j < 4; j++)", "INT j;\n            for (j=i+1; j < 4; j++)"),
	])

	# text/imager/: lvalue casts + for-loop scopes + temp addr
	patch_file("engine/text/imager/bidianalysis.cpp", [
		("#define SET_BIT(x,y)            (((UINT64)(x)) |= LSHIFTU64(1,y))", "#define SET_BIT(x,y)            ((x) |= LSHIFTU64(1,y))"),
		("#define RESET_BIT(x,y)          (((UINT64)(x)) &= ~LSHIFTU64(1,y))", "#define RESET_BIT(x,y)          ((x) &= ~LSHIFTU64(1,y))"),
		("for(INT counter = 0; counter < runLength; counter++)", "INT counter;\n    for(counter = 0; counter < runLength; counter++)"),
	])
	patch_file("engine/text/imager/fulltextimager.cpp", [
		("for (INT i = 0; i < codepageCount; i++)", "INT i;\n        for (i = 0; i < codepageCount; i++)"),
		("for (INT i = 0; i < spanCount; i++)", "INT i;\n    for (i = 0; i < spanCount; i++)"),
		("for (INT i = 0; i < count; i++)\n            {\n                advance += tabAdvance[i];", "INT i;\n            for (i = 0; i < count; i++)\n            {\n                advance += tabAdvance[i];"),
		(
			"                    status = glyphImager.GetAdjustedGlyphAdvances(\n"
			"                        &PointF(\n"
			"                            ImagerOrigin.X + pointOrigin->x / WorldToIdeal,\n"
			"                            ImagerOrigin.Y + pointOrigin->y / WorldToIdeal\n"
			"                        ),",
			"                    PointF tmpPt(ImagerOrigin.X + pointOrigin->x / WorldToIdeal, ImagerOrigin.Y + pointOrigin->y / WorldToIdeal);\n"
			"                    status = glyphImager.GetAdjustedGlyphAdvances(\n"
			"                        &tmpPt,",
		),
		(
			"                status = Graphics->DrawLine(\n"
			"                    &GpPen(brushRider.GetCurrentElement(), penWidth, UnitPixel),\n"
			"                    lineStart.X,",
			"                GpPen tmpPen(brushRider.GetCurrentElement(), penWidth, UnitPixel);\n"
			"                status = Graphics->DrawLine(\n"
			"                    &tmpPen,\n"
			"                    lineStart.X,",
		),
		(
			"    ScriptAnalysis uspAnalysis(&GpTextItem((ItemScript)ScriptThaiUsp, 0), 0, 0);",
			"    GpTextItem tmpThaiItem((ItemScript)ScriptThaiUsp, 0);\n    ScriptAnalysis uspAnalysis(&tmpThaiItem, 0, 0);",
		),
		(
			"    ScriptAnalysis analysis(&GpTextItem(script, 0), 0, 0);",
			"    GpTextItem tmpScriptItem(script, 0);\n    ScriptAnalysis analysis(&tmpScriptItem, 0, 0);",
		),
		(
			"        for (INT i = 0; i < MAX_ELLIPSIS; i++)",
			"        INT i;\n        for (i = 0; i < MAX_ELLIPSIS; i++)",
		),
		(
			"            status = newFace->GetShapingCache()->GetGlyphs(\n"
			"                newFace == face ? &GpTextItem(0) : &item,",
			"            GpTextItem tmpZeroItem(0);\n"
			"            status = newFace->GetShapingCache()->GetGlyphs(\n"
			"                newFace == face ? &tmpZeroItem : &item,",
		),
	])
	patch_file("engine/text/imager/glyphplacement.cpp", [
		("    i=0;\n    INT blankRuns = 0;", "    INT i=0;\n    INT blankRuns = 0;"),
	])


def build(jobs: int, regen_rc: bool = False) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	stage_tree()

	common_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DUNICODE", "-D_UNICODE",
		"-DGP_RELEASE_BUILD=1", "-DHW_ACCELERATION_SUPPORT=0",
		"-DGP_ICECAP=0", "-DPROFILE_MEMORY_USAGE=0", "-DGDIPPRIVATEBUILD=0",
		'-DUSERNAME="powerxp"',
		*COMMON_WARNINGS,
	]

	common_inc = [
		f"-I{COMPAT_DIR}",
		f"-I{INC_DIR}",
		f"-I{TREE_GDIP / 'sdkinc'}",
		f"-I{TREE_GDIP / 'privinc'}",
		f"-I{TREE_GDIP / 'ddkinc'}",
		f"-I{XP_ROOT / 'public/sdk/inc/gdiplus'}",
		f"-I{XP_ROOT / 'public/oak/inc'}",
		*standard_sdk_includes(),
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		"",
	]

	all_objs: list[Path] = []
	for gname, cfg in GROUPS.items():
		gdir: Path = cfg["dir"]
		ginc = [f"-I{d}" for d in cfg.get("inc", [])]
		gdefs = cfg.get("defs", [])
		c_flags = [*common_flags, *C_ONLY_FLAGS, *gdefs, *cfg.get("extra_c", []), f"-I{INC_DIR}", *ginc, *common_inc]
		cxx_flags = [
			*common_flags, *CXX_ONLY_FLAGS, "-fdelayed-template-parsing",
			*gdefs, *cfg.get("extra_cxx", []), f"-I{INC_DIR}", *ginc, *common_inc,
		]

		ninja.append(f"{gname}_cflags = {qflags(c_flags)}")
		ninja.append(f"{gname}_cxxflags = {qflags(cxx_flags)}")
		ninja.append(f"rule cc_{gname}")
		ninja.append(f"  command = $cc ${gname}_cflags -MMD -MF $out.d -c $in -o $out")
		ninja.append("  depfile = $out.d")
		ninja.append("  deps = gcc")
		ninja.append(f"  description = CC({gname}) $out")
		ninja.append(f"rule cxx_{gname}")
		ninja.append(f"  command = $cxx ${gname}_cxxflags -MMD -MF $out.d -c $in -o $out")
		ninja.append("  depfile = $out.d")
		ninja.append("  deps = gcc")
		ninja.append(f"  description = CXX({gname}) $out")
		ninja.append("")

		gobj_dir = OBJ_DIR / gname
		gobj_dir.mkdir(parents=True, exist_ok=True)
		for fn in cfg["files"]:
			src = gdir / fn
			obj = gobj_dir / f"{Path(fn).stem}.obj"
			all_objs.append(obj)
			rule = f"cc_{gname}" if src.suffix.lower() == ".c" else f"cxx_{gname}"
			ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")

	# Separate gdiplusguids object (embedded in gdiplus.lib)
	guids_src = ENGINE / "gdiplusguids/imagingguds.cpp"
	guids_obj = OBJ_DIR / "gdiplusguids/imagingguds.obj"
	guids_obj.parent.mkdir(parents=True, exist_ok=True)
	guids_flags = [
		*common_flags, *CXX_ONLY_FLAGS, "-fdelayed-template-parsing",
		f"-I{ENGINE / 'gdiplusguids'}", *common_inc,
	]
	ninja.append(f"guids_cxxflags = {qflags(guids_flags)}")
	ninja.append("rule cxx_guids")
	ninja.append("  command = $cxx $guids_cxxflags -MMD -MF $out.d -c $in -o $out")
	ninja.append("  depfile = $out.d")
	ninja.append("  deps = gcc")
	ninja.append("  description = CXX(gdiplusguids) $out")
	ninja.append(f"build {esc(str(guids_obj))}: cxx_guids {esc(str(guids_src))}")

	ninja_path = GDIP_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	# Compile resources
	gdip_res = OBJ_DIR / "gdiplus.res"
	if regen_rc or not gdip_res.exists():
		compile_rc(
			ENGINE / "flat/gdiplus.rc",
			gdip_res,
			[
				ENGINE / "flat",
				TREE_GDIP / "sdkinc",
				TREE_GDIP / "privinc",
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/internal/base/inc",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE"],
			cwd=ENGINE / "flat",
		)

	# Preprocess gdiplus.def
	gdip_def = GEN_DIR / "gdiplus.def"
	preprocess_def(ENGINE / "flat/dll/gdiplus.def", gdip_def)

	# Link gdiplus.dll
	gdip_dll = OUT_DIR / "gdiplus.dll"
	gdip_imp_raw = GEN_DIR / "gdiplus_imp.lib"
	gdip_lib = LIB_DIR / "gdiplus.lib"
	rsp = GEN_DIR / "gdiplus.link.rsp"
	rsp_args = [
		"/machine:ppc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01",
		"/base:0x4EC50000", "/entry:DllMain",
		"/opt:ref", "/opt:icf",
		"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{gdip_def}",
		f"/out:{gdip_dll}",
		f"/implib:{gdip_imp_raw}",
		*(str(o) for o in all_objs),
		str(gdip_res),
		str(LIB_DIR / "msls31.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	write_if_changed(rsp, "\n".join(rsp_args) + "\n")
	subprocess.run([str(LLD_LINK), f"@{rsp}"], check=True)

	# Combine import lib + gdiplusguids
	subprocess.run(
		[str(LLVM_LIB), "/machine:ppc", f"/out:{gdip_lib}", str(gdip_imp_raw), str(guids_obj)],
		check=True,
	)

	n_imp, miss = verify_imports(gdip_dll)
	print(f"[gdiplus] OK {gdip_dll} ({gdip_dll.stat().st_size:,} B), {n_imp} imports, {len(miss)} missing")
	if miss:
		raise SystemExit(f"gdiplus.dll missing imports: {miss}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("--regen-rc", action="store_true")
	args = ap.parse_args()
	build(args.jobs, regen_rc=args.regen_rc)
	return 0


if __name__ == "__main__":
	raise SystemExit(main())
