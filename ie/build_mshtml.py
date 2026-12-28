#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for Windows XP SP1 PowerPC mshtml.dll (Trident)."""

from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

from ie_common import (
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
	preprocess_def,
	qflags,
	resolve_ci,
	stage_ci_headers,
	standard_sdk_includes,
	verify_imports,
	win_path,
	write_if_changed,
)

MOD_DIR = IE_DIR / "mshtml"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = MOD_DIR / "inc"
PATCHED_DIR = MOD_DIR / "patched"
STUBS_DIR = MOD_DIR / "stubs"

MSHTML_ROOT = XP_ROOT / "inetcore/mshtml"
MSHTML_SRC = MSHTML_ROOT / "src"
BTOOLS_BIN = MSHTML_ROOT / "btools/bin/i386"

CORE_PDLS = ["types.pdl"]
SITE_PDLS = [
	"style.pdl", "rendstyl.pdl", "curstyle.pdl", "filter.pdl", "omrect.pdl",
	"dom.pdl", "domcoll.pdl", "element.pdl", "elementp.pdl", "htc.pdl",
	"urncoll.pdl", "generic.pdl", "rulescol.pdl", "pagescol.pdl", "sheet.pdl",
	"sheetcol.pdl", "link.pdl", "range.pdl", "eform.pdl", "csite.pdl",
	"textelem.pdl", "txtedit.pdl", "siterang.pdl", "img.pdl", "body.pdl",
	"font.pdl", "anchor.pdl", "label.pdl", "list.pdl", "ulist.pdl",
	"olist.pdl", "li.pdl", "block.pdl", "div.pdl", "dd.pdl", "dt.pdl",
	"br.pdl", "dlist.pdl", "hr.pdl", "para.pdl", "collect.pdl", "header.pdl",
	"select.pdl", "selecobj.pdl", "option.pdl", "inputtxt.pdl", "textarea.pdl",
	"inputbtn.pdl", "marquee.pdl", "hedelems.pdl", "basefont.pdl", "unknown.pdl",
	"history.pdl", "bmkcoll.pdl", "eventobj.pdl", "window.pdl", "document.pdl",
	"markup.pdl", "scrptlet.pdl", "pluginst.pdl", "map.pdl", "area.pdl",
	"caption.pdl", "comment.pdl", "phrase.pdl", "table.pdl", "script.pdl",
	"noshow.pdl", "olesite.pdl", "object.pdl", "frmsite.pdl", "frame.pdl",
	"iframe.pdl", "e1d.pdl", "espan.pdl", "frameset.pdl", "bgsound.pdl",
	"optshold.pdl", "estyle.pdl", "fontface.pdl", "mshtmext.pdl", "peerxtag.pdl",
	"painter.pdl", "treeiter.pdl", "complus.pdl", "print.pdl", "privacy.pdl",
]
OTHER_PDLS = ["htmldlg.pdl", "htmlpop.pdl", "htmlapp.pdl"]
EXTRA_BUILT_PDLS = ["internal.pdl", "behavior.pdl"]
BASE_INC_PDLS = ["basecoll.pdl", "baseDOM.pdl", "baseDB.pdl"]

BUILT_PDLS = CORE_PDLS + SITE_PDLS + OTHER_PDLS + EXTRA_BUILT_PDLS
APPENDED_IDL_PDLS = CORE_PDLS + SITE_PDLS + OTHER_PDLS

MSHTML_DEFINES = [
	"-DTREE_SYNC", "-DNDHACKS", "-DACCURATEZOOM", "-DADORNERS",
	"-DFOCUS_ADORNER", "-DMULTI_LAYOUT", "-DNO_DEBUG_HOOK",
	"-D_WCTYPE_INLINE_DEFINED", "-DNASHVILLE", "-DSTRICT",
	"-DUNICODE", "-D_UNICODE", "-DOLEDBVER=0x0200",
	"-D_USRDLL", "-DFORMSMODE=0",
]

# Component library subdirectories linked by src/f3/dll/sources (release build, no DLOAD1)
COMPONENT_DIRS: list[tuple[str, str]] = [
	("dll", "f3/dll"),
	("trirt", "f3/trirt"),
	("coremisc", "core/misc"),
	("wrappers", "core/wrappers"),
	("cdutil", "core/cdutil"),
	("cdbase", "core/cdbase"),
	("dlc", "core/dlc"),
	("othermisc", "other/misc"),
	("htmldlg", "other/htmldlg"),
	("htmlapp", "other/htmlapp"),
	("moniker", "other/moniker"),
	("proppage", "other/proppage"),
	("dl", "dlay/dl"),
	("nile2std", "dlay/nile2std"),
	("sitemisc", "site/misc"),
	("style", "site/style"),
	("sitebase", "site/base"),
	("table", "site/table"),
	("layout", "site/layout"),
	("display", "site/display"),
	("print", "site/print"),
	("text", "site/text"),
	("siteutil", "site/util"),
	("view", "site/view"),
	("builtin", "site/builtin"),
	("download", "site/download/lib"),
	("jpglib", "site/download/jpglib6a"),
	("ole", "site/ole"),
	("miscelem", "site/miscelem"),
	("miscsite", "site/miscsite"),
	("dbind", "site/dbind"),
	("encode", "site/encode"),
	("acc", "site/acc"),
	("intlcore", "intl/intlcore"),
	("fontlinkcore", "intl/fontlinkcore"),
]


def _wine_env() -> dict[str, str]:
	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86") + ";" + win_path(BTOOLS_BIN)
	return env


def _find_pdl(name: str) -> Path:
	for d in (MSHTML_SRC / "site/types", MSHTML_SRC / "other/htmldlg", MSHTML_SRC / "core/types"):
		p = resolve_ci(d, name)
		if p is not None:
			return p
	raise FileNotFoundError(f"Cannot locate PDL: {name}")


def generate_types() -> None:
	GEN_DIR.mkdir(parents=True, exist_ok=True)
	marker = GEN_DIR / ".types_done"
	if marker.exists():
		return

	env = _wine_env()

	for src, dst_name in [
		(MSHTML_ROOT / "external/inc/f3ctx.h", "f3ctx.h"),
		(MSHTML_SRC / "core/include/coredisp.h", "coredisp.h"),
	]:
		shutil.copy2(src, GEN_DIR / dst_name)

	for pdl in BUILT_PDLS + BASE_INC_PDLS:
		src = _find_pdl(pdl)
		shutil.copy2(src, GEN_DIR / pdl)

	fs_dat = GEN_DIR / "funcsig.dat"
	if fs_dat.exists():
		fs_dat.unlink()

	pp_flags = [
		str(CLANG), "-E", "-P", "-x", "c",
		"-D_M_PPC", "-D_PPC_=1", "-DPPC=1", "-DWIN32=100", "-D_WIN32=1", "-DWINNT=1",
		"-DMIDL_COMPILER", "-D__MKTYPLIB__", "-DIID_IHTMLDocument=IID_IFoobar",
		*MSHTML_DEFINES,
		f"-I{GEN_DIR}",
		f"-I{MSHTML_SRC / 'core/include'}",
		f"-I{MSHTML_SRC / 'dlay/include'}",
		f"-I{MSHTML_SRC / 'core/types'}",
		f"-I{MSHTML_SRC / 'ctrl/types'}",
		f"-I{MSHTML_SRC / 'site/types'}",
		f"-I{MSHTML_SRC / 'f3/include'}",
		f"-I{XP_ROOT / 'public/internal/inetcore/inc'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
	]

	print(f"[pdl] running pdlparse on {len(BUILT_PDLS)} .pdl files...")
	for pdl in BUILT_PDLS:
		stem = Path(pdl).stem
		pdl_path = GEN_DIR / pdl
		pp = subprocess.run([*pp_flags, str(pdl_path)], capture_output=True, check=True)
		pp_bytes = pp.stdout.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n")
		cmd = [
			"wine", str(BTOOLS_BIN / "pdlparse.exe"),
			"-",
			win_path(GEN_DIR / stem),
			pdl,
			win_path(GEN_DIR),
		]
		r = subprocess.run(cmd, input=pp_bytes, cwd=GEN_DIR, env=env, capture_output=True)
		if r.returncode != 0:
			sys.stderr.write(r.stdout.decode(errors="replace") + "\n" + r.stderr.decode(errors="replace") + "\n")
			raise SystemExit(f"pdlparse failed on {pdl}")

	print("[pdl] generating funcsig.cxx / funcsig.hxx...")
	r = subprocess.run(
		["wine", str(BTOOLS_BIN / "pdlparse.exe"), "/G", "i386", win_path(GEN_DIR)],
		cwd=GEN_DIR, env=env, capture_output=True, text=True,
	)
	if r.returncode != 0:
		sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
		raise SystemExit("pdlparse /G failed")

	for asc in ("entity.asc", "tags.asc"):
		src = MSHTML_SRC / "site/types" / asc
		asc_pp = GEN_DIR / asc
		pp = subprocess.run([*pp_flags, str(src)], capture_output=True, check=True)
		asc_pp.write_bytes(pp.stdout.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n"))
		out_h = GEN_DIR / f"{Path(asc).stem}.h"
		r = subprocess.run(
			["wine", str(BTOOLS_BIN / "ascparse.exe"), win_path(asc_pp), win_path(out_h)],
			cwd=GEN_DIR, env=env, capture_output=True, text=True,
		)
		if r.returncode != 0:
			sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
			raise SystemExit(f"ascparse failed on {asc}")

	nf_src = MSHTML_SRC / "site/types/notifytype.nf"
	nf_pp = GEN_DIR / "notifytype.nf"
	pp = subprocess.run([*pp_flags, str(nf_src)], capture_output=True, check=True)
	nf_pp.write_bytes(pp.stdout.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n"))
	r = subprocess.run(
		["wine", str(BTOOLS_BIN / "nfparse.exe"), win_path(nf_pp), win_path(GEN_DIR / "notifytype.h")],
		cwd=GEN_DIR, env=env, capture_output=True, text=True,
	)
	if r.returncode != 0:
		sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
		raise SystemExit("nfparse failed on notifytype.nf")

	did_parts = [GEN_DIR / "coredisp.h"] + [GEN_DIR / f"{Path(p).stem}.dsp" for p in BUILT_PDLS]
	with (GEN_DIR / "mshtmdid.h").open("wb") as fout:
		fout.write(b"\r\n")
		for p in did_parts:
			fout.write(p.read_bytes())

	types_dir = MSHTML_ROOT / "types"
	with (GEN_DIR / "mshtmtmp.idl").open("wb") as fout:
		fout.write(b"\r\n")
		fout.write((types_dir / "mshtmpre.idl").read_bytes())
		for p in APPENDED_IDL_PDLS:
			fout.write((GEN_DIR / f"{Path(p).stem}.idl").read_bytes())
		fout.write((types_dir / "mshtmpst.idl").read_bytes())
		fout.write(b"\r\n")

	with (GEN_DIR / "mshtml.idl").open("wb") as fout:
		fout.write(b"\r\n")
		fout.write((GEN_DIR / "mshtmtmp.idl").read_bytes())
		fout.write((GEN_DIR / "behavior.idl").read_bytes())
		fout.write(b" }\r\n\r\n")

	with (GEN_DIR / "interned.idl").open("wb") as fout:
		fout.write(b"\r\n")
		fout.write((types_dir / "interpre.idl").read_bytes())
		fout.write((GEN_DIR / "internal.idl").read_bytes())
		fout.write((types_dir / "interpst.idl").read_bytes())
		fout.write(b"\r\n")

	midl_base = [
		"wine", str(XP_ROOT / "tools/x86/midl.exe"),
		"/env", "win32", "/Oicf", "/Zp8", "/oldnames", "/char", "unsigned",
		"/ms_ext", "/c_ext", "/DMIDL_PASS", "/DWIN32=300", "/D_M_PPC", "/D_PPC_=1",
		"/DMIDL_COMPILER", "/D__MKTYPLIB__", "/DIID_IHTMLDocument=IID_IFoobar",
		"/I", win_path(GEN_DIR),
		"/I", win_path(MSHTML_SRC / "core/include"),
		"/I", win_path(MSHTML_SRC / "dlay/include"),
		"/I", win_path(MSHTML_SRC / "core/types"),
		"/I", win_path(MSHTML_SRC / "site/types"),
		"/I", win_path(MSHTML_SRC / "f3/include"),
		"/I", win_path(XP_ROOT / "public/internal/inetcore/inc"),
		"/I", win_path(XP_ROOT / "public/sdk/inc"),
	]
	for idl_path, stem, extra in [
		(GEN_DIR / "mshtml.idl", "mshtml", ["/tlb", win_path(GEN_DIR / "mshtml.tlb")]),
		(GEN_DIR / "interned.idl", "interned", []),
		(MSHTML_SRC / "intl/idl/fontlink.idl", "fontlink", []),
	]:
		print(f"[midl] {idl_path.name}")
		r = subprocess.run(
			[
				*midl_base,
				"/header", win_path(GEN_DIR / f"{stem}.h"),
				"/iid", win_path(GEN_DIR / f"{stem}_i.c"),
				"/proxy", "nul",
				"/dlldata", "nul",
				*extra,
				win_path(idl_path),
			],
			cwd=GEN_DIR, env=env, capture_output=True, text=True,
		)
		if r.returncode != 0:
			sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
			raise SystemExit(f"midl failed for {idl_path.name}")

	sreg = MSHTML_SRC / "f3/rsrc/selfreg.inx"
	if sreg.exists():
		write_if_changed(GEN_DIR / "selfreg_mshtml.inf", sreg.read_text(errors="replace"))

	marker.write_text("ok\n")
	print(f"[ok] generated all mshtml types/PDLs/IDLs in {GEN_DIR}")


def parse_mshtml_sources(src_file: Path, base_dir: Path) -> list[Path]:
	lines = src_file.read_text(errors="replace").splitlines()
	skip_stack: list[bool] = []
	in_sources = False
	resolved: list[Path] = []
	seen: set[str] = set()

	active_flags = {
		"TREE_SYNC", "NDHACKS", "ACCURATEZOOM", "ADORNERS",
		"FOCUS_ADORNER", "MULTI_LAYOUT", "NO_DEBUG_HOOK",
	}

	def eval_if(cond: str) -> bool:
		cu = cond.strip().upper()
		if cu == "0":
			return True  # skip
		if cu == "1":
			return False
		if any(k in cu for k in [
			"$(386)", "$(WIN64)", "$(IA64)", "$(AMD64)", "$(ALPHA)",
			"TARGET_WIN95", "WIN95", "FREEBUILD)==0", 'FREEBUILD" == "0"',
			"!$(FREEBUILD)", "DLOAD1", "USE_DEBUGLIB", "UNIX", "CICERO",
			"EDIT_BEHAVIOR", "FOCUS_BEHAVIOR", "VIEW_SERVICES", "MULTI_FORMAT",
			"IE6_WYSIWYG_OM", "VSTUDIO7EDIT", "HTML_LAYOUT", "MARKCODE",
			"PERFMETER", "PERFTAGS", "PRODUCT_PROF",
		]):
			if cu.startswith("!") and not cu.startswith("!$(FREEBUILD)"):
				return False
			return True
		return False

	for line in lines:
		s = line.strip()
		if s.startswith("#"):
			continue
		su = s.upper()
		if su.startswith("!IFDEF "):
			sym = su[7:].strip()
			skip_stack.append(sym not in active_flags)
			in_sources = False
			continue
		if su.startswith("!IFNDEF "):
			sym = su[8:].strip()
			skip_stack.append(sym in active_flags)
			in_sources = False
			continue
		if su.startswith("!IF "):
			skip_stack.append(eval_if(su[4:]))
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
			m = re.match(r"^(?:I386_|PPC_|)?SOURCES\s*=\s*(.*)$", s, re.IGNORECASE)
			if not m:
				continue
			if su.startswith("I386_") or su.startswith("IA64_") or su.startswith("AMD64_"):
				continue
			rest = m.group(1).strip()
			in_sources = rest.endswith("\\")
			rest = rest.rstrip("\\").strip()
		else:
			in_sources = s.endswith("\\")
			rest = s.rstrip("\\").strip()
		for tok in rest.split():
			if tok.startswith("$") or tok.lower().endswith((".rc", ".mc", ".idl", ".asm", ".s")):
				continue
			if tok.lower() in ("dllmap.c",):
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


def write_ppc_tearoff_asm() -> Path:
	lines = [
		"\t.text",
		"# PowerPC Windows NT ABI tear-off COM thunks for mshtml.dll",
		"# Saves TEAROFF_THUNK* in thread-local TEB slot (r13 + g_dwTearoffTlsOffset).",
		"",
		"\t.globl\t_GetTearoff",
		"\t.section\t.rdata,\"dr\"",
		"\t.p2align\t2, 0x0",
		"_GetTearoff:",
		"\t.long\t.._GetTearoff",
		"\t.long\t.toc",
		"\t.text",
		"\t.globl\t.._GetTearoff",
		"\t.def\t.._GetTearoff; .scl 2; .type 32; .endef",
		"\t.p2align\t2",
		".._GetTearoff:",
		"\tlwz\t11, g_dwTearoffTlsOffset@toc(2)",
		"\tlwz\t11, 0(11)",
		"\tlwzx\t3, 13, 11",
		"\tblr",
		"",
		"\t.p2align\t2",
		"..TearoffDispatchCompare:",
		"\tlwz\t11, g_dwTearoffTlsOffset@toc(2)",
		"\tlwz\t11, 0(11)",
		"\tstwx\t3, 13, 11",
		"\tstw\t12, 32(3)",
		"\tli\t0, 1",
		"\tslw\t0, 0, 12",
		"\tlwz\t11, 28(3)",
		"\tand.\t0, 11, 0",
		"\taddi\t11, 3, 12",
		"\tbeq\t1f",
		"\taddi\t11, 3, 20",
		"1:",
		"\tlwz\t3, 0(11)",
		"\tlwz\t11, 4(11)",
		"\tslwi\t12, 12, 2",
		"\tlwzx\t12, 11, 12",
		"\tlwz\t0, 0(12)",
		"\tlwz\t2, 4(12)",
		"\tmtctr\t0",
		"\tbctr",
		"",
		"\t.p2align\t2",
		"..TearoffDispatchSimple:",
		"\tlwz\t11, g_dwTearoffTlsOffset@toc(2)",
		"\tlwz\t11, 0(11)",
		"\tstwx\t3, 13, 11",
		"\tstw\t12, 32(3)",
		"\tlwz\t11, 16(3)",
		"\tlwz\t3, 12(3)",
		"\tslwi\t12, 12, 2",
		"\tlwzx\t12, 11, 12",
		"\tlwz\t0, 0(12)",
		"\tlwz\t2, 4(12)",
		"\tmtctr\t0",
		"\tbctr",
		"",
	]
	for n in range(3, 200):
		target = "..TearoffDispatchCompare" if n <= 15 else "..TearoffDispatchSimple"
		lines.extend([
			f"\t.globl\tTearoffThunk{n}",
			"\t.section\t.rdata,\"dr\"",
			"\t.p2align\t2, 0x0",
			f"TearoffThunk{n}:",
			f"\t.long\t..TearoffThunk{n}",
			"\t.long\t.toc",
			"\t.text",
			f"\t.globl\t..TearoffThunk{n}",
			f"\t.def\t..TearoffThunk{n}; .scl 2; .type 32; .endef",
			"\t.p2align\t2",
			f"..TearoffThunk{n}:",
			f"\tli\t12, {n}",
			f"\tb\t{target}",
		])
	asm_path = MOD_DIR / "ppc_tearoff.s"
	write_if_changed(asm_path, "\n".join(lines) + "\n")
	return asm_path


def write_vfs_overlay(mappings: list[tuple[Path, Path]]) -> Path:
	import json
	# Group files by parent directory for Clang's JSON/YAML VFS overlay format
	by_dir: dict[str, list[dict[str, str]]] = {}
	for virt, real in mappings:
		d = str(virt.parent)
		by_dir.setdefault(d, []).append({
			"name": virt.name,
			"type": "file",
			"external-contents": str(real.resolve()),
		})
	overlay = {
		"version": 0,
		"case-sensitive": False,
		"roots": [
			{"name": d, "type": "directory", "contents": entries}
			for d, entries in sorted(by_dir.items())
		],
	}
	vfs_path = MOD_DIR / "vfs_overlay.json"
	write_if_changed(vfs_path, json.dumps(overlay, indent=2) + "\n")
	return vfs_path


def stage_patches() -> tuple[dict[str, Path], Path]:
	INC_DIR.mkdir(parents=True, exist_ok=True)
	PATCHED_DIR.mkdir(parents=True, exist_ok=True)
	STUBS_DIR.mkdir(parents=True, exist_ok=True)

	# Rewrite Wine Z:\...\gen\foo.h paths and qualify &PROPERTYDESC::Handle* in generated .hdl files
	z_prefix = win_path(GEN_DIR) + "\\"
	pdesc_re = re.compile(r"(?<!&)PROPERTYDESC::(Handle\w+)")
	for f in GEN_DIR.iterdir():
		if f.is_file() and f.suffix.lower() in (".hdl", ".h", ".cxx", ".hxx"):
			txt = f.read_text(errors="replace")
			new_txt = txt.replace(z_prefix, "")
			if f.suffix.lower() == ".hdl":
				new_txt = pdesc_re.sub(r"&PROPERTYDESC::\1", new_txt)
			if new_txt != txt:
				f.write_text(new_txt)

	vfs_map: list[tuple[Path, Path]] = []

	def vfs_patch(rel: str, dst_name: str, reps: list[tuple[str, str]], prefix: str = "") -> None:
		orig = (MSHTML_SRC / rel).resolve()
		txt = orig.read_text(errors="replace")
		for old, new in reps:
			if old not in txt:
				raise RuntimeError(f"VFS patch pattern not found in {rel}: {old!r}")
			txt = txt.replace(old, new)
		dst = INC_DIR / dst_name
		write_if_changed(dst, prefix + txt)
		vfs_map.append((orig, dst))

	vfs_patch("core/include/tearoff.hxx", "tearoff.hxx", [
		("#if defined(_M_AMD64) || defined(_M_IA64)",
		 "#if defined(_M_AMD64) || defined(_M_IA64) || defined(_M_PPC)"),
		("#elif defined(_M_AMD64) || defined(_M_IA64) || defined(UNIX)",
		 "#elif defined(_M_AMD64) || defined(_M_IA64) || defined(_M_PPC) || defined(UNIX)"),
	])
	vfs_patch("core/include/wintoff.hxx", "wintoff.hxx", [
		("#if defined(_M_AMD64) || defined(_M_IA64)",
		 "#if defined(_M_AMD64) || defined(_M_IA64) || defined(_M_PPC)"),
		("#elif !defined(UNIX) && (defined(_M_AMD64) || defined(_M_IA64))",
		 "#elif !defined(UNIX) && (defined(_M_AMD64) || defined(_M_IA64) || defined(_M_PPC))"),
		("TEAROFF_METHOD (klass::subklass, klass::subklass::QueryInterface, klass::subklass::queryinterface, (REFIID, void **))\\\n"
		 "    TEAROFF_METHOD_(klass::subklass, klass::subklass::AddRef, klass::subklass::addref, ULONG, ())\\\n"
		 "    TEAROFF_METHOD_(klass::subklass, klass::subklass::Release, klass::subklass::release, ULONG, ())\\",
		 "TEAROFF_METHOD (klass::subklass, QueryInterface, queryinterface, (REFIID, void **))\\\n"
		 "    TEAROFF_METHOD_(klass::subklass, AddRef, addref, ULONG, ())\\\n"
		 "    TEAROFF_METHOD_(klass::subklass, Release, release, ULONG, ())\\"),
		("#define _TEAROFF_METHOD(fn, FN, args)\\\n"
		 "    (PFNTEAROFF)(HRESULT (STDMETHODCALLTYPE CVoid::*const)args)fn,",
		 "#define _TEAROFF_METHOD(fn, FN, args)\\\n"
		 "    (PFNTEAROFF)(HRESULT (STDMETHODCALLTYPE CVoid::*const)args)&thisclass::fn,"),
		("#define _TEAROFF_METHOD_(fn, FN, ret, args)\\\n"
		 "    (PFNTEAROFF)(ret (STDMETHODCALLTYPE CVoid::*const)args)fn,",
		 "#define _TEAROFF_METHOD_(fn, FN, ret, args)\\\n"
		 "    (PFNTEAROFF)(ret (STDMETHODCALLTYPE CVoid::*const)args)&thisclass::fn,"),
		("#define TEAROFF_METHOD(klass, fn, FN, args)\\\n"
		 "    (PFNTEAROFF)(HRESULT (STDMETHODCALLTYPE CVoid::*const)args)fn,",
		 "#define TEAROFF_METHOD(klass, fn, FN, args)\\\n"
		 "    (PFNTEAROFF)(HRESULT (STDMETHODCALLTYPE CVoid::*const)args)&klass::fn,"),
		("#define TEAROFF_METHOD_(klass, fn, FN, ret, args)\\\n"
		 "    (PFNTEAROFF)(ret (STDMETHODCALLTYPE CVoid::*const)args)fn,",
		 "#define TEAROFF_METHOD_(klass, fn, FN, ret, args)\\\n"
		 "    (PFNTEAROFF)(ret (STDMETHODCALLTYPE CVoid::*const)args)&klass::fn,"),
		("#define TEAROFF_METHOD_SUB(klass, subklass, fn, FN, args)\\\n"
		 "    TEAROFF_METHOD(klass::subklass, klass::subklass::fn, klass::subklass::FN, args)",
		 "#define TEAROFF_METHOD_SUB(klass, subklass, fn, FN, args)\\\n"
		 "    TEAROFF_METHOD(klass::subklass, fn, FN, args)"),
	])
	vfs_patch("core/include/buffer.hxx", "buffer.hxx", [
		("inline Length( void ) const", "inline LONG Length( void ) const"),
	])
	vfs_patch("other/include/frameweboc.hxx", "frameweboc.hxx", [], prefix="interface IHlinkBrowseContext;\n")
	vfs_patch("site/text/_font.h", "_font.h", [
		("    friend CWidthCache::FillWidth(", "    friend BOOL CWidthCache::FillWidth("),
		("    friend CWidthCache::PopulateFastWidthCache(", "    friend BOOL CWidthCache::PopulateFastWidthCache("),
	])
	vfs_patch("site/base/element.hxx", "element.hxx", [
		("\nCTreeNode::GetCascadedhasScrollbarColors(", "\ninline BOOL CTreeNode::GetCascadedhasScrollbarColors("),
	])
	vfs_patch("site/view/view.hxx", "view.hxx", [
		("inline \nCView::HasDeferredTransition() const", "inline BOOL\nCView::HasDeferredTransition() const"),
	])
	vfs_patch("site/base/markup.hxx", "markup.hxx", [
		("BubbleDownAction(BubbleCP,", "BubbleDownAction(&CMarkup::BubbleCP,"),
		("BubbleDownAction(BubbleCDCF,", "BubbleDownAction(&CMarkup::BubbleCDCF,"),
		("BubbleDownAction(BubbleCTDF,", "BubbleDownAction(&CMarkup::BubbleCTDF,"),
	])
	vfs_patch("site/ole/olesite.hxx", "olesite.hxx", [
		("    virtual IsEnabled()", "    virtual BOOL IsEnabled()"),
		("    virtual IsValid()", "    virtual BOOL IsValid()"),
	])
	vfs_patch("site/text/lsrender.hxx", "lsrender.hxx", [
		("inline CLSRenderer::ShouldSkipThisRun(", "inline BOOL CLSRenderer::ShouldSkipThisRun("),
	])
	# PowerPC little-endian (MSR_LE=1) cannot do unaligned 32-bit lwz/stw across
	# 8-byte boundaries without trapping (and QEMU munges addr^4); keep
	# CBorderDefinition naturally 4-byte aligned just like _WIN64.
	vfs_patch("site/include/cfpf.hxx", "cfpf.hxx", [
		("#ifndef _WIN64\n#pragma pack(push, 1)\n#endif",
		 "#if !defined(_WIN64) && !defined(_M_PPC)\n#pragma pack(push, 1)\n#endif"),
		("#ifndef _WIN64\n#pragma pack(pop)\n#endif",
		 "#if !defined(_WIN64) && !defined(_M_PPC)\n#pragma pack(pop)\n#endif"),
	])
	vfs_patch("core/include/assoc.hxx", "assoc.hxx", [
		("CPtrBagVTable const *_VTables[ ];", "CPtrBagVTable const *_VTables[8];"),
	])
	cdoc_tearoffs = (
		"    DECLARE_TEAROFF_TABLE(IMarqueeInfo)\n"
		"    DECLARE_TEAROFF_TABLE(IServiceProvider)\n"
		"    DECLARE_TEAROFF_TABLE(IPersistFile)\n"
		"    DECLARE_TEAROFF_TABLE(IPersistMoniker)\n"
		"    DECLARE_TEAROFF_TABLE(IMonikerProp)\n"
		"    DECLARE_TEAROFF_TABLE(IPersistHistory)\n"
		"    DECLARE_TEAROFF_TABLE(IHlinkTarget)\n"
		"    DECLARE_TEAROFF_TABLE(DataSource)\n"
		"    DECLARE_TEAROFF_TABLE(ITargetContainer)\n"
		"    DECLARE_TEAROFF_TABLE(IShellPropSheetExt)\n"
		"    DECLARE_TEAROFF_TABLE(IObjectSafety)\n"
		"    DECLARE_TEAROFF_TABLE(ICustomDoc)\n"
		"    DECLARE_TEAROFF_TABLE(IAuthenticate)\n"
		"    DECLARE_TEAROFF_TABLE(IWindowForBindingUI)\n"
		"    DECLARE_TEAROFF_TABLE(IMarkupServices2)\n"
		"    DECLARE_TEAROFF_TABLE(IHighlightRenderingServices)\n"
		"    DECLARE_TEAROFF_TABLE(IXMLGenericParse)\n"
		"#if DBG == 1\n"
		"    DECLARE_TEAROFF_TABLE(IEditDebugServices)\n"
		"#endif\n"
		"    DECLARE_TEAROFF_TABLE(IDisplayServices)\n"
		"    DECLARE_TEAROFF_TABLE(IIMEServices)\n"
		"    DECLARE_TEAROFF_TABLE(IPrivacyServices)\n"
	)
	ext_scrptlet = str((MSHTML_ROOT / "external/inc/scrptlet.h").resolve())
	vfs_patch("site/base/formkrnl.hxx", "formkrnl.hxx", [
		('#include "scrptlet.h"', f'#include "{ext_scrptlet}"'),
		(cdoc_tearoffs, ""),
		("    DECLARE_PRIVATE_QI_FUNCS(CServer)\n", "    DECLARE_PRIVATE_QI_FUNCS(CServer)\n" + cdoc_tearoffs),
	])
	vfs_patch("site/download/jpglib6a/jmorecfg.h", "jmorecfg.h", [
		("typedef long INT32;", "typedef int INT32;"),
	])
	vfs_patch("site/base/rootelem.hxx", "rootelem.hxx", [
		("inline CRootElement *     \nCMarkup::Root()\n{ \n    Assert( !_ptpFirst || _ptpFirst->IsBeginElementScope() );\n    return _ptpFirst ? DYNCAST(CRootElement, _ptpFirst->Branch()->Element()) : NULL; \n}",
		 "// CMarkup::Root() defined out-of-line in rootelem.cxx"),
	])

	write_if_changed(INC_DIR / "ADOGuids.h", '#include <adoguids.h>\n')
	write_if_changed(INC_DIR / "Qi_impl.h", '#include <qi_impl.h>\n')

	patched: dict[str, Path] = {}

	def cxx_patch(gname: str, rel: str, reps: list[tuple[str, str]], fn=None) -> None:
		orig = (MSHTML_SRC / rel).resolve()
		txt = orig.read_text(errors="replace")
		for old, new in reps:
			if old not in txt:
				raise RuntimeError(f"CXX patch pattern not found in {rel}: {old!r}")
			txt = txt.replace(old, new)
		if fn is not None:
			txt = fn(txt)
		dst = PATCHED_DIR / f"{gname}_{orig.name}"
		write_if_changed(dst, txt)
		patched[f"{gname}/{orig.name.lower()}"] = dst

	cxx_patch("cdbase", "core/cdbase/baseprop.cxx", [
		("==\n                 PROPERTYDESC::HandleUnitValueProperty", "==\n                 &PROPERTYDESC::HandleUnitValueProperty"),
		("== PROPERTYDESC::HandleUnitValueProperty", "== &PROPERTYDESC::HandleUnitValueProperty"),
		("== PROPERTYDESC::HandleEnumProperty", "== &PROPERTYDESC::HandleEnumProperty"),
	])
	cxx_patch("cdbase", "core/cdbase/base.cxx", [
		("== PROPERTYDESC::HandleUrlProperty", "== &PROPERTYDESC::HandleUrlProperty"),
	])
	tls_init = (
		'extern "C" DWORD g_dwTearoffTlsOffset = 0;\n'
		'static void EnsureTearoffTls(void)\n'
		'{\n'
		'    if (!g_dwTearoffTlsOffset)\n'
		'    {\n'
		'        DWORD slot = TlsAlloc();\n'
		'        if (slot != TLS_OUT_OF_INDEXES && slot < 64)\n'
		'            g_dwTearoffTlsOffset = 0xE10 + slot * 4;\n'
		'    }\n'
		'}\n\n'
	)
	cxx_patch("cdutil", "core/cdutil/tearoff.cxx", [], fn=lambda t: t.replace(
		"HRESULT\nCreateTearOffThunk(", tls_init + "HRESULT\nCreateTearOffThunk(", 1
	).replace(
		"    TEAROFF_THUNK * pthunk;\n", "    EnsureTearoffTls();\n    TEAROFF_THUNK * pthunk;\n", 1
	))

	cxx_patch("sitebase", "site/base/attr.cxx", [
		("== PROPERTYDESC::HandleEnumProperty", "== &PROPERTYDESC::HandleEnumProperty"),
		("== PROPERTYDESC::HandleUnitValueProperty", "== &PROPERTYDESC::HandleUnitValueProperty"),
		("== PROPERTYDESC::HandleColorProperty", "== &PROPERTYDESC::HandleColorProperty"),
	])
	cxx_patch("sitebase", "site/base/elementp.cxx", [
		("TEAROFF_METHOD(CDefault, Exec, exec,", "TEAROFF_METHOD(CDefaults, Exec, exec,"),
	])
	cxx_patch("sitebase", "site/base/elemlyt.cxx", [
		("\nCLayoutAry::WantsMinMaxNotification()", "\nBOOL CLayoutAry::WantsMinMaxNotification()"),
	])
	cxx_patch("sitebase", "site/base/fpersist.cxx", [
		('WriteTagToStream(pStreamWriteBuff, fEnd ? _T("</") : _T("<"))',
		 'WriteTagToStream(pStreamWriteBuff, (LPTSTR)(fEnd ? _T("</") : _T("<")))'),
		('WriteTagToStream(pStreamWriteBuff, _T("HTML:"))',
		 'WriteTagToStream(pStreamWriteBuff, (LPTSTR)_T("HTML:"))'),
	])
	cxx_patch("sitebase", "site/base/hlink.cxx", [
		("pcstrLocation ? *pcstrLocation : NULL,",
		 "pcstrLocation ? (LPTSTR)*pcstrLocation : (LPTSTR)NULL,"),
	])
	cxx_patch("sitebase", "site/base/security.cxx", [
		("TEAROFF_METHOD(CCOmLocationProxy, IsEqualObject,", "TEAROFF_METHOD(COmLocationProxy, IsEqualObject,"),
	])
	cxx_patch("sitebase", "site/base/window.cxx", [
		("super::GetMemberName,", "&super::GetMemberName,"),
		("super::InvokeEx,", "&super::InvokeEx,"),
		("super::GetDispID,", "&super::GetDispID,"),
		("super::GetNextDispID,", "&super::GetNextDispID,"),
		("&&super::", "&super::"),
	])
	cxx_patch("table", "site/table/ltable.cxx", [
		("        for (CDispNode* pDispNode = GetElementDispNode()->GetFirstFlowChildNode();",
		 "        CDispNode* pDispNode;\n        for (pDispNode = GetElementDispNode()->GetFirstFlowChildNode();"),
	])
	cxx_patch("display", "site/display/region2.cxx", [
		("    for (int i = 0, j = (q-p)>>1; j-i != 1;)",
		 "    int i, j;\n    for (i = 0, j = (q-p)>>1; j-i != 1;)"),
		("        for (int i = 0; i < _nCount-1; i++)\n            _aStripe[i].Scale(coef);",
		 "        int i;\n        for (i = 0; i < _nCount-1; i++)\n            _aStripe[i].Scale(coef);"),
		("        for (int i = 0; i < _nCount; i++)",
		 "        int i;\n        for (i = 0; i < _nCount; i++)"),
		("        for (int i = 0; i < _nCount-1; i++)\n        {\n            if (!_aStripe[i].IsEqualTo(d._aStripe[i]))",
		 "        int i;\n        for (i = 0; i < _nCount-1; i++)\n        {\n            if (!_aStripe[i].IsEqualTo(d._aStripe[i]))"),
		("    for (int i = 0; i < ilimit; i++)",
		 "    int i;\n    for (i = 0; i < ilimit; i++)"),
		("            for (int j = 0; j < srcLen-1;)",
		 "            int j;\n            for (j = 0; j < srcLen-1;)"),
		("                for (int k = 0; k < nthis; k++)",
		 "                int k;\n                for (k = 0; k < nthis; k++)"),
	])
	cxx_patch("display", "site/display/dispnode.cxx", [
		("    for (CDispNode const* pNode = this; pNode->_pParent; pNode = pNode->_pParent) {}",
		 "    CDispNode const* pNode;\n    for (pNode = this; pNode->_pParent; pNode = pNode->_pParent) {}"),
		("    for (CDispNode* pNode = _pParent; ; pNode = pNode->_pParent)",
		 "    CDispNode* pNode;\n    for (pNode = _pParent; ; pNode = pNode->_pParent)"),
		("    for (CDispNode* pChild = pParent->_pLastChild; ; pChild = pChild->_pPrevious)",
		 "    CDispNode* pChild;\n    for (pChild = pParent->_pLastChild; ; pChild = pChild->_pPrevious)"),
	])
	cxx_patch("text", "site/text/cglyph.cxx", [
		('if ( _tcsstr( pchTagName, _T(":") ) > 0 )', 'if ( _tcsstr( pchTagName, _T(":") ) != NULL )'),
	])
	cxx_patch("text", "site/text/dxfrobj.cxx", [
		("        SetText,\n        SetUnicodeText,\n        SetCFHTMLText,\n#ifndef NO_RTF\n        SetLazyRTFText",
		 "        &CTextXBag::SetText,\n        &CTextXBag::SetUnicodeText,\n        &CTextXBag::SetCFHTMLText,\n#ifndef NO_RTF\n        &CTextXBag::SetLazyRTFText"),
	])
	cxx_patch("text", "site/text/linesrv.cxx", [
		("\\/*", "/*"),
		("                for( int j = 0; j < papHighlight->Size(); j++ )",
		 "                int j;\n                for( j = 0; j < papHighlight->Size(); j++ )"),
	])
	lsconst_re = re.compile(r"([ \t]|\))((?:CLineServices|C\w*(?:ILSObj|Dobj|DobjBase))::\w+)(?=[,\s]*$)", re.MULTILINE)
	cxx_patch("text", "site/text/lsconst.cxx", [], fn=lambda t: lsconst_re.sub(r"\1&\2", t).replace("const &CLineServices::SYNTHDATA", "const CLineServices::SYNTHDATA"))
	cxx_patch("text", "site/text/text.cxx", [
		("static inline AutoUrl_IsEmailSpecialChar( TCHAR ch )", "static inline BOOL AutoUrl_IsEmailSpecialChar( TCHAR ch )"),
	])
	cxx_patch("text", "site/text/fontcache.cxx", [
		("CompareFunc = CBaseCcs::CompareForFontLink;", "CompareFunc = &CBaseCcs::CompareForFontLink;"),
		("CompareFunc = CBaseCcs::Compare;", "CompareFunc = &CBaseCcs::Compare;"),
	])
	cxx_patch("siteutil", "site/util/cfpf.cxx", [
		("static TwipsFromHtmlSize[9][7] =", "static int TwipsFromHtmlSize[9][7] ="),
		("\nCFancyFormat::HasBackgrounds(BOOL fIsPseudo) const", "\nBOOL CFancyFormat::HasBackgrounds(BOOL fIsPseudo) const"),
	])
	cxx_patch("siteutil", "site/util/intl.cxx", [
		("LPTSTR pchKeyRoot = pOS ? pOS->achKeyPath : TSZIEPATH;",
		 "LPCTSTR pchKeyRoot = pOS ? pOS->achKeyPath : TSZIEPATH;"),
	])
	cxx_patch("view", "site/view/view.cxx", [
		("            for (int i = 0; i < _cInvalidRects; i++)",
		 "            int i;\n            for (i = 0; i < _cInvalidRects; i++)"),
	])
	cxx_patch("builtin", "site/builtin/eselect.cxx", [
		("        for ( long i = 0; i < _aryOptions.Size() && lr >= 0; i++ )",
		 "        long i;\n        for ( i = 0; i < _aryOptions.Size() && lr >= 0; i++ )"),
		("    if ( ! GetWndClassAtom(WNDCLASS_COMBOBOX) )",
		 "    LRESULT CALLBACK SelectElementWndProc(HWND, UINT, WPARAM, LPARAM);\n    if ( ! GetWndClassAtom(WNDCLASS_COMBOBOX) )"),
		("(GetDispIDPROC) super::GetDispID,", "(GetDispIDPROC) &super::GetDispID,"),
		("(GetGetMemberNamePROC)super::GetMemberName,", "(GetGetMemberNamePROC)&super::GetMemberName,"),
		("        for(int i = lIndex - 1; i >= 0 && _aryOptions[i]->_fIsOptGroup; i--);",
		 "        int i;\n        for(i = lIndex - 1; i >= 0 && _aryOptions[i]->_fIsOptGroup; i--);"),
		("        for(int i = lIndex + 1; i < _aryOptions.Size() && _aryOptions[i]->_fIsOptGroup; i++);",
		 "        int i;\n        for(i = lIndex + 1; i < _aryOptions.Size() && _aryOptions[i]->_fIsOptGroup; i++);"),
	])
	cxx_patch("download", "site/download/htmpost.cxx", [
		("Broadcast(CHtmParse::Prepare)", "Broadcast(&CHtmParse::Prepare)"),
		("Broadcast(CHtmParse::Commit)", "Broadcast(&CHtmParse::Commit)"),
		("Broadcast(CHtmParse::Finish)", "Broadcast(&CHtmParse::Finish)"),
	])
	cxx_patch("download", "site/download/imgjpg.cxx", [
		("EXTERN_C\nMETHODDEF(", "METHODDEF("),
	])
	cxx_patch("ole", "site/ole/pluginst.cxx", [
		("typedef (WINAPI *PFN_FINDPLUGIN)(char *ext, char *name, char *mime);",
		 "typedef BOOL (WINAPI *PFN_FINDPLUGIN)(char *ext, char *name, char *mime);"),
	])
	cxx_patch("miscelem", "site/miscelem/eform.cxx", [
		("(GetGetMemberNamePROC)super::GetMemberName,", "(GetGetMemberNamePROC)&super::GetMemberName,"),
	])
	cxx_patch("miscsite", "site/miscsite/frameset.cxx", [
		('put_StringHelper(_fFrameBorder ? _T("1") : _T("0"),',
		 'put_StringHelper((BSTR)(_fFrameBorder ? _T("1") : _T("0")),'),
	])
	cxx_patch("encode", "site/encode/encode.cxx", [
		("_pfnMultiByteFromWideChar = MultiByteFromWideCharGeneric;",
		 "_pfnMultiByteFromWideChar = &CEncodeWriter::MultiByteFromWideCharGeneric;"),
	])
	cxx_patch("intlcore", "intl/intlcore/altfont.cxx", [
		("wchar_t **pszNameT = (wchar_t **)bsearch(",
		 "const TCHAR * const *pszNameT = (const TCHAR * const *)bsearch("),
	])
	cxx_patch("sitebase", "site/base/rootelem.cxx", [], fn=lambda t: t + (
		"\n__attribute__((used, noinline))\n"
		"CRootElement *CMarkup::Root()\n"
		"{\n"
		"    return _ptpFirst ? DYNCAST(CRootElement, _ptpFirst->Branch()->Element()) : NULL;\n"
		"}\n"
	))

	guids_c = STUBS_DIR / "mshtml_guids.c"
	write_if_changed(guids_c, """\
#define INITGUID
#include <windows.h>
#include <objbase.h>
#include <ddraw.h>
#include <control.h>
#include <uuids.h>
DEFINE_GUID(IID_IMediaSeeking, 0x36b73880, 0xc2c8, 0x11cf, 0x8b, 0x46, 0x00, 0x80, 0x5f, 0x6c, 0xef, 0x60);
DEFINE_GUID(IID_IGraphBuilder, 0x56a868a9, 0x0ad4, 0x11ce, 0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70);
""")

	vfs_path = write_vfs_overlay(vfs_map)
	return patched, vfs_path


def build(jobs: int) -> None:
	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	INC_DIR.mkdir(parents=True, exist_ok=True)
	generate_types()
	patched, vfs_path = stage_patches()
	asm_tearoff = write_ppc_tearoff_asm()

	# Include paths matching common.inc SITEINCLUDES + COREINCLUDES + SDK
	mshtml_inc = [
		f"-I{INC_DIR}",
		f"-I{GEN_DIR}",
		f"-I{IE_DIR / 'imgfilt/gen'}",
		f"-I{MSHTML_SRC / 'f3/include'}",
		f"-I{MSHTML_SRC / 'f3/trirt'}",
		f"-I{MOD_DIR / 'site_inc'}",
		f"-I{MSHTML_SRC / 'site/include'}",
		f"-I{MSHTML_SRC / 'site/base'}",
		f"-I{MSHTML_SRC / 'site/builtin'}",
		f"-I{MSHTML_SRC / 'site/dbind'}",
		f"-I{MSHTML_SRC / 'site/display'}",
		f"-I{MSHTML_SRC / 'site/download'}",
		f"-I{MSHTML_SRC / 'site/download/jpglib6a'}",
		f"-I{MSHTML_SRC / 'site/layout'}",
		f"-I{MSHTML_SRC / 'site/miscelem'}",
		f"-I{MSHTML_SRC / 'site/miscsite'}",
		f"-I{MSHTML_SRC / 'site/ole'}",
		f"-I{MSHTML_SRC / 'site/print'}",
		f"-I{MSHTML_SRC / 'site/style'}",
		f"-I{MSHTML_SRC / 'site/table'}",
		f"-I{MSHTML_SRC / 'site/text'}",
		f"-I{MSHTML_SRC / 'site/util'}",
		f"-I{MSHTML_SRC / 'site/view'}",
		f"-I{MSHTML_SRC / 'site/acc'}",
		f"-I{MSHTML_SRC / 'site/encode'}",
		f"-I{MSHTML_SRC / 'other/include'}",
		f"-I{MSHTML_SRC / 'other/htmldlg'}",
		f"-I{MSHTML_SRC / 'other/htmlapp'}",
		f"-I{MSHTML_SRC / 'other/moniker'}",
		f"-I{MSHTML_SRC / 'other/proppage'}",
		f"-I{MSHTML_SRC / 'dlay/include'}",
		f"-I{MSHTML_SRC / 'dlay/dl'}",
		f"-I{MSHTML_SRC / 'dlay/nile2std'}",
		f"-I{MSHTML_SRC / 'core/include'}",
		f"-I{MSHTML_SRC / 'core/cdutil'}",
		f"-I{MSHTML_SRC / 'core/cdbase'}",
		f"-I{MSHTML_SRC / 'core/dlc'}",
		f"-I{MSHTML_SRC / 'intl/include'}",
		f"-I{MSHTML_SRC / 'intl/intlcore'}",
		f"-I{MSHTML_SRC / 'intl/fontlinkcore'}",
		f"-I{MSHTML_ROOT / 'external/inc'}",
		f"-I{MSHTML_ROOT / 'external/inc/msls'}",
		f"-I{MSHTML_ROOT / 'imgfilt'}",
		f"-I{SH32_DIR / 'inc'}",
		f"-I{SH32_DIR / 'inc/fwd'}",
		f"-I{XP_ROOT / 'shell/inc'}",
		f"-I{XP_ROOT / 'public/internal/termsrv/inc'}",
		f"-I{XP_ROOT / 'public/sdk/amovie/inc'}",
		*standard_sdk_includes(),
	]

	mshtml_base_defs = [
		d for d in BASE_DEFINES
		if not d.startswith(("-D_WIN32_WINNT=", "-DWINVER=", "-D_WIN32_IE="))
	] + ["-D_WIN32_WINNT=0x0400", "-DWINVER=0x0400", "-D_WIN32_IE=0x0400"]

	base_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2",
		"-ivfsoverlay", str(vfs_path),
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-fno-delete-null-pointer-checks", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*mshtml_base_defs,
		*MSHTML_DEFINES,
		*COMMON_WARNINGS,
		"-Wno-c++20-extensions",
		*mshtml_inc,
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
		"rule asm",
		"  command = $cc --target=powerpcle-pc-windows-msvc -c $in -o $out",
		"  description = ASM $out",
		"",
	]

	direct_objs: list[Path] = []
	archive_groups: dict[str, list[Path]] = {}

	for gname, rel_dir in COMPONENT_DIRS:
		gdir = MSHTML_SRC / rel_dir
		sfile = gdir / "sources"
		srcs = parse_mshtml_sources(sfile, gdir)
		for src in srcs:
			key = f"{gname}/{src.name.lower()}"
			if key in patched:
				src = patched[key]
			obj = OBJ_DIR / f"{gname}_{src.stem.lower()}.obj"
			if gname == "dll":
				direct_objs.append(obj)
			else:
				archive_groups.setdefault(gname, []).append(obj)
			rule = "cc" if src.suffix.lower() == ".c" else "cxx"
			pre_inc_list = [f"-I{INC_DIR}"]
			if gname in ("coremisc", "wrappers", "cdutil", "cdbase", "dlc", "trirt"):
				pre_inc_list.append(f"-I{MOD_DIR / 'core_inc'}")
				pre_inc_list.append(f"-I{MSHTML_SRC / 'core/include'}")
			elif gname in ("htmldlg", "htmlapp", "moniker", "proppage"):
				pre_inc_list.append(f"-I{MSHTML_SRC / 'other/include'}")
			elif gname in ("dl", "nile2std"):
				pre_inc_list.append(f"-I{MSHTML_SRC / 'dlay/include'}")
			else:
				pre_inc_list.append(f"-I{MOD_DIR / 'site_inc'}")
			pre_inc_list.append(f"-I{gdir}")
			extra_list: list[str] = []
			if gname == "jpglib":
				extra_list.append("-DNO_GETENV")
			elif gname == "download":
				extra_list.append("-D_DOWNLOAD_DIRECTORY_")
			elif gname == "trirt" and src.name.lower() == "sbheap.c":
				extra_list.append(f"-I{XP_ROOT / 'base/crts/crtw32/h'}")
			ninja.append(f"build {esc(str(obj))}: {rule} {esc(str(src))}")
			ninja.append(f"  pre_inc = {qflags(pre_inc_list)}")
			if extra_list:
				ninja.append(f"  extra = {qflags(extra_list)}")

	# coreid.c/coreidpr.c already define mshtml/interned IIDs; keep fontlink_i in a .lib if needed
	for stem in ("fontlink_i",):
		obj = OBJ_DIR / f"gen_{stem}.obj"
		archive_groups.setdefault("gen", []).append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(GEN_DIR / f'{stem}.c'))}")
		ninja.append("  pre_inc =")

	toff_obj = OBJ_DIR / "ppc_tearoff.obj"
	direct_objs.append(toff_obj)
	ninja.append(f"build {esc(str(toff_obj))}: asm {esc(str(asm_tearoff))}")

	guids_obj = OBJ_DIR / "mshtml_guids.obj"
	archive_groups.setdefault("gen", []).append(guids_obj)
	ninja.append(f"build {esc(str(guids_obj))}: cc {esc(str(STUBS_DIR / 'mshtml_guids.c'))}")
	ninja.append("  pre_inc =")

	ninja_path = MOD_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	total = len(direct_objs) + sum(len(v) for v in archive_groups.values())
	print(f"[gen] {total} mshtml compile targets across {len(archive_groups)} libs")

	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	arch_libs: list[Path] = []
	for gname, gobjs in sorted(archive_groups.items()):
		lp = OBJ_DIR / f"lib_{gname}.lib"
		subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/out:{lp}", *[str(o) for o in gobjs]], check=True)
		arch_libs.append(lp)

	res_out = OBJ_DIR / "forms3r.res"
	if not res_out.exists():
		compile_rc(
			MSHTML_SRC / "f3/rsrc/forms3r.rc",
			res_out,
			[
				GEN_DIR, MSHTML_SRC / "f3/rsrc",
				MSHTML_ROOT / "external/inc",
				MSHTML_SRC / "core/include", MSHTML_SRC / "core/cdutil",
				MSHTML_SRC / "other/include", MSHTML_SRC / "dlay/include",
				MSHTML_SRC / "site/include", MSHTML_SRC / "f3/include",
				XP_ROOT / "public/internal/inetcore/inc",
				XP_ROOT / "public/internal/base/inc",
				XP_ROOT / "public/sdk/inc",
				XP_ROOT / "public/sdk/inc/crt",
			],
			["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE", "NASHVILLE"],
			cwd=MSHTML_SRC / "f3/rsrc",
		)

	def_out = GEN_DIR / "forms3.def"
	preprocess_def(MSHTML_SRC / "f3/dll/forms3.def", def_out, ["-DULTRAPRIVATE=PRIVATE"])
	def_priv = GEN_DIR / "mshtmlp.def"
	preprocess_def(MSHTML_SRC / "f3/dll/forms3.def", def_priv, ["-DULTRAPRIVATE=", "-DPRIVATE="])

	out_dll = OUT_DIR / "mshtml.dll"
	out_lib = LIB_DIR / "mshtml.lib"
	out_priv_lib = LIB_DIR / "mshtmlp.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x63000000", "/entry:_DllMainStartup",
		f"/def:{def_out}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		*[str(o) for o in direct_objs],
		str(res_out),
		*[str(l) for l in arch_libs],
		str(SH32_DIR / "obj/lib_guids.lib"),
		str(LIB_DIR / "shell32.lib"),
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
	subprocess.run([str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/def:{def_priv}", f"/out:{out_priv_lib}", "/name:MSHTML.dll"], check=True)

	total_imp, missing = verify_imports(out_dll)
	print(f"[ok] mshtml.dll ({out_dll.stat().st_size:,} bytes) - {total_imp - len(missing)}/{total_imp} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in mshtml.dll: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("--gen-only", action="store_true")
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	if args.gen_only:
		generate_types()
		return
	build(args.j)


if __name__ == "__main__":
	main()
