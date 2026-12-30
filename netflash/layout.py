"""NetFlash SSD maps and read-only checks for PowerXP hybrid USB images."""

import argparse
import struct
import subprocess
import tempfile
from pathlib import Path

MIB = 1024 * 1024
RECOVERY = 16 * 2048
SLOT = 2048 * 2048
FAT = 4 * 2048
LOADER = 8 * 2048
NTFS = FAT + LOADER
# Keep the installed map recognizable when upgrading from the existing FAT SSD.
MARKER = b"PowerXP-NetFlash-2"
STICK_MARKER = b"PowerXP-NetFlash-3"


def _hybrid_map(sectors, offset, ntfs):
    # The unprefixed USB image has no recovery volume. On SSD the inner
    # image's own partition map occupies a gap after the recovery HFS.
    windows = b"XP_PPC" if offset else b"XP_PPC_USB"
    fat_length = LOADER if ntfs else sectors - FAT
    entries = [
        (1, 63, b"Apple", b"Apple_partition_map", 3),
        (offset + 64, FAT - 64, b"NT_arcfw", b"Apple_HFS", 0x33),
        (offset + FAT, fat_length, b"XP_LOADER" if ntfs else windows, b"DOS_FAT_16", 0x33),
    ]
    if offset:
        # Keep the recovery menu at OF partition 4 in both layouts.
        entries.append((64, offset - 64, MARKER, b"Apple_HFS", 0x33))
    if ntfs:
        entries.append((offset + NTFS, sectors - NTFS, windows, b"Windows_NTFS", 0x33))

    header = bytearray((1 + len(entries)) * 512)
    struct.pack_into(">2sHI", header, 0, b"ER", 512, offset + sectors)
    struct.pack_into("<I", header, 440, 0x4D414339)
    struct.pack_into("<B3xB3xII", header, 446, 0x80, 6, offset + FAT, fat_length)
    if ntfs:
        struct.pack_into("<B3xB3xII", header, 462, 0, 7, offset + NTFS, sectors - NTFS)
    header[510:512] = b"\x55\xaa"
    for i, (start, length, name, kind, flags) in enumerate(entries, 1):
        struct.pack_into(">2s2xIII32s32sIII", header, i * 512, b"PM", len(entries),
                         start, length, name, kind, 0, length, flags)
    return header


def disk_map(ntfs=False):
    return _hybrid_map(SLOT, RECOVERY, ntfs)


def prefix(stick, ntfs=False):
    data = bytearray(stick.read_bytes())
    header = disk_map(ntfs)
    if (len(data) != RECOVERY * 512 or data[1024:1026] != b"PM"
            or data[1032:1040] != struct.pack(">II", 64, RECOVERY - 64)
            or data[66 * 512:66 * 512 + 2] != b"BD"
            or data[1040:1040 + len(STICK_MARKER)] != STICK_MARKER):
        raise ValueError("Rebuild out/netflash.img with netflash/build.sh for v3 recovery")
    data[:len(header)] = header
    return data


def _check_fat(boot, length):
    # mkfs.fat may round the filesystem down to a whole track.
    if len(boot) != 512:
        raise ValueError("Truncated FAT16 boot sector")
    count = struct.unpack_from("<H", boot, 19)[0] or struct.unpack_from("<I", boot, 32)[0]
    track = struct.unpack_from("<H", boot, 24)[0]
    if not (boot[510:] == b"\x55\xaa" and boot[54:62] == b"FAT16   "
            and struct.unpack_from("<H", boot, 11)[0] == 512
            and 0 <= length - count < track <= 63):
        raise ValueError("Invalid FAT16 boot sector or length")


def _check_ntfs(src, length):
    src.seek(NTFS * 512)
    boot = src.read(512)
    if len(boot) != 512:
        raise ValueError("Truncated NTFS boot sector")
    sector, cluster = struct.unpack_from("<HB", boot, 11)
    hidden = struct.unpack_from("<I", boot, 28)[0]
    count, mft, mirror = struct.unpack_from("<QQQ", boot, 40)
    if not (boot[3:11] == b"NTFS    " and boot[510:] == b"\x55\xaa"
            and sector == 512 and cluster in (1, 2, 4, 8, 16, 32, 64, 128)
            and hidden == NTFS and count == length - 1 and mft != mirror
            and 0 < mft < count // cluster and 0 < mirror < count // cluster):
        raise ValueError("Invalid NTFS boot sector or length")
    src.seek((NTFS + length - 1) * 512)
    if src.read(512) != boot:
        raise ValueError("NTFS backup boot sector differs from the primary")


def _check_file(command, path, *, split_loader=False):
    # Read data only. Never mount a guest filesystem or run a guest binary.
    with tempfile.TemporaryFile() as output:
        run = subprocess.run([*command, path], stdout=output, stderr=subprocess.DEVNULL, timeout=30)
        if run.returncode:
            raise ValueError(f"Missing or unreadable PowerXP file: {path}")
        output.seek(0)
        data = output.read(MIB if split_loader else 4096)
    if path.endswith("/SYSTEM"):
        if data[:4] != b"regf":
            raise ValueError("Invalid SYSTEM hive")
        return
    pe = int.from_bytes(data[60:64], "little")
    if data[:2] != b"MZ" or data[pe:pe + 6] != b"PE\0\0\xf0\x01":
        raise ValueError(f"Expected a native PowerPC image: {path}")
    if split_loader and b"\\xp\\ntfs.p2" not in data:
        raise ValueError("Rebuild osloader.exe with split NTFS support")


def inspect_image(image: Path) -> str:
    """Accept only direct-boot hybrid USB layouts emitted by build_usb.py."""
    size = image.stat().st_size
    if not image.is_file() or not (FAT * 512 < size <= SLOT * 512 and size % MIB == 0):
        raise ValueError("Expected a whole-MiB hybrid USB image up to 2 GiB")
    sectors = size // 512
    with image.open("rb") as src:
        header = src.read(5 * 512)
        if len(header) != 5 * 512:
            raise ValueError("Truncated partition map")
        ntfs = header[462 + 4] == 7  # MBR partition 2 type
        if ntfs and sectors <= NTFS:
            raise ValueError("Missing NTFS volume")
        expected = _hybrid_map(sectors, 0, ntfs)
        if header[:len(expected)] != expected:
            raise ValueError("Expected matching PowerXP USB MBR and Apple partition maps")
        src.seek(66 * 512)
        if src.read(2) != b"BD":
            raise ValueError("Missing ARC HFS volume")
        src.seek(FAT * 512)
        _check_fat(src.read(512), LOADER if ntfs else sectors - FAT)
        if ntfs:
            _check_ntfs(src, sectors - NTFS)

        fat = f"{image.resolve()}@@{FAT * 512}"
        names = subprocess.run(["mdir", "-a", "-b", "-i", fat, "::/xp/"], stdout=subprocess.PIPE,
                               stderr=subprocess.DEVNULL, timeout=30)
        if names.returncode or (b"::/xp/ntfs.p2" in names.stdout.lower().splitlines()) != ntfs:
            raise ValueError("FAT loader directory or ntfs.p2 marker does not match the partition map")
        read_fat = ["mtype", "-i", fat]
        _check_file(read_fat, "::/xp/osloader.exe", split_loader=ntfs)
        _check_file(read_fat, "::/xp/hal.dll")
        required = ["ntoskrnl.exe", "hal.dll", "config/SYSTEM", "drivers/macide.sys", "drivers/fastfat.sys"]
        if ntfs:
            required.extend(["drivers/ntfs.sys", "drivers/mountmgr.sys"])
            # ntfscat takes a volume, not a disk. Copy only the checked extent.
            with tempfile.NamedTemporaryFile() as volume:
                src.seek(NTFS * 512)
                for _ in range((size - NTFS * 512) // MIB):
                    volume.write(src.read(MIB))
                volume.flush()
                if volume.tell() != size - NTFS * 512 or src.read(1):
                    raise ValueError("NTFS image size changed during inspection")
                for name in required:
                    _check_file(["ntfscat", volume.name], "/WINDOWS/system32/" + name)
        else:
            for name in required:
                _check_file(read_fat, "::/WINDOWS/system32/" + name)
    return "ntfs" if ntfs else "fat"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Write the NetFlash SSD partition map")
    parser.add_argument("output", type=Path)
    parser.add_argument("--ntfs", action="store_true")
    args = parser.parse_args()
    args.output.write_bytes(disk_map(args.ntfs))
