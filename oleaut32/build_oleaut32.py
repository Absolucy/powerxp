#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Wine/ReactOS oleaut32.dll + stdole2.tlb on Windows XP SP1 PowerPC."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from midl import generated_stub
from sources import publish, stage_component

MOD_DIR = Path(__file__).resolve().parent
BUILD_ROOT = MOD_DIR.parent
sys.path.insert(0, str(BUILD_ROOT / "ie"))

from ie_common import (
	BASE_DEFINES,
	CLANG,
	COMMON_WARNINGS,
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

OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = GEN_DIR / "include"

REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
OLEAUT_SRC = REACTOS_ROOT / "dll/win32/oleaut32"
REACTOS_WINE_INC = REACTOS_ROOT / "sdk/include/wine"
REACTOS_PSDK_INC = REACTOS_ROOT / "sdk/include/psdk"
REACTOS_DXSDK_INC = REACTOS_ROOT / "sdk/include/dxsdk"

OLEAUT_SOURCES = [
	"connpt.c",
	"dispatch.c",
	"hash.c",
	"oleaut.c",
	"olefont.c",
	"olepicture.c",
	"olepropframe.c",
	"recinfo.c",
	"safearray.c",
	"typelib.c",
	"usrmarshal.c",
	"varformat.c",
	"variant.c",
	"vartype.c",
]

MIDL_DIR = GEN_DIR / "midl"
PROXY_SOURCES = ["oaidl_i.c", "oaidl_p.c", "ocidl_i.c", "ocidl_p.c", "dlldata.c"]

def generate_def_from_spec(spec_path: Path, def_path: Path) -> None:
	lines = ["LIBRARY oleaut32.dll", "EXPORTS"]
	for raw in spec_path.read_text(errors="replace").splitlines():
		s = raw.strip()
		if not s or s.startswith("#"):
			continue
		parts = s.split()
		if len(parts) < 3:
			continue
		ord_tok = parts[0]
		idx = 2
		private = False
		while idx < len(parts) and parts[idx].startswith("-"):
			if parts[idx] == "-private":
				private = True
			idx += 1
		if idx >= len(parts):
			continue
		sym = parts[idx].split("(")[0]
		if ord_tok == "@":
			suffix = " PRIVATE" if private else ""
			lines.append(f"\t{sym}{suffix}")
		else:
			suffix = " PRIVATE" if private else ""
			lines.append(f"\t{sym} @{ord_tok}{suffix}")
	write_if_changed(def_path, "\n".join(lines) + "\n")


def stage_shims() -> None:
	layer = stage_component(BUILD_ROOT, XP_ROOT, "oleaut32")
	for header in (layer / "inc").rglob("*.h"):
		publish(header, INC_DIR / header.relative_to(layer / "inc"))
	wine_dir = INC_DIR / "wine"
	publish(layer / "inc/config.h", wine_dir / "config.h")
	write_if_changed(wine_dir / "list.h", f'#include "{REACTOS_WINE_INC / "list.h"}"\n')
	write_if_changed(INC_DIR / "oleauto.h", f'#include "{REACTOS_ROOT / "sdk/include/vcruntime/sal.h"}"\n#include "{REACTOS_PSDK_INC / "oleauto.h"}"\n')
	for src in (layer / "support").iterdir():
		publish(src, GEN_DIR / src.name)
	for name in ("oleaut", "recinfo", "typelib", "usrmarshal"):
		publish(layer / "@reactos/dll/win32/oleaut32" / f"{name}.c", GEN_DIR / f"{name}_patched.c")
	generate_def_from_spec(OLEAUT_SRC / "oleaut32.spec", GEN_DIR / "oleaut32.def")


def win_path(p: Path) -> str:
	return "Z:" + str(p.resolve()).replace("/", "\\")


def generate_proxies() -> None:
	sdk = XP_ROOT / "public/sdk/inc"
	MIDL_DIR.mkdir(parents=True, exist_ok=True)
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	for name in ("oaidl", "ocidl"):
		idl = sdk / f"{name}.idl"
		outputs = [MIDL_DIR / f"{name}_p.c", MIDL_DIR / f"{name}_i.c", MIDL_DIR / "dlldata.c"]
		if not all(p.exists() and p.stat().st_mtime >= idl.stat().st_mtime for p in outputs):
			subprocess.run(
				[
					"wine", str(XP_ROOT / "tools/x86/midl.exe"),
					"/env", "win32", "/Oicf", "/robust", "/no_format_opt", "/Zp8",
					"/oldnames", "/char", "unsigned", "/ms_ext", "/c_ext",
					"/DMIDL_PASS", "/DWIN32=300", "/D_WIN32=1", "/D_M_PPC", "/D_PPC_=1",
					"/DNTENV", "/DUNICODE", "/D_UNICODE",
					"/I", win_path(sdk),
					"/header", win_path(MIDL_DIR / f"{name}.h"),
					"/proxy", win_path(MIDL_DIR / f"{name}_p.c"),
					"/iid", win_path(MIDL_DIR / f"{name}_i.c"),
					"/dlldata", win_path(MIDL_DIR / "dlldata.c"),
					f"{name}.idl",
				],
				cwd=sdk,
				env=env,
				check=True,
			)
	for name in PROXY_SOURCES:
		write_if_changed(GEN_DIR / name, generated_stub(MIDL_DIR / name, ole=True))


def run_widl_header(idl_file: Path, out_h: Path) -> None:
	if out_h.exists() and out_h.stat().st_mtime >= idl_file.stat().st_mtime:
		return
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-h", "-H", str(out_h),
			f"-I{OLEAUT_SRC}",
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_file),
		],
		check=True,
	)


def build_stdole2_tlb() -> Path:
	tlb_out = OUT_DIR / "stdole2.tlb"
	idl_src = REACTOS_PSDK_INC / "stdole2.idl"
	if tlb_out.exists() and tlb_out.stat().st_mtime >= idl_src.stat().st_mtime:
		return tlb_out
	OUT_DIR.mkdir(parents=True, exist_ok=True)
	subprocess.run(
		[
			"widl", "-m32", "-t", "-o", str(tlb_out),
			f"-I{REACTOS_PSDK_INC}",
			f"-I{REACTOS_DXSDK_INC}",
			str(idl_src),
		],
		check=True,
	)
	print(f"[ok] stdole2.tlb ({tlb_out.stat().st_size:,} bytes)")
	return tlb_out


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	LIB_DIR.mkdir(parents=True, exist_ok=True)

	build_stdole2_tlb()
	stage_shims()
	generate_proxies()
	run_widl_header(OLEAUT_SRC / "oleaut32_oaidl.idl", GEN_DIR / "oleaut32_oaidl.h")
	run_widl_header(REACTOS_PSDK_INC / "dxgiformat.idl", GEN_DIR / "dxgiformat.h")
	run_widl_header(REACTOS_PSDK_INC / "wincodec.idl", GEN_DIR / "wincodec.h")

	cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float",
		"-O2", "-ffunction-sections", "-fdata-sections",
		"-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-fms-extensions", "-fms-compatibility",
		"-std=gnu99", "-fasync-exceptions",
		*BASE_DEFINES,
		"-D__REACTOS__=1",
		"-D_OLEAUT32_",
		"-D_COMCTL32_",
		"-fno-builtin-ceilf",
		"-fno-builtin-floorf",
		"-DPROXY_DELEGATION",
		"-DREGISTER_PROXY_DLL",
		"-Doaidl_ProxyFileInfo=oleaut32_oaidl_ProxyFileInfo",
		"-DWINE_REGISTER_DLL",
		"-DENTRY_PREFIX=OLEAUTPS_",
		"-DPROXY_CLSID=CLSID_PSFactoryBuffer",
		"-D__WINE_ALLOC_SIZE(x)=",
		"-include", str(INC_DIR / "oleaut_compat.h"),
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{OLEAUT_SRC}",
		*standard_sdk_includes(),
		*COMMON_WARNINGS,
		"-Wno-incompatible-library-redeclaration",
	]

	asmflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603",
	]

	ninja = [
		f"cc = {CLANG}",
		f"cflags = {qflags(cflags)}",
		f"asmflags = {qflags(asmflags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule asm",
		"  command = $cc $asmflags -c $in -o $out",
		"  description = ASM $out",
		"",
	]

	objs: list[Path] = []
	for s in OLEAUT_SOURCES:
		if s in ("oleaut.c", "recinfo.c", "typelib.c", "usrmarshal.c"):
			src = GEN_DIR / f"{Path(s).stem}_patched.c"
		else:
			src = OLEAUT_SRC / s
		obj = OBJ_DIR / f"{src.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")

	for extra in (GEN_DIR / "oleaut_stubs.c", GEN_DIR / "oleaut_guids.c", *(GEN_DIR / p for p in PROXY_SOURCES)):
		obj = OBJ_DIR / f"{extra.stem}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(extra))}")

	asm_src = MOD_DIR / "ppc_call_method.s"
	asm_obj = OBJ_DIR / "ppc_call_method.obj"
	objs.append(asm_obj)
	ninja.append(f"build {esc(str(asm_obj))}: asm {esc(str(asm_src))}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	res_out = OBJ_DIR / "oleaut32.res"
	if not res_out.exists() or res_out.stat().st_mtime < (GEN_DIR / "oleaut32_rsrc.rc").stat().st_mtime:
		compile_rc(
			GEN_DIR / "oleaut32_rsrc.rc",
			res_out,
			[
				OLEAUT_SRC,
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501"],
		)

	out_dll = OUT_DIR / "oleaut32.dll"
	out_lib = LIB_DIR / "oleaut32.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x76100000", "/entry:DllMain",
		f"/def:{GEN_DIR / 'oleaut32.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in objs],
		str(res_out),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "rpcrt4.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] oleaut32.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in oleaut32.dll: {missing}")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)
	return 0


if __name__ == "__main__":
	sys.exit(main())
