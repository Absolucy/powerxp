#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Paint (gdiplus.dll consumer) on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

APPS_DIR = Path(__file__).resolve().parent
BUILD_ROOT = APPS_DIR.parent
sys.path.insert(0, str(BUILD_ROOT / "ie"))

from ie_common import (
	publish,
	stage_support,
	BASE_DEFINES,
	CLANGXX,
	COMMON_WARNINGS,
	CXX_ONLY_FLAGS,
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

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
MP_SRC = REACTOS_ROOT / "base/applications/mspaint"
ROS_ATL = REACTOS_ROOT / "sdk/lib/atl"
ROS_INC = REACTOS_ROOT / "sdk/include/reactos"

MOD_DIR = APPS_DIR / "mspaint"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = GEN_DIR / "inc"
ATL_DIR = GEN_DIR / "atl"

MP_SOURCES = [
	"canvas.cpp", "dialogs.cpp", "dib.cpp", "drawing.cpp",
	"fullscreen.cpp", "history.cpp", "main.cpp", "miniature.cpp",
	"mouse.cpp", "palette.cpp", "palettemodel.cpp", "registry.cpp",
	"selectionmodel.cpp", "sizebox.cpp", "textedit.cpp", "toolbox.cpp",
	"toolsettings.cpp", "toolsmodel.cpp",
]

def stage_atl() -> None:
	sources = stage_support("mspaint", GEN_DIR)
	# Keep ReactOS ATL's quoted includes in a single directory.
	for src in ROS_ATL.glob("*.h"):
		patched = sources / "@reactos/sdk/lib/atl" / src.name
		publish(patched if patched.exists() else src, ATL_DIR / src.name)

	# GDI+ headers are case-sensitive on the build host.
	for alias, target in {
		"GdiplusBase.h": "gdiplusbase.h",
		"GdiplusBitmap.h": "gdiplusbitmap.h",
		"GdiplusBrush.h": "gdiplusbrush.h",
		"GdiplusCachedBitmap.h": "gdipluscachedbitmap.h",
		"GdiplusColor.h": "gdipluscolor.h",
		"GdiplusColorMatrix.h": "gdipluscolormatrix.h",
		"GdiplusEnums.h": "gdiplusenums.h",
		"GdiplusFlat.h": "gdiplusflat.h",
		"GdiplusFont.h": "gdiplusfont.h",
		"GdiplusFontCollection.h": "gdiplusfontcollection.h",
		"GdiplusFontFamily.h": "gdiplusfontfamily.h",
		"GdiplusGpStubs.h": "gdiplusgpstubs.h",
		"GdiplusGraphics.h": "gdiplusgraphics.h",
		"GdiplusHeaders.h": "gdiplusheaders.h",
		"GdiplusImageAttributes.h": "gdiplusimageattributes.h",
		"GdiplusImageCodec.h": "gdiplusimagecodec.h",
		"GdiplusImaging.h": "gdiplusimaging.h",
		"GdiplusInit.h": "gdiplusinit.h",
		"GdiplusLineCaps.h": "gdipluslinecaps.h",
		"GdiplusMatrix.h": "gdiplusmatrix.h",
		"GdiplusMem.h": "gdiplusmem.h",
		"GdiplusMetaHeader.h": "gdiplusmetaheader.h",
		"GdiplusMetafile.h": "gdiplusmetafile.h",
		"GdiplusPath.h": "gdipluspath.h",
		"GdiplusPen.h": "gdipluspen.h",
		"GdiplusPixelFormats.h": "gdipluspixelformats.h",
		"GdiplusRegion.h": "gdiplusregion.h",
		"GdiplusStringFormat.h": "gdiplusstringformat.h",
		"GdiplusTypes.h": "gdiplustypes.h",
	}.items():
		write_if_changed(INC_DIR / alias, f"#include <{target}>\n")


def build(jobs: int, regen_rc: bool = False) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	stage_atl()

	crt_cpp = GEN_DIR / "mp_crt.cpp"

	cxx_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fdelayed-template-parsing",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DUNICODE", "-D_UNICODE", "-DINITGUID", "-D__REACTOS__", "-D_ATL_NO_EXCEPTIONS",
		*COMMON_WARNINGS,
		*CXX_ONLY_FLAGS,
		f"-include{INC_DIR / 'mp_compat.h'}",
		f"-I{INC_DIR}",
		f"-I{ATL_DIR}",
		f"-I{REACTOS_ROOT / 'sdk/include/vcruntime'}",
		f"-I{ROS_INC}",
		f"-I{MP_SRC}",
		f"-I{XP_ROOT / 'public/sdk/inc/gdiplus'}",
		*standard_sdk_includes(),
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cxx = {CLANGXX}",
		f"cxxflags = {qflags(cxx_flags)}",
		"",
		"rule cxx",
		"  command = $cxx $cxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(mspaint) $out",
		"",
	]

	objs: list[Path] = []
	for fn in MP_SOURCES:
		src = MP_SRC / fn
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")

	crt_obj = OBJ_DIR / "mp_crt.obj"
	objs.append(crt_obj)
	ninja.append(f"build {esc(str(crt_obj))}: cxx {esc(str(crt_cpp))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "mspaint.res"
	if regen_rc or not res_out.exists() or any(
		(GEN_DIR / name).stat().st_mtime_ns > res_out.stat().st_mtime_ns
		for name in ("mspaint.rc", "mspaint.manifest")
	):
		compile_rc(
			GEN_DIR / "mspaint.rc",
			res_out,
			[
				GEN_DIR,
				MP_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/internal/base/inc",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE", "LANGUAGE_EN_US"],
			cwd=MP_SRC,
		)

	out_exe = OUT_DIR / "mspaint.exe"
	rsp = GEN_DIR / "mspaint.link.rsp"
	rsp_args = [
		"/machine:ppc", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01",
		"/base:0x01000000", "/entry:wWinMainCRTStartup",
		"/stack:1048576,16384",
		"/opt:ref", "/opt:icf",
		"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/out:{out_exe}",
		*(str(o) for o in objs),
		str(res_out),
		str(LIB_DIR / "gdiplus.lib"),
		str(LIB_DIR / "comdlg32.lib"),
		str(LIB_DIR / "comctl32.lib"),
		str(LIB_DIR / "shlwapi.lib"),
		str(LIB_DIR / "shell32.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "rpcrt4.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32p.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	write_if_changed(rsp, "\n".join(rsp_args) + "\n")
	subprocess.run([str(LLD_LINK), f"@{rsp}"], check=True)
	n_imp, miss = verify_imports(out_exe)
	print(f"[mspaint] OK {out_exe} ({out_exe.stat().st_size:,} B), {n_imp} imports, {len(miss)} missing")
	if miss:
		raise SystemExit(f"mspaint.exe missing imports: {miss}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("--regen-rc", action="store_true")
	args = ap.parse_args()
	build(args.jobs, regen_rc=args.regen_rc)
	return 0


if __name__ == "__main__":
	raise SystemExit(main())
