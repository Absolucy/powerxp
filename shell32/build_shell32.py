#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC shell32.dll."""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import publish, stage_component

SH32_DIR = Path(__file__).resolve().parent
BUILD_ROOT = SH32_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
OBJ_DIR = SH32_DIR / "obj"
GEN_LOCAL_DIR = SH32_DIR / "gen"
PATCHED_DIR = SH32_DIR / "patched"
INC_DIR = SH32_DIR / "inc"
STUBS_DIR = SH32_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
SHELL_ROOT = XP_ROOT / "shell"
SH32_SRC = SHELL_ROOT / "shell32"
SHLIB_SRC = SHELL_ROOT / "lib"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_DLL = OUT_DIR / "shell32.dll"
OUT_IMP = LIB_DIR / "shell32.lib"
OUT_PRIV_IMP = LIB_DIR / "shell32p.lib"

COMMON_DEFINES = [
	"-D_M_PPC",
	"-D_PPC_=1",
	"-DWIN32=100",
	"-D_WIN32=1",
	"-DWINNT=1",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-D_WIN32_IE=0x0600",
	"-DNT",
	"-DUNICODE",
	"-D_UNICODE",
	"-DPOSTSPLIT",
	"-DUSE_MIRRORING",
	"-DPRODUCT_PROF",
	"-DNASHVILLE",
	"-DFEATURE_IE40",
	"-DNASH",
	"-DFEATURE_STARTPAGE",
	"-DMIME",
	"-DDBCS",
	"-DWINDOWS_ME",
	"-D_NTSDK",
	"-DUXCTRL_VERSION=0x0100",
	"-D_SHELL32_",
	"-DSTD_CALL",
	"-DCONDITION_HANDLING=1",
	"-DNT_INST=0",
	"-DDEVL=1",
	"-DNDEBUG=1",
	"-D__RPC_WIN32__",
	"-D_ATL_STATIC_REGISTRY",
	"-D_ATL_MIN_CRT",
	"-D_ATL_NO_EXCEPTIONS",
]

COMMON_WARNINGS = [
	"-Wno-pragma-pack",
	"-Wno-ignored-attributes",
	"-Wno-ignored-pragma-intrinsic",
	"-Wno-unknown-pragmas",
	"-Wno-microsoft-include",
	"-Wno-microsoft-anon-tag",
	"-Wno-microsoft-enum-value",
	"-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-template",
	"-Wno-microsoft-cast",
	"-Wno-microsoft-explicit-constructor-call",
	"-Wno-nonportable-include-path",
	"-Wno-macro-redefined",
	"-Wno-parentheses",
	"-Wno-unused-value",
	"-Wno-unused-variable",
	"-Wno-unused-function",
	"-Wno-pointer-sign",
	"-Wno-int-conversion",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-implicit-function-declaration",
	"-Wno-implicit-int",
	"-Wno-return-type",
	"-Wno-comment",
	"-Wno-uninitialized",
	"-Wno-sometimes-uninitialized",
	"-Wno-enum-conversion",
	"-Wno-writable-strings",
	"-Wno-c++11-narrowing",
	"-Wno-delete-incomplete",
	"-Wno-invalid-offsetof",
	"-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations",
	"-Wno-switch",
	"-Wno-register",
	"-Wno-microsoft-goto",
	"-Wno-format-security",
	"-Wno-extra-tokens",
	"-Wno-invalid-source-encoding",
	"-Wno-tautological-compare",
	"-Wno-logical-op-parentheses",
	"-Wno-bitwise-op-parentheses",
	"-Wno-invalid-token-paste",
	"-Wno-duplicate-decl-specifier",
	"-Wno-nontrivial-memcall",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C", "-fasync-exceptions"]
CXX_ONLY_FLAGS = ["-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation", "-fno-assume-sane-operator-new", "-fcheck-new", "-fno-threadsafe-statics", "-Xclang", "-fno-wchar", "-fno-operator-names"]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.is_symlink():
		path.unlink()
	if path.exists() and path.read_text(errors="replace") == text:
		return
	path.write_text(text)


def win_path(p: Path) -> str:
	return "Z:" + str(p.resolve()).replace("/", "\\")


_CI_CACHE: dict[Path, dict[str, Path]] = {}


def resolve_ci(directory: Path, name: str) -> Path | None:
	p = directory / name
	if p.exists():
		return p
	idx = _CI_CACHE.get(directory)
	if idx is None:
		idx = {c.name.lower(): c for c in directory.iterdir()} if directory.exists() else {}
		_CI_CACHE[directory] = idx
	return idx.get(name.lower())


def parse_sources(src_file: Path, base_dir: Path) -> list[Path]:
	lines = src_file.read_text(errors="replace").splitlines()
	skip_stack: list[bool] = []
	in_sources = False
	resolved: list[Path] = []
	seen: set[str] = set()
	for line in lines:
		s = line.strip()
		if s.startswith("#"):
			continue
		su = s.upper()
		if su.startswith("!IF"):
			cond = su[3:].strip()
			skip = any(k in cond for k in [
				"$(386)", "$(WIN64)", "$(IA64)", "$(AMD64)", "$(ALPHA)",
				"TARGET_WIN95", "WIN95", "FREEBUILD)==0", "FREEBUILD\" == \"0\"",
			])
			if cond == "0":
				skip = True
			if "!" in cond and any(k in cond for k in ["$(386)", "$(WIN64)", "TARGET_WIN95", "WIN95"]):
				skip = False
			skip_stack.append(skip)
			in_sources = False
			continue
		if su.startswith("!ELSE"):
			if skip_stack:
				skip_stack[-1] = not skip_stack[-1]
			in_sources = False
			continue
		if su.startswith("!ENDIF"):
			if skip_stack:
				skip_stack.pop()
			in_sources = False
			continue
		if any(skip_stack):
			continue
		m = re.match(r"^SOURCES\s*=\s*(.*)$", s)
		if m:
			in_sources = True
			rest = m.group(1)
		elif in_sources:
			rest = s
		else:
			continue
		cont = rest.endswith("\\")
		rest = rest.rstrip("\\").strip()
		for tok in rest.split():
			if tok.startswith("$("):
				continue
			if tok.lower().endswith((".c", ".cpp", ".cxx")):
				rel = tok.replace("\\", "/")
				cand_dir = (base_dir / Path(rel).parent).resolve()
				p = resolve_ci(cand_dir, Path(rel).name)
				if p is None:
					cand_dir2 = (src_file.parent / Path(rel).parent).resolve()
					p = resolve_ci(cand_dir2, Path(rel).name)
				if p is not None and str(p).lower() not in seen:
					seen.add(str(p).lower())
					resolved.append(p)
		if not cont:
			in_sources = False
	return resolved


def generate_rc_inputs() -> None:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	# 1. Generate shldisp.tlb via XP midl.exe if missing
	tlb = GEN_LOCAL_DIR / "shldisp.tlb"
	if not tlb.exists():
		env = os.environ.copy()
		env["DISPLAY"] = ""
		env["WINEDEBUG"] = "-all"
		env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
		cmd = [
			"wine",
			str(XP_ROOT / "tools/x86/midl.exe"),
			"/env", "win32",
			"/Oicf",
			"/Zp8",
			"/oldnames",
			"/char", "unsigned",
			"/ms_ext", "/c_ext",
			"/DMIDL_PASS",
			"/DWIN32=300", "/D_WIN32=1", "/D_M_PPC", "/D_PPC_=1",
			"/I", win_path(XP_ROOT / "public/sdk/inc"),
			"/I", win_path(XP_ROOT / "public/internal/shell/inc"),
			"/I", win_path(XP_ROOT / "shell/published/inc"),
			"/header", "nul",
			"/iid", "nul",
			"/proxy", "nul",
			"/dlldata", "nul",
			"/tlb", win_path(tlb),
			"shldisp.idl",
		]
		print("[midl] shldisp.idl -> shldisp.tlb")
		r = subprocess.run(cmd, cwd=XP_ROOT / "public/sdk/inc", env=env, capture_output=True, text=True)
		if r.returncode != 0:
			sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
			raise SystemExit("midl failed for shldisp.idl")

	# 1b. Generate shimgvw.h, theme.h, webvw.h from shell/published/inc/*.idl
	for idl_stem in ["shimgvw", "theme", "webvw"]:
		hdr = GEN_LOCAL_DIR / f"{idl_stem}.h"
		if not hdr.exists():
			env = os.environ.copy()
			env["DISPLAY"] = ""
			env["WINEDEBUG"] = "-all"
			env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
			cmd = [
				"wine",
				str(XP_ROOT / "tools/x86/midl.exe"),
				"/env", "win32",
				"/Oicf", "/Zp8", "/oldnames", "/char", "unsigned",
				"/ms_ext", "/c_ext", "/DMIDL_PASS",
				"/DWIN32=300", "/D_WIN32=1", "/D_M_PPC", "/D_PPC_=1",
				"/I", win_path(XP_ROOT / "shell/published/inc"),
				"/I", win_path(XP_ROOT / "public/sdk/inc"),
				"/I", win_path(XP_ROOT / "public/internal/shell/inc"),
				"/I", win_path(XP_ROOT / "public/internal/windows/inc"),
				"/header", win_path(hdr),
				"/iid", "nul", "/proxy", "nul", "/dlldata", "nul", "/notlb",
				f"{idl_stem}.idl",
			]
			print(f"[midl] {idl_stem}.idl -> {idl_stem}.h")
			r = subprocess.run(cmd, cwd=XP_ROOT / "shell/published/inc", env=env, capture_output=True, text=True)
			if r.returncode != 0:
				sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
				raise SystemExit(f"midl failed for {idl_stem}.idl")

	# 2. Preprocess folder.uix -> folder.ui and cpview.uix -> cpview.ui
	for ui_name in ["folder", "cpview"]:
		dst = GEN_LOCAL_DIR / f"{ui_name}.ui"
		if not dst.exists():
			cmd = [
				str(CLANG), "-E", "-P", "-x", "c",
				"-DWINNT=1", "-DWIN32=100", "-DUNICODE", "-D_UNICODE",
				f"-I{SH32_SRC}",
				f"-I{XP_ROOT / 'public/sdk/inc'}",
				f"-I{XP_ROOT / 'public/internal/shell/inc'}",
				f"-I{XP_ROOT / 'public/internal/windows/inc'}",
				str(SH32_SRC / f"{ui_name}.uix"),
			]
			r = subprocess.run(cmd, capture_output=True, text=True, check=True)
			write_if_changed(dst, r.stdout)

	# 3. Copy selfreg.inx -> selfreg_shell32.inf
	inf_dst = GEN_LOCAL_DIR / "selfreg_shell32.inf"
	if not inf_dst.exists():
		shutil.copy2(SH32_SRC / "selfreg.inx", inf_dst)

	# 4. Extract bit-exact 16-byte GUIDs from XP i386 GUID/UUID libraries
	guids_c = GEN_LOCAL_DIR / "shell32_guids.c"
	if not guids_c.exists():
		lib_files = [
			XP_ROOT / "public/internal/shell/lib/i386/shguidp.lib",
			XP_ROOT / "public/internal/shell/lib/i386/shuuid.lib",
			XP_ROOT / "public/internal/shell/lib/i386/ieguidp.lib",
			XP_ROOT / "public/internal/inetcore/lib/i386/ieuuid.lib",
			XP_ROOT / "public/internal/com/lib/i386/uuidcom.lib",
			XP_ROOT / "public/internal/com/lib/i386/uuidcom2.lib",
			XP_ROOT / "public/sdk/lib/i386/uuid.lib",
			XP_ROOT / "public/ddk/lib/i386/ksguid.lib",
			XP_ROOT / "public/ddk/lib/i386/wiaguid.lib",
			XP_ROOT / "public/internal/inetsrv/lib/i386/ciuuid.lib",
		]
		found: dict[str, bytes] = {}
		guid_re = re.compile(r"^[A-Z0-9]+_[A-Za-z0-9_]+$")
		for lp in lib_files:
			if not lp.exists():
				continue
			data = lp.read_bytes()
			if not data.startswith(b"!<arch>\n"):
				continue
			pos = 8
			while pos + 60 <= len(data):
				hdr = data[pos:pos + 60]
				name = hdr[:16].decode("latin1").strip()
				size = int(hdr[48:58].decode("latin1").strip())
				pos += 60
				body = data[pos:pos + size]
				pos += size + (size & 1)
				if name in ("/", "//", "/SYM64/") or len(body) < 20:
					continue
				mach, nsec, _, sym_off, nsyms, opthdr, _ = struct.unpack_from("<HHIIIHH", body, 0)
				if mach != 0x014C or sym_off == 0 or nsyms == 0:
					continue
				sec_off = 20 + opthdr
				secs = []
				for s in range(nsec):
					off = sec_off + s * 40
					raw_sz, raw_ptr = struct.unpack_from("<II", body, off + 16)
					secs.append((raw_ptr, raw_sz))
				str_off = sym_off + nsyms * 18
				if str_off + 4 > len(body):
					continue
				i = 0
				while i < nsyms:
					eoff = sym_off + i * 18
					raw_name = body[eoff:eoff + 8]
					val, secnum, typ, sclass, naux = struct.unpack_from("<IhHBB", body, eoff + 8)
					i += 1 + naux
					if secnum <= 0 or secnum > nsec or sclass != 2:
						continue
					z, soff = struct.unpack_from("<II", raw_name, 0)
					if z == 0:
						end = body.find(b"\x00", str_off + soff)
						sname = body[str_off + soff:end].decode("latin1", errors="ignore")
					else:
						sname = raw_name.split(b"\x00", 1)[0].decode("latin1", errors="ignore")
					if sname.startswith("_"):
						sname = sname[1:]
					if sname in found or not guid_re.match(sname):
						continue
					rptr, rsz = secs[secnum - 1]
					if rptr + val + 16 <= len(body):
						found[sname] = body[rptr + val:rptr + val + 16]
		# Plus DirectDraw7 GUIDs from ddraw.h
		found["CLSID_DirectDraw7"] = struct.pack("<IHH8B", 0x3C305196, 0x50DB, 0x11D3, 0x9C, 0xFE, 0x00, 0xC0, 0x4F, 0xD9, 0x30, 0xC5)
		found["IID_IDirectDraw7"] = struct.pack("<IHH8B", 0x15E65EC0, 0x3B9C, 0x11D2, 0xB9, 0x2F, 0x00, 0x60, 0x97, 0x97, 0xEA, 0x5B)
		out_lines = [
			"/* Auto-extracted bit-exact GUIDs from XP i386 GUID/UUID archives */",
			"#include <guiddef.h>",
			"",
		]
		for sname in sorted(found):
			d1, d2, d3, *d4 = struct.unpack("<IHH8B", found[sname])
			b_str = ", ".join(f"0x{b:02x}" for b in d4)
			out_lines.append(f"__declspec(selectany) const GUID {sname} = {{ 0x{d1:08x}, 0x{d2:04x}, 0x{d3:04x}, {{ {b_str} }} }};")
		print(f"[guid] extracted {len(found)} GUIDs -> {guids_c.name}")
		write_if_changed(guids_c, "\n".join(out_lines) + "\n")


def preprocess_def(src: Path, dst: Path, extra_defs: list[str]) -> None:
	cmd = [
		str(CLANG), "-E", "-P", "-x", "c",
		"-DWINNT=1", "-D_M_PPC", "-D_PPC_=1", "-DFEATURE_STARTPAGE",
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


def stage_overlays() -> tuple[Path, Path]:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	STUBS_DIR.mkdir(parents=True, exist_ok=True)

	pub_def = GEN_LOCAL_DIR / "shell32.def"
	priv_def = GEN_LOCAL_DIR / "shell32p.def"
	preprocess_def(SH32_SRC / "shell32.src", pub_def, ["-DULTRAPRIVATE=PRIVATE"])
	preprocess_def(SH32_SRC / "shell32.src", priv_def, ["-DPRIVATE=", "-DULTRAPRIVATE=PRIVATE"])

	# Generated ANSI/Unicode stock variants from shell/lib/
	for stem, src_name in [
		("dka", "dka.cpp"),
		("shstr", "shstr.cpp"),
		("native", "native.cpp"),
		("infotip", "infotip.cpp"),
	]:
		src_p = resolve_ci(SHLIB_SRC, src_name)
		if src_p:
			txt = src_p.read_text(errors="replace")
			write_if_changed(GEN_LOCAL_DIR / f"stock_{stem}a.cpp", "#undef UNICODE\n#undef _UNICODE\n" + txt)
			write_if_changed(GEN_LOCAL_DIR / f"stock_{stem}w.cpp", "#ifndef UNICODE\n#define UNICODE\n#define _UNICODE\n#endif\n" + txt)

	stage = stage_component(BUILD_ROOT, XP_ROOT, "shell32")
	com = stage_component(BUILD_ROOT, XP_ROOT, "com-headers")
	for name in ("comdef.h", "ndr64types.h"):
		publish(com / "public/sdk/inc" / name, INC_DIR / name)
	publish(stage / "public/internal/base/inc/wowshlp.h", INC_DIR / "wowshlp.h")
	publish(stage / "public/sdk/inc/linkdata.hxx", INC_DIR / "linkdata.hxx")
	for ext in ("h", "cpp"):
		publish(stage / f"shell/inc/droptgt.{ext}", INC_DIR / f"droptgt_inc.{ext}")
	for src in (stage / "resources").iterdir():
		publish(src, GEN_LOCAL_DIR / src.name)

	# Forwarding headers for mixed-case includes on Linux
	fwd = INC_DIR / "fwd"
	fwd.mkdir(parents=True, exist_ok=True)
	mixed_hdrs = {
		"StdLib.h": "stdlib.h",
		"Windows.h": "windows.h",
		"TCHAR.H": "tchar.h",
		"TCHAR.h": "tchar.h",
		"LMCONS.H": "lmcons.h",
		"ColorCtrl.h": "colorctrl.h",
		"TokenUtil.h": "tokenutil.h",
		"ProfileUtil.h": "profileutil.h",
		"Iphlpapi.h": "iphlpapi.h",
		"ImgUtil.h": "imgutil.h",
		"SwitchUserDialog.h": "switchuserdialog.h",
		"DllRegHelper.h": "dllreghelper.h",
		"InetReg.h": "inetreg.h",
		"ObjBase.h": "objbase.h",
		"ViewState.h": "viewstate.h",
		"CommonControls.h": "commoncontrols.h",
		"ConfirmationUI.h": "confirmationui.h",
		"Tooltip.h": "tooltip.h",
		"SchemaDef.h": "schemadef.h",
		"EBalloon.h": "eballoon.h",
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
		"GdiplusMetafile.h": "gdiplusmetafile.h",
		"GdiplusMetaHeader.h": "gdiplusmetaheader.h",
		"GdiplusPath.h": "gdipluspath.h",
		"GdiplusPen.h": "gdipluspen.h",
		"GdiplusPixelFormats.h": "gdipluspixelformats.h",
		"GdiplusRegion.h": "gdiplusregion.h",
		"GdiplusStringFormat.h": "gdiplusstringformat.h",
		"GdiplusTypes.h": "gdiplustypes.h",
		"DUserError.h": "dusererror.h",
		"DUserCore.h": "dusercore.h",
		"DUserMotion.h": "dusermotion.h",
		"DUserUtil.h": "duserutil.h",
	}
	for mixed, lower in mixed_hdrs.items():
		write_if_changed(fwd / mixed, f"#include <{lower}>\n")

	# Other DLLs consume patched/atl30 and patched/duser. Keep their
	# include paths stable, including adjacent unmodified headers.
	def stage_directory(original: Path, dest: Path) -> None:
		dest.mkdir(parents=True, exist_ok=True)
		changes = stage / original.relative_to(XP_ROOT)
		for src in original.iterdir():
			if not src.is_file():
				continue
			target = dest / src.name
			if (changes / src.name).is_file():
				publish(changes / src.name, target)
			elif not target.is_symlink() or target.readlink() != src:
				target.unlink(missing_ok=True)
				target.symlink_to(src)

	stage_directory(XP_ROOT / "public/sdk/inc/atl30", PATCHED_DIR / "atl30")
	stage_directory(XP_ROOT / "public/internal/windows/inc/duser", PATCHED_DIR / "duser")
	stage_directory(SH32_SRC, PATCHED_DIR / "shell32")
	for name in ("menuband", "unicpp"):
		stage_directory(SH32_SRC / name, PATCHED_DIR / name)
	publish(stage / "shell/shell32/unicpp/dutil.h", INC_DIR / "unicpp/dutil.h")
	unicpp = PATCHED_DIR / "shell32/unicpp"
	if not unicpp.exists() and not unicpp.is_symlink():
		unicpp.symlink_to(PATCHED_DIR / "unicpp")

	# Empty COM/RPC declarations for RC_INVOKED only.
	for name in ("ole2.h", "objbase.h", "rpc.h", "shobjidl.h", "oleidl.h", "oaidl.h", "ocidl.h", "docobj.h", "urlmon.h"):
		publish(stage / "rc/skip.h", INC_DIR / "rc_inc" / name)
	for name in ("about.c", "defclsf.c", "path.c", "pifmgr.c"):
		publish(stage / "shell/shell32" / name, PATCHED_DIR / name)
	publish(stage / "shell/lib/cnctnpt.cpp", PATCHED_DIR / "cnctnpt.cpp")
	publish(stage / "shell/lib/util.cpp", PATCHED_DIR / "lib_util.cpp")
	return pub_def, priv_def


def build(clean: bool, jobs: int) -> None:
	if clean:
		for p in [OBJ_DIR, GEN_LOCAL_DIR, PATCHED_DIR, INC_DIR]:
			if p.exists():
				shutil.rmtree(p)

	generate_rc_inputs()
	pub_def, priv_def = stage_overlays()
	OBJ_DIR.mkdir(parents=True, exist_ok=True)

	base_inc = [
		f"-I{INC_DIR}",
		f"-I{INC_DIR / 'fwd'}",
		f"-I{GEN_LOCAL_DIR}",
		f"-I{PATCHED_DIR / 'shell32'}",
		f"-I{SH32_SRC}",
		f"-I{SH32_SRC / 'winnt'}",
		f"-I{PATCHED_DIR / 'unicpp'}",
		f"-I{SH32_SRC / 'unicpp'}",
		f"-I{PATCHED_DIR / 'menuband'}",
		f"-I{SH32_SRC / 'menuband'}",
		f"-I{SH32_SRC / 'sdspatch'}",
		f"-I{SH32_SRC / 'tngen'}",
		f"-I{SH32_SRC / 'tngen/include'}",
		f"-I{SHELL_ROOT / 'inc'}",
		f"-I{SHELL_ROOT / 'inc/win95'}",
		f"-I{SHELL_ROOT / 'inc/stubs'}",
		f"-I{SHLIB_SRC}",
		f"-I{SHLIB_SRC / 'secutil'}",
		f"-I{SHLIB_SRC / 'xml'}",
		f"-I{SHLIB_SRC / 'inetutil'}",
		f"-I{SHLIB_SRC / 'badapps'}",
		f"-I{PATCHED_DIR / 'atl30'}",
		f"-I{XP_ROOT / 'public/sdk/inc/atl30'}",
		f"-I{XP_ROOT / 'public/sdk/inc/gdiplus'}",
		f"-I{MSVCRT_GEN_INC}",
		f"-I{CRT_INC_DIR}",
		f"-I{GEN_DIR / 'inc'}",
		f"-I{XP_ROOT / 'public/internal/shell/inc'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc'}",
		f"-I{PATCHED_DIR / 'duser'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc/duser'}",
		f"-I{XP_ROOT / 'public/internal/base/inc'}",
		f"-I{XP_ROOT / 'public/internal/com/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc/crypto'}",
		f"-I{XP_ROOT / 'public/internal/net/inc'}",
		f"-I{XP_ROOT / 'public/internal/termsrv/inc'}",
		f"-I{XP_ROOT / 'public/internal/inetcore/inc'}",
		f"-I{XP_ROOT / 'public/internal/printscan/inc'}",
		f"-I{XP_ROOT / 'public/internal/admin/inc'}",
		f"-I{XP_ROOT / 'public/internal/qfe/inc'}",
		f"-I{SRC_DIR / 'public/internal/windows/inc'}",
		f"-I{SRC_DIR / 'public/internal/base/inc'}",
		f"-I{SRC_DIR / 'base/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'public/ddk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'base/ntos/inc'}",
	]

	base_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-O2",
		"-fms-extensions",
		"-fms-compatibility",
		"-fms-compatibility-version=13.00",
		"-fno-builtin",
		"-ffunction-sections",
		"-fdata-sections",
		*COMMON_DEFINES,
		*COMMON_WARNINGS,
		*base_inc,
	]

	c_flags = base_flags + C_ONLY_FLAGS
	cxx_flags = base_flags + CXX_ONLY_FLAGS
	stock_c_flags = c_flags + ["-D_INC_W95WRAPS"]
	stock_cxx_flags = cxx_flags + ["-D_INC_W95WRAPS"]

	rc_flags = [
		"/c", "1252",
		"/DRC_INVOKED",
		"/DWINNT=1",
		"/D_M_PPC",
		"/D_PPC_=1",
		"/DWIN32=100",
		"/DUNICODE",
		"/D_UNICODE",
		f"/I{INC_DIR / 'rc_inc'}",
		f"/I{GEN_LOCAL_DIR}",
		f"/I{SH32_SRC}",
		f"/I{SH32_SRC / 'unicpp'}",
		f"/I{SH32_SRC / 'menuband'}",
		f"/I{SHELL_ROOT / 'inc'}",
		f"/I{XP_ROOT / 'public/internal/shell/inc'}",
		f"/I{XP_ROOT / 'public/internal/windows/inc'}",
		f"/I{XP_ROOT / 'public/internal/base/inc'}",
		f"/I{XP_ROOT / 'public/sdk/inc'}",
		f"/I{XP_ROOT / 'public/sdk/inc/crt'}",
		f"/I{XP_ROOT / 'public/ddk/inc'}",
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"rc = {LLVM_RC}",
		f"cflags = {qflags(c_flags)}",
		f"cxxflags = {qflags(cxx_flags)}",
		f"stockcflags = {qflags(stock_c_flags)}",
		f"stockcxxflags = {qflags(stock_cxx_flags)}",
		f"rcflags = {qflags(rc_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		"  command = $cxx $cxxflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule stockc",
		"  command = $cc $stockcflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = STOCKC $out",
		"rule stockcxx",
		"  command = $cxx $stockcxxflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = STOCKCXX $out",
		"rule asm",
		"  command = $cc --target=powerpcle-pc-windows-msvc -c $in -o $out",
		"  description = ASM $out",
		"rule rc",
		"  command = $rc $rcflags /fo $out $in",
		"  description = RC $out",
		"",
	]

	# Removing a patch can restore a symlink to an older XP source.
	layout = OUT_DIR / "components/shell32.layers"
	direct_objs: list[Path] = []
	archive_groups: dict[str, list[Path]] = {}

	patched_map = {
		str((SH32_SRC / "about.c").resolve()).lower(): PATCHED_DIR / "about.c",
		str((SH32_SRC / "defclsf.c").resolve()).lower(): PATCHED_DIR / "defclsf.c",
		str((SH32_SRC / "path.c").resolve()).lower(): PATCHED_DIR / "path.c",
		str((SH32_SRC / "pifmgr.c").resolve()).lower(): PATCHED_DIR / "pifmgr.c",
		str((SHLIB_SRC / "cnctnpt.cpp").resolve()).lower(): PATCHED_DIR / "cnctnpt.cpp",
		str((SHLIB_SRC / "util.cpp").resolve()).lower(): PATCHED_DIR / "lib_util.cpp",
	}

	def add_obj(src: Path, tag: str, rule: str, extra: str = "", archive: str | None = None) -> None:
		actual = patched_map.get(str(src.resolve()).lower(), src)
		obj = OBJ_DIR / f"{tag}.obj"
		if archive:
			archive_groups.setdefault(archive, []).append(obj)
		else:
			direct_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(actual))} | {esc(str(layout))}")
		ninja.append(f"  extra = {extra}")

	# Direct shell32 core: srcc.inc (C), srccpp.inc (C++), unicpp/srccpp.inc (C++)
	for src in parse_sources(SH32_SRC / "srcc.inc", SH32_SRC / "winnt"):
		rule = "cc" if src.suffix.lower() == ".c" else "cxx"
		add_obj(src, f"srcc_{src.stem.lower()}", rule)

	for src in parse_sources(SH32_SRC / "srccpp.inc", SH32_SRC / "ntcpp"):
		rule = "cc" if src.suffix.lower() == ".c" else "cxx"
		staged_p = PATCHED_DIR / "shell32" / src.name
		add_obj(staged_p if staged_p.exists() else src, f"srccpp_{src.stem.lower()}", rule)

	for src in parse_sources(SH32_SRC / "unicpp/srccpp.inc", SH32_SRC / "unicpp/ntcpp"):
		rule = "cc" if src.suffix.lower() == ".c" else "cxx"
		add_obj(PATCHED_DIR / "unicpp" / src.name, f"unicpp_{src.stem.lower()}", rule, f"-I{PATCHED_DIR / 'unicpp'} -I{SH32_SRC / 'unicpp'}")

	# Static sub-libraries archived before linking
	for group, sfile, bdir, xtra in [
		("menuband", SH32_SRC / "menuband/sources", SH32_SRC / "menuband", f"-I{PATCHED_DIR / 'menuband'} -I{SH32_SRC / 'menuband'}"),
		("sdspatch", SH32_SRC / "sdspatch/sources", SH32_SRC / "sdspatch", f"-I{SH32_SRC / 'sdspatch'}"),
		("tngen", SH32_SRC / "tngen/sources", SH32_SRC / "tngen", f"-fexceptions -I{SH32_SRC / 'tngen'} -I{SH32_SRC / 'tngen/include'}"),
		("secutil", SHLIB_SRC / "secutil/sources", SHLIB_SRC / "secutil", f"-I{SHLIB_SRC / 'secutil'}"),
		("xml", SHLIB_SRC / "xml/sources", SHLIB_SRC / "xml", f"-I{SHLIB_SRC / 'xml'}"),
		("inetutil", SHLIB_SRC / "inetutil/sources", SHLIB_SRC / "inetutil", f"-I{SHLIB_SRC / 'inetutil'}"),
		("badapps", SHLIB_SRC / "badapps/srcc.inc", SHLIB_SRC / "badapps/badappsu", f"-I{SHLIB_SRC / 'badapps'}"),
	]:
		if not sfile.exists():
			continue
		for src in parse_sources(sfile, bdir):
			rule = "cc" if src.suffix.lower() == ".c" else "cxx"
			if group == "menuband" and (PATCHED_DIR / "menuband" / src.name).exists():
				src = PATCHED_DIR / "menuband" / src.name
			add_obj(src, f"{group}_{src.stem.lower()}", rule, xtra, archive=group)

	# stock.lib from shell/lib/stock.inc + RTL mirror + unaligned wide strings
	for src in parse_sources(SHLIB_SRC / "stock.inc", SHLIB_SRC / "stock"):
		rule = "stockc" if src.suffix.lower() == ".c" else "stockcxx"
		add_obj(src, f"stock_{src.stem.lower()}", rule, f"-I{SHLIB_SRC}", archive="stock")
	for gen_cpp in sorted(GEN_LOCAL_DIR.glob("stock_*.cpp")):
		add_obj(gen_cpp, gen_cpp.stem.lower(), "stockcxx", f"-I{SHLIB_SRC}", archive="stock")
	add_obj(SHLIB_SRC / "stockthk/rtlmir.cpp", "stock_rtlmir", "stockcxx", f"-I{SHLIB_SRC}", archive="stock")
	add_obj(SHELL_ROOT / "shlwapi/uastrfnc.c", "stock_uastrfnc", "stockc", f"-I{SHELL_ROOT / 'shlwapi'}", archive="stock")

	# shfusion.lib (shfusion.c + delaycc.c for WinSxS comctl32 v6 + HIMAGELIST_QueryInterface)
	for name in ["shfusion.c", "delaycc.c"]:
		p = resolve_ci(SHLIB_SRC / "shfusion", name)
		if p:
			add_obj(p, f"shfusion_{p.stem.lower()}", "cc", f"-I{SHLIB_SRC / 'shfusion'}", archive="shfusion")

	# PowerPC ATL helper thunk, array new/delete forwarder, GUID archive, DirectUI stubs, and delay-load stubs
	add_obj(STUBS_DIR / "atl_ppc.s", "stub_atl_ppc", "asm")
	add_obj(STUBS_DIR / "new_array.cpp", "stub_new_array", "cxx")
	add_obj(GEN_LOCAL_DIR / "shell32_guids.c", "gen_shell32_guids", "cc", archive="guids")
	add_obj(STUBS_DIR / "directui_stubs.cpp", "stub_directui", "cxx", archive="stubs")
	add_obj(STUBS_DIR / "shell32_delay_stubs.c", "stub_delay", "cc", archive="stubs")

	# Compile shell32.rc with XP rc.exe via Wine (cached in obj/shell32.res)
	sh32_manifest = GEN_LOCAL_DIR / "shell32.manifest"
	res_file = OBJ_DIR / "shell32.res"
	rc_wrap = GEN_LOCAL_DIR / "shell32_wrap.rc"
	if not res_file.exists() or any(p.stat().st_mtime_ns > res_file.stat().st_mtime_ns for p in (sh32_manifest, rc_wrap)):
		env = os.environ.copy()
		env["DISPLAY"] = ""
		env["WINEDEBUG"] = "-all"
		env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
		rc_cmd = [
			"wine",
			str(XP_ROOT / "tools/x86/rc.exe"),
			"/r",
			"/dWINNT=1", "/d_M_PPC", "/d_PPC_=1", "/dWIN32=100", "/dUNICODE", "/d_UNICODE",
			"/d_WIN32_WINNT=0x0501", "/dWINVER=0x0501", "/d_WIN32_IE=0x0600",
			"/dUXCTRL_VERSION=0x0100", "/dFEATURE_IE40", "/dNASH", "/dPOSTSPLIT", "/dUSE_MIRRORING", "/dWINDOWS_ME",
			"/i", win_path(GEN_LOCAL_DIR),
			"/i", win_path(SHELL_ROOT / "inc/stubs"),
			"/i", win_path(SH32_SRC),
			"/i", win_path(SH32_SRC / "unicpp"),
			"/i", win_path(SH32_SRC / "menuband"),
			"/i", win_path(SHELL_ROOT / "inc"),
			"/i", win_path(XP_ROOT / "public/internal/shell/inc"),
			"/i", win_path(XP_ROOT / "public/internal/windows/inc"),
			"/i", win_path(XP_ROOT / "public/internal/base/inc"),
			"/i", win_path(XP_ROOT / "public/sdk/inc"),
			"/i", win_path(XP_ROOT / "public/sdk/inc/crt"),
			"/i", win_path(XP_ROOT / "public/ddk/inc"),
			"/fo", win_path(res_file),
			win_path(rc_wrap),
		]
		print("[rc] shell32.rc -> shell32.res")
		r_rc = subprocess.run(rc_cmd, cwd=SH32_SRC, env=env, capture_output=True, text=True)
		if r_rc.returncode != 0:
			sys.stderr.write(r_rc.stdout + "\n" + r_rc.stderr + "\n")
			raise SystemExit("rc.exe failed for shell32.rc")
		raw = res_file.read_bytes()
		if len(raw) % 4 != 0:
			res_file.write_bytes(raw + b"\x00" * (4 - (len(raw) % 4)))

	ninja_path = SH32_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	total_objs = len(direct_objs) + sum(len(v) for v in archive_groups.values())
	print(f"[gen] {total_objs} object targets ({len(direct_objs)} direct + {len(archive_groups)} archives)")

	cmd = ["ninja", "-f", str(ninja_path), "-k", "0"]
	if jobs:
		cmd.extend(["-j", str(jobs)])
	r = subprocess.run(cmd)
	if r.returncode != 0:
		raise SystemExit(r.returncode)

	# Archive static sub-libraries
	arch_libs: list[Path] = []
	for group, grp_objs in sorted(archive_groups.items()):
		lib_p = OBJ_DIR / f"lib_{group}.lib"
		subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/out:{lib_p}", *[str(o) for o in grp_objs]], check=True)
		arch_libs.append(lib_p)

	# Link shell32.dll + shell32.lib + shell32p.lib
	link_cmd = [
		str(LLD_LINK),
		"/nologo",
		"/machine:powerpc",
		"/dll",
		"/nodefaultlib",
		"/opt:ref",
		"/errorlimit:0",
		"/base:0x74800000",
		"/entry:_DllMainCRTStartup",
		f"/def:{pub_def}",
		f"/out:{OUT_DLL}",
		f"/implib:{OUT_IMP}",
		*[str(o) for o in direct_objs],
		str(res_file),
		*[str(l) for l in arch_libs],
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "uxtheme.lib"),
		str(LIB_DIR / "msimg32.lib"),
		str(LIB_DIR / "shdocvwp.lib"),
		str(LIB_DIR / "browseuip.lib"),
		str(LIB_DIR / "rpcrt4.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32p.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
		str(LIB_DIR / "msvcrt.lib"),
	]
	print("[link] shell32.dll")
	subprocess.run(link_cmd, check=True)
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{priv_def}", f"/out:{OUT_PRIV_IMP}", "/name:SHELL32.dll"], check=True)
	print(f"[ok] {OUT_DLL} ({OUT_DLL.stat().st_size:,} bytes)")
	print(f"[ok] {OUT_IMP} ({OUT_IMP.stat().st_size:,} bytes)")
	print(f"[ok] {OUT_PRIV_IMP} ({OUT_PRIV_IMP.stat().st_size:,} bytes)")


def main() -> None:
	ap = argparse.ArgumentParser()
	modes = ap.add_mutually_exclusive_group()
	modes.add_argument("--clean", action="store_true")
	modes.add_argument("--stage-only", action="store_true", help="Prepare shared shell and ATL headers before compiling dependent DLLs")
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	if args.stage_only:
		stage_overlays()
		return
	build(args.clean, args.j)


if __name__ == "__main__":
	main()
