#!/usr/bin/env python3
"""Build Windows XP SP1 PowerPC boot/system drivers (ramdisk, fastfat, ntfs, mountmgr, npfs, null, wmilib, kbdclass, mouclass, macusb, macide, macsnd, g4pmu)."""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import stage_component

DRV_DIR = Path(__file__).resolve().parent
HARNESS_DIR = DRV_DIR.parent
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
MACINTOSH_DIR = Path("/home/lucy/Code/random-bs/maciNTosh")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"
WINDMC = "x86_64-w64-mingw32-windmc"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

DRV_INC = DRV_DIR / "inc"
DDK_INC = OUT_DIR / "components/driver-headers/public/ddk/inc"
IFS_INC = OUT_DIR / "components/driver-headers/public/ifskit/inc"
DRV_OBJ = DRV_DIR / "obj"

COMMON_C_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
	"-DLANGUAGE_C",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Werror=jump-seh-finally",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-implicit-int",
	"-Wno-return-type",
	"-Wno-microsoft-enum-forward-reference",
	"-Wno-visibility",
	"-Wno-gnu-folding-constant",
	"-Wno-comment",
	"-Wno-dangling-else",
	"-Wno-invalid-token-paste",
	"-Wno-multichar",
]

RAMDISK_SOURCES = [
	"ioctl.c",
	"pnp.c",
	"ramdisk.c",
	"readwrite.c",
	"scsi.c",
	"utils.c",
]

FASTFAT_SOURCES = [
	"acchksup.c",
	"allocsup.c",
	"cachesup.c",
	"cleanup.c",
	"close.c",
	"create.c",
	"devctrl.c",
	"deviosup.c",
	"dirctrl.c",
	"dirsup.c",
	"dumpsup.c",
	"ea.c",
	"easup.c",
	"fatdata.c",
	"fatinit.c",
	"fileinfo.c",
	"filobsup.c",
	"flush.c",
	"fsctrl.c",
	"fspdisp.c",
	"lockctrl.c",
	"namesup.c",
	"pnp.c",
	"read.c",
	"resrcsup.c",
	"shutdown.c",
	"strucsup.c",
	"splaysup.c",
	"timesup.c",
	"verfysup.c",
	"volinfo.c",
	"workque.c",
	"write.c",
]

FASTFAT_HEADER_ALIASES = {
	"FatProcs.h": "fatprocs.h",
	"Fat.h": "fat.h",
	"Lfn.h": "lfn.h",
	"FatStruc.h": "fatstruc.h",
	"FatData.h": "fatdata.h",
}

# XP MP sources.inc, excluding the optional EFS callback registration (ntfsexp.c).
NTFS_SOURCES = [
	"allocsup.c", "attrdata.c", "attrsup.c", "bitmpsup.c", "cachesup.c", "checksup.c",
	"cleanup.c", "close.c", "colatsup.c", "create.c", "devctrl.c", "deviosup.c",
	"dirctrl.c", "ea.c", "fileinfo.c", "filobsup.c", "flush.c", "fsctrl.c", "fspdisp.c",
	"fstiosup.c", "hashsup.c", "indexsup.c", "lockctrl.c", "logsup.c", "mcbsup.c",
	"mftsup.c", "namesup.c", "ntfsdata.c", "ntfsinit.c", "objidsup.c", "pnp.c",
	"prefxsup.c", "quota.c", "quotasup.c", "read.c", "reparsup.c", "resrcsup.c",
	"restrsup.c", "secursup.c", "seinfo.c", "shutdown.c", "strucsup.c", "usnsup.c",
	"vattrsup.c", "verfysup.c", "viewsup.c", "volinfo.c", "workque.c", "write.c",
]

LFS_SOURCES = [
	"cachesup.c", "lbcbsup.c", "lfsdata.c", "logpgsup.c", "logrcsup.c", "lsnsup.c",
	"querylog.c", "registry.c", "restart.c", "rstrtsup.c", "strucsup.c", "sysinit.c",
	"verfysup.c", "write.c",
]

NPFS_SOURCES = [
	"aliassup.c",
	"cleanup.c",
	"close.c",
	"create.c",
	"createnp.c",
	"datasup.c",
	"dir.c",
	"dumpsup.c",
	"eventsup.c",
	"fileinfo.c",
	"filobsup.c",
	"flushbuf.c",
	"fsctrl.c",
	"npdata.c",
	"npinit.c",
	"prefxsup.c",
	"read.c",
	"readsup.c",
	"secursup.c",
	"seinfo.c",
	"statesup.c",
	"strucsup.c",
	"volinfo.c",
	"waitsup.c",
	"write.c",
	"writesup.c",
]

NPFS_HEADER_ALIASES = {
	"NpProcs.h": "npprocs.h",
	"NodeType.h": "nodetype.h",
	"NpStruc.h": "npstruc.h",
	"NpData.h": "npdata.h",
}

MACUSB_SOURCES = [
	"entry.c",
	"ohci.c",
	"usb.c",
	"keyboard.c",
	"mouse.c",
	"ramdisk.c",
	"usbms.c",
	"tree.c",
]


def is_stale(out_path: Path, inputs: list[Path]) -> bool:
	if not out_path.exists() or out_path.stat().st_size == 0:
		return True
	out_mtime = out_path.stat().st_mtime
	return any(p.exists() and p.stat().st_mtime > out_mtime for p in inputs)


def prepare_overlays() -> Path:
	stage_component(HARNESS_DIR, XP_ROOT, "driver-headers")
	tree = stage_component(HARNESS_DIR, XP_ROOT, "drivers", subtrees=["base/fs/ntfs", "base/fs/lfs"])
	(DRV_INC / "fastfat").mkdir(parents=True, exist_ok=True)

	# Case-sensitive header aliases for fastfat and npfs without touching out/src.
	fat_src_dir = SRC_DIR / "base/fs/fastfat"
	for alias, target in FASTFAT_HEADER_ALIASES.items():
		link = DRV_INC / "fastfat" / alias
		want = fat_src_dir / target
		if link.is_symlink():
			if link.resolve() == want.resolve():
				continue
			link.unlink()
		elif link.exists():
			link.unlink()
		link.symlink_to(want)

	(DRV_INC / "npfs").mkdir(parents=True, exist_ok=True)
	npfs_src_dir = XP_ROOT / "base/fs/npfs"
	npfs_links = {
		**{alias: npfs_src_dir / target for alias, target in NPFS_HEADER_ALIASES.items()},
		"Ntos.h": SRC_DIR / "base/ntos/inc/ntos.h",
		"FsRtl.h": SRC_DIR / "base/ntos/inc/fsrtl.h",
		"String.h": SRC_DIR / "public/sdk/inc/crt/string.h",
	}
	for alias, want in npfs_links.items():
		link = DRV_INC / "npfs" / alias
		if link.is_symlink():
			if link.resolve() == want.resolve():
				continue
			link.unlink()
		elif link.exists():
			link.unlink()
		link.symlink_to(want)

	return tree


def driver_include_flags(extra: list[Path]) -> list[str]:
	dirs = [
		DDK_INC,
		IFS_INC,
		DRV_INC,
		GEN_DIR / "inc",
		GEN_DIR / "bugcodes",
		GEN_DIR / "ntiologc",
		*extra,
		SRC_DIR / "base/inc",
		SRC_DIR / "public/internal/base/inc",
		XP_ROOT / "public/internal/drivers/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc/wdm",
	]
	return [f"-I{d}" for d in dirs]


def compile_c(src: Path, obj: Path, extra_flags: list[str], force: bool = False) -> tuple[Path, int, str]:
	obj.parent.mkdir(parents=True, exist_ok=True)
	inputs = [
		src, DDK_INC / "ntddk.h", DDK_INC / "ppcddk.h", IFS_INC / "ntifs.h",
		DDK_INC / "ppcinterlocked.h",
		DRV_INC / "ntdef.h", DRV_INC / "wdm.h", OUT_DIR / "components/drivers.layers",
	]
	if src.parent.name in {"ntfs", "lfs"}:
		inputs.extend(src.parent.glob("*.h"))
		inputs.extend([SRC_DIR / "base/ntos/inc/lfs.h", SRC_DIR / "public/internal/base/inc/ntfsexp.h"])
	if src.name == "g4pmu.c":
		inputs.extend([src.parent / "counters.h", MACINTOSH_DIR / "inc/runtime.h"])
	if src.name == "mountmgr.c":
		inputs.extend([src.parent / "mntmgr.h", OUT_DIR / "components/drivers/inc/ntosp.h"])
	if src.name in {"macide.c", "usbms.c"}:
		inputs.append(DRV_INC / "macvolume.h")
	if not force and not is_stale(obj, inputs):
		return obj, 0, ""
	cmd = [str(CLANG), *COMMON_C_FLAGS, *extra_flags, "-c", str(src), "-o", str(obj)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	return obj, res.returncode, res.stderr


def compile_rc(rc_in: Path, res_out: Path, extra_inc: list[Path], force: bool = False) -> None:
	res_out.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(res_out, [rc_in]):
		return
	inc_dirs = [
		*extra_inc,
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
	]
	cmd = [
		str(LLVM_RC),
		"/C",
		"1252",
		*[f"/I{d}" for d in inc_dirs],
		"/D_PPC_=1",
		"/DPPC=1",
		"/DWINNT=1",
		"/U_WIN64",
		f"/FO{res_out}",
		str(rc_in),
	]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.returncode != 0:
		raise RuntimeError(f"llvm-rc failed for {rc_in}:\n{res.stdout}\n{res.stderr}")


def compile_mc(mc_in: Path, out_dir: Path, force: bool = False) -> Path:
	out_dir.mkdir(parents=True, exist_ok=True)
	hdr = out_dir / f"{mc_in.stem}.h"
	if not force and not is_stale(hdr, [mc_in]):
		return out_dir
	cmd = [WINDMC, "-U", "-h", str(out_dir), "-r", str(out_dir), str(mc_in)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.returncode != 0:
		raise RuntimeError(f"windmc failed for {mc_in}:\n{res.stdout}\n{res.stderr}")
	return out_dir


def link_driver(
	out_sys: Path,
	objs: list[Path],
	libs: list[Path],
	extra_link: list[str] | None = None,
) -> None:
	# Default SectionAlignment = 0x1000; never pass /align:0x20 on .sys drivers.
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/entry:DriverEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/base:0x10000",
		"/section:INIT,erd",
		*(extra_link or []),
		f"/out:{out_sys}",
		*[str(o) for o in objs],
		*[str(l) for l in libs],
	]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout, end="")
	if res.stderr:
		print(res.stderr, end="", file=sys.stderr)
	if res.returncode != 0:
		raise RuntimeError(f"lld-link failed for {out_sys.name} (rc={res.returncode})")
	print(f"[link] OK {out_sys} ({out_sys.stat().st_size:,} bytes)")


def read_exports(pe_path: Path) -> set[str]:
	res = subprocess.run([str(LLVM_READOBJ), "--coff-exports", str(pe_path)], text=True, capture_output=True, check=True)
	exports: set[str] = set()
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name: "):
			exports.add(s[6:].strip())
	return exports


def verify_driver(sys_path: Path, export_tables: dict[str, set[str]]) -> None:
	res = subprocess.run(
		[str(LLVM_READOBJ), "--file-headers", "--sections", "--coff-imports", str(sys_path)],
		text=True,
		capture_output=True,
		check=True,
	)
	text = res.stdout
	for needle in (
		"Machine: IMAGE_FILE_MACHINE_POWERPC (0x1F0)",
		"SectionAlignment: 4096",
		"Subsystem: IMAGE_SUBSYSTEM_NATIVE",
	):
		if needle not in text:
			raise RuntimeError(f"{sys_path.name}: missing expected PE header field {needle!r}")

	imports: dict[str, list[str]] = {}
	cur_dll: str | None = None
	for line in text.splitlines():
		s = line.strip()
		if s.startswith("Name: ") and s.lower().endswith((".exe", ".dll", ".sys")):
			cur_dll = s[6:].strip()
			imports.setdefault(cur_dll, [])
		elif s.startswith("Symbol: ") and cur_dll is not None:
			sym = s[8:].split(" (", 1)[0].strip()
			imports[cur_dll].append(sym)

	missing: list[str] = []
	total = 0
	for dll, syms in imports.items():
		total += len(syms)
		key = dll.lower()
		if key not in export_tables:
			missing.append(f"{dll}: unknown module")
			continue
		known = export_tables[key]
		for sym in syms:
			if sym not in known:
				missing.append(f"{dll}!{sym}")
	if missing:
		raise RuntimeError(f"{sys_path.name}: missing exports in target binaries:\n  " + "\n  ".join(missing))
	summary = ", ".join(f"{dll} ({len(syms)})" for dll, syms in imports.items())
	print(f"[verify] OK {sys_path.name}: PPC/4096/NATIVE, {total} imports verified -> {summary}")


def build_one(
	name: str,
	sources: list[Path],
	rc_path: Path,
	extra_flags: list[str],
	extra_rc_inc: list[Path],
	intrin_obj: Path,
	force: bool,
	extra_libs: list[Path] | None = None,
	extra_link: list[str] | None = None,
	source_root: Path | None = None,
) -> Path:
	obj_dir = DRV_OBJ / name
	# Keep NTFS and LFS objects separate even when their source names match.
	jobs = [(src, obj_dir / src.relative_to(source_root or src.parent).with_suffix(".obj")) for src in sources]
	failed = False
	with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
		futs = [pool.submit(compile_c, src, obj, extra_flags, force) for src, obj in jobs]
		for fut in futs:
			obj, rc, err = fut.result()
			if rc != 0:
				print(f"[{name}] FAILED {obj.stem}.c:\n{err}", file=sys.stderr)
				failed = True
	if failed:
		raise RuntimeError(f"{name}: compilation failed")

	res_obj = obj_dir / f"{rc_path.stem}.res"
	compile_rc(rc_path, res_obj, extra_rc_inc, force=force)

	out_sys = OUT_DIR / f"{name}.sys"
	objs = [obj for _, obj in jobs] + [intrin_obj, res_obj]
	libs = [LIB_DIR / "ntoskrnl.lib", LIB_DIR / "hal.lib", *(extra_libs or []), LIB_DIR / "libcntpr.lib"]
	link_driver(out_sys, objs, libs, extra_link=extra_link)
	return out_sys


def main() -> int:
	all_targets = ["ramdisk", "fastfat", "ntfs", "mountmgr", "npfs", "null", "wmilib", "kbdclass", "mouclass", "macusb", "macide", "macsnd", "g4pmu"]
	parser = argparse.ArgumentParser(description="Build XP SP1 PPC boot/system drivers")
	parser.add_argument("--force", action="store_true", help="Recompile all objects")
	parser.add_argument("targets", nargs="*", choices=all_targets, help="Drivers to build (default: all)")
	args = parser.parse_args()
	targets = args.targets or all_targets

	tree = prepare_overlays()

	intrin_obj = DRV_OBJ / "ppc_intrinsics.obj"
	_, rc, err = compile_c(DRV_DIR / "ppc_intrinsics.c", intrin_obj, [], force=args.force)
	if rc != 0:
		print(f"[intrin] FAILED ppc_intrinsics.c:\n{err}", file=sys.stderr)
		return 1

	built: list[Path] = []

	if "ramdisk" in targets:
		ram_dir = SRC_DIR / "drivers/storage/ramdisk"
		ram_srcs = [
			(tree / "drivers/storage/ramdisk/ramdisk.c") if f == "ramdisk.c" else (ram_dir / f)
			for f in RAMDISK_SOURCES
		]
		ram_flags = driver_include_flags([ram_dir])
		built.append(build_one("ramdisk", ram_srcs, ram_dir / "ramdisk.rc", ram_flags, [ram_dir], intrin_obj, args.force))

	if "fastfat" in targets:
		fat_dir = SRC_DIR / "base/fs/fastfat"
		fat_overlays = {"allocsup.c", "deviosup.c", "dirctrl.c"}
		fat_srcs = [
			(tree / "base/fs/fastfat" / f) if f in fat_overlays else (fat_dir / f)
			for f in FASTFAT_SOURCES
		]
		fat_flags = ["-D_NTDRIVER_"] + driver_include_flags([DRV_INC / "fastfat", fat_dir])
		built.append(build_one("fastfat", fat_srcs, fat_dir / "fastfat.rc", fat_flags, [fat_dir], intrin_obj, args.force))

	if "ntfs" in targets:
		ntfs_dir = tree / "base/fs/ntfs"
		lfs_dir = tree / "base/fs/lfs"
		for directory, names in (
			(ntfs_dir, ("NtfsProc.h", "Ntfs.h", "NtfsStru.h", "NtfsData.h", "NtfsLog.h", "Index.h")),
			(lfs_dir, ("LfsDisk.h", "LfsStruc.h", "LfsData.h")),
		):
			for name in names:
				link = directory / name
				if not link.exists():
					link.symlink_to(name.lower())
		ntfs_srcs = [ntfs_dir / f for f in NTFS_SOURCES] + [lfs_dir / f for f in LFS_SOURCES]
		ntfs_flags = ["-D_NTDRIVER_"] + driver_include_flags([SRC_DIR / "base/ntos/inc"])
		built.append(build_one(
			"ntfs", ntfs_srcs, ntfs_dir / "ntfs.rc", ntfs_flags, [ntfs_dir],
			intrin_obj, args.force, extra_link=[f"/map:{DRV_OBJ / 'ntfs/ntfs.map'}"],
			source_root=tree / "base/fs",
		))

	if "npfs" in targets:
		npfs_dir = XP_ROOT / "base/fs/npfs"
		npfs_srcs = [npfs_dir / f for f in NPFS_SOURCES]
		npfs_flags = ["-D_NTDRIVER_"] + driver_include_flags([DRV_INC / "npfs", npfs_dir, SRC_DIR / "base/ntos/inc"])
		built.append(build_one("npfs", npfs_srcs, npfs_dir / "npfs.rc", npfs_flags, [npfs_dir], intrin_obj, args.force))

	if "mountmgr" in targets:
		mount_dir = XP_ROOT / "drivers/filters/mountmgr"
		mount_flags = ["-D_NTDRIVER_"] + driver_include_flags([tree / "inc", mount_dir])
		built.append(
			build_one(
				"mountmgr", [mount_dir / "mountmgr.c"], mount_dir / "mountmgr.rc",
				mount_flags, [mount_dir], intrin_obj, args.force,
			)
		)

	if "null" in targets:
		null_dir = XP_ROOT / "drivers/filters/null"
		null_flags = ["-D_NTDRIVER_"] + driver_include_flags([null_dir])
		built.append(build_one("null", [null_dir / "nls.c"], null_dir / "null.rc", null_flags, [null_dir], intrin_obj, args.force))

	if "wmilib" in targets or (("kbdclass" in targets or "mouclass" in targets) and not (LIB_DIR / "wmilib.lib").exists()):
		wmi_dir = XP_ROOT / "drivers/wmilib"
		wmi_def = tree / "drivers/wmilib/wmilib.def"
		wmi_flags = ["-D_NTDRIVER_"] + driver_include_flags([wmi_dir])
		built.append(
			build_one(
				"wmilib",
				[wmi_dir / "wmilib.c"],
				wmi_dir / "wmilib.rc",
				wmi_flags,
				[wmi_dir],
				intrin_obj,
				args.force,
				extra_link=["/dll", f"/def:{wmi_def}", f"/implib:{LIB_DIR / 'wmilib.lib'}"],
			)
		)

	if "kbdclass" in targets:
		kbd_dir = XP_ROOT / "drivers/input/kbdclass"
		mc_dir = compile_mc(kbd_dir / "kbdlog.mc", DRV_OBJ / "kbdclass/mc", force=args.force)
		kbd_flags = ["-D_NTDRIVER_"] + driver_include_flags([mc_dir, kbd_dir])
		built.append(
			build_one(
				"kbdclass",
				[tree / "drivers/input/kbdclass/kbdclass.c"],
				kbd_dir / "kbdclass.rc",
				kbd_flags,
				[mc_dir, kbd_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "wmilib.lib"],
			)
		)

	if "mouclass" in targets:
		mou_dir = XP_ROOT / "drivers/input/mouclass"
		mc_dir = compile_mc(mou_dir / "moulog.mc", DRV_OBJ / "mouclass/mc", force=args.force)
		mou_flags = ["-D_NTDRIVER_"] + driver_include_flags([mc_dir, mou_dir])
		built.append(
			build_one(
				"mouclass",
				[tree / "drivers/input/mouclass/mouclass.c"],
				mou_dir / "mouclass.rc",
				mou_flags,
				[mc_dir, mou_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "wmilib.lib"],
			)
		)

	if "macusb" in targets:
		usb_dir = MACINTOSH_DIR / "macusbdrv/source"
		usb_srcs = [
			(tree / "@macintosh/macusbdrv/source/usbms.c") if f == "usbms.c" else (usb_dir / f)
			for f in MACUSB_SOURCES
		]
		usb_flags = ["-D_NTDRIVER_"] + driver_include_flags([usb_dir, MACINTOSH_DIR / "inc"])
		built.append(
			build_one(
				"macusb",
				usb_srcs,
				usb_dir / "macusb.rc",
				usb_flags,
				[usb_dir],
				intrin_obj,
				args.force,
			)
		)

	if "macide" in targets:
		ide_dir = DRV_DIR / "macide"
		ide_flags = ["-D_NTDRIVER_"] + driver_include_flags([ide_dir, MACINTOSH_DIR / "inc"])
		built.append(
			build_one(
				"macide",
				[ide_dir / "macide.c"],
				ide_dir / "macide.rc",
				ide_flags,
				[ide_dir],
				intrin_obj,
				args.force,
			)
		)

	if "g4pmu" in targets:
		pmu_dir = DRV_DIR / "g4pmu"
		flags = ["-D_NTDRIVER_", "-Werror=implicit-function-declaration"] + driver_include_flags([MACINTOSH_DIR / "inc"])
		built.append(build_one("g4pmu", [pmu_dir / "g4pmu.c"], pmu_dir / "g4pmu.rc", flags, [], intrin_obj, args.force))

	if "macsnd" in targets:
		snd_dir = MACINTOSH_DIR / "macsnddrv/sys"
		snd_srcs = [snd_dir / f for f in ("entry.c", "hw.c", "stream.c")]
		snd_flags = ["-D_NTDRIVER_"] + driver_include_flags([snd_dir, MACINTOSH_DIR / "macsnddrv/inc", MACINTOSH_DIR / "inc"])
		built.append(
			build_one(
				"macsnd",
				snd_srcs,
				snd_dir / "macsnd_sys.rc",
				snd_flags,
				[snd_dir, MACINTOSH_DIR / "macsnddrv/inc"],
				intrin_obj,
				args.force,
			)
		)

	export_tables = {
		"ntoskrnl.exe": read_exports(OUT_DIR / "ntkrnlmp.exe"),
		"hal.dll": read_exports(OUT_DIR / "hal.dll"),
	}
	if (OUT_DIR / "wmilib.sys").exists():
		export_tables["wmilib.sys"] = read_exports(OUT_DIR / "wmilib.sys")
	for sys_path in built:
		verify_driver(sys_path, export_tables)
	return 0


if __name__ == "__main__":
	sys.exit(main())
