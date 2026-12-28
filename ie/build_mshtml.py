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

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ie_common import (
	stage_support,
	publish,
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
	compile_rc,
	esc,
	preprocess_def,
	qflags,
	resolve_ci,
	standard_sdk_includes,
	verify_imports,
	win_path,
	write_if_changed,
)

MOD_DIR = IE_DIR / "mshtml"
OBJ_DIR = MOD_DIR / "obj"
GEN_DIR = MOD_DIR / "gen"
INC_DIR = GEN_DIR / "inc"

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
	asm_path = GEN_DIR / "ppc_tearoff.s"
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
	vfs_path = GEN_DIR / "vfs_overlay.json"
	write_if_changed(vfs_path, json.dumps(overlay, indent=2) + "\n")
	return vfs_path


def stage_patches() -> tuple[Path, Path]:
	INC_DIR.mkdir(parents=True, exist_ok=True)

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

	sources = stage_support("mshtml", GEN_DIR) / "inetcore/mshtml/src"
	vfs_map: list[tuple[Path, Path]] = []
	for src in sorted(sources.rglob("*")):
		if src.suffix not in (".h", ".hxx"):
			continue
		rel = src.relative_to(sources)
		if src.name == "headers.hxx":
			# Core and site each supply a different local headers.hxx.
			publish(src, GEN_DIR / f"{rel.parts[0]}_inc" / src.name)
			continue
		publish(src, INC_DIR / src.name)
		if src.name not in ("always.h", "cdutil.hxx"):
			vfs_map.append(((MSHTML_SRC / rel).resolve(), INC_DIR / src.name))
	return sources, write_vfs_overlay(vfs_map)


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
		f"-I{GEN_DIR / 'site_inc'}",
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
		f"-I{MSHTML_ROOT}",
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
			override = patched / src.resolve().relative_to(MSHTML_SRC)
			if override.is_file():
				src = override
			obj = OBJ_DIR / f"{gname}_{src.stem.lower()}.obj"
			if gname == "dll":
				direct_objs.append(obj)
			else:
				archive_groups.setdefault(gname, []).append(obj)
			rule = "cc" if src.suffix.lower() == ".c" else "cxx"
			pre_inc_list = [f"-I{INC_DIR}"]
			if gname in ("coremisc", "wrappers", "cdutil", "cdbase", "dlc", "trirt"):
				pre_inc_list.append(f"-I{GEN_DIR / 'core_inc'}")
				pre_inc_list.append(f"-I{MSHTML_SRC / 'core/include'}")
			elif gname in ("htmldlg", "htmlapp", "moniker", "proppage"):
				pre_inc_list.append(f"-I{MSHTML_SRC / 'other/include'}")
			elif gname in ("dl", "nile2std"):
				pre_inc_list.append(f"-I{MSHTML_SRC / 'dlay/include'}")
			else:
				pre_inc_list.append(f"-I{GEN_DIR / 'site_inc'}")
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
	ninja.append(f"build {esc(str(guids_obj))}: cc {esc(str(GEN_DIR / 'mshtml_guids.c'))}")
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
