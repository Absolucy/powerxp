#!/usr/bin/env python3
"""Build the original x86 COM cross-process test and TypeLib for WOWPPC."""

from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
HERE = Path(__file__).resolve().parent
REACTOS_ROOT = Path("/home/lucy/Code/sources/misc/reactos")
OUT = ROOT / "out/wowcom_x86.exe"
TLB_OUT = ROOT / "out/wowcom.tlb"


def build_tlb() -> None:
	idl = HERE / "wowcom_tlb.idl"
	if TLB_OUT.exists() and TLB_OUT.stat().st_mtime >= idl.stat().st_mtime:
		return
	subprocess.run(
		[
			"widl", "-m32", "-t", "-o", str(TLB_OUT),
			f"-I{REACTOS_ROOT / 'sdk/include/psdk'}",
			f"-I{REACTOS_ROOT / 'sdk/include/dxsdk'}",
			f"-I{ROOT / 'out'}",
			str(idl),
		],
		check=True,
	)
	print(f"[wowcom] {TLB_OUT} ({TLB_OUT.stat().st_size:,} bytes)")


def main() -> None:
	build_tlb()
	compiler = shutil.which("i686-w64-mingw32-gcc")
	if compiler is None:
		raise SystemExit("Install the i686-w64-mingw32-gcc cross compiler")
	subprocess.run(
		[
			compiler, "-std=gnu11", "-Os", "-Wall", "-Wextra", "-fno-stack-protector",
			"-nostdlib", "-Wl,--entry=_WinMainCRTStartup@0",
			"-Wl,--subsystem,console", "-o", str(OUT),
			str(HERE / "wowcom_x86.c"), "-lole32", "-loleaut32", "-lkernel32", "-lgcc",
		],
		check=True,
	)
	print(f"[wowcom] {OUT} ({OUT.stat().st_size:,} bytes)")


if __name__ == "__main__":
	main()
