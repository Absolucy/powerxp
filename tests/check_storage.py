#!/usr/bin/env python3
"""Validate one fresh --storage-test boot or both serial logs from a persistence run."""

import argparse
import re
from pathlib import Path
from uuid import UUID


def check_boot(log: str, phase: str, drive: str) -> UUID:
	if "[mountmgr] boot fallback" in log:
		raise ValueError("the boot volume used the kernel's drive letter fallback")
	lines = [line for line in log.splitlines() if "[stortest]" in line]
	if len(lines) != 4 or lines[0] != f"[stortest] checking {drive}:":
		raise ValueError(f"expected one complete run on {drive}:, got {lines!r}")
	prefix = rf"[stortest] MountMgr {drive}: \??\Volume"
	match = re.fullmatch(re.escape(prefix) + r"\{([0-9a-fA-F-]{36})\} ID=12 bytes", lines[1])
	if not match:
		raise ValueError(f"expected Mount Manager mapping, got {lines[1]!r}")
	volume = UUID(match.group(1))
	if not volume.int or not re.fullmatch(r"\[stortest\] NTFS cluster=[1-9]\d* record=[1-9]\d*", lines[2]):
		raise ValueError(f"invalid volume or NTFS geometry: {lines[1:3]!r}")
	if lines[3] != f"[stortest] PASS {phase}":
		raise ValueError(f"expected {phase}, got {lines[3]!r}")
	return volume


def check_storage(first: str, second: str | None = None, drive: str = "C") -> UUID:
	volume = check_boot(first, "seeded", drive)
	if second is not None and check_boot(second, "verified", drive) != volume:
		raise ValueError("volume GUID changed across boots")
	return volume


def main() -> None:
	parser = argparse.ArgumentParser(description=__doc__)
	parser.add_argument("first", type=Path)
	parser.add_argument("second", type=Path, nargs="?")
	parser.add_argument("--drive", default="C", type=str.upper, choices=tuple("ABCDEFGHIJKLMNOPQRSTUVWXYZ"))
	args = parser.parse_args()
	try:
		volume = check_storage(
			args.first.read_text(errors="replace"),
			args.second.read_text(errors="replace") if args.second else None,
			args.drive,
		)
	except ValueError as exc:
		parser.exit(1, f"[storage] {exc}\n")
	print(f"[storage] {args.drive}: NTFS, Mount Manager volume {volume}, "
	      f"{'persistence verified' if args.second else 'seeded'}")


if __name__ == "__main__":
	main()
