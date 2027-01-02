#!/usr/bin/env python3
"""Headless QEMU Mac99 boot runner for Windows XP SP1 PowerPC with serial log + QMP screenshots."""

from __future__ import annotations

import argparse
import json
import re
import socket
import shutil
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

BOOT_ISO = Path(__file__).resolve().parents[1] / "out/arc_boot.img"


class SimpleQmp:
	def __init__(self, sock_path: Path) -> None:
		self.sock = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
		self.sock.settimeout(5.0)
		self.sock.connect(str(sock_path))
		self.fp = self.sock.makefile("rwb", buffering=0)
		self._recv()  # greeting
		self.cmd("qmp_capabilities")

	def _recv(self) -> dict:
		while True:
			line = self.fp.readline()
			if not line:
				raise EOFError("QMP closed")
			msg = json.loads(line.decode("utf-8"))
			if "event" not in msg:
				return msg

	def cmd(self, execute: str, **arguments: object) -> dict:
		req: dict = {"execute": execute}
		if arguments:
			req["arguments"] = arguments
		self.fp.write((json.dumps(req) + "\n").encode("utf-8"))
		reply = self._recv()
		if "error" in reply:
			raise ValueError(f"{execute}: {reply['error']['desc']}")
		return reply

	def close(self) -> None:
		self.fp.close()
		self.sock.close()

	def screenshot(self, path: Path) -> None:
		self.cmd("screendump", filename=str(path), format="png")

	def key(self, *qcodes: str) -> None:
		self.cmd("send-key", keys=[{"type": "qcode", "data": k} for k in qcodes])

	def mouse_rel(self, dx: int, dy: int) -> None:
		events = []
		if dx != 0:
			events.append({"type": "rel", "data": {"axis": "x", "value": dx}})
		if dy != 0:
			events.append({"type": "rel", "data": {"axis": "y", "value": dy}})
		if events:
			self.cmd("input-send-event", events=events)

	def mouse_btn(self, button: str, down: bool) -> None:
		self.cmd("input-send-event", events=[{"type": "btn", "data": {"button": button, "down": down}}])

	def quit(self) -> None:
		try:
			self.cmd("quit")
		except Exception:
			pass
		try:
			self.close()
		except Exception:
			pass


def check_services(log: str, *, wow_com: bool = False) -> None:
	"""Check the guest's --service-test run against independent process IDs."""
	def pid(prefix: str) -> int:
		matches = re.findall(re.escape(prefix) + r"([0-9]+)\b", log)
		if len(matches) != 1 or not int(matches[0]):
			raise ValueError(f"expected one PID after {prefix!r}, got {matches}")
		return int(matches[0])

	scm = pid("[winlogon] services.exe started pid=")
	lsa = pid("[winlogon] lsass.exe started pid=")
	worker = pid("[svctest] worker pid ")
	rpcss = pid("[svctest] RpcSs running pid ")
	host = pid("[svctest] svchost shared service tests passed, PID ")
	client = pid("[svctest] COM activation OK ")
	server = pid("[svctest] COM LocalServer32 OK ")
	rot_child = pid("[svctest] COM ROT cross-process lookup OK ")
	if len({scm, lsa, rpcss, host, client, server, rot_child, worker, pid("[svctest] controller pid ")}) != 9:
		raise ValueError("expected distinct SCM, LSA, RpcSs, shared test host, COM client and server, worker and controller PIDs")
	if pid("[winlogon] RpcSs running pid=") != rpcss:
		raise ValueError("RpcSs changed processes after startup")
	if pid("[winlogon] EventLog running pid=") != scm or pid("[svctest] EventLog running pid ") != scm:
		raise ValueError("EventLog is not hosted by services.exe")
	if pid("[services] XP Service Controller PID ") != scm:
		raise ValueError("unexpected SCM process")
	if pid("[winlogon] SamSs running pid=") != lsa or pid("[svctest] SamSs running pid ") != lsa:
		raise ValueError("SamSs is not running in the original LSASS process")
	if pid("[svctest] received stop in pid ") != worker:
		raise ValueError("the worker did not receive the stop request")
	for marker in (
		"[tcpip] ready",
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
		"[svctest] LSASS Security audit OK 612",
		"[svctest] Application source and SID OK ",
		"[svctest] EventLog boot and SCM events OK ",
		"[svctest] EventLog registry and rollover OK ",
		"[svctest] EventLog notify, Unicode, ANSI, backup and clear OK ",
		"[svctest] RPC endpoint roundtrip OK 0",
		"[svctest] COM GIT register and revoke OK ",
		"[svctest] COM marshal and release OK ",
		"[svctest] COM ROT lifecycle OK ",
		"[svctest] COM ROT cross-process lookup OK ",
		"[svctest] COM STA and MTA stream calls OK ",
		"[winlogon] NotifyBootConfigStatus OK",
		"[svctest] PowerPC unaligned LE fixups OK 1",
		"[svctest] PowerPC VEH dispatch OK 1",
		"[svctest] KSecDD RNG+EncMem OK 0",
		"[svctest] local policy SID last component ",
		"[svctest] LSA private secret roundtrip OK 0",
		"[svctest] LsaLookupSids OK 2",
		"[svctest] secur32 Negotiate package id ",
		"[svctest] SAM domains ",
		"[svctest] LsaLookupNames Administrator rid 500",
		"[svctest] SAM user+alias lifecycle OK ",
		"[services] PowerXpWorker state=4 error=0",
		"[services] PowerXpWorker state=1 error=0",
		"[svctest] PASS 0",
		"[services] PowerXpTest state=1 error=0",
		"[winlogon] shell started pid=",
	):
		if marker not in log:
			raise ValueError(f"missing {marker!r}")
	if wow_com:
		x86_client = pid("[svctest] WOWPPC x86-to-PPC COM OK ")
		x86_server = pid("[svctest] WOWPPC PPC-to-x86 COM OK ")
		if len({scm, lsa, rpcss, host, client, server, rot_child, worker, pid("[svctest] controller pid "), x86_client, x86_server}) != 11:
			raise ValueError("WOWPPC COM client and server must have distinct guest process IDs")
		for marker in (
			"[svctest] WOWPPC native DispCallFunc OK 1",
			"[svctest] WOWPPC x86-to-PPC stream OK 5",
			"[svctest] WOWPPC x86-to-PPC dispatch OK 5",
			"[svctest] WOWPPC x86-to-PPC dual+record OK 5",
			"[svctest] WOWPPC PPC-to-x86 stream OK 1",
			"[svctest] WOWPPC PPC-to-x86 dispatch OK 1",
			"[svctest] WOWPPC PPC-to-x86 dual+record OK 1",
		):
			if marker not in log:
				raise ValueError(f"missing {marker!r}")
	for marker in (
		"[svctest] FAIL", "[winlogon] services.exe exited", "[winlogon] lsass.exe exited",
		"[services] Exception", "[services] Dead process contained ", "[svctest] ExitWindowsEx failed",
	):
		if marker in log:
			raise ValueError(f"unexpected {marker!r}")


def check_persistence(boot1_log: str, boot2_log: str, *, wow_com: bool = False) -> None:
	"""Verify that Boot 1 seeded LSA/SAM state, shut down cleanly, and Boot 2 loaded it from disk."""
	check_services(boot1_log, wow_com=wow_com)
	check_services(boot2_log, wow_com=wow_com)

	def extract_num(log: str, prefix: str) -> int:
		matches = re.findall(re.escape(prefix) + r"([0-9]+)\b", log)
		if len(matches) != 1:
			raise ValueError(f"expected one number after {prefix!r}, got {matches}")
		return int(matches[0])

	if "[svctest] clean shutdown 0" not in boot1_log:
		raise ValueError("boot 1 did not request power off")
	if "[services] Eventlog state=1 error=0" not in boot1_log or "[svctest] EventLog clean stop OK " not in boot2_log:
		raise ValueError("EventLog did not stop cleanly and persist event 6006")
	if "[winlogon] NotifyBootConfigStatus OK\n" not in boot2_log:
		raise ValueError("boot 2 did not accept boot against persisted LKG control set")

	count = extract_num(boot1_log, "[svctest] EventLog registry and rollover OK ")
	if count == 0 or extract_num(boot2_log, "[svctest] EventLog rollover persisted ") != count:
		raise ValueError("Rollover log count changed across reboot")

	written = extract_num(boot1_log, "[svctest] EventLog notify, Unicode, ANSI, backup and clear OK ")
	if written == 0 or extract_num(boot2_log, "[svctest] EventLog persisted record ") != written:
		raise ValueError("Event log record did not survive reboot")

	sid1 = extract_num(boot1_log, "[svctest] local policy SID last component ")
	sid2 = extract_num(boot2_log, "[svctest] local policy SID last component ")
	if sid1 != sid2:
		raise ValueError(f"account domain SID changed across reboot: {sid1} != {sid2}")

	rid1 = extract_num(boot1_log, "[svctest] persist seeded user rid ")
	rid2 = extract_num(boot2_log, "[svctest] persist verified user rid ")
	if rid1 != rid2 or rid1 < 1000:
		raise ValueError(f"persisted SAM user RID mismatch across reboot: {rid1} != {rid2}")


def add_machine_options(ap: argparse.ArgumentParser) -> None:
	ap.add_argument("disk", type=Path, nargs="?", default=None, help="Optional IDE disk image (index=0)")
	ap.add_argument("--usb-disk", type=Path, default=None, help="Optional USB mass storage disk image")
	ap.add_argument("--mem", type=int, default=512)
	ap.add_argument("--boot-iso", type=Path, default=BOOT_ISO)
	ap.add_argument("--cpu", default="", help="Optional QEMU -cpu model (e.g. 750 for G3)")
	ap.add_argument("--gdb", type=int, default=0, help="Optional GDB TCP port (0 = disabled)")
	ap.add_argument("--ati", action="store_true", help="Attach QEMU ati-vga Rage 128 Pro instead of default VGA")
	ap.add_argument("--net", action="store_true", help="Attach QEMU user-mode SLIRP networking on Mac99 SunGEM NIC")
	ap.add_argument("--hostfwd", action="append", default=[], help="Optional QEMU user-net hostfwd rule (implies --net), e.g. tcp:127.0.0.1:15950-:5950")
	ap.add_argument("--no-net", action="store_true", help="Disable QEMU's default Mac99 SunGEM NIC (-nic none)")


def qemu_command(args: argparse.Namespace, case: Path) -> list[str]:
	cmd = [
		"qemu-system-ppc-nt",
		"-M", "mac99,via=pmu",
		"-m", str(args.mem),
		"-display", "none",
		"-qmp", f"unix:{case / 'qmp.sock'},server=on,wait=off",
		"-serial", f"file:{case / 'serial.log'}",
	]
	if args.ati:
		cmd += ["-vga", "none", "-device", "ati-vga,model=rage128p,vgamem_mb=16,guest_hwcursor=on"]
	hostfwd = getattr(args, "hostfwd", None) or []
	if args.net or hostfwd:
		nic = "user,model=sungem"
		for rule in hostfwd:
			nic += f",hostfwd={rule}"
		cmd += ["-nic", nic]
	elif args.no_net:
		cmd += ["-nic", "none"]
	if args.disk is not None:
		cmd += ["-drive", f"file={args.disk},format=raw,if=ide,index=0"]
	cmd += [
		"-drive", f"file={args.boot_iso},format=raw,media=cdrom,if=ide,index=2,readonly=on",
		"-boot", "d",
	]
	if args.usb_disk is not None:
		cmd += [
			"-drive", f"if=none,id=usbstick,file={args.usb_disk},format=raw",
			"-device", "usb-storage,drive=usbstick",
		]
	if args.cpu:
		cmd += ["-cpu", args.cpu]
	if args.gdb:
		cmd += ["-gdb", f"tcp:127.0.0.1:{args.gdb}"]

	return cmd


def run_qemu(args: argparse.Namespace, case: Path) -> str:
	case.mkdir(parents=True, exist_ok=True)
	qmp_path = case / "qmp.sock"
	qmp_path.unlink(missing_ok=True)
	serial_path = case / "serial.log"
	serial_path.unlink(missing_ok=True)
	qemu_log = case / "qemu.log"

	cmd = qemu_command(args, case)
	print(f"[qemu] launching: {' '.join(cmd)}")
	proc = subprocess.Popen(cmd, stdout=open(qemu_log, "w"), stderr=subprocess.STDOUT)

	qmp: SimpleQmp | None = None
	try:
		for _ in range(100):
			if qmp_path.exists():
				break
			time.sleep(0.1)
		qmp = SimpleQmp(qmp_path)

		shot_times = {int(s) for s in args.shots.split(",") if s.strip()} | {args.seconds - 1}
		for sec in range(1, args.seconds + 1):
			time.sleep(1)
			if proc.poll() is not None:
				print(f"[qemu] exited early with code {proc.returncode}")
				break
			if args.arc_setup > 0 and sec == args.arc_setup:
				print(f"[qemu] t={sec}s selecting 'Start Windows NT Setup' in ARC menu...")
				# When no NVRAM boot entries exist: 0=Run a program, 1=Run Setup, 2=Start Windows NT Setup.
				for k in ("down", "down", "ret"):
					qmp.key(k)
					time.sleep(0.25)
			if args.test_input > 0 and sec == args.test_input:
				print(f"[qemu] t={sec}s injecting USB keyboard + mouse test events...")
				# Type into the focused EDIT box first.
				for k in ("h", "e", "l", "l", "o", "spc", "x", "p"):
					qmp.key(k)
					time.sleep(0.08)
				# Slam mouse to top-left (0,0), then move in small steps (below XP accel threshold)
				# to Refresh Info button (~190, 442 on 800x600).
				for _ in range(16):
					qmp.mouse_rel(-80, -80)
					time.sleep(0.02)
				# Small 5px steps scaled by ~1.22 for XP default pointer curve.
				for _ in range(47):
					qmp.mouse_rel(5, 0)
					time.sleep(0.015)
				for _ in range(100):
					qmp.mouse_rel(0, 5)
					time.sleep(0.015)
				qmp.mouse_btn("left", True)
				time.sleep(0.1)
				qmp.mouse_btn("left", False)
				time.sleep(0.25)
				qmp.mouse_btn("left", True)
				time.sleep(0.1)
				qmp.mouse_btn("left", False)
				time.sleep(0.3)
				# Move right to About XP PPC button (~320, 442) and click!
				for _ in range(32):
					qmp.mouse_rel(5, 0)
					time.sleep(0.015)
				qmp.mouse_btn("left", True)
				time.sleep(0.1)
				qmp.mouse_btn("left", False)
			if sec in shot_times:
				shot = case / f"t{sec:02d}.png"
				try:
					qmp.screenshot(shot)
					print(f"[qemu] t={sec}s screenshot -> {shot}")
				except Exception as e:
					print(f"[qemu] screenshot failed at t={sec}s: {e}")
			if sec % 5 == 0 and serial_path.exists():
				sz = serial_path.stat().st_size
				print(f"[qemu] t={sec}s serial.log = {sz} bytes")
		if proc.poll() is None:
			try:
				regs = qmp.cmd("human-monitor-command", **{"command-line": "info registers"})
				reg_txt = regs.get("return", "")
				print("\n=== QEMU info registers ===")
				print(reg_txt)
				for line in reg_txt.splitlines():
					if line.startswith("GPR00 "):
						parts = line.split()
						if len(parts) >= 3:
							sp = int(parts[2], 16)
							if 0x80000000 <= sp < 0x90000000:
								phys_sp = sp & 0x1FFFFFFF
								stk = qmp.cmd("human-monitor-command", **{"command-line": f"xp /64wx 0x{phys_sp:x}"})
								print(f"\n=== Stack dump @ VA 0x{sp:08x} (PA 0x{phys_sp:08x}) ===")
								print(stk.get("return", ""))
			except Exception as e:
				print(f"[qemu] info registers failed: {e}")
	finally:
		if qmp is not None:
			qmp.quit()
		try:
			proc.wait(timeout=10)
		except subprocess.TimeoutExpired:
			proc.kill()

	log = ""
	if serial_path.exists():
		print("\n=== serial.log ===")
		log = serial_path.read_text(errors="replace")
		print(log)
	else:
		print("\n[qemu] no serial.log created")
	return log


def arm_shutdown(disk: Path, case: Path, *, usb: bool = False) -> None:
	"""Ask svctest to power off once on a fresh IDE or split USB image."""
	case.mkdir(parents=True, exist_ok=True)
	with tempfile.TemporaryDirectory(dir=case) as directory, disk.open("r+b") as image:
		flag = Path(directory) / "poweroff.flg"
		flag.touch()
		mbr = image.read(512)
		kind, start, count = struct.unpack_from("<B3xII", mbr, 0x1CE + 4)
		offset, length = start * 512, count * 512
		if usb and (mbr[:2] != b"ER" or kind != 7):
			raise ValueError("USB persistence requires a split --ntfs image")
		if (mbr[510:] != b"\x55\xaa" or start != (24576 if usb else 2048) or not count
				or offset + length > disk.stat().st_size):
			raise ValueError("Expected a PowerXP image with Windows on partition 2")
		if kind == 6:
			subprocess.run(["mcopy", "-o", "-i", f"{disk}@@{offset}", str(flag),
							"::/WINDOWS/Temp/poweroff.flg"], check=True)
		elif kind == 7:
			# ntfscp takes a volume, and the hybrid MBR isn't a Linux partition map.
			part = Path(directory) / "windows.ntfs"
			image.seek(offset)
			with part.open("wb") as out:
				remaining = length
				while remaining:
					chunk = image.read(min(1024 * 1024, remaining))
					if not chunk:
						raise ValueError("Truncated NTFS partition")
					out.write(chunk)
					remaining -= len(chunk)
			subprocess.run(["ntfscp", str(part), str(flag), "/WINDOWS/Temp/poweroff.flg"], check=True)
			if part.stat().st_size != length:
				raise ValueError("Unexpected NTFS partition length")
			image.seek(offset)
			with part.open("rb") as src:
				shutil.copyfileobj(src, image)
		else:
			raise ValueError(f"Unknown Windows partition type 0x{kind:02x}")


def main() -> int:
	ap = argparse.ArgumentParser()
	add_machine_options(ap)
	ap.add_argument("--arc-setup", type=int, default=0, help="If >0, select 'Start Windows NT Setup' in ARC menu at this second")
	ap.add_argument("--case-dir", type=Path, default=Path("/tmp/nt5_qemu"))
	ap.add_argument("--seconds", type=int, default=35)
	ap.add_argument("--shots", default="10,16,22,30", help="Comma-separated screenshot timestamps")
	ap.add_argument("--test-input", type=int, default=0, help="If >0, send USB mouse/kbd events at this second")
	ap.add_argument("--check-services", action="store_true", help="Require the GUI --service-test image to pass")
	ap.add_argument("--check-wow-com", action="store_true", help="Require both WOWPPC cross-architecture COM tests to pass")
	ap.add_argument("--check-persistence", action="store_true", help="Run a two-boot event log and SAM/SECURITY/SYSTEM hive persistence check on a fresh --service-test disk")
	args = ap.parse_args()

	if args.check_persistence:
		if args.disk is None and args.usb_disk is None:
			ap.error("--check-persistence requires an IDE or USB disk image")
		arm_shutdown(args.disk or args.usb_disk, args.case_dir, usb=args.disk is None)
		print("[qemu] persistence boot 1 (seed + clean shutdown)...")
		log1 = run_qemu(args, args.case_dir / "boot1")
		print("[qemu] persistence boot 2 (verify persisted hives)...")
		log2 = run_qemu(args, args.case_dir / "boot2")
		try:
			check_persistence(log1, log2, wow_com=args.check_wow_com)
		except ValueError as e:
			print(f"[qemu] persistence test failed: {e}", file=sys.stderr)
			return 1
		print("[qemu] event log and SAM/SECURITY/SYSTEM hive persistence test passed")
		return 0

	log = run_qemu(args, args.case_dir)
	if args.check_services or args.check_wow_com:
		try:
			check_services(log, wow_com=args.check_wow_com)
		except ValueError as e:
			print(f"[qemu] service test failed: {e}", file=sys.stderr)
			return 1
		print("[qemu] service test passed")
	return 0


if __name__ == "__main__":
	sys.exit(main())
