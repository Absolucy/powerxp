#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC shlwapi.dll."""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

SHLW_DIR = Path(__file__).resolve().parent
BUILD_ROOT = SHLW_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
OBJ_DIR = SHLW_DIR / "obj"
GEN_LOCAL_DIR = SHLW_DIR / "gen"
PATCHED_DIR = SHLW_DIR / "patched"
INC_DIR = SHLW_DIR / "inc"
STUBS_DIR = SHLW_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
SHLW_SRC = XP_ROOT / "shell/shlwapi"
SHELL_INC = XP_ROOT / "shell/inc"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_DLL = OUT_DIR / "shlwapi.dll"
OUT_IMP = LIB_DIR / "shlwapi.lib"
OUT_PRIV_IMP = LIB_DIR / "shlwapip.lib"

DLL_C_SOURCES = [
	"color.c",
	"debug.c",
	"dll.c",
	"fda.c",
	"menu.c",
	"ole2dup.c",
	"palette.c",
	"reg.c",
	"shared.c",
	"shellacl.c",
	"shperf.c",
	"strings.c",
	"strtype.c",
	"uastrfnc.c",
	"uniansi.c",
	"wsprintf.c",
	"mirror.c",
]

SRCCPP_SOURCES = [
	"aboutinf.cpp",
	"assocelem.cpp",
	"connect.cpp",
	"datablok.cpp",
	"gcount.cpp",
	"fstream.cpp",
	"strmwrap.cpp",
	"helpmb.cpp",
	"httpfnc.cpp",
	"inistr.cpp",
	"itfwrap.cpp",
	"machinfo.cpp",
	"mime.cpp",
	"mlui.cpp",
	"nullstm.cpp",
	"propbag.cpp",
	"qistub.cpp",
	"regsrc.cpp",
	"security.cpp",
	"stream.cpp",
	"tpstimer.cpp",
	"tpsutil.cpp",
	"tpswork.cpp",
	"tpswait.cpp",
	"urlpars.cpp",
	"util.cpp",
]

SRCW_CPP_SOURCES = [
	"assocapi.cpp",
	"assocw2k.cpp",
	"time.cpp",
	"unicwrap.cpp",
	"regw.cpp",
]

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
	"-DWIN32",
	"-DNT",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-D_MT",
	"-D_DLL",
	"-DDBCS",
	"-DPOSTSPLIT",
	"-DUSE_MIRRORING",
	"-DNASHVILLE",
	"-DFEATURE_IE40",
	"-DNASH",
	"-D_WIN32_IE=0x0600",
	"-D_WIN32_WINNT=0x0400",
	"-DWINVER=0x0400",
	"-D_WIN32_WINDOWS=0x0400",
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
	"-Wno-writable-strings",
	"-Wno-c++11-narrowing",
	"-Wno-reserved-user-defined-literal",
	"-Wno-microsoft-exception-spec",
	"-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations",
	"-Wno-switch",
	"-Wno-register",
	"-Wno-microsoft-goto",
	"-Wno-format-security",
	"-Wno-extra-tokens",
	"-Wno-invalid-source-encoding",
	"-Wno-microsoft-cast",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = ["-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation", "-fno-assume-sane-operator-new", "-fcheck-new", "-fno-threadsafe-statics"]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_if_changed(path: Path, text: str) -> None:
	if path.exists() and path.read_text(errors="replace") == text:
		return
	path.write_text(text)


def preprocess_def(src: Path, dst: Path, extra_defs: list[str]) -> None:
	cmd = [
		str(CLANG),
		"-E",
		"-P",
		"-x",
		"c",
		"-DWINNT=1",
		*extra_defs,
		str(src),
	]
	r = subprocess.run(cmd, capture_output=True, text=True, check=True)
	lines = []
	for line in r.stdout.splitlines():
		s = line.strip()
		if not s or s.startswith(";"):
			continue
		lines.append(line)
	write_if_changed(dst, "\n".join(lines) + "\n")


def stage_generated() -> tuple[Path, Path]:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	STUBS_DIR.mkdir(parents=True, exist_ok=True)

	# Generate public and private .def files from shlwapi.src
	pub_def = GEN_LOCAL_DIR / "shlwapi.def"
	priv_def = GEN_LOCAL_DIR / "shlwapip.def"
	preprocess_def(SHLW_SRC / "shlwapi.src", pub_def, ["-DULTRAPRIVATE=PRIVATE"])
	preprocess_def(SHLW_SRC / "shlwapi.src", priv_def, ["-DPRIVATE=", "-DULTRAPRIVATE=PRIVATE"])

	# Generate ANSI/Unicode variants of path.c and native.cpp
	path_src = (SHLW_SRC / "path.c").read_text(errors="replace")
	write_if_changed(GEN_LOCAL_DIR / "patha.c", "#undef UNICODE\n#undef _UNICODE\n" + path_src)
	write_if_changed(GEN_LOCAL_DIR / "pathw.c", "// UNICODE\n" + path_src)

	native_src = (SHLW_SRC / "native.cpp").read_text(errors="replace")
	write_if_changed(GEN_LOCAL_DIR / "nativea.cpp", "#undef UNICODE\n#undef _UNICODE\n" + native_src)
	write_if_changed(GEN_LOCAL_DIR / "nativew.cpp", "// UNICODE\n" + native_src)

	shstr_src = (XP_ROOT / "shell/lib/shstr.cpp").read_text(errors="replace")
	write_if_changed(GEN_LOCAL_DIR / "shstra.cpp", "#undef UNICODE\n#undef _UNICODE\n" + shstr_src)
	write_if_changed(GEN_LOCAL_DIR / "shstrw.cpp", "#ifndef UNICODE\n#define UNICODE\n#define _UNICODE\n#endif\n" + shstr_src)

	# Small Clang/C++ compatibility overlays generated from nt5src
	shared_txt = (SHLW_SRC / "shared.c").read_text(errors="replace")
	shared_txt = shared_txt.replace(
		"HANDLE SHAllocShared(void *pvData, DWORD dwSize, DWORD dwOtherProcId)",
		"HANDLE SHAllocShared(const void *pvData, DWORD dwSize, DWORD dwOtherProcId)",
	)
	write_if_changed(PATCHED_DIR / "shared.c", shared_txt)

	helpmb_txt = (SHLW_SRC / "helpmb.cpp").read_text(errors="replace")
	helpmb_txt = helpmb_txt.replace(
		"\nCHelpMessageBox::DoHelpMessageBox(",
		"\nint CHelpMessageBox::DoHelpMessageBox(",
	)
	write_if_changed(PATCHED_DIR / "helpmb.cpp", helpmb_txt)

	nullstm_txt = (SHLW_SRC / "nullstm.cpp").read_text(errors="replace")
	for fn in [
		"QueryInterface", "AddRef", "Release", "Read", "Write", "Seek",
		"SetSize", "CopyTo", "Commit", "Revert", "LockRegion", "UnlockRegion",
		"Stat", "Clone",
	]:
		nullstm_txt = nullstm_txt.replace(f"        CNullStream::{fn}", f"        &CNullStream::{fn}")
	write_if_changed(PATCHED_DIR / "nullstm.cpp", nullstm_txt)

	mlui_txt = (SHLW_SRC / "mlui.cpp").read_text(errors="replace")
	mlui_txt = mlui_txt.replace(
		"    for(int i = 0; i < NUM_VERSION_NUM; i++)\n        rwVer[i] = 0;\n\n    for(i = 0;",
		"    int i;\n    for(i = 0; i < NUM_VERSION_NUM; i++)\n        rwVer[i] = 0;\n\n    for(i = 0;",
	)
	write_if_changed(PATCHED_DIR / "mlui.cpp", mlui_txt)

	urlpars_txt = (SHLW_SRC / "urlpars.cpp").read_text(errors="replace")
	urlpars_txt = urlpars_txt.replace(
		"                for (DWORD i=0; i < ARRAYSIZE(ExtTable); i++)",
		"                DWORD i;\n                for (i=0; i < ARRAYSIZE(ExtTable); i++)",
	).replace(
		"    for (ULONG cch=0; cch < cchScheme; ++cch, ++pszScheme)",
		"    ULONG cch;\n    for (cch=0; cch < cchScheme; ++cch, ++pszScheme)",
	).replace(
		"    BOOL fKnownScheme = FALSE;\n    for (ULONG i = 0;",
		"    BOOL fKnownScheme = FALSE;\n    ULONG i;\n    for (i = 0;",
	)
	write_if_changed(PATCHED_DIR / "urlpars.cpp", urlpars_txt)

	util_txt = (SHLW_SRC / "util.cpp").read_text(errors="replace")
	util_txt = util_txt.replace(
		"    for (int index = GetMenuItemCount(hm)-1; index>=0; index--)",
		"    int index;\n    for (index = GetMenuItemCount(hm)-1; index>=0; index--)",
	)
	write_if_changed(PATCHED_DIR / "util.cpp", util_txt)

	md5_txt = (XP_ROOT / "base/efiutil/diskpart/md5.c").read_text(errors="replace")
	md5_txt = md5_txt.replace('#include "efi.h"\n#include "efilib.h"', "#include <windows.h>").replace(
		"  unsigned char *inBuf,", "  const unsigned char *inBuf,"
	)
	write_if_changed(PATCHED_DIR / "md5.c", md5_txt)

	# Generate exact MIDL GUID definitions from XP SDK / internal headers
	needed_guids = [
		"CLSID_AssocApplicationElement", "CLSID_AssocClientElement",
		"CLSID_AssocClsidElement", "CLSID_AssocFolderElement",
		"CLSID_AssocPerceivedElement", "CLSID_AssocProgidElement",
		"CLSID_AssocShellElement", "CLSID_AssocStarElement",
		"CLSID_AssocSystemElement", "CLSID_InternetSecurityManager",
		"CLSID_InternetZoneManager", "CLSID_MruPidlList",
		"CLSID_ShellImageDataFactory",
		"IID_IACLCustomMRU", "IID_IAssociationElement", "IID_IAutoComplete2",
		"IID_IConnectionPointContainer", "IID_IContextMenuSite", "IID_IDataObject",
		"IID_IDispatch", "IID_IDocHostUIHandler", "IID_IEnumFORMATETC",
		"IID_IEnumString", "IID_IInternetSecurityManager",
		"IID_IInternetSecurityMgrSite", "IID_IInternetZoneManager",
		"IID_IMruPidlList", "IID_IObjectWithQuerySource",
		"IID_IObjectWithRegistryKey", "IID_IObjectWithSite",
		"IID_IOleCommandTarget", "IID_IOleControlSite",
		"IID_IOleInPlaceActiveObject", "IID_IOleInPlaceFrame", "IID_IOleWindow",
		"IID_IPersist", "IID_IPersistFile", "IID_IPersistPropertyBag",
		"IID_IPersistString2", "IID_IProfferService", "IID_IPropertyBag",
		"IID_IPropertyBag2", "IID_IPropertyNotifySink", "IID_IQuerySource",
		"IID_IServiceProvider", "IID_IShellBrowserService",
		"IID_IShellImageDataFactory", "IID_IWebBrowser2", "IID_IWebBrowserApp",
	]
	guid_headers = [
		XP_ROOT / "public/sdk/inc/objidl.h",
		XP_ROOT / "public/sdk/inc/oaidl.h",
		XP_ROOT / "public/sdk/inc/ocidl.h",
		XP_ROOT / "public/sdk/inc/oleidl.h",
		XP_ROOT / "public/sdk/inc/docobj.h",
		XP_ROOT / "public/sdk/inc/urlmon.h",
		XP_ROOT / "public/sdk/inc/exdisp.h",
		XP_ROOT / "public/sdk/inc/mshtmhst.h",
		XP_ROOT / "public/sdk/inc/servprov.h",
		XP_ROOT / "public/sdk/inc/shobjidl.h",
		XP_ROOT / "public/sdk/inc/shldisp.h",
		XP_ROOT / "public/sdk/inc/comdef.h",
		XP_ROOT / "public/internal/shell/inc/shimgdata.h",
		XP_ROOT / "public/internal/shell/inc/iepriv.h",
		XP_ROOT / "public/internal/shell/inc/shpriv.h",
	]
	found: dict[str, str] = {}
	pat_iface = re.compile(r'MIDL_INTERFACE\("([0-9a-fA-F-]+)"\)\s*\n\s*(\w+)\s*:')
	pat_class = re.compile(r'DECLSPEC_UUID\("([0-9a-fA-F-]+)"\)\s*\n\s*(\w+)\s*;')
	pat_comdef = re.compile(r'__declspec\(uuid\("([0-9a-fA-F-]+)"\)\)\s+(\w+)\s*;')
	pat_clsid_decl = re.compile(r'EXTERN_C const CLSID (CLSID_\w+);.*?DECLSPEC_UUID\("([0-9a-fA-F-]+)"\)', re.S)
	for hdr in guid_headers:
		if not hdr.exists():
			continue
		txt = hdr.read_text(errors="replace")
		for u, iface in pat_iface.findall(txt):
			found[f"IID_{iface}"] = u
		for u, cls in pat_class.findall(txt):
			found[f"CLSID_{cls}"] = u
		for u, cls in pat_comdef.findall(txt):
			found.setdefault(f"CLSID_{cls}", u)
		for name, u in pat_clsid_decl.findall(txt):
			found[name] = u
	midl_lines = ["#include <windows.h>", "#include <guiddef.h>", ""]
	missing_guids = []
	for g in needed_guids:
		u = found.get(g)
		if not u:
			missing_guids.append(g)
			continue
		p = u.split("-")
		b = bytes.fromhex(p[3] + p[4])
		b_str = ", ".join(f"0x{x:02x}" for x in b)
		midl_lines.append(f"const GUID {g} = {{ 0x{p[0]}, 0x{p[1]}, 0x{p[2]}, {{ {b_str} }} }};")
	if missing_guids:
		print("WARNING: missing MIDL GUIDs:", missing_guids, file=sys.stderr)
	write_if_changed(GEN_LOCAL_DIR / "midl_guids.c", "\n".join(midl_lines) + "\n")

	return pub_def, priv_def


def resolve_src(name: str) -> Path:
	p = PATCHED_DIR / name
	if p.exists():
		return p
	return SHLW_SRC / name


def build(jobs: int, keep_going: int, compile_only: bool) -> int:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	pub_def, priv_def = stage_generated()

	incs = [
		INC_DIR,
		GEN_LOCAL_DIR,
		SHLW_SRC,
		XP_ROOT / "shell/lib",
		SHELL_INC,
		SHELL_INC / "stubs",
		CRT_INC_DIR,
		MSVCRT_GEN_INC,
		GEN_DIR / "inc",
		XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/base/inc",
		XP_ROOT / "public/internal/termsrv/inc",
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "public/internal/inetcore/inc",
		XP_ROOT / "public/internal/ds/inc",
		XP_ROOT / "public/internal/ds/inc/crypto",
		XP_ROOT / "public/internal/com/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "base/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc/hydra",
	]
	inc_flags = [f"-I{d}" for d in incs]

	cflags_a = BASE_FLAGS + C_ONLY_FLAGS + inc_flags
	cxxflags_a = BASE_FLAGS + CXX_ONLY_FLAGS + inc_flags
	cflags_w = BASE_FLAGS + ["-DUNICODE", "-D_UNICODE"] + C_ONLY_FLAGS + inc_flags
	cxxflags_w = BASE_FLAGS + ["-DUNICODE", "-D_UNICODE"] + CXX_ONLY_FLAGS + inc_flags
	nt5_cflags = [
		f for f in BASE_FLAGS
		if not f.startswith("-D_WIN32_WINNT=") and not f.startswith("-DWINVER=") and not f.startswith("-D_WIN32_WINDOWS=")
	] + ["-D_WIN32_WINNT=0x0500", "-DWINVER=0x0500", "-D_WIN32_WINDOWS=0x0500"] + C_ONLY_FLAGS + inc_flags

	rc_flags = [
		"/nologo",
		"/c1252",
		"/DWIN32",
		"/D_WIN32",
		"/DWINNT=1",
		"/DNASHVILLE",
		f"/I{INC_DIR}",
		f"/I{GEN_LOCAL_DIR}",
		f"/I{SHLW_SRC}",
		f"/I{SHELL_INC}",
		f"/I{XP_ROOT / 'public/internal/shell/inc'}",
		f"/I{XP_ROOT / 'public/internal/windows/inc'}",
		f"/I{XP_ROOT / 'public/internal/base/inc'}",
		f"/I{XP_ROOT / 'public/sdk/inc'}",
		f"/I{XP_ROOT / 'public/sdk/inc/crt'}",
		f"/I{GEN_DIR / 'inc'}",
	]

	lines = [
		"ninja_required_version = 1.8",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"rc = {LLVM_RC}",
		f"cflags_a = {qflags(cflags_a)}",
		f"cxxflags_a = {qflags(cxxflags_a)}",
		f"cflags_w = {qflags(cflags_w)}",
		f"cxxflags_w = {qflags(cxxflags_w)}",
		f"nt5_cflags = {qflags(nt5_cflags)}",
		f"rcflags = {qflags(rc_flags)}",
		"",
		"rule cc_a",
		"  command = $cc $cflags_a -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(A) $in",
		"",
		"rule cxx_a",
		"  command = $cxx $cxxflags_a -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(A) $in",
		"",
		"rule cc_w",
		"  command = $cc $cflags_w -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(W) $in",
		"",
		"rule cxx_w",
		"  command = $cxx $cxxflags_w -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(W) $in",
		"",
		"rule cc_nt5",
		"  command = $cc $nt5_cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(NT5) $in",
		"",
		"rule rc",
		"  command = $rc $rcflags /fo $out $in",
		"  description = RC $in",
		"",
	]

	objs: list[Path] = []
	for name in DLL_C_SOURCES:
		src = resolve_src(name)
		obj = OBJ_DIR / f"dll_{Path(name).stem}.obj"
		objs.append(obj)
		lines.append(f"build {esc(str(obj))}: cc_a {esc(str(src))}")

	# srca
	for name, rule in [("patha.c", "cc_a"), ("nativea.cpp", "cxx_a")]:
		src = GEN_LOCAL_DIR / name
		obj = OBJ_DIR / f"srca_{Path(name).stem}.obj"
		objs.append(obj)
		lines.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")

	# srcw
	for name, rule in [("pathw.c", "cc_w"), ("nativew.cpp", "cxx_w")]:
		src = GEN_LOCAL_DIR / name
		obj = OBJ_DIR / f"srcw_{Path(name).stem}.obj"
		objs.append(obj)
		lines.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")

	for name in SRCW_CPP_SOURCES:
		src = resolve_src(name)
		obj = OBJ_DIR / f"srcw_{Path(name).stem}.obj"
		objs.append(obj)
		lines.append(f"build {esc(str(obj))}: cxx_w {esc(str(src))}")

	# srccpp
	for name in SRCCPP_SOURCES:
		src = resolve_src(name)
		obj = OBJ_DIR / f"srccpp_{Path(name).stem}.obj"
		objs.append(obj)
		lines.append(f"build {esc(str(obj))}: cxx_a {esc(str(src))}")

	# nt5api
	apithk_obj = OBJ_DIR / "nt5api_apithk.obj"
	objs.append(apithk_obj)
	lines.append(f"build {esc(str(apithk_obj))}: cc_nt5 {esc(str(resolve_src('apithk.c')))}")

	# Real shell/lib stock helpers + RSA MD5
	stock_units = [
		(XP_ROOT / "shell/lib/shellacl.c", "stock_shellacl.obj", "cc_a"),
		(XP_ROOT / "shell/lib/shco.c", "stock_shco.obj", "cc_a"),
		(XP_ROOT / "shell/lib/typelist.cpp", "stock_typelist.obj", "cxx_w"),
		(XP_ROOT / "shell/lib/bindctx.cpp", "stock_bindctx.obj", "cxx_a"),
		(XP_ROOT / "shell/lib/varutil.cpp", "stock_varutil.obj", "cxx_w"),
		(GEN_LOCAL_DIR / "shstra.cpp", "stock_shstra.obj", "cxx_a"),
		(GEN_LOCAL_DIR / "shstrw.cpp", "stock_shstrw.obj", "cxx_w"),
		(PATCHED_DIR / "md5.c", "stock_md5.obj", "cc_a"),
		(GEN_LOCAL_DIR / "midl_guids.c", "midl_guids.obj", "cc_a"),
	]
	for src, obj_name, rule in stock_units:
		obj = OBJ_DIR / obj_name
		objs.append(obj)
		lines.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")

	# Genuine GUIDs + delay-load stubs + array new/delete forwarder
	for stub_name, stub_rule in [("shlw_guids.c", "cc_a"), ("shlw_stubs.c", "cc_a"), ("new_array.cpp", "cxx_w")]:
		stub_c = STUBS_DIR / stub_name
		if stub_c.exists():
			stub_obj = OBJ_DIR / f"{Path(stub_name).stem}.obj"
			objs.append(stub_obj)
			lines.append(f"build {esc(str(stub_obj))}: {stub_rule} {esc(str(stub_c))}")

	res_file = OBJ_DIR / "shlwapi.res"
	lines.append(f"build {esc(str(res_file))}: rc {esc(str(SHLW_SRC / 'shlwapi.rc'))}")

	ninja_path = SHLW_DIR / "build.ninja"
	ninja_path.write_text("\n".join(lines) + "\n")

	rc = subprocess.run(["ninja", "-f", str(ninja_path), "-j", str(jobs), "-k", str(keep_going)]).returncode
	if rc != 0 or compile_only:
		return rc

	link_cmd = [
		str(LLD_LINK),
		"/nologo",
		"/machine:powerpc",
		"/dll",
		"/nodefaultlib",
		"/base:0x77100000",
		"/subsystem:windows,4.00",
		"/entry:_DllMainCRTStartup",
		f"/def:{pub_def}",
		f"/out:{OUT_DLL}",
		f"/implib:{OUT_IMP}",
		"/opt:ref",
		"/opt:noicf",
		"/ignore:4049",
		"/ignore:4217",
		"/ignore:4104",
		"/errorlimit:0",
		*[str(o) for o in objs],
		str(res_file),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "comctlp.lib"),
		str(LIB_DIR / "comdlg32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	print("LINK:", OUT_DLL)
	r = subprocess.run(link_cmd)
	if r.returncode != 0:
		return r.returncode

	priv_cmd = [
		str(LLVM_LIB),
		"/machine:powerpc",
		f"/def:{priv_def}",
		f"/out:{OUT_PRIV_IMP}",
	]
	print("PRIVLIB:", OUT_PRIV_IMP)
	r = subprocess.run(priv_cmd)
	return r.returncode


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("-k", "--keep-going", type=int, default=1)
	ap.add_argument("--compile-only", action="store_true")
	args = ap.parse_args()
	return build(args.jobs, args.keep_going, args.compile_only)


if __name__ == "__main__":
	sys.exit(main())
