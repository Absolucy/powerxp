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
			f'HKLM,"{svc}\\RpcSs\\Parameters","ServiceDll",0x00020002,"%SystemRoot%\\system32\\rpcss.dll"\n'
			f'HKLM,"{svc}\\Eventlog","Start",0x00010003,2\n'
			f'HKLM,"{svc}\\Eventlog\\System","File",0x00020002,"%SystemRoot%\\system32\\config\\SysEvent.Evt"\n'
			f'HKLM,"{svc}\\SamSs","Type",0x00010003,32\n'
			f'HKLM,"{svc}\\SamSs","ImagePath",0x00020002,"%SystemRoot%\\system32\\lsass.exe"\n'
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
		for name in ("Driver", "W32Time"):
			self.assertEqual(services[name]["Start"], (hive.REG_DWORD, struct.pack("<I", 4)))
		sam = services["SamSs"]
		self.assertEqual(sam["DependOnService"], (hive.REG_MULTI_SZ, hive.utf16le_multi(["RPCSS"])))
		for name in ("Eventlog", "RpcSs"):
			self.assertEqual(services[name]["Start"], (hive.REG_DWORD, struct.pack("<I", 2)))
		self.assertEqual(services["RpcSs"]["Parameters"]["ServiceDll"],
		                 (hive.REG_EXPAND_SZ, hive.utf16le_z(r"%SystemRoot%\system32\rpcss.dll")))
		self.assertEqual(services["Eventlog"]["System"]["File"],
		                 (hive.REG_EXPAND_SZ, hive.utf16le_z(r"%SystemRoot%\system32\config\SysEvent.Evt")))
		self.assertNotIn("PowerXpLog", services["Eventlog"])
		self.assertEqual(sam["ImagePath"], (hive.REG_EXPAND_SZ, hive.utf16le_z(r"%SystemRoot%\system32\lsass.exe")))
		self.assertEqual(sam["Type"], (hive.REG_DWORD, struct.pack("<I", 0x20)))
		self.assertEqual(sam["Start"], (hive.REG_DWORD, struct.pack("<I", 2)))
		self.assertNotIn("PowerXpTest", services)
		self.assertNotIn("PowerXpWorker", services)
		base = self.services(gui=False)
		for name in ("SamSs", "Eventlog", "RpcSs"):
			self.assertEqual(base[name]["Start"], (hive.REG_DWORD, struct.pack("<I", 4)))

	def test_smoke_services_are_opt_in(self):
		services = self.services(test=True)
		self.assertIn("PowerXpSource", services["Eventlog"]["PowerXpLog"])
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
			"[services] Eventlog state=4 error=0",
			"[services] RpcSs state=4 error=0",
			"[services] SamSs state=4 error=0",
			"[svctest] controller pid 324",
			"[winlogon] EventLog running pid=204",
			"[winlogon] RpcSs running pid=328",
			"[winlogon] SamSs running pid=212",
			boot_ok_line,
			"[winlogon] shell started pid=360",
			"[svctest] SamSs running pid 212",
			"[svctest] PowerPC unaligned LE fixups OK 1",
			"[svctest] PowerPC VEH dispatch OK 1",
			"[svctest] KSecDD RNG+EncMem OK 0",
			f"[svctest] local policy SID last component {sid}",
			"[svctest] LSA private secret roundtrip OK 0",
			"[svctest] LsaLookupSids OK 2",
			"[svctest] secur32 Negotiate package id 0",
			"[svctest] SAM domains 2",
			"[svctest] LsaLookupNames Administrator rid 500",
			"[svctest] SAM user+alias lifecycle OK 1000",
			persist_line,
			"[svctest] EventLog running pid 204",
			"[svctest] RpcSs running pid 328",
			"[svctest] svchost shared service tests passed, PID 372",
			"[svctest] LSASS Security audit OK 612",
			"[svctest] Application source and SID OK 1",
			"[svctest] EventLog boot and SCM events OK 10",
			"[svctest] EventLog registry and rollover OK 63",
			"[svctest] EventLog notify, Unicode, ANSI, backup and clear OK 1",
			"[svctest] RPC endpoint roundtrip OK 0",
			"[svctest] COM GIT register and revoke OK 3",
			"[svctest] COM marshal and release OK 4",
			"[svctest] COM ROT lifecycle OK 5",
			"[svctest] COM ROT cross-process lookup OK 392",
			"[svctest] COM STA and MTA stream calls OK 500",
			"[svctest] COM activation OK 376",
			"[svctest] COM LocalServer32 OK 384",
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
			extra="[svctest] clean shutdown 0\n[services] Eventlog state=1 error=0",
		)
		b2 = self._sample_log(
			sid=839522115,
			persist_line="[svctest] persist verified user rid 1002",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK",
			extra="[svctest] EventLog persisted record 1\n[svctest] EventLog rollover persisted 63\n[svctest] EventLog clean stop OK 1",
		)
		boot_qemu.check_persistence(b1, b2)
		for old, new in (
			("EventLog running pid 204", "EventLog running pid 208"),
			("RpcSs running pid 328", "RpcSs running pid 204"),
			("RPC endpoint roundtrip OK 0", "RPC endpoint roundtrip failed 1"),
			("EventLog persisted record 1", "EventLog persisted record 2"),
			("EventLog rollover persisted 63", "EventLog rollover persisted 60"),
			("EventLog clean stop OK 1", ""),
		):
			with self.subTest(old=old), self.assertRaises(ValueError):
				boot_qemu.check_persistence(b1, b2.replace(old, new))

	def test_wow_com_markers_are_required_when_requested(self):
		base = self._sample_log(
			sid=839522115,
			persist_line="[svctest] persist seeded user rid 1002",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK (already LKG)",
		)
		with self.assertRaisesRegex(ValueError, "x86-to-PPC"):
			boot_qemu.check_services(base, wow_com=True)
		verified = base + (
			"[svctest] WOWPPC native DispCallFunc OK 1\n"
			"[svctest] WOWPPC x86-to-PPC COM OK 412\n"
			"[svctest] WOWPPC PPC-to-x86 COM OK 416\n"
			"[svctest] WOWPPC x86-to-PPC stream OK 5\n"
			"[svctest] WOWPPC x86-to-PPC dispatch OK 5\n"
			"[svctest] WOWPPC x86-to-PPC dual+record OK 5\n"
			"[svctest] WOWPPC PPC-to-x86 stream OK 1\n"
			"[svctest] WOWPPC PPC-to-x86 dispatch OK 1\n"
			"[svctest] WOWPPC PPC-to-x86 dual+record OK 1\n"
		)
		boot_qemu.check_services(verified, wow_com=True)
		with self.assertRaisesRegex(ValueError, "dispatch OK"):
			boot_qemu.check_services(verified.replace("[svctest] WOWPPC PPC-to-x86 dispatch OK 1\n", ""), wow_com=True)
		with self.assertRaisesRegex(ValueError, "dual\\+record OK"):
			boot_qemu.check_services(verified.replace("[svctest] WOWPPC PPC-to-x86 dual+record OK 1\n", ""), wow_com=True)
		with self.assertRaisesRegex(ValueError, "distinct guest process IDs"):
			boot_qemu.check_services(verified.replace("PPC-to-x86 COM OK 416", "PPC-to-x86 COM OK 412"), wow_com=True)
		with self.assertRaisesRegex(ValueError, "Dead process contained"):
			boot_qemu.check_services(verified + "[services] Dead process contained RpcSs service in state 0x4\n", wow_com=True)

	def test_persistence_check_rejects_sid_or_rid_mismatch(self):
		b1 = self._sample_log(
			sid=839522115,
			persist_line="[svctest] persist seeded user rid 1002",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK (already LKG)",
			extra="[svctest] clean shutdown 0\n[services] Eventlog state=1 error=0",
		)
		bad_sid = self._sample_log(
			sid=999999999,
			persist_line="[svctest] persist verified user rid 1002",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK",
			extra="[svctest] EventLog persisted record 1\n[svctest] EventLog rollover persisted 63\n[svctest] EventLog clean stop OK 1",
		)
		with self.assertRaises(ValueError):
			boot_qemu.check_persistence(b1, bad_sid)

		bad_rid = self._sample_log(
			sid=839522115,
			persist_line="[svctest] persist verified user rid 1005",
			boot_ok_line="[winlogon] NotifyBootConfigStatus OK",
			extra="[svctest] EventLog persisted record 1\n[svctest] EventLog rollover persisted 63\n[svctest] EventLog clean stop OK 1",
		)
		with self.assertRaises(ValueError):
			boot_qemu.check_persistence(b1, bad_rid)
