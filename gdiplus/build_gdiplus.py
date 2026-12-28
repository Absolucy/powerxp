#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for XP SP1 PowerPC gdiplus.dll and gdiplus.lib."""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import publish, stage_component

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
INC_DIR = GEN_DIR / "include"
COMPAT_DIR = GDIP_DIR / "compat"
SHIMS_DIR = GDIP_DIR / "shims"
TREE_DIR = GEN_DIR / "tree"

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
	layer = stage_component(BUILD_ROOT, XP_ROOT, "gdiplus")
	# 1. Mirror windows/advcore/gdiplus/{engine,sdkinc,ddkinc,privinc} as directories of file symlinks
	for sub in ("engine", "sdkinc", "ddkinc", "privinc"):
		src_root = GDIP_ROOT / sub
		dst_root = TREE_GDIP / sub
		for dirpath, dirnames, filenames in os.walk(src_root):
			rel = Path(dirpath).relative_to(src_root)
			out_d = dst_root / rel
			out_d.mkdir(parents=True, exist_ok=True)
			for fn in filenames:
				src = Path(dirpath) / fn
				patched = layer / src.relative_to(XP_ROOT)
				ensure_symlink(out_d / fn, patched if patched.is_file() else src)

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

	for name in ("cliumpd.h", "local.h"):
		publish(layer / "windows/core/ntgdi/client" / name, INC_DIR / name)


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

	layout = esc(str(OUT_DIR / "components/gdiplus.layers"))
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
			ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))} | {layout}")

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
	ninja.append(f"build {esc(str(guids_obj))}: cxx_guids {esc(str(guids_src))} | {layout}")

	ninja_path = GDIP_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	# Compile resources
	gdip_res = OBJ_DIR / "gdiplus.res"
	if regen_rc or not gdip_res.exists() or (ENGINE / "flat/gdiplus.rc").stat().st_mtime_ns > gdip_res.stat().st_mtime_ns:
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
