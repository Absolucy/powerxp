"""Regression tests for GUI-only services and offline SAM provisioning."""
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import mk_system_hive as hive


class ServiceHiveTests(unittest.TestCase):
	def setUp(self):
		temp = tempfile.TemporaryDirectory()
		self.addCleanup(temp.cleanup)
		root = Path(temp.name)
		self.enterContext(patch.object(hive, "XP_ROOT", root))
		self.write = self.enterContext(patch.object(hive, "write_hive_from_tree"))
		setup = root / "mergedcomponents/setupinfs"
		setup.mkdir(parents=True)
		svc = r"SYSTEM\CurrentControlSet\Services"
		(setup / "hivesys.inx").write_text(
			"[AddReg]\n"
			f'HKLM,"{svc}\\Incomplete\\Security","Security",0x00030003,\\\n'
			f'HKLM,"{svc}\\Driver","ErrorControl",0x00010003,1\n'
			f'HKLM,"{svc}\\Driver","Start",0x00010003,0\n'
			f'HKLM,"{svc}\\RpcSs","Start",0x00010003,2\n'
			f'HKLM,"{svc}\\SamSs","Start",0x00010003,2\n'
			f'HKLM,"{svc}\\SamSs","DependOnService",0x00010000,"RPCSS"\n'
		)

	def services(self, gui=True, test=False):
		subsystems = {"Kmode": (hive.REG_SZ, hive.utf16le_z("win32k.sys"))} if gui else None
		hive.make_xp_system_hive(Path("SYSTEM"), subsystems=subsystems, service_test=test)
		return self.write.call_args.args[1]["ControlSet001"]["Services"]

	def test_gui_service_configuration(self):
		services = self.services()
		self.assertEqual(services["Driver"]["ErrorControl"], (hive.REG_DWORD, struct.pack("<I", 1)))
		for name in ("Driver", "RpcSs", "W32Time"):
			self.assertEqual(services[name]["Start"], (hive.REG_DWORD, struct.pack("<I", 4)))
		sam = services["SamSs"]
		self.assertNotIn("DependOnService", sam)
		self.assertEqual(sam["ImagePath"], (hive.REG_EXPAND_SZ, hive.utf16le_z(r"%SystemRoot%\system32\lsass.exe")))
		self.assertEqual(sam["Type"], (hive.REG_DWORD, struct.pack("<I", 0x20)))
		self.assertEqual(sam["Start"], (hive.REG_DWORD, struct.pack("<I", 2)))
		self.assertNotIn("PowerXpTest", services)
		self.assertNotIn("PowerXpWorker", services)
		self.assertEqual(self.services(gui=False)["SamSs"]["Start"], (hive.REG_DWORD, struct.pack("<I", 4)))

	def test_smoke_services_are_opt_in(self):
		services = self.services(test=True)
		for name, start in (("PowerXpTest", 2), ("PowerXpWorker", 3)):
			self.assertEqual(services[name]["Start"], (hive.REG_DWORD, struct.pack("<I", start)))
			self.assertEqual(services[name]["Type"], (hive.REG_DWORD, struct.pack("<I", 0x10)))

	def test_machine_sid(self):
		random = struct.pack("<III", 123, 456, 789)
		with patch.object(hive.os, "urandom", return_value=random):
			hive.make_xp_sam_hive(Path("SAM"))
		account = self.write.call_args.args[1]["SAM"]["Domains"]["Account"]
		kind, sid = account["PowerXpDomainSid"]
		self.assertEqual(kind, hive.REG_BINARY)
		self.assertEqual(sid, bytes.fromhex("010400000000000515000000") + random)
