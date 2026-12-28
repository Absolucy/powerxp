#!/usr/bin/env python3
"""Clang/LLVM builder for lightweight SNTP w32time.dll on Windows XP SP1 PowerPC."""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

NET_DIR = Path(__file__).resolve().parent
HARNESS_DIR = NET_DIR.parent
sys.path.insert(0, str(HARNESS_DIR / "ie"))

from ie_common import (
	BASE_DEFINES,
	CLANG,
	COMMON_WARNINGS,
	LIB_DIR,
	LLD_LINK,
	OUT_DIR,
	standard_sdk_includes,
	verify_imports,
)


def main() -> None:
	obj_dir = NET_DIR / "um_obj/w32time"
	obj_dir.mkdir(parents=True, exist_ok=True)
	obj = obj_dir / "w32time.obj"

	cflags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2", "-std=gnu99",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DLANGUAGE_C",
		*COMMON_WARNINGS,
		f"-I{HARNESS_DIR / 'ie/tls/compat_inc'}",
		*standard_sdk_includes(),
	]
	subprocess.run([str(CLANG), *cflags, "-c", str(NET_DIR / "w32time.c"), "-o", str(obj)], check=True)

	out_dll = OUT_DIR / "w32time.dll"
	out_lib = LIB_DIR / "w32time.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73100000", "/entry:DllMain",
		f"/def:{NET_DIR / 'w32time.def'}",
		f"/out:{out_dll}",
		f"/implib:{out_lib}",
		str(obj),
		str(LIB_DIR / "ws2_32.lib"),
		str(LIB_DIR / "advapi32.lib"),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(out_dll)
	print(f"[ok] w32time.dll ({out_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in w32time.dll: {missing}")


if __name__ == "__main__":
	main()
