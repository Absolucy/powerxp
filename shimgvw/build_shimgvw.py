#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for XP SP1 PowerPC shimgvw.dll (Picture and Fax Viewer)."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

SHIMG_DIR = Path(__file__).resolve().parent
BUILD_ROOT = SHIMG_DIR.parent
sys.path.insert(0, str(BUILD_ROOT / "ie"))

from ie_common import (
	BASE_DEFINES,
	C_ONLY_FLAGS,
	CLANG,
	CLANGXX,
	COMMON_WARNINGS,
	CXX_ONLY_FLAGS,
	LIB_DIR,
	LLD_LINK,
	OUT_DIR,
	SH32_DIR,
	XP_ROOT,
	compile_mc,
	compile_rc,
	esc,
	preprocess_def,
	qflags,
	stage_ci_headers,
	standard_sdk_includes,
	verify_imports,
	win_path,
	write_if_changed,
)

OBJ_DIR = SHIMG_DIR / "obj"
GEN_DIR = SHIMG_DIR / "gen"
INC_DIR = SHIMG_DIR / "inc"
ATL_DIR = SHIMG_DIR / "atl"
TREE_DIR = SHIMG_DIR / "tree"

SHIMG_SRC = XP_ROOT / "shell/ext/shimgvw"
ANNOT_SRC = XP_ROOT / "printscan/ui/annotlib"

SHIMG_SOURCES = [
	"atl.cpp", "autoplay.cpp", "docfile.cpp", "events.cpp",
	"gdithumb.cpp", "html.cpp", "htmlgen.cpp", "imgdata.cpp",
	"photoverb.cpp", "prevctrl.cpp", "prevwnd.cpp", "recompress.cpp",
	"shimgvw.cpp", "shutil.cpp", "tasks.cpp", "thumbutil.cpp",
	"zoomwnd.cpp", "seltrack.cpp", "imgprop.cpp",
]

SHIMG_MANIFEST = """\
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
<assemblyIdentity
    name="Microsoft.Windows.Shell.shimgvw"
    processorArchitecture="ppc"
    version="5.1.0.0"
    type="win32"/>
<description>Windows Picture and Fax Viewer</description>
<dependency>
    <dependentAssembly>
        <assemblyIdentity
            type="win32"
            name="Microsoft.Windows.Common-Controls"
            version="6.0.0.0"
            processorArchitecture="ppc"
            publicKeyToken="6595b64144ccf1df"
            language="*"
        />
    </dependentAssembly>
</dependency>
<dependency>
    <dependentAssembly>
        <assemblyIdentity
            type="win32"
            name="Microsoft.Windows.GdiPlus"
            version="1.0.10.0"
            processorArchitecture="ppc"
            publicKeyToken="6595b64144ccf1df"
            language="*"
        />
    </dependentAssembly>
</dependency>
</assembly>
"""

SHIMG_STUBS_C = """\
/* Optional delay-loaded / printing / htmlhelp stubs for shimgvw.dll */
typedef unsigned long DWORD;
typedef int BOOL;
typedef void *HANDLE;
typedef void *HWND;
typedef const unsigned short *LPCWSTR;
typedef unsigned short *LPWSTR;

HWND HtmlHelpW(HWND hwndCaller, LPCWSTR pszFile, unsigned int uCommand, unsigned long dwData)
{
	(void)hwndCaller; (void)pszFile; (void)uCommand; (void)dwData;
	return (HWND)0;
}

BOOL OpenPrinterW(LPWSTR pPrinterName, HANDLE *phPrinter, void *pDefault)
{
	(void)pPrinterName; (void)pDefault;
	if (phPrinter) *phPrinter = (HANDLE)0;
	return 0;
}

BOOL ClosePrinter(HANDLE hPrinter)
{
	(void)hPrinter;
	return 1;
}

long DocumentPropertiesW(HWND hWnd, HANDLE hPrinter, LPWSTR pDeviceName, void *pDevModeOutput, void *pDevModeInput, DWORD fMode)
{
	(void)hWnd; (void)hPrinter; (void)pDeviceName; (void)pDevModeOutput; (void)pDevModeInput; (void)fMode;
	return -1;
}

BOOL EnumPrintersW(DWORD Flags, LPWSTR Name, DWORD Level, void *pPrinterEnum, DWORD cbBuf, DWORD *pcbNeeded, DWORD *pcReturned)
{
	(void)Flags; (void)Name; (void)Level; (void)pPrinterEnum; (void)cbBuf;
	if (pcbNeeded) *pcbNeeded = 0;
	if (pcReturned) *pcReturned = 0;
	return 0;
}
"""


def compile_tlb(idl_path: Path, tlb_out: Path, header_out: Path) -> None:
	tlb_out.parent.mkdir(parents=True, exist_ok=True)
	# Copy pre-generated shimgvw.h from shell32 if present, else generate via midl /notlb
	sh32_hdr = SH32_DIR / "gen/shimgvw.h"
	if sh32_hdr.exists():
		write_if_changed(header_out, sh32_hdr.read_text(errors="replace"))
	cmd = [
		"widl", "-t", "-o", str(tlb_out),
		"-I", str(XP_ROOT / "shell/published/inc"),
		"-I", str(XP_ROOT / "public/sdk/inc"),
		"-I", str(XP_ROOT / "public/internal/shell/inc"),
		"-I", str(XP_ROOT / "public/internal/windows/inc"),
		"-DWIN32=300", "-D_WIN32=1", "-D_M_PPC", "-D_PPC_=1",
		str(idl_path),
	]
	r = subprocess.run(cmd, capture_output=True, text=True)
	if r.returncode != 0:
		# Fallback: widl against Wine's built-in system IDL includes
		cmd2 = [
			"widl", "-t", "-o", str(tlb_out),
			"-I", str(XP_ROOT / "shell/published/inc"),
			"-I", "/usr/include/wine/windows",
			"-I", str(XP_ROOT / "public/sdk/inc"),
			"-DWIN32=300", "-D_WIN32=1",
			str(idl_path),
		]
		r2 = subprocess.run(cmd2, capture_output=True, text=True)
		if r2.returncode != 0:
			sys.stderr.write(r.stdout + "\n" + r.stderr + "\n" + r2.stderr + "\n")
			raise SystemExit(f"widl failed for {idl_path}")


def stage_atl_and_headers() -> None:
	ATL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	# Reuse shell32's PPC-patched ATL 3.0 headers + atltmp.h from atl21
	for f in (SH32_DIR / "patched/atl30").iterdir():
		dst = ATL_DIR / f.name
		if dst.is_symlink():
			dst.unlink()
		if not dst.exists():
			dst.symlink_to(f.resolve())
	atltmp = XP_ROOT / "public/sdk/inc/atl21/atltmp.h"
	dst_tmp = ATL_DIR / "atltmp.h"
	if not dst_tmp.exists():
		dst_tmp.symlink_to(atltmp)

	# Copy annot.h as annotlib.h (per printscan/ui/annotlib/sources PASS0_PUBLISH)
	dst_annot = INC_DIR / "annotlib.h"
	if not dst_annot.exists():
		dst_annot.symlink_to(ANNOT_SRC / "annot.h")

	# Case-insensitive Gdiplus*.h forwarders (reuse same mapping as shell32)
	for f in (XP_ROOT / "public/sdk/inc/gdiplus").iterdir():
		if f.is_file() and f.suffix.lower() == ".h":
			pass
	for alias, target in {
		"Stdio.h": "stdio.h",
		"gdiplusImaging.h": "gdiplusimaging.h",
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

	# Patch cfdefs.h for explicit &CClassFactory::Method member function pointers
	cf_txt = (XP_ROOT / "shell/inc/cfdefs.h").read_text(errors="replace").replace(
		"const IClassFactoryVtbl c_CFVtbl = {\n"
		"    CClassFactory::QueryInterface,  \n"
		"    CClassFactory::AddRef, \n"
		"    CClassFactory::Release,\n"
		"    CClassFactory::CreateInstance,\n"
		"    CClassFactory::LockServer\n"
		"};",
		"const IClassFactoryVtbl c_CFVtbl = {\n"
		"    &CClassFactory::QueryInterface,\n"
		"    &CClassFactory::AddRef,\n"
		"    &CClassFactory::Release,\n"
		"    &CClassFactory::CreateInstance,\n"
		"    &CClassFactory::LockServer\n"
		"};",
	)
	write_if_changed(INC_DIR / "cfdefs.h", cf_txt)

	# Symlink shimgvw sources into TREE_DIR with patched prevctrl.h so quoted includes resolve cleanly
	TREE_DIR.mkdir(parents=True, exist_ok=True)
	for f in SHIMG_SRC.iterdir():
		if not f.is_file() or f.name.lower() == "prevctrl.h":
			continue
		dst = TREE_DIR / f.name
		if dst.is_symlink():
			if dst.resolve() != f.resolve():
				dst.unlink()
				dst.symlink_to(f)
		elif not dst.exists():
			dst.symlink_to(f)
	pc_txt = (SHIMG_SRC / "prevctrl.h").read_text(errors="replace").replace(
		"public IProvideClassInfo2Impl<&CLSID_Preview, NULL, &LIBID_PREVIEWLib>,",
		"public IProvideClassInfo2Impl<&CLSID_Preview, (const IID*)NULL, &LIBID_PREVIEWLib>,",
	)
	for nm in ("prevctrl.h", "prevCtrl.h", "PrevCtrl.h"):
		write_if_changed(TREE_DIR / nm, pc_txt)
		write_if_changed(INC_DIR / nm, pc_txt)

	stage_ci_headers(
		[SHIMG_SRC, ANNOT_SRC],
		[
			SHIMG_SRC,
			ANNOT_SRC,
			ATL_DIR,
			XP_ROOT / "shell/inc",
			XP_ROOT / "shell/shell32",
			XP_ROOT / "public/sdk/inc",
			XP_ROOT / "public/internal/shell/inc",
			XP_ROOT / "public/internal/printscan/inc",
		],
		INC_DIR,
	)


def build(jobs: int, regen_rc: bool = False) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	stage_atl_and_headers()

	# Generate extmsg.h / extmsg.rc from extmsg.mc
	if regen_rc or not (GEN_DIR / "extmsg.h").exists():
		compile_mc(SHIMG_SRC / "extmsg.mc", GEN_DIR)

	# Generate shimgvw.tlb + shimgvw.h from shimgvw.idl
	tlb_path = GEN_DIR / "shimgvw.tlb"
	hdr_path = GEN_DIR / "shimgvw.h"
	if regen_rc or not tlb_path.exists():
		compile_tlb(XP_ROOT / "shell/published/inc/shimgvw.idl", tlb_path, hdr_path)

	# Stage selfreg.inx as shimgvw_selfreg.inf
	selfreg_inf = GEN_DIR / "shimgvw_selfreg.inf"
	write_if_changed(selfreg_inf, (SHIMG_SRC / "selfreg.inx").read_text(errors="replace"))

	# Write manifest and wrapper RC (embeds manifest as resource 123)
	write_if_changed(GEN_DIR / "shimgvw.manifest", SHIMG_MANIFEST)
	write_if_changed(
		GEN_DIR / "shimgvw_wrap.rc",
		'#include "shimgvw.rc"\n123 24 "shimgvw.manifest"\n',
	)
	stubs_c = GEN_DIR / "shimgvw_stubs.c"
	write_if_changed(stubs_c, SHIMG_STUBS_C)

	dcr_defs = [
		"-DDCR_USE_NEW_105760", "-DDCR_USE_NEW_127084", "-DDCR_USE_NEW_135429",
		"-DDCR_USE_NEW_140782", "-DDCR_USE_NEW_140855", "-DDCR_USE_NEW_140857",
		"-DDCR_USE_NEW_140861", "-DDCR_USE_NEW_145135", "-DDCR_USE_NEW_145138",
		"-DDCR_USE_NEW_145139", "-DDCR_USE_NEW_145804", "-DDCR_USE_NEW_146933",
		"-DDCR_USE_NEW_152154",
	]

	common_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DUNICODE", "-D_UNICODE", "-D_COMCTL32_", "-D_COMDLG32_",
		"-D_ATL_STATIC_REGISTRY",
		*dcr_defs,
		*COMMON_WARNINGS,
	]

	inc_flags = [
		f"-I{GEN_DIR}",
		f"-I{INC_DIR}",
		f"-I{ATL_DIR}",
		f"-I{SH32_DIR / 'patched/inc_shell'}",
		f"-I{SHIMG_SRC}",
		f"-I{ANNOT_SRC}",
		f"-I{SH32_DIR / 'gen'}",
		f"-I{XP_ROOT / 'shell/inc'}",
		f"-I{XP_ROOT / 'shell/shell32'}",
		f"-I{XP_ROOT / 'public/sdk/inc/gdiplus'}",
		f"-I{XP_ROOT / 'public/internal/printscan/inc'}",
		*standard_sdk_includes(),
	]

	c_flags = [*common_flags, *C_ONLY_FLAGS, *inc_flags]
	cxx_flags = [*common_flags, *CXX_ONLY_FLAGS, "-fdelayed-template-parsing", *inc_flags]

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"cflags = {qflags(c_flags)}",
		f"cxxflags = {qflags(cxx_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(shimgvw) $out",
		"rule cxx",
		"  command = $cxx $cxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(shimgvw) $out",
		"",
	]

	objs: list[Path] = []
	for fn in SHIMG_SOURCES:
		src = TREE_DIR / fn
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")

	annot_obj = OBJ_DIR / "annot.obj"
	objs.append(annot_obj)
	ninja.append(f"build {esc(str(annot_obj))}: cxx {esc(str(ANNOT_SRC / 'annot.cpp'))}")

	stubs_obj = OBJ_DIR / "shimgvw_stubs.obj"
	objs.append(stubs_obj)
	ninja.append(f"build {esc(str(stubs_obj))}: cc {esc(str(stubs_c))}")

	ninja_path = SHIMG_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "shimgvw.res"
	if regen_rc or not res_out.exists():
		compile_rc(
			GEN_DIR / "shimgvw_wrap.rc",
			res_out,
			[
				GEN_DIR,
				SHIMG_SRC,
				XP_ROOT / "shell/inc",
				XP_ROOT / "public/internal/shell/inc",
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
				XP_ROOT / "public/internal/base/inc",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE"],
			cwd=SHIMG_SRC,
		)

	def_out = GEN_DIR / "shimgvw.def"
	preprocess_def(SHIMG_SRC / "shimgvw.def", def_out)

	out_dll = OUT_DIR / "shimgvw.dll"
	out_lib = LIB_DIR / "shimgvw.lib"
	rsp = GEN_DIR / "shimgvw.link.rsp"
	rsp_args = [
		"/machine:ppc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01",
		"/base:0x73B10000", "/entry:DllMain",
		"/opt:ref", "/opt:icf",
		"/dynamicbase:no", "/nxcompat:no", "/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{def_out}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*(str(o) for o in objs),
		str(res_out),
		str(SH32_DIR / "obj/lib_shfusion.lib"),
		str(SH32_DIR / "obj/lib_stock.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "shell32p.lib"),
		str(LIB_DIR / "uxtheme.lib"),
		str(LIB_DIR / "gdiplus.lib"),
		str(LIB_DIR / "urlmon.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	write_if_changed(rsp, "\n".join(rsp_args) + "\n")
	subprocess.run([str(LLD_LINK), f"@{rsp}"], check=True)
	n_imp, miss = verify_imports(out_dll)
	print(f"[shimgvw] OK {out_dll} ({out_dll.stat().st_size:,} B), {n_imp} imports, {len(miss)} missing")
	if miss:
		raise SystemExit(f"shimgvw.dll missing imports: {miss}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("--regen-rc", action="store_true")
	args = ap.parse_args()
	build(args.jobs, regen_rc=args.regen_rc)
	return 0


if __name__ == "__main__":
	raise SystemExit(main())
