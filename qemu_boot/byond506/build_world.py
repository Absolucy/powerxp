"""Compile the local Dream Seeker demo with BYOND's matching Windows compiler."""

import os
import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

SOURCES = ("demo.dme", "demo.dm", "demo.dmm", "demo.dmi")


def build_world(bindir: Path, dest: Path) -> None:
	"""Stage a playable world and its editable sources in the guest tree."""
	compiler = bindir.resolve() / "dm.exe"
	with TemporaryDirectory(prefix="powerxp-dm-") as temp:
		work = Path(temp)
		for name in SOURCES:
			shutil.copyfile(Path(__file__).with_name(name), work / name)
		# Keep Wine's first-run setup and registry separate from the user's.
		env = dict(
			os.environ,
			HOME=temp,
			WINEPREFIX=str(work / "wine"),
			WINEDLLOVERRIDES=(
				"mscoree,mshtml,winemenubuilder.exe,winex11.drv,winewayland.drv,winepulse.drv,winealsa.drv="
			),
			LIBGL_ALWAYS_SOFTWARE="1",
			WINEDEBUG="-all",
		)
		result = subprocess.run(["wine", compiler, "demo.dme"], cwd=work, env=env, check=False, timeout=90)
		subprocess.run(["wineserver", "-w"], env=env, check=True, timeout=30)
		result.check_returncode()

		if not (work / "demo.dmb").read_bytes().startswith(b"world bin v506\n"):
			raise ValueError(f"{compiler} did not produce a BYOND 506 world")
		dest.mkdir(parents=True, exist_ok=True)
		for name in (*SOURCES, "demo.dmb", "demo.rsc"):
			shutil.copyfile(work / name, dest / name)
