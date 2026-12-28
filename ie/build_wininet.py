#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC wininet.dll."""

from __future__ import annotations

import argparse
import os
import re
import subprocess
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
	stage_ci_headers,
	standard_sdk_includes,
	verify_imports,
	write_if_changed,
)

MOD_DIR = IE_DIR / "wininet"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"
STUBS_DIR = MOD_DIR / "stubs"

WININET_SRC = XP_ROOT / "inetcore/wininet"
PASSPORT_SRC = XP_ROOT / "inetcore/passport"

GROUPS: list[tuple[str, Path, list[str], list[str]]] = [
	("dll", WININET_SRC / "dll", [
		"autodial.cxx", "blocklst.cxx", "certcach.cxx", "cliauth.cxx",
		"cookimp.cxx", "cookexp.cxx", "dllentry.cxx", "globals.cxx",
		"iedial.cxx", "inetapia.cxx", "inetapiu.cxx", "inetapiw.cxx",
		"options.cxx", "parseurl.cxx", "proxreg.cxx", "rashelp.cxx",
		"readhtml.cxx", "registry.cxx", "thrdinfo.cxx", "strtokex.c", "strtodbl.c",
	], [f"-I{XP_ROOT / 'base/crts/crtw32/h'}"]),
	("common", WININET_SRC / "common", [
		"buffer.cxx", "caddrlst.cxx", "fsm.cxx", "handle.cxx", "bgtask.cxx",
		"icasync.cxx", "icsocket.cxx", "icstring.cxx", "iwinsock.cxx",
		"parsers.cxx", "priolist.cxx", "rescache.cxx", "reslock.cxx",
		"secinit.cxx", "serialst.cxx", "servinfo.cxx", "ssocket.cxx", "util.cxx",
	], [f"-I{WININET_SRC / 'debug'}"]),
	("debug", WININET_SRC / "debug", [
		"debugmem.cxx", "handle.cxx", "inetdbg.cxx", "perfdiag.cxx", "rprintf.cxx",
	], []),
	("ftp", WININET_SRC / "ftp", [
		"dirlist.cxx", "ftpapia.cxx", "ftpapir.cxx", "ftpapiu.cxx", "ftpapiw.cxx",
		"ftpinit.cxx", "name.cxx", "namep.cxx", "protocol.cxx", "session.cxx", "tcputil.cxx",
	], [f"-I{WININET_SRC / 'ftp'}"]),
	("gopher", WININET_SRC / "gopher", [
		"buffer.cxx", "gfrapia.cxx", "gfrapir.cxx", "gfrapiu.cxx", "gfrapiw.cxx",
		"gfrinit.cxx", "parse.cxx", "session.cxx", "sockets.cxx", "view.cxx",
	], []),
	("handles", WININET_SRC / "handles", [
		"connect.cxx", "ftp.cxx", "gopher.cxx", "hinet.cxx", "http.cxx",
		"hutil.cxx", "proxysup.cxx", "autoprox.cxx",
	], []),
	("http", WININET_SRC / "http", [
		"add.cxx", "cache.cxx", "chunk.cxx", "cookie.cxx", "cookieprompt.cxx",
		"cookiepolicy.cxx", "cpevalrule.cxx", "dav.cxx", "headers.cxx", "httptime.cxx",
		"makeconn.cxx", "open.cxx", "prefetch.cxx", "query.cxx", "read.cxx",
		"redirect.cxx", "request.cxx", "response.cxx", "send.cxx", "sendapi.cxx",
		"sendreq.cxx", "socket.cxx", "write.cxx", "hhead.cxx",
	], ["-DBETA_LOGGING"]),
	("auth", WININET_SRC / "auth", [
		"splugin.cxx", "httpfilt.cxx", "urlzone.cxx", "htuu.c", "sspi.c",
		"sspspm.c", "sspcalls.c", "basic.cxx", "passport.cxx", "plug.cxx", "digest.cxx",
	], [f"-I{WININET_SRC / 'auth'}"]),
	("urlcache", WININET_SRC / "urlcache", [
		"cachapia.cxx", "cachapiw.cxx", "cacheapi.cxx", "cachecfg.cxx", "urlcache.cxx",
		"contain.cxx", "instcon.cxx", "downsize.cxx", "filemap.cxx", "hashutil.cxx",
		"hndlmgr.cxx", "initglob.cxx", "cookies.cxx", "conlist.cxx", "conmgr.cxx",
		"filemgr.cxx", "reg.cxx", "util.cxx", "ids.cxx", "group.cxx",
		"401imprt.cxx", "debug.c",
	], [
		"-D_URLCACHEAPI_", "-DBETA_LOGGING",
		f"-I{WININET_SRC / 'urlcache'}",
		f"-I{WININET_SRC / 'inetui'}",
		f"-I{PASSPORT_SRC}",
	]),
	("inetui", WININET_SRC / "inetui", [
		"ierrui.cxx", "ierrdlg.cxx", "dialui.cxx", "schnlui.cxx", "persist.cxx",
	], []),
	("apdetect", WININET_SRC / "apdetect", [
		"sockreg.cxx", "ipconfig.cxx", "protocol.cxx", "optreg.cxx", "apdetect.cxx",
	], [f"-I{WININET_SRC / 'apdetect'}"]),
	("p3p", WININET_SRC / "p3p", [
		"policyref.cpp", "map2policy.cpp", "p3pparser.cpp", "request.cpp",
		"p3ppolicy.cpp", "download.cpp", "xmlwrapper.cpp", "xmltree.cpp",
	], ["-DBETA_LOGGING"]),
	("passport", PASSPORT_SRC, [
		"passport.cpp", "inetsess.cpp", "httpsess.cpp", "logon.cpp", "loadgif.cpp",
	], [f"-I{PASSPORT_SRC}"]),
]


def patch_src(rel: str, dst: Path, reps: list[tuple[str, str]]) -> Path:
	txt = (WININET_SRC / rel).read_text(errors="replace")
	for old, new in reps:
		if old not in txt:
			raise RuntimeError(f"Patch pattern not found in {rel}: {old!r}")
		txt = txt.replace(old, new)
	write_if_changed(dst, txt)
	return dst


def stage_patches() -> None:
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)

	# Headers included via <...> from wininetp.h
	patch_src("inc/fsm.hxx", INC_DIR / "fsm.hxx", [
		("class CFsm_ParseHttpUrl : public CFsm {",
		 "class CFsm_ParseHttpUrl;\nDWORD ParseHttpUrl_Fsm(IN CFsm_ParseHttpUrl * Fsm);\nclass CFsm_ParseHttpUrl : public CFsm {"),
	])
	patch_src("inc/icsocket.hxx", INC_DIR / "icsocket.hxx", [
		("    friend\n    ICSocket *\n    ContainingICSocket(\n        LPVOID lpAddress\n        );\n};",
		 "    friend\n    ICSocket *\n    ContainingICSocket(\n        LPVOID lpAddress\n        );\n};\nICSocket * ContainingICSocket(LPVOID lpAddress);"),
	])

	# Source files
	patch_src("auth/httpfilt.cxx", PATCHED_DIR / "auth_httpfilt.cxx", [
		("\nHttpFiltClose(void)\n", "\nBOOL HttpFiltClose(void)\n"),
	])
	patch_src("auth/sspcalls.c", PATCHED_DIR / "auth_sspcalls.c", [
		("typedef enum _COMPUTER_NAME_FORMAT {", "#if 0\ntypedef enum _COMPUTER_NAME_FORMAT {"),
		("} COMPUTER_NAME_FORMAT ;", "} COMPUTER_NAME_FORMAT ;\n#endif"),
	])
	patch_src("dll/autodial.cxx", PATCHED_DIR / "dll_autodial.cxx", [
		("    static fChecked = FALSE;", "    static BOOL fChecked = FALSE;"),
	])
	patch_src("dll/cookimp.cxx", PATCHED_DIR / "dll_cookimp.cxx", [
		("        for( DWORD iArgIndex = 0;", "        DWORD iArgIndex;\n        for( iArgIndex = 0;"),
	])
	patch_src("dll/dllentry.cxx", PATCHED_DIR / "dll_dllentry.cxx", [
		('hr = CallRegInstall(bUseHKCU ? "Reg.HKCU" : "Reg.HKLM");',
		 'hr = CallRegInstall((LPSTR)(bUseHKCU ? "Reg.HKCU" : "Reg.HKLM"));'),
		('hr = CallRegInstall(bUseHKCU ? "Unreg.HKCU" : "UnReg.HKLM");',
		 'hr = CallRegInstall((LPSTR)(bUseHKCU ? "Unreg.HKCU" : "UnReg.HKLM"));'),
	])
	patch_src("dll/options.cxx", PATCHED_DIR / "dll_options.cxx", [
		('                lpSource = "";', '                lpSource = (LPVOID)"";'),
		("\n            for (DWORD i=0; i<listA.dwOptionCount; i++)",
		 "\n            DWORD i;\n            for (i=0; i<listA.dwOptionCount; i++)"),
		("\n                for (DWORD i=0; i<listA.dwOptionCount; i++)",
		 "\n                for (i=0; i<listA.dwOptionCount; i++)"),
	])
	patch_src("ftp/ftpapir.cxx", PATCHED_DIR / "ftp_ftpapir.cxx", [
		('?"htm":NULL),', '?(LPSTR)"htm":NULL),'),
	])
	patch_src("gopher/gfrapir.cxx", PATCHED_DIR / "gopher_gfrapir.cxx", [
		('?"htm":NULL),', '?(LPSTR)"htm":NULL),'),
	])
	patch_src("http/cookie.cxx", PATCHED_DIR / "http_cookie.cxx", [
		("Purge(CCookie::", "Purge(&CCookie::"),
	])
	patch_src("http/cookiepolicy.cxx", PATCHED_DIR / "http_cookiepolicy.cxx", [
		("const wchar_t *SettingTemplate[];", "extern const wchar_t *SettingTemplate[];"),
	])
	patch_src("http/headers.cxx", PATCHED_DIR / "http_headers.cxx", [
		('"; " :\n                                 ", ",', '(LPVOID)"; " :\n                                 (LPVOID)", ",'),
		("        for (DWORD i = 0; i < request.StringLength(); i++) {",
		 "        DWORD i;\n        for (i = 0; i < request.StringLength(); i++) {"),
	])
	patch_src("p3p/request.cpp", PATCHED_DIR / "p3p_request.cpp", [
		("throw P3P_Cancelled;", "RaiseException(0xE0000001UL, 0, 0, NULL);"),
	])
	patch_src("apdetect/ipconfig.cxx", PATCHED_DIR / "apdetect_ipconfig.cxx", [
		("    for (CIpAddress * pEntry = m_List; pEntry != NULL; pEntry = pEntry->m_Next) {",
		 "    CIpAddress * pEntry;\n    for (pEntry = m_List; pEntry != NULL; pEntry = pEntry->m_Next) {"),
	])
	patch_src("urlcache/filemgr.cxx", PATCHED_DIR / "urlcache_filemgr.cxx", [
		("    static Counter;", "    static DWORD Counter;"),
	])
	patch_src("urlcache/group.cxx", PATCHED_DIR / "urlcache_group.cxx", [
		("    for( int i = 0; i < (GROUPS_PER_PAGE - 1); i ++)",
		 "    int i;\n    for( i = 0; i < (GROUPS_PER_PAGE - 1); i ++)",),
	])
	urlcache_inc = MOD_DIR / "urlcache_inc"
	urlcache_inc.mkdir(parents=True, exist_ok=True)
	patch_src("urlcache/util.hxx", urlcache_inc / "util.hxx", [
		("\nIsCorrectUser(IN LPSTR lpszHeaderInfo, IN DWORD dwHeaderSize);\n",
		 "\nBOOL IsCorrectUser(IN LPSTR lpszHeaderInfo, IN DWORD dwHeaderSize);\n"),
	])
	passport_inc = MOD_DIR / "passport_inc"
	passport_inc.mkdir(parents=True, exist_ok=True)
	write_if_changed(passport_inc / "Session.h", f'#include "{(PASSPORT_SRC / "session.h").resolve()}"\n')


def generate_mc() -> None:
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	hdr = GEN_DIR / "inetmsg.h"
	if not hdr.exists():
		compile_mc(WININET_SRC / "dll/inetmsg.mc", GEN_DIR, ["-d"])
	unsup_h = GEN_DIR / "unsup.h"
	if not unsup_h.exists():
		env = os.environ.copy()
		env["DISPLAY"] = ""
		env["WINEDEBUG"] = "-all"
		with (WININET_SRC / "inc/unsup.w").open("rb") as fin, unsup_h.open("wb") as fout:
			subprocess.run(
				["wine", str(XP_ROOT / "tools/x86/wcshdr.exe")],
				stdin=fin, stdout=fout, env=env, check=True,
			)
	sreg_src = WININET_SRC / "dll/selfreg.inx"
	if sreg_src.exists():
		write_if_changed(GEN_DIR / "selfreg_wininet.inf", sreg_src.read_text(errors="replace"))


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	STUBS_DIR.mkdir(parents=True, exist_ok=True)
	generate_mc()

	# Remove stale case-alias wrappers that collided across subdirs
	for bad in ("Session.h", "sockreg.h", "debug.h"):
		p = INC_DIR / bad
		if p.exists():
			p.unlink()

	scan_dirs = [WININET_SRC / d for d in ("inc", "dll", "common", "debug", "ftp", "gopher", "handles", "http", "auth", "urlcache", "inetui", "apdetect", "p3p")]
	stage_ci_headers(
		scan_dirs,
		[
			GEN_DIR, WININET_SRC / "inc", WININET_SRC / "inc/private",
			WININET_SRC / "inetui", WININET_SRC / "debug",
			PASSPORT_SRC, XP_ROOT / "shell/inc",
			XP_ROOT / "public/internal/inetcore/inc", XP_ROOT / "public/internal/shell/inc",
			XP_ROOT / "public/internal/ds/inc", XP_ROOT / "public/internal/ds/inc/crypto",
			XP_ROOT / "public/sdk/inc",
		],
		INC_DIR,
	)
	stage_patches()

	base_inc = [
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{WININET_SRC / 'inc'}",
		f"-I{WININET_SRC / 'inc/private'}",
		f"-I{WININET_SRC / 'inetui'}",
		f"-I{PASSPORT_SRC}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		f"-I{XP_ROOT / 'shell/inc'}",
		*standard_sdk_includes(),
	]

	base_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-D_WINSOCKAPI_", "-DBIT_ZERO_ON_RIGHT",
		"-D_WINX32_", "-DTHREAD_POOL", "-DNASHVILLE", "-D_USRDLL",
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
			src = gdir / fn
			p_cand = PATCHED_DIR / f"{gname}_{fn}"
			if p_cand.exists():
				src = p_cand
			obj = OBJ_DIR / f"{gname}_{src.stem}.obj"
			if gname == "dll":
				direct_objs.append(obj)
			else:
				archive_groups.setdefault(gname, []).append(obj)
			rule = "cc" if src.suffix.lower() == ".c" else "cxx"
			pre_inc_list = [f"-I{gdir}"]
			if gname == "urlcache":
				pre_inc_list.insert(0, f"-I{MOD_DIR / 'urlcache_inc'}")
			elif gname == "passport":
				pre_inc_list.insert(0, f"-I{MOD_DIR / 'passport_inc'}")
			per_file = list(xflags)
			if gname == "urlcache" and rule == "cxx":
				per_file.extend(["-include", str(WININET_SRC / "urlcache/cache.hxx")])
			ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")
			ninja.append(f"  pre_inc = {qflags(pre_inc_list)}")
			if per_file:
				ninja.append(f"  extra = {qflags(per_file)}")

	na_obj = OBJ_DIR / "new_array.obj"
	direct_objs.append(na_obj)
	ninja.append(f"build {esc(str(na_obj))}: cxx {esc(str(SH32_DIR / 'stubs/new_array.cpp'))}")

	stubs_c = STUBS_DIR / "wininet_stubs.c"
	write_if_changed(
		stubs_c,
		"""/* Clean fallback stubs for optional crypt32/tapi32/htmlhelp/dialup APIs in wininet.dll. */
typedef int BOOL;
typedef unsigned long DWORD;
typedef unsigned long ULONG_PTR;

#define FALSE 0
#define ERROR_CALL_NOT_IMPLEMENTED 120UL

extern void SetLastError(DWORD dwErrCode);
extern void *GetModuleHandleA(const char *lpModuleName);
extern void *GetProcAddress(void *hModule, const char *lpProcName);

typedef const void *(*PFN_SCH_CERT_DUP)(const void *);
typedef BOOL (*PFN_SCH_CERT_FREE)(const void *);
typedef DWORD (*PFN_SCH_CERT_NAME)(DWORD, const void *, DWORD, char *, DWORD);

static void *schannel_proc(const char *name) {
	void *hm = GetModuleHandleA("schannel");
	return hm ? GetProcAddress(hm, name) : (void *)0;
}

const void *CertDuplicateCertificateContext(const void *pCert) {
	PFN_SCH_CERT_DUP fn = (PFN_SCH_CERT_DUP)schannel_proc("SchannelCertDuplicate");
	if (fn)
		return fn(pCert);
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return (const void *)0;
}

BOOL CertFreeCertificateContext(const void *pCert) {
	PFN_SCH_CERT_FREE fn = (PFN_SCH_CERT_FREE)schannel_proc("SchannelCertFree");
	if (fn)
		return fn(pCert);
	return 1;
}

DWORD CertNameToStrA(DWORD enc, const void *pName, DWORD strType, char *psz, DWORD csz) {
	PFN_SCH_CERT_NAME fn = (PFN_SCH_CERT_NAME)schannel_proc("SchannelCertNameToStrA");
	if (fn)
		return fn(enc, pName, strType, psz, csz);
	if (psz && csz > 0)
		psz[0] = '\\0';
	return 1;
}

#define STUB_BOOL(n) BOOL n(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return FALSE; }
#define STUB_ZERO(n) ULONG_PTR n(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return 0; }
#define STUB_VOID(n) void n(void) {}
#define STUB_TAPI(n) long n(void) { return -2147483600L; }

STUB_BOOL(CertCloseStore)
STUB_BOOL(CertControlStore)
STUB_ZERO(CertCreateCertificateContext)
STUB_ZERO(CertFindCertificateInStore)
STUB_ZERO(CertFindRDNAttr)
STUB_BOOL(CertGetCertificateContextProperty)
STUB_BOOL(CertGetIntendedKeyUsage)
STUB_ZERO(CertOpenSystemStoreA)
STUB_ZERO(CertRDNValueToStrA)
STUB_BOOL(CertSetCertificateContextProperty)
STUB_BOOL(CryptAcquireContextA)
STUB_BOOL(CryptDecodeObject)
STUB_BOOL(CryptGetProvParam)
STUB_BOOL(CryptSetProvParam)
STUB_BOOL(CryptUnprotectData)
void * const __imp_CryptUnprotectData = (void *)&CryptUnprotectData;
STUB_BOOL(EnumServicesStatusA)
STUB_ZERO(OpenSCManagerA)
STUB_ZERO(HtmlHelpA)
STUB_TAPI(lineInitialize)
STUB_TAPI(lineTranslateAddress)
STUB_VOID(MD5Init)
STUB_VOID(MD5Update)
STUB_VOID(MD5Final)
""",
	)
	stub_obj = OBJ_DIR / "wininet_stubs.obj"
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

	res_out = OBJ_DIR / "wininet.res"
	if not res_out.exists():
		compile_rc(
			WININET_SRC / "dll/wininet.rc",
			res_out,
			[
				GEN_DIR, WININET_SRC / "dll", WININET_SRC / "inetui", WININET_SRC / "inc",
				XP_ROOT / "shell/inc", XP_ROOT / "public/internal/inetcore/inc",
				XP_ROOT / "public/internal/shell/inc", XP_ROOT / "public/internal/base/inc",
				XP_ROOT / "public/sdk/inc", XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "_WIN32_WINNT=0x0501", "WINVER=0x0501", "_WIN32_IE=0x0600"],
			cwd=WININET_SRC / "dll",
		)

	def_out = GEN_DIR / "wininet.def"
	preprocess_def(WININET_SRC / "dll/wininet.def", def_out)

	out_dll = OUT_DIR / "wininet.dll"
	out_lib = LIB_DIR / "wininet.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x72400000", "/entry:_DllMainCRTStartup",
		f"/def:{def_out}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in direct_objs],
		str(res_out),
		*[str(l) for l in arch_libs],
		str(SH32_DIR / "obj/lib_shfusion.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "version.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] wininet.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in wininet.dll: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
