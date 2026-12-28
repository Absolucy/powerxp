#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC urlmon.dll."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

from ie_common import (
	BASE_DEFINES,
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
	compile_mc,
	compile_rc,
	esc,
	preprocess_def,
	qflags,
	resolve_ci,
	stage_ci_headers,
	standard_sdk_includes,
	verify_imports,
	win_path,
	write_if_changed,
)

MOD_DIR = IE_DIR / "urlmon"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"
STUBS_DIR = MOD_DIR / "stubs"

URLMON_SRC = XP_ROOT / "inetcore/urlmon"

GROUPS: list[tuple[str, Path, list[str], list[str]]] = [
	("mon", URLMON_SRC / "mon", [
		"tls.cxx", "urldll.cxx", "urlcf.cxx", "urlapi.cxx",
		"enumfetc.cxx", "media.cxx", "mpxbsc.cxx", "selfreg.cxx", "urlguids.c",
	], []),
	("trans", URLMON_SRC / "trans", [
		"cbinding.cxx", "transact.cxx", "prothndl.cxx", "oinet.cxx",
		"protmgr.cxx", "bindctx.cxx", "modallp.cxx", "ibsc.cxx",
		"transdat.cxx", "datasnif.cxx", "transapi.cxx", "urlmon.cxx",
		"urlmarsh.cxx", "transmgr.cxx",
	], [f"-I{URLMON_SRC / 'download'}"]),
	("iapp", URLMON_SRC / "iapp", [
		"cnet.cxx", "cnethttp.cxx", "cnetsimp.cxx", "cnetstrm.cxx", "curl.cxx",
	], []),
	("stg", URLMON_SRC / "stg", [
		"rostmdir.cxx", "rostmfil.cxx",
	], []),
	("utils", URLMON_SRC / "utils", [
		"cvar.cxx", "coletime.cxx", "timecore.cxx", "strcore.cxx", "coll.cxx",
		"transhlp.cxx", "valid.cxx", "assert2.cxx", "assert.cxx", "dprintf.c",
		"eqguid.cxx", "output.c", "printf.c", "sprintf.c", "bindutil.cxx",
		"rprintf.cxx", "inetdbg.cxx", "registry.cxx",
	], []),
	("proxy", URLMON_SRC / "proxy", [
		"call_as.cxx", "dlldatax.c", "transmit.cxx",
	], ["-DREGISTER_PROXY_DLL"]),
	("gzip", URLMON_SRC / "compress/gzip", [
		"maketbl.c", "definit.c", "deftree.c", "optfmtch.c", "infdyna.c",
		"infuncmp.c", "stddebug.c", "fstenc.c", "optdebug.c", "defmisc.c",
		"output.c", "fstdebug.c", "inflate.c", "stdenc.c", "optenc.c",
		"stdblock.c", "optblock.c", "infinput.c", "deflate.c", "api.c",
		"gzip.c", "infstatic.c", "comninit.c", "infinit.c", "inftree.c",
	], ["-D__inline=static __inline"]),
	("eapp", URLMON_SRC / "eapp", [
		"cmimeft.cxx", "ccodeft.cxx", "clshndlr.cxx", "cdlprot.cxx",
		"cdlbsc.cxx", "protbase.cxx", "knownhnd.cxx",
	], []),
	("download", URLMON_SRC / "download", [
		"jit.cxx", "jsetup.cxx", "duman.cxx", "cdlapi.cxx", "isctrl.cxx",
		"helpers.cxx", "cdl.cxx", "dl.cxx", "client.cxx", "clist.cxx",
		"packet.cxx", "csetup.cxx", "hooks.cxx", "wvt.cxx", "peldr.cxx",
		"langcode.cxx", "extract.c", "dbglog.cxx", "softdist.cxx",
		"logo3bsc.cxx", "fdidll.c", "getlpath.cxx", "webjit.cpp",
	], []),
	("urlhlink", URLMON_SRC / "urlhlink", [
		"urlostrm.cxx", "hlinkez.cxx",
	], []),
	("urltrack", URLMON_SRC / "urltrack", [
		"trkapia.cxx", "trkapiw.cxx", "util.cxx",
	], []),
	("zones", URLMON_SRC / "zones", [
		"zoneutil.cxx", "urlenum.cxx", "regzone.cxx", "zonemgr.cxx", "secmgr.cxx",
	], ["-DUNICODE", "-D_UNICODE"]),
]


def generate_idl_and_mc() -> None:
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	if not (GEN_DIR / "urlerr.h").exists():
		compile_mc(URLMON_SRC / "dll/urlerr.mc", GEN_DIR)
	sreg = URLMON_SRC / "dll/selfreg.inx"
	if sreg.exists():
		write_if_changed(GEN_DIR / "selfreg.inf", sreg.read_text(errors="replace"))

	proxy_c = GEN_DIR / "urlmki_p.c"
	dlldata_c = GEN_DIR / "dlldata.c"
	hdr_h = GEN_DIR / "urlmki.h"
	if not (proxy_c.exists() and dlldata_c.exists() and hdr_h.exists()):
		env = os.environ.copy()
		env["DISPLAY"] = ""
		env["WINEDEBUG"] = "-all"
		env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
		idl_src = XP_ROOT / "inetcore/published/inc/urlmki.idl"
		cmd = [
			"wine", str(XP_ROOT / "tools/x86/midl.exe"),
			"/env", "win32", "/Oicf", "/Zp8", "/oldnames", "/char", "unsigned",
			"/ms_ext", "/c_ext", "/DMIDL_PASS",
			"/DWIN32=300", "/D_CAIRO_=300", "/DREGISTER_PROXY_DLL",
			"/D_M_PPC", "/D_PPC_=1",
			"/I", win_path(XP_ROOT / "inetcore/published/inc"),
			"/I", win_path(URLMON_SRC / "idl"),
			"/I", win_path(URLMON_SRC / "inc"),
			"/I", win_path(XP_ROOT / "public/internal/inetcore/inc"),
			"/I", win_path(XP_ROOT / "public/sdk/inc"),
			"/header", win_path(hdr_h),
			"/proxy", win_path(proxy_c),
			"/dlldata", win_path(dlldata_c),
			"/iid", win_path(GEN_DIR / "urlmki_i.c"),
			win_path(idl_src),
		]
		print("[midl] urlmki.idl")
		r = subprocess.run(cmd, cwd=XP_ROOT / "inetcore/published/inc", env=env, capture_output=True, text=True)
		if r.returncode != 0:
			sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
			raise SystemExit("midl failed for urlmki.idl")


def patch_src(rel: str, dst: Path, reps: list[tuple[str, str]]) -> Path:
	txt = (URLMON_SRC / rel).read_text(errors="replace")
	for old, new in reps:
		if old not in txt:
			raise RuntimeError(f"Patch pattern not found in {rel}: {old!r}")
		txt = txt.replace(old, new)
	write_if_changed(dst, txt)
	return dst


def stage_patches() -> None:
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	# Headers
	patch_src("inc/sem.hxx", INC_DIR / "sem.hxx", [
		("inline CMutexSem::Init()", "inline BOOL CMutexSem::Init()"),
	])
	# Case alias for COleTime.hxx + missing return types in coletime.hxx
	utils_inc = MOD_DIR / "utils_inc"
	utils_inc.mkdir(parents=True, exist_ok=True)
	patch_src("utils/coletime.hxx", utils_inc / "coletime.hxx", [
		("_AFXDISP_INLINE COleDateTime::SetDate(", "_AFXDISP_INLINE int COleDateTime::SetDate("),
		("_AFXDISP_INLINE COleDateTime::SetTime(", "_AFXDISP_INLINE int COleDateTime::SetTime("),
	])
	write_if_changed(utils_inc / "COleTime.hxx", f'#include "{(utils_inc / "coletime.hxx").resolve()}"\n')
	for uf in ("coletime.cxx", "timecore.cxx"):
		patch_src(f"utils/{uf}", PATCHED_DIR / f"utils_{uf}", [])

	zones_inc = MOD_DIR / "zones_inc"
	zones_inc.mkdir(parents=True, exist_ok=True)
	patch_src("zones/regzone.h", zones_inc / "regzone.h", [
		("    inline IsValid() const", "    inline BOOL IsValid() const"),
	])
	patch_src("zones/zonepch.h", zones_inc / "zonepch.h", [
		('#include "regzone.h"', '#include <regzone.h>'),
	])
	for zf in ("regzone.cxx", "zonemgr.cxx", "urlenum.cxx"):
		patch_src(f"zones/{zf}", PATCHED_DIR / f"zones_{zf}", [])

	# Sources
	patch_src("download/cdl.cxx", PATCHED_DIR / "download_cdl.cxx", [
		("             BOOL bForceRemove = FALSE,", "             BOOL bForceRemove,"),
		("             DWORD dwIsDistUnit = FALSE", "             DWORD dwIsDistUnit"),
		("    for (int i=0; i < iNum; i++) {", "    int i;\n    for (i=0; i < iNum; i++) {"),
	])
	patch_src("download/softdist.cxx", PATCHED_DIR / "download_softdist.cxx", [
		("const UM_NEEDREBOOT   = WM_USER + 16;", "const UINT UM_NEEDREBOOT   = WM_USER + 16;"),
	])
	patch_src("download/wvt.cxx", PATCHED_DIR / "download_wvt.cxx", [
		("        for (DWORD i=0; i<cbHash; i++)", "        DWORD i;\n        for (i=0; i<cbHash; i++)"),
	])
	patch_src("iapp/cnet.cxx", PATCHED_DIR / "iapp_cnet.cxx", [
		('(i == 0 ? " (" : "; ")', '(LPSTR)(i == 0 ? " (" : "; ")'),
	])
	patch_src("mon/enumfetc.cxx", PATCHED_DIR / "mon_enumfetc.cxx", [
		("        for (ULONG i = 0; (i < celt) && (_iNext < _cElements); i++)",
		 "        ULONG i;\n        for (i = 0; (i < celt) && (_iNext < _cElements); i++)"),
	])
	patch_src("trans/cbinding.cxx", PATCHED_DIR / "trans_cbinding.cxx", [
		("        switch (NotMsg)", "        switch ((DWORD)NotMsg)"),
		("        case BINDSTATUS_ERROR:", "        case 0xf0000000UL:"),
		("        case BINDSTATUS_RESULT:", "        case 0xf4000000UL:"),
		("        case BINDSTATUS_INTERNAL:", "        case 0xf1000000UL:"),
		("        case BINDSTATUS_INTERNALASYNC:", "        case 0xf2000000UL:"),
	])
	patch_src("trans/transact.cxx", PATCHED_DIR / "trans_transact.cxx", [
		("        switch (NotMsg)", "        switch ((DWORD)NotMsg)"),
		("        case BINDSTATUS_RESULT:", "        case 0xf4000000UL:"),
		("        case BINDSTATUS_ERROR:", "        case 0xf0000000UL:"),
	])
	patch_src("compress/gzip/infuncmp.c", PATCHED_DIR / "gzip_infuncmp.c", [
		("static void dumpBits(t_decoder_context *context, int n)",
		 "#if 0\nstatic void dumpBits(t_decoder_context *context, int n)"),
		("\treturn result;\n}", "\treturn result;\n}\n#endif"),
	])
	patch_src("zones/secmgr.cxx", PATCHED_DIR / "zones_secmgr.cxx", [
		("        const unsigned long INADDR_NONE = -1;", "        // INADDR_NONE defined by winsock.h"),
		("    for (DWORD iRange = 0; ", "    DWORD iRange;\n    for (iRange = 0; "),
	])
	patch_src("zones/zoneutil.cxx", PATCHED_DIR / "zones_zoneutil.cxx", [
		('CallRegInstall(bUseHKLM ? "Backup.HKLM" : "Backup.HKCU");',
		 'CallRegInstall((LPSTR)(bUseHKLM ? "Backup.HKLM" : "Backup.HKCU"));'),
		('hr = CallRegInstall(bUseHKLM ? "Reg.HKLM" : "Reg.HKCU");',
		 'hr = CallRegInstall((LPSTR)(bUseHKLM ? "Reg.HKLM" : "Reg.HKCU"));'),
		('hr = CallRegInstall(bUseHKLM ? "Unreg.HKLM" : "UnReg.HKCU");',
		 'hr = CallRegInstall((LPSTR)(bUseHKLM ? "Unreg.HKLM" : "UnReg.HKCU"));'),
	])


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	STUBS_DIR.mkdir(parents=True, exist_ok=True)
	generate_idl_and_mc()

	scan_dirs = [URLMON_SRC / d for d in ("inc", "mon", "trans", "iapp", "stg", "utils", "proxy", "compress/gzip", "eapp", "download", "urlhlink", "urltrack", "zones")]
	stage_ci_headers(
		scan_dirs,
		[
			GEN_DIR, URLMON_SRC / "inc", XP_ROOT / "shell/inc",
			XP_ROOT / "public/internal/inetcore/inc", XP_ROOT / "public/internal/shell/inc",
			XP_ROOT / "public/sdk/inc",
		],
		INC_DIR,
	)
	stage_patches()

	base_inc = [
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{URLMON_SRC / 'inc'}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		f"-I{XP_ROOT / 'shell/inc'}",
		*standard_sdk_includes(),
	]

	base_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-fno-delete-null-pointer-checks", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DFLAT", "-D_NT1X_=100", "-DINC_OLE2", "-DNOEXCEPTIONS",
		"-DNASHVILLE", "-DMLUI_SUPPORT", "-D_USRDLL",
		*COMMON_WARNINGS,
		*base_inc,
	]
	c_flags = base_flags + C_ONLY_FLAGS
	cxx_flags = base_flags + CXX_ONLY_FLAGS

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"cflags = {qflags(c_flags)}",
		f"cxxflags = {qflags(cxx_flags)}",
		"",
		"rule cc",
		"  command = $cc $pre_inc $cflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		"  command = $cxx $pre_inc $cxxflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"",
	]

	direct_objs: list[Path] = []
	archive_groups: dict[str, list[Path]] = {}

	for gname, gdir, files, xflags in GROUPS:
		for fn in files:
			src = resolve_ci(gdir, fn)
			if src is None:
				raise FileNotFoundError(f"Missing urlmon source: {gdir / fn}")
			p_cand = PATCHED_DIR / f"{gname}_{src.name.lower()}"
			if p_cand.exists():
				src = p_cand
			obj = OBJ_DIR / f"{gname}_{src.stem.lower()}.obj"
			archive_groups.setdefault(gname, []).append(obj)
			rule = "cc" if src.suffix.lower() == ".c" else "cxx"
			pre_inc = [f"-I{gdir}"]
			if gname == "utils":
				pre_inc.insert(0, f"-I{MOD_DIR / 'utils_inc'}")
			elif gname == "zones":
				pre_inc.insert(0, f"-I{MOD_DIR / 'zones_inc'}")
			ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")
			ninja.append(f"  pre_inc = {qflags(pre_inc)}")
			if xflags:
				ninja.append(f"  extra = {qflags(xflags)}")

	# Generated MIDL proxy file
	proxy_obj = OBJ_DIR / "proxy_urlmki_p.obj"
	archive_groups.setdefault("proxy", []).append(proxy_obj)
	ninja.append(f"build {esc(str(proxy_obj))}: cc {esc(str(GEN_DIR / 'urlmki_p.c'))}")
	proxy_inc = URLMON_SRC / "proxy"
	ninja.append(f"  pre_inc = {qflags([f'-I{proxy_inc}'])}")
	ninja.append("  extra = -DREGISTER_PROXY_DLL")

	na_obj = OBJ_DIR / "new_array.obj"
	direct_objs.append(na_obj)
	ninja.append(f"build {esc(str(na_obj))}: cxx {esc(str(SH32_DIR / 'stubs/new_array.cpp'))}")
	ninja.append("  pre_inc =")

	stubs_c = STUBS_DIR / "urlmon_stubs.c"
	write_if_changed(
		stubs_c,
		"""/* Clean fallback stubs for urlmon.dll (optional MPR + local w4vsprintf IAT). */
extern int w4vsprintf(char *buf, const char *fmt, void *va);
void * const __imp_w4vsprintf = (void *)&w4vsprintf;

unsigned long WNetGetConnectionA(const char *local, char *remote, unsigned long *len) {
	(void)local; (void)remote; (void)len;
	return 2250UL; /* ERROR_NOT_CONNECTED */
}
""",
	)
	stub_obj = OBJ_DIR / "urlmon_stubs.obj"
	direct_objs.append(stub_obj)
	ninja.append(f"build {esc(str(stub_obj))}: cc {esc(str(stubs_c))}")
	ninja.append("  pre_inc =")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	arch_libs: list[Path] = []
	for gname, gobjs in sorted(archive_groups.items()):
		lp = OBJ_DIR / f"lib_{gname}.lib"
		subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/out:{lp}", *[str(o) for o in gobjs]], check=True)
		arch_libs.append(lp)

	res_out = OBJ_DIR / "urlmon.res"
	if not res_out.exists():
		compile_rc(
			URLMON_SRC / "dll/urlmon.rc",
			res_out,
			[
				GEN_DIR, URLMON_SRC / "dll", URLMON_SRC / "inc", URLMON_SRC / "download", URLMON_SRC / "zones",
				XP_ROOT / "shell/inc", XP_ROOT / "public/internal/inetcore/inc",
				XP_ROOT / "public/internal/shell/inc", XP_ROOT / "public/internal/base/inc",
				XP_ROOT / "public/sdk/inc", XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
			cwd=URLMON_SRC / "dll",
		)

	def_out = GEN_DIR / "urlmon.def"
	preprocess_def(URLMON_SRC / "dll/urlmon.def", def_out, ["-DULTRAPRIVATE=PRIVATE"])
	def_priv = GEN_DIR / "urlmonp.def"
	preprocess_def(URLMON_SRC / "dll/urlmon.def", def_priv, ["-DPRIVATE=1", "-DULTRAPRIVATE="])

	out_dll = OUT_DIR / "urlmon.dll"
	out_lib = LIB_DIR / "urlmon.lib"
	out_priv_lib = LIB_DIR / "urlmonp.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x72800000", "/entry:_DllMainCRTStartup",
		f"/def:{def_out}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in direct_objs],
		str(res_out),
		*[str(l) for l in arch_libs],
		str(SH32_DIR / "obj/lib_shfusion.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "wininet.lib"),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "shell32.lib"),
		str(LIB_DIR / "version.lib"),
		str(LIB_DIR / "rpcrt4.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{def_priv}", f"/out:{out_priv_lib}", "/name:URLMON.dll"], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] urlmon.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in urlmon.dll: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
