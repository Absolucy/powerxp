#!/usr/bin/env python3
"""Build the optional native BootExecute storage test after build_usermode.py."""

import subprocess
import sys
from pathlib import Path

TESTS = Path(__file__).resolve().parent
sys.path.insert(0, str(TESTS.parent / "usermode"))
import build_usermode as um


def main() -> None:
	obj = um.OUT_DIR / "stortest.obj"
	out = um.OUT_DIR / "stortest.exe"
	subprocess.run([
		um.CLANG, *um.BASE_C_FLAGS, *um.include_flags(), "-Werror=implicit-function-declaration",
		"-c", TESTS / "stortest.c", "-o", obj,
	], check=True)
	subprocess.run([
		um.LLD_LINK, "/machine:ppc", "/nodefaultlib", "/subsystem:native,5.01", "/version:5.01",
		"/base:0x01000000", "/entry:NtProcessStartup", "/dynamicbase:no", "/nxcompat:no",
		"/tsaware:no", "/merge:.reldata=.rdata", f"/out:{out}", obj, um.OUT_NTDLL_LIB,
	], check=True)
	print(f"[stortest] built {out} ({out.stat().st_size:,} bytes)")


if __name__ == "__main__":
	main()
