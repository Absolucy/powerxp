"""Regression tests for native BootExecute storage checks."""

import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
from uuid import UUID

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import boot_qemu
import build_usb as usb
import build_disk as disk
import mk_system_hive as hive
from check_storage import check_storage

GUID = "5b4d2401-049f-11f2-9394-806d6172696f"
FIRST = (
	"[smss] calling SmpInit...\n"
	"[stortest] checking C:\n"
	rf"[stortest] MountMgr C: \??\Volume{{{GUID}}} ID=12 bytes" "\n"
	"[stortest] NTFS cluster=4096 record=1024\n"
	"[stortest] PASS seeded\n"
)
SECOND = FIRST.replace("seeded", "verified")


class StorageLogTests(unittest.TestCase):
	def test_single_and_paired_boot(self):
		self.assertEqual(check_storage(FIRST), UUID(GUID))
		self.assertEqual(check_storage(FIRST, SECOND), UUID(GUID))
		self.assertEqual(check_storage(FIRST.replace("C:", "D:"), drive="D"), UUID(GUID))

	def test_bad_boot(self):
		for log in [
			"", FIRST + FIRST, FIRST + "[stortest] FAIL\n", FIRST + "[mountmgr] boot fallback\n",
			FIRST.replace("C:", "D:"), FIRST.replace("ID=12", "ID=0"),
			FIRST.replace("MountMgr", "missing"), FIRST.replace("cluster=4096", "cluster=0"),
			FIRST.replace("NTFS", "FAT"), FIRST.replace("seeded", "verified"),
		]:
			with self.subTest(log=log), self.assertRaises(ValueError):
				check_storage(log)

	def test_lost_file_or_mapping(self):
		for log in [FIRST, SECOND.replace(GUID, "6" + GUID[1:]), SECOND.replace("C:", "D:")]:
			with self.subTest(log=log), self.assertRaises(ValueError):
				check_storage(FIRST, log)


class StorageImageTests(unittest.TestCase):
	def setUp(self):
		self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
		self.enterContext(patch.object(disk, "OUT_DIR", self.root))
		self.enterContext(patch.object(hive, "XP_ROOT", self.root))
		self.image = self.root / "test.img"
		for name in ("ntfs.sys", "mountmgr.sys", "macide.sys", "fastfat.sys", "stortest.exe"):
			(self.root / name).touch()

	def test_boot_driver_entries(self):
		with patch.object(hive, "write_hive_from_tree") as write:
			for profile in ("gui", "smss"):
				drivers = disk.boot_driver_services(profile)
				hive.make_xp_system_hive(self.root / "SYSTEM", boot_drivers=drivers)
				services = write.call_args.args[1]["ControlSet001"]["Services"]
				for name, kind, group in [
					("MountMgr", 1, "System Bus Extender"),
					("Ntfs", 2, "Boot File System"),
					("Fastfat", 2, "Boot File System"),
				]:
					service = services[name]
					self.assertEqual(service["Type"], (hive.REG_DWORD, struct.pack("<I", kind)))
					self.assertEqual(service["Start"], (hive.REG_DWORD, bytes(4)))
					self.assertEqual(service["Group"], (hive.REG_SZ, hive.utf16le_z(group)))
					path = rf"system32\drivers\{name.lower()}.sys"
					self.assertEqual(service["ImagePath"], (hive.REG_EXPAND_SZ, hive.utf16le_z(path)))

	def test_storage_test_is_opt_in_and_precedes_ppcprobe(self):
		# Stop at the first hive write, before filesystem tools or QEMU are needed.
		class HiveReady(Exception):
			pass

		with patch.object(hive, "write_hive_from_tree", side_effect=HiveReady) as write:
			for enabled, commands in [(False, ["ppcprobe"]), (True, ["stortest", "ppcprobe"])]:
				with self.assertRaises(HiveReady):
					disk.build_disk(self.image, profile="smss", ntfs=True, storage_test=enabled)
				control = write.call_args.args[1]["ControlSet001"]["Control"]
				self.assertEqual(control["Session Manager"]["BootExecute"],
					(hive.REG_MULTI_SZ, hive.utf16le_multi(commands)))

	def test_invalid_storage_combinations(self):
		with self.assertRaisesRegex(ValueError, "--storage-test"):
			disk.build_disk(self.image, profile="smss", storage_test=True)
		with self.assertRaisesRegex(ValueError, "--storage-test"):
			disk.build_disk(self.image, profile="probe", ntfs=True, storage_test=True)
		with self.assertRaisesRegex(ValueError, "--ntfs"):
			disk.build_disk(self.image, mode="ramdisk", ntfs=True)
		(self.root / "mountmgr.sys").unlink()
		with self.assertRaisesRegex(FileNotFoundError, "mountmgr.sys"):
			disk.build_disk(self.image, ntfs=True)
		self.assertFalse(self.image.exists())

	def test_split_usb_needs_direct_boot_and_drivers(self):
		for kwargs in ({"ntfs": True, "use_ramdisk": True}, {"ntfs": True, "use_zstd": True},
					   {"storage_test": True}):
			with self.subTest(kwargs), self.assertRaisesRegex(ValueError, "--ntfs"):
				usb.build_usb_image(self.image, 144, **kwargs)
		with self.assertRaisesRegex(FileNotFoundError, "macusb.sys"):
			usb.build_usb_image(self.image, 144, ntfs=True)
		self.assertFalse(self.image.exists())

	def test_shutdown_flag_targets_only_ntfs_partition(self):
		def copy(args, *, check):
			self.assertTrue(check)
			tool, volume, flag, path = args
			self.assertEqual(tool, "ntfscp")
			self.assertEqual(path, "/WINDOWS/Temp/poweroff.flg")
			self.assertEqual(Path(flag).read_bytes(), b"")
			self.assertEqual(Path(volume).read_bytes(), b"A" * length)
			Path(volume).write_bytes(b"B" * length)

		length = 1024 * 1024 + 512
		for split, start in ((False, 2048), (True, usb.FAT_START + usb.LOADER_SECTORS)):
			with self.subTest(split=split):
				header = bytearray(512)
				header[:2] = b"ER" if split else bytes(2)
				header[510:] = b"\x55\xaa"
				struct.pack_into("<B3xII", header, 0x1CE + 4, 7, start, length // 512)
				with self.image.open("wb") as f:
					f.write(header)
					f.seek(start * 512)
					f.write(b"A" * length + b"tail")
				with patch.object(boot_qemu.subprocess, "run", side_effect=copy):
					boot_qemu.arm_shutdown(self.image, self.root, usb=split)
				with self.image.open("rb") as f:
					self.assertEqual(f.read(512), header)
					f.seek(start * 512)
					self.assertEqual(f.read(), b"B" * length + b"tail")
