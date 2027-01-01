#!/usr/bin/env python3
"""Ninja builder for minimal real-syscall advapi32.dll for XP SP1 PowerPC."""

from __future__ import annotations

import shlex
import subprocess
import sys
from pathlib import Path

ADV_DIR = Path(__file__).resolve().parent
HARNESS_DIR = ADV_DIR.parent
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")
CLANG = LLVM_BIN / "clang"
LLD_LINK = LLVM_BIN / "lld-link"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"
OBJ_DIR = ADV_DIR / "obj"
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
sys.path.insert(0, str(HARNESS_DIR / "tools"))
from sources import stage_component

CRYPT_RELS = [
	"ds/security/base/lsa/crypt/dll/block.c",
	"ds/security/base/lsa/crypt/dll/data.c",
	"ds/security/base/lsa/crypt/dll/data2.c",
	"ds/security/base/lsa/crypt/dll/owf.c",
	"ds/security/base/lsa/crypt/dll/owfcrypt.c",
	"ds/security/base/lsa/crypt/dll/response.c",
]

CFLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
	"-DLANGUAGE_C",
	"-D_ADVAPI32_",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-visibility",
	"-Wno-comment",
]


def esc(s: str) -> str:
	return s.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def qflags(flags: list[str]) -> str:
	return " ".join(shlex.quote(f).replace("$", "$$") for f in flags)


def main() -> int:
	if not (LIB_DIR / "kernl32p.lib").exists():
		print("[advapi32] build win32/build_win32_base.py first", file=sys.stderr)
		return 1

	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	adv_layer = stage_component(HARNESS_DIR, XP_ROOT, "advapi32")
	crypt_sources = [
		(adv_layer / rel) if (adv_layer / rel).exists() else (XP_ROOT / rel)
		for rel in CRYPT_RELS
	] + [HARNESS_DIR / "ksecdd/rsa32k.c"]
	incs = [
		GEN_DIR / "inc",
		SRC_DIR / "base/ntos/inc",
		SRC_DIR / "public/internal/base/inc",
		XP_ROOT / "public/internal/ds/inc",
		XP_ROOT / "public/internal/ds/inc/crypto",
		XP_ROOT / "ds/security/base/lsa/crypt/dll",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
	]
	cflags = CFLAGS + [f"-I{d}" for d in incs]
	lflags = [
		"/machine:ppc",
		"/nodefaultlib",
		"/dll",
		"/subsystem:windows,5.01",
		"/version:5.01",
		"/base:0x77DD0000",
		"/entry:DllMain",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/merge:.reldata=.rdata",
		f"/def:{ADV_DIR / 'advapi32.def'}",
		f"/implib:{LIB_DIR / 'advapi32.lib'}",
	]
	sources = [ADV_DIR / "advapi32_min.c", ADV_DIR / "rpcss.c"]
	objects = [OBJ_DIR / f"{s.stem}.obj" for s in sources]
	crypt_objs = [OBJ_DIR / f"crypt_{s.stem}.obj" for s in crypt_sources]
	out_dll = OUT_DIR / "advapi32.dll"
	libs = " ".join(esc(str(LIB_DIR / name)) for name in (
		"kernl32p.lib", "ntdll.lib", "libcntpr.lib",
	))

	lines = [
		"ninja_required_version = 1.5",
		f"clang = {CLANG}",
		f"lld_link = {LLD_LINK}",
		f"cflags = {qflags(cflags)}",
		f"lflags = {qflags(lflags)}",
		"",
		"rule cc",
		"  command = $clang $cflags $extra -MD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
		"rule link",
		"  command = $lld_link $lflags /out:$out $in $libs",
		"  description = LINK $out",
		"",
		*(f"build {esc(str(obj))}: cc {esc(str(src))}" for obj, src in zip(objects, sources, strict=True)),
	]
	for co, cs in zip(crypt_objs, crypt_sources, strict=True):
		lines.append(f"build {esc(str(co))}: cc {esc(str(cs))}")
		if cs.name in ("block.c", "owf.c"):
			lines.append("  extra = -DKMODE")
	all_objs = " ".join(esc(str(p)) for p in [*objects, *crypt_objs])
	lines += [
		f"build {esc(str(out_dll))}: link {all_objs} | {esc(str(ADV_DIR / 'advapi32.def'))} {libs}",
		f"  libs = {libs}",
		f"default {esc(str(out_dll))}",
	]
	(ADV_DIR / "build.ninja").write_text("\n".join(lines) + "\n")
	rc = subprocess.run(["ninja", "-C", str(ADV_DIR)]).returncode
	if rc == 0:
		print(f"[advapi32] OK {out_dll} ({out_dll.stat().st_size:,} bytes)")
	return rc


if __name__ == "__main__":
	sys.exit(main())
