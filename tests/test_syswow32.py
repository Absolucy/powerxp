"""PowerXP SysWOW32 media and native USER32 layout checks."""

import shutil
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import build_disk as disk


def write_pe32(path, base, size, machine=0x14C):
	image = bytearray(0x200)
	image[:2] = b"MZ"
	struct.pack_into("<I", image, 0x3C, 0x80)
	struct.pack_into("<4sH14xH2xH", image, 0x80, b"PE\0\0", machine, 0xE0, 0x10B)
	struct.pack_into("<I", image, 0x98 + 28, base)
	struct.pack_into("<I", image, 0x98 + 56, size)
	path.write_bytes(image)


class SysWow32Tests(unittest.TestCase):
	def setUp(self):
		self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
		self.cache = self.root / "syswow32"
		self.cache.mkdir()
		# The old cache already had the right file count, including an msafd alias.
		for name in disk.SYSWOW32_FILES:
			(self.cache / name).write_bytes(b"old")
		self.iso = self.root / "xp.iso"

	def test_native_user32_must_not_alias_x86_button_proc(self):
		# 0x77D6072C was both a native USER32 descriptor and a branch
		# target in the SP1 x86 button procedure during WM_SETTEXT.
		native = self.root / "user32.dll"
		guest = self.cache / "USER32.DLL"
		write_pe32(native, 0x77CC0000, 0xEE000, machine=0x1F0)
		write_pe32(guest, 0x77D40000, 0x8C000)
		with (
			patch.object(disk, "OUT_DIR", self.root),
			patch.object(disk, "mcopy"),
			patch.object(disk, "mmd"),
			patch.object(disk, "check_syswow32", return_value=[guest]),
		):
			(self.root / "wowppc.dll").touch()
			with self.assertRaisesRegex(ValueError, "0x77CC0000.*overlaps.*USER32.DLL"):
				disk.populate_windows_tree("", self.root, profile="gui", syswow32_dir=self.cache)
			disk.populate_windows_tree("", self.root, profile="win32-base", syswow32_dir=self.cache)
		write_pe32(native, 0x7C700000, 0xEE000, machine=0x1F0)
		disk.check_wowppc_user32(native, [guest])

	def test_other_guest_dlls_can_touch_but_not_overlap_native_user32(self):
		native = self.root / "user32.dll"
		guest = self.cache / "extra.dll"
		write_pe32(native, 0x7C700000, 0xEE000, machine=0x1F0)
		write_pe32(guest, 0x7C6F0000, 0x10000)
		disk.check_wowppc_user32(native, [guest])
		write_pe32(guest, 0x7C6F0000, 0x11000)
		with self.assertRaisesRegex(ValueError, "extra.dll"):
			disk.check_wowppc_user32(native, [guest])

	@unittest.skipUnless(
		(disk.OUT_DIR / "user32.dll").is_file() and all(
			(disk.SYSWOW32_CACHE_DIR / name).is_file() for name in disk.SYSWOW32_FILES
		),
		"Built PowerPC USER32 and XP SP1 x86 cache required",
	)
	def test_built_user32_and_x86_images_have_separate_ranges(self):
		files = disk.check_syswow32(disk.SYSWOW32_CACHE_DIR, complete=True)
		disk.check_wowppc_user32(disk.OUT_DIR / "user32.dll", files)

	def test_legacy_cache_is_not_an_offline_fallback(self):
		with self.assertRaises(FileNotFoundError):
			disk.ensure_syswow32(self.cache, self.iso)

	def write_sp1_core(self):
		for name in ("ntdll.dll", "kernel32.dll", "user32.dll", "gdi32.dll"):
			(self.cache / name).write_bytes(struct.pack("<8H", 0x04BD, 0xFEEF, 0, 1, 1, 5, 1106, 2600))

	def test_pre_extracted_core_must_match_sp1(self):
		self.write_sp1_core()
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

	def test_byond506_pre_extracted_runtime(self):
		self.write_sp1_core()
		(self.cache / "msafd.dll").write_bytes(b"MSWSOCK.WSPStartup")
		for exe in self.cache.glob("*.exe"):
			exe.unlink()
		with self.assertRaisesRegex(FileNotFoundError, "msvcirt.dll.*msacm32.dll"):
			disk.check_syswow32(self.cache, byond506=True)
		for name in disk.SYSWOW32_BYOND506_FILES:
			(self.cache / name.upper()).touch()
		files = disk.check_syswow32(self.cache, byond506=True)
		self.assertIn(self.cache / "SHDOCVW.DLL", files)
		self.assertIn(self.cache / "MSHTML.DLL", files)
		(self.cache / "mfc42.dll").unlink()
		with self.assertRaisesRegex(FileNotFoundError, "mfc42.dll"):
			disk.check_syswow32(self.cache, byond506=True)

	@unittest.skipUnless(
		disk.DEFAULT_XP_X86_ISO.is_file() and shutil.which("7z") and shutil.which("cabextract"),
		"XP SP1 CD and extraction tools required",
	)
	def test_byond506_upgrades_cache_without_changing_standard_images(self):
		self.iso.symlink_to(disk.DEFAULT_XP_X86_ISO)
		disk.ensure_syswow32(self.cache, self.iso)
		# Even a full set of stale extras from another CD must be replaced.
		for name in disk.SYSWOW32_BYOND506_FILES:
			(self.cache / name).write_bytes(b"old")
		with self.assertRaises(FileNotFoundError):
			disk.ensure_syswow32(self.cache, None, byond506=True)
		disk.ensure_syswow32(self.cache, self.iso, byond506=True)
		extra = {self.cache / name for name in disk.SYSWOW32_BYOND506_FILES}
		self.assertTrue(all(f.read_bytes()[:2] == b"MZ" for f in extra))
		base = set(disk.check_syswow32(self.cache, complete=True))
		self.assertTrue(base.isdisjoint(extra))
		self.assertEqual(set(disk.check_syswow32(self.cache, complete=True, byond506=True)), base | extra)
		with patch.object(disk.subprocess, "run") as run:
			disk.ensure_syswow32(self.cache, self.iso)
			disk.ensure_syswow32(self.cache, None, byond506=True)
			run.assert_not_called()
		(self.cache / "msvcirt.dll").unlink()
		disk.ensure_syswow32(self.cache, self.iso, byond506=True)
		self.assertTrue((self.cache / "msvcirt.dll").is_file())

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
