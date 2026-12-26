#!/usr/bin/env python3
"""Build Windows XP SP1 Luna visual style (out/luna.msstyles) and Bliss wallpaper (out/Bliss.bmp)."""

from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path

LUNA_DIR = Path(__file__).resolve().parent
HARNESS_DIR = LUNA_DIR.parent
OUT_DIR = HARNESS_DIR / "out"
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")


def win_path(p: Path) -> str:
	return "Z:" + str(p.resolve()).replace("/", "\\")


def main() -> int:
	OUT_DIR.mkdir(parents=True, exist_ok=True)
	out_mst = OUT_DIR / "luna.msstyles"
	luna_src = XP_ROOT / "shell/themes/themedir/luna"

	env = os.environ.copy()
	env["DISPLAY"] = ""
	env["WINEDEBUG"] = "-all"
	env["WINEPATH"] = win_path(XP_ROOT / "tools/x86")

	cmd = [
		"wine",
		str(XP_ROOT / "tools/x86/packthem.exe"),
		"/o", win_path(out_mst),
		"/k", win_path(luna_src),
	]
	print("[luna] packthem.exe -> out/luna.msstyles")
	r = subprocess.run(cmd, env=env, capture_output=True, text=True)
	if r.returncode != 0 or not out_mst.exists():
		sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
		return r.returncode or 1
	print(f"[luna] OK {out_mst} ({out_mst.stat().st_size:,} B)")

	bliss_jpg = XP_ROOT / "shell/wallpaper/common/bliss.jpg"
	out_bmp = OUT_DIR / "Bliss.bmp"
	if bliss_jpg.exists():
		subprocess.run(
			["magick", str(bliss_jpg), "-resize", "800x600!", "-type", "TrueColor", f"BMP3:{out_bmp}"],
			check=True,
		)
		print(f"[luna] OK {out_bmp} ({out_bmp.stat().st_size:,} B)")

	return 0


if __name__ == "__main__":
	sys.exit(main())
