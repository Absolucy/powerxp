"""BYOND USB image checks using a tiny stand-in archive."""

import hashlib
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
from zipfile import ZipFile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import build_usb
import byond506
from mk_system_hive import REG_SZ, utf16le_z


class ByondImageTests(unittest.TestCase):
	def setUp(self):
		self.work = Path(self.enterContext(tempfile.TemporaryDirectory()))
		self.archive = self.work / "app.zip"

	def test_must_have_wowppc_and_new_windows_tree(self):
		for kwargs in ({"include_wowppc": False}, {"use_ramdisk": True}):
			with self.subTest(kwargs), self.assertRaisesRegex(ValueError, "WOWPPC"):
				build_usb.build_usb_image(self.work / "out.img", 192, byond_zip=self.archive, **kwargs)

	def test_wrong_archive_cannot_execute(self):
		self.archive.write_bytes(b"unrecognized version")
		with patch.object(subprocess, "run") as run, self.assertRaisesRegex(ValueError, "506.1251"):
			byond506.prepare(self.archive, Path("wx86-aot"), self.work)
		run.assert_not_called()

	def test_translate_only_original_modules(self):
		with ZipFile(self.archive, "w") as release:
			for name in ("dm.exe", "byondcore.dll", "trace.bat"):
				release.writestr("byond/bin/" + name, b"x86")

		def translate(args, *, check):
			self.assertTrue(check)
			self.assertEqual(args[:-1], [Path("wx86-aot"), "--wowppc", "--mcpu", "750"])
			Path(str(args[-1]) + ".aot.dll").write_bytes(b"PowerPC")

		digest = hashlib.sha256(self.archive.read_bytes()).hexdigest()
		with (
			patch.object(byond506, "ARCHIVE_SHA256", digest),
			patch.object(byond506, "build_world") as build_world,
			patch.object(subprocess, "run", side_effect=translate),
		):
			app = byond506.prepare(self.archive, Path("wx86-aot"), self.work)
		build_world.assert_called_once_with(app / "bin", app / "demo")
		files = sorted(f.name for f in (app / "bin").glob("*.aot.dll"))
		self.assertEqual(files, ["byondcore.dll.aot.dll", "dm.exe.aot.dll"])

	def test_file_associations_quote_paths(self):
		keys = byond506.software_keys()
		self.assertEqual(keys["Dantom"]["BYOND"]["installpath"], (REG_SZ, utf16le_z(byond506.INSTALL)))
		classes = keys["Classes"]
		for ext, app in (("dmb", "dreamseeker"), ("dme", "dreammaker"), ("dm", "dreammaker")):
			progid = classes["." + ext][""][1].decode("utf-16le").rstrip("\0")
			cmd = classes[progid]["shell"]["open"]["command"][""]
			self.assertEqual(cmd, (REG_SZ, utf16le_z(rf'"C:\Program Files\BYOND\bin\{app}.exe" "%1"')))

	def test_desktop_and_start_menu_links(self):
		img = self.work / "fat.img"
		img.write_bytes(bytes(39) + struct.pack("<I", 0x01234567))
		links = {}

		def copy(part, path, dest):
			links[dest] = path.read_bytes()

		with patch.object(byond506, "mcopy", side_effect=copy), patch.object(subprocess, "run"):
			byond506.install(img, self.work / "byond")

		users = "::/Documents and Settings/All Users"
		for name in ("BYOND", "Dream Maker", "Dream Daemon", "Dream Seeker", "BYOND 506 Demo"):
			lnk = links[f"{users}/Desktop/{name}.lnk"]
			self.assertEqual(lnk, links[f"{users}/Start Menu/Programs/BYOND 506.1251/{name}.lnk"])
			is_demo = name == "BYOND 506 Demo"
			self.assertEqual(bool(lnk[20] & 0x20), is_demo)
			self.assertTrue(lnk[20] & 0x40)
			info = 78 + struct.unpack_from("<H", lnk, 76)[0]
			volume = info + struct.unpack_from("<I", lnk, info + 12)[0]
			self.assertEqual(struct.unpack_from("<I", lnk, volume + 8)[0], 0x01234567)
			pos = info + struct.unpack_from("<I", lnk, info)[0]
			exe = "dreamseeker" if is_demo else name.replace(" ", "").lower()
			fields = [byond506.INSTALL]
			if is_demo:
				fields.append(f'"{byond506.DEMO}"')
			fields.append(rf"{byond506.INSTALL}\bin\{exe}.exe")
			for value in fields:
				field = struct.pack("<H", len(value)) + value.encode("utf-16le")
				self.assertEqual(lnk[pos:pos + len(field)], field)
				pos += len(field)
