"""Offline package checks. No downloads or XP build required."""

import hashlib
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import build_disk
import byond506
import download
import mk_system_hive as hive
import packages
import sevenzip


class PackageTests(unittest.TestCase):
	def setUp(self):
		self.work = Path(self.enterContext(tempfile.TemporaryDirectory()))
		self.folder = self.work / "7-Zip"
		self.folder.mkdir()

	def prepare(self):
		with patch.object(sevenzip, "build", return_value=self.folder):
			return packages.prepare()

	def test_cache_checks_pinned_content_offline(self):
		cache = self.work / "downloads"
		cache.mkdir()
		source = cache / "source.tar.gz"
		source.write_bytes(b"source")
		digest = hashlib.sha256(source.read_bytes()).hexdigest()
		with patch.object(download, "OUT", self.work), patch.object(download, "urlopen") as fetch:
			self.assertEqual(download.download(source.name, "", digest), source)
			source.write_bytes(b"wrong release")
			with self.assertRaisesRegex(ValueError, "SHA-256"):
				download.download(source.name, "", digest)
			fetch.assert_not_called()

	def test_shell_registration_and_byond_coexist(self):
		bundle = self.prepare()
		self.assertEqual(bundle.paths, (sevenzip.INSTALL,))
		hive._merge_tree(bundle.software, byond506.software_keys())
		classes = bundle.software["Classes"]
		self.assertIn(".dmb", classes)
		self.assertNotIn(".exe", classes)
		for ext in ("7z", "zip", "rar", "tar", "gz", "xz"):
			progid = "7-Zip." + ext
			self.assertEqual(classes["." + ext][""], (hive.REG_SZ, hive.utf16le_z(progid)))
			command = classes[progid]["shell"]["open"]["command"][""]
			self.assertEqual(command, (hive.REG_SZ, hive.utf16le_z(r'"C:\Program Files\7-Zip\7zFM.exe" "%1"')))
		server = classes["CLSID"][sevenzip.CLSID]["InprocServer32"]
		self.assertEqual(server[""][1], hive.utf16le_z(r"C:\Program Files\7-Zip\7-zip.dll"))
		for key, handler in (
			("*", "ContextMenu"),
			("Folder", "ContextMenu"),
			("Directory", "DragDrop"),
			("Drive", "DragDrop"),
		):
			clsid = classes[key]["shellex"][handler + "Handlers"]["7-Zip"][""]
			self.assertEqual(clsid, (hive.REG_SZ, hive.utf16le_z(sevenzip.CLSID)))

	def test_files_and_shortcuts_on_fat(self):
		image = self.work / "test.fat"
		with image.open("wb") as out:
			out.truncate(16 * 1024 * 1024)
		subprocess.run(["mkfs.fat", "-F", "16", "-i", "00112233", image], check=True, capture_output=True)
		users = "::/Documents and Settings/All Users"
		menu = users + "/Start Menu/Programs"
		for directory in ("::/Documents and Settings", users, users + "/Desktop", users + "/Start Menu", menu):
			build_disk.mmd(str(image), directory)
		(self.folder / "7zFM.exe").write_bytes(b"test")
		build_disk.install_packages(str(image), self.prepare(), self.work / "shortcut.lnk")

		def read(path):
			return subprocess.check_output(["mtype", "-i", image, path])

		self.assertEqual(read("::/Program Files/7-Zip/7zFM.exe"), b"test")
		link = read(menu + "/7-Zip/7-Zip File Manager.lnk")
		self.assertEqual(link, read(users + "/Desktop/7-Zip File Manager.lnk"))
		self.assertIn(struct.pack("<I", 0x00112233), link)
		self.assertIn(hive.utf16le_z(sevenzip.FM), link)
		self.assertIn(r"Help\start.htm".encode("utf-16le"), read(menu + "/7-Zip/7-Zip Help.lnk"))

	def test_empty_bundle_requires_no_files(self):
		build_disk.install_packages("no-image", packages.Bundle(), self.work / "unused")

	def test_built_distribution_is_native(self):
		dist = download.OUT / "7zip-26.06/7-Zip"
		if not dist.is_dir():
			self.skipTest("Build third_party/packages.py to check the installed distribution")
		binaries = {path for path in dist.rglob("*") if path.suffix.lower() in (".dll", ".exe", ".sfx")}
		self.assertEqual(
			{str(path.relative_to(dist)) for path in binaries},
			{
				"7z.exe",
				"7zFM.exe",
				"7zG.exe",
				"7z.dll",
				"7-zip.dll",
				"7z.sfx",
				"7zCon.sfx",
			},
		)
		for path in binaries:
			with self.subTest(file=path.name):
				data = path.read_bytes()
				(pe,) = struct.unpack_from("<I", data, 0x3C)
				self.assertEqual(struct.unpack_from("<4sH", data, pe), (b"PE\0\0", 0x1F0))
		for name in (
			"Help/start.htm",
			"Help/fm/index.htm",
			"Lang/en.ttt",
			"License.txt",
			"copying.txt",
			"unRarLicense.txt",
		):
			self.assertTrue((dist / name).is_file(), name)
