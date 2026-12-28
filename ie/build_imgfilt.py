#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for XP SP1 PowerPC imgutil.dll and pngfilt.dll."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ie_common import (
	stage_component,
	BASE_DEFINES,
	BUILD_ROOT,
	C_ONLY_FLAGS,
	CLANG,
	CLANGXX,
	COMMON_WARNINGS,
	CXX_ONLY_FLAGS,
	IE_DIR,
	LIB_DIR,
	LLD_LINK,
	LLVM_LIB,
	OUT_DIR,
	SH32_DIR,
	XP_ROOT,
	compile_rc,
	esc,
	qflags,
	resolve_ci,
	stage_ci_headers,
	standard_sdk_includes,
	verify_imports,
	win_path,
	write_if_changed,
)

MOD_DIR = IE_DIR / "imgfilt"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = GEN_DIR / "inc"

IMGFILT_ROOT = XP_ROOT / "inetcore/mshtml/imgfilt"
IMGUTIL_SRC = IMGFILT_ROOT / "imgutil"
PNGFILT_SRC = IMGFILT_ROOT / "pngfilt"
ZLIB_SRC = XP_ROOT / "base/zlib"

IMGUTIL_SOURCES = [
	"imgutil.cpp", "cmapmime.cpp", "cmimeid.cpp", "csnfstrm.cpp",
	"apis.cpp", "dlldatax.c", "cddsurf.cpp", "cdith8.cpp",
	"cdithtbl.cpp", "dithers.cpp",
]
PNGFILT_SOURCES = ["pngfilt.cpp", "cpngfilt.cpp", "scanline.cpp"]
ZLIB_SOURCES = [
	"adler32.c", "compress.c", "crc32.c", "deflate.c", "infblock.c",
	"infcodes.c", "inffast.c", "inflate.c", "inftrees.c", "infutil.c",
	"trees.c", "uncompr.c", "zutil.c",
]


def run_midl(idl: Path, out_h: Path, out_i: Path, extra_inc: list[Path]) -> None:
	if out_h.exists() and out_i.exists():
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	cmd = [
		"wine", str(XP_ROOT / "tools/x86/midl.exe"),
		"/env", "win32", "/Oicf", "/Zp8", "/oldnames", "/char", "unsigned",
		"/ms_ext", "/c_ext", "/DMIDL_PASS", "/DWIN32=300", "/D_M_PPC", "/D_PPC_=1",
		*[a for d in extra_inc for a in ("/I", win_path(d))],
		"/I", win_path(XP_ROOT / "public/internal/inetcore/inc"),
		"/I", win_path(XP_ROOT / "public/sdk/inc"),
		"/out", win_path(GEN_DIR),
		"/header", win_path(out_h),
		"/iid", win_path(out_i),
		"/proxy", "nul",
		"/dlldata", "nul",
		win_path(idl),
	]
	print(f"[midl] {idl.name}")
	r = subprocess.run(cmd, cwd=idl.parent, env=env, capture_output=True, text=True)
	if r.returncode != 0:
		sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
		raise SystemExit(f"midl failed for {idl.name}")


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	run_midl(IMGUTIL_SRC / "include/imgfilt.idl", GEN_DIR / "imgfilt.h", GEN_DIR / "imgfilt_i.c", [GEN_DIR, IMGUTIL_SRC / "include"])
	run_midl(PNGFILT_SRC / "include/pngfilt.idl", GEN_DIR / "pngfilt.h", GEN_DIR / "pngfilt_i.c", [GEN_DIR, IMGUTIL_SRC / "include", PNGFILT_SRC / "include"])

	stage_ci_headers(
		[IMGUTIL_SRC, PNGFILT_SRC, IMGFILT_ROOT],
		[
			GEN_DIR, IMGFILT_ROOT, IMGUTIL_SRC, PNGFILT_SRC, ZLIB_SRC,
			XP_ROOT / "inetcore/mshtml/src/core/include",
			XP_ROOT / "public/internal/inetcore/inc",
			XP_ROOT / "public/sdk/inc",
		],
		INC_DIR,
	)

	common_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-D_USRDLL", "-DNASHVILLE",
		*COMMON_WARNINGS,
	]
	c_flags = common_flags + C_ONLY_FLAGS
	cxx_flags = common_flags + CXX_ONLY_FLAGS

	imgutil_inc = [
		f"-I{IMGUTIL_SRC}", f"-I{IMGUTIL_SRC / 'include'}", f"-I{IMGFILT_ROOT}",
		f"-I{GEN_DIR}", f"-I{INC_DIR}",
		f"-I{XP_ROOT / 'inetcore/mshtml/src/core/include'}",
		*standard_sdk_includes(),
	]
	pngfilt_inc = [
		f"-I{PNGFILT_SRC}", f"-I{PNGFILT_SRC / 'include'}", f"-I{IMGFILT_ROOT}",
		f"-I{GEN_DIR}", f"-I{INC_DIR}", f"-I{ZLIB_SRC}",
		f"-I{XP_ROOT / 'inetcore/mshtml/src/core/include'}",
		*standard_sdk_includes(),
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"cflags = {qflags(c_flags)}",
		f"cxxflags = {qflags(cxx_flags)}",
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
		"",
	]

	imgutil_objs: list[Path] = []
	imgutil_extra = qflags(["-D_ATL_NO_CONNECTION_POINTS", "-D_ATL_NO_SECURITY", "-D_ATL_DLL_SERVER", *imgutil_inc])
	for fn in IMGUTIL_SOURCES:
		src = resolve_ci(IMGUTIL_SRC, fn)
		assert src is not None, fn
		obj = OBJ_DIR / f"imgutil_{src.stem.lower()}.obj"
		imgutil_objs.append(obj)
		rule = "cc" if src.suffix.lower() == ".c" else "cxx"
		ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")
		ninja.append(f"  extra = {imgutil_extra}")
	iu_guid_obj = OBJ_DIR / "imgutil_imgfilt_i.obj"
	ninja.append(f"build {esc(str(iu_guid_obj))}: cc {esc(str(GEN_DIR / 'imgfilt_i.c'))}")
	ninja.append(f"  extra = {imgutil_extra}")

	na_obj = OBJ_DIR / "new_array.obj"
	ninja.append(f"build {esc(str(na_obj))}: cxx {esc(str(SH32_DIR / 'stubs/new_array.cpp'))}")
	ninja.append("  extra =")

	pure_c = stage_component(BUILD_ROOT, XP_ROOT, "imgfilt") / "inetcore/mshtml/imgfilt/purecall.c"
	pure_obj = OBJ_DIR / "purecall.obj"
	ninja.append(f"build {esc(str(pure_obj))}: cc {esc(str(pure_c))}")
	ninja.append("  extra =")
	chkstk_obj = BUILD_ROOT / "crt/obj/ppc/chkstk.obj"

	pngfilt_objs: list[Path] = []
	pngfilt_extra = qflags([
		"-D_ATL_NO_CONNECTION_POINTS", "-D_ATL_NO_SECURITY", "-D_ATL_NO_OLEAUT",
		"-D_ATL_NO_FORCE_LIBS", "-D_ATL_DLL_SERVER", *pngfilt_inc,
	])
	for fn in PNGFILT_SOURCES:
		src = resolve_ci(PNGFILT_SRC, fn)
		assert src is not None, fn
		obj = OBJ_DIR / f"pngfilt_{src.stem.lower()}.obj"
		pngfilt_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cxx {esc(str(src))}")
		ninja.append(f"  extra = {pngfilt_extra}")
	pf_guid_obj = OBJ_DIR / "pngfilt_i.obj"
	ninja.append(f"build {esc(str(pf_guid_obj))}: cc {esc(str(GEN_DIR / 'pngfilt_i.c'))}")
	ninja.append(f"  extra = {pngfilt_extra}")

	zlib_objs: list[Path] = []
	zlib_extra = qflags([f"-I{ZLIB_SRC}", *standard_sdk_includes()])
	for fn in ZLIB_SOURCES:
		src = ZLIB_SRC / fn
		obj = OBJ_DIR / f"zlib_{src.stem}.obj"
		zlib_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")
		ninja.append(f"  extra = {zlib_extra}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	zlib_lib = OBJ_DIR / "zlib.lib"
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/out:{zlib_lib}", *[str(o) for o in zlib_objs]], check=True)

	iu_res = OBJ_DIR / "imgutil.res"
	if not iu_res.exists():
		compile_rc(
			IMGUTIL_SRC / "imgutil.rc",
			iu_res,
			[IMGUTIL_SRC, IMGUTIL_SRC / "include", GEN_DIR, XP_ROOT / "public/sdk/inc", XP_ROOT / "public/sdk/inc/crt", XP_ROOT / "public/internal/base/inc"],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100"],
		)
	pf_res = OBJ_DIR / "pngfilt.res"
	if not pf_res.exists():
		compile_rc(
			PNGFILT_SRC / "pngfilt.rc",
			pf_res,
			[PNGFILT_SRC, PNGFILT_SRC / "include", GEN_DIR, XP_ROOT / "public/sdk/inc", XP_ROOT / "public/sdk/inc/crt", XP_ROOT / "public/internal/base/inc"],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100"],
		)

	iu_dll = OUT_DIR / "imgutil.dll"
	iu_lib = LIB_DIR / "imgutil.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x72C00000", "/entry:DllMain",
		f"/def:{IMGUTIL_SRC / 'imgutil.def'}",
		f"/out:{iu_dll}",
		f"/implib:{iu_lib}",
		*[str(o) for o in imgutil_objs],
		str(na_obj),
		str(pure_obj),
		str(chkstk_obj),
		str(iu_res),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	pf_dll = OUT_DIR / "pngfilt.dll"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x72D00000", "/entry:_DllMainCRTStartup",
		f"/def:{PNGFILT_SRC / 'pngfilt.def'}",
		f"/out:{pf_dll}",
		*[str(o) for o in pngfilt_objs],
		str(na_obj),
		str(pf_res),
		str(zlib_lib),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "version.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	for dll in (iu_dll, pf_dll):
		total, missing = verify_imports(dll)
		print(f"[ok] {dll.name} ({dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
		if missing:
			raise SystemExit(f"Missing imports in {dll.name}: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
