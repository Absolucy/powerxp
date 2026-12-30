#!/usr/bin/env python3
"""Build Windows XP SP1 PowerPC samsrv.dll (Security Account Manager server)."""

from __future__ import annotations

import argparse
from pathlib import Path
import shlex
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = ROOT / "out"
SRC = OUT / "src"
GEN = OUT / "gen"
LIB = OUT / "lib"
OBJ = HERE / "obj_samsrv"
XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM = Path("/opt/llvm-ppc-nt/bin")

sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(HERE))
from build_security_deps import parse_def_exports, verify_dll
from idl import generate as generate_idl
from sources import stage_component

SAMSRV_SOURCES = [
	"ds/ds/src/sam/server/display.c",
	"ds/ds/src/sam/server/dsdsply.c",
	"ds/ds/src/sam/server/alias.c",
	"ds/ds/src/sam/server/almember.c",
	"ds/ds/src/sam/server/assert.c",
	"ds/ds/src/sam/server/attr.c",
	"ds/ds/src/sam/server/bldsam3.c",
	"ds/ds/src/sam/server/close.c",
	"ds/ds/src/sam/server/context.c",
	"ds/ds/src/sam/server/dbgutil.c",
	"ds/ds/src/sam/server/domain.c",
	"ds/ds/src/sam/server/dsdomain.c",
	"ds/ds/src/sam/server/dsmember.c",
	"ds/ds/src/sam/server/dsmodify.c",
	"ds/ds/src/sam/server/dslayer.c",
	"ds/ds/src/sam/server/dsrmpwd.c",
	"ds/ds/src/sam/server/dsutil.c",
	"ds/ds/src/sam/server/enum.c",
	"ds/ds/src/sam/server/gentab2.c",
	"ds/ds/src/sam/server/global.c",
	"ds/ds/src/sam/server/group.c",
	"ds/ds/src/sam/server/lock.c",
	"ds/ds/src/sam/server/log.c",
	"ds/ds/src/sam/server/nametbl.c",
	"ds/ds/src/sam/server/notify.c",
	"ds/ds/src/sam/server/oldstub.c",
	"ds/ds/src/sam/server/ridmgr.c",
	"ds/ds/src/sam/server/rundown.c",
	"ds/ds/src/sam/server/samaudit.c",
	"ds/ds/src/sam/server/samifree.c",
	"ds/ds/src/sam/server/samss.c",
	"ds/ds/src/sam/server/samtrace.c",
	"ds/ds/src/sam/server/secdescr.c",
	"ds/ds/src/sam/server/security.c",
	"ds/ds/src/sam/server/server.c",
	"ds/ds/src/sam/server/sdconvrt.c",
	"ds/ds/src/sam/server/sdcache.c",
	"ds/ds/src/sam/server/ntdsguid.c",
	"ds/ds/src/sam/server/user.c",
	"ds/ds/src/sam/server/utility.c",
	"ds/ds/src/sam/server/upgrade.c",
	"ds/ds/src/sam/server/credman.cxx",
	"ds/ds/src/sam/server/usrprop.c",
	"ds/ds/src/sam/server/usrlogon.c",
	"ds/ds/src/sam/server/dsbackup.c",
	"ds/ds/src/sam/server/rng.c",
	"ds/ds/src/sam/server/enckey.c",
	"ds/ds/src/sam/server/promote.c",
	"ds/ds/src/sam/server/pek.c",
	"ds/ds/src/sam/server/gclookup.c",
	"ds/ds/src/sam/server/usrparms.c",
	"ds/ds/src/sam/server/syskey.c",
	"ds/ds/src/sam/server/extsid.c",
]

SITE_SOURCES = [
	"ds/ds/src/sam/server/site.c",
]

NLREPL_SOURCES = [
	"ds/nlrepl/nlrepl.c",
]

RPCUTIL_SOURCES = [
	"com/rpcutil/client.c",
	"com/rpcutil/server.c",
	"com/rpcutil/midluser.c",
]


def esc(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return shlex.join(flags).replace("$", "$$")


def build_implib() -> int:
	LIB.mkdir(parents=True, exist_ok=True)
	samsrv_def = XP / "ds/ds/src/sam/server/dll/samsrv.def"
	out_lib = LIB / "samsrv.lib"
	cmd = [
		str(LLVM / "llvm-lib"),
		"/machine:ppc",
		f"/def:{samsrv_def}",
		f"/out:{out_lib}",
	]
	rc = subprocess.run(cmd).returncode
	if rc == 0:
		print(f"[samsrv] implib OK {out_lib}")
	return rc


def build(jobs: int, clean: bool) -> int:
	if clean and OBJ.exists():
		shutil.rmtree(OBJ)
	OBJ.mkdir(parents=True, exist_ok=True)

	idl_gen = generate_idl()
	stage_component(ROOT, XP, "win32-headers")
	lsasrv_layer = stage_component(ROOT, XP, "lsasrv", subtrees=["ds/security/base/lsa/server"]) if any(
		(ROOT / kind / "lsasrv").is_dir() for kind in ("patches", "overlays")
	) else None
	has_samsrv_layer = any((ROOT / kind / "samsrv").is_dir() for kind in ("patches", "overlays"))
	samsrv_layer = stage_component(
		ROOT, XP, "samsrv", subtrees=["ds/ds/src/sam/server"]
	) if has_samsrv_layer else None

	layer_deps = [OUT / "components/win32-headers.layers"]
	if lsasrv_layer is not None:
		layer_deps.append(OUT / "components/lsasrv.layers")
	if samsrv_layer is not None:
		layer_deps.append(OUT / "components/samsrv.layers")

	def resolve(rel: str) -> Path:
		for lyr in (samsrv_layer, lsasrv_layer):
			if lyr is not None:
				cand = lyr / rel
				if cand.exists():
					return cand
		return XP / rel

	samsrv_srv_dir = (samsrv_layer / "ds/ds/src/sam/server") if samsrv_layer is not None else (XP / "ds/ds/src/sam/server")

	includes = [
		idl_gen,
		samsrv_srv_dir,
		XP / "ds/ds/src/sam/server",
		XP / "ds/ds/src/sam/server/dll",
		XP / "ds/ds/src/sam/inc",
		XP / "ds/ds/src/sam/idl",
		XP / "ds/ds/src/inc",
		XP / "ds/ds/src/ntdsa/include",
		XP / "ds/ds/src/idl",
		XP / "ds/security/common/wxlpc/inc",
		XP / "ds/security/common/wxlpc/client",
		XP / "ds/security/inc",
		XP / "ds/inc",
		XP / "com/inc",
		GEN / "inc",
		SRC / "base/ntos/inc",
		SRC / "public/internal/base/inc",
		XP / "public/internal/ds/inc",
		XP / "public/internal/ds/inc/crypto",
		XP / "public/internal/com/inc",
		XP / "public/internal/net/inc",
		XP / "public/internal/drivers/inc",
		OUT / "components/win32-headers/@prepared/public/sdk/inc",
		SRC / "public/sdk/inc",
		SRC / "public/sdk/inc/crt",
		SRC / "public/oak/inc",
		XP / "public/sdk/inc",
		XP / "public/sdk/inc/crt",
	]

	common = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603",
		"-mhard-float",
		"-fno-builtin",
		"-fno-strict-aliasing",
		"-ftrivial-auto-var-init=zero",
		"-fasync-exceptions",
		"-ffunction-sections",
		"-fdata-sections",
		"-O2",
		"-D_WIN32_WINNT=0x0501",
		"-DWINVER=0x0501",
		"-DNTDDI_VERSION=0x05010100",
		"-DWIN32=100",
		"-DWINNT=1",
		"-DPPC=1",
		"-D_PPC_=1",
		"-D_M_PPC",
		"-DDEVL=1",
		"-D_NTSDK",
		"-DFPO=1",
		"-DUNICODE",
		"-D_UNICODE",
		"-DRPC_NO_WINDOWS_H",
		"-D__stdcall=",
		"-D__cdecl=",
		"-D__fastcall=",
		"-Werror=jump-seh-finally",
		"-Wno-pragma-pack",
		"-Wno-nonportable-include-path",
		"-Wno-microsoft-anon-tag",
		"-Wno-ignored-attributes",
		"-Wno-unknown-pragmas",
		"-Wno-visibility",
		"-Wno-comment",
		"-Wno-macro-redefined",
		"-Wno-writable-strings",
		"-Wno-ignored-pragma-intrinsic",
		"-Wno-int-conversion",
		"-Wno-return-type",
		"-Wno-extra-tokens",
		*[f"-I{d}" for d in includes],
	]
	c_flags = [
		"-std=gnu89", "-fcommon", "-DLANGUAGE_C",
		"-Wno-incompatible-pointer-types", "-Wno-incompatible-function-pointer-types",
		"-Wno-implicit-function-declaration", "-Wno-implicit-int",
	]
	cxx_flags = [
		"-std=gnu++98", "-fno-exceptions", "-fno-rtti", "-fms-compatibility",
		"-Wno-register", "-Wno-invalid-offsetof", "-Wno-c++11-narrowing",
		"-Wno-delete-incomplete", "-Wno-switch",
	]

	lines = [
		"ninja_required_version = 1.5",
		f"common = {qflags(common)}",
		"rule cc",
		f"  command = {LLVM}/clang $common {qflags(c_flags)} $extra -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		f"  command = {LLVM}/clang++ $common {qflags(cxx_flags)} $extra -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule rc",
		f"  command = {LLVM}/llvm-rc /C 1252 /I{esc(idl_gen / 'sam_mc')} /I{esc(XP / 'ds/ds/src/sam/server')} "
		f"/I{esc(SRC / 'public/sdk/inc')} /I{esc(SRC / 'public/sdk/inc/crt')} /I{esc(SRC / 'public/oak/inc')} "
		f"/D_PPC_=1 /DPPC=1 /DWINNT=1 /U_WIN64 /FO$out $in",
		"  description = RC $out",
		"rule link",
		f"  command = {LLVM}/lld-link /machine:ppc /nodefaultlib /dll /opt:ref /errorlimit:0 "
		f"/subsystem:windows,5.01 /version:5.01 /dynamicbase:no /nxcompat:no /tsaware:no /merge:.reldata=.rdata "
		f"$lflags /out:$out @$out.rsp",
		"  rspfile = $out.rsp",
		"  rspfile_content = $in",
		"  description = LINK $out",
	]

	dep_str = " | " + " ".join(esc(d) for d in layer_deps)
	objects: list[Path] = []

	def add_group(group: str, rels: list[str], extra: list[str]) -> None:
		extra_s = qflags(extra)
		for rel in rels:
			src = resolve(rel)
			obj = OBJ / group / f"{src.stem}.obj"
			obj.parent.mkdir(parents=True, exist_ok=True)
			rule = "cxx" if src.suffix.lower() in (".cxx", ".cpp") else "cc"
			lines.append(f"build {esc(obj)}: {rule} {esc(src)}{dep_str}")
			if extra_s:
				lines.append(f"  extra = {extra_s}")
			objects.append(obj)

	add_group("server", SAMSRV_SOURCES, [])
	add_group("server", SITE_SOURCES, ["-DWIN32_LEAN_AND_MEAN"])
	add_group("nlrepl", NLREPL_SOURCES, ["-DWIN32_LEAN_AND_MEAN"])
	add_group("rpcutil", RPCUTIL_SOURCES, [])
	add_group("wxapicli", ["ds/security/common/wxlpc/client/wxcli.c"], [])

	stub_obj = OBJ / "gen/samrpc_s.obj"
	stub_obj.parent.mkdir(parents=True, exist_ok=True)
	lines.append(f"build {esc(stub_obj)}: cc {esc(idl_gen / 'samrpc_s.c')}{dep_str}")
	objects.append(stub_obj)

	rsa_obj = OBJ / "rsa32k.obj"
	lines.append(f"build {esc(rsa_obj)}: cc {esc(ROOT / 'ksecdd/rsa32k.c')}")
	objects.append(rsa_obj)

	stubs_src = HERE / "samsrv_stubs.c"
	if stubs_src.exists():
		stubs_obj = OBJ / "samsrv_stubs.obj"
		lines.append(f"build {esc(stubs_obj)}: cc {esc(stubs_src)}{dep_str}")
		objects.append(stubs_obj)

	rc_obj = OBJ / "sam_rev.res"
	lines.append(f"build {esc(rc_obj)}: rc {esc(resolve('ds/ds/src/sam/server/sam_rev.rc'))}")
	objects.append(rc_obj)

	samsrv_def = resolve("ds/ds/src/sam/server/dll/samsrv.def")
	out_dll = OUT / "samsrv.dll"
	out_lib = LIB / "samsrv.lib"
	libs = [
		LIB / name for name in (
			"lsasrv.lib",
			"cryptdll.lib",
			"rpcrt4.lib",
			"ws2_32.lib",
			"dnsapi.lib",
			"user32.lib",
			"advapi32.lib",
			"kernel32.lib",
			"msvcrt.lib",
			"ntdll.lib",
			"libcntpr.lib",
		)
	]
	lines.append(f"build {esc(out_dll)} | {esc(out_lib)}: link {' '.join(esc(p) for p in [*objects, *libs])} | {esc(samsrv_def)}")
	lines.append(
		f"  lflags = /base:0x75500000 /noentry /def:{esc(samsrv_def)} /implib:{esc(out_lib)} /map:{esc(OBJ / 'samsrv.map')}"
	)
	lines.append(f"default {esc(out_dll)}")

	(HERE / "build_samsrv.ninja").write_text("\n".join(lines) + "\n")
	rc = subprocess.run(["ninja", "-f", "build_samsrv.ninja", "-k", "0", "-j", str(jobs)], cwd=HERE).returncode
	if rc != 0:
		return rc
	print(f"[samsrv] OK {out_dll} ({out_dll.stat().st_size:,} bytes)")
	verify_dll(out_dll, parse_def_exports(samsrv_def))
	return 0


if __name__ == "__main__":
	parser = argparse.ArgumentParser(description="Build XP SP1 PowerPC samsrv.dll")
	parser.add_argument("-j", "--jobs", type=int, default=8)
	parser.add_argument("--clean", action="store_true")
	parser.add_argument("--implib-only", action="store_true")
	args = parser.parse_args()
	if args.implib_only:
		sys.exit(build_implib())
	sys.exit(build(args.jobs, args.clean))
