#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC sxs.dll (WinSxS)."""

from __future__ import annotations

import argparse
import os
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import publish, stage_component

SXS_DIR = Path(__file__).resolve().parent
BUILD_ROOT = SXS_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
OBJ_DIR = SXS_DIR / "obj"
GEN_LOCAL_DIR = SXS_DIR / "gen"
INC_DIR = SXS_DIR / "inc"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
FUSION_ROOT = XP_ROOT / "base/win32/fusion"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLD_LINK = LLVM_BIN / "lld-link"

OUT_DLL = OUT_DIR / "sxs.dll"

SXS_SOURCES = [
	# sxsmain
	("sxsmain", "sxsmain.cpp"),
	# sxs (part 1 + whistler)
	("sxs", "actctxctb.cpp"),
	("sxs", "actctxgen.cpp"),
	("sxs", "actctxgenctxctb.cpp"),
	("sxs", "asmmetadata.cpp"),
	("sxs", "assemblyreference.cpp"),
	("sxs", "cassemblyrecoveryinfo.cpp"),
	("sxs", "cmemorystream.cpp"),
	("sxs", "comclass.cpp"),
	("sxs", "comclsidmap.cpp"),
	("sxs", "comgoop.cpp"),
	("sxs", "cominterface.cpp"),
	("sxs", "comprogid.cpp"),
	("sxs", "comtypelib.cpp"),
	("sxs", "cresourcestream.cpp"),
	("sxs", "csecuritymetadata.cpp"),
	("sxs", "cstreamtap.cpp"),
	("sxs", "cteestream.cpp"),
	("sxs", "dllredir.cpp"),
	("sxs", "dumpers.cpp"),
	("sxs", "fileoper.cpp"),
	("sxs", "filestream.cpp"),
	("sxs", "gsgenctx.cpp"),
	("sxs", "guidsectgen.cpp"),
	("sxs", "sxsuninstall.cpp"),
	("sxs", "hashfile.cpp"),
	("sxs", "sxsclrhelpers.cpp"),
	("sxs", "sxsoleaut.cpp"),
	# sxs (part 2)
	("sxs", "nodefactory.cpp"),
	("sxs", "recover.cpp"),
	("sxs", "parsepolicy.cpp"),
	("sxs", "parsing.cpp"),
	("sxs", "partialassemblyversion.cpp"),
	("sxs", "policystatement.cpp"),
	("sxs", "probedassemblyinformation.cpp"),
	("sxs", "protectionui.cpp"),
	("sxs", "purevirt.cpp"),
	("sxs", "query.cpp"),
	("sxs", "simplefp.cpp"),
	("sxs", "ssgenctx.cpp"),
	("sxs", "strongname.cpp"),
	("sxs", "strsectgen.cpp"),
	("sxs", "sxsactctx.cpp"),
	("sxs", "sxsasmcache.cpp"),
	("sxs", "sxsasmname.cpp"),
	("sxs", "sxsasmitem.cpp"),
	("sxs", "sxsdebug.cpp"),
	("sxs", "sxsinstall.cpp"),
	("sxs", "sxsntrtl.cpp"),
	("sxs", "sxspath.cpp"),
	("sxs", "sxsprobe.cpp"),
	("sxs", "sxsprotect.cpp"),
	("sxs", "sxssfcscan.cpp"),
	("sxs", "sxsxmltree.cpp"),
	("sxs", "util.cpp"),
	("sxs", "windowclass.cpp"),
	("sxs", "ndpclassinfo.cpp"),
	# utils
	("utils", "culture.cpp"),
	("utils", "helpers.cpp"),
	("utils", "stringpool.cpp"),
	("utils", "sxspath.cpp"),
	("utils", "sxsexceptionhandling.cpp"),
	("utils", "debug.cpp"),
	("utils", "formatting.cpp"),
	("utils", "fusionhashstring.cpp"),
	("utils", "fusionheap.cpp"),
	("utils", "fusionreg.cpp"),
	("utils", "io.cpp"),
	("utils", "ntdllwrap.cpp"),
	("utils", "parser.cpp"),
	("utils", "tablesizer.cpp"),
	("utils", "trace.cpp"),
	("utils", "xmlns.cpp"),
	("utils", "fusionsha1.cpp"),
	("utils", "bigpath.cpp"),
	# xmlparser
	("xmlparser", "bufferedstream.cxx"),
	("xmlparser", "charencoder.cxx"),
	("xmlparser", "encodingstream.cxx"),
	("xmlparser", "xmlhelper.cxx"),
	("xmlparser", "xmlparser.cxx"),
	("xmlparser", "xmlstream.cxx"),
	("xmlparser", "_rawstack.cxx"),
	("xmlparser", "_reference.cxx"),
	("xmlparser", "xmlparsertest.cxx"),
	# id
	("id", "id.cpp"),
	("id", "encdec.cpp"),
	("id", "policy.cpp"),
	("id", "sxsid.cpp"),
	# xml
	("xml", "dumptree.cpp"),
	("xml", "xmltree.cpp"),
	# eventlog
	("eventlog", "eventlog.cpp"),
	# uuid
	("uuid", "fusion_uuid.c"),
	("uuid", "fuspriv_uuid.c"),
	("uuid", "sxsapi_uuid.c"),
	("uuid", "oleaut_uuid.c"),
]

BASE_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-O2",
	"-D_WIN32",
	"-DWIN32",
	"-DNT",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-D_MT=1",
	"-D_DLL",
	"-D_MBCS",
	"-DFUSION_WIN=1",
	"-DFUSION_NO_WRAPPERS=1",
	"-DFUSION_ENABLE_UNWRAPPED_NEW=1",
	"-DFUSION_ENABLE_UNWRAPPED_DELETE=1",
	"-DFUSION_RETAIL_LOGGING=1",
	"-DFUSION_REDEFINE_ASSERT=1",
	"-DSXSP_DOWNLEVEL=0",
	"-DSXSP_EXTENSIBLE_CONTRIBUTORS=0",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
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
	"-Wno-missing-declarations",
	"-Wno-undefined-bool-conversion",
	"-Wno-unused-value",
	"-Wno-extern-initializer",
	"-Wno-int-to-pointer-cast",
	"-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-cast",
	"-Wno-microsoft-template",
	"-Wno-microsoft-include",
	"-Wno-unused-comparison",
	"-Wno-invalid-offsetof",
	"-Wno-non-pod-varargs",
]

C_ONLY_FLAGS = ["-std=gnu89", "-fasync-exceptions", "-D_MIDL_USE_GUIDDEF_", "-fms-compatibility"]
CXX_ONLY_FLAGS = [
	"-fno-exceptions",
	"-fno-rtti",
	"-fno-sized-deallocation",
	"-fno-assume-sane-operator-new",
	"-fcheck-new",
	"-fms-compatibility",
	"-fdelayed-template-parsing",
	"-D_COM_NO_STANDARD_GUIDS_",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def win_path(p: Path) -> str:
	return "Z:" + str(p).replace("/", "\\")


def wine_env() -> dict[str, str]:
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	return env


def stage_generated() -> tuple[Path, Path]:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	# 1. Run MIDL on fusion.idl and fuspriv.idl
	for idl_name in ("fusion", "fuspriv"):
		hdr = GEN_LOCAL_DIR / f"{idl_name}.h"
		iid = GEN_LOCAL_DIR / f"{idl_name}_i.c"
		if not hdr.exists() or not iid.exists():
			cmd = [
				"wine", str(XP_ROOT / "tools/x86/midl.exe"),
				"/env", "win32", "/Oicf", "/Zp8", "/oldnames",
				"/char", "unsigned", "/ms_ext", "/c_ext",
				"/DMIDL_PASS", "/DWIN32=300", "/D_WIN32=1", "/D_M_PPC", "/D_PPC_=1",
				"/I", win_path(XP_ROOT / "public/sdk/inc"),
				"/I", win_path(XP_ROOT / "public/internal/base/inc"),
				"/I", win_path(FUSION_ROOT / "inc"),
				"/I", win_path(FUSION_ROOT / "idl"),
				"/header", win_path(hdr),
				"/iid", win_path(iid),
				"/proxy", "nul",
				"/dlldata", "nul",
				f"{idl_name}.idl",
			]
			print(f"[midl] {idl_name}.idl")
			r = subprocess.run(cmd, cwd=FUSION_ROOT / "idl", env=wine_env(), capture_output=True, text=True)
			if r.returncode != 0:
				sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
				raise SystemExit(f"midl failed for {idl_name}.idl")

	# 2. Generate Messages.hi, Messages.mc, Messages.h, Messages.rc, MSG00409.bin
	msg_x = FUSION_ROOT / "eventlog/messages.x"
	msg_hi = GEN_LOCAL_DIR / "Messages.hi"
	msg_mc = GEN_LOCAL_DIR / "Messages.mc"
	msg_h = GEN_LOCAL_DIR / "Messages.h"
	if not msg_hi.exists():
		r = subprocess.run(
			[str(CLANG), "-E", "-P", "-x", "c", "-DCPLUSPLUS_INVOKED", str(msg_x)],
			capture_output=True, text=True, check=True,
		)
		msg_hi.write_text(r.stdout)
	if not msg_mc.exists():
		r = subprocess.run(
			[str(CLANG), "-E", "-P", "-x", "c", "-DMC_INVOKED", str(msg_x)],
			capture_output=True, text=True, check=True,
		)
		msg_mc.write_text(r.stdout)
	if not msg_h.exists():
		cmd = [
			"wine", str(XP_ROOT / "tools/x86/mc.exe"),
			"-b",
			"-h", win_path(GEN_LOCAL_DIR),
			"-r", win_path(GEN_LOCAL_DIR),
			win_path(msg_mc),
		]
		print("[mc] Messages.mc")
		r = subprocess.run(cmd, env=wine_env(), capture_output=True, text=True)
		if r.returncode != 0:
			sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
			raise SystemExit("mc.exe failed on Messages.mc")

	# Lowercase aliases for Linux case-sensitive includes
	for alias, target in [
		("messages.h", "Messages.h"),
		("messages.hi", "Messages.hi"),
		("messages.rc", "Messages.rc"),
	]:
		p = GEN_LOCAL_DIR / alias
		if p.is_symlink() or p.exists():
			p.unlink()
		p.symlink_to(target)

	stage = stage_component(
		BUILD_ROOT, XP_ROOT, "sxs",
		subtrees=["base/win32/fusion/inc", "base/win32/fusion/xmlparser"],
	)
	patched = stage / "base/win32/fusion"
	headers = stage_component(BUILD_ROOT, XP_ROOT, "com-headers")
	publish(headers / "public/sdk/inc/comdef.h", INC_DIR / "comdef.h")
	sxsapi_alias = INC_DIR / "SxsApi.h"
	if sxsapi_alias.is_symlink() or sxsapi_alias.exists():
		sxsapi_alias.unlink()
	sxsapi_alias.symlink_to(XP_ROOT / "public/internal/base/inc/sxsapi.h")

	# Export def
	sxs_def = GEN_LOCAL_DIR / "sxs.def"
	shutil.copy2(FUSION_ROOT / "dll/whistler/sxs.def", sxs_def)

	# Auto-create case-mismatch header symlinks for Linux filesystems
	fusion_dirs = [
		patched / "inc",
		FUSION_ROOT / "inc/win",
		FUSION_ROOT / "sxs",
		patched / "xmlparser",
		FUSION_ROOT / "id",
		FUSION_ROOT / "dll",
		FUSION_ROOT / "dll/whistler",
		FUSION_ROOT / "eventlog",
		FUSION_ROOT / "utils",
		FUSION_ROOT / "xml",
		FUSION_ROOT / "sxsmain",
	]
	files_by_low: dict[str, Path] = {}
	for d in fusion_dirs:
		if not d.exists():
			continue
		for p in d.iterdir():
			if p.is_file() and p.suffix.lower() in (".h", ".hxx", ".inl", ".hi"):
				files_by_low.setdefault(p.name.lower(), p)
	import re
	for d in fusion_dirs:
		if not d.exists():
			continue
		for p in d.iterdir():
			if p.is_file() and p.suffix.lower() in (".h", ".hxx", ".inl", ".c", ".cpp", ".cxx"):
				txt = p.read_text(errors="ignore")
				for m in re.finditer(r'#\s*include\s*["<]([^">/\\]+)[">]', txt):
					inc = m.group(1)
					low = inc.lower()
					if low in files_by_low and files_by_low[low].name != inc:
						alias = INC_DIR / inc
						if alias.is_symlink() or alias.exists():
							alias.unlink()
						alias.symlink_to(files_by_low[low])

	return sxs_def, patched


def find_case_insensitive(directory: Path, name: str) -> Path:
	exact = directory / name
	if exact.exists():
		return exact
	low = name.lower()
	for p in directory.iterdir():
		if p.name.lower() == low:
			return p
	raise FileNotFoundError(f"{directory}/{name}")


def build(jobs: int, keep_going: int) -> int:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	sxs_def, patched = stage_generated()

	base_incs = [
		INC_DIR,
		GEN_LOCAL_DIR,
		patched / "inc",
		FUSION_ROOT / "inc/win",
		FUSION_ROOT / "sxs",
		patched / "xmlparser",
		FUSION_ROOT / "id",
		FUSION_ROOT / "dll",
		FUSION_ROOT / "dll/whistler",
		FUSION_ROOT / "eventlog",
		CRT_INC_DIR,
		MSVCRT_GEN_INC,
		GEN_DIR / "inc",
		XP_ROOT / "public/internal/base/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/com/inc",
		XP_ROOT / "public/internal/admin/inc",
		SRC_DIR / "public/internal/base/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "base/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/sdk/inc/crt",
	]

	subdir_extra_incs = {
		"utils": [FUSION_ROOT / "utils"],
		"xmlparser": [patched / "xmlparser"],
		"id": [FUSION_ROOT / "id"],
		"xml": [FUSION_ROOT / "xml"],
		"eventlog": [FUSION_ROOT / "eventlog"],
		"sxsmain": [FUSION_ROOT / "sxsmain"],
		"sxs": [FUSION_ROOT / "sxs"],
		"uuid": [FUSION_ROOT / "uuid"],
	}

	link_libs = [
		LIB_DIR / "ntdll.lib",
		LIB_DIR / "kernel32.lib",
		LIB_DIR / "kernl32p.lib",
		LIB_DIR / "advapi32.lib",
		LIB_DIR / "msvcrt.lib",
	]

	lflags = [
		"/machine:ppc",
		"/dll",
		"/nodefaultlib",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/base:0x65000000",
		"/entry:_DllMainCRTStartup",
		f"/def:{sxs_def}",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		"/opt:ref",
		"/opt:noicf",
	]

	inc_flags = [f"-I{d}" for d in base_incs]
	cflags = BASE_FLAGS + C_ONLY_FLAGS + inc_flags
	cxxflags = BASE_FLAGS + CXX_ONLY_FLAGS + inc_flags

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"clangxx = {CLANGXX}",
		f"lld_link = {LLD_LINK}",
		f"cflags = {qflags(cflags)}",
		f"cxxflags = {qflags(cxxflags)}",
		f"lflags = {qflags(lflags)}",
		"",
		"rule cc",
		"  command = $clang $extra_inc $cflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule cxx",
		"  command = $clangxx $extra_inc $cxxflags -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"",
		"rule link_dll",
		"  command = $lld_link $lflags /out:$out @$rsp",
		"  rspfile = $rsp",
		"  rspfile_content = $in_newline $libs",
		"  description = LINK $out",
		"",
	]

	# Removing a patch can restore a symlink to an older XP source.
	layout = OUT_DIR / "components/sxs.layers"
	objs: list[Path] = []
	for subdir, fname in SXS_SOURCES:
		src = patched / subdir / fname
		if not src.is_file():
			src = find_case_insensitive(FUSION_ROOT / subdir, fname)
		obj = OBJ_DIR / f"{subdir}_{Path(fname).stem}.obj"
		rule = "cc" if fname.endswith(".c") else "cxx"
		extra = " ".join(f"-I{esc(str(d))}" for d in subdir_extra_incs.get(subdir, []))
		lines.append(f"build {esc(str(obj))}: {rule} {esc(str(src))} | {esc(str(layout))}")
		lines.append(f"  extra_inc = {extra}")
		objs.append(obj)

	stubs_dir = SXS_DIR / "stubs"
	if stubs_dir.exists():
		for src in sorted(stubs_dir.glob("*.c")):
			obj = OBJ_DIR / f"stub_{src.stem}.obj"
			lines.append(f"build {esc(str(obj))}: cc {esc(str(src))} | {esc(str(layout))}")
			lines.append("  extra_inc =")
			objs.append(obj)
		for src in sorted(stubs_dir.glob("*.cpp")):
			obj = OBJ_DIR / f"stub_{src.stem}.obj"
			lines.append(f"build {esc(str(obj))}: cxx {esc(str(src))} | {esc(str(layout))}")
			lines.append("  extra_inc =")
			objs.append(obj)

	# Compile sxs.rc via Wine rc.exe
	res = OBJ_DIR / "sxs.res"
	if not res.exists():
		rc_cmd = [
			"wine", str(XP_ROOT / "tools/x86/rc.exe"), "/r",
			"/dWIN32", "/dWINNT=1", "/d_WIN32_WINNT=0x0501",
			f"/i{win_path(GEN_LOCAL_DIR)}",
			f"/i{win_path(FUSION_ROOT / 'dll/whistler')}",
			f"/i{win_path(FUSION_ROOT / 'dll')}",
			f"/i{win_path(FUSION_ROOT / 'inc')}",
			f"/i{win_path(XP_ROOT / 'public/internal/base/inc')}",
			f"/i{win_path(SRC_DIR / 'public/sdk/inc')}",
			f"/i{win_path(XP_ROOT / 'public/sdk/inc')}",
			"/fo", win_path(res),
			win_path(FUSION_ROOT / "dll/whistler/sxs.rc"),
		]
		r = subprocess.run(rc_cmd, env=wine_env(), capture_output=True, text=True)
		if r.returncode != 0:
			print(r.stdout + r.stderr, file=sys.stderr)
			return r.returncode
		raw = res.read_bytes()
		if len(raw) % 4 != 0:
			res.write_bytes(raw + b"\x00" * (4 - (len(raw) % 4)))
	objs.append(res)

	in_str = " ".join(esc(str(o)) for o in objs)
	libs_str = " ".join(esc(str(l)) for l in link_libs)
	lines.append(
		f"build {esc(str(OUT_DLL))}: link_dll {in_str} | {esc(str(sxs_def))} {libs_str}"
	)
	lines.append(f"  rsp = {OBJ_DIR / 'sxs.rsp'}")
	lines.append(f"  libs = {libs_str}")
	lines.append(f"default {esc(str(OUT_DLL))}")

	(SXS_DIR / "build.ninja").write_text("\n".join(lines) + "\n")

	cmd = ["ninja", "-C", str(SXS_DIR)]
	if jobs > 0:
		cmd += ["-j", str(jobs)]
	if keep_going != 1:
		cmd += ["-k", str(keep_going)]
	rc = subprocess.run(cmd).returncode
	if rc == 0 and OUT_DLL.exists():
		print(f"[sxs] OK {OUT_DLL} ({OUT_DLL.stat().st_size:,} B)")
	return rc


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	ap.add_argument("-k", "--keep-going", type=int, default=1)
	args = ap.parse_args()
	return build(args.jobs, args.keep_going)


if __name__ == "__main__":
	sys.exit(main())
