#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for XP SP1 PowerPC DirectX core (dxgthk.sys, dxg.sys, dciman32.dll)."""

from __future__ import annotations

import argparse
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

DX_DIR = Path(__file__).resolve().parent
HARNESS_DIR = DX_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"
WIN32K_OVERLAY = HARNESS_DIR / "win32k/overlay"
WIN32K_GEN = HARNESS_DIR / "win32k/gen"
DRV_HEADERS = OUT_DIR / "components/driver-headers"
OBJ_DIR = DX_DIR / "obj"

BASE_COMMON_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-fno-delete-null-pointer-checks",
	"-ftrivial-auto-var-init=zero",
	"-O2",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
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
	"-Wno-multichar",
	"-Wno-pointer-sign",
	"-Wno-parentheses",
	"-Wno-switch",
	"-Wno-unused-value",
	"-Wno-macro-redefined",
	"-Wno-inconsistent-dllimport",
	"-Wno-dll-attribute-on-redeclaration",
	"-Wno-microsoft-include",
	"-Wno-extra-tokens",
	"-Wno-#pragma-messages",
	"-Wno-pointer-integer-compare",
]

C_FLAGS = BASE_COMMON_FLAGS + [
	"-std=gnu89",
	"-fasync-exceptions",
	"-DLANGUAGE_C",
]

# Match win32k: disable C++ EH while keeping async SEH for __try/__except probes.
CXX_FLAGS = BASE_COMMON_FLAGS + [
	"-x",
	"c++",
	"-std=gnu++98",
	"-fno-exceptions",
	"-Xclang",
	"-fasync-exceptions",
	"-fno-rtti",
	"-fms-extensions",
	"-fms-compatibility",
	"-D_huge=",
	"-Wno-writable-strings",
	"-Wno-narrowing",
	"-Wno-c++11-narrowing",
	"-Wno-register",
	"-Wno-invalid-offsetof",
	"-Wno-delete-non-virtual-dtor",
	"-Wno-microsoft-cast",
	"-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-template",
	"-Wno-microsoft-include",
	"-Wno-microsoft-unqualified-friend",
	"-Wno-extra-tokens",
	"-Wno-deprecated-declarations",
	"-Wno-conversion-null",
	"-Wno-return-type-c-linkage",
]

DXG_SRCS = [
	"d3d.cxx",
	"ddagp.cxx",
	"ddagpnt.cxx",
	"ddguids.c",
	"ddheap.cxx",
	"ddheapl.cxx",
	"ddheapr.cxx",
	"ddhmgr.cxx",
	"ddraw.cxx",
	"ddvpe.cxx",
	"debugko.cxx",
	"dxg.cxx",
]

DDRAW_MAIN_SRCS = [
	"_dpf.c",
	"_memallo.c",
	"apphack.c",
	"classfac.c",
	"cliprgn.c",
	"ddcallbk.c",
	"ddclip.c",
	"ddcolor.c",
	"ddcreate.c",
	"ddcsurf.c",
	"dddefwp.c",
	"ddesurf.c",
	"ddfake.c",
	"ddgamma.c",
	"ddiunk.c",
	"ddmodent.c",
	"ddpal.c",
	"ddraw.c",
	"ddrefrsh.c",
	"ddrestor.c",
	"ddsacc.c",
	"ddsatch.c",
	"ddsblt.c",
	"ddsckey.c",
	"ddsiunk.c",
	"ddsover.c",
	"ddsurf.c",
	"ddvp.c",
	"ddmc.c",
	"dllmain.c",
	"drvinfo.c",
	"init.cpp",
	"ddkernel.c",
	"misc.c",
	"private.c",
]

BLITLIB_SRCS = [
	"bitblt.cxx",
	"blt1616.cxx",
	"blt2424.cxx",
	"blt0101.cxx",
	"bt24p24p.cxx",
	"blt0808.cxx",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def kernel_inc_flags() -> list[str]:
	dirs = [
		DX_DIR / "inc",
		XP_ROOT / "windows/core/dxkernel/dxg",
		XP_ROOT / "windows/core/dxkernel/inc",
		WIN32K_OVERLAY / "inc",
		WIN32K_GEN,
		GEN_DIR / "inc",
		WIN32K_OVERLAY / "windows/core/w32inc",
		WIN32K_OVERLAY / "windows/core/ntgdi/inc",
		WIN32K_OVERLAY / "windows/core/dxkernel/inc",
		XP_ROOT / "multimedia/directx/dxg",
		XP_ROOT / "multimedia/directx/inc",
		DRV_HEADERS / "public/ddk/inc",
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "base/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/internal/windows/inc",
		XP_ROOT / "public/internal/drivers/inc",
		XP_ROOT / "public/internal/multimedia/inc",
		SRC_DIR / "public/halkit/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc",
		XP_ROOT / "public/sdk/inc",
	]
	return [f"-I{d}" for d in dirs]


def dci_inc_flags() -> list[str]:
	dirs = [
		XP_ROOT / "windows/core/ntgdi/dciman",
		XP_ROOT / "windows/core/ntgdi/inc",
		XP_ROOT / "windows/core/ntgdi/client",
		XP_ROOT / "multimedia/directx/dxg/dd/ddraw/inc",
		XP_ROOT / "multimedia/directx/inc",
		GEN_DIR,
		GEN_DIR / "inc",
		SRC_DIR / "public/internal/windows/inc",
		XP_ROOT / "public/internal/multimedia/inc",
		SRC_DIR / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc",
	]
	return [f"-I{d}" for d in dirs]


def stage_patched_dciman() -> Path:
	gen_dir = DX_DIR / "gen"
	gen_dir.mkdir(parents=True, exist_ok=True)
	dst = gen_dir / "dciman.c"
	src = XP_ROOT / "windows/core/ntgdi/dciman/dciman.c"
	text = src.read_text(errors="replace")
	fixed = text.replace(
		'(FARPROC)pfnEnum = GetProcAddress(h, "EnumDisplayDevicesW");',
		'*(FARPROC *)&pfnEnum = GetProcAddress(h, "EnumDisplayDevicesW");',
		1,
	)
	if fixed == text:
		raise RuntimeError("Expected lvalue cast pattern not found in dciman.c")
	if not dst.exists() or dst.read_text(errors="replace") != fixed:
		dst.write_text(fixed)
	return dst


def ddraw_inc_flags() -> list[str]:
	dx_root = XP_ROOT / "multimedia/directx"
	dirs = [
		DX_DIR / "gen/ddraw_main",
		DX_DIR / "gen/blitlib",
		DX_DIR / "ddraw_inc",
		dx_root / "dxg/dd/ddraw/main",
		dx_root / "dxg/dd/ddraw/inc",
		dx_root / "dxg/dd/ddraw/ddhelp",
		dx_root / "dxg/dd/ddraw/blitlib",
		dx_root / "dxg/inc",
		dx_root / "dxg/misc",
		dx_root / "dxg/d3d8/inc",
		dx_root / "inc",
		XP_ROOT / "windows/core/ntgdi/inc",
		GEN_DIR,
		GEN_DIR / "inc",
		SRC_DIR / "public/internal/windows/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/multimedia/inc",
		SRC_DIR / "public/oak/inc",
		XP_ROOT / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc",
		SRC_DIR / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc/crt",
	]
	return [f"-I{d}" for d in dirs]


def stage_patched_ddraw() -> tuple[Path, Path]:
	dd_main_src = XP_ROOT / "multimedia/directx/dxg/dd/ddraw/main"
	blit_src = XP_ROOT / "multimedia/directx/dxg/dd/ddraw/blitlib"
	dd_main_gen = DX_DIR / "gen/ddraw_main"
	blit_gen = DX_DIR / "gen/blitlib"
	dd_main_gen.mkdir(parents=True, exist_ok=True)
	blit_gen.mkdir(parents=True, exist_ok=True)

	def write_if_changed(dst: Path, text: str) -> None:
		if dst.is_symlink():
			dst.unlink()
		if not dst.exists() or dst.read_text(errors="replace") != text:
			dst.write_text(text)

	def sync_dir_symlinks(src_dir: Path, dst_dir: Path, overrides: set[str]) -> None:
		for item in src_dir.iterdir():
			if item.is_dir() or item.name in overrides:
				continue
			link = dst_dir / item.name
			if link.is_symlink():
				if link.resolve() == item.resolve():
					continue
				link.unlink()
			elif link.exists():
				link.unlink()
			link.symlink_to(item)

	patches: dict[str, list[tuple[str, str]]] = {
		"ddrawpr.h": [
			(
				"(int) pdrv->dwSurfaceLockCount += (int) (cnt);",
				"pdrv->dwSurfaceLockCount = (DWORD)((int)pdrv->dwSurfaceLockCount + (int)(cnt));",
			),
			(
				"#define VALID_RGNDATA_PTR( ptr )        1",
				"#define VALID_RGNDATA_PTR( ptr, size )  1",
			),
			(
				"extern HRESULT EXTERN_DDAPI DD_Clipper_QueryInterface( LPVOID lpDDClipper, REFIID riid, LPVOID FAR * ppvObj );",
				"extern HRESULT EXTERN_DDAPI DD_Clipper_QueryInterface( LPDIRECTDRAWCLIPPER lpDDClipper, REFIID riid, LPVOID FAR * ppvObj );",
			),
			(
				"extern ULONG   EXTERN_DDAPI DD_Clipper_AddRef( LPVOID lpDDClipper );",
				"extern ULONG   EXTERN_DDAPI DD_Clipper_AddRef( LPDIRECTDRAWCLIPPER lpDDClipper );",
			),
			(
				"extern ULONG   EXTERN_DDAPI DD_Clipper_Release( LPVOID lpDDClipper );",
				"extern ULONG   EXTERN_DDAPI DD_Clipper_Release( LPDIRECTDRAWCLIPPER lpDDClipper );",
			),
			(
				"extern HRESULT EXTERN_DDAPI DD_Surface_QueryInterface( LPVOID lpDDSurface, REFIID riid, LPVOID FAR * ppvObj );",
				"extern HRESULT EXTERN_DDAPI DD_Surface_QueryInterface( LPDIRECTDRAWSURFACE lpDDSurface, REFIID riid, LPVOID FAR * ppvObj );",
			),
			(
				"extern ULONG   EXTERN_DDAPI DD_Surface_AddRef( LPVOID lpDDSurface );",
				"extern ULONG   EXTERN_DDAPI DD_Surface_AddRef( LPDIRECTDRAWSURFACE lpDDSurface );",
			),
			(
				"extern ULONG   EXTERN_DDAPI DD_Surface_Release( LPVOID lpDDSurface );",
				"extern ULONG   EXTERN_DDAPI DD_Surface_Release( LPDIRECTDRAWSURFACE lpDDSurface );",
			),
			(
				"extern HRESULT EXTERN_DDAPI DD_Gamma_GetGammaRamp(LPDIRECTDRAWGAMMACONTROL lpDDGC, DWORD dwFlags, LPVOID lpGammaTable );",
				"extern HRESULT EXTERN_DDAPI DD_Gamma_GetGammaRamp(LPDIRECTDRAWGAMMACONTROL lpDDGC, DWORD dwFlags, LPDDGAMMARAMP lpGammaTable );",
			),
			(
				"extern HRESULT EXTERN_DDAPI DD_Gamma_SetGammaRamp(LPDIRECTDRAWGAMMACONTROL lpDDGC, DWORD dwFlags, LPVOID lpGammaTable );",
				"extern HRESULT EXTERN_DDAPI DD_Gamma_SetGammaRamp(LPDIRECTDRAWGAMMACONTROL lpDDGC, DWORD dwFlags, LPDDGAMMARAMP lpGammaTable );",
			),
		],
		"ddgamma.c": [
			("(HDC) pdrv_lcl->hDC = DD_CreateDC(", "pdrv_lcl->hDC = (ULONG_PTR)DD_CreateDC("),
			("(HDC) pdrv_lcl->hDC = hdcTemp;", "pdrv_lcl->hDC = (ULONG_PTR)hdcTemp;"),
		],
		"ddraw.c": [
			("(HWND) this_lcl->hWnd = hWnd;", "this_lcl->hWnd = (ULONG_PTR)hWnd;"),
			("(HWND) this_lcl->hFocusWnd = hWnd;", "this_lcl->hFocusWnd = (ULONG_PTR)hWnd;"),
		],
		"ddclip.c": [
			("(HWND) this->hWnd = hWnd;", "this->hWnd = (ULONG_PTR)hWnd;"),
		],
		"ddcreate.c": [
			('(FARPROC)pfnEnumDisplayDevices = GetProcAddress(h,"EnumDisplayDevicesA");', '*(FARPROC *)&pfnEnumDisplayDevices = GetProcAddress(h,"EnumDisplayDevicesA");'),
			('(FARPROC)pfnChangeDisplaySettingsExA = GetProcAddress(h,"ChangeDisplaySettingsExA");', '*(FARPROC *)&pfnChangeDisplaySettingsExA = GetProcAddress(h,"ChangeDisplaySettingsExA");'),
			("(HDC) pdrv_lcl->hDC = hdc_dd;", "pdrv_lcl->hDC = (ULONG_PTR)hdc_dd;"),
		],
	}

	main_overrides = set(patches.keys()) | {"_dpf.c", "_memallo.c"}
	sync_dir_symlinks(dd_main_src, dd_main_gen, main_overrides)

	write_if_changed(dd_main_gen / "_dpf.c", '#include "ddrawpr.h"\n#include "dpf.c"\n')
	write_if_changed(
		dd_main_gen / "_memallo.c",
		'#include "ddrawpr.h"\n#ifndef WIN95\n#define __DXGUSEALLOC\n#endif\n#include "memalloc.c"\n',
	)
	for fname, repls in patches.items():
		text = (dd_main_src / fname).read_text(errors="replace")
		for old, new in repls:
			if old not in text:
				raise RuntimeError(f"Expected patch anchor not found in {fname}: {old}")
			text = text.replace(old, new)
		write_if_changed(dd_main_gen / fname, text)

	blit_overrides = {"ntblt.h", "BitBlt.h"}
	sync_dir_symlinks(blit_src, blit_gen, blit_overrides)
	write_if_changed(blit_gen / "BitBlt.h", '#pragma once\n#include "bitblt.h"\n')
	write_if_changed(
		blit_gen / "ntblt.h",
		"#pragma once\n#include <stddef.h>\n#include <string.h>\n#include <stdarg.h>\n#include <stdio.h>\n"
		"#include <windef.h>\n#include <winerror.h>\n#include <wingdi.h>\n"
		"#include <winnt.h>\n#include <winbase.h>\n#include <winuser.h>\n",
	)

	return dd_main_gen, blit_gen


def stage_ddraw_def() -> Path:
	gen_dir = DX_DIR / "gen"
	gen_dir.mkdir(parents=True, exist_ok=True)
	dst = gen_dir / "ddraw.def"
	src = XP_ROOT / "multimedia/directx/dxg/dd/ddraw/ddraw/daytona/ddraw_nt.def"
	out_lines: list[str] = []
	in_sections = False
	for line in src.read_text(errors="replace").splitlines():
		stripped = line.strip()
		if stripped == "SECTIONS":
			in_sections = True
			continue
		if stripped == "EXPORTS":
			in_sections = False
		if not in_sections:
			out_lines.append(line)
	text = "\n".join(out_lines) + "\n"
	if not dst.exists() or dst.read_text(errors="replace") != text:
		dst.write_text(text)
	return dst


def write_ninja() -> Path:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "dxgthk").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "dxg").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "dciman32").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "ddraw").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "blitlib").mkdir(parents=True, exist_ok=True)
	(OBJ_DIR / "ddtest").mkdir(parents=True, exist_ok=True)

	k_incs = kernel_inc_flags()
	dxgthk_cflags = C_FLAGS + [
		"-D_NTDRIVER_=1",
		"-DDXKERNEL_BUILD",
		"-DDX_REDIRECTION",
		"-DLANGPACK",
	] + k_incs

	dxg_defs = [
		"-DNTOS_KERNEL_RUNTIME=1",
		"-D_NTDRIVER_=1",
		"-D_NTSYSTEM_DRIVER_=1",
		"-DNO_INTERLOCKED_INTRINSICS=1",
		"-DDXKERNEL_BUILD",
		"-DDXG_BUILD",
		"-DLANGPACK",
	]
	dxg_cflags = C_FLAGS + dxg_defs + k_incs
	dxg_cxxflags = CXX_FLAGS + dxg_defs + k_incs

	dci_cflags = C_FLAGS + [
		"-D_WIN32",
		"-DWIN32",
		"-DNT",
		"-DUNICODE",
		"-D_UNICODE",
	] + dci_inc_flags()

	dd_defs = [
		"-D_WIN32",
		"-DWIN32",
		"-DNT",
		"-DIS_32",
		"-DMSBUILD",
		"-DDIRECT3D_VERSION=0x0800",
		"-D_NOCSECT_TYPE",
		"-D_NO_ENUM",
		"-DWIN16_SEPARATE",
		"-DUSE_CRITSECTS",
		"-DNEW_DPF",
		"-DNO_DDHELP",
	]
	dd_incs = ddraw_inc_flags()
	ddraw_cflags = C_FLAGS + dd_defs + dd_incs
	ddraw_cxxflags = CXX_FLAGS + dd_defs + dd_incs
	blit_cxxflags = CXX_FLAGS + [
		"-D_WIN32",
		"-DWIN32",
		"-DNT",
		"-DIS_32",
		"-DMSBUILD",
		"-DDIRECT3D_VERSION=0x0800",
	] + dd_incs

	dxgthk_def = XP_ROOT / "windows/core/dxkernel/dxgthk/dxgthk.def"
	dxg_def = XP_ROOT / "windows/core/dxkernel/dxg/dxg.def"
	dci_def = XP_ROOT / "windows/core/ntgdi/dciman/dciman32.def"
	ddraw_def = stage_ddraw_def()

	dxgthk_out = OUT_DIR / "dxgthk.sys"
	dxgthk_lib = LIB_DIR / "dxgthk.lib"
	dxg_out = OUT_DIR / "dxg.sys"
	dci_out = OUT_DIR / "dciman32.dll"
	dci_lib = LIB_DIR / "dciman32.lib"
	ddraw_out = OUT_DIR / "ddraw.dll"
	ddraw_lib = LIB_DIR / "ddraw.lib"
	ddtest_out = OUT_DIR / "ddtest.exe"

	dxgthk_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0xBFC00000",
		"/entry:DriverEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{dxgthk_def}",
		f"/implib:{dxgthk_lib}",
	]
	dxg_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/base:0xBFC10000",
		"/entry:DriverEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/merge:PAGECONST=PAGE",
		"/merge:INITCONST=INIT",
		"/merge:INITDATA=INIT",
		"/section:.text,erp",
		"/section:.data,rwp",
		"/section:.pdata,rp",
		"/section:INIT,erwd",
		f"/def:{dxg_def}",
	]
	dci_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/dll",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/base:0x73BC0000",
		"/entry:DciDllInitialize",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{dci_def}",
		f"/implib:{dci_lib}",
	]
	ddraw_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/dll",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/base:0x73760000",
		"/entry:DllMain",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{ddraw_def}",
		f"/implib:{ddraw_lib}",
	]
	ddtest_cflags = C_FLAGS + [
		"-D_WIN32",
		"-DWIN32",
		"-DNT",
		f"-I{SRC_DIR / 'public/sdk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'public/sdk/inc/crt'}",
	]
	ddtest_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:console,5.01",
		"/version:5.01",
		"/entry:mainCRTStartup",
		"/stack:1048576,1048576",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
	]

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"lld_link = {LLD_LINK}",
		f"dxgthk_cflags = {qflags(dxgthk_cflags)}",
		f"dxg_cflags = {qflags(dxg_cflags)}",
		f"dxg_cxxflags = {qflags(dxg_cxxflags)}",
		f"dci_cflags = {qflags(dci_cflags)}",
		f"ddraw_cflags = {qflags(ddraw_cflags)}",
		f"ddraw_cxxflags = {qflags(ddraw_cxxflags)}",
		f"blit_cxxflags = {qflags(blit_cxxflags)}",
		f"ddtest_cflags = {qflags(ddtest_cflags)}",
		f"dxgthk_lflags = {qflags(dxgthk_lflags)}",
		f"dxg_lflags = {qflags(dxg_lflags)}",
		f"dci_lflags = {qflags(dci_lflags)}",
		f"ddraw_lflags = {qflags(ddraw_lflags)}",
		f"ddtest_lflags = {qflags(ddtest_lflags)}",
		"",
		"rule cc",
		"  command = $clang $cflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule link",
		"  command = $lld_link $lflags /out:$out $in $libs",
		"  description = LINK $out",
		"",
	]

	# dxgthk.sys
	dxgthk_src = XP_ROOT / "windows/core/dxkernel/dxgthk/dxgthk.c"
	dxgthk_obj = OBJ_DIR / "dxgthk/dxgthk.obj"
	dxgthk_libs = f"{esc(str(LIB_DIR / 'win32k.lib'))} {esc(str(LIB_DIR / 'libcntpr.lib'))}"
	lines += [
		f"build {esc(str(dxgthk_obj))}: cc {esc(str(dxgthk_src))}",
		"  cflags = $dxgthk_cflags",
		f"build {esc(str(dxgthk_out))} | {esc(str(dxgthk_lib))}: link {esc(str(dxgthk_obj))} | {esc(str(dxgthk_def))} {dxgthk_libs}",
		"  lflags = $dxgthk_lflags",
		f"  libs = {dxgthk_libs}",
		"",
	]

	# dxg.sys
	dxg_objs: list[str] = []
	for name in DXG_SRCS:
		src = DX_DIR / "dxg" / name
		if not src.exists():
			src = XP_ROOT / "windows/core/dxkernel/dxg" / name
		obj = OBJ_DIR / "dxg" / f"{Path(name).stem}.obj"
		dxg_objs.append(esc(str(obj)))
		lines += [
			f"build {esc(str(obj))}: cc {esc(str(src))}",
			f"  cflags = {'$dxg_cxxflags' if name.endswith('.cxx') else '$dxg_cflags'}",
		]
	dxg_libs = " ".join(
		esc(str(LIB_DIR / name))
		for name in ("dxgthk.lib", "ntoskrnl.lib", "hal.lib", "libcntpr.lib")
	)
	lines += [
		f"build {esc(str(dxg_out))}: link {' '.join(dxg_objs)} | {esc(str(dxg_def))} {dxg_libs}",
		"  lflags = $dxg_lflags",
		f"  libs = {dxg_libs}",
		"",
	]

	# dciman32.dll
	dci_objs: list[str] = []
	dci_patched = stage_patched_dciman()
	for name, src in (
		("dllinit.c", XP_ROOT / "windows/core/ntgdi/dciman/dllinit.c"),
		("dciman.c", dci_patched),
	):
		obj = OBJ_DIR / "dciman32" / f"{Path(name).stem}.obj"
		dci_objs.append(esc(str(obj)))
		lines += [
			f"build {esc(str(obj))}: cc {esc(str(src))}",
			"  cflags = $dci_cflags",
		]
	dci_libs = " ".join(
		esc(str(LIB_DIR / name))
		for name in ("gdi32p.lib", "user32.lib", "kernel32.lib", "ntdll.lib", "libcntpr.lib")
	)
	lines += [
		f"build {esc(str(dci_out))} | {esc(str(dci_lib))}: link {' '.join(dci_objs)} | {esc(str(dci_def))} {dci_libs}",
		"  lflags = $dci_lflags",
		f"  libs = {dci_libs}",
		"",
	]

	# ddraw.dll (main + blitlib + ddhel)
	ddraw_objs: list[str] = []
	dd_main_gen, blit_gen = stage_patched_ddraw()
	for name in DDRAW_MAIN_SRCS:
		src = dd_main_gen / name
		obj = OBJ_DIR / "ddraw" / f"{Path(name).stem}.obj"
		ddraw_objs.append(esc(str(obj)))
		lines += [
			f"build {esc(str(obj))}: cc {esc(str(src))}",
			f"  cflags = {'$ddraw_cxxflags' if name.endswith('.cpp') else '$ddraw_cflags'}",
		]
	if (DX_DIR / "ddhel.c").exists():
		hel_obj = OBJ_DIR / "ddraw/ddhel.obj"
		ddraw_objs.append(esc(str(hel_obj)))
		lines += [
			f"build {esc(str(hel_obj))}: cc {esc(str(DX_DIR / 'ddhel.c'))}",
			"  cflags = $ddraw_cflags",
		]
	for name in BLITLIB_SRCS:
		src = blit_gen / name
		obj = OBJ_DIR / "blitlib" / f"{Path(name).stem}.obj"
		ddraw_objs.append(esc(str(obj)))
		lines += [
			f"build {esc(str(obj))}: cc {esc(str(src))}",
			"  cflags = $blit_cxxflags",
		]
	ddraw_libs = " ".join(
		esc(str(LIB_DIR / name))
		for name in (
			"gdi32p.lib",
			"gdi32.lib",
			"user32p.lib",
			"user32.lib",
			"dciman32.lib",
			"advapi32.lib",
			"urlmon.lib",
			"kernel32.lib",
			"msvcrt.lib",
			"ntdll.lib",
			"libcntpr.lib",
		)
	)
	ddtest_obj = OBJ_DIR / "ddtest/ddtest.obj"
	ddtest_libs = " ".join(
		esc(str(LIB_DIR / name))
		for name in ("ddraw.lib", "gdi32.lib", "user32.lib", "kernel32.lib", "ntdll.lib", "msvcrt.lib", "libcntpr.lib")
	)
	lines += [
		f"build {esc(str(ddraw_out))} | {esc(str(ddraw_lib))}: link {' '.join(ddraw_objs)} | {esc(str(ddraw_def))} {ddraw_libs}",
		"  lflags = $ddraw_lflags",
		f"  libs = {ddraw_libs}",
		"",
		f"build {esc(str(ddtest_obj))}: cc {esc(str(DX_DIR / 'ddtest.c'))}",
		"  cflags = $ddtest_cflags",
		f"build {esc(str(ddtest_out))}: link {esc(str(ddtest_obj))} | {ddtest_libs}",
		"  lflags = $ddtest_lflags",
		f"  libs = {ddtest_libs}",
		"",
		f"default {esc(str(dxgthk_out))} {esc(str(dxg_out))} {esc(str(dci_out))} {esc(str(ddraw_out))} {esc(str(ddtest_out))}",
	]

	ninja_path = DX_DIR / "build.ninja"
	ninja_path.write_text("\n".join(lines) + "\n")
	return ninja_path


def main() -> int:
	ap = argparse.ArgumentParser(description="Build XP SP1 PowerPC DirectX core (dxgthk, dxg, dciman32)")
	ap.add_argument("--clean", action="store_true")
	args = ap.parse_args()

	if args.clean and OBJ_DIR.exists():
		shutil.rmtree(OBJ_DIR)

	write_ninja()
	rc = subprocess.run(["ninja", "-C", str(DX_DIR)]).returncode
	if rc != 0:
		return rc

	for target in (OUT_DIR / "dxgthk.sys", OUT_DIR / "dxg.sys", OUT_DIR / "dciman32.dll", OUT_DIR / "ddraw.dll", OUT_DIR / "ddtest.exe"):
		info = subprocess.check_output(
			[str(LLVM_READOBJ), "--file-headers", "--coff-imports", "--coff-exports", str(target)],
			text=True,
		)
		if "Machine: IMAGE_FILE_MACHINE_POWERPC" not in info:
			raise RuntimeError(f"{target} is not PowerPC PE!")
		print(f"[dx] OK {target} ({target.stat().st_size:,} bytes)")
	return 0


if __name__ == "__main__":
	sys.exit(main())
