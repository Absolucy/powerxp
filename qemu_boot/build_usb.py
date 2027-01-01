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
With --ntfs, partition 1 is an 8 MiB FAT16 loader volume. Partition 2 holds
Windows on NTFS. The marker \\xp\\ntfs.p2 selects direct boot from partition 2.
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
from build_disk import (
	DEFAULT_XP_X86_ISO, add_wowppc_options, boot_driver_services, format_windows_partition,
	populate_ntfs, populate_windows_tree, require_storage_drivers, resolve_wowppc_dll,
)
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
LOADER_SECTORS = 8 * 2048


def run(cmd: list[str], env: dict[str, str] | None = None) -> None:
	subprocess.run(cmd, env=env, check=True)


def build_gui_hives(
	hive_dir: Path, *, extra_software: dict | None = None, extra_paths: tuple[str, ...] = (),
	storage_test: bool = False,
	service_test: bool = False,
	g4_pmu: bool = False,
) -> None:
	hive_dir.mkdir(parents=True, exist_ok=True)
	boot_drivers = boot_driver_services("gui")
	if g4_pmu:
		boot_drivers.append(("G4Pmu", "Base", r"system32\drivers\g4pmu.sys", 1))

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

	make_xp_system_hive(
		hive_dir / "SYSTEM", boot_drivers=boot_drivers, subsystems=subsystems, extra_paths=extra_paths,
		boot_execute=["stortest"] if storage_test else [], service_test=service_test,
	)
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
	ntfs: bool = False,
	storage_test: bool = False,
	service_test: bool = False,
	g4_pmu: bool = False,
) -> None:
	if g4_pmu and use_ramdisk:
		raise ValueError("--g4-pmu requires a new Windows tree")
	if g4_pmu and not (OUT_DIR / "g4pmu.sys").is_file():
		raise FileNotFoundError("Run python3 -P drivers/build_drivers.py g4pmu first")
	if service_test and use_ramdisk:
		raise ValueError("--service-test requires a new Windows tree")
	if storage_test and not ntfs:
		raise ValueError("--storage-test requires --ntfs")
	if ntfs:
		if use_ramdisk or use_zstd:
			raise ValueError("--ntfs boots directly and cannot be combined with --ramdisk or --zstd")
		require_storage_drivers("macusb.sys", storage_test)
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

	windows_sectors = fat_mb * 2048
	fat_sectors = LOADER_SECTORS if ntfs else windows_sectors
	windows_start = FAT_START + (LOADER_SECTORS if ntfs else 0)
	total_sectors = windows_start + windows_sectors

	# Apple block 0 and the MBR describe the same partitions as the APM.
	header = bytearray(512)
	struct.pack_into(">2sHI", header, 0, b"ER", 512, total_sectors)
	struct.pack_into("<I", header, 0x1B8, 0x4D414339)  # 'MAC9'
	struct.pack_into("<B3xB3xII", header, 0x1BE, 0x80, 0x06, FAT_START, fat_sectors)
	header[510:512] = b"\x55\xaa"
	entries = [
		(1, 63, b"Apple", b"Apple_partition_map", 3),
		(HFS_START, HFS_SECTORS, b"NT_arcfw", b"Apple_HFS", 0x33),
		(FAT_START, fat_sectors, b"XP_LOADER" if ntfs else b"XP_PPC_USB", b"DOS_FAT_16", 0x33),
	]
	if ntfs:
		struct.pack_into("<B3xB3xII", header, 0x1CE, 0, 0x07, windows_start, windows_sectors)
		entries.append((windows_start, windows_sectors, b"XP_PPC_USB", b"Windows_NTFS", 0x33))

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

		ntfs_img = td_path / "windows.ntfs" if ntfs else None
		windows_img = td_path / "stage.fat" if ntfs else fat_img
		format_windows_partition(windows_img, "XP_PPC_USB", windows_start, windows_sectors, ntfs_img)
		if ntfs:
			with fat_img.open("wb") as f:
				f.truncate(fat_sectors * 512)
			run(["mkfs.fat", "-F", "16", "-s", "2", "-n", "XP_LOADER", str(fat_img)])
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
			build_gui_hives(
				hive_dir, extra_software=bundle.software, extra_paths=bundle.paths,
				storage_test=storage_test, service_test=service_test, g4_pmu=g4_pmu,
			)
			populate_windows_tree(
				str(windows_img), hive_dir, profile="gui", include_wowppc=include_wowppc,
				wowppc_dll=wowppc_dll, syswow32_dir=syswow32_dir, xp_x86_iso=xp_x86_iso,
				byond506=app is not None, bundle=bundle, service_test=service_test,
			)
			if app is not None:
				byond506.install(windows_img, app)
			if g4_pmu:
				run(["mcopy", "-i", str(windows_img), str(OUT_DIR / "g4pmu.sys"), "::/WINDOWS/system32/drivers/"])
			if storage_test:
				run(["mcopy", "-i", str(windows_img), str(OUT_DIR / "stortest.exe"), "::/WINDOWS/system32/"])
			if ntfs_img:
				marker = td_path / "ntfs.p2"
				marker.touch()
				run(["mcopy", "-i", str(fat_img), str(marker), "::/xp/ntfs.p2"])
				populate_ntfs(windows_img, ntfs_img)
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
			if ntfs_img:
				f.seek(windows_start * 512)
				with ntfs_img.open("rb") as src:
					shutil.copyfileobj(src, f)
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
	if ntfs:
		print(f"[usb] built {output} (4 MiB HFS + 8 MiB FAT16 loader + {fat_mb} MiB NTFS)")
		return
	if use_ramdisk:
		mode = "zstd ramdisk" if use_zstd else "ramdisk"
	else:
		mode = "direct USB + zstd ramdisk" if use_zstd else "direct USB (no ramdisk)"
	print(f"[usb] built {output} ({output.stat().st_size // (1024 * 1024)} MiB, {mode}: 4 MiB HFS + {fat_mb} MiB FAT16)")


def main() -> int:
	ap = argparse.ArgumentParser(description="Build bootable Mac99 XP SP1 PowerPC hybrid USB image")
	ap.add_argument("output", nargs="?", type=Path, default=OUT_DIR / "xp_usb.img")
	ap.add_argument("--fat-mb", type=int, help="Windows partition size in MiB (default 144, or 192 with BYOND)")
	ap.add_argument("--byond506", type=Path, metavar="ZIP", help="Install and AOT-compile Windows 506.1251_byond.zip")
	ap.add_argument("--ntfs", action="store_true", help="Direct USB boot from NTFS with a separate FAT16 loader partition")
	ap.add_argument("--service-test", action="store_true", help="Test SCM, LSA, Svchost, RpcSs, COM and EventLog on GUI boot")
	ap.add_argument("--g4-pmu", action="store_true", help="Install the diagnostic MPC7400/7410 polling driver")
	ap.add_argument("--storage-test", action="store_true", help="Run stortest.exe from BootExecute on --ntfs images")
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
		ntfs=args.ntfs,
		g4_pmu=args.g4_pmu,
		storage_test=args.storage_test,
		service_test=args.service_test,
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
