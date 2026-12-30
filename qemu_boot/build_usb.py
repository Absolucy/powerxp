#!/usr/bin/env python3
"""Build a hybrid APM+MBR bootable Mac99 USB stick image for Windows XP SP1 PowerPC.

Layout (default 148 MiB total, 196 MiB with BYOND, direct USB boot with no RAM disk):
  Sector 0         : Apple Driver Descriptor Map ('ER') + hybrid MBR (part 1 = FAT16 @ 8192)
  Sectors 1..63    : Apple Partition Map (Apple, NT_arcfw HFS, XP_PPC_USB FAT16)
  Sectors 64..8191 : HFS volume 'NT_arcfw' (partition :2 in Open Firmware) with latest
                     stage1.elf, stage2.elf (auto-finds \\xp\\osloader.exe), System/BootX,
                     Drivers/Apple_Driver_ATA.*, boot.img, and drivers.img
  Sectors 8192..end: FAT16 volume 'XP_PPC_USB' (partition 1 in ARC/NT) containing
                     \\xp\\osloader.exe, \\xp\\hal.dll, and \\WINDOWS\\... directly
                     (or \\xp.img when --ramdisk is passed).
"""

from __future__ import annotations

import argparse
import os
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

QEMU_BOOT_DIR = Path(__file__).resolve().parent
HARNESS_DIR = QEMU_BOOT_DIR.parent
OUT_DIR = HARNESS_DIR / "out"
MACINTOSH_DIR = Path("/home/lucy/Code/random-bs/maciNTosh")
BASE_ISO = Path("/home/lucy/Documents/maciNTosh-releases/local/nt_arcfw_mac99_local.iso")

sys.path.insert(0, str(QEMU_BOOT_DIR))
sys.path.insert(0, str(HARNESS_DIR / "third_party"))
import byond506
import packages
from build_disk import DEFAULT_XP_X86_ISO, add_wowppc_options, populate_windows_tree, resolve_wowppc_dll
from mk_system_hive import (
	REG_EXPAND_SZ,
	REG_MULTI_SZ,
	_merge_tree,
	make_xp_empty_hive,
	make_xp_sam_hive,
	make_xp_software_hive,
	make_xp_system_hive,
	utf16le_multi,
	utf16le_z,
)

HFS_START = 64
HFS_SECTORS = 8192 - HFS_START  # 8128 sectors (~3.97 MiB)
FAT_START = 8192


def run(cmd: list[str], env: dict[str, str] | None = None) -> None:
	subprocess.run(cmd, env=env, check=True)


def build_gui_hives(
	hive_dir: Path, *, extra_software: dict | None = None, extra_paths: tuple[str, ...] = (),
) -> None:
	hive_dir.mkdir(parents=True, exist_ok=True)
	boot_drivers: list[tuple[str, str, str, int]] = []
	if (OUT_DIR / "ramdisk.sys").exists():
		boot_drivers.append(("Ramdisk", "Boot Bus Extender", "system32\\drivers\\ramdisk.sys", 1))
	if (OUT_DIR / "macide.sys").exists():
		boot_drivers.append(("macide", "Primary Disk", "system32\\drivers\\macide.sys", 1))
	if (OUT_DIR / "fastfat.sys").exists():
		boot_drivers.append(("Fastfat", "Boot File System", "system32\\drivers\\fastfat.sys", 2))
	if (OUT_DIR / "ksecdd.sys").exists():
		boot_drivers.append(("KSecDD", "Base", "system32\\drivers\\ksecdd.sys", 1))
	if (OUT_DIR / "null.sys").exists():
		boot_drivers.append(("Null", "Base", "system32\\drivers\\null.sys", 1))
	if (OUT_DIR / "npfs.sys").exists():
		boot_drivers.append(("Npfs", "File System", "system32\\drivers\\npfs.sys", 2))
	if (OUT_DIR / "macusb.sys").exists():
		boot_drivers.append(("macusb", "Keyboard Port", "system32\\drivers\\macusb.sys", 1))
	if (OUT_DIR / "mouclass.sys").exists():
		boot_drivers.append(("mouclass", "Pointer Class", "system32\\drivers\\mouclass.sys", 1))
	if (OUT_DIR / "kbdclass.sys").exists():
		boot_drivers.append(("kbdclass", "Keyboard Class", "system32\\drivers\\kbdclass.sys", 1))
	if (OUT_DIR / "r128mp.sys").exists():
		boot_drivers.append(("r128mp", "Video Init", "system32\\drivers\\r128mp.sys", 1))
	if (OUT_DIR / "macfb.sys").exists():
		boot_drivers.append(("macfb", "Video", "system32\\drivers\\macfb.sys", 1))
	if (OUT_DIR / "macsnd.sys").exists():
		boot_drivers.append(("macsnd", "Base", "system32\\drivers\\macsnd.sys", 1))
	if (OUT_DIR / "ndis.sys").exists():
		boot_drivers.append(("NDIS", "NDIS Wrapper", "system32\\drivers\\ndis.sys", 1))
	if (OUT_DIR / "gmacdrv.sys").exists():
		boot_drivers.append(("gmacdrv", "NDIS", "system32\\drivers\\gmacdrv.sys", 1))
	if (OUT_DIR / "tcpip.sys").exists():
		boot_drivers.append(("Tcpip", "PNP_TDI", "system32\\drivers\\tcpip.sys", 1))
	if (OUT_DIR / "afd.sys").exists():
		boot_drivers.append(("AFD", "TDI", "system32\\drivers\\afd.sys", 1))

	subsystems = {
		"Kmode": (REG_EXPAND_SZ, utf16le_z("\\SystemRoot\\System32\\win32k.sys")),
		"Required": (REG_MULTI_SZ, utf16le_multi(["Windows"])),
		"Windows": (
			REG_EXPAND_SZ,
			utf16le_z(
				"%SystemRoot%\\system32\\csrss.exe ObjectDirectory=\\Windows "
				"SharedSection=1024,3072,512 Windows=On SubSystemType=Windows "
				"ServerDll=basesrv,1 ServerDll=winsrv:UserServerDllInitialization,3 "
				"ServerDll=winsrv:ConServerDllInitialization,2 ProfileControl=Off MaxRequestThreads=16"
			),
		),
	}

	make_xp_system_hive(hive_dir / "SYSTEM", boot_drivers=boot_drivers, subsystems=subsystems, extra_paths=extra_paths)
	make_xp_software_hive(hive_dir / "SOFTWARE", extra_software=extra_software)
	make_xp_empty_hive(hive_dir / "DEFAULT", "DEFAULT")
	make_xp_sam_hive(hive_dir / "SAM")
	make_xp_empty_hive(hive_dir / "SECURITY", "SECURITY")


def build_usb_image(
	output: Path,
	fat_mb: int,
	use_ramdisk: bool = False,
	include_wowppc: bool = True,
	use_zstd: bool = False,
	zstd_level: int = 19,
	wowppc_dll: Path | None = None,
	syswow32_dir: Path | None = None,
	xp_x86_iso: Path | None = DEFAULT_XP_X86_ISO,
	byond_zip: Path | None = None,
	include_third_party: bool = True,
) -> None:
	stage1 = MACINTOSH_DIR / "arcloader_unin/stage1.elf"
	stage2 = MACINTOSH_DIR / "arcunin/stage2.elf"
	osloader = OUT_DIR / "osloader.exe"
	hal = OUT_DIR / "hal.dll"
	xp_img = OUT_DIR / "xp.img"

	required = [BASE_ISO, stage1, stage2, osloader, hal]
	aot = MACINTOSH_DIR / "wx86cpu/target/release/wx86-aot"
	if byond_zip is not None:
		if use_ramdisk or not include_wowppc:
			raise ValueError("--byond506 needs a newly assembled USB Windows tree with WOWPPC")
		if wowppc_dll is None:
			wowppc_dll = resolve_wowppc_dll(None)
		if wowppc_dll is None or not wowppc_dll.is_file():
			raise FileNotFoundError("BYOND requires wowppc.dll. Build it or supply --wowppc-dll PATH.")
		required.extend([byond_zip, aot])
	if use_ramdisk:
		required.append(xp_img)
	for p in required:
		if not p.exists():
			raise FileNotFoundError(f"Missing required input: {p}")

	fat_sectors = fat_mb * 2048
	total_sectors = FAT_START + fat_sectors

	# Build hybrid sector 0 (ER Apple block0 + MBR partition 1 covering FAT16).
	header = bytearray(512)
	struct.pack_into(">2sHI", header, 0, b"ER", 512, total_sectors)
	struct.pack_into("<I", header, 0x1B8, 0x4D414339)  # 'MAC9'
	# Active FAT16 partition 1 (type 0x06) at LBA 8192.
	struct.pack_into("<B3xB3xII", header, 0x1BE, 0x80, 0x06, FAT_START, fat_sectors)
	header[510:512] = b"\x55\xaa"

	entries = [
		(1, 63, b"Apple", b"Apple_partition_map", 3),
		(HFS_START, HFS_SECTORS, b"NT_arcfw", b"Apple_HFS", 0x33),
		(FAT_START, fat_sectors, b"XP_PPC_USB", b"DOS_FAT_16", 0x33),
	]

	output.parent.mkdir(parents=True, exist_ok=True)
	tmp_out = output.with_suffix(output.suffix + ".tmp")
	if tmp_out.exists():
		tmp_out.unlink()

	with tempfile.TemporaryDirectory() as td:
		td_path = Path(td)
		iso_dir = td_path / "iso"
		iso_dir.mkdir()
		fat_img = td_path / "fat16.img"
		hfs_home = td_path / "home"
		hfs_home.mkdir()

		# Extract HFS payload files from base ARC ISO and swap in latest stage1/stage2.
		run(["xorriso", "-osirrox", "on", "-indev", str(BASE_ISO), "-extract", "/", str(iso_dir)])
		for p in iso_dir.rglob("*"):
			os.chmod(p, p.stat().st_mode | 0o200)
		shutil.copy2(stage1, iso_dir / "stage1.elf")
		shutil.copy2(stage2, iso_dir / "stage2.elf")

		# Build FAT16 partition image.
		with fat_img.open("wb") as f:
			f.truncate(fat_sectors * 512)
		run(["mkfs.fat", "-F", "16", "-n", "XP_PPC_USB", str(fat_img)])
		run(["mmd", "-i", str(fat_img), "::/xp"])
		run(["mcopy", "-i", str(fat_img), str(osloader), "::/xp/osloader.exe"])
		run(["mcopy", "-i", str(fat_img), str(hal), "::/xp/hal.dll"])
		if use_ramdisk:
			if use_zstd:
				zst_img = td_path / "xp.zst"
				run(["zstd", f"-{zstd_level}", "-T0", "-f", "-o", str(zst_img), str(xp_img)])
				run(["mcopy", "-i", str(fat_img), str(zst_img), "::/xp.zst"])
			else:
				run(["mcopy", "-i", str(fat_img), str(xp_img), "::/xp.img"])
		else:
			hive_dir = td_path / "hives"
			app = byond506.prepare(byond_zip, aot, td_path) if byond_zip is not None else None
			bundle = packages.prepare() if include_third_party else packages.Bundle()
			if app:
				_merge_tree(bundle.software, byond506.software_keys())
			build_gui_hives(hive_dir, extra_software=bundle.software, extra_paths=bundle.paths)
			populate_windows_tree(
				str(fat_img), hive_dir, profile="gui", include_wowppc=include_wowppc,
				wowppc_dll=wowppc_dll, syswow32_dir=syswow32_dir, xp_x86_iso=xp_x86_iso,
				byond506=app is not None, bundle=bundle,
			)
			if app is not None:
				byond506.install(fat_img, app)
			if use_zstd:
				zst_img = td_path / "xp.zst"
				run(["zstd", f"-{zstd_level}", "-T0", "-f", "-o", str(zst_img), str(fat_img)])
				run(["mcopy", "-i", str(fat_img), str(zst_img), "::/xp.zst"])

		# Assemble final hybrid image.
		with tmp_out.open("wb") as f:
			f.write(header)
			for start, size, name, kind, status in entries:
				entry = bytearray(512)
				struct.pack_into(
					">2s2xIII32s32sIII",
					entry,
					0,
					b"PM",
					len(entries),
					start,
					size,
					name,
					kind,
					0,
					size,
					status,
				)
				f.write(entry)
			f.seek(FAT_START * 512)
			with fat_img.open("rb") as ff:
				shutil.copyfileobj(ff, f)
			f.truncate(total_sectors * 512)

		# Format and populate HFS partition 1 (first Apple_HFS partition in APM, Open Firmware :2).
		hfs_env = {**os.environ, "HOME": str(hfs_home)}
		run(["hformat", "-l", "NT_arcfw", str(tmp_out), "1"], env=hfs_env)
		run(["hmount", str(tmp_out), "1"], env=hfs_env)
		try:
			run(["hmkdir", ":Drivers", ":System"], env=hfs_env)
			for src in sorted(iso_dir.rglob("*")):
				if not src.is_file():
					continue
				rel = src.relative_to(iso_dir)
				dst = ":" + ":".join(rel.parts)
				run(["hcopy", "-r", str(src), dst], env=hfs_env)
				is_img = src.suffix == ".img"
				ftype = "DDim" if is_img else ("tbxi" if src.name == "BootX" else "????")
				fcre = "ddsk" if is_img else "UNIX"
				run(["hattrib", "-t", ftype, "-c", fcre, dst], env=hfs_env)
			run(["hattrib", "-b", ":System"], env=hfs_env)
		finally:
			run(["humount"], env=hfs_env)

	tmp_out.replace(output)
	if use_ramdisk:
		mode = "zstd ramdisk" if use_zstd else "ramdisk"
	else:
		mode = "direct USB + zstd ramdisk" if use_zstd else "direct USB (no ramdisk)"
	print(f"[usb] built {output} ({output.stat().st_size // (1024 * 1024)} MiB, {mode}: 4 MiB HFS + {fat_mb} MiB FAT16)")


def main() -> int:
	ap = argparse.ArgumentParser(description="Build bootable Mac99 XP SP1 PowerPC hybrid USB image")
	ap.add_argument("output", nargs="?", type=Path, default=OUT_DIR / "xp_usb.img")
	ap.add_argument("--fat-mb", type=int, help="FAT16 partition size in MiB (default 144, or 192 with BYOND)")
	ap.add_argument("--byond506", type=Path, metavar="ZIP", help="Install and AOT-compile Windows 506.1251_byond.zip")
	ap.add_argument("--ramdisk", action="store_true", help="Pack xp.img RAM disk instead of direct \\WINDOWS layout")
	ap.add_argument("--zstd", action="store_true", help="Compress RAM disk image with zstd (::/xp.zst)")
	ap.add_argument("--zstd-level", type=int, default=19, help="zstd compression level when --zstd is set (default 19)")
	add_wowppc_options(ap)
	ap.add_argument("--no-third-party", action="store_true", help="Skip bundled applications on new Windows trees")
	args = ap.parse_args()
	if args.byond506 and (args.ramdisk or args.no_wowppc):
		ap.error("--byond506 is incompatible with --ramdisk and --no-wowppc")
	if args.fat_mb is None:
		args.fat_mb = 192 if args.byond506 else 144
	build_usb_image(
		args.output,
		args.fat_mb,
		use_ramdisk=args.ramdisk,
		include_wowppc=not args.no_wowppc,
		include_third_party=not args.no_third_party,
		wowppc_dll=args.wowppc_dll,
		syswow32_dir=args.syswow32_dir,
		xp_x86_iso=args.xp_x86_iso,
		byond_zip=args.byond506,
		use_zstd=args.zstd,
		zstd_level=args.zstd_level,
	)
	return 0


if __name__ == "__main__":
	sys.exit(main())
