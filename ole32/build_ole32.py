#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC ole32.dll."""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

OLE_DIR = Path(__file__).resolve().parent
BUILD_ROOT = OLE_DIR.parent
OUT_DIR = BUILD_ROOT / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

CRT_INC_DIR = BUILD_ROOT / "crt" / "inc"
MSVCRT_GEN_INC = BUILD_ROOT / "msvcrt" / "gen" / "inc"
OBJ_DIR = OLE_DIR / "obj"
GEN_LOCAL_DIR = OLE_DIR / "gen"
IDL_GEN_DIR = GEN_LOCAL_DIR / "idl"
PATCHED_DIR = OLE_DIR / "patched"
INC_DIR = OLE_DIR / "inc"
STUBS_DIR = OLE_DIR / "stubs"

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
OLE_SRC = XP_ROOT / "com/ole32"

LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_RC = LLVM_BIN / "llvm-rc"

OUT_DLL = OUT_DIR / "ole32.dll"
OUT_IMP = LIB_DIR / "ole32.lib"

# All non-txf, non-cruntime sub-libraries from com/ole32/dll/daytona/sources
SUBLIBS = [
	("common/daytona", "cmole32"),
	("actprops/daytona", "actprops"),
	("com/moniker2/daytona", "moniker"),
	("com/class/daytona", "class"),
	("com/coll/daytona", "coll"),
	("com/debug/daytona", "comdbg"),
	("com/dcomrem/daytona", "remote"),
	("com/accctrl/daytona", "accctrl"),
	("com/rot/daytona", "rot"),
	("com/inc/daytona", "cominc"),
	("com/objact/daytona", "objact"),
	("com/catalog/daytona", "catalog"),
	("com/apcompat/daytona", "apcompat"),
	("com/util/daytona", "comutil"),
	("oleprx32/proxy/daytona", "oleprx32"),
	("com/dde/client/daytona", "ddecli"),
	("com/dde/server/daytona", "ddesvr"),
	("ole232/advise/daytona", "advise"),
	("ole232/base/daytona", "base"),
	("ole232/cache/daytona", "cache"),
	("ole232/clipbrd/daytona", "clipbrd"),
	("ole232/debug/daytona", "oledbg"),
	("ole232/drag/daytona", "drag"),
	("ole232/inplace/daytona", "inplace"),
	("ole232/stdimpl/daytona", "stdimpl"),
	("ole232/ole1/daytona", "ole1"),
	("ole232/util/daytona", "oleutil"),
	("stg/docfile/daytona", "docfile"),
	("stg/exp/daytona", "exp"),
	("stg/msf/daytona", "msf"),
	("stg/simp/daytona", "simp"),
	("stg/props/daytona", "props"),
	("stg/async/docfile/daytona", "asyncstg"),
	("ilib/daytona", "uuid"),
	("com/wx86grpa/daytona", "wx86grpa"),
	("comcat/src/daytona", "comcat"),
	("idl/public/daytona", "pubidl"),
	("idl/private/daytona", "prvidl"),
	("idl/internal/daytona", "priidl"),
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
	"-DNOEXCEPTIONS",
	"-DINC_OLE2",
	"-DFLAT",
	"-DDIRECTORY_SERVICE",
	"-D_NT1X_=100",
	"-DUNICODE",
	"-D_UNICODE",
	"-DCAIROLE_DOWNLEVEL",
	"-DDCOM",
	"-DASYNC",
	"-DMSWMSG",
	"-DDCOM_SECURITY",
	"-DDFSACTIVATION",
	"-DNEWPROPS",
	"-D_TRACKLINK_=1",
	"-DLITTLEENDIAN=1",
	"-DLOCK_PERF=0",
	"-D_SRVRHR=0",
	"-DSSL",
	"-DLIGHTNA",
	"-DOLE_DDE_NO_GLOBAL_TRACKING=1",
	"-D_OLE32_",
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
	"-Wno-duplicate-decl-specifier",
	"-Wno-nontrivial-memcall",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = ["-fno-exceptions", "-fno-rtti", "-fno-sized-deallocation", "-fno-assume-sane-operator-new", "-fcheck-new", "-fno-threadsafe-statics", "-Xclang", "-fno-wchar"]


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


def run_midl(cwd: Path, idl: str, extra: list[str], outputs: list[Path], opt: str = "/Os") -> None:
	if all(p.exists() for p in outputs):
		return
	for p in outputs:
		p.parent.mkdir(parents=True, exist_ok=True)
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")
	cmd = [
		"wine",
		str(XP_ROOT / "tools/x86/midl.exe"),
		"/env", "win32",
		opt,
		"/Zp8",
		"/oldnames",
		"/char", "unsigned",
		"/ms_ext",
		"/c_ext",
		"/DMIDL_PASS",
		"/DWIN32=300",
		"/D_WIN32=1",
		"/D_M_PPC",
		"/D_PPC_=1",
		"/DNTENV",
		"/DFLAT",
		"/DDCOM",
		"/DASYNC",
		"/DDCOM_SECURITY",
		"/DDFSACTIVATION",
		"/DDIRECTORY_SERVICE",
		"/DUNICODE",
		"/D_UNICODE",
		"/DNEWPROPS",
		"/DLIGHTNA",
		"/I", win_path(IDL_GEN_DIR),
		"/I", win_path(OLE_SRC / "idl/public"),
		"/I", win_path(OLE_SRC / "idl/private"),
		"/I", win_path(OLE_SRC / "idl/internal"),
		"/I", win_path(OLE_SRC / "stg/async/docfile"),
		"/I", win_path(OLE_SRC / "ih"),
		"/I", win_path(OLE_SRC / "com/inc"),
		"/I", win_path(XP_ROOT / "public/sdk/inc"),
		"/I", win_path(XP_ROOT / "public/internal/com/inc"),
		"/I", win_path(XP_ROOT / "public/internal/base/inc"),
		*extra,
		idl,
	]
	print(f"[midl] {idl} -> {', '.join(p.name for p in outputs)}")
	r = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True)
	if r.returncode != 0:
		sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
		raise SystemExit(f"midl failed for {idl}")


def generate_idls() -> None:
	g = IDL_GEN_DIR
	g.mkdir(parents=True, exist_ok=True)
	pub = OLE_SRC / "idl/public"
	prv = OLE_SRC / "idl/private"
	itn = OLE_SRC / "idl/internal"
	acc = OLE_SRC / "com/accctrl"
	asy = OLE_SRC / "stg/async/docfile"
	prx = OLE_SRC / "oleprx32/idl/daytona"

	# Public IDLs
	run_midl(pub, "objex.idl", ["/prefix", "sstub", "_", "/dlldata", "nul", "/proxy", "nul", "/out", win_path(g), "/header", "objex.h"], [g / "objex.h", g / "objex_c.c", g / "objex_s.c"])
	run_midl(pub, "remact.idl", ["/prefix", "sstub", "_", "/dlldata", "nul", "/proxy", "nul", "/out", win_path(g), "/header", "remact.h"], [g / "remact.h", g / "remact_c.c", g / "remact_s.c"])
	run_midl(pub, "remunk.idl", ["/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/header", win_path(g / "remunk.h")], [g / "remunk.h"])

	# Private IDLs
	run_midl(prv, "iface.idl", ["/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/header", win_path(g / "iface.h")], [g / "iface.h"])
	for name in ["catalog", "unisrgt", "partitions", "contxt", "asrtcfg"]:
		run_midl(prv, f"{name}.idl", ["/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/header", win_path(g / f"{name}.h"), "/iid", win_path(g / f"{name}_i.c")], [g / f"{name}.h", g / f"{name}_i.c"])
	run_midl(prv, "activate.idl", ["/no_format_opt", "/robust", "/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/header", win_path(g / "activate.h"), "/iid", win_path(g / "activate_i.c")], [g / "activate.h", g / "activate_i.c"], opt="/Oicf")
	run_midl(prv, "privact.idl", ["/no_format_opt", "/robust", "/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/header", win_path(g / "privact.h"), "/iid", win_path(g / "privact_i.c")], [g / "privact.h", g / "privact_i.c"], opt="/Oicf")
	run_midl(prv, "privact.idl", ["/DRAW", "/no_format_opt", "/robust", "/dlldata", "nul", "/proxy", "nul", "/header", win_path(g / "rawprivact.h"), "/cstub", win_path(g / "rawprivact_c.c"), "/sstub", win_path(g / "rawprivact_s.c")], [g / "rawprivact.h", g / "rawprivact_c.c", g / "rawprivact_s.c"], opt="/Oicf")

	# Internal IDLs
	run_midl(itn, "lclor.idl", ["/prefix", "sstub", "_", "/dlldata", "nul", "/proxy", "nul", "/out", win_path(g), "/header", "lclor.h"], [g / "lclor.h", g / "lclor_c.c", g / "lclor_s.c"])
	run_midl(itn, "orcb.idl", ["/prefix", "sstub", "_", "/dlldata", "nul", "/proxy", "nul", "/out", win_path(g), "/header", "orcb.h"], [g / "orcb.h", g / "orcb_c.c", g / "orcb_s.c"])
	run_midl(itn, "odeth.idl", ["/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/out", win_path(g), "/header", "odeth.h"], [g / "odeth.h"])
	run_midl(itn, "odeth.idl", ["/DRAW", "/prefix", "sstub", "_", "/dlldata", "nul", "/proxy", "nul", "/out", win_path(g), "/header", "rawodeth.h"], [g / "rawodeth.h", g / "odeth_c.c", g / "odeth_s.c"])
	run_midl(itn, "irot.idl", ["/dlldata", "nul", "/proxy", "nul", "/header", win_path(g / "irot.h"), "/cstub", win_path(g / "irot_c.c"), "/sstub", win_path(g / "irot_s.c")], [g / "irot.h", g / "irot_c.c", g / "irot_s.c"])
	for name in ["getif", "host", "apart", "serializ", "buffer"]:
		run_midl(itn, f"{name}.idl", ["/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/header", win_path(g / f"{name}.h"), "/iid", win_path(g / f"{name}_i.c")], [g / f"{name}.h", g / f"{name}_i.c"])
	run_midl(itn, "multqi.idl", ["/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/header", win_path(g / "multqi.h")], [g / "multqi.h"])
	run_midl(itn, "custmact.idl", ["/no_format_opt", "/robust", "/dlldata", "nul", "/proxy", "nul", "/header", win_path(g / "custmact.h"), "/cstub", win_path(g / "custmact_c.c"), "/sstub", win_path(g / "custmact_s.c")], [g / "custmact.h", g / "custmact_c.c", g / "custmact_s.c"], opt="/Oicf")
	run_midl(itn, "objsrv.idl", ["/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/out", win_path(g), "/header", "objsrv.h"], [g / "objsrv.h"])
	run_midl(itn, "objsrv.idl", ["/DRAW", "/dlldata", "nul", "/proxy", "nul", "/server", "none", "/header", win_path(g / "rwobjsrv.h"), "/cstub", win_path(g / "objsrv_c.c")], [g / "rwobjsrv.h", g / "objsrv_c.c"])
	run_midl(itn, "srgtprot.idl", ["/dlldata", "nul", "/proxy", "nul", "/header", win_path(g / "srgtprot.h"), "/cstub", win_path(g / "srgtprot_c.c"), "/sstub", win_path(g / "srgtprot_s.c")], [g / "srgtprot.h", g / "srgtprot_c.c", g / "srgtprot_s.c"])
	run_midl(itn, "scm.idl", ["/dlldata", "nul", "/proxy", "nul", "/server", "none", "/header", win_path(g / "scm.h"), "/cstub", win_path(g / "scm_c.c")], [g / "scm.h", g / "scm_c.c"])
	run_midl(itn, "forward.idl", ["/dlldata", "nul", "/proxy", "nul", "/iid", "nul", "/client", "none", "/server", "none", "/header", win_path(g / "forward.h")], [g / "forward.h"])
	run_midl(itn, "forward.idl", ["/DRAW", "/prefix", "sstub", "_", "/dlldata", "nul", "/proxy", "nul", "/out", win_path(g), "/header", "rawforward.h"], [g / "rawforward.h"])
	run_midl(itn, "resolve.idl", ["/prefix", "sstub", "_", "/dlldata", "nul", "/proxy", "nul", "/out", win_path(g), "/header", "resolve.h"], [g / "resolve.h"])
	run_midl(itn, "dscm.idl", ["/dlldata", "nul", "/proxy", "nul", "/client", "none", "/server", "none", "/header", win_path(g / "dscm.h"), "/iid", win_path(g / "dscm_i.c")], [g / "dscm.h", g / "dscm_i.c"])

	# accctrl + asyncstg + oleprx32
	run_midl(acc, "acpickl.idl", ["/dlldata", "nul", "/proxy", "nul", "/server", "none", "/header", win_path(g / "acpickl.h"), "/cstub", win_path(g / "acpickl_c.c")], [g / "acpickl.h", g / "acpickl_c.c"], opt="/Oicf")
	run_midl(asy, "iconn.idl", ["/dlldata", "nul", "/proxy", "nul", "/header", win_path(g / "iconn.h"), "/iid", win_path(g / "iconn_i.c")], [g / "iconn.h", g / "iconn_i.c"], opt="/Oicf")
	run_midl(prx, "mega.idl", ["/no_format_opt", "/header", win_path(g / "mega.h"), "/proxy", win_path(g / "mega_p.c"), "/iid", win_path(g / "mega_i.c"), "/dlldata", win_path(g / "dlldata.c")], [g / "mega.h", g / "mega_p.c", g / "mega_i.c", g / "dlldata.c"], opt="/Oicf")
	run_midl(prx, "prop.idl", ["/no_format_opt", "/header", win_path(g / "prop.h"), "/proxy", win_path(g / "prop_p.c"), "/iid", win_path(g / "prop_i.c"), "/dlldata", win_path(g / "dlldata.c")], [g / "prop.h", g / "prop_p.c", g / "prop_i.c"], opt="/Oicf")


def parse_sources_list(sub_rel: str) -> list[Path]:
	d = OLE_SRC / sub_rel
	files_to_read = []
	if (d / "sources").exists():
		files_to_read.append(d / "sources")
	if (d.parent / "sources.inc").exists():
		files_to_read.append(d.parent / "sources.inc")

	# Parse SOURCES= blocks (skipping !IF $(386) / $(WIN64) / $(ALPHA) / $(IA64) / $(AMD64) / $(CHICAGO) blocks)
	raw_tokens: list[tuple[Path, str]] = []
	for sf in files_to_read:
		lines = sf.read_text(errors="replace").splitlines()
		skip_stack: list[bool] = []
		in_sources = False
		for line in lines:
			s = line.strip()
			if s.startswith("#"):
				continue
			su = s.upper()
			if su.startswith("!IF"):
				cond = su[3:].strip()
				skip = any(k in cond for k in ["$(386)", "$(WIN64)", "$(IA64)", "$(AMD64)", "$(ALPHA)", "0", "CHICAGO", "TRACELOG", "WX86", "CAIRO", "SERVER_HANDLER", "FREEBUILD)==0", "DBG"])
				if "!" in cond and ("$(386)" in cond or "$(WIN64)" in cond or "CHICAGO" in cond):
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
				if tok.startswith("$(") and tok.endswith(")"):
					continue
				if tok.lower().endswith((".c", ".cpp", ".cxx")):
					raw_tokens.append((sf.parent, tok))
			if not cont:
				in_sources = False

	resolved: list[Path] = []
	seen: set[str] = set()
	for base_dir, tok in raw_tokens:
		tok_clean = tok.replace("$(O)\\", "").replace("$(O)/", "").replace("\\", "/")
		# Try generated IDL dir first if filename matches
		name_only = Path(tok_clean).name
		if name_only.lower() in {f.name.lower() for f in IDL_GEN_DIR.iterdir()}:
			p = resolve_ci(IDL_GEN_DIR, name_only)
		else:
			rel = tok_clean.lstrip("/")
			cand_dir = (d / Path(rel).parent).resolve()
			p = resolve_ci(cand_dir, Path(rel).name)
			if p is None:
				cand_dir2 = (base_dir / Path(rel).parent).resolve()
				p = resolve_ci(cand_dir2, Path(rel).name)
		if p is not None and str(p).lower() not in seen:
			seen.add(str(p).lower())
			resolved.append(p)
	return resolved


def stage_overlays() -> Path:
	GEN_LOCAL_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)

	# Preprocess ole32.def
	pub_def = GEN_LOCAL_DIR / "ole32.def"
	cmd = [
		str(CLANG), "-E", "-P", "-x", "c", "-fms-compatibility",
		"-DWINNT=1", "-DFLAT", "-DPPC", "-D_M_PPC", "-D_PPC_=1",
		"-DDCOM", "-DDCOM_SECURITY", "-DASYNC", "-DNEWPROPS", "-D__OLE32__",
		f"-I{OLE_SRC / 'dll'}",
		str(OLE_SRC / "dll/ole32.def"),
	]
	r = subprocess.run(cmd, capture_output=True, text=True, check=True)
	lines = [l for l in r.stdout.splitlines() if l.strip() and not l.strip().startswith(";")]
	write_if_changed(pub_def, "\n".join(lines) + "\n")

	# Patch MIDL stubs in IDL_GEN_DIR into PATCHED_DIR/idl/
	pat_store = re.compile(r"\*\(\(\s*([^)]+)\s*\)_StubMsg\.Buffer\)\+\+\s*=\s*([^;]+);")
	pat_load = re.compile(r"([A-Za-z0-9_*\[\].\-> ]+?)\s*=\s*\*\(\(\s*([^)]+)\s*\)_StubMsg\.Buffer\)\+\+;")
	pat_cast_zero = re.compile(r"^(\s*)\(\s*[^()]+\*\s*\)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0;", re.M)
	pat_ext_fmt = re.compile(r"^extern const (MIDL_(?:PROC|TYPE)_FORMAT_STRING __MIDL_(?:Proc|Type)FormatString;|MIDL_STUB_DESC [A-Za-z0-9_]+_StubDesc;|USER_MARSHAL_ROUTINE_QUADRUPLE UserMarshalRoutines|EXPR_EVAL ExprEvalRoutines)", re.M)
	for p in IDL_GEN_DIR.glob("*.c"):
		txt = p.read_text(errors="replace").replace("\r\n", "\n")
		if p.name.endswith("_i.c"):
			txt = txt.replace(
				"const type name = {l,w1,w2,{b1,b2,b3,b4,b5,b6,b7,b8}}",
				"__declspec(selectany) const type name = {l,w1,w2,{b1,b2,b3,b4,b5,b6,b7,b8}}",
			)
			write_if_changed(PATCHED_DIR / "idl" / p.name, txt)
			continue
		new_txt = pat_store.sub(r"{ *( \1 )_StubMsg.Buffer = \2; _StubMsg.Buffer += sizeof(*( \1 )0); }", txt)
		new_txt = pat_load.sub(r"{ \1 = *( \2 )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( \2 )0); }", new_txt)
		new_txt = pat_cast_zero.sub(r"\1\2 = 0;", new_txt)
		if p.name != "dlldata.c":
			new_txt = pat_ext_fmt.sub(r"static const \1", new_txt)
			new_txt = re.sub(r"^(const (?:EXPR_EVAL ExprEvalRoutines|USER_MARSHAL_ROUTINE_QUADRUPLE UserMarshalRoutines))", r"static \1", new_txt, flags=re.M)
			new_txt = new_txt.replace("\nhandle_t any_handle;\n", "\n__declspec(selectany) handle_t any_handle = 0;\n")
		write_if_changed(PATCHED_DIR / "idl" / p.name, new_txt)

	# Patch ndr64types.h for _M_PPC
	ndr64t = (SRC_DIR / "public/sdk/inc/ndr64types.h").read_text(errors="replace")
	ndr64t = ndr64t.replace("#elif defined(_M_IX86)", "#elif defined(_M_IX86) || defined(_M_PPC)")
	write_if_changed(INC_DIR / "ndr64types.h", ndr64t)

	# Patch comdef.h missing ')' on line 266 (#if defined(_COM_SMARTPTR_LEVEL2)
	comdef = (SRC_DIR / "public/sdk/inc/comdef.h").read_text(errors="replace")
	comdef = comdef.replace("#if defined(_COM_SMARTPTR_LEVEL2\n", "#if defined(_COM_SMARTPTR_LEVEL2)\n")
	comdef = comdef.replace("#if defined(_COM_SMARTPTR_LEVEL2\r\n", "#if defined(_COM_SMARTPTR_LEVEL2)\r\n")
	write_if_changed(INC_DIR / "comdef.h", comdef)

	# Patch except.hxx THROW(e) so temporaries bind to CException& without changing ThrowException mangling
	except_h = (SRC_DIR / "public/sdk/inc/except.hxx").read_text(errors="replace")
	except_h = except_h.replace(
		"        ThrowException(e, 1);",
		"        CException _exc_tmp = (e); ThrowException(_exc_tmp, 1);",
	)
	write_if_changed(INC_DIR / "except.hxx", except_h)

	# Patch sem32.hxx missing BOOL return type on CMutexSem::Init
	sem32 = (SRC_DIR / "public/sdk/inc/sem32.hxx").read_text(errors="replace")
	sem32 = sem32.replace("inline CMutexSem::Init()", "inline BOOL CMutexSem::Init()")
	write_if_changed(INC_DIR / "sem32.hxx", sem32)

	# Patch ih/getif.hxx missing HRESULT return type
	getif_h = (OLE_SRC / "ih/getif.hxx").read_text(errors="replace")
	getif_h = getif_h.replace('extern "C" GetInterfaceFromWindowProp(', 'extern "C" HRESULT GetInterfaceFromWindowProp(')
	write_if_changed(INC_DIR / "getif.hxx", getif_h)

	# Patch stg/h/dir.hxx, stg/props/utils.hxx, com/dcomrem/stdid.hxx
	dir_h = (OLE_SRC / "stg/h/dir.hxx").read_text(errors="replace")
	dir_h = dir_h.replace(
		"const CBDIRPAD = (const)(DIRENTRYSIZE - sizeof(SPreDirEntry));",
		"const unsigned int CBDIRPAD = (const unsigned int)(DIRENTRYSIZE - sizeof(SPreDirEntry));",
	)
	write_if_changed(INC_DIR / "dir.hxx", dir_h)

	prop_utils = (OLE_SRC / "stg/props/utils.hxx").read_text(errors="replace")
	prop_utils = prop_utils.replace(
		"RELEASE_INTERFACE( T_IUnknown *(&punk) )",
		"ULONG RELEASE_INTERFACE( T_IUnknown *(&punk) )",
	)
	write_if_changed(INC_DIR / "utils.hxx", prop_utils)

	stdid_h = (OLE_SRC / "com/dcomrem/stdid.hxx").read_text(errors="replace")
	stdid_h = stdid_h.replace(
		"const IUnknown *&GetIdentity(void){ return m_pUnkControl; };",
		"const IUnknown *&GetIdentity(void){ return (const IUnknown *&)m_pUnkControl; };",
	)
	write_if_changed(INC_DIR / "stdid.hxx", stdid_h)

	# Symlink-stage stg/h, stg/props, com/dcomrem so "..." relative includes pick up patched headers
	def stage_dir(src_dir: Path, dst_dir: Path, overrides: dict[str, str]) -> None:
		dst_dir.mkdir(parents=True, exist_ok=True)
		ov_lower = {k.lower() for k in overrides}
		for e in src_dir.iterdir():
			if e.is_file() and e.name.lower() not in ov_lower:
				dst = dst_dir / e.name
				if not dst.exists() and not dst.is_symlink():
					dst.symlink_to(e)
		for k, text in overrides.items():
			write_if_changed(dst_dir / k, text)

	prop_api = (OLE_SRC / "stg/props/propapi.cxx").read_text(errors="replace")
	prop_api = prop_api.replace("\nCreateOrOpenDocfileOnHandle(", "\nHRESULT CreateOrOpenDocfileOnHandle(")
	prop_api = prop_api.replace("\nCreateOrOpenStorageOnHandle(", "\nHRESULT CreateOrOpenStorageOnHandle(")

	prop_stm = (OLE_SRC / "stg/props/propstm.cxx").read_text(errors="replace")
	prop_stm = prop_stm.replace("psh1", "psh_1")

	stage_dir(OLE_SRC / "stg/h", PATCHED_DIR / "stg_h", {"dir.hxx": dir_h})
	stage_dir(OLE_SRC / "stg/props", PATCHED_DIR / "stg_props", {
		"utils.hxx": prop_utils,
		"propapi.cxx": prop_api,
		"propstm.cxx": prop_stm,
	})

	# Patched dcomrem headers & sources
	crossctx_h = (OLE_SRC / "com/dcomrem/crossctx.hxx").read_text(errors="replace")
	crossctx_h = crossctx_h.replace(
		"const IUnknown *&GetIdentity()     { return(_pServer); }",
		"const IUnknown *&GetIdentity()     { return((const IUnknown *&)_pServer); }",
	)
	write_if_changed(INC_DIR / "crossctx.hxx", crossctx_h)

	crossctx_c = (OLE_SRC / "com/dcomrem/crossctx.cxx").read_text(errors="replace")
	crossctx_c = crossctx_c.replace("CRpcCall rpcClient(pUnk,", "CRpcCall rpcClient((const IUnknown *&)pUnk,")
	crossctx_c = crossctx_c.replace("CRpcCall rpcCall (pUnk,", "CRpcCall rpcCall ((const IUnknown *&)pUnk,")
	crossctx_c = crossctx_c.replace("CRpcCall rpcServer(pUnk,", "CRpcCall rpcServer((const IUnknown *&)pUnk,")
	crossctx_c = crossctx_c.replace("    for (ULONG i=0; i<cIFaces; i++)", "    ULONG i;\n    for (i=0; i<cIFaces; i++)")

	callctrl_c = (OLE_SRC / "com/dcomrem/callctrl.cxx").read_text(errors="replace")
	callctrl_c = callctrl_c.replace("static dwSlowTimeFactor = 0;", "static DWORD dwSlowTimeFactor = 0;")

	channelb_c = (OLE_SRC / "com/dcomrem/channelb.cxx").read_text(errors="replace")
	channelb_c = channelb_c.replace(
		"_destObj.SetComVersion(_pOXIDEntry->GetComVersion());",
		"{ COMVERSION _cv = _pOXIDEntry->GetComVersion(); _destObj.SetComVersion(_cv); }",
	)

	events_c = (OLE_SRC / "com/dcomrem/events.cxx").read_text(errors="replace")
	events_c = events_c.replace("friend static void _CreateLoggerHelper", "friend void _CreateLoggerHelper")

	surract_c = (OLE_SRC / "com/dcomrem/surract.cxx").read_text(errors="replace")
	for cname in ["PING_INTERVAL", "TIMEOUT_SERVICES", "TIMEOUT_SPINLOCK"]:
		surract_c = surract_c.replace(f"static const {cname};", f"static const DWORD {cname};")
		surract_c = surract_c.replace(f"const CSurrogateProcessActivator::{cname}", f"const DWORD CSurrogateProcessActivator::{cname}")

	marshal_c = (OLE_SRC / "com/dcomrem/marshal.cxx").read_text(errors="replace")
	marshal_c = marshal_c.replace("for (ULONG i=0; i<nElms; i++)", "ULONG i;\n                for (i=0; i<nElms; i++)")

	remoteu_c = (OLE_SRC / "com/dcomrem/remoteu.cxx").read_text(errors="replace")
	remoteu_c = remoteu_c.replace("for (j=0; i+j<cOid && j<cAlloc; j++)", "ULONG j;\n            for (j=0; i+j<cOid && j<cAlloc; j++)")

	service_c = (OLE_SRC / "com/dcomrem/service.cxx").read_text(errors="replace")
	service_c = service_c.replace("for (i=0; i<j; i++)", "for (ULONG i=0; i<j; i++)")

	stage_dir(OLE_SRC / "com/dcomrem", PATCHED_DIR / "dcomrem", {
		"stdid.hxx": stdid_h,
		"crossctx.hxx": crossctx_h,
		"crossctx.cxx": crossctx_c,
		"callctrl.cxx": callctrl_c,
		"channelb.cxx": channelb_c,
		"events.cxx": events_c,
		"surract.cxx": surract_c,
		"marshal.cxx": marshal_c,
		"remoteu.cxx": remoteu_c,
		"service.cxx": service_c,
	})

	# Individual patched sources outside dcomrem
	def patch_one(rel: str, repls: list[tuple[str, str]]) -> Path:
		src = OLE_SRC / rel
		txt = src.read_text(errors="replace")
		for old, new in repls:
			txt = txt.replace(old, new)
		dst = PATCHED_DIR / "files" / rel
		write_if_changed(dst, txt)
		return dst

	patch_one("actprops/propifs.cxx", [
		("for (DWORD i=0; i < _cOpaqueData ; i++)", "DWORD i;\n        for (i=0; i < _cOpaqueData ; i++)"),
	])
	patch_one("actprops/actprops.cxx", [
		("inline void ActivationProperties::AddSerializableIfs(", "void ActivationProperties::AddSerializableIfs("),
	])
	patch_one("com/moniker2/ccompmon.cxx", [
		("m_fReduced = IsReduced(pmkFirst) && IsReduced(pmkRest);",
		 "extern INTERNAL_(BOOL) IsReduced(LPMONIKER pmk);\n    m_fReduced = IsReduced(pmkFirst) && IsReduced(pmkRest);"),
	])
	patch_one("com/class/cspytbl.cxx", [
		("for (ULONG j = 0; j < m_cEntries; j++)", "ULONG j;\n    for (j = 0; j < m_cEntries; j++)"),
	])
	patch_one("com/class/compobj.cxx", [
		('#include "../dcomrem/crossctx.hxx"', '#include <crossctx.hxx>'),
	])
	patch_one("com/rot/crot.cxx", [
		("for (ULONG i = 0; i < celt; i++)", "ULONG i;\n    for (i = 0; i < celt; i++)"),
	])
	patch_one("com/rot/access.cxx", [
		("extern PSID psidMySid;", "PSID psidMySid = NULL;"),
	])
	patch_one("com/rot/getif.cxx", [
		('extern "C" GetInterfaceFromWindowProp(', 'extern "C" HRESULT GetInterfaceFromWindowProp('),
		("for (int i = 0; i < MAX_PROPERTIES; i++)", "int i;\n    for (i = 0; i < MAX_PROPERTIES; i++)"),
	])
	patch_one("com/objact/dllhost.cxx", [
		("hr = CacheCreateThread( DLLHostThreadEntry, this );",
		 "extern DWORD _stdcall DLLHostThreadEntry(void *param);\n                    hr = CacheCreateThread( DLLHostThreadEntry, this );"),
	])
	actvator_h = (OLE_SRC / "com/objact/actvator.hxx").read_text(errors="replace")
	actvator_h = actvator_h.replace("STDMETHOD(GCOCallback)(", "HRESULT __stdcall GCOCallback(")
	actvator_h = actvator_h.replace("STDMETHOD(CCICallback)(", "HRESULT __stdcall CCICallback(")
	write_if_changed(INC_DIR / "actvator.hxx", actvator_h)

	patch_one("com/objact/actvator.cxx", [
		('#include "actvator.hxx"', '#include <actvator.hxx>'),
		("ppOutActProperties, GCOCallback);", "ppOutActProperties, &CProcessActivator::GCOCallback);"),
		("ppOutActProperties, CCICallback);", "ppOutActProperties, &CProcessActivator::CCICallback);"),
		("CHECK_HRESULT(hrx86)", "CHECK_HRESULT(hrtmp)"),
		("else if (SUCCEEDED(hrtmp)\n", "else if (SUCCEEDED(hrtmp))\n"),
		("else if (SUCCEEDED(hrtmp)\r\n", "else if (SUCCEEDED(hrtmp))\r\n"),
	])
	patch_one("com/objact/dllcache.cxx", [
		("for (k = 0; k < cCI; k++)", "for (ULONG k = 0; k < cCI; k++)"),
	])
	patch_one("com/catalog/catalog.cxx", [
		("static void * __cdecl operator new(size_t cbAlloc, size_t cbExtra)",
		 "inline void * __cdecl operator new(size_t cbAlloc, size_t cbExtra)"),
	])
	patch_one("com/catalog/services.cxx", [
		("defined(_AMD64_)", "defined(_AMD64_) || defined(_PPC_)"),
	])
	patch_one("oleprx32/proxy/pipes.cxx", [
		("PullStateFunc[1] = NbNaRgtRA1;", "PullStateFunc[1] = &CPipeProxy::NbNaRgtRA1;"),
		("PullStateFunc[2] = NbaRltRA2;", "PullStateFunc[2] = &CPipeProxy::NbaRltRA2;"),
		("PullStateFunc[3] = NbaRgtRA3;", "PullStateFunc[3] = &CPipeProxy::NbaRgtRA3;"),
		("PullStateFunc[4] = baRltB4;", "PullStateFunc[4] = &CPipeProxy::baRltB4;"),
		("PullStateFunc[5] = baRgtB5;", "PullStateFunc[5] = &CPipeProxy::baRgtB5;"),
		("PullStateFunc[6] = PullDone6;", "PullStateFunc[6] = &CPipeProxy::PullDone6;"),
		("PushStateFunc[1] = NbNf1;", "PushStateFunc[1] = &CPipeProxy::NbNf1;"),
		("PushStateFunc[2] = bfPgtF2;", "PushStateFunc[2] = &CPipeProxy::bfPgtF2;"),
		("PushStateFunc[3] = bfPltF3;", "PushStateFunc[3] = &CPipeProxy::bfPltF3;"),
		("PushStateFunc[4] = bPSz4;", "PushStateFunc[4] = &CPipeProxy::bPSz4;"),
		("PushStateFunc[5] = PushDone5;", "PushStateFunc[5] = &CPipeProxy::PushDone5;"),
	])
	patch_one("com/dde/client/cnct_tbl.cxx", [
		("for (DWORD i=0; i<m_cinfo; i++)", "DWORD i;\n    for (i=0; i<m_cinfo; i++)"),
	])
	patch_one("ole232/base/create.cpp", [
		("for (ULONG c=0; c<ulNumFetched; c++)", "ULONG c;\n      for (c=0; c<ulNumFetched; c++)"),
	])
	patch_one("stg/exp/lock.cxx", [
		("for (USHORT i = 0; i < CREADLOCKS; i++)", "USHORT i;\n        for (i = 0; i < CREADLOCKS; i++)"),
	])
	patch_one("stg/msf/dir.cxx", [
		("for (DIRINDEX ipds = ipdsStart; ipds < _cdsTable; ipds++)", "DIRINDEX ipds;\n        for (ipds = ipdsStart; ipds < _cdsTable; ipds++)"),
	])
	patch_one("stg/msf/dl.cxx", [
		("for (USHORT i = 0; i < CSECTPERBLOCK; i++)", "USHORT i;\n    for (i = 0; i < CSECTPERBLOCK; i++)"),
		("for (ULONG i = 0;\n", "ULONG i;\n        for (i = 0;\n"),
		("for (ULONG i = 0;\r\n", "ULONG i;\n        for (i = 0;\r\n"),
		("for (i = pdlNew->_ulSize; i < _ulSize; i++)", "for (ULONG i = pdlNew->_ulSize; i < _ulSize; i++)"),
		("for (i = pdlNew->_ulSize * CSECTPERBLOCK;", "for (ULONG i = pdlNew->_ulSize * CSECTPERBLOCK;"),
		("for (MAXINDEXTYPE i = 0; i < ulMaxSize; i++)", "MAXINDEXTYPE i;\n            for (i = 0; i < ulMaxSize; i++)"),
		("for (ULONG i = 0; i < cSect; i++)", "ULONG i;\n    for (i = 0; i < cSect; i++)"),
	])
	patch_one("stg/msf/difat.cxx", [
		("for (FSINDEX i = 0; i < _pmsParent->GetHeader()->GetDifLength(); i++)",
		 "FSINDEX i;\n    for (i = 0; i < _pmsParent->GetHeader()->GetDifLength(); i++)"),
		("for (i = 0; i < _pmsParent->GetHeader()->GetFatLength(); i++)",
		 "for (FSINDEX i = 0; i < _pmsParent->GetHeader()->GetFatLength(); i++)"),
	])

	# Forwarding headers for mixed-case includes on Linux
	fwd = INC_DIR / "fwd"
	fwd.mkdir(parents=True, exist_ok=True)
	mixed_hdrs = {
		"StdLib.h": "stdlib.h",
		"Windows.h": "windows.h",
		"TCHAR.H": "tchar.h",
		"SSMapStm.hxx": "ssmapstm.hxx",
		"ByteOrdr.hxx": "byteordr.hxx",
		"OleSpy.hxx": "olespy.hxx",
		"SpyClnt.hxx": "spyclnt.hxx",
		"Serializ.h": "serializ.h",
		"PropMshl.hxx": "propmshl.hxx",
		"CPropVar.hxx": "cpropvar.hxx",
		"CHResult.hxx": "chresult.hxx",
		"RWLock.hxx": "rwlock.hxx",
		"Cache.h": "cache.h",
		"ISLTrack.h": "isltrack.h",
		"CReg.h": "creg.h",
		"CStrings.h": "cstrings.h",
	}
	for mixed, lower in mixed_hdrs.items():
		write_if_changed(fwd / mixed, f"#include <{lower}>\n")

	# Extract SDK/OLE GUIDs into gen/ole_guids.c (selectany so overlapping IIDs deduplicate cleanly)
	guid_headers = [
		XP_ROOT / "public/sdk/inc/coguid.h",
		XP_ROOT / "public/sdk/inc/oleguid.h",
		XP_ROOT / "public/sdk/inc/olectl.h",
		XP_ROOT / "public/sdk/inc/comcat.h",
		XP_ROOT / "public/sdk/inc/objidl.h",
		XP_ROOT / "public/sdk/inc/oleidl.h",
		XP_ROOT / "public/sdk/inc/oaidl.h",
		XP_ROOT / "public/sdk/inc/ocidl.h",
		XP_ROOT / "public/sdk/inc/urlmon.h",
		XP_ROOT / "public/sdk/inc/callobj.h",
		XP_ROOT / "public/sdk/inc/propidl.h",
		XP_ROOT / "public/sdk/inc/shobjidl.h",
		XP_ROOT / "public/sdk/inc/ctxtcall.h",
		XP_ROOT / "public/sdk/inc/ole2.h",
		XP_ROOT / "public/internal/com/inc/privguid.h",
		XP_ROOT / "public/internal/com/inc/oleprv.h",
		XP_ROOT / "public/internal/com/inc/comsvcs.h",
		XP_ROOT / "public/internal/com/inc/mtx.h",
		XP_ROOT / "public/internal/shell/inc/shpriv.h",
		OLE_SRC / "ih/ole2com.h",
		OLE_SRC / "ih/privguid.h",
		OLE_SRC / "com/inc/ole2int.h",
		OLE_SRC / "com/dcomrem/stdid.hxx",
		OLE_SRC / "com/dcomrem/crossctx.hxx",
		OLE_SRC / "com/dcomrem/context.hxx",
		OLE_SRC / "com/catalog/catalog.h",
		OLE_SRC / "com/accctrl/acclsid.h",
		OLE_SRC / "stg/h/propstm.hxx",
		OLE_SRC / "stg/props/h/propapi.h",
		IDL_GEN_DIR / "activate.h",
		IDL_GEN_DIR / "privact.h",
		IDL_GEN_DIR / "contxt.h",
		IDL_GEN_DIR / "catalog.h",
		IDL_GEN_DIR / "partitions.h",
	]
	wanted_guids = {
		"CLSID_AddrControl", "CLSID_DCOMAccessControl", "CLSID_Picture_Dib",
		"CLSID_Picture_EnhMetafile", "CLSID_Picture_Metafile", "CLSID_StdMarshal",
		"CLSID_ThumbnailUpdater", "FMTID_PropertyBag", "FMTID_UserDefinedProperties",
		"GUID_DefaultAppPartition", "GUID_FinalizerCID", "GUID_NULL",
		"IID_IBindStatusCallback", "IID_ICallFrameEvents", "IID_ICallFrameWalker",
		"IID_ICallInterceptor", "IID_ICatInformation", "IID_ICatRegister",
		"IID_ICodeInstall", "IID_IContextCallback", "IID_ICreateErrorInfo",
		"IID_IDfReserved1", "IID_IDfReserved2", "IID_IDispatch",
		"IID_IEnterActivityWithNoLock", "IID_IEnumCATEGORYINFO", "IID_IEnumGUID",
		"IID_IEnumSTATPROPBAG", "IID_IErrorInfo", "IID_IInternalMoniker",
		"IID_IOlePresObj", "IID_IOpaqueDataInfo", "IID_IPropertyBag",
		"IID_IPropertyBagEx", "IID_IProxyManager", "IID_ISpecialSystemProperties",
		"IID_IStandardActivator", "IID_ISupportErrorInfo", "IID_IWindowForBindingUI",
	}
	found_guids: dict[str, tuple[int, int, int, list[int]]] = {}
	pat_midl = re.compile(r'MIDL_INTERFACE\(\s*"([0-9a-fA-F-]+)"\s*\)\s*(\w+)')
	pat_defguid = re.compile(r'DEFINE_GUID\(\s*(\w+)\s*,\s*([^)]+)\)')
	pat_oleguid = re.compile(r'DEFINE_OLEGUID\(\s*(\w+)\s*,\s*([^,]+)\s*,\s*([^,]+)\s*,\s*([^)]+)\)')
	pat_uuid = re.compile(r'__declspec\(\s*uuid\(\s*"([0-9a-fA-F-]+)"\s*\)\s*\)\s*(?:struct|class|interface)?\s*(\w+)')

	def parse_uuid_str(u: str) -> tuple[int, int, int, list[int]]:
		p = u.split("-")
		d1 = int(p[0], 16)
		d2 = int(p[1], 16)
		d3 = int(p[2], 16)
		d4 = [int(p[3][0:2], 16), int(p[3][2:4], 16)] + [int(p[4][i:i+2], 16) for i in range(0, 12, 2)]
		return (d1, d2, d3, d4)

	def parse_num(tok: str) -> int:
		t = tok.strip().rstrip("uUlL")
		return int(t, 0)

	# Scan listed headers plus all .h/.idl in public/sdk/inc and com/ole32
	scan_files: list[Path] = [p for p in guid_headers if p.exists()]
	for root in [XP_ROOT / "public/sdk/inc", XP_ROOT / "public/internal/com/inc", OLE_SRC]:
		if len(found_guids) < len(wanted_guids) and root.exists():
			for f in root.rglob("*.h"):
				scan_files.append(f)

	for hp in scan_files:
		if len(found_guids) >= len(wanted_guids):
			break
		try:
			txt = hp.read_text(errors="replace")
		except OSError:
			continue
		if not any(w in txt for w in (wanted_guids - found_guids.keys())):
			# Also check bare interface name for MIDL_INTERFACE
			if not any(w[4:] in txt for w in (wanted_guids - found_guids.keys()) if w.startswith("IID_")):
				continue
		for m in pat_midl.finditer(txt):
			nm = "IID_" + m.group(2)
			if nm in wanted_guids and nm not in found_guids:
				found_guids[nm] = parse_uuid_str(m.group(1))
		for m in pat_uuid.finditer(txt):
			for prefix in ("IID_", "CLSID_"):
				nm = prefix + m.group(2)
				if nm in wanted_guids and nm not in found_guids:
					found_guids[nm] = parse_uuid_str(m.group(1))
		for m in pat_defguid.finditer(txt):
			nm = m.group(1)
			if nm in wanted_guids and nm not in found_guids:
				parts = [x.strip() for x in m.group(2).split(",")]
				if len(parts) == 11:
					try:
						found_guids[nm] = (parse_num(parts[0]), parse_num(parts[1]), parse_num(parts[2]), [parse_num(x) for x in parts[3:]])
					except ValueError:
						pass
		for m in pat_oleguid.finditer(txt):
			nm = m.group(1)
			if nm in wanted_guids and nm not in found_guids:
				try:
					found_guids[nm] = (parse_num(m.group(2)), parse_num(m.group(3)), parse_num(m.group(4)), [0xC0, 0, 0, 0, 0, 0, 0, 0x46])
				except ValueError:
					pass

	# GUID_NULL is always all zeros
	found_guids.setdefault("GUID_NULL", (0, 0, 0, [0] * 8))

	# Extract any remaining GUIDs directly from XP's official i386 uuid.lib (pure 16-byte LE data!)
	missing_g = wanted_guids - found_guids.keys()
	if missing_g:
		import struct
		uuid_lib = XP_ROOT / "public/sdk/lib/i386/uuid.lib"
		data = uuid_lib.read_bytes()
		pos = 8
		want_syms = {f"_{g}": g for g in missing_g}
		want_syms.update({g: g for g in missing_g})
		while pos + 60 <= len(data) and missing_g:
			hdr = data[pos:pos+60]
			size = int(hdr[48:58].decode("ascii", "ignore").strip() or "0")
			mdata = data[pos+60:pos+60+size]
			pos += 60 + size + (size & 1)
			if len(mdata) < 20 or struct.unpack_from("<H", mdata, 0)[0] != 0x014C:
				continue
			nsects, _, sym_off, nsyms, opt_sz = struct.unpack_from("<HIIIH", mdata, 2)
			if sym_off == 0 or nsyms == 0:
				continue
			str_off = sym_off + nsyms * 18
			sect_off = 20 + opt_sz
			i = 0
			while i < nsyms:
				eoff = sym_off + i * 18
				raw_name = mdata[eoff:eoff+8]
				val, sec_num, _, sclass, naux = struct.unpack_from("<IhHBB", mdata, eoff + 8)
				i += 1 + naux
				if sec_num <= 0 or sclass != 2:
					continue
				if raw_name[:4] == b"\x00\x00\x00\x00":
					soff = struct.unpack_from("<I", raw_name, 4)[0]
					end = mdata.find(b"\x00", str_off + soff)
					sname = mdata[str_off+soff:end].decode("ascii", "ignore")
				else:
					sname = raw_name.rstrip(b"\x00").decode("ascii", "ignore")
				gname = want_syms.get(sname)
				if gname and gname not in found_guids:
					sh_off = sect_off + (sec_num - 1) * 40
					raw_ptr = struct.unpack_from("<I", mdata, sh_off + 20)[0]
					gbytes = mdata[raw_ptr + val:raw_ptr + val + 16]
					if len(gbytes) == 16:
						d1, d2, d3 = struct.unpack_from("<IHH", gbytes, 0)
						found_guids[gname] = (d1, d2, d3, list(gbytes[8:16]))
						missing_g.discard(gname)

	missing_g = sorted(wanted_guids - found_guids.keys())
	if missing_g:
		print(f"[warn] missing GUIDs: {missing_g}")

	glines = ["#include <guiddef.h>", ""]
	for nm in sorted(found_guids):
		d1, d2, d3, d4 = found_guids[nm]
		b = ", ".join(f"0x{x:02x}" for x in d4)
		glines.append(f"__declspec(selectany) extern const GUID {nm} = {{ 0x{d1:08x}, 0x{d2:04x}, 0x{d3:04x}, {{ {b} }} }};")
	write_if_changed(GEN_LOCAL_DIR / "ole_guids.c", "\n".join(glines) + "\n")

	return pub_def


def build(clean: bool, jobs: int) -> None:
	if clean:
		for p in [OBJ_DIR, GEN_LOCAL_DIR, PATCHED_DIR, INC_DIR]:
			if p.exists():
				shutil.rmtree(p)

	generate_idls()
	def_file = stage_overlays()
	OBJ_DIR.mkdir(parents=True, exist_ok=True)

	base_inc = [
		f"-I{INC_DIR}",
		f"-I{INC_DIR / 'fwd'}",
		f"-I{PATCHED_DIR / 'idl'}",
		f"-I{IDL_GEN_DIR}",
		f"-I{OLE_SRC / 'ih'}",
		f"-I{OLE_SRC / 'common'}",
		f"-I{OLE_SRC / 'common/daytona'}",
		f"-I{OLE_SRC / 'cs/inc'}",
		f"-I{OLE_SRC / 'com/inc'}",
		f"-I{PATCHED_DIR / 'dcomrem'}",
		f"-I{OLE_SRC / 'com/dcomrem'}",
		f"-I{OLE_SRC / 'com/objact'}",
		f"-I{OLE_SRC / 'com/rot'}",
		f"-I{OLE_SRC / 'com/class'}",
		f"-I{OLE_SRC / 'com/coll'}",
		f"-I{OLE_SRC / 'com/catalog'}",
		f"-I{OLE_SRC / 'com/moniker2'}",
		f"-I{OLE_SRC / 'com/accctrl'}",
		f"-I{OLE_SRC / 'com/dde/client'}",
		f"-I{OLE_SRC / 'com/dde/server'}",
		f"-I{OLE_SRC / 'actprops'}",
		f"-I{OLE_SRC / 'oleprx32/proxy'}",
		f"-I{OLE_SRC / 'ole232/inc'}",
		f"-I{OLE_SRC / 'ole232/stdimpl'}",
		f"-I{OLE_SRC / 'ole232/cache'}",
		f"-I{OLE_SRC / 'ole232/base'}",
		f"-I{OLE_SRC / 'ole232/clipbrd'}",
		f"-I{OLE_SRC / 'ole232/drag'}",
		f"-I{OLE_SRC / 'ole232/util'}",
		f"-I{PATCHED_DIR / 'stg_h'}",
		f"-I{OLE_SRC / 'stg/h'}",
		f"-I{OLE_SRC / 'stg/common'}",
		f"-I{OLE_SRC / 'stg/exp'}",
		f"-I{OLE_SRC / 'stg/docfile'}",
		f"-I{OLE_SRC / 'stg/msf'}",
		f"-I{PATCHED_DIR / 'stg_props'}",
		f"-I{OLE_SRC / 'stg/props'}",
		f"-I{OLE_SRC / 'stg/props/h'}",
		f"-I{OLE_SRC / 'stg/async/docfile'}",
		f"-I{OLE_SRC / 'comcat/src'}",
		f"-I{OLE_SRC / 'idl/public'}",
		f"-I{OLE_SRC / 'idl/private'}",
		f"-I{OLE_SRC / 'idl/internal'}",
		f"-I{XP_ROOT / 'com/inc'}",
		f"-I{XP_ROOT / 'com/inc/ndrshared'}",
		f"-I{MSVCRT_GEN_INC}",
		f"-I{CRT_INC_DIR}",
		f"-I{GEN_DIR / 'inc'}",
		f"-I{XP_ROOT / 'public/internal/com/inc'}",
		f"-I{XP_ROOT / 'public/internal/base/inc'}",
		f"-I{XP_ROOT / 'public/internal/net/inc'}",
		f"-I{XP_ROOT / 'public/internal/ds/inc'}",
		f"-I{XP_ROOT / 'public/internal/windows/inc'}",
		f"-I{XP_ROOT / 'public/internal/termsrv/inc'}",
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
	prx_c_flags = [f"-I{OLE_SRC / 'oleprx32/proxy'}", f"-I{OLE_SRC / 'oleprx32/proxy/daytona'}"] + c_flags + ["-DENTRY_PREFIX=Prx", "-DPROXY_CLSID=CLSID_PSOlePrx32", "-DREGISTER_PROXY_DLL"]
	prx_cxx_flags = [f"-I{OLE_SRC / 'oleprx32/proxy'}", f"-I{OLE_SRC / 'oleprx32/proxy/daytona'}"] + cxx_flags + ["-DENTRY_PREFIX=Prx", "-DPROXY_CLSID=CLSID_PSOlePrx32", "-DREGISTER_PROXY_DLL"]
	stg_c_flags = [f"-I{INC_DIR}", f"-I{INC_DIR / 'fwd'}", f"-I{PATCHED_DIR / 'stg_h'}", f"-I{OLE_SRC / 'stg/h'}", f"-I{OLE_SRC / 'stg/common'}", f"-I{PATCHED_DIR / 'stg_props'}", f"-I{OLE_SRC / 'stg/props/h'}", f"-I{OLE_SRC / 'stg/exp'}"] + c_flags
	stg_cxx_flags = [f"-I{INC_DIR}", f"-I{INC_DIR / 'fwd'}", f"-I{PATCHED_DIR / 'stg_h'}", f"-I{OLE_SRC / 'stg/h'}", f"-I{OLE_SRC / 'stg/common'}", f"-I{PATCHED_DIR / 'stg_props'}", f"-I{OLE_SRC / 'stg/props/h'}", f"-I{OLE_SRC / 'stg/exp'}"] + cxx_flags

	rc_flags = [
		"/c", "1252",
		"/DWINNT=1",
		"/D_M_PPC",
		"/D_PPC_=1",
		"/DWIN32=100",
		f"/I{OLE_SRC / 'dll'}",
		f"/I{OLE_SRC / 'ole232/inc'}",
		f"/I{OLE_SRC / 'ih'}",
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
		f"prxcflags = {qflags(prx_c_flags)}",
		f"prxcxxflags = {qflags(prx_cxx_flags)}",
		f"stgcflags = {qflags(stg_c_flags)}",
		f"stgcxxflags = {qflags(stg_cxx_flags)}",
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
		"rule prxc",
		"  command = $cc $prxcflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = PRXC $out",
		"rule prxcxx",
		"  command = $cxx $prxcxxflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = PRXCXX $out",
		"rule stgc",
		"  command = $cc $stgcflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = STGC $out",
		"rule stgcxx",
		"  command = $cxx $stgcxxflags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = STGCXX $out",
		"rule rc",
		"  command = $rc $rcflags /fo $out $in",
		"  description = RC $out",
		"",
	]

	skip_files = {"objex_s.c", "remact_s.c", "lclor_s.c"}
	objs: list[Path] = []
	for sub_rel, tag in SUBLIBS:
		srcs = parse_sources_list(sub_rel)
		sub_dir = OLE_SRC / sub_rel
		extra_inc = f"-I{sub_dir.parent} -I{sub_dir}"
		if tag == "wx86grpa":
			extra_inc += " -DWX86OLE"
		for src in srcs:
			if src.name.lower() in skip_files:
				continue
			actual = src
			if src.parent == IDL_GEN_DIR and (PATCHED_DIR / "idl" / src.name).exists():
				actual = PATCHED_DIR / "idl" / src.name
			elif src.parent == OLE_SRC / "com/dcomrem":
				actual = PATCHED_DIR / "dcomrem" / src.name
			elif src.parent == OLE_SRC / "stg/props":
				actual = PATCHED_DIR / "stg_props" / src.name
			else:
				try:
					rel_p = src.relative_to(OLE_SRC)
					cand_p = PATCHED_DIR / "files" / rel_p
					if cand_p.exists():
						actual = cand_p
				except ValueError:
					pass
			is_c = actual.suffix.lower() == ".c"
			if tag == "oleprx32":
				rule = "prxc" if is_c else "prxcxx"
			elif sub_rel.startswith("stg/"):
				rule = "stgc" if is_c else "stgcxx"
			else:
				rule = "cc" if is_c else "cxx"
			obj = OBJ_DIR / f"{tag}_{actual.stem.lower()}.obj"
			objs.append(obj)
			ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(actual))}")
			ninja.append(f"  extra = {extra_inc}")

	# Extra common files skipped by conditional blocks in sources.inc
	extra_units = [
		(OLE_SRC / "common/rwlock.cxx", "cmole32_rwlock", "cxx", f"-I{OLE_SRC / 'common'}"),
		(OLE_SRC / "common/cruntime/xtow.c", "cmole32_xtow", "cc", f"-I{OLE_SRC / 'common/cruntime'}"),
		(GEN_LOCAL_DIR / "ole_guids.c", "gen_ole_guids", "cc", ""),
		(STUBS_DIR / "txf_stubs.c", "stub_txf", "cc", ""),
		(STUBS_DIR / "new_array.cpp", "stub_new_array", "cxx", ""),
	]
	for src_p, name_tag, rule, xtra in extra_units:
		obj = OBJ_DIR / f"{name_tag}.obj"
		objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src_p))}")
		ninja.append(f"  extra = {xtra}")

	res_file = OBJ_DIR / "ole32.res"
	ninja.append(f"build {esc(str(res_file))}: rc {esc(str(OLE_SRC / 'dll/ole2w32.rc'))}")

	ninja_path = OLE_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	print(f"[gen] {len(objs)} object targets in build.ninja")

	cmd = ["ninja", "-f", str(ninja_path), "-k", "0"]
	if jobs:
		cmd.extend(["-j", str(jobs)])
	r = subprocess.run(cmd)
	if r.returncode != 0:
		raise SystemExit(r.returncode)

	link_cmd = [
		str(LLD_LINK),
		"/nologo",
		"/machine:powerpc",
		"/dll",
		"/nodefaultlib",
		"/opt:ref",
		"/errorlimit:0",
		"/base:0x76800000",
		"/entry:_DllMainCRTStartup",
		f"/def:{def_file}",
		f"/out:{OUT_DLL}",
		f"/implib:{OUT_IMP}",
		*[str(o) for o in objs],
		str(res_file),
		str(LIB_DIR / "rpcrt4.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
		str(LIB_DIR / "msvcrt.lib"),
	]
	print("[link] ole32.dll")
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
