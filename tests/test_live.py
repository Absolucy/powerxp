"""Host-side checks for the interactive PowerXP runner."""
import string
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import live


class LiveTests(unittest.TestCase):
	def setUp(self):
		root = self.enterContext(tempfile.TemporaryDirectory())
		self.enterContext(patch.dict(live.os.environ, XDG_RUNTIME_DIR=root))
		self.qmp = self.enterContext(patch.object(live, "SimpleQmp")).return_value
		self.enterContext(patch.object(live.time, "sleep"))

	def run_live(self, *args):
		with patch.object(sys, "argv", ["live.py", *args]):
			live.main()

	def test_type(self):
		live.type_keys(string.printable.rstrip() + " \t\n")
		self.assertEqual(live.type_keys("C:\\a!"), ["shift-c", "shift-semicolon", "backslash", "a", "shift-1"])
		with self.assertRaises(ValueError):
			self.run_live("type", "bad…")
		self.qmp.key.assert_not_called()

	def test_step(self):
		self.run_live("step", "0.1", "meta_l-r", "ret")
		self.assertEqual([c.args for c in self.qmp.cmd.call_args_list], [("cont",), ("stop",)])
		self.assertEqual([c.args for c in self.qmp.key.call_args_list], [("meta_l", "r"), ("ret",)])
		self.qmp.screenshot.assert_called_once()
		self.qmp.close.assert_called_once()

	def test_bad_key_still_pauses(self):
		self.qmp.key.side_effect = ValueError("invalid qcode")
		with self.assertRaises(ValueError):
			self.run_live("step", "1", "bogus")
		self.qmp.cmd.assert_called_with("stop")

	def test_usb_launch(self):
		def launch(cmd, **kwargs):
			Path(cmd[cmd.index("-pidfile") + 1]).write_text("42")
			return Mock(returncode=0)

		with patch.object(live.subprocess, "run", side_effect=launch) as run:
			self.run_live("start", "--usb-disk", "usb.img", "--paused", "--gdb", "1234")
			cmd = run.call_args.args[0]
			self.assertIn("-snapshot", cmd)
			self.assertIn("-S", cmd)
			self.assertIn("usb-storage,drive=usbstick", cmd)
			self.assertEqual(cmd[cmd.index("-nic") + 1], "none")
			self.assertEqual(cmd[cmd.index("-gdb") + 1], "tcp:127.0.0.1:1234")

	def test_wait_across_reads(self):
		with tempfile.TemporaryDirectory() as root:
			case = Path(root)
			(case / "pid").write_text("42")
			(case / "serial.log").write_bytes(b"x" * 65534 + b"ready")
			live.wait_serial(case, b"ready", 1)
			with self.assertRaises(TimeoutError):
				live.wait_serial(case, b"missing", 0)
