"""Install the Windows BYOND 506.1251 release and matching WOWPPC translations."""

import hashlib
import struct
import subprocess
from pathlib import Path
from zipfile import ZipFile

from build_disk import make_lnk_bytes, mcopy, mmd
from mk_system_hive import REG_SZ, utf16le_z

from .build_world import build_world

ARCHIVE_SHA256 = "30a4bb8eed887547d32ae8ff33c6098214959dda05a6f801e10acb012c0c12f7"
INSTALL = r"C:\Program Files\BYOND"
DEMO = INSTALL + r"\demo\demo.dmb"


def software_keys() -> dict:
	classes = {}
	for ext, name, app in (
		("dmb", "BYOND World", "dreamseeker"),
		("dme", "Dream Maker Environment", "dreammaker"),
		("dm", "Dream Maker Source", "dreammaker"),
	):
		progid = "BYOND." + ext
		exe = rf"{INSTALL}\bin\{app}.exe"
		classes["." + ext] = {"": (REG_SZ, utf16le_z(progid))}
		classes[progid] = {
			"": (REG_SZ, utf16le_z(name)),
			"DefaultIcon": {"": (REG_SZ, utf16le_z(f'"{exe}",0'))},
			"shell": {"open": {"command": {"": (REG_SZ, utf16le_z(f'"{exe}" "%1"'))}}},
		}
	return {
		"Dantom": {"BYOND": {"installpath": (REG_SZ, utf16le_z(INSTALL))}},
		"Classes": classes,
	}


def prepare(archive: Path, compiler: Path, work: Path) -> Path:
	# The demo build runs dm.exe from this archive. Pin the release before extraction.
	with archive.open("rb") as src:
		if hashlib.file_digest(src, "sha256").hexdigest() != ARCHIVE_SHA256:
			raise ValueError(f"{archive}: expected the original Windows 506.1251_byond.zip")
		with ZipFile(src) as release:
			release.extractall(work)
	root = work / "byond"
	bin_dir = root / "bin"
	# Snapshot before translating so a newly written .aot.dll is never an input.
	for pe in sorted(bin_dir.iterdir()):
		if pe.suffix.lower() in (".exe", ".dll"):
			subprocess.run([compiler, "--wowppc", "--mcpu", "750", pe], check=True)
			if not pe.with_name(pe.name + ".aot.dll").is_file():
				raise FileNotFoundError(f"No WOWPPC sidecar generated for {pe}")
	build_world(bin_dir, root / "demo")
	return root


def install(fat: Path, root: Path) -> None:
	part = str(fat)
	mmd(part, "::/Program Files")
	subprocess.run(["mcopy", "-s", "-i", part, root, "::/Program Files/BYOND"], check=True)
	with fat.open("rb") as src:
		src.seek(39)  # FAT16 BPB volume serial for the shortcut's LinkInfo.
		(serial,) = struct.unpack("<I", src.read(4))
	users = "::/Documents and Settings/All Users"
	menu = users + "/Start Menu/Programs/BYOND 506.1251"
	mmd(part, menu)
	for label, app, args in (
		("BYOND", "byond", ""),
		("Dream Maker", "dreammaker", ""),
		("Dream Daemon", "dreamdaemon", ""),
		("Dream Seeker", "dreamseeker", ""),
		("BYOND 506 Demo", "dreamseeker", f'"{DEMO}"'),
	):
		exe = rf"{INSTALL}\bin\{app}.exe"
		link = root.parent / f"{label}.lnk"
		link.write_bytes(make_lnk_bytes(
			exe, working_dir=INSTALL, icon_path=exe, arguments=args, volume_serial=serial,
		))
		mcopy(part, link, f"{menu}/{link.name}")
		mcopy(part, link, f"{users}/Desktop/{link.name}")
