"""Self-registration paths in the PowerXP SOFTWARE hive."""

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import mk_system_hive as hive


class SelfRegistrationTests(unittest.TestCase):
	def test_webbrowser_inproc_path(self):
		inf = Path(self.enterContext(tempfile.TemporaryDirectory())) / "selfreg.inx"
		inf.write_text(
			"[RegControls]\n"
			'HKCR,"CLSID\\Browser\\InProcServer32",,,"%_MOD_PATH%"\n'
			'HKCR,"CLSID\\Browser\\InProcServer32",ThreadingModel,,Apartment\n'
		)
		for module, kind in (
			(r"%SystemRoot%\system32\shdocvw.dll", hive.REG_EXPAND_SZ),
			(r"C:\WINDOWS\system32\shdocvw.dll", hive.REG_SZ),
		):
			with self.subTest(module=module):
				root = {}
				hive._apply_selfreg_inx(root, inf, module, ["RegControls"])
				server = root["Classes"]["CLSID"]["Browser"]["InProcServer32"]
				self.assertEqual(server[""], (kind, hive.utf16le_z(module)))
				self.assertEqual(server["ThreadingModel"], (hive.REG_SZ, hive.utf16le_z("Apartment")))
