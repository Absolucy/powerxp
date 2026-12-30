"""Regression tests for GUI-only services."""
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import boot_qemu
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


class PersistenceLogTests(unittest.TestCase):
	@staticmethod
	def _sample_log(*, sid: int, persist_line: str, boot_ok_line: str, extra: str = "") -> str:
		return "\n".join([
			"[tcpip] ready",
			"[winlogon] services.exe started pid=204",
			"[winlogon] lsass.exe started pid=212",
			"[services] XP Service Controller PID 204",
			"[lsasrv] SRM 0x00000001",
			"[lsasrv] DbInit1 0x00000000",
			"[lsasrv] RPCInit 0x00000000",
			"[lsasrv] LpcThread 0x00000000",
			"[lsasrv] RpcListen 0x00000000",
			"[lsasrv] DbInit2 0x00000000",
			"[lsass] LsapInitLsa 0x00000000",
			"[samsrv] SampInitialize 0x00000000",
			"[lsass] SamIInitialize 0x00000000",
			"[services] SamSs state=4 error=0",
			"[svctest] controller pid 324",
			"[winlogon] SCM ready, SamSs running in lsass.exe pid=212",
			boot_ok_line,
			"[winlogon] shell started pid=360",
			"[svctest] SamSs running pid 212",
			"[svctest] KSecDD RNG+EncMem OK 0",
			f"[svctest] local policy SID last component {sid}",
			"[svctest] LSA private secret roundtrip OK 0",
			"[svctest] LsaLookupSids OK 2",
			"[svctest] secur32 Negotiate package id 0",
			"[svctest] SAM domains 2",
			"[svctest] LsaLookupNames Administrator rid 500",
			"[svctest] SAM user+alias lifecycle OK 1000",
			persist_line,
			"[svctest] worker pid 380",
			"[services] PowerXpWorker state=4 error=0",
			"[svctest] received stop in pid 380",
			"[services] PowerXpWorker state=1 error=0",
			"[svctest] PASS 0",
			"[services] PowerXpTest state=1 error=0",
			extra,
		]) + "\n"

	def test_persistence_check_accepts_matching_boots(self):
		b1 = self._sample_log(
			sid=839522115,
			persist_line="[svctest] persist seeded user rid 1002",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK (already LKG)",
			extra="[svctest] clean shutdown 0",
		)
		b2 = self._sample_log(
			sid=839522115,
			persist_line="[svctest] persist verified user rid 1002",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK",
		)
		boot_qemu.check_persistence(b1, b2)

	def test_persistence_check_rejects_sid_or_rid_mismatch(self):
		b1 = self._sample_log(
			sid=839522115,
			persist_line="[svctest] persist seeded user rid 1002",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK (already LKG)",
			extra="[svctest] clean shutdown 0",
		)
		bad_sid = self._sample_log(
			sid=999999999,
			persist_line="[svctest] persist verified user rid 1002",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK",
		)
		with self.assertRaises(ValueError):
			boot_qemu.check_persistence(b1, bad_sid)

		bad_rid = self._sample_log(
			sid=839522115,
			persist_line="[svctest] persist verified user rid 1005",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK",
		)
		with self.assertRaises(ValueError):
			boot_qemu.check_persistence(b1, bad_rid)
