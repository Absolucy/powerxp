"""NetFlash disk geometry, recovery compatibility and USB snapshot checks."""

import hashlib
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "netflash"))
import layout


class NetFlashLayoutTests(unittest.TestCase):
    def setUp(self):
        self.image = Path(self.enterContext(tempfile.TemporaryDirectory())) / "xp.img"

    def test_legacy_map_stays_byte_identical(self):
        # Installed clients identify their layout by comparing the whole header.
        self.assertEqual(hashlib.sha256(layout.disk_map()).hexdigest(),
                         "cbfdc12ff15e1da302bd2a205d78134eaca745ff695084cd4c4432575acd7dc9")

    def test_split_map_and_recovery_prefix(self):
        header = layout.disk_map(ntfs=True)
        self.assertEqual(len(header), 6 * 512)
        self.assertEqual(struct.unpack_from(">2sHI", header), (b"ER", 512, 2064 * 2048))
        self.assertEqual(struct.unpack_from("<B3xB3xII", header, 446), (128, 6, 20 * 2048, 8 * 2048))
        self.assertEqual(struct.unpack_from("<B3xB3xII", header, 462), (0, 7, 28 * 2048, 2036 * 2048))
        for i, (start, count, kind) in enumerate([
            (1, 63, b"Apple_partition_map"),
            (16 * 2048 + 64, 4 * 2048 - 64, b"Apple_HFS"),
            (20 * 2048, 8 * 2048, b"DOS_FAT_16"),
            (64, 16 * 2048 - 64, b"Apple_HFS"),
            (28 * 2048, 2036 * 2048, b"Windows_NTFS"),
        ], 1):
            self.assertEqual(struct.unpack_from(">2s2xIII", header, i * 512), (b"PM", 5, start, count))
            self.assertEqual(header[i * 512 + 48:i * 512 + 80].rstrip(b"\0"), kind)

        # Model the standalone stick's second APM entry and HFS volume.
        with self.image.open("wb") as f:
            f.truncate(16 * layout.MIB)
            f.seek(1024)
            f.write(header[2048:2560])
            f.seek(1040)
            f.write(layout.STICK_MARKER)
            f.seek(66 * 512)
            f.write(b"BDpayload")
        for split in (True, False):
            data = layout.prefix(self.image, ntfs=split)
            expected = layout.disk_map(ntfs=split)
            self.assertEqual(data[:len(expected)], expected)
            self.assertEqual(data[66 * 512:66 * 512 + 9], b"BDpayload")
        with self.image.open("r+b") as f:
            f.seek(1040)
            f.write(layout.MARKER)
        with self.assertRaises(ValueError):
            layout.prefix(self.image, ntfs=True)

    def fixture(self, split):
        # Only the boot sectors are real. The filesystem readers below supply
        # file contents so these tests need no mounts or locally built XP.
        total = 20 * 2048
        fat = bytearray(512)
        struct.pack_into("<H", fat, 11, 512)
        struct.pack_into("<H", fat, 19, 8 * 2048 if split else 16 * 2048)
        struct.pack_into("<H", fat, 24, 32)
        fat[54:62] = b"FAT16   "
        fat[510:] = b"\x55\xaa"
        with self.image.open("wb") as f:
            f.truncate(total * 512)
            f.write(layout._hybrid_map(total, 0, split))
            f.seek(66 * 512)
            f.write(b"BD")
            f.seek(4 * layout.MIB)
            f.write(fat)
            if split:
                boot = bytearray(512)
                boot[3:11] = b"NTFS    "
                boot[510:] = b"\x55\xaa"
                struct.pack_into("<HB", boot, 11, 512, 8)
                struct.pack_into("<I", boot, 28, 12 * 2048)
                struct.pack_into("<QQQ", boot, 40, 8 * 2048 - 1, 4, 1024)
                f.seek(12 * layout.MIB)
                f.write(boot)
                f.seek(-512, 2)
                f.write(boot)

    def test_rejects_bad_extents_and_boot_sectors(self):
        self.fixture(True)
        with patch.object(layout.subprocess, "run") as run:
            for pos in (4, 450, 454, 466, 474, 478, 1028, 1544, 2060, 66 * 512,
                        4 * layout.MIB + 20, 12 * layout.MIB + 3, 12 * layout.MIB + 28,
                        12 * layout.MIB + 40, 20 * layout.MIB - 1):
                with self.subTest(pos=pos), self.image.open("r+b") as f:
                    f.seek(pos)
                    old = f.read(1)
                    f.seek(pos)
                    f.write(bytes([old[0] ^ 1]))
                    f.flush()
                    with self.assertRaises(ValueError):
                        layout.inspect_image(self.image)
                    f.seek(pos)
                    f.write(old)
            for size in (20 * layout.MIB - 1, 4 * layout.MIB, 2049 * layout.MIB):
                with self.image.open("r+b") as f:
                    f.truncate(size)
                with self.assertRaises(ValueError):
                    layout.inspect_image(self.image)
            run.assert_not_called()

    def test_requires_matching_loader_and_native_boot_files(self):
        def read(cmd, *, stdout, **kwargs):
            if cmd[0] == "mdir":
                return subprocess.CompletedProcess(cmd, 0, b"::/xp/ntfs.p2\n" if marker else b"")
            if cmd[0] == "ntfscat":
                self.assertEqual(Path(cmd[1]).stat().st_size, 8 * layout.MIB)
                self.assertTrue(cmd[2].startswith("/WINDOWS/system32/"))
            else:
                self.assertEqual(cmd[0], "mtype")
                self.assertTrue(cmd[2].endswith("@@4194304"))
            if missing and cmd[-1].endswith(missing):
                return subprocess.CompletedProcess(cmd, 1)
            if cmd[-1].endswith("/SYSTEM"):
                stdout.write(b"regf")
            else:
                stdout.write(b"MZ" + bytes(58) + struct.pack("<I", 64) + b"PE\0\0\xf0\x01")
                if current:
                    stdout.write(b"\\xp\\ntfs.p2")
            return subprocess.CompletedProcess(cmd, 0)

        with patch.object(layout.subprocess, "run", side_effect=read):
            for split in (False, True):
                self.fixture(split)
                marker = current = split
                missing = None
                self.assertEqual(layout.inspect_image(self.image), "ntfs" if split else "fat")
                marker = not split
                with self.assertRaisesRegex(ValueError, "marker"):
                    layout.inspect_image(self.image)
            marker = True
            current = False
            with self.assertRaisesRegex(ValueError, "osloader"):
                layout.inspect_image(self.image)
            current = True
            for missing in ("ntoskrnl.exe", "macide.sys", "ntfs.sys", "mountmgr.sys", "config/SYSTEM"):
                with self.subTest(missing=missing), self.assertRaisesRegex(ValueError, missing):
                    layout.inspect_image(self.image)
