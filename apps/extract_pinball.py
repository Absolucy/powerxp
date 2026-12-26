#!/usr/bin/env python3
"""Extract and expand native PowerPC 3D Pinball - Space Cadet from the NT 4.0 PPC ISO into out/pinball/."""

from __future__ import annotations

import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

APPS_DIR = Path(__file__).resolve().parent
BUILD_ROOT = APPS_DIR.parent
OUT_PINBALL = BUILD_ROOT / "out" / "pinball"

NT4_PPC_ISO = Path("/home/lucy/Documents/Microsoft-Windows-NT-4.0-Workstation-PowerPC.iso")
PINBALL_INX = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT/mergedcomponents/setupinfs/pinball.inx")

sys.path.insert(0, str(APPS_DIR))
from build_classic_pack import verify_imports


def parse_pinball_files() -> list[str]:
	files: list[str] = []
	in_section = False
	for line in PINBALL_INX.read_text(errors="replace").splitlines():
		s = line.strip()
		if s.startswith("["):
			in_section = s.lower() == "[basecopyprogramfiles]"
			continue
		if in_section and s and not s.startswith(";"):
			files.append(s)
	return files


def main() -> int:
	if not NT4_PPC_ISO.exists():
		print(f"[pinball] missing ISO: {NT4_PPC_ISO}", file=sys.stderr)
		return 1

	files = parse_pinball_files()
	r = subprocess.run(["xorriso", "-indev", str(NT4_PPC_ISO), "-ls", "/PPC"], capture_output=True, text=True)
	if r.returncode != 0:
		print(r.stderr, file=sys.stderr)
		return 1
	iso_map: dict[str, str] = {}
	for line in r.stdout.splitlines():
		s = line.strip()
		if s.startswith("'") and s.endswith("'"):
			name = s[1:-1]
			iso_map[name.upper()] = name

	extract_pairs: list[tuple[str, str, bool]] = []
	for fname in files:
		u = fname.upper()
		comp = u[:-1] + "_"
		if u in iso_map:
			extract_pairs.append((fname, iso_map[u], False))
		elif comp in iso_map:
			extract_pairs.append((fname, iso_map[comp], True))
		else:
			print(f"[pinball] missing in ISO: {fname}", file=sys.stderr)
			return 1

	OUT_PINBALL.mkdir(parents=True, exist_ok=True)
	with tempfile.TemporaryDirectory(prefix="nt4_pinball_") as td:
		td_path = Path(td)
		cmd = ["xorriso", "-osirrox", "on", "-indev", str(NT4_PPC_ISO)]
		for _, iso_name, _ in extract_pairs:
			cmd += ["-extract", f"/PPC/{iso_name}", str(td_path / iso_name)]
		res = subprocess.run(cmd, capture_output=True, text=True)
		if res.returncode != 0:
			print(res.stderr, file=sys.stderr)
			return 1

		for dst_name, iso_name, compressed in extract_pairs:
			src_file = td_path / iso_name
			if compressed:
				exp_dir = td_path / "exp"
				exp_dir.mkdir(exist_ok=True)
				for old in exp_dir.iterdir():
					old.unlink()
				ce = subprocess.run(["cabextract", "-q", "-d", str(exp_dir), str(src_file)], capture_output=True, text=True)
				if ce.returncode != 0:
					print(f"[pinball] cabextract failed on {iso_name}:\n{ce.stderr}", file=sys.stderr)
					return 1
				extracted = list(exp_dir.iterdir())
				if len(extracted) != 1:
					print(f"[pinball] unexpected cabextract output for {iso_name}: {extracted}", file=sys.stderr)
					return 1
				shutil.move(str(extracted[0]), str(OUT_PINBALL / dst_name))
			else:
				shutil.copy2(src_file, OUT_PINBALL / dst_name)

	total_bytes = sum(p.stat().st_size for p in OUT_PINBALL.iterdir() if p.is_file())
	print(f"[pinball] extracted {len(extract_pairs)} files ({total_bytes:,} bytes) -> {OUT_PINBALL}")
	bad = verify_imports([OUT_PINBALL / "PINBALL.EXE"])
	return 1 if bad else 0


if __name__ == "__main__":
	sys.exit(main())
