#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC rpcrt4.dll."""

from __future__ import annotations

import argparse
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

RPC_DIR = Path(__file__).resolve().parent
BUILD_ROOT = RPC_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
OBJ_DIR = RPC_DIR / "obj"
GEN_LOCAL_DIR = RPC_DIR / "gen"
RTIFS_GEN_DIR = GEN_LOCAL_DIR / "rtifs"
PPC_DIR = RPC_DIR / "ppc"
PATCHED_DIR = RPC_DIR / "patched"
INC_DIR = RPC_DIR / "inc"
STUBS_DIR = RPC_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
RPC_ROOT = XP_ROOT / "com/rpc"
MTRT_SRC = RPC_ROOT / "runtime/mtrt"
DBGLIB_SRC = RPC_ROOT / "runtime/dbglib"
CHARCONV_SRC = RPC_ROOT / "runtime/charconv"
TRANS_SRC = RPC_ROOT / "runtime/trans/common"
RTIFS_SRC = RPC_ROOT / "runtime/rtifs"
DLL_SRC = RPC_ROOT / "runtime/dll"
NDR20_SRC = RPC_ROOT / "ndr20"
NDRLIB_SRC = RPC_ROOT / "ndrlib"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_DLL = OUT_DIR / "rpcrt4.dll"
OUT_IMP = LIB_DIR / "rpcrt4.lib"

MTRT_SOURCES = [
	"startsvc.c",
	"lpcclnt.cxx",
	"lpcsvr.cxx",
	"async.cxx",
	"bcache.cxx",
	"binding.cxx",
	"bitset.cxx",
	"bufapi.cxx",
	"CellHeap.cxx",
	"clntapip.cxx",
	"dcebind.cxx",
	"dcecmisc.cxx",
	"dcecmmn.cxx",
	"dcestrng.cxx",
	"dcesvr.cxx",
	"dcethunk.cxx",
	"dceuuid.cxx",
	"delaytab.cxx",
	"dgclnt.cxx",
	"dgpkt.cxx",
	"dgsvr.cxx",
	"dispatch.c",
	"eeinfo.cxx",
	"epclnt.cxx",
	"epmapper.cxx",
	"epmgmt.cxx",
	"eventwrp.cxx",
	"gc.cxx",
	"handle.cxx",
	"hashtabl.cxx",
	"hndlsvr.cxx",
	"init.cxx",
	"LinkList.cxx",
	"locks.cxx",
	"memory.cxx",
	"miscnt.cxx",
	"msgapi.cxx",
	"mutex.cxx",
	"osfclnt.cxx",
	"osfpcket.cxx",
	"osfsvr.cxx",
	"principal.cxx",
	"ProtBind.cxx",
	"queue.cxx",
	"rpcobj.cxx",
	"rpcuuid.cxx",
	"sdict.cxx",
	"sdict2.cxx",
	"secclnt.cxx",
	"sinfoapi.cxx",
	"sset.cxx",
	"svrapip.cxx",
	"svrbind.cxx",
	"svrmgmt.c",
	"swmr.cxx",
	"threads.cxx",
	"tower.cxx",
	"uuidsup.cxx",
	"util.cxx",
]

DBGLIB_SOURCES = [
	"CellUtil.cxx",
	"DbgInit.cxx",
	"DbgPrint.cxx",
	"SecName.cxx",
	"SecUtil.cxx",
	"SvrUtil.cxx",
]

TRANS_SOURCES = [
	"afd.cxx",
	"complete.cxx",
	"Cookie.cxx",
	"loader.cxx",
	"cotrans.cxx",
	"dgtrans.cxx",
	"HndlCach.cxx",
	"HTTP2.cxx",
	"HttpRTS.cxx",
	"nptrans.cxx",
	"wsload.cxx",
	"wstrans.cxx",
	"tower.cxx",
	"httptran.cxx",
	"httpreg.cxx",
	"regexp.cxx",
	"util.cxx",
	"Protocol.cxx",
	"WHttpImp.cxx",
	"ipxname.cxx",
]

NDR20_SOURCES = [
	"async.cxx",
	"asyncu.cxx",
	"attack.cxx",
	"auxilary.cxx",
	"bufsize.cxx",
	"cltcall.cxx",
	"cvtf.cxx",
	"cvtg.cxx",
	"cvtglo.cxx",
	"cvtibm.cxx",
	"endian.cxx",
	"factory.cxx",
	"free.cxx",
	"fullptr.cxx",
	"global.cxx",
	"hndl.cxx",
	"iid.cxx",
	"memsize.cxx",
	"misc.cxx",
	"mrshl.cxx",
	"mrshlp.cxx",
	"pickle.cxx",
	"pipes.cxx",
	"proxy.cxx",
	"registry.cxx",
	"rpcssm.cxx",
	"sh.cxx",
	"srvcall.cxx",
	"srvout.cxx",
	"stream.cxx",
	"stub.cxx",
	"tiutil.cxx",
	"typeinfo.cxx",
	"udt.cxx",
	"unmrshl.cxx",
	"relmrl.cxx",
	"unmrshlp.cxx",
	"mulsyntx.cxx",
	"pointerq.cxx",
]

NDRLIB_SOURCES = [
	"ccontext.cxx",
	"CtxColl.cxx",
	"scontext.cxx",
	"charconv.cxx",
	"dataconv.cxx",
	"intconv.cxx",
	"floatc.cxx",
	"help.c",
]

RTIFS_C_SOURCES = [
	"conv_c.c",
	"conv_s.c",
	"convc_c.c",
	"convc_s.c",
	"DbgIdl_c.c",
	"EEInfo_c.c",
	"epmp_c.c",
	"mgmt_c.c",
	"mgmt_s.c",
	"mqmgr_c.c",
]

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
	"-DNTENV",
	"-DWIN32RPC",
	"-DNTWIN32RPC",
	"-D_RPCRT4_",
	"-DMSWMSG",
	"-DSTD_CALL",
	"-DCONDITION_HANDLING=1",
	"-DNT_INST=0",
	"-DDEVL=1",
	"-DNDEBUG=1",
	"-D__RPC_WIN32__",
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
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = ["-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation", "-fno-threadsafe-statics", "-Xclang", "-fno-wchar"]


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


_CI_CACHE: dict[Path, dict[str, Path]] = {}


def resolve_ci(directory: Path, name: str) -> Path:
	p = directory / name
	if p.exists():
		return p
	idx = _CI_CACHE.get(directory)
	if idx is None:
		idx = {c.name.lower(): c for c in directory.iterdir()} if directory.exists() else {}
		_CI_CACHE[directory] = idx
	hit = idx.get(name.lower())
	if hit is None:
		raise FileNotFoundError(f"Missing source {name} in {directory}")
	return hit


def win_path(p: Path) -> str:
	return "Z:" + str(p.resolve()).replace("/", "\\")


def run_midl(idl_name: str, extra_args: list[str], outputs: list[Path]) -> None:
	if all(p.exists() for p in outputs):
		return
	RTIFS_GEN_DIR.mkdir(parents=True, exist_ok=True)
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	cmd = [
		"wine",
		str(XP_ROOT / "tools/x86/midl.exe"),
		"/env", "win32",
		"/Os",
		"/c_ext",
		"/ms_ext",
		"/oldnames",
		"/DNTENV",
		"/D_M_PPC",
		"/D_PPC_=1",
		"/DWIN32",
		"/D_WIN32",
		"/I", "..\\mtrt",
		"/I", win_path(XP_ROOT / "public/sdk/inc"),
		"/I", win_path(XP_ROOT / "public/internal/base/inc"),
		*extra_args,
		idl_name,
	]
	print(f"[midl] {idl_name}")
	r = subprocess.run(cmd, cwd=RTIFS_SRC, env=env, capture_output=True, text=True)
	if r.returncode != 0:
		sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
		raise SystemExit(f"midl failed for {idl_name}")


def generate_rtifs() -> None:
	g = RTIFS_GEN_DIR
	run_midl("nbase.idl", ["/server", "none", "/client", "none", "/header", win_path(g / "nbase.h")], [g / "nbase.h"])
	run_midl("mgmt.idl", ["/prefix", "client", "_", "/header", win_path(g / "mgmt.h"), "/cstub", win_path(g / "mgmt_c.c"), "/sstub", win_path(g / "mgmt_s.c")], [g / "mgmt.h", g / "mgmt_c.c", g / "mgmt_s.c"])
	run_midl("conv.idl", ["/prefix", "client", "_", "/header", win_path(g / "conv.h"), "/cstub", win_path(g / "conv_c.c"), "/sstub", win_path(g / "conv_s.c")], [g / "conv.h", g / "conv_c.c", g / "conv_s.c"])
	run_midl("convc.idl", ["/prefix", "client", "_", "/header", win_path(g / "convc.h"), "/cstub", win_path(g / "convc_c.c"), "/sstub", win_path(g / "convc_s.c")], [g / "convc.h", g / "convc_c.c", g / "convc_s.c"])
	run_midl("epmp.idl", ["/D_CLIENT_PASS_", "/server", "none", "/header", win_path(g / "epmp.h"), "/cstub", win_path(g / "epmp_c.c")], [g / "epmp.h", g / "epmp_c.c"])
	run_midl("mqmgr.idl", ["/server", "none", "/header", win_path(g / "mqmgr.h"), "/cstub", win_path(g / "mqmgr_c.c")], [g / "mqmgr.h", g / "mqmgr_c.c"])
	run_midl("dbgidl.idl", ["/server", "none", "/header", win_path(g / "DbgIdl.h"), "/cstub", win_path(g / "DbgIdl_c.c")], [g / "DbgIdl.h", g / "DbgIdl_c.c"])
	run_midl("eeinfo.idl", ["/server", "none", "/header", win_path(g / "EEInfo.h"), "/cstub", win_path(g / "EEInfo_c.c")], [g / "EEInfo.h", g / "EEInfo_c.c"])


def generate_ppc_ndr20() -> None:
	PPC_DIR.mkdir(parents=True, exist_ok=True)

	# 1. ppc/forward.s: NdrProxyForwardingFunction3..511
	fwd = [
		"\t.text",
		"# Delegation forwarding thunks for 32-bit PowerPC Windows NT ABI.",
		"# SUBCLASS_OFFSET = 16 (CStdProxyBuffer2.pBaseProxy), VTABLE_ENTRY(n) = n * 4.",
	]
	for n in range(3, 512):
		sym = f"NdrProxyForwardingFunction{n}"
		fwd.extend([
			f"\t.globl\t{sym}",
			"\t.section\t.rdata,\"dr\"",
			"\t.p2align\t2, 0x0",
			f"{sym}:",
			f"\t.long\t..{sym}",
			"\t.long\t.toc",
			"\t.text",
			f"\t.globl\t..{sym}",
			f"\t.def\t..{sym};",
			"\t.scl\t2;",
			"\t.type\t32;",
			"\t.endef",
			f"\t.p2align\t2",
			f"..{sym}:",
			"\tlwz\t3, 16(3)",
			"\tlwz\t12, 0(3)",
			f"\tlwz\t12, {n * 4}(12)",
			"\tlwz\t2, 4(12)",
			"\tlwz\t12, 0(12)",
			"\tmtctr\t12",
			"\tbctr",
		])
	write_if_changed(PPC_DIR / "forward.s", "\n".join(fwd) + "\n")

	# 2. ppc/stubless.s: Invoke + ObjectStublessClient3..511
	stbl = [
		"\t.text",
		"# REGISTER_TYPE Invoke(MANAGER_FUNCTION pFunction, REGISTER_TYPE *pArgumentList, ulong cArguments)",
		"#   r3 = pFunction descriptor, r4 = pArgumentList, r5 = cArguments",
		"\t.globl\tInvoke",
		"\t.section\t.rdata,\"dr\"",
		"\t.p2align\t2, 0x0",
		"Invoke:",
		"\t.long\t..Invoke",
		"\t.long\t.toc",
		"\t.text",
		"\t.globl\t..Invoke",
		"\t.def\t..Invoke;",
		"\t.scl\t2;",
		"\t.type\t32;",
		"\t.endef",
		"\t.p2align\t2",
		"..Invoke:",
		"\tstw\t28, -16(1)",
		"\tstw\t29, -12(1)",
		"\tstw\t30, -8(1)",
		"\tstw\t31, -4(1)",
		"\tstw\t2, 8(1)",
		"\tmflr\t30",
		"\tslwi\t10, 5, 2",
		"\taddi\t10, 10, 0x5f",
		"\trlwinm\t10, 10, 0, 0, 27",
		"\tneg\t12, 10",
		"\tstwux\t1, 1, 12",
		".LInvoke_prolog_end:",
		"\tmr\t11, 3",
		"\tmr\t28, 4",
		"\tsubic.\t8, 5, 8",
		"\tble\t.LInvoke_reg_args",
		"\taddi\t10, 1, 52",
		"\taddi\t7, 28, 28",
		"\tmtctr\t8",
		".LInvoke_copy:",
		"\tlwzu\t9, 4(7)",
		"\tstwu\t9, 4(10)",
		"\tbdnz\t.LInvoke_copy",
		"\tli\t5, 8",
		".LInvoke_reg_args:",
		"\tcmpwi\t5, 0",
		"\tble\t.LInvoke_call",
		"\tlwz\t3, 0(28)",
		"\tcmpwi\t5, 1",
		"\tble\t.LInvoke_call",
		"\tlwz\t4, 4(28)",
		"\tcmpwi\t5, 2",
		"\tble\t.LInvoke_call",
		"\tlwz\t5, 8(28)",
		"\tcmpwi\t5, 3",
		"\tble\t.LInvoke_call",
		"\tlwz\t6, 12(28)",
		"\tcmpwi\t5, 4",
		"\tble\t.LInvoke_call",
		"\tlwz\t7, 16(28)",
		"\tcmpwi\t5, 5",
		"\tble\t.LInvoke_call",
		"\tlwz\t8, 20(28)",
		"\tcmpwi\t5, 6",
		"\tble\t.LInvoke_call",
		"\tlwz\t9, 24(28)",
		"\tcmpwi\t5, 7",
		"\tble\t.LInvoke_call",
		"\tlwz\t10, 28(28)",
		".LInvoke_call:",
		"\tlwz\t12, 0(11)",
		"\tmtlr\t12",
		"\tlwz\t2, 4(11)",
		"\tblrl",
		"\tlwz\t1, 0(1)",
		"\tmtlr\t30",
		"\tlwz\t28, -16(1)",
		"\tlwz\t29, -12(1)",
		"\tlwz\t30, -8(1)",
		"\tlwz\t31, -4(1)",
		"\tlwz\t2, 8(1)",
		"\tblr",
		".LInvoke_end:",
		"\t.section\t.pdata,\"dr\"",
		"\t.p2align\t2, 0x0",
		"\t.long\t..Invoke",
		"\t.long\t.LInvoke_end",
		"\t.long\t0",
		"\t.long\t0",
		"\t.long\t.LInvoke_prolog_end",
		"\t.text",
	]
	for n in range(3, 512):
		sym = f"ObjectStublessClient{n}"
		stbl.extend([
			f"\t.globl\t{sym}",
			"\t.section\t.rdata,\"dr\"",
			"\t.p2align\t2, 0x0",
			f"{sym}:",
			f"\t.long\t..{sym}",
			"\t.long\t.toc",
			"\t.text",
			f"\t.globl\t..{sym}",
			f"\t.def\t..{sym};",
			"\t.scl\t2;",
			"\t.type\t32;",
			"\t.endef",
			"\t.p2align\t2",
			f"..{sym}:",
			"\tmflr\t0",
			"\tstwu\t1, -192(1)",
			"\tstw\t0, 188(1)",
			f".L{sym}_prolog:",
			"\tstw\t3, 216(1)",
			"\tstw\t4, 220(1)",
			"\tstw\t5, 224(1)",
			"\tstw\t6, 228(1)",
			"\tstw\t7, 232(1)",
			"\tstw\t8, 236(1)",
			"\tstw\t9, 240(1)",
			"\tstw\t10, 244(1)",
			"\taddi\t3, 1, 216",
			f"\tli\t4, {n}",
			"\tbl\t..ObjectStublessClient",
			"\tnop",
			"\tlwz\t0, 188(1)",
			"\taddi\t1, 1, 192",
			"\tmtlr\t0",
			"\tblr",
			f".L{sym}_end:",
			"\t.section\t.pdata,\"dr\"",
			"\t.p2align\t2, 0x0",
			f"\t.long\t..{sym}",
			f"\t.long\t.L{sym}_end",
			"\t.long\t0",
			"\t.long\t0",
			f"\t.long\t.L{sym}_prolog",
			"\t.text",
		])
	write_if_changed(PPC_DIR / "stubless.s", "\n".join(stbl) + "\n")

	# 3. ppc/stblsclt.cxx
	decls = "\n".join(f"void ObjectStublessClient{n}(void);" for n in range(3, 512))
	entries = ",\n".join(f"    (void *)ObjectStublessClient{n}" for n in range(3, 128))
	stblsclt = f"""#define USE_STUBLESS_PROXY
#define CINTERFACE

#include <stdarg.h>
#include "ndrp.h"
#include "hndl.h"
#include "interp2.h"
#include "ndrtypes.h"
#include "ndrole.h"
#include "mulsyntx.h"
#include "rpcproxy.h"

typedef unsigned short ushort;

extern "C" {{

long ObjectStublessClient(void *ParamAddress, long Method);

{decls}

extern void * const g_StublessClientVtbl[128] = {{
    (void *)IUnknown_QueryInterface_Proxy,
    (void *)IUnknown_AddRef_Proxy,
    (void *)IUnknown_Release_Proxy,
{entries}
}};

}}

void ** StublessClientVtbl = (void **)g_StublessClientVtbl;

HRESULT CreateStublessProcBuffer(ULONG numMethods, void *** lpTempVtbl)
{{
    (void)numMethods;
    (void)lpTempVtbl;
    return E_OUTOFMEMORY;
}}

HRESULT CreateForwardProcBuffer(ULONG numMethods, void *** lpTempVtbl)
{{
    (void)numMethods;
    (void)lpTempVtbl;
    return E_OUTOFMEMORY;
}}

long ObjectStublessClient(void *ParamAddress, long Method)
{{
    PMIDL_STUBLESS_PROXY_INFO   ProxyInfo;
    CInterfaceProxyHeader *     ProxyHeader;
    PFORMAT_STRING              ProcFormat;
    unsigned short              ProcFormatOffset;
    CLIENT_CALL_RETURN          Return;
    void *                      This;

    This = *((void **)ParamAddress);

    ProxyHeader = (CInterfaceProxyHeader *)
                  (*((char **)This) - sizeof(CInterfaceProxyHeader));
    ProxyInfo = (PMIDL_STUBLESS_PROXY_INFO) ProxyHeader->pStublessProxyInfo;

    ProcFormatOffset = ProxyInfo->FormatStringOffset[Method];
    ProcFormat = &ProxyInfo->ProcFormatString[ProcFormatOffset];

    if (MIDL_VERSION_3_0_39 <= ProxyInfo->pStubDesc->MIDLVersion) {{
        if (ProcFormat[1] & Oi_OBJ_USE_V2_INTERPRETER) {{
            if (MIDL_VERSION_5_0_136 <= ProxyInfo->pStubDesc->MIDLVersion
                && ((PNDR_DCOM_OI2_PROC_HEADER)ProcFormat)->Oi2Flags.HasAsyncUuid) {{
                Return = NdrDcomAsyncClientCall(ProxyInfo->pStubDesc,
                                                ProcFormat,
                                                ParamAddress);
            }} else {{
                Return = NdrClientCall2(ProxyInfo->pStubDesc,
                                        ProcFormat,
                                        ParamAddress);
            }}
        }} else {{
            Return = NdrClientCall(ProxyInfo->pStubDesc,
                                   ProcFormat,
                                   ParamAddress);
        }}
    }} else {{
        Return = NdrClientCall(ProxyInfo->pStubDesc,
                               ProcFormat,
                               ParamAddress);
    }}

    return (long)Return.Simple;
}}
"""
	write_if_changed(PPC_DIR / "stblsclt.cxx", stblsclt)


def stage_overlays() -> Path:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	pinc = PATCHED_DIR / "inc"
	finc = INC_DIR / "fwd"
	pinc.mkdir(parents=True, exist_ok=True)
	finc.mkdir(parents=True, exist_ok=True)

	# Preprocess rpcrt4.src -> rpcrt4.def
	pub_def = GEN_LOCAL_DIR / "rpcrt4.def"
	cmd = [
		str(CLANG), "-E", "-P", "-x", "c",
		"-DWINNT=1", "-D_M_PPC", "-D_PPC_=1",
		"-DEXPORT_RT", "-DEXPORT_NDR",
		str(DLL_SRC / "rpcrt4.src"),
	]
	r = subprocess.run(cmd, capture_output=True, text=True, check=True)
	lines = [l for l in r.stdout.splitlines() if l.strip() and not l.strip().startswith(";")]
	write_if_changed(pub_def, "\n".join(lines) + "\n")

	# Patch ndr64types.h to accept _M_PPC
	ndr64t = (SRC_DIR / "public/sdk/inc/ndr64types.h").read_text(errors="replace")
	ndr64t = ndr64t.replace("#elif defined(_M_IX86)", "#elif defined(_M_IX86) || defined(_M_PPC)")
	write_if_changed(pinc / "ndr64types.h", ndr64t)

	# Patch tokntbl.h + ndr64tkn.h trailing commas in macros
	tokntbl = (RPC_ROOT / "midl/inc/tokntbl.h").read_text(errors="replace")
	tokntbl = tokntbl.replace("_UNION_ | _BY_VALUE_, )", "_UNION_ | _BY_VALUE_ )")
	tokntbl = tokntbl.replace("NDR64_UNUSED_TABLE_ENTRY( 0xA3, FC64_PIPE, )", "NDR64_UNUSED_TABLE_ENTRY( 0xA3, FC64_PIPE )")
	write_if_changed(pinc / "tokntbl.h", tokntbl)
	ndr64tkn = (RPC_ROOT / "midl/inc/ndr64tkn.h").read_text(errors="replace")
	ndr64tkn = ndr64tkn.replace('#include "tokntbl.h"', '#include <tokntbl.h>')
	write_if_changed(pinc / "ndr64tkn.h", ndr64tkn)

	# Stage mtrt directory with symlinks + patched headers/sources
	mtrt_stage = PATCHED_DIR / "mtrt"
	mtrt_stage.mkdir(parents=True, exist_ok=True)
	patched_mtrt_names = {
		"rpctrans.hxx", "swmr.hxx", "threads.hxx", "mutexwrp.hxx", "hndlsvr.hxx", "dgpkt.hxx",
		"binding.cxx", "lpcclnt.cxx", "eeinfo.cxx", "principal.cxx", "osfclnt.cxx",
	}
	for entry in MTRT_SRC.iterdir():
		if entry.is_file() and entry.name.lower() not in patched_mtrt_names:
			dst = mtrt_stage / entry.name
			if not dst.exists() and not dst.is_symlink():
				dst.symlink_to(entry)

	rpctrans = (MTRT_SRC / "rpctrans.hxx").read_text(errors="replace")
	rpctrans = rpctrans.replace("IN ULONG KAInterval = 5000 OPTIONAL", "IN ULONG KAInterval OPTIONAL")
	write_if_changed(mtrt_stage / "rpctrans.hxx", rpctrans)
	write_if_changed(pinc / "rpctrans.hxx", rpctrans)

	swmr = (MTRT_SRC / "swmr.hxx").read_text(errors="replace")
	swmr = swmr.replace("const static WaiterTypeMask = 3;", "const static int WaiterTypeMask = 3;")
	write_if_changed(mtrt_stage / "swmr.hxx", swmr)
	write_if_changed(pinc / "swmr.hxx", swmr)

	threads = (MTRT_SRC / "threads.hxx").read_text(errors="replace")
	threads = threads.replace(
		"inline RPC_STATUS\nRpcpSetNDRSlot (",
		"inline THREAD * ThreadSelf(void);\n\ninline RPC_STATUS\nRpcpSetNDRSlot (",
		1,
	)
	write_if_changed(mtrt_stage / "threads.hxx", threads)
	write_if_changed(pinc / "threads.hxx", threads)

	mutexwrp = (MTRT_SRC / "mutexwrp.hxx").read_text(errors="replace")
	mutexwrp = mutexwrp.replace("template <MUTEX *m> class MutexWrap", "template <MUTEX *&m> class MutexWrap")
	write_if_changed(mtrt_stage / "mutexwrp.hxx", mutexwrp)
	write_if_changed(pinc / "mutexwrp.hxx", mutexwrp)

	hndlsvr = (MTRT_SRC / "hndlsvr.hxx").read_text(errors="replace")
	hndlsvr = hndlsvr.replace("typedef (*NS_EXPORT_FUNC)", "typedef int (*NS_EXPORT_FUNC)")
	hndlsvr = hndlsvr.replace("typedef (*NS_UNEXPORT_FUNC)", "typedef int (*NS_UNEXPORT_FUNC)")
	write_if_changed(mtrt_stage / "hndlsvr.hxx", hndlsvr)
	write_if_changed(pinc / "hndlsvr.hxx", hndlsvr)

	dgpkt = (MTRT_SRC / "dgpkt.hxx").read_text(errors="replace")
	dgpkt = dgpkt.replace(
		"    void\n    operator delete(\n        void PAPI * UserBuffer,\n        size_t ObjectSize\n        );",
		"    void\n    operator delete(\n        void PAPI * UserBuffer\n        );",
	)
	dgpkt = dgpkt.replace(
		"inline void\nDG_PACKET::operator delete(\n    void PAPI * UserBuffer,\n    size_t ObjectSize\n    )",
		"inline void\nDG_PACKET::operator delete(\n    void PAPI * UserBuffer\n    )",
	)
	write_if_changed(mtrt_stage / "dgpkt.hxx", dgpkt)
	write_if_changed(pinc / "dgpkt.hxx", dgpkt)

	binding_cxx = (MTRT_SRC / "binding.cxx").read_text(errors="replace")
	binding_cxx = binding_cxx.replace("\nDCE_BINDING::Compare (", "\nint DCE_BINDING::Compare (")
	binding_cxx = binding_cxx.replace("\nDCE_BINDING::CompareWithoutSecurityOptions (", "\nint DCE_BINDING::CompareWithoutSecurityOptions (")
	write_if_changed(mtrt_stage / "binding.cxx", binding_cxx)

	lpcclnt_cxx = (MTRT_SRC / "lpcclnt.cxx").read_text(errors="replace")
	lpcclnt_cxx = lpcclnt_cxx.replace(
		"LRPC_CASSOCIATION *\nFindOrCreateLrpcAssociation (",
		"// fwd below\nLRPC_CASSOCIATION *\nFindOrCreateLrpcAssociation (",
	)
	lpcclnt_cxx = lpcclnt_cxx.replace(
		'#include <lpcclnt.hxx>',
		'#include <lpcclnt.hxx>\nclass LRPC_SCALL;\nLRPC_CASSOCIATION * FindOrCreateLrpcAssociation(IN DCE_BINDING * DceBinding, IN CLIENT_AUTH_INFO *pClientAuthInfo, IN RPC_CLIENT_INTERFACE *InterfaceInfo);\nvoid SetFaultPacket(IN LRPC_MESSAGE *LrpcMessage, IN RPC_STATUS Status, IN int Flags, IN LRPC_SCALL *SCall);',
	)
	write_if_changed(mtrt_stage / "lpcclnt.cxx", lpcclnt_cxx)

	eeinfo_cxx = (MTRT_SRC / "eeinfo.cxx").read_text(errors="replace")
	eeinfo_cxx = eeinfo_cxx.replace("inline void\nFreeEEInfoRecordShallow (", "void\nFreeEEInfoRecordShallow (")
	eeinfo_cxx = eeinfo_cxx.replace('return (String ? String : L"");', 'return (String ? String : (LPWSTR)L"");')
	eeinfo_cxx = eeinfo_cxx.replace('return (String ? String : "");', 'return (String ? String : (LPSTR)"");')
	write_if_changed(mtrt_stage / "eeinfo.cxx", eeinfo_cxx)

	principal_cxx = (MTRT_SRC / "principal.cxx").read_text(errors="replace")
	principal_cxx = principal_cxx.replace(
		"CompareRdnElement(Context, CERT_NAME_ATTR_TYPE, szOID_COMMON_NAME,",
		"CompareRdnElement(Context, CERT_NAME_ATTR_TYPE, (LPSTR)szOID_COMMON_NAME,",
	)
	principal_cxx = principal_cxx.replace("szOID_COMMON_NAME,", "(void *)szOID_COMMON_NAME,")
	write_if_changed(mtrt_stage / "principal.cxx", principal_cxx)

	osfclnt_cxx = (MTRT_SRC / "osfclnt.cxx").read_text(errors="replace")
	osfclnt_cxx = osfclnt_cxx.replace(
		"            tuRuntime,\n            uTime);",
		"            tuRuntime,\n            uTime,\n            5000);",
	)
	write_if_changed(mtrt_stage / "osfclnt.cxx", osfclnt_cxx)

	# Stage ndr20 directory with symlinks + patched PPC/Clang files
	ndr20_stage = PATCHED_DIR / "ndr20"
	ndr20_stage.mkdir(parents=True, exist_ok=True)
	patched_ndr20 = {"ndrpall.h", "pointerq.h", "async.cxx", "hndl.h", "hndl.cxx"}
	for entry in NDR20_SRC.iterdir():
		if entry.is_file() and entry.name not in patched_ndr20:
			dst = ndr20_stage / entry.name
			if not dst.exists() and not dst.is_symlink():
				dst.symlink_to(entry)

	ndrpall = (NDR20_SRC / "ndrpall.h").read_text(errors="replace")
	ndrpall = ndrpall.replace(
		"#elif defined(_AMD64_)",
		"#elif defined(_AMD64_) || defined(_PPC_)",
	)
	ndrpall = ndrpall.replace(
		"void\nNDRSContextEmergencyCleanup (",
		'extern "C" void\nNDRSContextEmergencyCleanup (',
	)
	write_if_changed(ndr20_stage / "ndrpall.h", ndrpall)

	scontext = (NDRLIB_SRC / "scontext.cxx").read_text(errors="replace")
	scontext = scontext.replace(
		"void\nNDRSContextEmergencyCleanup (",
		'extern "C" void\nNDRSContextEmergencyCleanup (',
	)
	write_if_changed(PATCHED_DIR / "ndrlib" / "scontext.cxx", scontext)

	# Patched trans/common files
	loader_cxx = (TRANS_SRC / "loader.cxx").read_text(errors="replace")
	loader_cxx = loader_cxx.replace("static fLoaded = FALSE;", "static BOOL fLoaded = FALSE;")
	write_if_changed(PATCHED_DIR / "trans" / "loader.cxx", loader_cxx)

	tower_cxx = (TRANS_SRC / "tower.cxx").read_text(errors="replace")
	tower_cxx = tower_cxx.replace(
		"    for (unsigned i = 1; i < cTransportTable; i++)",
		"    unsigned i;\n    for (i = 1; i < cTransportTable; i++)",
	)
	write_if_changed(PATCHED_DIR / "trans" / "tower.cxx", tower_cxx)

	pointerq = (NDR20_SRC / "pointerq.h").read_text(errors="replace")
	pointerq = pointerq.replace(
		"static const ItemsToAllocate = 100;",
		"static const int ItemsToAllocate = 100;",
	)
	write_if_changed(ndr20_stage / "pointerq.h", pointerq)

	async_cxx = (NDR20_SRC / "async.cxx").read_text(errors="replace")
	async_cxx = async_cxx.replace("#error PPC code has been removed", "// PPC supported")
	write_if_changed(ndr20_stage / "async.cxx", async_cxx)

	hndl_h = (NDR20_SRC / "hndl.h").read_text(errors="replace")
	hndl_h = hndl_h.replace("void\nNdrSaveContextHandle (", 'extern "C" void\nNdrSaveContextHandle (')
	write_if_changed(ndr20_stage / "hndl.h", hndl_h)

	hndl_cxx = (NDR20_SRC / "hndl.cxx").read_text(errors="replace")
	hndl_cxx = hndl_cxx.replace("void \nNdrSaveContextHandle (", 'extern "C" void \nNdrSaveContextHandle (')
	write_if_changed(ndr20_stage / "hndl.cxx", hndl_cxx)

	# Fix MSVC lvalue-cast post-increment, cast-assignment, and extern+static format/stub tables in MIDL /Os stubs
	pat_store = re.compile(r"\*\(\(\s*([^)]+)\s*\)_StubMsg\.Buffer\)\+\+\s*=\s*([^;]+);")
	pat_load = re.compile(r"([A-Za-z0-9_*\[\].\-> ]+?)\s*=\s*\*\(\(\s*([^)]+)\s*\)_StubMsg\.Buffer\)\+\+;")
	pat_cast_zero = re.compile(r"^(\s*)\(\s*[^()]+\*\s*\)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0;", re.M)
	pat_ext_fmt = re.compile(r"^extern const (MIDL_(?:PROC|TYPE)_FORMAT_STRING __MIDL_(?:Proc|Type)FormatString;|MIDL_STUB_DESC [A-Za-z0-9_]+_StubDesc;)", re.M)
	for name in RTIFS_C_SOURCES:
		p = resolve_ci(RTIFS_GEN_DIR, name)
		txt = p.read_text(errors="replace")
		new_txt = pat_store.sub(r"{ *( \1 )_StubMsg.Buffer = \2; _StubMsg.Buffer += sizeof(*( \1 )0); }", txt)
		new_txt = pat_load.sub(r"{ \1 = *( \2 )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( \2 )0); }", new_txt)
		new_txt = pat_cast_zero.sub(r"\1\2 = 0;", new_txt)
		new_txt = pat_ext_fmt.sub(r"static const \1", new_txt)
		write_if_changed(PATCHED_DIR / "rtifs" / p.name, new_txt)

	# Generate forwarding headers for mixed-case #include names on Linux (pinc wins)
	hdr_dirs = [
		pinc,
		MTRT_SRC,
		RPC_ROOT / "runtime/inc",
		RPC_ROOT / "runtime/trans",
		TRANS_SRC,
		CHARCONV_SRC,
		DBGLIB_SRC,
		NDRLIB_SRC,
		RTIFS_GEN_DIR,
		XP_ROOT / "public/sdk/inc",
		XP_ROOT / "public/internal/base/inc",
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "public/internal/ds/inc",
		XP_ROOT / "public/internal/com/inc",
	]
	hdr_map: dict[str, Path] = {}
	for d in hdr_dirs:
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in {".h", ".hxx", ".hpp"}:
				hdr_map.setdefault(f.name.lower(), f)

	mixed_names = [
		"BitSet.hxx", "CellDef.hxx", "CellHeap.hxx", "Charconv.hxx", "CharConv.hxx",
		"CompFlag.hxx", "Cookie.hxx", "CtxColl.hxx", "DbgComn.h", "Dbg.hxx",
		"DbgIdl.h", "DbgLib.hxx", "DbgSvr.hxx", "EEInfo.h", "eeinfo.h", "EEInfo.hxx",
		"HndlCach.hxx", "HndlSvr.hxx", "Http2Log.hxx", "HttpRTS.hxx",
		"Mutex.hxx", "MutexWrp.hxx", "OsfClnt.hxx", "OsfPcket.hxx", "OSFPcket.hxx",
		"ProtBind.hxx", "Protocol.hxx", "Queue.hxx", "SContext.hxx", "SWMR.hxx",
		"WHttpImp.hxx", "WinHttp.h", "LinkList.hxx", "Http2.hxx",
	]
	for name in mixed_names:
		real = hdr_map.get(name.lower())
		if real is not None and real.name != name:
			write_if_changed(finc / name, f'#include "{real}"\n')

	return pub_def


def build(clean: bool, jobs: int) -> None:
	if clean:
		for p in [OBJ_DIR, GEN_LOCAL_DIR, PATCHED_DIR, INC_DIR]:
			if p.exists():
				import shutil
				shutil.rmtree(p)

	generate_rtifs()
	generate_ppc_ndr20()
	def_file = stage_overlays()

	OBJ_DIR.mkdir(parents=True, exist_ok=True)

	ndr20_stage = PATCHED_DIR / "ndr20"
	mtrt_stage = PATCHED_DIR / "mtrt"
	pinc = PATCHED_DIR / "inc"
	finc = INC_DIR / "fwd"
	base_inc = [
		f"-I{pinc}",
		f"-I{finc}",
		f"-I{RTIFS_GEN_DIR}",
		f"-I{mtrt_stage}",
		f"-I{MTRT_SRC}",
		f"-I{RPC_ROOT / 'runtime/inc'}",
		f"-I{RPC_ROOT / 'runtime/trans'}",
		f"-I{TRANS_SRC}",
		f"-I{CHARCONV_SRC}",
		f"-I{DBGLIB_SRC}",
		f"-I{ndr20_stage}",
		f"-I{NDRLIB_SRC}",
		f"-I{RPC_ROOT / 'midl/inc'}",
		f"-I{RPC_ROOT / 'inc/ndrshared'}",
		f"-I{XP_ROOT / 'com/inc/ndrshared'}",
		f"-I{MSVCRT_GEN_INC}",
		f"-I{CRT_INC_DIR}",
		f"-I{GEN_DIR / 'inc'}",
		f"-I{XP_ROOT / 'public/internal/com/inc'}",
		f"-I{XP_ROOT / 'public/internal/base/inc'}",
		f"-I{XP_ROOT / 'public/internal/net/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc/crypto'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc'}",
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
		"-fasync-exceptions",
		"-fno-builtin",
		"-ffunction-sections",
		"-fdata-sections",
		*COMMON_DEFINES,
		*COMMON_WARNINGS,
		*base_inc,
	]

	c_flags = base_flags + C_ONLY_FLAGS
	cxx_flags = base_flags + CXX_ONLY_FLAGS
	mtrt_cxx_flags = cxx_flags + ["-DUNICODE", "-D_UNICODE"]
	mtrt_c_flags = c_flags + ["-DUNICODE", "-D_UNICODE"]
	trans_cxx_flags = [f"-I{pinc}", f"-I{finc}", f"-I{TRANS_SRC}"] + mtrt_cxx_flags + ["-D_RPCTRANS_"]
	dbglib_cxx_flags = [f"-I{pinc}", f"-I{finc}", f"-I{DBGLIB_SRC}"] + mtrt_cxx_flags
	charconv_cxx_flags = [f"-I{pinc}", f"-I{finc}", f"-I{CHARCONV_SRC}"] + mtrt_cxx_flags
	asm_flags = ["--target=powerpcle-pc-windows-msvc"]

	rc_flags = [
		"/c", "1252",
		"/DWINNT=1",
		"/D_M_PPC",
		"/D_PPC_=1",
		"/DWIN32=100",
		f"/I{DLL_SRC}",
		f"/I{XP_ROOT / 'public/sdk/inc'}",
		f"/I{XP_ROOT / 'public/internal/base/inc'}",
		f"/I{XP_ROOT / 'public/ddk/inc'}",
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"rc = {LLVM_RC}",
		f"cflags = {qflags(c_flags)}",
		f"cxxflags = {qflags(cxx_flags)}",
		f"mtrtcflags = {qflags(mtrt_c_flags)}",
		f"mtrtcxxflags = {qflags(mtrt_cxx_flags)}",
		f"transcxxflags = {qflags(trans_cxx_flags)}",
		f"dbglibcxxflags = {qflags(dbglib_cxx_flags)}",
		f"charconvcxxflags = {qflags(charconv_cxx_flags)}",
		f"asmflags = {qflags(asm_flags)}",
		f"rcflags = {qflags(rc_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		"  command = $cxx $cxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule mtrtc",
		"  command = $cc $mtrtcflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC(W) $out",
		"rule mtrtcxx",
		"  command = $cxx $mtrtcxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(W) $out",
		"rule transcxx",
		"  command = $cxx $transcxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(T) $out",
		"rule dbglibcxx",
		"  command = $cxx $dbglibcxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(D) $out",
		"rule charconvcxx",
		"  command = $cxx $charconvcxxflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX(C) $out",
		"rule asm",
		"  command = $cc $asmflags -c $in -o $out",
		"  description = ASM $out",
		"rule rc",
		"  command = $rc $rcflags /fo $out $in",
		"  description = RC $out",
		"",
	]

	objs: list[Path] = []

	def add(src: Path, tag: str, rule: str) -> None:
		obj = OBJ_DIR / f"{tag}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")

	for name in MTRT_SOURCES:
		rule = "mtrtc" if name.endswith(".c") else "mtrtcxx"
		add(resolve_ci(mtrt_stage, name), f"mtrt_{Path(name).stem.lower()}", rule)

	for name in DBGLIB_SOURCES:
		add(resolve_ci(DBGLIB_SRC, name), f"dbglib_{Path(name).stem.lower()}", "dbglibcxx")

	add(resolve_ci(CHARCONV_SRC, "CharConv.cxx"), "charconv_charconv", "charconvcxx")

	patched_trans = {
		"loader.cxx": PATCHED_DIR / "trans" / "loader.cxx",
		"tower.cxx": PATCHED_DIR / "trans" / "tower.cxx",
	}
	for name in TRANS_SOURCES:
		src = patched_trans.get(name.lower(), resolve_ci(TRANS_SRC, name))
		add(src, f"trans_{Path(name).stem.lower()}", "transcxx")

	for name in NDR20_SOURCES:
		add(resolve_ci(ndr20_stage, name), f"ndr20_{Path(name).stem.lower()}", "cxx")

	add(PPC_DIR / "stblsclt.cxx", "ndr20_stblsclt", "cxx")
	add(PPC_DIR / "stubless.s", "ndr20_stubless", "asm")
	add(PPC_DIR / "forward.s", "ndr20_forward", "asm")

	for name in NDRLIB_SOURCES:
		rule = "cc" if name.endswith(".c") else "cxx"
		src = (PATCHED_DIR / "ndrlib" / "scontext.cxx") if name.lower() == "scontext.cxx" else resolve_ci(NDRLIB_SRC, name)
		add(src, f"ndrlib_{Path(name).stem.lower()}", rule)

	for name in RTIFS_C_SOURCES:
		add(resolve_ci(PATCHED_DIR / "rtifs", name), f"rtifs_{Path(name).stem.lower()}", "cc")

	add(STUBS_DIR / "rc4_rand.c", "stub_rc4_rand", "cc")
	add(STUBS_DIR / "new_array.cpp", "stub_new_array", "cxx")

	res_file = OBJ_DIR / "rpcrt4.res"
	ninja.append(f"build {esc(str(res_file))}: rc {esc(str(DLL_SRC / 'rpcrt4.rc'))}")

	ninja_path = RPC_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")

	cmd = ["ninja", "-f", str(ninja_path), "-k", "0"]
	if jobs:
		cmd.extend(["-j", str(jobs)])
	r = subprocess.run(cmd)
	if r.returncode != 0:
		raise SystemExit(r.returncode)

	# Link rpcrt4.dll + rpcrt4.lib
	link_cmd = [
		str(LLD_LINK),
		"/nologo",
		"/machine:powerpc",
		"/dll",
		"/nodefaultlib",
		"/opt:ref",
		"/base:0x77800000",
		"/entry:InitializeDLL",
		f"/def:{def_file}",
		f"/out:{OUT_DLL}",
		f"/implib:{OUT_IMP}",
		*[str(o) for o in objs],
		str(res_file),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "ntdll.lib"),
		str(LIB_DIR / "msvcrt.lib"),
	]
	print("[link] rpcrt4.dll")
	subprocess.run(link_cmd, check=True)
	print(f"[ok] {OUT_DLL} ({OUT_DLL.stat().st_size:,} bytes)")
	print(f"[ok] {OUT_IMP} ({OUT_IMP.stat().st_size:,} bytes)")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("--clean", action="store_true")
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.clean, args.j)


if __name__ == "__main__":
	main()
