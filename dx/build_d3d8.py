#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for XP SP1 PowerPC Direct3D 8.1 (d3d8thk.dll, d3d8.dll, d3d8test.exe)."""

from __future__ import annotations

import argparse
import re
import shlex
import subprocess
import sys
from pathlib import Path

DX_DIR = Path(__file__).resolve().parent
HARNESS_DIR = DX_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
CLANGXX = LLVM_BIN / "clang++"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

D3D8_SRC = XP_ROOT / "multimedia/directx/dxg/d3d8"
DXG_SRC = XP_ROOT / "multimedia/directx/dxg"
PUB_DXG = XP_ROOT / "multimedia/published/dxg"
DX_INC = XP_ROOT / "multimedia/directx/inc"

D3D8_GEN = DX_DIR / "gen/d3d8"
D3D8_INC = D3D8_GEN / "inc"
D3D8_TNL_GEN = D3D8_GEN / "tnl"
D3D8_OBJ = DX_DIR / "obj/d3d8"
D3D8_SHIM_INC = DX_DIR / "d3d8_inc"
CRT_INC_DIR = HARNESS_DIR / "msvcrt/inc"

COMMON_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-fno-delete-null-pointer-checks",
	"-ftrivial-auto-var-init=zero",
	"-O2",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DWINNT=1",
	"-DNT=1",
	"-D_WIN32=1",
	"-DWIN32=1",
	"-DIS_32=1",
	"-DD3D=1",
	"-DMSBUILD=1",
	"-DNEW_DPF=1",
	"-DDIRECT3D_VERSION=0x0800",
	"-DDISABLE_DX7_HEADERS_IN_D3DNTHAL=1",
	"-DWANT_ASM=0",
	"-DPPC=1",
	"-D_PPC_=1",
	"-D_M_PPC=1",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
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
	"-Wno-multichar",
	"-Wno-pointer-sign",
	"-Wno-parentheses",
	"-Wno-switch",
	"-Wno-unused-value",
	"-Wno-macro-redefined",
	"-Wno-inconsistent-dllimport",
	"-Wno-dll-attribute-on-redeclaration",
	"-Wno-microsoft-include",
	"-Wno-deprecated-declarations",
	"-Wno-writable-strings",
	"-Wno-c++11-narrowing",
	"-Wno-reserved-user-defined-literal",
	"-Wno-microsoft-exception-spec",
	"-Wno-unsequenced",
	"-Wno-register",
	"-Wno-format",
	"-Wno-tautological-compare",
	"-Wno-extra-tokens",
	"-Wno-switch-enum",
	"-Wno-invalid-offsetof",
	"-Wno-microsoft-cast",
	"-Wno-microsoft-extra-qualification",
	"-Wno-microsoft-template",
	"-Wno-for-loop-analysis",
	"-Wno-varargs",
	"-Wno-null-conversion",
	"-Wno-non-pod-varargs",
]

C_ONLY_FLAGS = ["-std=gnu89", "-DLANGUAGE_C"]
CXX_ONLY_FLAGS = [
	"-fms-compatibility",
	"-fms-extensions",
	"-fdelayed-template-parsing",
	"-fexceptions",
	"-fcxx-exceptions",
	"-fno-sized-deallocation",
	"-fno-rtti",
]


def ninja_esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def write_if_changed(path: Path, text: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.exists() and path.read_text(encoding="utf-8", errors="replace") == text:
		return
	path.write_text(text, encoding="utf-8")


def hsplit_internal(raw: str, dx_ver: int) -> str:
	"""Minimal hsplit matching multimedia/published/dxg/makefile.inc DX7/DX8 internal header flags."""
	skip_tags = {"external", "public_dx3", "public_dx5", "public_dx6", "dx3", "dx4", "dx5", "dx6"}
	if dx_ver >= 800:
		skip_tags.add("dx7")
	else:
		skip_tags.add("dx8")
	keep_tags = {"internal", "public_500", "public_600", "public_700", "public_dx7", f"dx{dx_ver // 100}"}

	out_lines: list[str] = []
	skip_depth = 0
	if_stack: list[bool] = []
	for line in raw.splitlines():
		stripped = line.strip()
		m_begin = re.match(r"^;\s*begin_([a-zA-Z0-9_()]+)\s*$", stripped)
		if m_begin:
			tag = m_begin.group(1)
			m_if = re.match(r"^if_\(DIRECT3D_VERSION\)_(\d+)$", tag)
			if m_if:
				ver = int(m_if.group(1))
				if_stack.append(True)
				if skip_depth == 0:
					out_lines.append(f"#if(DIRECT3D_VERSION >= 0x{ver:04d})")
				continue
			if tag in skip_tags:
				skip_depth += 1
			continue

		m_end = re.match(r"^;\s*end_([a-zA-Z0-9_()]+)\s*$", stripped)
		if m_end:
			tag = m_end.group(1)
			if tag.startswith("if_(DIRECT3D_VERSION)_"):
				if if_stack:
					if_stack.pop()
				if skip_depth == 0:
					out_lines.append("#endif")
				continue
			if tag in skip_tags and skip_depth > 0:
				skip_depth -= 1
			continue

		if skip_depth > 0:
			continue

		# Check trailing single-line ;tag markers (including "; internal").
		m_inline = re.search(r"\s*;\s*([a-zA-Z0-9_()]+)\s*$", line)
		if m_inline:
			tag = m_inline.group(1)
			m_if = re.match(r"^if_\(DIRECT3D_VERSION\)_(\d+)$", tag)
			if m_if:
				ver = int(m_if.group(1))
				clean = line[: m_inline.start()]
				out_lines.append(f"#if(DIRECT3D_VERSION >= 0x{ver:04d})")
				out_lines.append(clean)
				out_lines.append("#endif")
				continue
			if tag in skip_tags:
				continue
			if tag in keep_tags:
				out_lines.append(line[: m_inline.start()])
				continue

		out_lines.append(line)

	return "\n".join(out_lines) + "\n"


def generate_headers_and_tnl() -> None:
	D3D8_INC.mkdir(parents=True, exist_ok=True)
	D3D8_TNL_GEN.mkdir(parents=True, exist_ok=True)

	hdr_specs = [
		("d3d.w", "d3dp.h", 700),
		("d3dcaps.w", "d3dcapsp.h", 700),
		("d3dtypes.w", "d3dtypesp.h", 700),
		("d3d8.w", "d3d8p.h", 800),
		("d3d8caps.w", "d3d8capsp.h", 800),
		("d3d8typs.w", "d3d8typesp.h", 800),
		("d3dhal.w", "d3dhalp.h", 800),
	]
	for src_name, dst_name, ver in hdr_specs:
		dst = D3D8_INC / dst_name
		res = subprocess.run(
			["m4", src_name],
			cwd=PUB_DXG,
			check=True,
			capture_output=True,
		)
		text = hsplit_internal(res.stdout.decode("latin-1").replace("\r\n", "\n"), ver)
		if dst_name == "d3dcapsp.h":
			text = text.replace('#include "ddraw.h"\n', '#include "ddraw.h"\n#include "d3dtypesp.h"\n', 1)
		write_if_changed(dst, text)

	for name in ("pvvid", "pvone", "loops"):
		dst = D3D8_TNL_GEN / f"{name}.cpp"
		res = subprocess.run(
			["m4", "-I.", f"{name}.mcp"],
			cwd=D3D8_SRC / "tnl",
			check=True,
			capture_output=True,
		)
		out_text = res.stdout.decode("latin-1").replace("\r\n", "\n")
		if name == "pvone":
			out_text = re.sub(r"(?m)^const (__[A-Z0-9_]+)\s*=", r"const DWORD \1 =", out_text)
		elif name == "pvvid":
			out_text = out_text.replace(
				"    for (DWORD i=0; i < D3DDP_MAXTEXCOORD; i++)",
				"    DWORD i;\n    for (i=0; i < D3DDP_MAXTEXCOORD; i++)",
				1,
			)
		write_if_changed(dst, out_text)

	tnl_pch = (D3D8_SRC / "tnl/pch.cpp").read_text(encoding="latin-1").replace("\r\n", "\n")
	tnl_pch = tnl_pch.replace('#include "dpf.h"', '#include <dpf.h>')
	write_if_changed(D3D8_SHIM_INC / "tnl_pch.h", tnl_pch)

	# Stage minimal Clang C++ header compatibility overlays (implicit-int const, variadic DPFRR).
	D3D8_SHIM_INC.mkdir(parents=True, exist_ok=True)
	d3dfe_txt = (D3D8_SRC / "inc/d3dfe.hpp").read_text(encoding="latin-1")
	d3dfe_txt = d3dfe_txt.replace(
		"const D3DDEV_DOPOINTSPRITEEMULATION =",
		"const DWORD D3DDEV_DOPOINTSPRITEEMULATION =",
	)
	write_if_changed(D3D8_SHIM_INC / "d3dfe.hpp", d3dfe_txt)

	d3di_txt = (D3D8_SRC / "inc/d3di.hpp").read_text(encoding="latin-1")
	for old, new in [
		("const D3D_RSVEC_SHIFT =", "const DWORD D3D_RSVEC_SHIFT ="),
		("const D3D_RSVEC_MASK =", "const DWORD D3D_RSVEC_MASK ="),
		("const texf2texfg[] =", "const DWORD texf2texfg[] ="),
		("const texf2texfn[] =", "const DWORD texf2texfn[] ="),
		("const texf2texfp[] =", "const DWORD texf2texfp[] ="),
	]:
		d3di_txt = d3di_txt.replace(old, new)
	write_if_changed(D3D8_SHIM_INC / "d3di.hpp", d3di_txt)

	rdcomm_txt = (DXG_SRC / "ref8/inc/rdcomm.hpp").read_text(encoding="latin-1")
	rdcomm_txt = rdcomm_txt.replace("#define DPFRR()", "#define DPFRR(...) ((void)0)")
	write_if_changed(D3D8_SHIM_INC / "rdcomm.hpp", rdcomm_txt)


def stage_patch(rel_src: str, replacements: list[tuple[str, str]]) -> Path:
	src = DXG_SRC / rel_src
	dst = D3D8_GEN / "src" / rel_src
	txt = src.read_text(encoding="latin-1").replace("\r\n", "\n")
	for old, new in replacements:
		if old not in txt:
			raise RuntimeError(f"Patch target not found in {rel_src}: {old!r}")
		txt = txt.replace(old, new)
	write_if_changed(dst, txt)
	return dst


def stage_patched_sources() -> dict[str, Path]:
	patched: dict[str, Path] = {}
	# vvm.cpp includes "pch.cpp" which pulls d3d8/tnl/dpf.h relative to tnl/.
	patched["tnl/vvm.cpp"] = stage_patch("d3d8/tnl/vvm.cpp", [('#include "pch.cpp"', '#include "tnl_pch.h"')])
	# Stage patched copies of files needing MSVC6 for-scope, &Class::Method, or sizeof(TYPE) fixes.
	patched["fe/npatch.cpp"] = stage_patch("d3d8/fe/npatch.cpp", [
		("for (UINT i =PrimitiveCount; i > 1; i -= 2)", "UINT i;\n            for (i = PrimitiveCount; i > 1; i -= 2)"),
		("for (UINT i = PrimitiveCount; i > 1; i -= 2)", "UINT i;\n                for (i = PrimitiveCount; i > 1; i -= 2)"),
	])
	patched["fe/d3dbase.cpp"] = stage_patch("d3d8/fe/d3dbase.cpp", [
		("for (UINT i=0; i < size; i++)", "UINT i;\n        for (i=0; i < size; i++)"),
		("for (DWORD i = 0; i < 8; i++)", "DWORD i;\n    for (i = 0; i < 8; i++)"),
	])
	patched["fe/devstate.cpp"] = stage_patch("d3d8/fe/devstate.cpp", [
		("for (DWORD i=0; i<sizeof(dx6states)/sizeof(D3DRENDERSTATETYPE); ++i)", "DWORD i;\n    for (i=0; i<sizeof(dx6states)/sizeof(D3DRENDERSTATETYPE); ++i)"),
		("for (UINT i=0; i < sizeof(rsVertexProcessingList) / sizeof(D3DRENDERSTATETYPE); ++i)", "UINT i;\n        for (i=0; i < sizeof(rsVertexProcessingList) / sizeof(D3DRENDERSTATETYPE); ++i)"),
	])
	patched["fe/ddi.cpp"] = stage_patch("d3d8/fe/ddi.cpp", [
		("= ProcessPointSprites;", "= &CD3DDDIDX6::ProcessPointSprites;"),
		("= ProcessPrimitive;", "= &CD3DDDIDX6::ProcessPrimitive;"),
		("= ProcessIndexedPrimitive;", "= &CD3DDDIDX6::ProcessIndexedPrimitive;"),
		("= ProcessPrimitiveTC;", "= &CD3DDDIDX6::ProcessPrimitiveTC;"),
		("= ProcessIndexedPrimitiveTC;", "= &CD3DDDIDX6::ProcessIndexedPrimitiveTC;"),
		("= ProcessPrimitiveC;", "= &CD3DDDIDX6::ProcessPrimitiveC;"),
		("= ProcessIndexedPrimitiveC;", "= &CD3DDDIDX6::ProcessIndexedPrimitiveC;"),
	])
	patched["fe/ddidx8.cpp"] = stage_patch("d3d8/fe/ddidx8.cpp", [
		("= ProcessPointSprites;", "= &CD3DDDIDX8::ProcessPointSprites;"),
		("(ProcessPrimitiveT);", "(&CD3DDDIDX8::ProcessPrimitiveT);"),
		("(ProcessIndexedPrimitiveT);", "(&CD3DDDIDX8::ProcessIndexedPrimitiveT);"),
		("(ProcessPrimitive);", "(&CD3DDDIDX8::ProcessPrimitive);"),
		("(ProcessIndexedPrimitive);", "(&CD3DDDIDX8::ProcessIndexedPrimitive);"),
		("(ProcessPrimitiveC);", "(&CD3DDDIDX8::ProcessPrimitiveC);"),
		("(ProcessIndexedPrimitiveC);", "(&CD3DDDIDX8::ProcessIndexedPrimitiveC);"),
	])
	patched["fe/vshader.cpp"] = stage_patch("d3d8/fe/vshader.cpp", [
		("= PrepareToDrawLegacy;", "= &CD3DHal::PrepareToDrawLegacy;"),
		("= PrepareToDrawVVM;", "= &CD3DHal::PrepareToDrawVVM;"),
		("= PrepareToDraw;", "= &CD3DHal::PrepareToDraw;"),
	])
	patched["fw/pixel.cpp"] = stage_patch("d3d8/fw/pixel.cpp", [
		("for(IHVFormatInfo *p = m_pFormatList; p != 0; p = p->m_pNext)", "IHVFormatInfo *p;\n    for(p = m_pFormatList; p != 0; p = p->m_pNext)"),
	])
	patched["fw/resource.cpp"] = stage_patch("d3d8/fw/resource.cpp", [
		("for (DWORD k = m_next; k > 1; k = parent(k))", "DWORD k;\n    for (k = m_next; k > 1; k = parent(k))"),
		("for (unsigned i = max; lchild(i) >= m_next; --i)", "unsigned i;\n    for (i = max; lchild(i) >= m_next; --i)"),
		("for (dwStage = 0; dwStage < lpDevI->m_dwMaxTextureBlendStages; ++dwStage)", "for (DWORD dwStage = 0; dwStage < lpDevI->m_dwMaxTextureBlendStages; ++dwStage)"),
		("for (dwStream = 0; dwStream < lpDevI->m_dwNumStreams; ++dwStream)", "for (DWORD dwStream = 0; dwStream < lpDevI->m_dwNumStreams; ++dwStream)"),
	])
	patched["fw/mipmap.cpp"] = stage_patch("d3d8/fw/mipmap.cpp", [
		("for (DWORD iLevel = 0; iLevel < cLevels; iLevel++)", "DWORD iLevel;\n    for (iLevel = 0; iLevel < cLevels; iLevel++)"),
	])
	patched["fw/mipvol.cpp"] = stage_patch("d3d8/fw/mipvol.cpp", [
		("for (DWORD iLevel = 0; iLevel < cLevels; iLevel++)", "DWORD iLevel;\n    for (iLevel = 0; iLevel < cLevels; iLevel++)"),
	])
	patched["fw/cubemap.cpp"] = stage_patch("d3d8/fw/cubemap.cpp", [
		("for (iFace = 0; iFace < cFaces; iFace++)", "for (DWORD iFace = 0; iFace < cFaces; iFace++)"),
	])
	patched["fw/swapchan.cpp"] = stage_patch("d3d8/fw/swapchan.cpp", [
		("sizeof RECT)", "sizeof(RECT))"),
	])
	# MSVC /Yu"ddrawpr.h" ignores lines before #include "ddrawpr.h"; without PCH these break d3dhalp.h.
	patched["fw/ddgdi32.c"] = stage_patch("d3d8/fw/ddgdi32.c", [
		("#define _D3DTYPES_H_\n#define _D3DCAPS_H_\n", ""),
		("((BYTE*)pLock->lpSurfData) += (pLock->lSlicePitch * ", "pLock->lpSurfData = (BYTE*)pLock->lpSurfData + (pLock->lSlicePitch * "),
		("(FARPROC)pfnChangeDisplaySettingsExA = GetProcAddress", "*(FARPROC *)&pfnChangeDisplaySettingsExA = GetProcAddress"),
	])
	# ref/common.cpp #includes ../../ref8/common/rdsurf.cpp directly; stage both.
	rdsurf_dst = stage_patch("ref8/common/rdsurf.cpp", [
		("for (i = 0; i < 6; i++)", "for (INT i = 0; i < 6; i++)"),
	])
	common_txt = (D3D8_SRC / "ref/common.cpp").read_text(encoding="latin-1")
	common_txt = common_txt.replace('"../../ref8/common/rdsurf.cpp"', f'"{rdsurf_dst}"')
	common_txt = common_txt.replace('..\\..\\ref8\\common\\rdsurf.cpp', str(rdsurf_dst))
	common_txt = common_txt.replace('..\\..\\ref8\\common\\', str(DXG_SRC / "ref8/common") + "/")
	common_dst = D3D8_GEN / "src/d3d8/ref/common.cpp"
	write_if_changed(common_dst, common_txt)
	patched["ref/common.cpp"] = common_dst
	return patched


def stage_d3d8thk() -> tuple[Path, Path]:
	src_def = D3D8_SRC / "osthunk/whistler/d3d8thk.def"
	lines = ["LIBRARY d3d8thk.dll", "EXPORTS"]
	for raw in src_def.read_text(encoding="utf-8", errors="replace").splitlines():
		s = raw.strip()
		if not s or s.upper() == "EXPORTS":
			continue
		if "=" in s:
			lhs, rhs = [p.strip() for p in s.split("=", 1)]
			lines.append(f"    {lhs} = GDI32.{rhs}")
	def_path = D3D8_GEN / "d3d8thk.def"
	write_if_changed(def_path, "\n".join(lines) + "\n")

	entry_c = D3D8_GEN / "d3d8thk_entry.c"
	write_if_changed(
		entry_c,
		"#include <windef.h>\n"
		"BOOL WINAPI DllMain(HINSTANCE hInst, DWORD reason, LPVOID reserved) {\n"
		"\t(void)hInst; (void)reason; (void)reserved;\n"
		"\treturn TRUE;\n"
		"}\n",
	)
	return entry_c, def_path


def stage_d3d8_def() -> Path:
	def_path = D3D8_GEN / "d3d8.def"
	write_if_changed(
		def_path,
		"LIBRARY d3d8.dll\n"
		"EXPORTS\n"
		"    Direct3DCreate8\n"
		"    ValidateVertexShader\n"
		"    ValidatePixelShader\n"
		"    DebugSetMute\n",
	)
	return def_path


def verify_imports(pe_path: Path) -> bool:
	out = subprocess.check_output(
		[str(LLVM_READOBJ), "--coff-imports", str(pe_path)],
		text=True,
	)
	cur_dll = None
	imports: dict[str, list[str]] = {}
	for line in out.splitlines():
		s = line.strip()
		if s.startswith("Name:"):
			cur_dll = s.split(":", 1)[1].strip().lower()
			imports.setdefault(cur_dll, [])
		elif s.startswith("Symbol:") and cur_dll is not None:
			sym = s.split(":", 1)[1].strip().split(" (", 1)[0]
			imports[cur_dll].append(sym)

	exp_cache: dict[str, set[str]] = {}
	missing: list[tuple[str, str]] = []
	total = 0
	for dll, syms in imports.items():
		total += len(syms)
		if dll not in exp_cache:
			cand = OUT_DIR / dll
			if not cand.exists():
				for p in OUT_DIR.iterdir():
					if p.name.lower() == dll:
						cand = p
						break
			if not cand.exists():
				exp_cache[dll] = set()
			else:
				eout = subprocess.check_output(
					[str(LLVM_READOBJ), "--coff-exports", str(cand)],
					text=True,
				)
				es: set[str] = set()
				for el in eout.splitlines():
					es_line = el.strip()
					if es_line.startswith("Name:"):
						es.add(es_line.split(":", 1)[1].strip())
				exp_cache[dll] = es
		for sym in syms:
			if sym not in exp_cache[dll]:
				missing.append((dll, sym))

	if missing:
		print(f"[d3d8] FAIL {pe_path.name}: {len(missing)}/{total} missing imports:", file=sys.stderr)
		for dll, sym in missing[:40]:
			print(f"  {dll}!{sym}", file=sys.stderr)
		return False
	print(f"[d3d8] OK {pe_path.name} ({pe_path.stat().st_size:,} bytes, {total}/{total} imports verified)")
	return True


def build_all(target: str) -> None:
	generate_headers_and_tnl()
	patched = stage_patched_sources()
	D3D8_OBJ.mkdir(parents=True, exist_ok=True)
	D3D8_SHIM_INC.mkdir(parents=True, exist_ok=True)

	def src_of(rel: str) -> Path:
		return patched.get(rel, D3D8_SRC / rel)

	thk_c, thk_def = stage_d3d8thk()
	d3d8_def = stage_d3d8_def()

	base_incs = [
		D3D8_SHIM_INC,
		D3D8_INC,
		D3D8_SRC / "inc",
		D3D8_SRC / "fe",
		D3D8_SRC / "util",
		D3D8_SRC / "fw",
		D3D8_SRC / "tnl",
		D3D8_SRC / "shval",
		DXG_SRC / "misc",
		DXG_SRC / "inc",
		DX_INC,
		XP_ROOT / "public/internal/multimedia/inc",
		SRC_DIR / "public/internal/windows/inc",
		SRC_DIR / "public/internal/base/inc",
		XP_ROOT / "public/internal/windows/inc",
		XP_ROOT / "public/internal/base/inc",
		SRC_DIR / "base/inc",
		GEN_DIR / "inc",
		CRT_INC_DIR,
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		XP_ROOT / "public/ddk/inc",
		XP_ROOT / "public/oak/inc",
		XP_ROOT / "public/sdk/inc",
	]
	inc_flags = [f"-I{p}" for p in base_incs]

	util_srcs = [
		D3D8_SRC / "util/cppdbg.cpp",
		D3D8_SRC / "util/d3dflt.cpp",
		D3D8_SRC / "util/d3dutil.cpp",
		D3D8_SRC / "util/hrstr.cpp",
	]
	tnl_srcs = [
		src_of("tnl/clipper.cpp"),
		src_of("tnl/dpclip.cpp"),
		src_of("tnl/vvm.cpp"),
		D3D8_TNL_GEN / "pvvid.cpp",
		D3D8_TNL_GEN / "pvone.cpp",
		D3D8_TNL_GEN / "loops.cpp",
	]
	shval_srcs = [
		src_of("shval/valbase.cpp"),
		src_of("shval/pshdrval.cpp"),
		src_of("shval/psval10.cpp"),
		src_of("shval/psval14.cpp"),
		src_of("shval/vshdrval.cpp"),
		src_of("shval/errlog.cpp"),
	]
	fe_srcs = [
		src_of("fe/npatch.cpp"),
		src_of("fe/d3dbase.cpp"),
		src_of("fe/d3ddev.cpp"),
		src_of("fe/devstate.cpp"),
		src_of("fe/ddi.cpp"),
		src_of("fe/ddidx8.cpp"),
		src_of("fe/dlld3d.cpp"),
		src_of("fe/drawprim.cpp"),
		src_of("fe/hmgr.cpp"),
		src_of("fe/helxfrm.cpp"),
		src_of("fe/lighting.cpp"),
		src_of("fe/rgblt.cpp"),
		src_of("fe/stateset.cpp"),
		src_of("fe/vshader.cpp"),
		src_of("fe/pshader.cpp"),
		src_of("fe/vwport.cpp"),
		src_of("fe/debugmon.cpp"),
		src_of("fe/rtdmon.cpp"),
	]
	fw_srcs = [
		src_of("fw/d3dmem.cpp"),
		src_of("fw/pixel.cpp"),
		src_of("fw/d3dobj.cpp"),
		src_of("fw/resource.cpp"),
		src_of("fw/texture.cpp"),
		src_of("fw/mipmap.cpp"),
		src_of("fw/mipsurf.cpp"),
		src_of("fw/mipvol.cpp"),
		src_of("fw/volume.cpp"),
		src_of("fw/cubemap.cpp"),
		src_of("fw/cubesurf.cpp"),
		src_of("fw/surface.cpp"),
		src_of("fw/buffer.cpp"),
		src_of("fw/vbuffer.cpp"),
		src_of("fw/ibuffer.cpp"),
		src_of("fw/enum.cpp"),
		src_of("fw/dxgcreat.cpp"),
		src_of("fw/swapchan.cpp"),
		src_of("fw/dxcursor.cpp"),
		src_of("fw/dwinproc.cpp"),
		src_of("fw/_dpf.c"),
		src_of("fw/_memallo.c"),
		src_of("fw/ddcreate.cpp"),
		src_of("fw/dllmain.c"),
		src_of("fw/drvinfo.c"),
		src_of("fw/fcache.cpp"),
		src_of("fw/init.cpp"),
		src_of("fw/ddgdi32.c"),
		src_of("fw/swddi.c"),
	]
	# Support TU: IID_IUnknown, __std_terminate for Clang C++ EH destructors, and out-of-line CResource::Sync.
	supp_cpp = D3D8_GEN / "d3d8_supp.cpp"
	write_if_changed(
		supp_cpp,
		'#include "ddrawpr.h"\n'
		'#include "dxgint.h"\n'
		'#include "resource.hpp"\n'
		'#include "d3di.hpp"\n'
		'\n'
		'extern "C" const GUID IID_IUnknown = {\n'
		'\t0x00000000u, 0x0000u, 0x0000u,\n'
		'\t{ 0xC0u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x46u }\n'
		'};\n'
		'\n'
		'extern "C" void __cdecl __std_terminate(void)\n'
		'{\n'
		'\tExitProcess(3);\n'
		'}\n'
		'\n'
		'void CResource::Sync()\n'
		'{\n'
		'\tstatic_cast<CD3DBase *>(Device())->Sync(m_qwBatchCount);\n'
		'}\n',
	)
	fw_srcs.append(supp_cpp)

	ref_srcs = [
		src_of("ref/common.cpp"),
		src_of("ref/empty.cpp"),
	]

	ninja_lines = [
		f"cc = {CLANG}",
		f"cxx = {CLANGXX}",
		f"link = {LLD_LINK}",
		"",
		"rule cc",
		"  command = $cc $flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule cxx",
		"  command = $cxx $flags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CXX $out",
		"",
		"rule link",
		"  command = $link $lflags $in $libs /out:$out",
		"  description = LINK $out",
		"",
	]

	# d3d8thk.dll
	thk_obj = D3D8_OBJ / "d3d8thk_entry.obj"
	thk_dll = OUT_DIR / "d3d8thk.dll"
	thk_lib = LIB_DIR / "d3d8thk.lib"
	thk_flags = COMMON_FLAGS + C_ONLY_FLAGS + [
		f"-I{CRT_INC_DIR}",
		f"-I{SRC_DIR / 'public/sdk/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
	]
	ninja_lines += [
		f"build {ninja_esc(str(thk_obj))}: cc {ninja_esc(str(thk_c))}",
		f"  flags = {shlex.join(thk_flags)}",
	]
	thk_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/dll",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/base:0x6D990000",
		"/entry:DllMain",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{thk_def}",
		f"/implib:{thk_lib}",
	]
	ninja_lines += [
		f"build {ninja_esc(str(thk_dll))} | {ninja_esc(str(thk_lib))}: link {ninja_esc(str(thk_obj))} | {ninja_esc(str(thk_def))}",
		f"  lflags = {shlex.join(thk_lflags)}",
		"  libs =",
		"",
	]

	# d3d8.dll objects
	all_d3d8_objs: list[Path] = []
	groups: list[tuple[str, list[Path], list[str]]] = [
		("util", util_srcs, [f"-I{D3D8_SRC / 'util'}"]),
		("tnl", tnl_srcs, [f"-I{D3D8_SRC / 'tnl'}"]),
		("shval", shval_srcs, [f"-I{D3D8_SRC / 'shval'}"]),
		("fe", fe_srcs, ["-DBUILD_D3D_LAYER=1", f"-I{D3D8_SRC / 'fe'}"]),
		("fw", fw_srcs, ["-DWIN16_SEPARATE=1", "-DUSE_CRITSECTS=1", f"-I{D3D8_SRC / 'fw'}"]),
		("ref", ref_srcs, [
			"-D__D3D_NULL_REF=1",
			f"-I{D3D8_SRC / 'ref'}",
			f"-I{DXG_SRC / 'ref8/inc'}",
			f"-I{DXG_SRC / 'ref8/drv'}",
		]),
	]

	for gname, srcs, extra in groups:
		gdir = D3D8_OBJ / gname
		gdir.mkdir(parents=True, exist_ok=True)
		for src in srcs:
			obj = gdir / f"{src.stem}.obj"
			all_d3d8_objs.append(obj)
			is_cpp = src.suffix.lower() in (".cpp", ".cxx")
			rule = "cxx" if is_cpp else "cc"
			lang_flags = CXX_ONLY_FLAGS if is_cpp else C_ONLY_FLAGS
			flags = COMMON_FLAGS + lang_flags + [f"-I{D3D8_SHIM_INC}", f"-I{D3D8_INC}"] + extra + inc_flags
			ninja_lines += [
				f"build {ninja_esc(str(obj))}: {rule} {ninja_esc(str(src))}",
				f"  flags = {shlex.join(flags)}",
			]

	# Forward new[]/delete[] to d3dmem.cpp's MallocAligned/FreeAligned scalar operators.
	na_src = HARNESS_DIR / "shell32/stubs/new_array.cpp"
	na_obj = D3D8_OBJ / "new_array.obj"
	all_d3d8_objs.append(na_obj)
	ninja_lines += [
		f"build {ninja_esc(str(na_obj))}: cxx {ninja_esc(str(na_src))}",
		f"  flags = {shlex.join(COMMON_FLAGS + CXX_ONLY_FLAGS + inc_flags)}",
	]

	d3d8_dll = OUT_DIR / "d3d8.dll"
	d3d8_lib = LIB_DIR / "d3d8.lib"
	d3d8_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/dll",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/base:0x6D9A0000",
		"/entry:_DllMainCRTStartup",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{d3d8_def}",
		f"/implib:{d3d8_lib}",
	]
	d3d8_libs = [
		str(thk_lib),
		str(LIB_DIR / "gdi32p.lib"),
		str(LIB_DIR / "dciman32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "version.lib"),
		str(LIB_DIR / "winmm.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "ntdll.lib"),
	]
	ninja_lines += [
		f"build {ninja_esc(str(d3d8_dll))} | {ninja_esc(str(d3d8_lib))}: link "
		+ " ".join(ninja_esc(str(o)) for o in all_d3d8_objs)
		+ f" | {ninja_esc(str(d3d8_def))} {ninja_esc(str(thk_lib))}",
		f"  lflags = {shlex.join(d3d8_lflags)}",
		f"  libs = {shlex.join(d3d8_libs)}",
		"",
	]

	# d3d8test.exe
	test_src = DX_DIR / "d3d8test.cpp"
	test_obj = D3D8_OBJ / "d3d8test.obj"
	test_exe = OUT_DIR / "d3d8test.exe"
	test_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603",
		"-mhard-float",
		"-O2",
		"-fno-exceptions",
		"-fno-rtti",
		"-fno-builtin",
		"-D_WIN32_WINNT=0x0501",
		"-DWINVER=0x0501",
		"-DWIN32=1",
		"-DPPC=1",
		"-D_PPC_=1",
		"-D__stdcall=",
		"-D__cdecl=",
		"-D__fastcall=",
		"-DDIRECT3D_VERSION=0x0800",
		"-Wno-pragma-pack",
		"-Wno-nonportable-include-path",
		"-Wno-microsoft-anon-tag",
		"-Wno-ignored-attributes",
		"-Wno-unknown-pragmas",
		f"-I{CRT_INC_DIR}",
		f"-I{SRC_DIR / 'public/sdk/inc'}",
		f"-I{SRC_DIR / 'public/sdk/inc/crt'}",
		f"-I{XP_ROOT / 'public/sdk/inc'}",
	]
	test_lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/subsystem:console,5.01",
		"/version:5.01",
		"/entry:mainCRTStartup",
		"/stack:1048576,1048576",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
	]
	test_libs = [
		str(d3d8_lib),
		str(LIB_DIR / "gdi32.lib"),
		str(LIB_DIR / "user32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
		str(LIB_DIR / "libcntpr.lib"),
	]
	ninja_lines += [
		f"build {ninja_esc(str(test_obj))}: cxx {ninja_esc(str(test_src))}",
		f"  flags = {shlex.join(test_flags)}",
		f"build {ninja_esc(str(test_exe))}: link {ninja_esc(str(test_obj))} | {ninja_esc(str(d3d8_lib))}",
		f"  lflags = {shlex.join(test_lflags)}",
		f"  libs = {shlex.join(test_libs)}",
		"",
	]

	ninja_file = DX_DIR / "build_d3d8.ninja"
	write_if_changed(ninja_file, "\n".join(ninja_lines))

	targets = []
	if target in ("all", "d3d8thk"):
		targets.append(str(thk_dll))
	if target in ("all", "d3d8"):
		targets.append(str(d3d8_dll))
	if target in ("all", "d3d8test"):
		targets.append(str(test_exe))

	subprocess.run(["ninja", "-k", "0", "-f", str(ninja_file)] + targets, check=True)

	ok = True
	if target in ("all", "d3d8thk"):
		ok = verify_imports(thk_dll) and ok
	if target in ("all", "d3d8"):
		ok = verify_imports(d3d8_dll) and ok
	if target in ("all", "d3d8test"):
		ok = verify_imports(test_exe) and ok
	if not ok:
		sys.exit(1)


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("target", nargs="?", default="all", choices=["all", "d3d8thk", "d3d8", "d3d8test"])
	args = ap.parse_args()
	build_all(args.target)


if __name__ == "__main__":
	main()
