"""Host-side tests for qemu_boot/g4.py remote input and capture CLI."""
import socket
import string
import sys
import tempfile
import threading
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "qemu_boot"))
import g4


class FakeRemInputServer:
	"""Minimal loopback stand-in for reminput.exe."""

	def __init__(self, width=1024, height=768):
		self.width = width
		self.height = height
		self.cursor = [512, 384]
		self.files: dict[str, bytes] = {}
		self.procs: list[tuple[int, int, int, int, str]] = [
			(4, 0, 12, 240, "System"),
			(368, 220, 6, 4096, "explorer.exe"),
			(512, 368, 1, 1024, "notepad.exe"),
		]
		self.killed: list[int] = []
		self.received: list[str] = []
		self.sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
		self.sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
		self.sock.bind(("127.0.0.1", 0))
		self.sock.listen(4)
		self.port = self.sock.getsockname()[1]
		self._stop = False
		self._thread = threading.Thread(target=self._serve, daemon=True)
		self._thread.start()

	def _serve(self):
		while not self._stop:
			try:
				conn, _ = self.sock.accept()
			except OSError:
				break
			with conn:
				fp = conn.makefile("rwb", buffering=0)
				while True:
					line = fp.readline()
					if not line:
						break
					cmd = line.decode("ascii").strip()
					self.received.append(cmd)
					if cmd == "PING":
						fp.write(f"OK {self.width} {self.height} {self.cursor[0]} {self.cursor[1]}\n".encode())
					elif cmd.startswith("MOVE "):
						_, sx, sy = cmd.split()
						self.cursor = [int(sx), int(sy)]
						fp.write(f"OK {self.cursor[0]} {self.cursor[1]}\n".encode())
					elif cmd.startswith("PUT ") or cmd.startswith("REPLACE "):
						verb, rest = cmd.split(" ", 1)
						sz_s, path = rest.split(" ", 1)
						size = int(sz_s)
						fp.write(b"READY\n")
						data = b""
						while len(data) < size:
							chunk = fp.read(size - len(data))
							if not chunk:
								break
							data += chunk
						if verb == "REPLACE" and path in self.files:
							bak = path + ".bak"
							self.files[bak] = self.files[path]
							self.files[path] = data
							fp.write(f"OK {len(data)} {bak}\n".encode())
						else:
							self.files[path] = data
							fp.write(f"OK {len(data)}\n".encode())
					elif cmd.startswith("GET "):
						path = cmd[4:]
						if path not in self.files:
							fp.write(b"ERR open 2\n")
						else:
							data = self.files[path]
							fp.write(f"OK {len(data)}\n".encode())
							fp.write(data)
					elif cmd == "PS":
						body = "".join(
							f"{p} {pp} {t} {m} {n}\n" for p, pp, t, m, n in self.procs
						).encode("utf-8")
						fp.write(f"OK {len(body)}\n".encode())
						fp.write(body)
					elif cmd.startswith("START "):
						fp.write(b"OK 999\n")
					elif cmd.startswith("EXEC "):
						_, _, rest = cmd.split(" ", 2)
						body = f"ran:{rest}\n".encode("utf-8")
						code = 7 if "fail" in rest else 0
						fp.write(f"OK {code} {len(body)}\n".encode())
						fp.write(body)
					elif cmd.startswith("KILL "):
						pid = int(cmd.split()[1])
						self.killed.append(pid)
						fp.write(b"OK\n")
					elif cmd == "QUIT":
						fp.write(b"OK\n")
						break
					else:
						fp.write(b"OK\n")

	def close(self):
		self._stop = True
		self.sock.close()


class G4Tests(unittest.TestCase):
	def setUp(self):
		self.server = FakeRemInputServer(1024, 768)
		self.addCleanup(self.server.close)
		self.enterContext(patch.object(g4.time, "sleep"))

	def run_g4(self, *args):
		argv = ["g4.py", "--host", "127.0.0.1", "--port", str(self.server.port), *args]
		with patch.object(sys, "argv", argv):
			g4.main()

	def test_win32k_absolute_mouse_formula_is_exact(self):
		# Mirrors reminput.c and win32k ntinput.c GetMouseCoord ((dx * cx) >> 16).
		for dim in (640, 800, 1024, 1280, 1366, 1600, 1920):
			for x in range(dim):
				dx = (x * 65536 + dim - 1) // dim
				self.assertLessEqual(dx, 0xFFFF)
				self.assertEqual((dx * dim) >> 16, x)

	def test_chord_and_type_mapping(self):
		for ch in string.printable.rstrip() + " \t\n":
			chord = g4.CHAR_MAP[ch]
			self.assertTrue(g4.parse_chord(chord))
		self.assertEqual(g4.parse_chord("meta_l-r"), [(0x5B, 0x5B, True), (0x52, 0x13, False)])
		self.assertEqual(g4.parse_chord("ctrl-shift-esc"), [(0xA2, 0x1D, False), (0xA0, 0x2A, False), (0x1B, 0x01, False)])
		with self.assertRaises(ValueError):
			g4.parse_chord("bogus")

	def test_key_press_and_reverse_release(self):
		self.run_g4("key", "meta_l-r")
		self.assertEqual(
			self.server.received,
			[
				"KEY down 5b 5b 1",
				"KEY down 52 13 0",
				"KEY up 52 13 0",
				"KEY up 5b 5b 1",
				"QUIT",
			],
		)

	def test_type_ascii_and_unicode(self):
		self.run_g4("type", "A!\u00e9", "--enter")
		self.assertEqual(
			self.server.received,
			[
				"KEY down a0 2a 0", "KEY down 41 1e 0", "KEY up 41 1e 0", "KEY up a0 2a 0",
				"KEY down a0 2a 0", "KEY down 31 2 0", "KEY up 31 2 0", "KEY up a0 2a 0",
				"UNI e9",
				"KEY down d 1c 0", "KEY up d 1c 0",
				"QUIT",
			],
		)

	def test_click_with_capture_scaling(self):
		self.run_g4("click", "right", "--at", "1919", "1079", "--from", "1920x1080")
		self.assertEqual(
			self.server.received,
			[
				"PING",
				"MOVE 1023 767",
				"BTN right down",
				"BTN right up",
				"QUIT",
			],
		)

	def test_drag_releases_button_on_error(self):
		with patch.object(g4.RemInputClient, "move", side_effect=[(10, 20), ValueError("boom")]):
			with self.assertRaises(ValueError):
				self.run_g4("drag", "10", "20", "100", "200")
		self.assertIn("BTN left down", self.server.received)
		self.assertIn("BTN left up", self.server.received)

	def test_shot_invokes_ffmpeg_and_retries_black_resync_frame(self):
		with tempfile.TemporaryDirectory() as root:
			out = Path(root) / "cap.png"
			calls = []

			def fake_run(cmd, **kwargs):
				calls.append(cmd)
				out.write_bytes(b"\x89PNG" + b"\x00" * (8000 if len(calls) == 1 else 20000))
				return Mock(returncode=0, stdout="", stderr="")

			with patch.object(g4.subprocess, "run", side_effect=fake_run):
				self.run_g4("--video", "/dev/video9", "shot", str(out), "--warmup", "0.5")
				self.assertEqual(len(calls), 2)
				self.assertIn("/dev/video9", calls[0])
				self.assertIn("0.5", calls[0])
				self.assertIn("2", calls[1])
				self.assertEqual(calls[1][-1], str(out))

	def test_push_and_pull_roundtrip(self):
		payload = bytes(range(256)) * 200
		with tempfile.TemporaryDirectory() as root:
			src = Path(root) / "blob.bin"
			src.write_bytes(payload)
			self.run_g4("push", str(src), r"C:\Program Files\test blob.bin")
			self.assertEqual(self.server.files[r"C:\Program Files\test blob.bin"], payload)

			src2 = Path(root) / "blob2.bin"
			src2.write_bytes(b"updated")
			self.run_g4("push", "--replace", str(src2), r"C:\Program Files\test blob.bin")
			self.assertEqual(self.server.files[r"C:\Program Files\test blob.bin"], b"updated")
			self.assertEqual(self.server.files[r"C:\Program Files\test blob.bin.bak"], payload)

			dst_dir = Path(root) / "out"
			dst_dir.mkdir()
			self.run_g4("pull", r"C:\Program Files\test blob.bin.bak", str(dst_dir))
			self.assertEqual((dst_dir / "test blob.bin.bak").read_bytes(), payload)

			with self.assertRaises(ValueError):
				self.run_g4("pull", r"C:\missing.bin", str(Path(root) / "nope.bin"))
			self.assertFalse((Path(root) / "nope.bin").exists())

	def test_ps_run_exec_and_kill(self):
		self.run_g4("ps")
		self.run_g4("run", "notepad.exe")
		self.run_g4("exec", "echo", "hi")
		with self.assertRaises(SystemExit) as cm:
			self.run_g4("exec", "--raw", "fail.exe")
		self.assertEqual(cm.exception.code, 7)
		self.run_g4("kill", "notepad.exe", "368")
		self.assertEqual(self.server.killed, [512, 368])
		self.assertIn("START notepad.exe", self.server.received)
		self.assertIn("EXEC 30000 cmd.exe /c echo hi", self.server.received)
		self.assertIn("EXEC 30000 fail.exe", self.server.received)
