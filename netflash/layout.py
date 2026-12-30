"""The outer disk map never changes when a new hybrid XP image is written."""

import struct
import sys
from pathlib import Path

MIB = 1024 * 1024
RECOVERY = 16 * 2048
SLOT = 2048 * 2048
FAT = 4 * 2048
MARKER = b"PowerXP-NetFlash-2"


def disk_map():
    # Keep XP at OF partition 2 and MBR partition 1. The inner image's
    # first 64 sectors (its own map) sit in an unreferenced gap.
    header = bytearray(5 * 512)
    struct.pack_into(">2sHI", header, 0, b"ER", 512, RECOVERY + SLOT)
    struct.pack_into("<I", header, 440, 0x4D414339)
    struct.pack_into("<B3xB3xII", header, 446, 0x80, 6, RECOVERY + FAT, SLOT - FAT)
    header[510:512] = b"\x55\xaa"
    entries = [
        (1, 63, b"Apple", b"Apple_partition_map", 3),
        (RECOVERY + 64, FAT - 64, b"NT_arcfw", b"Apple_HFS", 0x33),
        (RECOVERY + FAT, SLOT - FAT, b"XP_PPC", b"DOS_FAT_16", 0x33),
        (64, RECOVERY - 64, MARKER, b"Apple_HFS", 0x33),
    ]
    for i, (start, length, name, kind, flags) in enumerate(entries, 1):
        struct.pack_into(">2s2xIII32s32sIII", header, i * 512, b"PM", len(entries),
                         start, length, name, kind, 0, length, flags)
    return header


def prefix(stick):
    data = bytearray(stick.read_bytes())
    header = disk_map()
    if (len(data) != RECOVERY * 512 or data[1024:1026] != b"PM"
            or data[1032:1040] != struct.pack(">II", 64, RECOVERY - 64)
            or data[66 * 512:66 * 512 + 2] != b"BD"
            or data[1040:1040 + len(MARKER)] != MARKER):
        raise ValueError("Rebuild out/netflash.img with SSD support first")
    data[:len(header)] = header
    return data


if __name__ == "__main__":
    Path(sys.argv[1]).write_bytes(disk_map())
