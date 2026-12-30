"""Exercise SSD write planning with regular files in place of the ATA disk."""

import hashlib
import io
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

NETFLASH = Path(__file__).resolve().parents[1] / "netflash"
sys.path.insert(0, str(NETFLASH))
import layout
import serve


class NetFlashTests(unittest.TestCase):
    def test_confirmation(self):
        script = (NETFLASH / "init").read_text()
        confirm = script[script.index("confirm_write() {"):script.index("flash() {")]
        for answer in ("y", "Y", "", "n", "yes", "Yx"):
            with self.subTest(answer=answer):
                result = subprocess.run(["bash", "-c", confirm + "confirm_write"],
                                        input=answer + "\n", text=True, capture_output=True, check=False)
                self.assertEqual(result.returncode == 0, answer in ("y", "Y"))

    def test_nvram(self):
        linux = Path(os.environ.get("LINUX", Path.home() / "Code/sources/unix/linux"))
        headers = linux / "arch/powerpc/include/uapi"
        if not (headers / "asm/nvram.h").is_file():
            self.skipTest("Set LINUX to a Linux source tree for PowerMac headers")
        with tempfile.TemporaryDirectory() as tmp:
            binary = Path(tmp) / "nvram-test"
            source = Path(__file__).with_name("netflash_nvram.c")
            subprocess.run(["cc", "-Wall", "-Wextra", "-Werror", "-idirafter", headers,
                            source, "-o", binary], check=True)
            subprocess.run([binary], check=True, capture_output=True)

    def test_outer_map(self):
        header = layout.disk_map()
        mbr = struct.unpack_from("<II", header, 454)
        arc, fat, recovery = [
            struct.unpack_from(">II", header, part * 512 + 8) for part in (2, 3, 4)
        ]
        self.assertEqual(recovery, (64, 16 * 2048 - 64))
        self.assertEqual(arc, (16 * 2048 + 64, 4 * 2048 - 64))
        self.assertEqual(fat, mbr)
        self.assertEqual(fat, (20 * 2048, 2044 * 2048))

    def test_write_bounds(self):
        script = (NETFLASH / "init").read_text()
        functions = script[script.index("geometry() {"):script.index("fetch_chunk() {")]
        functions = functions.replace("/ram/", "./").replace("/ssd-map", "./ssd-map")
        functions = functions.replace("/proc/device-tree/chosen/bootpath", "bootpath")
        header = layout.disk_map()
        blank = bytes(len(header))
        work = Path(self.enterContext(tempfile.TemporaryDirectory()))
        (work / "ssd-map").write_bytes(header)
        for disk, source, boot, size, offset in [
            (blank, header, "usb0/disk@1", 2064, 0),
            (blank, blank, "usb0/disk@1", 644, 0),
            (blank, blank, "hd", 644, None),
            (header, header, "usb0/disk@1", 404, None),
            (header, header, "usb0/disk@1", 16, 0),
            (header, header, "hd", 16, None),
            (blank, header, "usb0/disk@1", 16, None),
            (header, blank, "hd", 2048, 16),
            (header, blank, "hd", 2049, None),
        ]:
            with self.subTest(boot=boot, size=size):
                (work / "disk").write_bytes(disk)
                (work / "xp").write_bytes(source)
                (work / "bootpath").write_bytes(boot.encode() + b"\0")
                result = subprocess.run(
                    ["bash", "-c", functions + f'\ndev=disk; sectors=4227072; mib={size}; plan && echo "$offset $set_startup"'],
                    check=False, cwd=work, capture_output=True, text=True,
                )
                self.assertEqual(result.returncode, int(offset is None), result.stderr)
                if offset is not None:
                    startup = "yes" if source == header else "no"
                    self.assertEqual(result.stdout.splitlines()[-1], f"{offset} {startup}")

    def test_upgrade_preserves_map_and_xp(self):
        script = (NETFLASH / "init").read_text()
        upgrade = script[script.index("replace_recovery() {"):script.index("flash() {")]
        work = Path(self.enterContext(tempfile.TemporaryDirectory()))
        header = b"M" * 32768
        volume = b"H" * (16 * layout.MIB - len(header))
        (work / "disk").write_bytes(header + bytes(len(volume)) + b"XP")
        (work / "xp").write_bytes(bytes(len(header)) + volume)
        subprocess.run(
            ["bash", "-c", "set -o pipefail; blockdev() { :; }\n" +
             upgrade.replace("/ram/", "./") + "dev=disk; replace_recovery"],
            cwd=work, check=True, capture_output=True,
        )
        self.assertEqual((work / "disk").read_bytes(), header + volume + b"XP")

    def test_delta(self):
        work = Path(self.enterContext(tempfile.TemporaryDirectory()))
        mib = layout.MIB
        source = b"x" * (4 * mib) + bytes(4 * mib) + b"y" * mib
        files, ranges, _ = serve.pack(io.BytesIO(source), len(source), work, delta=True)
        legacy = files["/manifest"].read_text().splitlines()
        self.assertEqual(legacy[1], hashlib.sha256(source).hexdigest())
        self.assertEqual(legacy[3], "xp-blocks-v1")
        self.assertEqual(legacy[4], "data " + hashlib.sha256(source[:4 * mib]).hexdigest())
        v2 = files["/manifest-v2"]
        self.assertEqual(v2.read_text().splitlines()[3], "xp-blocks-v2")
        self.assertEqual(set(ranges), {"/block/0.zst", "/block/8.zst"})
        self.assertEqual(subprocess.check_output(["zstd", "-dc", files["/0.zst"]]), source)
        path, start, size = ranges["/block/8.zst"]
        (work / "8.zst").write_bytes(path.read_bytes()[start:start + size])
        # Keep the first block, clear stale data in the second and fetch the short tail.
        prefix = bytes(16 * mib)
        disk = work / "disk"
        disk.write_bytes(prefix + source[:4 * mib] + b"!" * (5 * mib) + b"guard")
        binary = work / "nfhash"
        subprocess.run(["cc", "-O3", NETFLASH / "nfhash.c", "-lblake3", "-o", binary], check=True)
        delta = (NETFLASH / "delta").read_text().replace("/ram/", "./").replace("./manifest", "./manifest-v2")
        env = """
set -o pipefail
PATH=.:$PATH
dev=disk offset=16 marker=4 mib=9 url=http://test
blockdev() { :; }
sync() { :; }
wget() { echo "$4" >>requests; cat 8.zst; }
"""
        run = subprocess.run(["bash", "-ec", env + delta + """
scan_blocks
test "$changed" = 5 && test "$download" = 1 || exit 1
write_changes
scan_blocks
test "$changed" = 0
"""], cwd=work, capture_output=True, text=True, check=False)
        self.assertEqual(run.returncode, 0, run.stdout + run.stderr)
        self.assertEqual((work / "requests").read_text(), "http://test/block/8.zst\n")
        self.assertEqual(disk.read_bytes(), prefix + source + b"guard")
        with disk.open("r+b") as stream:
            stream.seek(len(prefix) + 8 * mib)
            stream.write(b"!")
        bad = disk.read_bytes()
        (work / "8.zst").write_bytes(subprocess.check_output(["zstd", "-qc"], input=bytes(mib)))
        run = subprocess.run(["bash", "-ec", env + delta + "scan_blocks; write_changes"],
                             cwd=work, capture_output=True, check=False)
        self.assertNotEqual(run.returncode, 0)
        self.assertEqual(disk.read_bytes(), bad)
