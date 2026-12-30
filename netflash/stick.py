"""Wrap the self-contained Power Mac kernel in an HFS partition for Open Firmware."""

import os
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from layout import STICK_MARKER


def linux_payload(kernel):
    elf = kernel.read_bytes()
    if elf[:6] != b"\x7fELF\x01\x02":
        raise ValueError("Expected a big-endian ELF32 kernel")
    entry, table = struct.unpack_from(">II", elf, 24)
    stride, count = struct.unpack_from(">HH", elf, 42)
    headers = [struct.unpack_from(">6I", elf, table + i * stride) for i in range(count)]
    [(_kind, offset, base, physical, size, memory)] = [h for h in headers if h[0] == 1]
    if not (base == physical == 0x400000 and base <= entry < base + size
            and size <= memory <= 16 * 1024 * 1024 and offset + size <= len(elf)):
        raise ValueError("Unexpected zImage layout")
    return struct.pack(">4sIII", b"NFXP", entry - base, size, memory) + elf[offset:offset + size]


def build(kernel, output, menu, mac, loader):
    sectors = 16 * 2048
    with tempfile.TemporaryDirectory(dir=output.parent) as home:
        image = Path(home) / "stick.img"
        with image.open("wb") as f:
            f.truncate(sectors * 512)
            f.write(struct.pack(">2sHI", b"ER", 512, sectors))
            entries = [(1, 63, b"Apple", b"Apple_partition_map", 3),
                       (64, sectors - 64, STICK_MARKER, b"Apple_HFS", 0x33)]
            for i, (start, length, name, kind, flags) in enumerate(entries, 1):
                f.seek(i * 512)
                f.write(struct.pack(">2s2xIII32s32sIII", b"PM", len(entries),
                                    start, length, name, kind, 0, length, flags))

        def run(*args):
            subprocess.run(args, check=True, env={**os.environ, "HOME": home})

        run("hformat", "-l", "PowerXP", image, "1")
        run("hmount", image, "1")
        try:
            payload = Path(home) / "linux"
            payload.write_bytes(linux_payload(kernel))
            run("hcopy", "-r", payload, ":linux")
            run("hcopy", "-r", loader, ":flash")
            run("hattrib", "-t", "tbxi", "-c", "UNIX", ":flash")
            run("hcopy", "-r", menu, ":xp-menu")
            run("hcopy", "-r", mac / "arcloader_unin/stage1.elf", ":xp.elf")
            run("hcopy", "-r", mac / "arcunin/stage2.elf", ":stage2.elf")
        finally:
            run("humount")
        image.replace(output)
        print(output)


if __name__ == "__main__":
    build(*map(Path, sys.argv[1:]))
