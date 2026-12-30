"""PowerXP must not combine SP1 Win32 structures with SP3 guest DLLs."""

import shutil
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import build_disk as disk


class SysWow32Tests(unittest.TestCase):
	def setUp(self):
		self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
		self.cache = self.root / "syswow32"
		self.cache.mkdir()
		# The old cache already had the right file count, including an msafd alias.
		for name in disk.SYSWOW32_FILES:
			(self.cache / name).write_bytes(b"old")
		self.iso = self.root / "xp.iso"

	def test_legacy_cache_is_not_an_offline_fallback(self):
		with self.assertRaises(FileNotFoundError):
			disk.ensure_syswow32(self.cache, self.iso)

	def test_pre_extracted_core_must_match_sp1(self):
		for name in ("ntdll.dll", "kernel32.dll", "user32.dll", "gdi32.dll"):
			(self.cache / name).write_bytes(struct.pack("<8H", 0x04BD, 0xFEEF, 0, 1, 1, 5, 1106, 2600))
		with self.assertRaisesRegex(ValueError, "msafd"):
			disk.check_syswow32(self.cache)
		(self.cache / "msafd.dll").write_bytes(b"MSWSOCK.WSPStartup")
		(self.cache / "ntdll.dll").rename(self.cache / "NTDLL.DLL")
		self.assertIn(self.cache / "NTDLL.DLL", disk.check_syswow32(self.cache))
		(self.cache / "user32.dll").write_bytes(b"wrong version")
		with self.assertRaisesRegex(ValueError, "user32.dll"):
			disk.check_syswow32(self.cache)

	def test_missing_iso_members_cannot_come_from_old_cache(self):
		self.iso.touch()
		with patch.object(disk.subprocess, "run"), self.assertRaisesRegex(FileNotFoundError, "MSAFD.DL_"):
			disk.ensure_syswow32(self.cache, self.iso)
		self.assertEqual((self.cache / "ntdll.dll").read_bytes(), b"old")

	@unittest.skipUnless(
		disk.DEFAULT_XP_X86_ISO.is_file() and shutil.which("7z") and shutil.which("cabextract"),
		"XP SP1 CD and extraction tools required",
	)
	def test_sp1_media_replaces_legacy_cache_and_restores_missing_files(self):
		self.iso.symlink_to(disk.DEFAULT_XP_X86_ISO)
		disk.ensure_syswow32(self.cache, self.iso)
		self.assertTrue(all((self.cache / name).read_bytes()[:2] == b"MZ" for name in disk.SYSWOW32_FILES))
		msafd = self.cache / "msafd.dll"
		self.assertIn(b"MSWSOCK.WSPStartup", msafd.read_bytes())
		with patch.object(disk.subprocess, "run") as run:
			disk.ensure_syswow32(self.cache, self.iso)
			run.assert_not_called()
		other = self.root / "other.iso"
		other.touch()
		with patch.object(disk.subprocess, "run"), self.assertRaises(FileNotFoundError):
			disk.ensure_syswow32(self.cache, other)
		self.assertEqual(disk.ensure_syswow32(self.cache, None), self.cache)
		msafd.unlink()
		(self.cache / "extra.dll").touch()
		disk.ensure_syswow32(self.cache, self.iso)
		self.assertIn(b"MSWSOCK.WSPStartup", msafd.read_bytes())
		self.assertEqual(disk.ensure_syswow32(self.cache, None), self.cache)
