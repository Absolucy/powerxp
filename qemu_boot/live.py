#!/usr/bin/env python3
"""Drive a persistent headless PowerXP VM one observation or action at a time."""

import argparse
import fcntl
import math
import os
import re
import subprocess
import sys
import time
from collections import deque
from contextlib import closing
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from boot_qemu import SimpleQmp, add_machine_options, qemu_command


def keyboard():
	keys = {c: c for c in "abcdefghijklmnopqrstuvwxyz0123456789"}
	keys.update(zip("`-=[]\\;',./", "grave_accent minus equal bracket_left bracket_right backslash semicolon apostrophe comma dot slash".split()))
	keys.update({" ": "spc", "\t": "tab", "\n": "ret"})
	for plain, shifted in zip("abcdefghijklmnopqrstuvwxyz`1234567890-=[]\\;',./",
							  'ABCDEFGHIJKLMNOPQRSTUVWXYZ~!@#$%^&*()_+{}|:"<>?'):
		keys[shifted] = "shift-" + keys[plain]
	return keys


KEYS = keyboard()


def type_keys(text):
	try:
		return [KEYS[c] for c in text]
	except KeyError as exc:
		raise ValueError(f"unsupported US keyboard character {exc}") from None


def start(args, case):
	sock = case / "qmp.sock"
	if sock.exists():
		try:
			with closing(SimpleQmp(sock)):
				raise ValueError("session already running, use shot or quit")
		except ConnectionRefusedError:
			sock.unlink()
	if (args.net or args.hostfwd) and args.no_net:
		raise ValueError("choose only one of --net/--hostfwd and --no-net")
	if not args.disk and not args.usb_disk:
		raise ValueError("provide an IDE disk or --usb-disk")
	args.no_net = not (args.net or args.hostfwd)
	cmd = qemu_command(args, case) + ["-daemonize", "-snapshot", "-pidfile", str(case / "pid")]
	if args.paused:
		cmd.append("-S")
	log = case / "qemu.log"
	with log.open("w") as output:
		if subprocess.run(cmd, stdout=output, stderr=subprocess.STDOUT).returncode:
			raise ValueError(f"QEMU startup failed, see {log}\n{log.read_text()}")
	print(f"Started QEMU pid {(case / 'pid').read_text().strip()} in {case}")


def wait_serial(case, marker, timeout):
	path = case / "serial.log"
	pid = case / "pid"
	original = pid.read_bytes()
	deadline = time.monotonic() + timeout
	pending = b""
	with path.open("rb") as log:
		while True:
			pending += log.read(65536)
			if marker in pending:
				return
			pending = pending[-len(marker):]
			if time.monotonic() >= deadline:
				raise TimeoutError(f"didn't see {marker!r} in {path}")
			if log.tell() == path.stat().st_size:
				if not pid.exists() or pid.read_bytes() != original:
					raise ValueError("session ended")
				time.sleep(0.2)


def send_keys(qmp, chords):
	for chord in chords:
		qmp.key(*chord.split("-"))
		# QEMU releases send-key after 100 ms by default.
		time.sleep(0.15)


def drive(qmp, args, case):
	action = args.action
	if action in ("key", "type", "move", "click") and not qmp.cmd("query-status")["return"]["running"]:
		raise ValueError("VM stopped, use resume or step with keys")
	if action == "status":
		print(qmp.cmd("query-status")["return"]["status"], case)
	elif action in ("pause", "resume", "quit"):
		qmp.cmd({"pause": "stop", "resume": "cont", "quit": "quit"}[action])
	elif action in ("shot", "step"):
		if action == "step":
			if not math.isfinite(args.seconds) or args.seconds < 0:
				raise ValueError("step needs a finite, nonnegative duration")
			qmp.cmd("cont")
			try:
				send_keys(qmp, args.chords)
				time.sleep(args.seconds)
			finally:
				qmp.cmd("stop")
		path = (args.path or case / "screen.png").resolve()
		qmp.screenshot(path)
		print(path)
	elif action in ("key", "type"):
		chords = args.chords if action == "key" else type_keys(args.text)
		send_keys(qmp, chords)
	elif action == "move":
		qmp.mouse_rel(args.dx, args.dy)
	elif action == "click":
		for _ in range(2 if args.double else 1):
			qmp.mouse_btn(args.button, True)
			time.sleep(0.08)
			qmp.mouse_btn(args.button, False)
			time.sleep(0.08)


def main():
	ap = argparse.ArgumentParser(description=__doc__)
	ap.add_argument("-s", "--session", default="default")
	sub = ap.add_subparsers(dest="action", required=True)
	launch = sub.add_parser("start", help="boot with temporary disk writes and networking off unless --net")
	add_machine_options(launch)
	launch.add_argument("--paused", action="store_true", help="start with CPUs stopped")
	step = sub.add_parser("step", help="resume, send optional keys, run for SECONDS, pause and capture")
	step.add_argument("seconds", type=float)
	step.add_argument("chords", nargs="*")
	step.set_defaults(path=None)
	for action in ("status", "pause", "resume", "quit"):
		sub.add_parser(action)
	sub.add_parser("shot").add_argument("path", nargs="?", type=Path)
	sub.add_parser("key").add_argument("chords", nargs="+", help="QEMU qcodes, e.g. meta_l-r or down down ret")
	sub.add_parser("type").add_argument("text", help="US keyboard text, no implicit Return")
	move = sub.add_parser("move", help="relative mouse motion")
	move.add_argument("dx", type=int)
	move.add_argument("dy", type=int)
	click = sub.add_parser("click")
	click.add_argument("button", nargs="?", choices=["left", "right", "middle"], default="left")
	click.add_argument("--double", action="store_true")
	sub.add_parser("log").add_argument("lines", type=int, nargs="?", default=20)
	wait = sub.add_parser("wait", help="wait for a literal string anywhere in this boot's serial log")
	wait.add_argument("marker")
	wait.add_argument("--timeout", type=float, default=60)
	args = ap.parse_args()
	if not re.fullmatch(r"[a-zA-Z0-9_-]{1,32}", args.session):
		ap.error("use 1-32 letters, digits, underscores or hyphens for the session name")
	base = Path(os.environ.get("XDG_RUNTIME_DIR", "/tmp")) / f"powerxp-{os.getuid()}"
	base.mkdir(mode=0o700, exist_ok=True)
	if base.is_symlink() or base.stat().st_uid != os.getuid() or base.stat().st_mode & 0o077:
		raise ValueError(f"expected a private directory at {base}")
	case = base / args.session
	case.mkdir(exist_ok=True)
	if args.action == "wait":
		if not args.marker or not math.isfinite(args.timeout) or args.timeout < 0:
			ap.error("wait needs a nonempty marker and a finite, nonnegative timeout")
		wait_serial(case, args.marker.encode(), args.timeout)
		return
	if args.action == "log":
		with (case / "serial.log").open(errors="replace") as log:
			print("".join(deque(log, args.lines)), end="")
		return
	with (case / "lock").open("a") as lock:
		fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
		if args.action == "start":
			start(args, case)
			return
		try:
			qmp = SimpleQmp(case / "qmp.sock")
		except (FileNotFoundError, ConnectionRefusedError):
			raise ValueError(f"no live VM in {case}, use start") from None
		with closing(qmp):
			drive(qmp, args, case)


if __name__ == "__main__":
	try:
		main()
	except BlockingIOError:
		sys.exit("session busy")
	except (OSError, EOFError, ValueError) as exc:
		sys.exit(f"live: {exc}")
