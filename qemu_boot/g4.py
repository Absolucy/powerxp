#!/usr/bin/env python3
"""Drive a physical PowerXP machine via reminput.exe over TCP and a V4L2 capture card."""

from __future__ import annotations

import argparse
import os
import socket
import subprocess
import sys
import time
from contextlib import closing
from pathlib import Path

DEFAULT_HOST = "10.0.0.241"
DEFAULT_PORT = 5950
DEFAULT_VIDEO = "/dev/v4l/by-id/usb-MACROSILICON_2109-video-index0"

# (vk, scan, extended) using standard Windows virtual-key codes and US AT Set 1 scan codes.
KEY_TABLE: dict[str, tuple[int, int, bool]] = {
	"back": (0x08, 0x0E, False),
	"backspace": (0x08, 0x0E, False),
	"bs": (0x08, 0x0E, False),
	"tab": (0x09, 0x0F, False),
	"ret": (0x0D, 0x1C, False),
	"enter": (0x0D, 0x1C, False),
	"shift": (0xA0, 0x2A, False),
	"shift_l": (0xA0, 0x2A, False),
	"shift_r": (0xA1, 0x36, False),
	"ctrl": (0xA2, 0x1D, False),
	"ctrl_l": (0xA2, 0x1D, False),
	"ctrl_r": (0xA3, 0x1D, True),
	"alt": (0xA4, 0x38, False),
	"alt_l": (0xA4, 0x38, False),
	"alt_r": (0xA5, 0x38, True),
	"pause": (0x13, 0x45, False),
	"caps_lock": (0x14, 0x3A, False),
	"esc": (0x1B, 0x01, False),
	"spc": (0x20, 0x39, False),
	"space": (0x20, 0x39, False),
	"pgup": (0x21, 0x49, True),
	"pgdn": (0x22, 0x51, True),
	"end": (0x23, 0x4F, True),
	"home": (0x24, 0x47, True),
	"left": (0x25, 0x4B, True),
	"up": (0x26, 0x48, True),
	"right": (0x27, 0x4D, True),
	"down": (0x28, 0x50, True),
	"print": (0x2C, 0x37, True),
	"sysrq": (0x2C, 0x37, True),
	"ins": (0x2D, 0x52, True),
	"insert": (0x2D, 0x52, True),
	"del": (0x2E, 0x53, True),
	"delete": (0x2E, 0x53, True),
	"win": (0x5B, 0x5B, True),
	"meta_l": (0x5B, 0x5B, True),
	"meta_r": (0x5C, 0x5C, True),
	"apps": (0x5D, 0x5D, True),
	"menu": (0x5D, 0x5D, True),
	"semicolon": (0xBA, 0x27, False),
	"equal": (0xBB, 0x0D, False),
	"comma": (0xBC, 0x33, False),
	"minus": (0xBD, 0x0C, False),
	"dot": (0xBE, 0x34, False),
	"slash": (0xBF, 0x35, False),
	"grave_accent": (0xC0, 0x29, False),
	"bracket_left": (0xDB, 0x1A, False),
	"backslash": (0xDC, 0x2B, False),
	"bracket_right": (0xDD, 0x1B, False),
	"apostrophe": (0xDE, 0x28, False),
}

for _i, _ch in enumerate("0123456789"):
	KEY_TABLE[_ch] = (0x30 + _i, 0x0B if _i == 0 else 0x01 + _i, False)

_ALPHA_SCANS = {
	"q": 0x10, "w": 0x11, "e": 0x12, "r": 0x13, "t": 0x14,
	"y": 0x15, "u": 0x16, "i": 0x17, "o": 0x18, "p": 0x19,
	"a": 0x1E, "s": 0x1F, "d": 0x20, "f": 0x21, "g": 0x22,
	"h": 0x23, "j": 0x24, "k": 0x25, "l": 0x26,
	"z": 0x2C, "x": 0x2D, "c": 0x2E, "v": 0x2F, "b": 0x30,
	"n": 0x31, "m": 0x32,
}
for _ch, _sc in _ALPHA_SCANS.items():
	KEY_TABLE[_ch] = (ord(_ch.upper()), _sc, False)

for _f in range(1, 13):
	_sc = 0x3A + _f if _f <= 10 else (0x57 if _f == 11 else 0x58)
	KEY_TABLE[f"f{_f}"] = (0x6F + _f, _sc, False)


def build_char_map() -> dict[str, str]:
	keys = {c: c for c in "abcdefghijklmnopqrstuvwxyz0123456789"}
	keys.update(zip(
		"`-=[]\\;',./",
		"grave_accent minus equal bracket_left bracket_right backslash semicolon apostrophe comma dot slash".split(),
	))
	keys.update({" ": "spc", "\t": "tab", "\n": "ret"})
	for plain, shifted in zip(
		"abcdefghijklmnopqrstuvwxyz`1234567890-=[]\\;',./",
		'ABCDEFGHIJKLMNOPQRSTUVWXYZ~!@#$%^&*()_+{}|:"<>?',
	):
		keys[shifted] = "shift-" + keys[plain]
	return keys


CHAR_MAP = build_char_map()


def parse_chord(chord: str) -> list[tuple[int, int, bool]]:
	parts = [p.lower() for p in chord.split("-") if p]
	if not parts:
		raise ValueError(f"empty key chord: {chord!r}")
	out = []
	for name in parts:
		spec = KEY_TABLE.get(name)
		if spec is None:
			raise ValueError(f"unknown key name {name!r} in {chord!r}")
		out.append(spec)
	return out


def parse_size(text: str) -> tuple[int, int]:
	parts = text.lower().split("x")
	if len(parts) != 2:
		raise ValueError(f"expected WxH size, got {text!r}")
	w, h = int(parts[0]), int(parts[1])
	if w <= 0 or h <= 0:
		raise ValueError(f"size must be positive, got {text!r}")
	return w, h


class RemInputClient:
	def __init__(self, host: str, port: int, timeout: float = 5.0) -> None:
		self.sock = socket.create_connection((host, port), timeout=timeout)
		self.sock.settimeout(timeout)
		self.sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
		self.fp = self.sock.makefile("rwb", buffering=0)

	def close(self) -> None:
		try:
			self.fp.write(b"QUIT\n")
			self.fp.readline()
		except OSError:
			pass
		try:
			self.fp.close()
		finally:
			self.sock.close()

	def cmd(self, line: str) -> str:
		self.fp.write((line + "\n").encode("ascii"))
		reply = self.fp.readline()
		if not reply:
			raise EOFError("reminput closed connection")
		text = reply.decode("ascii", errors="replace").strip()
		if not text.startswith("OK"):
			raise ValueError(f"{line}: {text}")
		return text[2:].strip()

	def ping(self) -> tuple[int, int, int, int]:
		parts = self.cmd("PING").split()
		if len(parts) != 4:
			raise ValueError(f"unexpected PING reply: {parts!r}")
		return int(parts[0]), int(parts[1]), int(parts[2]), int(parts[3])

	def move(self, x: int, y: int) -> tuple[int, int]:
		parts = self.cmd(f"MOVE {x} {y}").split()
		if len(parts) != 2:
			raise ValueError(f"unexpected MOVE reply: {parts!r}")
		return int(parts[0]), int(parts[1])

	def rel(self, dx: int, dy: int) -> None:
		self.cmd(f"REL {dx} {dy}")

	def button(self, button: str, down: bool) -> None:
		self.cmd(f"BTN {button} {'down' if down else 'up'}")

	def wheel(self, delta: int) -> None:
		self.cmd(f"WHEEL {delta}")

	def key_event(self, vk: int, scan: int, ext: bool, down: bool) -> None:
		self.cmd(f"KEY {'down' if down else 'up'} {vk:x} {scan:x} {1 if ext else 0}")

	def unicode_char(self, ch: str) -> None:
		cp = ord(ch)
		if cp == 0 or cp > 0xFFFF:
			raise ValueError(f"unsupported non-BMP character {ch!r}")
		self.cmd(f"UNI {cp:x}")

	def _validate_remote_path(self, remote_path: str) -> None:
		if not remote_path or "\r" in remote_path or "\n" in remote_path:
			raise ValueError(f"invalid remote path: {remote_path!r}")

	def put_file(self, local_path: Path, remote_path: str, replace: bool = False) -> tuple[int, str | None]:
		self._validate_remote_path(remote_path)
		verb = "REPLACE" if replace else "PUT"
		size = local_path.stat().st_size
		self.fp.write(f"{verb} {size} {remote_path}\n".encode("utf-8"))
		ready = self.fp.readline()
		if not ready:
			raise EOFError("reminput closed connection")
		ready_text = ready.decode("ascii", errors="replace").strip()
		if ready_text != "READY":
			raise ValueError(f"{verb} {remote_path}: {ready_text}")
		with local_path.open("rb") as src:
			rem = size
			while rem > 0:
				buf = src.read(min(rem, 32768))
				if not buf:
					raise OSError(f"{local_path} shrank while uploading")
				self.fp.write(buf)
				rem -= len(buf)
		done = self.fp.readline()
		if not done:
			raise EOFError("reminput closed connection after upload")
		done_text = done.decode("utf-8", errors="replace").strip()
		if not done_text.startswith("OK"):
			raise ValueError(f"{verb} {remote_path}: {done_text}")
		parts = done_text[2:].strip().split(" ", 1)
		got = int(parts[0])
		if got != size:
			raise ValueError(f"{verb} {remote_path}: server wrote {got} bytes, expected {size}")
		return size, (parts[1] if len(parts) > 1 else None)

	def get_file(self, remote_path: str, local_path: Path) -> int:
		self._validate_remote_path(remote_path)
		dest = local_path
		if dest.is_dir():
			name = remote_path.replace("\\", "/").rsplit("/", 1)[-1]
			if not name:
				raise ValueError(f"cannot infer filename from {remote_path!r}")
			dest = dest / name
		self.fp.write(f"GET {remote_path}\n".encode("utf-8"))
		hdr = self.fp.readline()
		if not hdr:
			raise EOFError("reminput closed connection")
		text = hdr.decode("ascii", errors="replace").strip()
		if not text.startswith("OK"):
			raise ValueError(f"GET {remote_path}: {text}")
		size = int(text[2:].strip())
		dest.parent.mkdir(parents=True, exist_ok=True)
		part = dest.with_name(f".{dest.name}.part.{os.getpid()}")
		try:
			with part.open("wb") as out:
				rem = size
				while rem > 0:
					buf = self.fp.read(min(rem, 32768))
					if not buf:
						raise EOFError(f"GET {remote_path}: short read ({size - rem}/{size} bytes)")
					out.write(buf)
					rem -= len(buf)
			part.replace(dest)
		except Exception:
			part.unlink(missing_ok=True)
			raise
		return size

	def _read_exact_bytes(self, size: int) -> bytes:
		chunks: list[bytes] = []
		rem = size
		while rem > 0:
			buf = self.fp.read(min(rem, 32768))
			if not buf:
				raise EOFError(f"short read ({size - rem}/{size} bytes)")
			chunks.append(buf)
			rem -= len(buf)
		return b"".join(chunks)

	def ps(self) -> list[tuple[int, int, int, int, str]]:
		size = int(self.cmd("PS"))
		raw = self._read_exact_bytes(size).decode("utf-8", errors="replace")
		rows = []
		for line in raw.splitlines():
			parts = line.split(" ", 4)
			if len(parts) == 5:
				rows.append((int(parts[0]), int(parts[1]), int(parts[2]), int(parts[3]), parts[4]))
		return rows

	def start_process(self, cmdline: str) -> int:
		self._validate_remote_path(cmdline)
		self.fp.write(f"START {cmdline}\n".encode("utf-8"))
		reply = self.fp.readline()
		if not reply:
			raise EOFError("reminput closed connection")
		text = reply.decode("ascii", errors="replace").strip()
		if not text.startswith("OK"):
			raise ValueError(f"START: {text}")
		return int(text[2:].strip())

	def exec_command(self, cmdline: str, timeout_s: float = 30.0) -> tuple[int, bytes]:
		self._validate_remote_path(cmdline)
		timeout_ms = max(100, min(600000, int(timeout_s * 1000)))
		self.fp.write(f"EXEC {timeout_ms} {cmdline}\n".encode("utf-8"))
		reply = self.fp.readline()
		if not reply:
			raise EOFError("reminput closed connection")
		text = reply.decode("ascii", errors="replace").strip()
		if not text.startswith("OK"):
			raise ValueError(f"EXEC: {text}")
		parts = text[2:].strip().split()
		if len(parts) != 2:
			raise ValueError(f"unexpected EXEC reply: {text!r}")
		exit_code, size = int(parts[0]), int(parts[1])
		return exit_code, self._read_exact_bytes(size)

	def kill_pid(self, pid: int) -> None:
		self.cmd(f"KILL {pid}")

	def send_chord(self, chord: str, hold: float = 0.03) -> None:
		keys = parse_chord(chord)
		for vk, scan, ext in keys:
			self.key_event(vk, scan, ext, True)
		if hold > 0:
			time.sleep(hold)
		for vk, scan, ext in reversed(keys):
			self.key_event(vk, scan, ext, False)


def map_coords(client: RemInputClient, x: int, y: int, source_size: str | None) -> tuple[int, int]:
	if not source_size:
		return x, y
	sw, sh = parse_size(source_size)
	cx, cy, _, _ = client.ping()
	if cx <= 0 or cy <= 0:
		raise ValueError(f"invalid guest screen size {cx}x{cy}")
	mx = round(x * (cx - 1) / (sw - 1)) if sw > 1 else 0
	my = round(y * (cy - 1) / (sh - 1)) if sh > 1 else 0
	return max(0, min(cx - 1, mx)), max(0, min(cy - 1, my))


def capture_shot(video: str, out_path: Path, size: str, warmup: float) -> Path:
	parse_size(size)
	if warmup < 0:
		raise ValueError("warmup must be nonnegative")
	out = out_path.resolve()
	out.parent.mkdir(parents=True, exist_ok=True)
	warmups = [warmup] if warmup >= 2.0 else [warmup, 2.0]
	for idx, wait_s in enumerate(warmups):
		cmd = [
			"ffmpeg", "-y", "-loglevel", "error",
			"-f", "v4l2", "-input_format", "mjpeg", "-video_size", size,
			"-i", video,
			"-ss", f"{wait_s:g}",
			"-vframes", "1", "-update", "1",
			str(out),
		]
		res = subprocess.run(cmd, capture_output=True, text=True)
		if res.returncode != 0:
			detail = (res.stderr or res.stdout).strip()
			raise ValueError(f"capture failed on {video}: {detail or f'ffmpeg exited {res.returncode}'}")
		if not out.exists() or out.stat().st_size == 0:
			raise ValueError(f"capture wrote empty output to {out}")
		# MS2109 emits an ~8 KB solid-black PNG while resyncing after a reboot or mode switch.
		if out.stat().st_size >= 16384 or idx + 1 == len(warmups):
			break
	return out


def drive(args: argparse.Namespace) -> None:
	if args.action == "shot":
		out = capture_shot(args.video, args.path, args.size, args.warmup)
		print(out)
		return

	if args.action in ("push", "pull"):
		timeout = max(args.timeout, 30.0)
	elif args.action == "exec":
		timeout = max(args.timeout, args.exec_timeout + 10.0)
	else:
		timeout = args.timeout
	with closing(RemInputClient(args.host, args.port, timeout)) as client:
		if args.action == "ping":
			cx, cy, x, y = client.ping()
			print(f"{cx}x{cy} cursor={x},{y}")
		elif args.action == "key":
			for i, chord in enumerate(args.chords):
				if i:
					time.sleep(args.delay)
				client.send_chord(chord)
		elif args.action == "type":
			text = args.text + ("\n" if args.enter else "")
			for i, ch in enumerate(text):
				if i and args.delay > 0:
					time.sleep(args.delay)
				chord = CHAR_MAP.get(ch)
				if chord is not None:
					client.send_chord(chord, hold=0.01)
				else:
					client.unicode_char(ch)
		elif args.action == "move":
			if args.rel:
				client.rel(args.x, args.y)
			else:
				tx, ty = map_coords(client, args.x, args.y, args.from_size)
				ax, ay = client.move(tx, ty)
				print(f"{ax} {ay}")
		elif args.action == "click":
			if args.at is not None:
				tx, ty = map_coords(client, args.at[0], args.at[1], args.from_size)
				client.move(tx, ty)
				time.sleep(0.03)
			for _ in range(2 if args.double else 1):
				client.button(args.button, True)
				time.sleep(0.05)
				client.button(args.button, False)
				time.sleep(0.05)
		elif args.action == "drag":
			x1, y1 = map_coords(client, args.x1, args.y1, args.from_size)
			x2, y2 = map_coords(client, args.x2, args.y2, args.from_size)
			client.move(x1, y1)
			time.sleep(0.03)
			client.button(args.button, True)
			try:
				steps = max(1, args.steps)
				for step in range(1, steps + 1):
					time.sleep(0.02)
					ix = round(x1 + (x2 - x1) * step / steps)
					iy = round(y1 + (y2 - y1) * step / steps)
					client.move(ix, iy)
			finally:
				client.button(args.button, False)
		elif args.action == "wheel":
			client.wheel(args.notches * 120)
		elif args.action == "push":
			n, backup = client.put_file(args.local, args.remote, replace=args.replace)
			if backup:
				print(f"{n} bytes -> {args.remote} (old -> {backup})")
			else:
				print(f"{n} bytes -> {args.remote}")
		elif args.action == "pull":
			n = client.get_file(args.remote, args.local)
			print(f"{n} bytes <- {args.remote}")
		elif args.action == "ps":
			print(f"{'PID':>6} {'PPID':>6} {'THR':>4} {'MEM(K)':>8}  NAME")
			for pid, ppid, threads, mem_kb, name in client.ps():
				print(f"{pid:>6} {ppid:>6} {threads:>4} {mem_kb:>8}  {name}")
		elif args.action == "run":
			pid = client.start_process(" ".join(args.cmd))
			print(f"pid={pid}")
		elif args.action == "exec":
			raw_cmd = " ".join(args.cmd)
			full_cmd = raw_cmd if args.raw else f"cmd.exe /c {raw_cmd}"
			code, out = client.exec_command(full_cmd, args.exec_timeout)
			if out:
				sys.stdout.buffer.write(out)
				sys.stdout.buffer.flush()
			if code != 0:
				sys.exit(code)
		elif args.action == "kill":
			for target in args.targets:
				if target.isdigit():
					pid = int(target)
					client.kill_pid(pid)
					print(f"killed pid={pid}")
				else:
					matches = [pid for pid, _, _, _, name in client.ps() if name.lower() == target.lower()]
					if not matches:
						raise ValueError(f"no process matching {target!r}")
					for pid in matches:
						client.kill_pid(pid)
						print(f"killed {target} pid={pid}")


def build_parser() -> argparse.ArgumentParser:
	ap = argparse.ArgumentParser(description=__doc__)
	ap.add_argument("--host", default=os.environ.get("G4_HOST", DEFAULT_HOST))
	ap.add_argument("--port", type=int, default=int(os.environ.get("G4_PORT", str(DEFAULT_PORT))))
	ap.add_argument("--video", default=os.environ.get("G4_VIDEO", DEFAULT_VIDEO))
	ap.add_argument("--timeout", type=float, default=5.0)
	sub = ap.add_subparsers(dest="action", required=True)

	sub.add_parser("ping", help="check reminput connectivity and print desktop resolution + cursor")

	shot = sub.add_parser("shot", help="capture a PNG frame from the V4L2 capture card")
	shot.add_argument("path", nargs="?", type=Path, default=Path("/tmp/g4_screen.png"))
	shot.add_argument("--size", default="1920x1080")
	shot.add_argument("--warmup", type=float, default=0.6)

	key = sub.add_parser("key", help="send key chords, e.g. meta_l-r alt-f4 down ret")
	key.add_argument("chords", nargs="+")
	key.add_argument("--delay", type=float, default=0.06)

	typ = sub.add_parser("type", help="type text (US keyboard keystrokes, Unicode fallback)")
	typ.add_argument("text")
	typ.add_argument("--delay", type=float, default=0.02)
	typ.add_argument("--enter", action="store_true")

	move = sub.add_parser("move", help="move cursor to desktop pixels (or relative with --rel)")
	move.add_argument("x", type=int)
	move.add_argument("y", type=int)
	move.add_argument("--rel", action="store_true")
	move.add_argument("--from", dest="from_size", default=None, metavar="WxH", help="scale coordinates from capture image size")

	click = sub.add_parser("click", help="click mouse button (optionally moving first)")
	click.add_argument("button", nargs="?", choices=["left", "right", "middle"], default="left")
	click.add_argument("--at", nargs=2, type=int, metavar=("X", "Y"))
	click.add_argument("--from", dest="from_size", default=None, metavar="WxH", help="scale --at coordinates from capture image size")
	click.add_argument("--double", action="store_true")

	drag = sub.add_parser("drag", help="drag from (x1,y1) to (x2,y2)")
	drag.add_argument("x1", type=int)
	drag.add_argument("y1", type=int)
	drag.add_argument("x2", type=int)
	drag.add_argument("y2", type=int)
	drag.add_argument("--button", choices=["left", "right", "middle"], default="left")
	drag.add_argument("--from", dest="from_size", default=None, metavar="WxH")
	drag.add_argument("--steps", type=int, default=8)

	wheel = sub.add_parser("wheel", help="scroll mouse wheel (positive up, negative down)")
	wheel.add_argument("notches", type=int)

	push = sub.add_parser("push", help="upload a local file to the guest")
	push.add_argument("local", type=Path)
	push.add_argument("remote")
	push.add_argument("--replace", action="store_true", help="stage as .new and rename locked running target to .bak")

	pull = sub.add_parser("pull", help="download a guest file to the host")
	pull.add_argument("remote")
	pull.add_argument("local", type=Path)

	sub.add_parser("ps", help="list running guest processes")

	run_p = sub.add_parser("run", help="launch a process on WinSta0\\Default and print its PID")
	run_p.add_argument("cmd", nargs="+")

	exec_p = sub.add_parser("exec", help="run a command (via cmd.exe /c unless --raw) and print stdout/stderr")
	exec_p.add_argument("cmd", nargs="+")
	exec_p.add_argument("--raw", action="store_true", help="run command directly without cmd.exe /c")
	exec_p.add_argument("--wait", dest="exec_timeout", type=float, default=30.0, help="command timeout in seconds")

	kill_p = sub.add_parser("kill", help="terminate guest processes by PID or image name")
	kill_p.add_argument("targets", nargs="+")
	return ap


def main() -> None:
	args = build_parser().parse_args()
	drive(args)


if __name__ == "__main__":
	try:
		main()
	except (OSError, EOFError, ValueError) as exc:
		sys.exit(f"g4: {exc}")
