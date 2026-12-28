#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC shdocvw.dll + shdoclc.dll."""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

MOD_DIR = Path(__file__).resolve().parent
BUILD_ROOT = MOD_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

SH32_DIR = BUILD_ROOT / "shell32"
CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"

OBJ_DIR = MOD_DIR / "obj"
GEN_LOCAL_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"
STUBS_DIR = MOD_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
SHELL_ROOT = XP_ROOT / "shell"
SHDOC_SRC = SHELL_ROOT / "shdocvw"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLVM_LIB = LLVM_BIN / "llvm-lib"
LLD_LINK = LLVM_BIN / "lld-link"

OUT_DLL = OUT_DIR / "shdocvw.dll"
OUT_LC_DLL = OUT_DIR / "shdoclc.dll"
OUT_IMP = LIB_DIR / "shdocvw.lib"
OUT_PRIV_IMP = LIB_DIR / "shdocvwp.lib"

COMMON_DEFINES = [
	"-D_M_PPC", "-D_PPC_=1", "-DPPC=1",
	"-DWIN32=100", "-D_WIN32=1", "-DWINNT=1", "-DNT",
	"-D_WIN32_WINNT=0x0501", "-DWINVER=0x0501", "-D_WIN32_IE=0x0600",
	"-DUNICODE", "-D_UNICODE",
	"-DIN_SHDOCVW", "-DFEATURE_FRAMES", "-DMSOCT2=1",
	"-DBETA1_DIALMON_HACK", "-DFEATURE_URLHIST", "-DFEATURE_PICS",
	"-DPAGER", "-D_HSFOLDER", "-DFAVORITESTOSHDOCVW",
	"-DMLUI_SUPPORT", "-DMLUI_MESSAGEBOX", "-DWINDOWS_ME",
	"-DUXCTRL_VERSION=0x0100", "-DUSE_MIRRORING",
	"-DPOSTSPLIT", "-DNASHVILLE", "-DFEATURE_IE40", "-DNASH",
	"-D_USRDLL", "-D_MT", "-D_DLL", "-D_NTSDK", "-D_WINNT",
	"-DSTD_CALL", "-DCONDITION_HANDLING=1", "-DNT_INST=0",
	"-DDEVL=1", "-DNDEBUG=1", "-D__RPC_WIN32__",
	"-D_ATL_STATIC_REGISTRY", "-D_ATL_MIN_CRT", "-D_ATL_NO_EXCEPTIONS",
	"-D__stdcall=", "-D__cdecl=", "-D__fastcall=",
]

COMMON_WARNINGS = [
	"-Wno-pragma-pack", "-Wno-ignored-attributes", "-Wno-ignored-pragma-intrinsic",
	"-Wno-unknown-pragmas", "-Wno-microsoft-include", "-Wno-microsoft-anon-tag",
	"-Wno-microsoft-enum-value", "-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-template", "-Wno-microsoft-cast",
	"-Wno-microsoft-explicit-constructor-call", "-Wno-nonportable-include-path",
	"-Wno-macro-redefined", "-Wno-parentheses", "-Wno-unused-value",
	"-Wno-unused-variable", "-Wno-unused-function", "-Wno-pointer-sign",
	"-Wno-int-conversion", "-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types", "-Wno-implicit-function-declaration",
	"-Wno-implicit-int", "-Wno-return-type", "-Wno-comment",
	"-Wno-uninitialized", "-Wno-sometimes-uninitialized", "-Wno-enum-conversion",
	"-Wno-writable-strings", "-Wno-c++11-narrowing", "-Wno-delete-incomplete",
	"-Wno-invalid-offsetof", "-Wno-inconsistent-dllimport",
	"-Wno-deprecated-declarations", "-Wno-switch", "-Wno-register",
	"-Wno-microsoft-goto", "-Wno-format-security", "-Wno-extra-tokens",
	"-Wno-invalid-source-encoding", "-Wno-tautological-compare",
	"-Wno-logical-op-parentheses", "-Wno-bitwise-op-parentheses",
	"-Wno-invalid-token-paste", "-Wno-duplicate-decl-specifier",
	"-Wno-nontrivial-memcall", "-Wno-microsoft-enum-forward-reference",
	"-Wno-missing-declarations", "-Wno-undefined-bool-conversion",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C", "-fasync-exceptions", "-include", str(INC_DIR / "util_fix_c.h")]
CXX_ONLY_FLAGS = [
	"-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation",
	"-fno-assume-sane-operator-new", "-fcheck-new",
	"-fno-threadsafe-statics", "-Xclang", "-fno-wchar", "-fno-operator-names",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.exists() and path.read_text(errors="replace") == text:
		return
	path.write_text(text)


def win_path(p: Path) -> str:
	return "Z:" + str(p.resolve()).replace("/", "\\")


def resolve_ci(directory: Path, name: str) -> Path | None:
	p = directory / name
	if p.exists():
		return p
	if not directory.exists():
		return None
	nl = name.lower()
	for c in directory.iterdir():
		if c.name.lower() == nl:
			return c
	return None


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
				"TARGET_WIN95", "WIN95", "FREEBUILD)==0", 'FREEBUILD" == "0"',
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
		if not in_sources:
			m = re.match(r"^SOURCES\s*=\s*(.*)$", s, re.IGNORECASE)
			if not m:
				continue
			rest = m.group(1).strip()
			in_sources = rest.endswith("\\")
			rest = rest.rstrip("\\").strip()
		else:
			in_sources = s.endswith("\\")
			rest = s.rstrip("\\").strip()
		for tok in rest.split():
			if tok.startswith("$") or tok.lower().endswith((".rc", ".mc", ".idl", ".asm")):
				continue
			rel = tok.replace("\\", "/")
			p = (base_dir / rel).resolve()
			if not p.exists():
				p2 = resolve_ci(p.parent, p.name)
				if p2 is not None:
					p = p2.resolve()
			if p.exists() and p.suffix.lower() in (".c", ".cpp", ".cxx"):
				key = str(p).lower()
				if key not in seen:
					seen.add(key)
					resolved.append(p)
	return resolved


def preprocess_def(src: Path, dst: Path, extra_defs: list[str]) -> None:
	cmd = [
		str(CLANG), "-E", "-P", "-x", "c",
		"-DWINNT=1", "-D_M_PPC", "-D_PPC_=1",
		*extra_defs,
		str(src),
	]
	r = subprocess.run(cmd, capture_output=True, text=True, check=True)
	lines = []
	for line in r.stdout.splitlines():
		s = line.strip()
		if not s or s.startswith(";") or s.upper() == "SECTIONS":
			continue
		lines.append(line)
	write_if_changed(dst, "\n".join(lines) + "\n")


def stage_headers() -> None:
	INC_DIR.mkdir(parents=True, exist_ok=True)
	STUBS_DIR.mkdir(parents=True, exist_ok=True)
	header_index: dict[str, Path] = {}
	for d in (
		SHDOC_SRC, SHDOC_SRC / "hist", SHDOC_SRC / "util", SHDOC_SRC / "cdfview",
		SHELL_ROOT / "inc", SHELL_ROOT / "lib",
		XP_ROOT / "public/sdk/inc", XP_ROOT / "public/internal/shell/inc",
		XP_ROOT / "public/internal/windows/inc", XP_ROOT / "public/internal/inetcore/inc",
		XP_ROOT / "public/sdk/inc/wtl10",
	):
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in (".h", ".hxx", ".hpp", ".inl"):
				header_index.setdefault(f.name.lower(), f.resolve())

	inc_re = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.MULTILINE)
	for d in (SHDOC_SRC, SHDOC_SRC / "hist", SHDOC_SRC / "util", SHDOC_SRC / "cdfview"):
		if not d.exists():
			continue
		for f in d.iterdir():
			if f.is_file() and f.suffix.lower() in (".h", ".hxx", ".c", ".cpp"):
				txt = f.read_text(errors="replace")
				for m in inc_re.finditer(txt):
					ref = m.group(1).replace("\\", "/")
					if "/" in ref:
						continue
					target = header_index.get(ref.lower())
					if target and target.name != ref:
						write_if_changed(INC_DIR / ref, f'#include "{target}"\n')

	atlmisc = (XP_ROOT / "public/sdk/inc/wtl10/atlmisc.h").read_text(errors="replace")
	atlmisc = atlmisc.replace(
		"\tfor(int i = nChar; i > 0; i--)",
		"\tint i;\n\tfor(i = nChar; i > 0; i--)",
	)
	atlmisc = atlmisc.replace(
		"\t\tfor(int i = 0; i < cchLen - 1; i++)",
		"\t\tint i;\n\t\tfor(i = 0; i < cchLen - 1; i++)",
	)
	write_if_changed(INC_DIR / "atlmisc.h", atlmisc)
	write_if_changed(INC_DIR / "AtlMisc.h", f'#include "{(INC_DIR / "atlmisc.h").resolve()}"\n')

	cfdefs = (SHELL_ROOT / "inc/cfdefs.h").read_text(errors="replace")
	for fn in ("QueryInterface", "AddRef", "Release", "CreateInstance", "LockServer"):
		cfdefs = cfdefs.replace(f"    CClassFactory::{fn}", f"    &CClassFactory::{fn}")
	write_if_changed(INC_DIR / "cfdefs.h", cfdefs)

	droptgt = (SHELL_ROOT / "inc/droptgt.h").read_text(errors="replace")
	droptgt = droptgt.replace("IDropTarget* pdt3 = NULL);", "IDropTarget* pdt3);")
	droptgt = droptgt.replace(
		"#endif // _DROPTGT_H_",
		"IDropTarget* DropTargetWrap_CreateInstance(IDropTarget* pdtPrimary, IDropTarget* pdtSecondary, HWND hwnd, IDropTarget* pdt3 = NULL);\n#endif // _DROPTGT_H_",
	)
	write_if_changed(INC_DIR / "droptgt.h", droptgt)

	write_if_changed(
		INC_DIR / "shobjidlp.h",
		"#include <shobjidl.h>\n"
		"#ifndef FCW_VIEW\n"
		"#define FCW_VIEW        0x0004\n"
		"#define FCW_BROWSER     0x0005\n"
		"#define FCW_MENUBAR     0x0007\n"
		"#define FCW_ADDRESSBAR  0x0009\n"
		"#define FCW_TOOLBAND    0x000a\n"
		"#define FCW_LINKSBAR    0x000b\n"
		"#endif\n",
	)
	write_if_changed(INC_DIR / "intshctp.h", "#include <intshcut.h>\n")

	# Patch runonce.h so g_fCleanBoot/g_fEndSession match priv.h's linkage
	runonce = (SHELL_ROOT / "inc/runonce.h").read_text(errors="replace")
	runonce = runonce.replace("extern BOOL g_fCleanBoot;", "// declared in priv.h")
	runonce = runonce.replace("extern BOOL g_fEndSession;", "// declared in priv.h")
	write_if_changed(INC_DIR / "runonce.h", runonce)

	# Patch shdocvw/htmlstr.h (use standard struct BSTR layout instead of MSVC WORD array init with L"...")
	htmlstr_h = (SHDOC_SRC / "htmlstr.h").read_text(errors="replace").replace("\r\n", "\n")
	htmlstr_h = htmlstr_h.replace("#ifndef UNIX", "#if 0")
	htmlstr_h = htmlstr_h.replace(
		"struct UNIX_BSTR_FORMAT {\n        DWORD cbCount;                                         \\\n        WCHAR data[] ;                                         \\\n};",
		"#define DEFINE_BSTR_STRUCT(name, count, strdata) static const struct { DWORD cbCount; WCHAR data[count + 1]; } STRUCT_##name = { (count * sizeof(OLECHAR)), L##strdata };",
	)
	htmlstr_h = htmlstr_h.replace(
		"#define MAKEBSTR(name, count, strdata)                         \\\n    const struct UNIX_BSTR_FORMAT STRUCT_##name = {(count * sizeof(OLECHAR)), L##strdata};  \\\n    extern \"C\" CDECL BSTR name = (BSTR) &STRUCT_##name.data;",
		"#define MAKEBSTR(name, count, strdata) \\\n    DEFINE_BSTR_STRUCT(name, count, strdata) \\\n    extern \"C\" CDECL BSTR name = (BSTR) STRUCT_##name.data;",
	)
	write_if_changed(INC_DIR / "htmlstr.h", htmlstr_h)

	# Patch shdocvw/shvocx.h (friend default args)
	shvocx_h = (SHDOC_SRC / "shvocx.h").read_text(errors="replace").replace("\r\n", "\n")
	shvocx_h = shvocx_h.replace(
		"    friend HRESULT CWebBrowserOC_SavePersistData(IStream *pstm, SIZE* psizeObj,\n"
		"        FOLDERSETTINGS* pfs, IShellLinkA* plink, SHELLVIEWID* pvid,\n"
		"        BOOL fOffline = FALSE, BOOL fSilent = FALSE,\n"
		"        BOOL fRegisterAsBrowser = FALSE, BOOL fRegisterAsDropTarget = TRUE,\n"
		"        BOOL fEmulateOldStream = FALSE, DWORD * pdwExtra = NULL);",
		"    friend HRESULT CWebBrowserOC_SavePersistData(IStream *pstm, SIZE* psizeObj,\n"
		"        FOLDERSETTINGS* pfs, IShellLinkA* plink, SHELLVIEWID* pvid,\n"
		"        BOOL fOffline, BOOL fSilent,\n"
		"        BOOL fRegisterAsBrowser, BOOL fRegisterAsDropTarget,\n"
		"        BOOL fEmulateOldStream, DWORD * pdwExtra);",
	)
	shvocx_h += (
		"\nHRESULT CWebBrowserOC_SavePersistData(IStream *pstm, SIZE* psizeObj,\n"
		"    FOLDERSETTINGS* pfs, IShellLinkA* plink, SHELLVIEWID* pvid,\n"
		"    BOOL fOffline = FALSE, BOOL fSilent = FALSE,\n"
		"    BOOL fRegisterAsBrowser = FALSE, BOOL fRegisterAsDropTarget = TRUE,\n"
		"    BOOL fEmulateOldStream = FALSE, DWORD * pdwExtra = NULL);\n"
	)
	write_if_changed(INC_DIR / "shvocx.h", shvocx_h)

	# Patch shdocvw/iformsp.h (friend static + default arg)
	iformsp_h = (SHDOC_SRC / "iformsp.h").read_text(errors="replace").replace("\r\n", "\n")
	iformsp_h = iformsp_h.replace(
		"    friend static HRESULT CStringList_New(CStringList **ppNew, BOOL fAutoDelete=TRUE);",
		"    friend HRESULT CStringList_New(CStringList **ppNew, BOOL fAutoDelete);",
	) + "\nHRESULT CStringList_New(CStringList **ppNew, BOOL fAutoDelete=TRUE);\n"
	write_if_changed(INC_DIR / "iformsp.h", iformsp_h)

	# Patch shdocvw/hlframe.h (make COpsProfile public for ResetProfileSharing)
	hlframe_h = (SHDOC_SRC / "hlframe.h").read_text(errors="replace").replace("\r\n", "\n")
	hlframe_h = hlframe_h.replace("    class COpsProfile :", "public:\n    class COpsProfile :")
	write_if_changed(INC_DIR / "hlframe.h", hlframe_h)

	# Patch shdocvw/util.h
	util_h = (SHDOC_SRC / "util.h").read_text(errors="replace").replace("\r\n", "\n")
	util_h = util_h.replace("#define g_dispparamsNoArgs ((DISPPARAMS)c_dispparamsNoArgs)", "#define g_dispparamsNoArgs c_dispparamsNoArgs")
	util_h = util_h.replace("STDAPI GetHTMLDoc2(IUnknown *punk, IHTMLDocument2 **ppHtmlDoc);", "")
	write_if_changed(INC_DIR / "util.h", util_h)

	# Generate opsprof.h via midl
	opsprof_h = GEN_LOCAL_DIR / "opsprof.h"
	if not opsprof_h.exists():
		env = os.environ.copy()
		env["DISPLAY"] = ""
		env["WINEDEBUG"] = "-all"
		env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
		cmd = [
			"wine", str(XP_ROOT / "tools/x86/midl.exe"),
			"/env", "win32", "/Oicf", "/Zp8", "/oldnames", "/char", "unsigned",
			"/ms_ext", "/c_ext", "/DMIDL_PASS",
			"/DWIN32=300", "/D_WIN32=1", "/D_M_PPC", "/D_PPC_=1",
			"/I", win_path(XP_ROOT / "shell/published/inc"),
			"/I", win_path(XP_ROOT / "public/sdk/inc"),
			"/I", win_path(XP_ROOT / "public/internal/shell/inc"),
			"/header", win_path(opsprof_h), "/iid", "nul", "/proxy", "nul", "/dlldata", "nul", "/notlb",
			"opsprof.idl",
		]
		print("[midl] opsprof.idl -> opsprof.h")
		r = subprocess.run(cmd, cwd=XP_ROOT / "shell/published/inc", env=env, capture_output=True, text=True)
		if r.returncode != 0:
			sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
			raise SystemExit("midl failed for opsprof.idl")

	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	for rel, reps in [
		("basesb.cpp", [
			("if (SUCCEEDED(CBrowserExtension_CreateInstance(NULL, &punk, NULL)))",
			 "extern HRESULT CBrowserExtension_CreateInstance(IUnknown*, IUnknown**, LPCOBJECTINFO); if (SUCCEEDED(CBrowserExtension_CreateInstance(NULL, &punk, NULL)))"),
			("const static HTTPEQUIVHANDLER HandlerList[] = {",
			 "extern HRESULT _HandlePICS(HWND, LPWSTR, LPWSTR, CBaseBrowser2 *, BOOL, LPARAM); const static HTTPEQUIVHANDLER HandlerList[] = {"),
		]),
		("cdfview/copyhook.cpp", [("CCDFCopyHook::IsSubscriptionFolder(", "BOOL CCDFCopyHook::IsSubscriptionFolder(")]),
		("dhuihand.cpp", [
			("typedef struct tagPRINTPAGERANGE {", "#if 0\ntypedef struct tagPRINTPAGERANGE {"),
			("} PRINTDLGEXW, *LPPRINTDLGEXW;", "} PRINTDLGEXW, *LPPRINTDLGEXW;\n#endif"),
			("return (helpid < 50000) ? TEXT(\"windows.hlp\") : TEXT(\"iexplore.hlp\");",
			 "return (LPTSTR)((helpid < 50000) ? TEXT(\"windows.hlp\") : TEXT(\"iexplore.hlp\"));"),
			("return TEXT(\"windows.hlp\");", "return (LPTSTR)TEXT(\"windows.hlp\");"),
			("\nGetInterfaceFromClientSite(", "\nHRESULT GetInterfaceFromClientSite("),
			("(DISPPARAMS *)&g_dispparamsNoArgs,", "(DISPPARAMS *)&c_dispparamsNoArgs,"),
			("MLBuildResURLWrap(TEXT(\"shdoclc.dll\"),", "MLBuildResURLWrap((LPTSTR)TEXT(\"shdoclc.dll\"),"),
			("(dwflags ? TEXT(\"bidifind.dlg\") : TEXT(\"find.dlg\")),", "(LPTSTR)(dwflags ? TEXT(\"bidifind.dlg\") : TEXT(\"find.dlg\")),"),
			("    for (i=0; i<cExpandos; i++)", "    for (int i=0; i<cExpandos; i++)"),
		]),
		("dochostbsc.cpp", [
			("const static c_aidRes[]", "const static UINT c_aidRes[]"),
			("    for (int i = 0; i < ARRAYSIZE(c_aErrorUrls); i++)", "    int i;\n    for (i = 0; i < ARRAYSIZE(c_aErrorUrls); i++)"),
		]),
		("dochost.cpp", [
			("EXTERN_C const GUID IID_IMimeInfo       = {0xF77459A0L, 0xBF9A, 0x11cf, 0xBA, 0x4E, 0x00, 0xC0, 0x4F, 0xD7, 0x08, 0x16};",
			 "EXTERN_C const GUID IID_IMimeInfo;"),
			("    for (i = 6; i <= 10; i++)", "    for (int i = 6; i <= 10; i++)"),
			("(DISPPARAMS *)&g_dispparamsNoArgs,", "(DISPPARAMS *)&c_dispparamsNoArgs,"),
			("    const static c_ahres[] = {", "    const static HRESULT c_ahres[] = {"),
			("    for (int i=0; i<ARRAYSIZE(c_ahres); i++) {", "    int i;\n    for (i=0; i<ARRAYSIZE(c_ahres); i++) {"),
		]),
		("download.cpp", [("static fInBrowseDir = FALSE;", "static BOOL fInBrowseDir = FALSE;")]),
		("droptgt.cpp", [
			('#include "..\\inc\\droptgt.h"', '#include "droptgt.h"'),
			('#include "..\\inc\\droptgt.cpp"', f'#include "{(SHELL_ROOT / "inc/droptgt.cpp").resolve()}"'),
		]),
		("hist/chcommon.cpp", [("            for (i = 0; i < cidl && SUCCEEDED(hr); i++)", "            for (UINT i = 0; i < cidl && SUCCEEDED(hr); i++)")]),
		("hlframe.cpp", [
			('StrCmpI(szFrameName, TEXT("_blank")) ? szFrameName : TEXT(""),',
			 '(LPTSTR)(StrCmpI(szFrameName, TEXT("_blank")) ? szFrameName : TEXT("")),'),
		]),
		("iedde.cpp", [
			("#define ENTERPROC()", "#define ENTERPROC(...)"),
			("#define EXITPROC()", "#define EXITPROC(...)"),
		]),
		("iedisp.cpp", [
			("(DISPPARAMS *)&g_dispparamsNoArgs,", "(DISPPARAMS *)&c_dispparamsNoArgs,"),
			("VT_BSTR, strPath )", "VT_BSTR, (BSTR)strPath )"),
			("VT_BSTR, strPath,", "VT_BSTR, (BSTR)strPath,"),
			("VT_BSTR, strText )", "VT_BSTR, (BSTR)strText )"),
		]),
		("iforms.cpp", [
			('#include "iformsp.h"', f'#include "{(INC_DIR / "iformsp.h").resolve()}"'),
			("            for (int i=0; i<ARRAYSIZE(bBuf); i++)", "            int i;\n            for (i=0; i<ARRAYSIZE(bBuf); i++)"),
			("        for (int i=DPA_GetPtrCount(m_hdpaElements)-1; i>=0; i--)", "        int i;\n        for (i=DPA_GetPtrCount(m_hdpaElements)-1; i>=0; i--)"),
			("        for (int i=DPA_GetPtrCount(m_hdpaForms)-1; i>=0; i--)", "        int i;\n        for (i=DPA_GetPtrCount(m_hdpaForms)-1; i>=0; i--)"),
		]),
		("nsc.cpp", [
			("const DEFAULTORDERPOSITION = 32000;", "const int DEFAULTORDERPOSITION = 32000;"),
			("        for (int i = 0; i < ARRAYSIZE(s_Columns); i++)", "        int i;\n        for (i = 0; i < ARRAYSIZE(s_Columns); i++)"),
		]),
		("opsprof.cpp", [('#include "hlframe.h"', f'#include "{(INC_DIR / "hlframe.h").resolve()}"')]),
		("packager.cpp", [('#include "htmlstr.h"', f'#include "{(INC_DIR / "htmlstr.h").resolve()}"')]),
		("ratings.cpp", [("        for (UINT i=0; i<cQueries; i++) {", "        UINT i;\n        for (i=0; i<cQueries; i++) {")]),
		("shembed.cpp", [("    for (HWND hwndFocus = GetFocus();", "    HWND hwndFocus;\n    for (hwndFocus = GetFocus();")]),
		("shuioc.cpp", [("LPWSTR pszTarget = (pvarTargetFrame && pvarTargetFrame->vt == VT_BSTR && pvarTargetFrame->bstrVal) ?\n                                    pvarTargetFrame->bstrVal : L\"_main\";",
			"LPWSTR pszTarget = (pvarTargetFrame && pvarTargetFrame->vt == VT_BSTR && pvarTargetFrame->bstrVal) ?\n                                    pvarTargetFrame->bstrVal : (LPWSTR)L\"_main\";")]),
		("shvocx.cpp", [
			('#include "shvocx.h"', f'#include "{(INC_DIR / "shvocx.h").resolve()}"'),
			("    for (i = 0; i < ARRAYSIZE(g_boolprops); i++)", "    for (int i = 0; i < ARRAYSIZE(g_boolprops); i++)"),
			("SHPropertyBag_WriteGUID(pBag, L\"ViewID\", &(GUID)vid);", "SHPropertyBag_WriteGUID(pBag, L\"ViewID\", &vid);"),
		]),
		("swindows.cpp", [("    for (int i = DPA_GetPtrCount(m_hdpa) - 1; i >= 0; i--)", "    int i;\n    for (i = DPA_GetPtrCount(m_hdpa) - 1; i >= 0; i--)")]),
		("urlhist.cpp", [
			("\nGetUrlCacheEntryInfoBinary(", "\nBOOL GetUrlCacheEntryInfoBinary("),
			("    for (LPCTSTR psz=pszz; *psz; psz += lstrlen(psz) + 1) ;", "    LPCTSTR psz;\n    for (psz=pszz; *psz; psz += lstrlen(psz) + 1) ;"),
		]),
		("propstg.c", [('#include "priv.h"', f'#include "{(INC_DIR / "util_fix_c.h").resolve()}"\n#include "priv.h"')]),
	]:
		src_p = resolve_ci(SHDOC_SRC / Path(rel).parent, Path(rel).name)
		if not src_p:
			raise FileNotFoundError(rel)
		txt = src_p.read_text(errors="replace").replace("\r\n", "\n")
		for old, new in reps:
			if old not in txt:
				raise AssertionError(f"Patch target not found in {rel}: {old!r}")
			txt = txt.replace(old, new)
		out_p = PATCHED_DIR / rel.replace("/", "_")
		write_if_changed(out_p, txt)
	# Also ensure C files don't choke on util.h's GetHTMLDoc2 vs ccstock.h
	write_if_changed(INC_DIR / "util_fix_c.h", "struct IHTMLDocument2;\n")


def build(clean: bool = False, jobs: int = 8) -> None:
	if clean:
		for d in (OBJ_DIR, GEN_LOCAL_DIR, INC_DIR, PATCHED_DIR):
			if d.exists():
				shutil.rmtree(d)

	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	stage_headers()

	pub_def = GEN_LOCAL_DIR / "shdocvw.def"
	priv_def = GEN_LOCAL_DIR / "shdocvwp.def"
	preprocess_def(SHDOC_SRC / "shdocvw.src", pub_def, ["-DULTRAPRIVATE=PRIVATE"])
	preprocess_def(SHDOC_SRC / "shdocvw.src", priv_def, ["-DPRIVATE=", "-DULTRAPRIVATE=PRIVATE"])

	inf_dst = GEN_LOCAL_DIR / "selfreg_shdocvw.inf"
	if not inf_dst.exists():
		shutil.copy2(SHDOC_SRC / "selfreg.inx", inf_dst)

	# Generate .dlx / .ppx / .dls HTML dialog resources for shdoclc.rc
	for src_name, dst_name in [
		("error.dlg", "error.dlx"), ("about.dlg", "about.dlx"),
		("findinc.dlg", "findinc.dlx"), ("find.dlg", "find.dlx"),
		("privacypolicy.dlg", "privacypolicy.dlx"), ("bidifind.dlg", "bidifind.dlx"),
		("orgfav.dlg", "orgfav.dls"), ("ieerror.dlg", "ieerror.dlx"),
		("anchbrws.ppg", "anchbrws.ppx"), ("docbrows.ppg", "docbrows.ppx"),
		("imgbrows.ppg", "imgbrows.ppx"), ("analyze.dlg", "analyze.dlx"),
		("preview.dlg", "preview.dlx"), ("pstemplate.dlg", "pstemplate.dlx"),
	]:
		dst_p = GEN_LOCAL_DIR / dst_name
		if not dst_p.exists():
			src_p = resolve_ci(SHDOC_SRC, src_name)
			if src_p:
				shutil.copy2(src_p, dst_p)
			else:
				dst_p.write_text("")

	base_inc = [
		f"-I{INC_DIR}",
		f"-I{GEN_LOCAL_DIR}",
		f"-I{BUILD_ROOT / 'browseui/gen'}",
		f"-I{SHDOC_SRC}",
		f"-I{SHDOC_SRC / 'hist'}",
		f"-I{SHDOC_SRC / 'util'}",
		f"-I{SHDOC_SRC / 'cdfview'}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		f"-I{SH32_DIR / 'gen'}",
		f"-I{SHELL_ROOT / 'inc'}",
		f"-I{SHELL_ROOT / 'inc/win95'}",
		f"-I{SHELL_ROOT / 'inc/stubs'}",
		f"-I{SHELL_ROOT / 'lib'}",
		f"-I{SH32_DIR / 'patched/atl30'}",
		f"-I{XP_ROOT / 'public/sdk/inc/atl30'}",
		f"-I{XP_ROOT / 'public/sdk/inc/wtl10'}",
		f"-I{MSVCRT_GEN_INC}",
		f"-I{CRT_INC_DIR}",
		f"-I{GEN_DIR / 'inc'}",
		f"-I{XP_ROOT / 'public/internal/shell/inc'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc'}",
		f"-I{XP_ROOT / 'public/internal/base/inc'}",
		f"-I{XP_ROOT / 'public/internal/com/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc/crypto'}",
		f"-I{XP_ROOT / 'public/internal/net/inc'}",
		f"-I{XP_ROOT / 'public/internal/termsrv/inc'}",
		f"-I{XP_ROOT / 'public/internal/inetcore/inc'}",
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
		"-mcpu=603", "-mhard-float",
		"-O2",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*COMMON_DEFINES,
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
		"  command = $cc $cflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"rule cxx",
		"  command = $cxx $cxxflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"rule asm",
		"  command = $cc --target=powerpcle-pc-windows-msvc -c $in -o $out",
		"  description = ASM $out",
		"",
	]

	direct_objs: list[Path] = []
	archive_groups: dict[str, list[Path]] = {}

	def add_obj(src: Path, tag: str, rule: str, extra: str = "", archive: str | None = None) -> None:
		obj = OBJ_DIR / f"{tag}.obj"
		if archive:
			archive_groups.setdefault(archive, []).append(obj)
		else:
			direct_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")
		ninja.append(f"  extra = {extra}")

	for group, sfile, bdir, xtra in [
		("dll", SHDOC_SRC / "dll/sources", SHDOC_SRC / "dll", ""),
		("srcc", SHDOC_SRC / "srcc/sources", SHDOC_SRC / "srcc", "-D_DESK_MOVER"),
		("util", SHDOC_SRC / "util/sources", SHDOC_SRC / "util", ""),
		("hist", SHDOC_SRC / "hist/sources", SHDOC_SRC / "hist", ""),
		("apithk", SHDOC_SRC / "nt5api/sources", SHDOC_SRC / "nt5api", ""),
		("cdfview", SHDOC_SRC / "cdfview/sources", SHDOC_SRC / "cdfview", ""),
	]:
		for src in parse_sources(sfile, bdir):
			rel_from_shd = str(src.relative_to(SHDOC_SRC)).replace("/", "_").lower()
			for pf in PATCHED_DIR.iterdir():
				if pf.name.lower() == rel_from_shd:
					src = pf
					break
			rule = "cc" if src.suffix.lower() == ".c" else "cxx"
			add_obj(src, f"{group}_{src.stem.lower()}", rule, xtra, archive=None if group == "dll" else group)

	add_obj(SH32_DIR / "stubs/atl_ppc.s", "stub_atl_ppc", "asm")
	add_obj(SH32_DIR / "stubs/new_array.cpp", "stub_new_array", "cxx")
	add_obj(STUBS_DIR / "shdocvw_delay_stubs.c", "stub_delay", "cc")

	# Compile shdocvw.rc and shdoclc.rc via XP rc.exe
	res_shd = OBJ_DIR / "shdocvw.res"
	res_lc = OBJ_DIR / "shdoclc.res"
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	for rc_src, res_out, rc_wrap_name in [
		(SHDOC_SRC / "shdocvw.rc", res_shd, "shdocvw_wrap.rc"),
		(SHDOC_SRC / "shdoclc.rc", res_lc, "shdoclc_wrap.rc"),
	]:
		if not res_out.exists():
			rc_wrap = GEN_LOCAL_DIR / rc_wrap_name
			write_if_changed(
				rc_wrap,
				'#define SXS_ASSEMBLY_VERSION "5.1.0.0"\n'
				'#define SXS_ASSEMBLY_NAME "Microsoft.Windows.Shell.shdocvw"\n'
				'#include <shlobj.h>\n'
				'#include <shlobjp.h>\n'
				f'#include "{rc_src.name}"\n',
			)
			rc_cmd = [
				"wine", str(XP_ROOT / "tools/x86/rc.exe"), "/r",
				"/dWINNT=1", "/d_M_PPC", "/d_PPC_=1", "/dWIN32=100", "/dUNICODE", "/d_UNICODE",
				"/d_WIN32_WINNT=0x0501", "/dWINVER=0x0501", "/d_WIN32_IE=0x0600",
				"/dUXCTRL_VERSION=0x0100", "/dIN_SHDOCVW", "/dMLUI_SUPPORT", "/dUSE_MIRRORING", "/d_HSFOLDER", "/dFEATURE_FRAMES", "/dFEATURE_URLHIST", "/dFEATURE_PICS", "/dFAVORITESTOSHDOCVW",
				"/i", win_path(GEN_LOCAL_DIR),
				"/i", win_path(XP_ROOT / "public/sdk/lib/i386"),
				"/i", win_path(SHDOC_SRC),
				"/i", win_path(SHELL_ROOT / "inc"),
				"/i", win_path(XP_ROOT / "public/internal/shell/inc"),
				"/i", win_path(XP_ROOT / "public/internal/windows/inc"),
				"/i", win_path(XP_ROOT / "public/internal/base/inc"),
				"/i", win_path(XP_ROOT / "public/internal/inetcore/inc"),
				"/i", win_path(XP_ROOT / "public/sdk/inc"),
				"/i", win_path(XP_ROOT / "public/sdk/inc/crt"),
				"/fo", win_path(res_out),
				win_path(rc_wrap),
			]
			print(f"[rc] {rc_src.name} -> {res_out.name}")
			r_rc = subprocess.run(rc_cmd, cwd=SHDOC_SRC, env=env, capture_output=True, text=True)
			if r_rc.returncode != 0:
				sys.stderr.write(r_rc.stdout + "\n" + r_rc.stderr + "\n")
				raise SystemExit(f"rc.exe failed for {rc_src.name}")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	total_objs = len(direct_objs) + sum(len(v) for v in archive_groups.values())
	print(f"[gen] {total_objs} object targets ({len(direct_objs)} direct + {len(archive_groups)} archives)")

	r = subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)])
	if r.returncode != 0:
		raise SystemExit(r.returncode)

	arch_libs: list[Path] = []
	for group, grp_objs in sorted(archive_groups.items()):
		lib_p = OBJ_DIR / f"lib_{group}.lib"
		subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/out:{lib_p}", *[str(o) for o in grp_objs]], check=True)
		arch_libs.append(lib_p)

	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/noentry",
		"/base:0x71A00000", f"/out:{OUT_LC_DLL}", str(res_lc),
	], check=True)
	print(f"[ok] {OUT_LC_DLL} ({OUT_LC_DLL.stat().st_size:,} bytes)")

	link_cmd = [
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/opt:ref", "/errorlimit:0", "/base:0x71700000",
		"/entry:_DllMainCRTStartup",
		f"/def:{pub_def}",
		f"/out:{OUT_DLL}",
		f"/implib:{OUT_IMP}",
		*[str(o) for o in direct_objs],
		str(res_shd),
		*[str(l) for l in arch_libs],
		str(SH32_DIR / "obj/lib_stock.lib"),
		str(SH32_DIR / "obj/lib_shfusion.lib"),
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "shlwapip.lib"),
		str(LIB_DIR / "browseuip.lib"),
		str(LIB_DIR / "shell32p.lib"),
		str(LIB_DIR / "wininet.lib"),
		str(LIB_DIR / "urlmonp.lib"),
		str(LIB_DIR / "mlang.lib"),
		str(LIB_DIR / "mshtmlp.lib"),
		str(LIB_DIR / "version.lib"),
		str(LIB_DIR / "comdlg32.lib"),
		str(LIB_DIR / "ole32.lib"),
		str(LIB_DIR / "oleaut32.lib"),
		str(LIB_DIR / "uxtheme.lib"),
		str(LIB_DIR / "msimg32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32p.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
		str(LIB_DIR / "msvcrt.lib"),
	]
	print("[link] shdocvw.dll")
	subprocess.run(link_cmd, check=True)
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{priv_def}", f"/out:{OUT_PRIV_IMP}", "/name:SHDOCVW.dll"], check=True)
	print(f"[ok] {OUT_DLL} ({OUT_DLL.stat().st_size:,} bytes)")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("--clean", action="store_true")
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.clean, args.j)


if __name__ == "__main__":
	main()
