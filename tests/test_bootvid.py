"""Test the boot video driver without the XP source tree or a guest."""

import subprocess
import tempfile
import unittest
from pathlib import Path


class BootVideoTests(unittest.TestCase):
	def test_boot_animation_and_handoff(self):
		with tempfile.TemporaryDirectory() as tmp:
			# The harness supplies the types and functions from these headers.
			for name in ("ntos.h", "bootvid.h", "runtime.h"):
				(Path(tmp) / name).touch()
			source = Path(__file__).with_name("bootvid_host.c")
			binary = Path(tmp) / "bootvid-test"
			subprocess.run(["cc", "-std=c11", "-Wall", "-Werror", "-I", tmp, source, "-o", binary], check=True)
			subprocess.run([binary], check=True, cwd=tmp)
