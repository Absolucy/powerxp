#!/usr/bin/env python3
"""Build the full XP SP1 PowerPC LSA/SAM stack: msasn1, cryptdll, secur32, msprivs, samlib, lsasrv, lsass, samsrv, lsaclient."""

from __future__ import annotations

from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent


def main() -> int:
	steps: list[tuple[str, list[str]]] = [
		("build_security_deps.py", sys.argv[1:]),
		("build_samlib.py", sys.argv[1:]),
		("build_samsrv.py", ["--implib-only"]),
		("build_lsasrv.py", sys.argv[1:]),
		("build_samsrv.py", sys.argv[1:]),
		("build_lsaclient.py", sys.argv[1:]),
	]
	for script, extra in steps:
		rc = subprocess.run([sys.executable, "-P", str(HERE / script), *extra]).returncode
		if rc != 0:
			return rc
	return 0


if __name__ == "__main__":
	sys.exit(main())
