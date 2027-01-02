#!/usr/bin/env python3
"""Build a Mac99 ARC+MBR disk image for booting XP SP1 PowerPC in QEMU."""

from __future__ import annotations

import argparse
import os
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HARNESS_DIR = Path(__file__).resolve().parent.parent
OUT_DIR = HARNESS_DIR / "out"
QEMU_BOOT_DIR = Path(__file__).resolve().parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
DEFAULT_WOWPPC_DLL = Path("/home/lucy/Code/random-bs/maciNTosh/wx86cpu/wowppc.dll")
DEFAULT_XP_X86_ISO = Path("/home/lucy/Documents/References/other-crap/en_windows_xp_sp1.iso")
SYSWOW32_CACHE_DIR = OUT_DIR / "syswow32"
SYSWOW32_UNCOMPRESSED = ("ntdll.dll", "imagehlp.dll")
SYSWOW32_FILES = (
	*SYSWOW32_UNCOMPRESSED, "kernel32.dll", "user32.dll", "gdi32.dll", "msvcrt.dll",
	"advapi32.dll", "rpcrt4.dll", "secur32.dll", "shlwapi.dll", "shell32.dll", "comctl32.dll",
	"comdlg32.dll", "ole32.dll", "oleaut32.dll", "uxtheme.dll", "imm32.dll", "version.dll",
	"msimg32.dll", "winmm.dll", "winspool.drv", "ws2_32.dll", "ws2help.dll", "wsock32.dll",
	"msafd.dll", "mswsock.dll", "wshtcpip.dll", "iphlpapi.dll", "dnsapi.dll", "riched20.dll",
	"riched32.dll", "psapi.dll", "netapi32.dll", "crypt32.dll", "msasn1.dll", "rsaenh.dll",
	"mfc42.dll", "msvcp60.dll", "mpr.dll", "shfolder.dll", "wininet.dll", "urlmon.dll",
	"calc.exe", "winmine.exe", "notepad.exe",
)
SYSWOW32_BYOND506_FILES = (
	# BYONDCore, FMOD and the WebBrowser control used by Dream Seeker.
	"msvcirt.dll", "msacm32.dll", "dsound.dll", "oleacc.dll", "oledlg.dll",
	"shdocvw.dll", "shdoclc.dll", "browseui.dll", "browselc.dll", "mshtml.dll",
	"mshtmled.dll", "jscript.dll", "mlang.dll", "msls31.dll", "usp10.dll",
	"actxprxy.dll", "hlink.dll", "iepeers.dll", "imgutil.dll", "pngfilt.dll", "url.dll",
)

sys.path.insert(0, str(QEMU_BOOT_DIR))
sys.path.insert(0, str(HARNESS_DIR / "third_party"))
import packages
from mk_system_hive import make_xp_empty_hive, make_xp_sam_hive, make_xp_software_hive, make_xp_system_hive

SECTOR = 512
P1_LBA, P1_CNT = 64, 1984          # 992 KiB PReP (NVRAM at sector 1345)
P2_LBA, P2_CNT = 2048, 294912      # 144 MiB FAT16 or NTFS (OS partition)
P3_LBA, P3_CNT = P2_LBA + P2_CNT, 65536  # 32 MiB FAT16 (ARC system partition)
TOTAL_SECTORS = P3_LBA + P3_CNT    # 362,496 sectors = 177 MiB
NVRAM_SECTOR = 1345


def run(cmd: list[str]) -> None:
	subprocess.run(cmd, check=True)


def mmd(img: str, path: str) -> None:
	subprocess.run(["mmd", "-D", "s", "-i", img, path], check=False, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def mcopy(img: str, src: Path, dst: str) -> None:
	run(["mcopy", "-o", "-i", img, str(src), dst])


def add_wowppc_options(ap: argparse.ArgumentParser) -> None:
	ap.add_argument("--no-wowppc", action="store_true", help="Skip staging wowppc.dll and SysWOW32")
	ap.add_argument("--wowppc-dll", type=Path, default=None, help="Path to wowppc.dll")
	ap.add_argument("--syswow32-dir", type=Path, default=None, help="Pre-extracted XP SP1 x86 SysWOW32 directory")
	ap.add_argument("--xp-x86-iso", type=Path, default=DEFAULT_XP_X86_ISO, help="XP SP1 x86 ISO for SysWOW32 extraction")


def resolve_wowppc_dll(wowppc_dll: Path | None) -> Path | None:
	for cand in (wowppc_dll, OUT_DIR / "wowppc.dll", DEFAULT_WOWPPC_DLL):
		if cand is not None and cand.is_file():
			return cand
	return None


def _pe32_image_range(path: Path) -> tuple[int, int]:
	"""Return the preferred [ImageBase, ImageBase + SizeOfImage) from a PE32 image."""
	with path.open("rb") as f:
		dos = f.read(64)
		if len(dos) != 64 or dos[:2] != b"MZ":
			raise ValueError(f"Invalid DOS header in {path}")
		f.seek(struct.unpack_from("<I", dos, 0x3C)[0])
		header = f.read(24)  # PE signature and COFF header
		if len(header) != 24 or header[:4] != b"PE\0\0" or struct.unpack_from("<H", header, 20)[0] < 60:
			raise ValueError(f"Invalid PE header in {path}")
		optional = f.read(60)  # through SizeOfImage
	if len(optional) != 60 or struct.unpack_from("<H", optional)[0] != 0x10B:
		raise ValueError(f"Invalid PE32 header in {path}")
	base = struct.unpack_from("<I", optional, 28)[0]
	size = struct.unpack_from("<I", optional, 56)[0]
	if not size or base + size > 1 << 32:
		raise ValueError(f"Invalid PE32 image range in {path}")
	return base, base + size


def check_wowppc_user32(native: Path, files: list[Path]) -> None:
	# win32k shares native USER32 callback addresses with WOWPPC. A guest
	# branch to the same address would be mistaken for a native callback.
	start, end = _pe32_image_range(native)
	for guest in files:
		if guest.suffix.lower() not in (".dll", ".drv"):
			continue
		low, high = _pe32_image_range(guest)
		if start < high and low < end:
			raise ValueError(
				f"WOWPPC native {native} [0x{start:08X}, 0x{end:08X}) overlaps "
				f"x86 {guest} [0x{low:08X}, 0x{high:08X}). Rebuild native USER32 with win32gui/build_win32_gui.py."
			)


def syswow32_files(*, byond506: bool = False) -> tuple[str, ...]:
	return SYSWOW32_FILES + SYSWOW32_BYOND506_FILES if byond506 else SYSWOW32_FILES


def check_syswow32(directory: Path, *, complete: bool = False, byond506: bool = False) -> list[Path]:
	core = ("ntdll.dll", "kernel32.dll", "user32.dll", "gdi32.dll")
	if complete:
		# Only stage the requested CD members, even if the cache has extra files.
		required = syswow32_files(byond506=byond506)
		files = {name: directory / name for name in required}
	else:
		# Pre-extracted trees may have uppercase CD names and additional apps.
		files = {p.name.lower(): p for p in directory.iterdir() if p.is_file()}
		if byond506:
			# The app needs the base libraries as well as the BYOND additions.
			required = tuple(name for name in syswow32_files(byond506=True) if not name.endswith(".exe"))
		else:
			required = (*core, "msafd.dll", "mswsock.dll")
	missing = [name for name in required if name not in files or not files[name].is_file()]
	if missing:
		raise FileNotFoundError(f"{directory} missing SysWOW32 files: {', '.join(missing)}")

	# The SP1 syscall gate and USER structures must match the PPC builds.
	# VS_FIXEDFILEINFO starts with its signature, format version and file version.
	sp1 = struct.pack("<4I", 0xFEEF04BD, 0x10000, 0x00050001, (2600 << 16) | 1106)
	for name in core:
		if sp1 not in files[name].read_bytes():
			raise ValueError(f"{files[name]}: WOWPPC requires XP SP1 x86 (5.1.2600.1106)")
	if b"MSWSOCK.WSPStartup" not in files["msafd.dll"].read_bytes():
		raise ValueError("SysWOW32 needs the XP SP1 msafd.dll forwarder")
	return sorted(files.values())


def ensure_syswow32(cache_dir: Path, iso_path: Path | None, *, byond506: bool = False) -> Path:
	stamp = cache_dir.with_name(cache_dir.name + ".source")
	previous = stamp.read_text().splitlines() if stamp.is_file() else []
	# A base-only refresh from another CD can leave old optional DLLs in the
	# cache. Only reuse those files if they came from the same extraction.
	has_profile = not byond506 or previous[3:] == ["byond506"]
	if iso_path is None or not iso_path.is_file():
		if not previous or not has_profile or (iso_path is not None and previous[0] != str(iso_path.resolve())):
			raise FileNotFoundError(f"Missing XP SP1 x86 ISO: {iso_path}. Supply --syswow32-dir or use --no-wowppc.")
		check_syswow32(cache_dir, complete=True, byond506=byond506)
		return cache_dir

	info = iso_path.stat()
	source = [str(iso_path.resolve()), str(info.st_size), str(info.st_mtime_ns)]
	if previous[:3] == source and has_profile:
		try:
			check_syswow32(cache_dir, complete=True, byond506=byond506)
			return cache_dir
		except (FileNotFoundError, ValueError):
			pass  # Repair a missing or incompatible file from the original CD.

	# 7z can succeed with missing members. Expand into an empty directory so
	# an old SP3 cache cannot supply missing files or the old msafd.dll alias.
	cache_dir.mkdir(parents=True, exist_ok=True)
	files = syswow32_files(byond506=byond506)
	with tempfile.TemporaryDirectory(dir=cache_dir.parent) as td:
		stage = Path(td)
		members = [
			"I386/" + (name if name in SYSWOW32_UNCOMPRESSED else name[:-1] + "_").upper()
			for name in files
		]
		subprocess.run(
			["7z", "e", "-y", f"-o{stage}", str(iso_path), *members],
			check=True, stdout=subprocess.DEVNULL,
		)
		missing = [member for member in members if not (stage / Path(member).name).is_file()]
		if missing:
			raise FileNotFoundError(f"{iso_path} missing SysWOW32 files: {', '.join(missing)}")
		for name in SYSWOW32_UNCOMPRESSED:
			(stage / name.upper()).rename(stage / name)
		run(["cabextract", "-q", "-L", "-d", str(stage), *map(str, sorted(stage.glob("*_")))])
		check_syswow32(stage, complete=True, byond506=byond506)
		stamp.unlink(missing_ok=True)
		for name in files:
			(stage / name).replace(cache_dir / name)
		if byond506:
			source.append("byond506")
		stamp.write_text("\n".join(source) + "\n")
	return cache_dir


def _make_target_idlist(target_path: str) -> bytes:
	"""Build a valid Windows XP ITEMIDLIST (My Computer -> Drive -> Folders -> File)."""
	# IDREGITEM for My Computer {20D04FE0-3AEA-1069-A2D8-08002B30309D}
	clsid_mycomp = bytes([
		0xE0, 0x4F, 0xD0, 0x20, 0xEA, 0x3A, 0x69, 0x10,
		0xA2, 0xD8, 0x08, 0x00, 0x2B, 0x30, 0x30, 0x9D,
	])
	id_mycomp = struct.pack("<HBB16s", 20, 0x1F, 0x50, clsid_mycomp)

	# IDDRIVE (25 bytes, SHID_COMPUTER_FIXED = 0x2F)
	drive = (target_path[:2] + "\\").encode("ascii")[:3].ljust(4, b"\x00")
	id_drive = struct.pack("<HB4sQQH", 25, 0x2F, drive, 0, 0, 0)

	parts = [p for p in target_path[3:].split("\\") if p]
	items = bytearray(id_mycomp + id_drive)
	for idx, comp in enumerate(parts):
		is_dir = idx < len(parts) - 1
		b_flags = 0x31 if is_dir else 0x32  # SHID_FS_DIRECTORY / SHID_FS_FILE
		w_attrs = 0x10 if is_dir else 0x20  # FILE_ATTRIBUTE_DIRECTORY / ARCHIVE
		name_b = comp.encode("ascii") + b"\x00"
		# IDFOLDER: WORD cb, BYTE bFlags, BYTE pad, DWORD dwSize, WORD date, WORD time, WORD wAttrs, CHAR cFileName[]
		body = struct.pack("<BBIHHH", b_flags, 0, 0, 0, 0, w_attrs) + name_b
		if len(body) & 1:
			body += b"\x00"
		items += struct.pack("<H", 2 + len(body)) + body

	items += struct.pack("<H", 0)  # ITEMIDLIST terminator
	return struct.pack("<H", len(items)) + bytes(items)


def make_lnk_bytes(
	target_path: str, working_dir: str = "C:\\WINDOWS\\system32", icon_path: str | None = None,
	description: str = "", *, arguments: str = "", volume_serial: int = 0x58505043,
) -> bytes:
	"""Build a valid MS-SHLLINK (.lnk) with LinkTargetIDList, LinkInfo, Unicode StringData, and EXP_SZ_LINK."""
	# Flags: HasLinkTargetIDList (0x01) | HasLinkInfo (0x02) | HasWorkingDir (0x10) | IsUnicode (0x80) | HasExpString (0x200)
	flags = 0x01 | 0x02 | 0x10 | 0x80 | 0x200
	if description:
		flags |= 0x04  # HasName
	if arguments:
		flags |= 0x20  # HasArguments
	if icon_path:
		flags |= 0x40  # HasIconLocation

	# 76-byte ShellLinkHeader
	clsid_shell_link = bytes([
		0x01, 0x14, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
		0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46,
	])
	header = struct.pack(
		"<I16sIIQQQIIIHHII",
		0x4C, clsid_shell_link, flags, 0x20,  # FILE_ATTRIBUTE_ARCHIVE
		0, 0, 0, 0, 0, 1,  # SW_SHOWNORMAL
		0, 0, 0, 0,
	)

	idlist = _make_target_idlist(target_path)

	# VolumeID (fixed local drive, empty label) + LocalBasePath (ANSI)
	vol_id = struct.pack("<IIII", 17, 3, volume_serial, 16) + b"\x00"
	local_base = target_path.encode("ascii") + b"\x00"
	common_suffix = b"\x00"
	link_info_hdr_sz = 28
	vol_off = link_info_hdr_sz
	base_off = vol_off + len(vol_id)
	suffix_off = base_off + len(local_base)
	link_info_sz = suffix_off + len(common_suffix)
	link_info = (
		struct.pack("<IIIIIII", link_info_sz, link_info_hdr_sz, 0x01, vol_off, base_off, 0, suffix_off)
		+ vol_id + local_base + common_suffix
	)

	def _u16str(s: str) -> bytes:
		return struct.pack("<H", len(s)) + s.encode("utf-16le")

	str_data = bytearray()
	if description:
		str_data += _u16str(description)
	str_data += _u16str(working_dir)
	if arguments:
		str_data += _u16str(arguments)
	if icon_path:
		str_data += _u16str(icon_path)

	# EXP_SZ_LINK block (0xA0000001, 788 bytes) + terminal 0x00000000
	sz_a = target_path.encode("ascii")[:259].ljust(260, b"\x00")
	sz_w = target_path.encode("utf-16le")[:518].ljust(520, b"\x00")
	exp_sz = struct.pack("<II260s520s", 788, 0xA0000001, sz_a, sz_w)

	return header + idlist + link_info + bytes(str_data) + exp_sz + struct.pack("<I", 0)


def install_packages(part_img: str, bundle: packages.Bundle, tmp_lnk: Path) -> None:
	if not bundle.folders:
		return
	with open(part_img, "rb") as fat:
		fat.seek(39)  # FAT16 volume serial for LinkInfo
		(serial,) = struct.unpack("<I", fat.read(4))
	users = "::/Documents and Settings/All Users"
	mmd(part_img, "::/Program Files")
	for folder, shortcuts in bundle.folders.items():
		run(["mcopy", "-s", "-i", part_img, str(folder), "::/Program Files/"])
		menu = f"{users}/Start Menu/Programs/{folder.name}"
		mmd(part_img, menu)
		for label, target, args, desktop in shortcuts:
			tmp_lnk.write_bytes(make_lnk_bytes(
				target, working_dir=rf"C:\Program Files\{folder.name}", icon_path=target,
				description=label, arguments=args, volume_serial=serial,
			))
			mcopy(part_img, tmp_lnk, f"{menu}/{label}.lnk")
			if desktop:
				mcopy(part_img, tmp_lnk, f"{users}/Desktop/{label}.lnk")


def populate_windows_tree(
	part_img: str,
	hive_dir: Path,
	include_usermode: bool = True,
	include_drivers: bool = True,
	profile: str = "probe",
	include_wowppc: bool = True,
	wowppc_dll: Path | None = None,
	syswow32_dir: Path | None = None,
	xp_x86_iso: Path | None = DEFAULT_XP_X86_ISO,
	service_test: bool = False,
	byond506: bool = False,
	bundle: packages.Bundle | None = None,
) -> None:
	for d in (
		"::/WINDOWS",
		"::/WINDOWS/system32",
		"::/WINDOWS/system32/config",
		"::/WINDOWS/system32/drivers",
		"::/WINDOWS/system32/drivers/etc",
		"::/WINDOWS/FONTS",
		"::/WINDOWS/SYSTEM",
		"::/WINDOWS/AppPatch",
		"::/WINDOWS/Temp",
	):
		mmd(part_img, d)

	# Core kernel + HAL + bootvid + kdcom
	mcopy(part_img, OUT_DIR / "ntkrnlmp.exe", "::/WINDOWS/system32/ntoskrnl.exe")
	mcopy(part_img, OUT_DIR / "hal.dll", "::/WINDOWS/system32/hal.dll")
	mcopy(part_img, OUT_DIR / "bootvid.dll", "::/WINDOWS/system32/bootvid.dll")
	mcopy(part_img, OUT_DIR / "kdcom.dll", "::/WINDOWS/system32/kdcom.dll")

	# Use the SP1 tables from the same tree as kernel32 and basesrv.
	nls_dir = XP_ROOT / "base/win32/winnls/data"
	tables = ["codepage/ansi/c_1252.nls", "codepage/oem/c_437.nls", "other/l_intl.nls", "other/geo.nls"]
	if profile in ("win32-base", "gui"):
		tables.extend([
			"other/ctype.nls", "other/locale.nls", "other/unicode.nls",
			"sorting/sortkey.nls", "sorting/sorttbls.nls",
		])
	for table in tables:
		mcopy(part_img, nls_dir / table, f"::/WINDOWS/system32/{Path(table).name}")

	# osloader also checks SYSTEM for the boot font.
	fon = QEMU_BOOT_DIR / "vgaoem.fon"
	mcopy(part_img, fon, "::/WINDOWS/SYSTEM/vgaoem.fon")
	if profile == "gui":
		fonts_dir = XP_ROOT / "windows/core/ntgdi/fonts"
		for name in (
			"cour.ttf", "lucon.ttf", "marlett.ttf", "micross.ttf", "tahoma.ttf", "tahomabd.ttf",
			"sserife.fon", "vgafix.fon", "vgaoem.fon", "vgasys.fon",
		):
			mcopy(part_img, fonts_dir / name, f"::/WINDOWS/FONTS/{name}")
			if name.endswith(".fon"):
				mcopy(part_img, fonts_dir / name, f"::/WINDOWS/system32/{name}")
	else:
		mcopy(part_img, fon, "::/WINDOWS/system32/vgaoem.fon")
		mcopy(part_img, fon, "::/WINDOWS/FONTS/vgaoem.fon")

	# Minimal empty valid XP driver compat database (drvmain.sdb: major=2, minor=1, 'sdbf')
	sdb_tmp = hive_dir / "_drvmain.sdb"
	sdb_tmp.write_bytes(struct.pack("<II4s", 2, 1, b"sdbf"))
	mcopy(part_img, sdb_tmp, "::/WINDOWS/AppPatch/drvmain.sdb")
	sdb_tmp.unlink(missing_ok=True)

	# Registry hives
	for hname in ("SYSTEM", "SOFTWARE", "DEFAULT", "SAM", "SECURITY"):
		hp = hive_dir / hname
		if hp.exists():
			mcopy(part_img, hp, f"::/WINDOWS/system32/config/{hname}")

	# Boot / system drivers
	if include_drivers:
		drv_list = [f"{name.lower()}.sys" for name, _, _, _ in boot_driver_services(profile)]
		if profile == "gui":
			drv_list.extend(["wmilib.sys", "dxgthk.sys", "dxg.sys", "tdi.sys"])
		for drv in drv_list:
			p = OUT_DIR / drv
			if p.exists():
				mcopy(part_img, p, f"::/WINDOWS/system32/drivers/{drv}")

	# User-mode binaries
	if include_usermode:
		for name in ("ntdll.dll", "ppcprobe.exe"):
			p = OUT_DIR / name
			if p.exists():
				mcopy(part_img, p, f"::/WINDOWS/system32/{name}")

		if profile == "probe":
			mcopy(part_img, OUT_DIR / "ppcprobe.exe", "::/WINDOWS/system32/smss.exe")
		else:
			mcopy(part_img, OUT_DIR / "smss.exe", "::/WINDOWS/system32/smss.exe")

		if profile in ("win32-base", "gui"):
			for name in ("csrsrv.dll", "csrss.exe", "basesrv.dll", "kernel32.dll", "advapi32.dll", "win32probe.exe"):
				p = OUT_DIR / name
				if p.exists():
					mcopy(part_img, p, f"::/WINDOWS/system32/{name}")
			if profile == "win32-base" and (OUT_DIR / "win32probe.exe").exists():
				mcopy(part_img, OUT_DIR / "win32probe.exe", "::/WINDOWS/system32/winlogon.exe")

			if include_wowppc:
				wp_dll = resolve_wowppc_dll(wowppc_dll)
				if wp_dll is not None:
					if syswow32_dir is None:
						sw_dir = ensure_syswow32(SYSWOW32_CACHE_DIR, xp_x86_iso, byond506=byond506)
						files = [sw_dir / name for name in syswow32_files(byond506=byond506)]
					else:
						files = check_syswow32(syswow32_dir, byond506=byond506)
					if profile == "gui":
						check_wowppc_user32(OUT_DIR / "user32.dll", files)
					mcopy(part_img, wp_dll, "::/WINDOWS/system32/wowppc.dll")
					mmd(part_img, "::/WINDOWS/SysWOW32")
					for swf in files:
						mcopy(part_img, swf, f"::/WINDOWS/SysWOW32/{swf.name}")
					if profile == "gui" and service_test:
						wowcom_test = OUT_DIR / "wowcom_x86.exe"
						if wowcom_test.is_file():
							mcopy(part_img, wowcom_test, "::/WINDOWS/SysWOW32/wowcom_x86.exe")
						wowcom_tlb = OUT_DIR / "wowcom.tlb"
						if wowcom_tlb.is_file():
							mcopy(part_img, wowcom_tlb, "::/WINDOWS/system32/wowcom.tlb")

		if profile == "gui":
			required = [
				"services.exe", "scclient.dll", "svchost.exe", "rpcss.dll",
				"eventlog.dll", "elfclient.dll", "els.dll", "netevent.dll", "msaudite.dll", "msobjs.dll",
				"lsass.exe", "lsasrv.dll",
				"samsrv.dll", "samlib.dll",
				"lsaclient.dll", "secur32.dll", "msasn1.dll", "cryptdll.dll", "msprivs.dll", "sc.exe",
			]
			if service_test:
				required.extend(("svctest.exe", "svctest.dll"))
			for name in required:
				mcopy(part_img, OUT_DIR / name, f"::/WINDOWS/system32/{name}")
			for name in (
				"win32k.sys", "framebuf.dll", "r128disp.dll", "dciman32.dll", "ddraw.dll",
				"d3d8thk.dll", "d3d8.dll",
				"gdi32.dll", "user32.dll", "winsrv.dll", "kbdus.dll",
				"msvcrt.dll", "msimg32.dll", "comctl32.dll", "comdlg32.dll", "shlwapi.dll",
				"rpcrt4.dll", "ole32.dll", "oleaut32.dll", "uxtheme.dll", "sxs.dll",
				"winmm.dll", "macsnd.dll", "mciwave.dll",
				"ws2help.dll", "ws2_32.dll", "wshtcpip.dll", "dnsapi.dll",
				"msafd.dll", "mswsock.dll", "wsock32.dll", "iphlpapi.dll", "icmp.dll",
				"dhcpc.exe", "ipconfig.exe", "ping.exe", "tracert.exe", "netstat.exe", "nettest.exe", "reminput.exe",
				"version.dll", "msls31.dll", "usp10.dll", "mlang.dll", "wininet.dll", "urlmon.dll",
				"riched20.dll", "riched32.dll", "gdiplus.dll", "shimgvw.dll",
				"schannel.dll", "wintrust.dll", "w32time.dll",
				"imgutil.dll", "pngfilt.dll", "mshtml.dll", "mshtmled.dll",
				"jscript.dll", "vbscript.dll", "msxml3.dll", "stdole2.tlb",
				"inetcpl.cpl", "inetcplc.dll",
				"browseui.dll", "browselc.dll", "shdocvw.dll", "shdoclc.dll", "shell32.dll",
				"cards.dll", "getuname.dll", "themeui.dll", "powrprof.dll", "batmeter.dll",
				"timedate.cpl", "main.cpl", "access.cpl", "intl.cpl",
				"sysdm.cpl", "mmsys.cpl", "desk.cpl", "powercfg.cpl",
				"cmd.exe", "calc.exe", "notepad.exe", "wordpad.exe", "mspaint.exe",
				"taskmgr.exe", "regedit.exe", "sndtest.exe", "r128test.exe", "ddtest.exe", "d3d8test.exe",
				"sol.exe", "freecell.exe", "winmine.exe", "winver.exe", "charmap.exe",
				"sndvol32.exe", "mplay32.exe", "rundll32.exe", "control.exe",
				"winlogon.exe", "xpgui_demo.exe", "explorer.exe",
			):
				p = OUT_DIR / name
				if p.exists():
					mcopy(part_img, p, f"::/WINDOWS/system32/{name}")
			exp = OUT_DIR / "explorer.exe"
			if exp.exists():
				mcopy(part_img, exp, "::/WINDOWS/explorer.exe")

			# Internet Explorer 6 binaries and data files
			mlang_dat = XP_ROOT / "shell/ext/mlang/mlang.dat"
			if mlang_dat.exists():
				mcopy(part_img, mlang_dat, "::/WINDOWS/system32/mlang.dat")
			mshtml_tlb = HARNESS_DIR / "ie/mshtml/gen/mshtml.tlb"
			if mshtml_tlb.exists():
				mcopy(part_img, mshtml_tlb, "::/WINDOWS/system32/mshtml.tlb")
			ca_bundle = HARNESS_DIR / "ie/tls/ca-bundle.pem"
			if not ca_bundle.exists():
				ca_bundle = Path("/etc/ssl/certs/ca-certificates.crt")
			if ca_bundle.exists():
				mcopy(part_img, ca_bundle, "::/WINDOWS/system32/ca-bundle.pem")
			iexp = OUT_DIR / "iexplore.exe"
			if iexp.exists():
				mmd(part_img, "::/Program Files")
				mmd(part_img, "::/Program Files/Internet Explorer")
				mcopy(part_img, iexp, "::/Program Files/Internet Explorer/iexplore.exe")

			# Standard TCP/IP database files (hosts, services, protocol, networks)
			inetdb_dir = XP_ROOT / "net/sockets/inetdb"
			if inetdb_dir.exists():
				for fn in ("hosts", "services", "protocol", "networks"):
					fp = inetdb_dir / fn
					if fp.exists():
						mcopy(part_img, fp, f"::/WINDOWS/system32/drivers/etc/{fn}")

			# Character Map Unicode subset data files (*.uce)
			uce_data_dir = XP_ROOT / "shell/osshell/accesory/uce/uce/data"
			if uce_data_dir.exists():
				for uce_file in sorted(uce_data_dir.glob("*.uce")):
					mcopy(part_img, uce_file, f"::/WINDOWS/system32/{uce_file.name}")

			# Native PowerPC 3D Pinball - Space Cadet (extracted from NT 4.0 PPC ISO)
			pinball_dir = OUT_DIR / "pinball"
			if (pinball_dir / "PINBALL.EXE").exists():
				for d in (
					"::/Program Files",
					"::/Program Files/Windows NT",
					"::/Program Files/Windows NT/Pinball",
				):
					mmd(part_img, d)
				for pf in sorted(pinball_dir.iterdir()):
					if pf.is_file():
						mcopy(part_img, pf, f"::/Program Files/Windows NT/Pinball/{pf.name}")

			# Stage mmdriver.inf for mmsys.cpl (filtered from XP setupinfs/mmdriver.inx)
			mmdriver_inx = XP_ROOT / "mergedcomponents/setupinfs/mmdriver.inx"
			if (OUT_DIR / "mmsys.cpl").exists() and mmdriver_inx.exists():
				mmd_lines = []
				for raw_line in mmdriver_inx.read_text(errors="replace").splitlines():
					if raw_line.startswith("@w!p:"):
						mmd_lines.append(raw_line[5:].lstrip())
					elif raw_line.startswith("@"):
						continue
					else:
						mmd_lines.append(raw_line)
				mmd_tmp = hive_dir / "_mmdriver.inf"
				mmd_tmp.write_bytes(("\r\n".join(mmd_lines) + "\r\n").encode("ascii", errors="replace"))
				mcopy(part_img, mmd_tmp, "::/WINDOWS/system32/mmdriver.inf")
				mmd_tmp.unlink(missing_ok=True)

			# WinSxS assembly store for comctl32 v6.0 (hash 1d214edd for PPC)
			cc_v6 = OUT_DIR / "comctl32_v6.dll"
			if (OUT_DIR / "sxs.dll").exists() and cc_v6.exists():
				cc_asm_id = "ppc_Microsoft.Windows.Common-Controls_6595b64144ccf1df_6.0.0.0_x-ww_1d214edd"
				for d in (
					"::/WINDOWS/WinSxS",
					"::/WINDOWS/WinSxS/Manifests",
					"::/WINDOWS/WinSxS/Policies",
					f"::/WINDOWS/WinSxS/{cc_asm_id}",
				):
					mmd(part_img, d)
				mcopy(part_img, cc_v6, f"::/WINDOWS/WinSxS/{cc_asm_id}/comctl32.dll")

				cc_manifest_tmp = hive_dir / "_cc_v6.manifest"
				cc_manifest_tmp.write_bytes((
					'<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\r\n'
					'<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">\r\n'
					'    <noInheritable/>\r\n'
					'    <assemblyIdentity\r\n'
					'        type="win32"\r\n'
					'        name="Microsoft.Windows.Common-Controls"\r\n'
					'        version="6.0.0.0"\r\n'
					'        processorArchitecture="ppc"\r\n'
					'        publicKeyToken="6595b64144ccf1df"\r\n'
					'    />\r\n'
					'    <file name="comctl32.dll">\r\n'
					'        <windowClass>ToolbarWindow32</windowClass>\r\n'
					'        <windowClass>ComboBoxEx32</windowClass>\r\n'
					'        <windowClass>msctls_trackbar32</windowClass>\r\n'
					'        <windowClass>msctls_updown32</windowClass>\r\n'
					'        <windowClass>msctls_progress32</windowClass>\r\n'
					'        <windowClass>msctls_hotkey32</windowClass>\r\n'
					'        <windowClass>msctls_statusbar32</windowClass>\r\n'
					'        <windowClass>SysHeader32</windowClass>\r\n'
					'        <windowClass>SysListView32</windowClass>\r\n'
					'        <windowClass>SysTreeView32</windowClass>\r\n'
					'        <windowClass>SysTabControl32</windowClass>\r\n'
					'        <windowClass>SysIPAddress32</windowClass>\r\n'
					'        <windowClass>SysPager</windowClass>\r\n'
					'        <windowClass>NativeFontCtl</windowClass>\r\n'
					'        <windowClass>Button</windowClass>\r\n'
					'        <windowClass>Static</windowClass>\r\n'
					'        <windowClass>Listbox</windowClass>\r\n'
					'        <windowClass>ScrollBar</windowClass>\r\n'
					'        <windowClass>SysLink</windowClass>\r\n'
					'        <windowClass>tooltips_class32</windowClass>\r\n'
					'        <windowClass>ButtonListBox</windowClass>\r\n'
					'        <windowClass>SysAnimate32</windowClass>\r\n'
					'        <windowClass>SysMonthCal32</windowClass>\r\n'
					'        <windowClass>SysDateTimePick32</windowClass>\r\n'
					'        <windowClass>ReBarWindow32</windowClass>\r\n'
					'        <windowClass>Edit</windowClass>\r\n'
					'        <windowClass>Combobox</windowClass>\r\n'
					'        <windowClass>ComboLBox</windowClass>\r\n'
					'    </file>\r\n'
					'</assembly>\r\n'
				).encode("utf-8"))
				mcopy(part_img, cc_manifest_tmp, f"::/WINDOWS/WinSxS/Manifests/{cc_asm_id}.manifest")
				cc_manifest_tmp.unlink(missing_ok=True)

				ws_manifest_tmp = hive_dir / "_ws.manifest"
				ws_manifest_tmp.write_bytes((
					'<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\r\n'
					'<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">\r\n'
					'<assemblyIdentity\r\n'
					'    name="Microsoft.Windows.Shell.WindowsShell"\r\n'
					'    processorArchitecture="ppc"\r\n'
					'    version="5.1.0.0"\r\n'
					'    type="win32"/>\r\n'
					'<description>Windows Shell</description>\r\n'
					'<dependency>\r\n'
					'    <dependentAssembly>\r\n'
					'        <assemblyIdentity\r\n'
					'            type="win32"\r\n'
					'            name="Microsoft.Windows.Common-Controls"\r\n'
					'            version="6.0.0.0"\r\n'
					'            processorArchitecture="ppc"\r\n'
					'            publicKeyToken="6595b64144ccf1df"\r\n'
					'            language="*"\r\n'
					'        />\r\n'
					'    </dependentAssembly>\r\n'
					'</dependency>\r\n'
					'</assembly>\r\n'
				).encode("utf-8"))
				mcopy(part_img, ws_manifest_tmp, "::/WINDOWS/WindowsShell.Manifest")
				ws_manifest_tmp.unlink(missing_ok=True)

			# WinSxS assembly store for Microsoft.Windows.GdiPlus v1.0.10.0 (hash 7aca67ab for PPC)
			gdip_dll = OUT_DIR / "gdiplus.dll"
			if (OUT_DIR / "sxs.dll").exists() and gdip_dll.exists():
				gdip_asm_id = "ppc_Microsoft.Windows.GdiPlus_6595b64144ccf1df_1.0.10.0_x-ww_7aca67ab"
				for d in (
					"::/WINDOWS/WinSxS",
					"::/WINDOWS/WinSxS/Manifests",
					"::/WINDOWS/WinSxS/Policies",
					f"::/WINDOWS/WinSxS/{gdip_asm_id}",
				):
					mmd(part_img, d)
				mcopy(part_img, gdip_dll, f"::/WINDOWS/WinSxS/{gdip_asm_id}/GdiPlus.dll")
				gdip_manifest_tmp = hive_dir / "_gdiplus.manifest"
				gdip_manifest_tmp.write_bytes((
					'<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\r\n'
					'<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">\r\n'
					'    <assemblyIdentity\r\n'
					'        type="win32"\r\n'
					'        name="Microsoft.Windows.GdiPlus"\r\n'
					'        version="1.0.10.0"\r\n'
					'        processorArchitecture="ppc"\r\n'
					'        publicKeyToken="6595b64144ccf1df"\r\n'
					'    />\r\n'
					'    <file name="GdiPlus.dll"/>\r\n'
					'</assembly>\r\n'
				).encode("utf-8"))
				mcopy(part_img, gdip_manifest_tmp, f"::/WINDOWS/WinSxS/Manifests/{gdip_asm_id}.manifest")
				gdip_manifest_tmp.unlink(missing_ok=True)

			# Luna visual style and Bliss wallpaper
			luna_mst = OUT_DIR / "luna.msstyles"
			if luna_mst.exists():
				for d in (
					"::/WINDOWS/Resources",
					"::/WINDOWS/Resources/Themes",
					"::/WINDOWS/Resources/Themes/Luna",
				):
					mmd(part_img, d)
				mcopy(part_img, luna_mst, "::/WINDOWS/Resources/Themes/Luna/luna.msstyles")
				luna_theme_src = XP_ROOT / "shell/themes/themefiles/pro/luna.theme"
				if luna_theme_src.exists():
					mcopy(part_img, luna_theme_src, "::/WINDOWS/Resources/Themes/Luna.theme")
				classic_theme_src = XP_ROOT / "shell/themes/themefiles/common/classic.theme"
				if classic_theme_src.exists():
					mcopy(part_img, classic_theme_src, "::/WINDOWS/Resources/Themes/Windows Classic.theme")
			bliss_bmp = OUT_DIR / "Bliss.bmp"
			if bliss_bmp.exists():
				for d in (
					"::/WINDOWS/Web",
					"::/WINDOWS/Web/Wallpaper",
				):
					mmd(part_img, d)
				mcopy(part_img, bliss_bmp, "::/WINDOWS/Web/Wallpaper/Bliss.bmp")

			# Authentic Windows XP sound files in C:\WINDOWS\Media
			snd_src_dir = XP_ROOT / "multimedia/media/sounds"
			if snd_src_dir.exists():
				mmd(part_img, "::/WINDOWS/Media")
				xp_wavs = [
					("xpstartu.wav", "Windows XP Startup.wav"),
					("xplogon.wav", "Windows XP Logon Sound.wav"),
					("xplogoff.wav", "Windows XP Logoff Sound.wav"),
					("xpshutdn.wav", "Windows XP Shutdown.wav"),
					("xpding.wav", "Windows XP Ding.wav"),
					("xpexcl.wav", "Windows XP Exclamation.wav"),
					("xpcrtstp.wav", "Windows XP Critical Stop.wav"),
					("xperror.wav", "Windows XP Error.wav"),
					("xpballn.wav", "Windows XP Balloon.wav"),
					("xpmenu.wav", "Windows XP Menu Command.wav"),
					("xpmin.wav", "Windows XP Minimize.wav"),
					("xprestor.wav", "Windows XP Restore.wav"),
					("xprecycl.wav", "Windows XP Recycle.wav"),
					("xpstart.wav", "Windows XP Start.wav"),
					("xpbatcrt.wav", "Windows XP Battery Critical.wav"),
					("xpbatlow.wav", "Windows XP Battery Low.wav"),
					("xphdinst.wav", "Windows XP Hardware Insert.wav"),
					("xphdrem.wav", "Windows XP Hardware Remove.wav"),
					("xphdfail.wav", "Windows XP Hardware Fail.wav"),
					("tada.wav", "tada.wav"),
					("chimes.wav", "chimes.wav"),
				]
				for src_name, dst_name in xp_wavs:
					sp = snd_src_dir / src_name
					if sp.exists():
						mcopy(part_img, sp, f"::/WINDOWS/Media/{dst_name}")

			# User profile and Start Menu directories
			for d in (
				"::/Documents and Settings",
				"::/Documents and Settings/All Users",
				"::/Documents and Settings/All Users/Desktop",
				"::/Documents and Settings/All Users/Start Menu",
				"::/Documents and Settings/All Users/Start Menu/Programs",
				"::/Documents and Settings/All Users/Start Menu/Programs/Accessories",
				"::/Documents and Settings/All Users/Start Menu/Programs/Accessories/Entertainment",
				"::/Documents and Settings/All Users/Start Menu/Programs/Accessories/System Tools",
				"::/Documents and Settings/All Users/Start Menu/Programs/Games",
				"::/Documents and Settings/All Users/Start Menu/Programs/Startup",
				"::/Documents and Settings/All Users/Documents",
				"::/Documents and Settings/Default User",
				"::/Documents and Settings/Default User/Desktop",
				"::/Documents and Settings/Default User/Start Menu",
				"::/Documents and Settings/Default User/Start Menu/Programs",
				"::/Documents and Settings/Default User/Start Menu/Programs/Accessories",
				"::/Documents and Settings/Default User/Start Menu/Programs/Startup",
				"::/Documents and Settings/Default User/My Documents",
				"::/Documents and Settings/Default User/My Documents/My Pictures",
				"::/Documents and Settings/Default User/Favorites",
				"::/Documents and Settings/Default User/Recent",
				"::/Documents and Settings/Default User/SendTo",
				"::/Documents and Settings/Default User/Application Data",
				"::/Documents and Settings/Default User/Cookies",
				"::/Documents and Settings/Default User/Local Settings",
				"::/Documents and Settings/Default User/Local Settings/Application Data",
				"::/Documents and Settings/Default User/Local Settings/Temporary Internet Files",
				"::/Documents and Settings/Default User/Local Settings/History",
			):
				mmd(part_img, d)

			# Desktop and Start Menu shortcuts (.lnk) + Welcome.txt
			acc_shortcuts = [
				("Command Prompt.lnk", "C:\\WINDOWS\\system32\\cmd.exe", "Windows XP Command Prompt", True),
				("Calculator.lnk", "C:\\WINDOWS\\system32\\calc.exe", "Windows Calculator", True),
				("Notepad.lnk", "C:\\WINDOWS\\system32\\notepad.exe", "Notepad Text Editor", True),
				("WordPad.lnk", "C:\\WINDOWS\\system32\\wordpad.exe", "WordPad Rich Text Editor", True),
				("Paint.lnk", "C:\\WINDOWS\\system32\\mspaint.exe", "Paint", True),
				("Task Manager.lnk", "C:\\WINDOWS\\system32\\taskmgr.exe", "Windows Task Manager", True),
				("Registry Editor.lnk", "C:\\WINDOWS\\system32\\regedit.exe", "Registry Editor", True),
				("About Windows.lnk", "C:\\WINDOWS\\system32\\winver.exe", "About Windows", False),
			]
			ent_shortcuts = [
				("Volume Control.lnk", "C:\\WINDOWS\\system32\\sndvol32.exe", "Volume Control"),
				("Media Player.lnk", "C:\\WINDOWS\\system32\\mplay32.exe", "Windows Media Player"),
			]
			sys_shortcuts = [
				("Character Map.lnk", "C:\\WINDOWS\\system32\\charmap.exe", "Character Map"),
			]
			game_shortcuts = [
				("Solitaire.lnk", "C:\\WINDOWS\\system32\\sol.exe", "Solitaire"),
				("FreeCell.lnk", "C:\\WINDOWS\\system32\\freecell.exe", "FreeCell"),
				("Minesweeper.lnk", "C:\\WINDOWS\\system32\\winmine.exe", "Minesweeper"),
			]
			tmp_lnk = hive_dir / "_tmp.lnk"
			if bundle is not None:
				install_packages(part_img, bundle, tmp_lnk)
			for lnk_name, target, desc, on_desktop in acc_shortcuts:
				tmp_lnk.write_bytes(make_lnk_bytes(target, icon_path=target, description=desc))
				mcopy(part_img, tmp_lnk, f"::/Documents and Settings/All Users/Start Menu/Programs/Accessories/{lnk_name}")
				if on_desktop:
					mcopy(part_img, tmp_lnk, f"::/Documents and Settings/All Users/Desktop/{lnk_name}")
			for lnk_name, target, desc in ent_shortcuts:
				tmp_lnk.write_bytes(make_lnk_bytes(target, icon_path=target, description=desc))
				mcopy(part_img, tmp_lnk, f"::/Documents and Settings/All Users/Start Menu/Programs/Accessories/Entertainment/{lnk_name}")
			for lnk_name, target, desc in sys_shortcuts:
				tmp_lnk.write_bytes(make_lnk_bytes(target, icon_path=target, description=desc))
				mcopy(part_img, tmp_lnk, f"::/Documents and Settings/All Users/Start Menu/Programs/Accessories/System Tools/{lnk_name}")
			for lnk_name, target, desc in game_shortcuts:
				tmp_lnk.write_bytes(make_lnk_bytes(target, icon_path=target, description=desc))
				mcopy(part_img, tmp_lnk, f"::/Documents and Settings/All Users/Start Menu/Programs/Games/{lnk_name}")
			if (pinball_dir / "PINBALL.EXE").exists():
				pb_target = "C:\\Program Files\\Windows NT\\Pinball\\PINBALL.EXE"
				pb_dir = "C:\\Program Files\\Windows NT\\Pinball"
				tmp_lnk.write_bytes(make_lnk_bytes(pb_target, working_dir=pb_dir, icon_path=pb_target, description="3D Pinball - Space Cadet"))
				mcopy(part_img, tmp_lnk, "::/Documents and Settings/All Users/Start Menu/Programs/Games/Pinball.lnk")
				mcopy(part_img, tmp_lnk, "::/Documents and Settings/All Users/Desktop/3D Pinball.lnk")
			if (OUT_DIR / "iexplore.exe").exists():
				ie_target = "C:\\Program Files\\Internet Explorer\\iexplore.exe"
				ie_dir = "C:\\Program Files\\Internet Explorer"
				tmp_lnk.write_bytes(make_lnk_bytes(ie_target, working_dir=ie_dir, icon_path=ie_target, description="Internet Explorer"))
				mcopy(part_img, tmp_lnk, "::/Documents and Settings/All Users/Start Menu/Programs/Internet Explorer.lnk")
				mmd(part_img, "::/WINDOWS/Web")
				ie_welcome = hive_dir / "_welcome.htm"
				ie_welcome.write_text(
					'<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.01 Transitional//EN">\r\n'
					'<html><head><title>Windows XP PowerPC - Internet Explorer 6</title>\r\n'
					'<style type="text/css">\r\n'
					'body { font-family: Tahoma, sans-serif; background: #ECE9D8; color: #111; margin: 24px; }\r\n'
					'.card { background: #FFF; border: 2px solid #0054E3; padding: 18px 22px; max-width: 620px; }\r\n'
					'h1 { color: #0054E3; font-size: 20px; margin: 0 0 8px 0; }\r\n'
					'p { font-size: 13px; line-height: 1.5; }\r\n'
					'table { border-collapse: collapse; margin-top: 12px; width: 100%; font-size: 12px; }\r\n'
					'th, td { border: 1px solid #ACA899; padding: 6px 8px; text-align: left; }\r\n'
					'th { background: #D6DFF7; color: #003399; }\r\n'
					'</style></head><body><div class="card">\r\n'
					'<h1>Internet Explorer 6 on Windows XP PowerPC</h1>\r\n'
					'<p>Running native 32-bit little-endian PowerPC Trident (<code>mshtml.dll</code>), '
					'<code>urlmon.dll</code>, and <code>wininet.dll</code> on Windows XP SP1 Build 2600.1106.</p>\r\n'
					'<table><tr><th>Component</th><th>Status</th></tr>\r\n'
					'<tr><td>HTML / CSS Layout</td><td>mshtml.dll + mshtmled.dll + msls31.dll + usp10.dll + mlang.dll</td></tr>\r\n'
					'<tr><td>Networking</td><td>wininet.dll + urlmon.dll over native tcpip.sys</td></tr>\r\n'
					'<tr><td>TLS / HTTPS</td><td>TLS 1.2 / 1.3 (ChaCha20-Poly1305 + X25519) via schannel.dll</td></tr>\r\n'
					'<tr><td>Images</td><td>BMP, GIF, JPEG, ICO + pngfilt.dll / imgutil.dll</td></tr>\r\n'
					'<tr><td>JScript</td><td id="js-status">jscript.dll (script did not run)</td></tr>\r\n'
					'<tr><td>VBScript</td><td id="vbs-status">vbscript.dll (script did not run)</td></tr>\r\n'
					'<tr><td>MSXML 3.0</td><td id="xml-status">msxml3.dll (script did not run)</td></tr>\r\n'
					'</table>\r\n'
					'<p><button id="js-btn" onclick="bump()">Click me (0)</button> '
					'<span id="js-detail"></span></p>\r\n'
					'<p>Quick HTTPS test: <a href="https://example.com/">https://example.com/</a> | '
					'<a href="http://frogfind.com/">http://frogfind.com/</a></p>\r\n'
					'<script type="text/javascript">\r\n'
					'var clicks = 0;\r\n'
					'function bump() {\r\n'
					'  clicks++;\r\n'
					'  document.getElementById("js-btn").innerText = "Click me (" + clicks + ")";\r\n'
					'}\r\n'
					'(function() {\r\n'
					'  var eng = ScriptEngine() + " " + ScriptEngineMajorVersion() + "." + ScriptEngineMinorVersion();\r\n'
					'  var re = /Power(PC)/.exec("XP PowerPC");\r\n'
					'  var arr = [2, 4, 6];\r\n'
					'  var sum = 0;\r\n'
					'  for (var i = 0; i < arr.length; i++) sum += arr[i];\r\n'
					'  document.getElementById("js-status").innerText = eng + " LIVE + innerText (sum=" + sum + ", re=" + (re ? re[1] : "no") + ")";\r\n'
					'  document.getElementById("js-detail").innerText = "Year: " + (new Date()).getFullYear() + " | Math.sqrt(144)=" + Math.sqrt(144);\r\n'
					'  try {\r\n'
					'    var dom = new ActiveXObject("Msxml2.DOMDocument.3.0");\r\n'
					'    dom.async = false;\r\n'
					'    dom.setProperty("SelectionLanguage", "XPath");\r\n'
					'    var ok = dom.loadXML("<os arch=\\"ppc\\"><item>XP</item><item>SP1</item></os>");\r\n'
					'    var nodes = dom.selectNodes("//item");\r\n'
					'    var xsl = new ActiveXObject("Msxml2.DOMDocument.3.0");\r\n'
					'    xsl.async = false;\r\n'
					'    xsl.loadXML("<xsl:stylesheet version=\\"1.0\\" xmlns:xsl=\\"http://www.w3.org/1999/XSL/Transform\\">'
					'<xsl:output method=\\"text\\"/>'
					'<xsl:template match=\\"/os\\">XSLT:<xsl:value-of select=\\"@arch\\"/>=<xsl:for-each select=\\"item\\"><xsl:value-of select=\\".\\"/> </xsl:for-each></xsl:template>'
					'</xsl:stylesheet>");\r\n'
					'    var xout = dom.transformNode(xsl);\r\n'
					'    document.getElementById("xml-status").innerText = "MSXML3 LIVE (load=" + ok + ", xpath=" + nodes.length + ", " + xout + ")";\r\n'
					'  } catch (e) {\r\n'
					'    document.getElementById("xml-status").innerText = "MSXML3 ERR: " + e.message;\r\n'
					'  }\r\n'
					'})();\r\n'
					'</script>\r\n'
					'<script type="text/vbscript">\r\n'
					'Function VbsCheck()\r\n'
					'  Dim re, ms, eng, s\r\n'
					'  eng = ScriptEngine & " " & ScriptEngineMajorVersion & "." & ScriptEngineMinorVersion\r\n'
					'  Set re = New RegExp\r\n'
					'  re.Pattern = "([0-9]+)"\r\n'
					'  Set ms = re.Execute("Build 2600 PPC")\r\n'
					'  s = eng & " LIVE (re=" & ms(0).SubMatches(0) & ", rev=" & StrReverse("CPP") & ")"\r\n'
					'  document.getElementById("vbs-status").innerText = s\r\n'
					'End Function\r\n'
					'VbsCheck\r\n'
					'</script>\r\n'
					'</div></body></html>\r\n',
					encoding="utf-8",
				)
				mcopy(part_img, ie_welcome, "::/WINDOWS/Web/welcome.htm")
				ie_welcome.unlink(missing_ok=True)
			tmp_lnk.unlink(missing_ok=True)

			welcome_tmp = hive_dir / "_welcome.txt"
			welcome_tmp.write_bytes(
				b"Windows XP SP1 (Build 2600.1106) PowerPC\r\n"
				b"Built with LLVM/Clang for Mac99 PowerPC (G3/G4).\r\n"
			)
			mcopy(part_img, welcome_tmp, "::/Documents and Settings/Default User/My Documents/Welcome.txt")
			welcome_tmp.unlink(missing_ok=True)

			# Rich Text sample for WordPad / riched20.dll verification
			rtf_tmp = hive_dir / "_welcome.rtf"
			rtf_tmp.write_bytes(
				b"{\\rtf1\\ansi\\ansicpg1252\\deff0{\\fonttbl{\\f0\\fswiss Tahoma;}{\\f1\\fmodern Courier New;}}"
				b"{\\colortbl ;\\red0\\green84\\blue227;\\red180\\green0\\blue0;\\red0\\green128\\blue0;}"
				b"\\viewkind4\\uc1\\pard\\cf1\\b\\f0\\fs32 Windows XP SP1 PowerPC\\cf0\\b0\\fs20\\par"
				b"\\par "
				b"Rendered live by native PowerPC \\b riched20.dll\\b0  (RichEdit 3.0) + \\i msls31.dll\\i0  + \\ul usp10.dll\\ulnone .\\par"
				b"\\par"
				b"\\cf2 Bold red text\\cf0 , \\cf3 green italic text\\cf0 , and \\f1 monospace code\\f0 .\\par"
				b"}\r\n"
			)
			mcopy(part_img, rtf_tmp, "::/Documents and Settings/Default User/My Documents/Welcome.rtf")
			rtf_tmp.unlink(missing_ok=True)

			# Sample PNG & BMP images for shimgvw.dll / mspaint.exe / gdiplus.dll verification
			if bliss_bmp.exists():
				mcopy(part_img, bliss_bmp, "::/Documents and Settings/Default User/My Documents/My Pictures/Bliss.bmp")
			try:
				import zlib as _zlib
				w, h = 256, 192
				raw = bytearray()
				for y in range(h):
					raw.append(0)
					for x in range(w):
						r = x & 0xFF
						g = (y * 255 // h) & 0xFF
						b = (255 - ((x + y) * 255 // (w + h))) & 0xFF
						raw.extend((r, g, b))
				def _png_chunk(tag: bytes, data: bytes) -> bytes:
					return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", _zlib.crc32(tag + data) & 0xFFFFFFFF)
				png_bytes = (
					b"\x89PNG\r\n\x1a\n"
					+ _png_chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
					+ _png_chunk(b"IDAT", _zlib.compress(bytes(raw), 6))
					+ _png_chunk(b"IEND", b"")
				)
				png_tmp = hive_dir / "_sample.png"
				png_tmp.write_bytes(png_bytes)
				mcopy(part_img, png_tmp, "::/Documents and Settings/Default User/My Documents/My Pictures/Sample.png")
				png_tmp.unlink(missing_ok=True)
			except Exception:
				pass


def boot_driver_services(profile: str) -> list[tuple[str, str, str, int]]:
	# Service names also give the lowercase .sys filenames in both image layouts.
	drivers = [
		("Ramdisk", "Boot Bus Extender", 1),
		("macide", "Primary Disk", 1),
		("MountMgr", "System Bus Extender", 1),
		("Ntfs", "Boot File System", 2),
		("Fastfat", "Boot File System", 2),
		("KSecDD", "Base", 1),
		("Null", "Base", 1),
		("Npfs", "File System", 2),
	]
	if profile == "gui":
		drivers.extend([
			("macusb", "Keyboard Port", 1),
			("mouclass", "Pointer Class", 1),
			("kbdclass", "Keyboard Class", 1),
			("r128mp", "Video Init", 1),
			("macfb", "Video", 1),
			("macsnd", "Base", 1),
			("NDIS", "NDIS Wrapper", 1),
			("gmacdrv", "NDIS", 1),
			("Tcpip", "PNP_TDI", 1),
			("AFD", "TDI", 1),
		])
	return [
		(name, group, rf"system32\drivers\{name.lower()}.sys", kind)
		for name, group, kind in drivers if (OUT_DIR / f"{name.lower()}.sys").is_file()
	]


def format_windows_partition(
	fat: Path, label: str, start: int, sectors: int, ntfs: Path | None,
) -> None:
	"""Use the existing FAT tools for staging and keep shortcut volume IDs valid."""
	serial = []
	if ntfs:
		with ntfs.open("wb") as image:
			image.truncate(sectors * SECTOR)
		run(["mkntfs", "-FQ", "-L", label, "-s", str(SECTOR), "-H", "16", "-S", "63",
			 "-p", str(start), str(ntfs)])
		with ntfs.open("rb") as image:
			image.seek(0x48)  # XP reports the low 32 bits of the NTFS serial.
			serial = ["-i", f"{int.from_bytes(image.read(4), 'little'):08x}"]
	with fat.open("wb") as image:
		image.truncate(sectors * SECTOR)
	run(["mkfs.fat", "-F", "16", "-n", label, *serial, str(fat)])


def populate_ntfs(fat: Path, ntfs: Path) -> None:
	# Use a private appliance. No host mount, loop devices or root required.
	with tempfile.TemporaryDirectory(dir=fat.parent) as directory:
		run(["mcopy", "-s", "-i", str(fat), "::/*", directory])
		files = sorted(str(path) for path in Path(directory).iterdir())
		run(["guestfish", "--format=raw", "-a", str(ntfs), "-m", "/dev/sda", "copy-in", *files, "/"])


def require_storage_drivers(bus_driver: str, storage_test: bool) -> None:
	for name in ("ntfs.sys", "mountmgr.sys", bus_driver, "fastfat.sys"):
		if not (OUT_DIR / name).is_file():
			raise FileNotFoundError(f"Missing {name}, run drivers/build_drivers.py")
	if storage_test and not (OUT_DIR / "stortest.exe").is_file():
		raise FileNotFoundError("Missing stortest.exe, run tests/build_stortest.py")


def build_disk(
	disk_path: Path,
	mode: str = "disk",
	extra_options: str = "",
	profile: str = "probe",
	ram_mb: int = 12,
	include_wowppc: bool = True,
	wowppc_dll: Path | None = None,
	syswow32_dir: Path | None = None,
	xp_x86_iso: Path | None = DEFAULT_XP_X86_ISO,
	service_test: bool = False,
	include_third_party: bool = True,
	ntfs: bool = False,
	storage_test: bool = False,
) -> None:
	if storage_test and (not ntfs or profile == "probe"):
		raise ValueError("--storage-test requires --ntfs and a profile that launches smss.exe")
	if ntfs:
		if mode != "disk":
			raise ValueError("--ntfs requires --mode disk")
		require_storage_drivers("macide.sys", storage_test)
	if service_test and profile != "gui":
		raise ValueError("--service-test requires --profile gui")
	bundle = packages.prepare() if profile == "gui" and include_third_party else packages.Bundle()
	disk_path.parent.mkdir(parents=True, exist_ok=True)
	tmp_dir = disk_path.parent
	p2_img = tmp_dir / "_part2.fat"
	p3_img = tmp_dir / "_part3.fat"
	ram_img = tmp_dir / "_ramdisk.fat"
	hive_dir = tmp_dir / "_hives"
	hive_dir.mkdir(parents=True, exist_ok=True)

	boot_drivers = boot_driver_services(profile)
	boot_execute = ["ppcprobe"] if profile == "smss" else []
	if storage_test:
		boot_execute.insert(0, "stortest")
	subsystems = None
	if profile == "win32-base":
		from mk_system_hive import REG_EXPAND_SZ, REG_MULTI_SZ, utf16le_multi, utf16le_z
		subsystems = {
			"Required": (REG_MULTI_SZ, utf16le_multi(["Windows"])),
			"Windows": (
				REG_EXPAND_SZ,
				utf16le_z(
					"%SystemRoot%\\system32\\csrss.exe ObjectDirectory=\\Windows "
					"SharedSection=1024,3072,512 Windows=On SubSystemType=Windows "
					"ServerDll=basesrv,1 ProfileControl=Off MaxRequestThreads=16"
				),
			),
		}
	elif profile == "gui":
		from mk_system_hive import REG_EXPAND_SZ, REG_MULTI_SZ, utf16le_multi, utf16le_z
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
		hive_dir / "SYSTEM",
		boot_drivers=boot_drivers,
		boot_execute=boot_execute,
		subsystems=subsystems,
		service_test=service_test,
		extra_paths=bundle.paths,
	)
	make_xp_software_hive(hive_dir / "SOFTWARE", extra_software=bundle.software)
	make_xp_empty_hive(hive_dir / "DEFAULT", "DEFAULT")
	make_xp_sam_hive(hive_dir / "SAM")
	make_xp_empty_hive(hive_dir / "SECURITY", "SECURITY")

	if mode == "ramdisk-only":
		ram_sectors = ram_mb * 1024 * 1024 // SECTOR
		with open(disk_path, "wb") as f:
			f.truncate(ram_sectors * SECTOR)
		run(["mkfs.fat", "-F", "16", "-s", "2", "-n", "XPRAM", str(disk_path)])
		populate_windows_tree(
			str(disk_path),
			hive_dir,
			profile=profile,
			bundle=bundle,
			service_test=service_test,
			include_wowppc=include_wowppc and ram_mb >= 64,
			wowppc_dll=wowppc_dll,
			syswow32_dir=syswow32_dir,
			xp_x86_iso=xp_x86_iso,
		)
		shutil.rmtree(hive_dir, ignore_errors=True)
		print(f"[disk] built standalone RAM disk {disk_path} ({disk_path.stat().st_size // (1024*1024)} MiB)")
		return

	# Stage the Windows partition using the shared FAT builder.
	ntfs_img = tmp_dir / "_part2.ntfs" if ntfs else None
	format_windows_partition(p2_img, "WINXP", P2_LBA, P2_CNT, ntfs_img)
	populate_windows_tree(
		str(p2_img),
		hive_dir,
		profile=profile,
		bundle=bundle,
		service_test=service_test,
		include_wowppc=include_wowppc,
		wowppc_dll=wowppc_dll,
		syswow32_dir=syswow32_dir,
		xp_x86_iso=xp_x86_iso,
	)

	if storage_test:
		mcopy(str(p2_img), OUT_DIR / "stortest.exe", "::/WINDOWS/system32/stortest.exe")
	if ntfs_img:
		populate_ntfs(p2_img, ntfs_img)
		p2_img.unlink()
		p2_img = ntfs_img

	if mode == "ramdisk":
		ram_sectors = ram_mb * 1024 * 1024 // SECTOR
		with open(ram_img, "wb") as f:
			f.truncate(ram_sectors * SECTOR)
		run(["mkfs.fat", "-F", "16", "-s", "2", "-n", "XPRAM", str(ram_img)])
		populate_windows_tree(
			str(ram_img),
			hive_dir,
			profile=profile,
			bundle=bundle,
			service_test=service_test,
			include_wowppc=include_wowppc and ram_mb >= 64,
			wowppc_dll=wowppc_dll,
			syswow32_dir=syswow32_dir,
			xp_x86_iso=xp_x86_iso,
		)
		mcopy(str(p2_img), ram_img, "::/xp.img")

	# Build Partition 3 (FAT16, 32 MiB ARC System Partition)
	with open(p3_img, "wb") as f:
		f.truncate(P3_CNT * SECTOR)
	run(["mkfs.fat", "-F", "16", "-n", "ARCSYS", str(p3_img)])
	mmd(str(p3_img), "::/xp")
	mcopy(str(p3_img), OUT_DIR / "osloader.exe", "::/xp/osloader.exe")
	mcopy(str(p3_img), OUT_DIR / "hal.dll", "::/xp/hal.dll")

	# Assemble full raw disk image
	with open(disk_path, "wb") as f:
		f.truncate(TOTAL_SECTORS * SECTOR)

		# Write MBR with Mac99 arcunin partition layout
		mbr = bytearray(512)
		# Disk signature
		struct.pack_into("<I", mbr, 0x1B8, 0x58505043)  # 'CPXP'
		# Part 1: 0x41 PReP
		struct.pack_into("<BBBBBBBBII", mbr, 0x1BE, 0x00, 0, 1, 0, 0x41, 0, 1, 0, P1_LBA, P1_CNT)
		# Part 2: NTFS or FAT16 Windows partition
		struct.pack_into("<BBBBBBBBII", mbr, 0x1CE, 0x00, 0, 1, 0, 0x07 if ntfs else 0x06, 0, 1, 0, P2_LBA, P2_CNT)
		# Part 3: 0x06 FAT16 ARC system partition
		struct.pack_into("<BBBBBBBBII", mbr, 0x1DE, 0x00, 0, 1, 0, 0x06, 0, 1, 0, P3_LBA, P3_CNT)
		# Part 4: 0xEE active 0x7F magic marker for arcunin NVRAM
		struct.pack_into("<BBBBBBBBII", mbr, 0x1EE, 0x7F, 0, 0, 0, 0xEE, 0, 0, 0, TOTAL_SECTORS, 0)
		mbr[510] = 0x55
		mbr[511] = 0xAA
		f.seek(0)
		f.write(mbr)

		# Write ARC NVRAM variables at sector 1345 (keep total argv < 444 B for arcunin!)
		if mode == "ramdisk":
			osload_part = "ramdisk(0)"
			opts = "/RDPATH=multi(1)multi(0)disk(0)rdisk(0)partition(2)\\xp.img"
		else:
			osload_part = "multi(1)multi(0)disk(0)rdisk(0)partition(2)"
			opts = ""
		if extra_options:
			opts = f"{opts} {extra_options}".strip()

		nv_vars = [
			"SYSTEMPARTITION=multi(1)multi(0)disk(0)rdisk(0)partition(3)",
			"LOADIDENTIFIER=Windows XP SP1 PowerPC",
			"OSLOADER=multi(1)multi(0)disk(0)rdisk(0)partition(3)\\xp\\osloader.exe",
			f"OSLOADPARTITION={osload_part}",
			"OSLOADFILENAME=\\WINDOWS",
			f"OSLOADOPTIONS={opts}",
			"AUTOLOAD=YES",
			"COUNTDOWN=1",
			"LASTKNOWNGOOD=False",
		]
		nv_blob = b"".join(s.encode("ascii") + b"\x00" for s in nv_vars) + b"\x00"
		assert len(nv_blob) <= 1024, f"NVRAM blob too large: {len(nv_blob)}"
		f.seek(NVRAM_SECTOR * SECTOR)
		f.write(nv_blob.ljust(1024, b"\x00"))

		# Copy Partition 2 and Partition 3 images into place
		f.seek(P2_LBA * SECTOR)
		with open(p2_img, "rb") as src:
			shutil.copyfileobj(src, f)
		f.seek(P3_LBA * SECTOR)
		with open(p3_img, "rb") as src:
			shutil.copyfileobj(src, f)

	for p in (p2_img, p3_img, ram_img):
		p.unlink(missing_ok=True)
	shutil.rmtree(hive_dir, ignore_errors=True)
	os.chmod(disk_path, 0o600)
	print(f"[disk] built {disk_path} ({disk_path.stat().st_size // (1024*1024)} MiB, mode={mode})")


def main() -> int:
	ap = argparse.ArgumentParser()
	ap.add_argument("output", type=Path)
	ap.add_argument("--mode", choices=("disk", "ramdisk", "ramdisk-only"), default="disk")
	ap.add_argument("--options", default="")
	ap.add_argument("--profile", choices=("probe", "smss", "win32-base", "gui"), default="probe")
	ap.add_argument("--ram-mb", type=int, default=12)
	add_wowppc_options(ap)
	ap.add_argument("--no-third-party", action="store_true", help="Skip bundled applications on GUI images")
	ap.add_argument("--ntfs", action="store_true", help="Format the IDE Windows partition as NTFS (requires mkntfs and guestfish)")
	ap.add_argument("--storage-test", action="store_true", help="Run stortest.exe from BootExecute on --ntfs images")
	ap.add_argument("--service-test", action="store_true", help="Test SCM, LSA, Svchost, RpcSs, COM and EventLog on GUI boot")
	args = ap.parse_args()
	build_disk(
		args.output,
		mode=args.mode,
		extra_options=args.options,
		profile=args.profile,
		ram_mb=args.ram_mb,
		include_wowppc=not args.no_wowppc,
		include_third_party=not args.no_third_party,
		wowppc_dll=args.wowppc_dll,
		syswow32_dir=args.syswow32_dir,
		xp_x86_iso=args.xp_x86_iso,
		service_test=args.service_test,
		ntfs=args.ntfs,
		storage_test=args.storage_test,
	)
	return 0


if __name__ == "__main__":
	sys.exit(main())
