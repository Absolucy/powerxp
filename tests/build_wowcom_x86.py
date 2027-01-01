#!/usr/bin/env python3
"""Build the original x86 COM cross-process test for WOWPPC."""

from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
HERE = Path(__file__).resolve().parent
OUT = ROOT / "out/wowcom_x86.exe"


def main() -> None:
	compiler = shutil.which("i686-w64-mingw32-gcc")
	if compiler is None:
		raise SystemExit("Install the i686-w64-mingw32-gcc cross compiler")
	subprocess.run(
		[
			compiler, "-std=gnu11", "-Os", "-Wall", "-Wextra", "-fno-stack-protector",
			"-nostdlib", "-Wl,--entry=_WinMainCRTStartup@0",
			"-Wl,--subsystem,console", "-o", str(OUT),
			str(HERE / "wowcom_x86.c"), "-lole32", "-lkernel32", "-lgcc",
		],
		check=True,
	)
	print(f"[wowcom] {OUT} ({OUT.stat().st_size:,} bytes)")


if __name__ == "__main__":
	main()
