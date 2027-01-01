#!/usr/bin/env python3
"""Build full Windows XP SP1 PowerPC lsasrv.dll and lsass.exe."""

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
OBJ = HERE / "obj_lsasrv"
XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM = Path("/opt/llvm-ppc-nt/bin")

sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(HERE))
from build_security_deps import parse_def_exports, verify_dll
from idl import generate as generate_idl
from sources import stage_component

CORE_SOURCES = [
	"ds/security/base/lsa/server/bndcache.cxx",
	"ds/security/base/lsa/server/credapi.cxx",
	"ds/security/base/lsa/server/credmgr.cxx",
	"ds/security/base/lsa/server/ctxtapi.cxx",
	"ds/security/base/lsa/server/debug.cxx",
	"ds/security/base/lsa/server/efssrv.cxx",
	"ds/security/base/lsa/server/efsapi.cxx",
	"ds/security/base/lsa/server/efsinit.cxx",
	"ds/security/base/lsa/server/efscert.cxx",
	"ds/security/base/lsa/server/encrypt.cxx",
	"ds/security/base/lsa/server/klpc.cxx",
	"ds/security/base/lsa/server/klpcstub.cxx",
	"ds/security/base/lsa/server/lht.cxx",
	"ds/security/base/lsa/server/lsawmi.c",
	"ds/security/base/lsa/server/lsastr.c",
	"ds/security/base/lsa/server/msvlayer.cxx",
	"ds/security/base/lsa/server/negotiat.cxx",
	"ds/security/base/lsa/server/negsupp.cxx",
	"ds/security/base/lsa/server/neglsa.cxx",
	"ds/security/base/lsa/server/param.cxx",
	"ds/security/base/lsa/server/policy.cxx",
	"ds/security/base/lsa/server/shmem.cxx",
	"ds/security/base/lsa/server/samhooks.cxx",
	"ds/security/base/lsa/server/scavenge.cxx",
	"ds/security/base/lsa/server/sesmgr.cxx",
	"ds/security/base/lsa/server/sht.cxx",
	"ds/security/base/lsa/server/sphelp.cxx",
	"ds/security/base/lsa/server/spinit.cxx",
	"ds/security/base/lsa/server/spmgr.cxx",
	"ds/security/base/lsa/server/sputil.cxx",
	"ds/security/base/lsa/server/thdpool.cxx",
	"ds/security/base/lsa/server/userkey.cxx",
	"ds/security/base/lsa/server/util.cxx",
	"ds/security/base/lsa/server/logons.cxx",
	"ds/security/base/lsa/server/snego.c",
	"ds/security/base/lsa/server/spnego.c",
]

CFILES_SOURCES = [
	"ds/security/base/lsa/server/cfiles/adtgenp.c",
	"ds/security/base/lsa/server/cfiles/adtgens.c",
	"ds/security/base/lsa/server/cfiles/adtinit.c",
	"ds/security/base/lsa/server/cfiles/adtifn.c",
	"ds/security/base/lsa/server/cfiles/adtlq.c",
	"ds/security/base/lsa/server/cfiles/adtmarshal.c",
	"ds/security/base/lsa/server/cfiles/adtpol.c",
	"ds/security/base/lsa/server/cfiles/adtutil.c",
	"ds/security/base/lsa/server/cfiles/adtbuild.c",
	"ds/security/base/lsa/server/cfiles/adtevent.c",
	"ds/security/base/lsa/server/cfiles/adtlog.c",
	"ds/security/base/lsa/server/cfiles/adtobjs.c",
	"ds/security/base/lsa/server/cfiles/aufilter.c",
	"ds/security/base/lsa/server/cfiles/auinit.c",
	"ds/security/base/lsa/server/cfiles/aucred.c",
	"ds/security/base/lsa/server/cfiles/aulogon.c",
	"ds/security/base/lsa/server/cfiles/aupckg.c",
	"ds/security/base/lsa/server/crserver.c",
	"ds/security/base/lsa/server/cfiles/credapi.c",
	"ds/security/base/lsa/server/cfiles/global.c",
	"ds/security/base/lsa/server/cfiles/lsaerror.c",
	"ds/security/base/lsa/server/cfiles/lsaifree.c",
	"ds/security/base/lsa/server/cfiles/lsainit.c",
	"ds/security/base/lsa/server/cfiles/lsarm.c",
	"ds/security/base/lsa/server/cfiles/lsasrvmm.c",
	"ds/security/base/lsa/server/cfiles/oldstub.c",
	"ds/security/base/lsa/server/cfiles/rpcinit.c",
	"ds/security/base/lsa/server/cfiles/sepriv.c",
	"ds/security/base/lsa/server/cfiles/services.c",
	"ds/security/base/lsa/server/cfiles/sidcache.c",
	"ds/security/base/lsa/server/cfiles/safemode.c",
	"ds/security/base/lsa/server/cfiles/eserver.c",
]

DSPOLICY_SOURCES = [
	"ds/security/base/lsa/server/dspolicy/dbaccnt.c",
	"ds/security/base/lsa/server/dspolicy/dbadmin.c",
	"ds/security/base/lsa/server/dspolicy/dbattr.c",
	"ds/security/base/lsa/server/dspolicy/dbdata.c",
	"ds/security/base/lsa/server/dspolicy/dbdomain.c",
	"ds/security/base/lsa/server/dspolicy/dbftrust.cxx",
	"ds/security/base/lsa/server/dspolicy/dbhandle.c",
	"ds/security/base/lsa/server/dspolicy/dbinit.c",
	"ds/security/base/lsa/server/dspolicy/dbinstac.c",
	"ds/security/base/lsa/server/dspolicy/dbinstal.c",
	"ds/security/base/lsa/server/dspolicy/dblusid.c",
	"ds/security/base/lsa/server/dspolicy/dbluname.c",
	"ds/security/base/lsa/server/dspolicy/dbluutil.c",
	"ds/security/base/lsa/server/dspolicy/dbmisc.c",
	"ds/security/base/lsa/server/dspolicy/dbnotify.c",
	"ds/security/base/lsa/server/dspolicy/dbobject.c",
	"ds/security/base/lsa/server/dspolicy/dbpob.c",
	"ds/security/base/lsa/server/dspolicy/dbpolex.c",
	"ds/security/base/lsa/server/dspolicy/dbpolicy.c",
	"ds/security/base/lsa/server/dspolicy/dbpriv.c",
	"ds/security/base/lsa/server/dspolicy/dbsamtst.c",
	"ds/security/base/lsa/server/dspolicy/dbsecret.c",
	"ds/security/base/lsa/server/dspolicy/dsattrs.c",
	"ds/security/base/lsa/server/dspolicy/dsdata.c",
	"ds/security/base/lsa/server/dspolicy/dsfixup.c",
	"ds/security/base/lsa/server/dspolicy/dslayer.c",
	"ds/security/base/lsa/server/dspolicy/dstrust.c",
	"ds/security/base/lsa/server/dspolicy/forest.c",
	"ds/security/base/lsa/server/dspolicy/lsads.c",
	"ds/security/base/lsa/server/dspolicy/lsawrap.c",
	"ds/security/base/lsa/server/dspolicy/netlogon.c",
	"ds/security/base/lsa/server/dspolicy/reglayer.c",
	"ds/security/base/lsa/server/dspolicy/rpcnotif.c",
]

LSACOMM_SOURCES = [
	"ds/security/base/lsa/common/cr.c",
	"ds/security/base/lsa/common/lsarpcmm.c",
	"ds/security/base/lsa/common/lsaprtl.c",
]

DSYSDBG_SOURCES = [
	"ds/security/common/debug/debuglib/debug.c",
	"ds/security/common/debug/debuglib/assert.c",
	"ds/security/common/debug/debuglib/except.c",
	"ds/security/common/debug/debuglib/safelock.c",
]

SECMISC_SOURCES = [
	"ds/security/protocols/kerberos/rtl/pac.cxx",
]

ALLOCA_SOURCES = [
	"ds/safealloca/alloca.c",
]

NLREPL_SOURCES = [
	"ds/nlrepl/nlrepl.c",
]

RPCUTIL_SOURCES = [
	"com/rpcutil/client.c",
	"com/rpcutil/server.c",
]

WXAPICLI_SOURCES = [
	"ds/security/common/wxlpc/client/wxcli.c",
	"ds/security/common/wxlpc/client/rng.c",
]

NETLIB_SOURCES = [
	"ds/netapi/netlib/eventlog.c",
	"ds/netapi/netlib/logonp.c",
	"ds/netapi/netlib/memalloc.c",
	"ds/netapi/netlib/ntstatus.c",
	"ds/netapi/netlib/names.c",
	"ds/netapi/netlib/ftnfoctx.c",
]


def esc(path: Path) -> str:
	return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return shlex.join(flags).replace("$", "$$")


def build(jobs: int, clean: bool) -> int:
	if clean and OBJ.exists():
		shutil.rmtree(OBJ)
	OBJ.mkdir(parents=True, exist_ok=True)

	idl_gen = generate_idl()
	stage_component(ROOT, XP, "win32-headers")
	deps_layer = stage_component(ROOT, XP, "security-deps") if any(
		(ROOT / kind / "security-deps").is_dir() for kind in ("patches", "overlays")
	) else None
	has_lsasrv_layer = any((ROOT / kind / "lsasrv").is_dir() for kind in ("patches", "overlays"))
	lsasrv_layer = stage_component(
		ROOT, XP, "lsasrv", subtrees=["ds/security/base/lsa/server"]
	) if has_lsasrv_layer else None

	layer_deps = [OUT / "components/win32-headers.layers"]
	if deps_layer is not None:
		layer_deps.append(OUT / "components/security-deps.layers")
	if lsasrv_layer is not None:
		layer_deps.append(OUT / "components/lsasrv.layers")

	def resolve(rel: str) -> Path:
		for lyr in (lsasrv_layer, deps_layer):
			if lyr is not None:
				cand = lyr / rel
				if cand.exists():
					return cand
		return XP / rel

	gen_inc = OBJ / "inc"
	gen_inc.mkdir(parents=True, exist_ok=True)
	userenv_alias = gen_inc / "Userenv.h"
	userenv_want = XP / "public/sdk/inc/userenv.h"
	if not userenv_alias.is_symlink() or userenv_alias.resolve() != userenv_want.resolve():
		userenv_alias.unlink(missing_ok=True)
		userenv_alias.symlink_to(userenv_want)
	dssetrpc_h = gen_inc / "dssetrpc.h"
	if not dssetrpc_h.exists():
		dssetrpc_h.write_text("/* Placeholder for unported DC-promotion RPC header. */\n#pragma once\n")

	base_includes = [
		gen_inc,
		idl_gen,
		idl_gen / "mc",
		*([lsasrv_layer / "ds/security/base/lsa/server"] if lsasrv_layer is not None else []),
		XP / "ds/security/base/lsa/server",
		XP / "ds/security/base/lsa/inc",
		XP / "ds/security/inc",
		XP / "ds/security/base/lsa/idl",
		XP / "ds/ds/src/inc",
		XP / "ds/ds/src/ntdsa/include",
		XP / "ds/security/dsrole/inc",
		XP / "ds/security/common/wxlpc/inc",
		XP / "ds/security/common/debug/inc",
		XP / "ds/security/common/debug/debuglib",
		XP / "ds/security/cryptoapi/secstor/dpapisvc",
		XP / "ds/inc",
		XP / "ds/netapi/inc",
		GEN / "inc",
		SRC / "base/ntos/inc",
		SRC / "public/internal/base/inc",
		XP / "public/internal/ds/inc",
		XP / "public/internal/ds/inc/crypto",
		XP / "public/internal/drivers/inc",
		XP / "public/internal/com/inc",
		XP / "public/internal/net/inc",
		XP / "public/internal/enduser/inc",
		XP / "public/internal/windows/inc",
		OUT / "components/win32-headers/@prepared/public/sdk/inc",
		SRC / "public/sdk/inc",
		SRC / "public/sdk/inc/crt",
		SRC / "public/oak/inc",
		XP / "public/sdk/inc",
		XP / "public/sdk/inc/crt",
	]

	common_flags = [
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
		"-DLSA_IGNORE_SIGNATURE",
		"-D__stdcall=",
		"-D__cdecl=",
		"-D__fastcall=",
		"-Werror=jump-seh-finally",
		"-Wno-pragma-pack",
		"-Wno-nonportable-include-path",
		"-Wno-microsoft-anon-tag",
		"-Wno-ignored-attributes",
		"-Wno-unknown-pragmas",
		"-Wno-microsoft-enum-forward-reference",
		"-Wno-visibility",
		"-Wno-gnu-folding-constant",
		"-Wno-comment",
		"-Wno-dangling-else",
		"-Wno-invalid-token-paste",
		"-Wno-multichar",
		"-Wno-extra-tokens",
		"-Wno-macro-redefined",
		"-Wno-writable-strings",
		"-Wno-ignored-pragma-intrinsic",
		"-Wno-invalid-source-encoding",
		"-Wno-dll-attribute-on-redeclaration",
		"-Wno-microsoft-cast",
	]
	c_flags = [
		"-std=gnu89",
		"-fcommon",
		"-DLANGUAGE_C",
		"-Wno-incompatible-pointer-types",
		"-Wno-incompatible-function-pointer-types",
		"-Wno-int-conversion",
		"-Wno-implicit-function-declaration",
		"-Wno-implicit-int",
		"-Wno-return-type",
	]
	cxx_flags = [
		"-std=c++98",
		"-fms-extensions",
		"-fms-compatibility",
		"-fms-compatibility-version=13.00",
		"-fno-exceptions",
		"-fno-rtti",
		"-fno-sized-deallocation",
		"-fno-threadsafe-statics",
		"-fno-assume-sane-operator-new",
		"-fcheck-new",
		"-Xclang",
		"-fno-wchar",
		"-Wno-microsoft-goto",
		"-Wno-microsoft-include",
		"-Wno-microsoft-extra-qualification",
		"-Wno-inline-new-delete",
		"-Wno-c++11-narrowing",
		"-Wno-register",
	]

	netlib_includes = [
		XP / "ds/netapi/inc",
		XP / "ds/netapi/netlib",
		XP / "ds/inc",
		XP / "public/internal/net/inc",
		XP / "public/internal/ds/inc",
		SRC / "public/internal/base/inc",
		SRC / "base/ntos/inc",
		GEN / "inc",
		OUT / "components/win32-headers/@prepared/public/sdk/inc",
		SRC / "public/sdk/inc",
		SRC / "public/sdk/inc/crt",
		SRC / "public/oak/inc",
		XP / "public/sdk/inc",
		XP / "public/sdk/inc/crt",
	]

	lines = [
		"ninja_required_version = 1.5",
		f"common = {qflags(common_flags)}",
		f"base_inc = {qflags([f'-I{d}' for d in base_includes])}",
		f"netlib_inc = {qflags([f'-I{d}' for d in netlib_includes])}",
		"rule cc",
		f"  command = {LLVM}/clang $common {qflags(c_flags)} $extra $base_inc -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cc_netlib",
		f"  command = {LLVM}/clang $common {qflags(c_flags)} $extra $netlib_inc -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		f"  command = {LLVM}/clang++ $common {qflags(cxx_flags)} $extra $base_inc -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule rc",
		f"  command = {LLVM}/llvm-rc /C 1252 /I{esc(idl_gen / 'mc')} /I{esc(XP / 'ds/security/base/lsa/server')} "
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

	def add_group(group: str, rels: list[str], extra: list[str], c_rule: str = "cc") -> None:
		extra_s = qflags(extra)
		for rel in rels:
			src = resolve(rel)
			obj = OBJ / group / f"{src.stem}.obj"
			obj.parent.mkdir(parents=True, exist_ok=True)
			rule = "cxx" if src.suffix.lower() in (".cxx", ".cpp") else c_rule
			lines.append(f"build {esc(obj)}: {rule} {esc(src)}{dep_str}")
			if extra_s:
				lines.append(f"  extra = {extra_s}")
			objects.append(obj)

	add_group("core", CORE_SOURCES, ["-DLSA_SERVER_COMPILED"])
	add_group("cfiles", CFILES_SOURCES, ["-DNO_DS_HEADERS"])
	add_group("dspolicy", DSPOLICY_SOURCES, [f"-I{XP / 'ds/security/base/lsa/server/dspolicy'}"])
	add_group("lsacomm", LSACOMM_SOURCES, [])
	add_group("dsysdbg", DSYSDBG_SOURCES, [])
	add_group("secmisc", SECMISC_SOURCES, [
		"-DSECURITY_WIN32",
		f"-I{XP / 'ds/security/protocols/kerberos/inc'}",
		f"-I{XP / 'ds/security/protocols/kerberos/idl'}",
		f"-I{XP / 'ds/security/protocols/kerberos/rtl'}",
	])
	add_group("alloca", ALLOCA_SOURCES, [])
	add_group("nlrepl", NLREPL_SOURCES, ["-DWIN32_LEAN_AND_MEAN"])
	add_group("rpcutil", RPCUTIL_SOURCES, [f"-I{XP / 'com/inc'}"])
	add_group("wxapicli", WXAPICLI_SOURCES, [f"-I{XP / 'ds/security/common/wxlpc/client'}"])
	add_group("netlib", NETLIB_SOURCES, [], c_rule="cc_netlib")

	# Generated MIDL stubs
	for stub_name, extra_s in (
		("lsarpc_s.c", "-DLSA_SERVER_COMPILED"),
		("efsrpc_s.c", "-DLSA_SERVER_COMPILED -DSECURITY_WIN32"),
		("pacndr_c.c", f"-DSECURITY_WIN32 -I{XP / 'ds/security/protocols/kerberos/idl'} -I{XP / 'ds/security/protocols/kerberos/inc'}"),
	):
		src = idl_gen / stub_name
		obj = OBJ / "gen" / f"{src.stem}.obj"
		obj.parent.mkdir(parents=True, exist_ok=True)
		lines.append(f"build {esc(obj)}: cc {esc(src)}{dep_str}")
		lines.append(f"  extra = {extra_s}")
		objects.append(obj)

	# PowerPC rsa32 primitives
	rsa_obj = OBJ / "rsa32k.obj"
	lines.append(f"build {esc(rsa_obj)}: cc {esc(ROOT / 'ksecdd/rsa32k.c')}")
	objects.append(rsa_obj)

	# Netlib can also raise LAN Manager alerts if NetAPI is installed.
	alert_obj = OBJ / "alert_api.obj"
	lines.append(f"build {esc(alert_obj)}: cc {esc(ROOT / 'eventlog/alert_api.c')}{dep_str}")
	objects.append(alert_obj)

	# Peer/delayload stubs
	stubs_src = HERE / "lsasrv_stubs.c"
	if stubs_src.exists():
		stubs_obj = OBJ / "lsasrv_stubs.obj"
		lines.append(f"build {esc(stubs_obj)}: cc {esc(stubs_src)}{dep_str}")
		objects.append(stubs_obj)
	stubs_cxx = HERE / "lsasrv_stubs_cxx.cpp"
	if stubs_cxx.exists():
		stubs_cxx_obj = OBJ / "lsasrv_stubs_cxx.obj"
		lines.append(f"build {esc(stubs_cxx_obj)}: cxx {esc(stubs_cxx)}{dep_str}")
		objects.append(stubs_cxx_obj)

	# Resources
	rc_obj = OBJ / "lsa_rev.res"
	lines.append(f"build {esc(rc_obj)}: rc {esc(resolve('ds/security/base/lsa/server/lsa_rev.rc'))}")
	objects.append(rc_obj)

	lsasrv_def = resolve("ds/security/base/lsa/server/lsasrv.def")
	out_dll = OUT / "lsasrv.dll"
	out_lib = LIB / "lsasrv.lib"
	libs = [
		LIB / name for name in (
			"samsrv.lib",
			"samlib.lib",
			"secur32p.lib",
			"msasn1.lib",
			"cryptdll.lib",
			"rpcrt4.lib",
			"dnsapi.lib",
			"shlwapi.lib",
			"user32.lib",
			"advapi32.lib",
			"kernel32.lib",
			"msvcrt.lib",
			"ntdll.lib",
			"libcntpr.lib",
		)
	]
	link_inputs = " ".join(esc(p) for p in [*objects, *libs])
	lines.append(f"build {esc(out_dll)} | {esc(out_lib)}: link {link_inputs} | {esc(lsasrv_def)}")
	lines.append(
		f"  lflags = /base:0x75400000 /noentry /def:{esc(lsasrv_def)} /implib:{esc(out_lib)} /map:{esc(OBJ / 'lsasrv.map')}"
	)

	# Build real XP lsass.exe (dsexe/main.c + dsexe/lsass.c) linking lsasrv.lib
	lines.append("rule link_exe")
	lines.append(
		f"  command = {LLVM}/lld-link /machine:ppc /nodefaultlib /opt:ref /errorlimit:0 "
		f"/subsystem:windows,5.01 /version:5.01 /entry:mainNoCRTStartup /stack:1048576,24576 "
		f"/largeaddressaware /dynamicbase:no /nxcompat:no /tsaware:no /merge:.reldata=.rdata "
		f"/base:0x01000000 /map:{esc(OBJ / 'lsass.map')} /out:$out $in"
	)
	lines.append("  description = LINK $out")

	exe_objs: list[Path] = []
	for rel in ("ds/security/base/lsa/server/dsexe/main.c", "ds/security/base/lsa/server/dsexe/lsass.c"):
		src = resolve(rel)
		obj = OBJ / "dsexe" / f"{src.stem}.obj"
		obj.parent.mkdir(parents=True, exist_ok=True)
		lines.append(f"build {esc(obj)}: cc {esc(src)}{dep_str}")
		lines.append("  extra = -DLSA_BLD_DS -DLSASRV_EXPORT -DEXPORT")
		exe_objs.append(obj)
	out_exe = OUT / "lsass.exe"
	exe_libs = [out_lib, LIB / "samsrv.lib", LIB / "advapi32.lib", LIB / "kernel32.lib", LIB / "rpcrt4.lib", LIB / "ntdll.lib", LIB / "libcntpr.lib"]
	lines.append(f"build {esc(out_exe)}: link_exe {' '.join(esc(p) for p in [*exe_objs, *exe_libs])}")
	lines.append(f"default {esc(out_dll)} {esc(out_exe)}")

	(HERE / "build_lsasrv.ninja").write_text("\n".join(lines) + "\n")
	rc = subprocess.run(["ninja", "-f", "build_lsasrv.ninja", "-k", "0", "-j", str(jobs)], cwd=HERE).returncode
	if rc != 0:
		return rc
	print(f"[lsasrv] OK {out_dll} ({out_dll.stat().st_size:,} bytes), {out_exe} ({out_exe.stat().st_size:,} bytes)")
	verify_dll(out_dll, parse_def_exports(lsasrv_def))
	verify_dll(out_exe, set())
	return 0


if __name__ == "__main__":
	parser = argparse.ArgumentParser(description="Build full XP SP1 PowerPC lsasrv.dll")
	parser.add_argument("-j", "--jobs", type=int, default=8)
	parser.add_argument("--clean", action="store_true")
	args = parser.parse_args()
	sys.exit(build(args.jobs, args.clean))
