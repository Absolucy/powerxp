"""Exercise SSD write planning with regular files in place of the ATA disk."""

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
    def test_target(self):
        script = (NETFLASH / "init").read_text()
        target = script[script.index("target() {"):script.index("geometry() {")]
        target = target.replace("/sys/block/", "./block/").replace("-b ", "-f ").replace("/dev/", "./dev/")
        work = Path(self.enterContext(tempfile.TemporaryDirectory()))
        (work / "dev").mkdir()

        def disk(name, bus="ata1", removable=0, ro=0, sector=512):
            block = work / "block" / name
            (block / "queue").mkdir(parents=True)
            device = work / bus / name
            device.mkdir(parents=True)
            (block / "device").symlink_to(device)
            (device / "model").write_text(name)
            (block / "removable").write_text(str(removable))
            (block / "ro").write_text(str(ro))
            (block / "queue/logical_block_size").write_text(str(sector))
            (work / "dev" / name).touch()

        def check(expected=None):
            result = subprocess.run(["sh", "-c", target + "target"], cwd=work,
                                    capture_output=True, text=True)
            self.assertEqual(result.returncode, int(expected is None), result.stderr)
            self.assertEqual(result.stdout.strip(), expected or "")

        check()
        disk("sda", removable=1)
        check()
        disk("sdb", bus="ata2")
        check("sdb")
        disk("sdc", bus="usb1/ata3")
        disk("sdd", bus="scsi")
        disk("sde", ro=1)
        disk("sdf", sector=4096)
        check("sdb")
        disk("sdg")
        check()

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

    def planning_files(self):
        work = Path(self.enterContext(tempfile.TemporaryDirectory()))
        for fmt in ("fat", "ntfs"):
            (work / ("ssd-map-" + fmt)).write_bytes(
                layout.disk_map(ntfs=fmt == "ntfs").ljust(3072, b"\0"))
        return work

    @staticmethod
    def client():
        script = (NETFLASH / "init").read_text()
        functions = script[script.index("geometry() {"):script.index("echo 'PowerXP Ethernet recovery v3'")]
        return (functions.replace("/ram/", "./").replace("/ssd-map-", "./ssd-map-")
                .replace("/proc/device-tree/chosen/bootpath", "bootpath"))

    def test_write_bounds(self):
        functions = self.client()
        work = self.planning_files()
        fat = (work / "ssd-map-fat").read_bytes()
        ntfs = (work / "ssd-map-ntfs").read_bytes()
        blank = bytes(3072)
        usb = "usb0/disk@1"
        extra = bytearray(ntfs)
        # A later APM partition changes the count. XP updates must preserve it.
        for i in range(1, 6):
            struct.pack_into(">I", extra, i * 512 + 4, 6)
        broken = bytearray(ntfs)
        broken[466] = 6
        for disk, op, boot, size, result in [
            (blank, "install fat", usb, 2064, "0 yes no"),
            (blank, "install ntfs", usb, 172, "0 yes no"),
            (blank, "install ntfs", usb, 2065, None),
            (blank, "xp fat", usb, 644, "0 no no"),
            (blank, "xp ntfs", usb, 156, "0 no no"),
            (blank, "xp fat", "hd", 644, None),
            (blank, "switch ntfs", usb, 156, None),
            (fat, "install fat", usb, 404, None),
            (fat, "install ntfs", usb, 172, None),
            (fat, "recovery only", usb, 16, "0 yes no"),
            (ntfs, "recovery only", usb, 16, "0 yes no"),
            (ntfs, "recovery only", usb, 17, None),
            (fat, "recovery only", "hd", 16, "0 no no"),
            (ntfs, "recovery only", "hd", 16, "0 no no"),
            (broken, "recovery only", "hd", 16, None),
            (blank, "recovery only", usb, 16, None),
            (fat, "xp fat", "hd", 2048, "16 no yes"),
            (ntfs, "xp ntfs", "hd", 2048, "16 no yes"),
            (extra, "xp ntfs", "hd", 156, "16 no yes"),
            (broken, "xp ntfs", usb, 156, None),
            (fat, "xp fat", "hd", 2049, None),
            (fat, "xp ntfs", "hd", 156, None),
            (ntfs, "xp fat", usb, 148, None),
            (ntfs, "xp ntfs", "hd", 12, None),
            (ntfs, "switch ntfs", "hd", 156, None),
            (extra, "switch fat", "hd", 148, None),
            (ntfs, "switch fat", "hd", 148, "16 no no"),
            (fat, "switch ntfs", "hd", 156, "16 no no"),
            (fat, "unknown fat", "hd", 156, None),
        ]:
            with self.subTest(op=op, boot=boot, size=size):
                (work / "disk").write_bytes(disk)
                (work / "bootpath").write_bytes(boot.encode() + b"\0")
                checksum = "a" * 64 + "\n"
                manifest = f"{op}\n{size}\n" + checksum * (1 + (size + 127) // 128)
                if op.startswith("xp "):
                    manifest += "xp-blocks-v3\n"
                (work / "manifest").write_text(manifest)
                run = subprocess.run(
                    ["bash", "-c", functions + """
dev=disk; sectors=4227072
read_manifest && plan && echo "$offset $set_startup $delta"
"""], check=False, cwd=work, capture_output=True, text=True,
                )
                self.assertEqual(run.returncode, int(result is None), run.stdout + run.stderr)
                if result is not None:
                    self.assertEqual(run.stdout.splitlines()[-1], result)
                self.assertEqual((work / "disk").read_bytes(), disk)

    def test_switch_writes_only_slot_and_factory_map_after_verification(self):
        work = self.planning_files()
        (work / "device").mkdir()
        (work / "device/model").write_text("disk")
        (work / "size").write_text("4227072")
        functions = self.client().replace("/sys/block/$disk/", "./").replace("dev=/dev/$disk", "dev=$disk")
        functions += """
choose_server() { host=test; url=http://test; }
target() { echo disk; }
wget() { cat 0.zst; }
blockdev() { :; }
reboot() { :; }
nfhash() {
    if [ "$2" = disk ]; then
        cmp -s current ssd-map-$installed || return 1
        dd if=disk bs=1M skip="$3" count="$4" 2>/dev/null | python3 hash.py
    else
        python3 hash.py < "$2"
    fi
}
flash
"""
        (work / "hash.py").write_text(
            f"import sys; sys.path.insert(0, {str(NETFLASH)!r})\n"
            "import serve\nprint(serve.blake3(sys.stdin.buffer.read()).hexdigest())\n")
        source = b"X" * (13 * layout.MIB)
        recovery = b"R" * (16 * layout.MIB - 3072)
        for before, after in (("fat", "ntfs"), ("ntfs", "fat")):
            old = (work / ("ssd-map-" + before)).read_bytes()
            new = (work / ("ssd-map-" + after)).read_bytes()
            files, _ = serve.pack(io.BytesIO(source), len(source), work, operation="switch " + after)
            original = old + recovery + bytes(len(source)) + b"tail"
            manifest = files["/manifest-v3"].read_text()
            for confirm, corrupt, status in (("n", False, 1), ("y", True, 2), ("y", False, 0)):
                with self.subTest(before=before, confirm=confirm, corrupt=corrupt):
                    (work / "disk").write_bytes(original)
                    lines = manifest.splitlines()
                    if corrupt:
                        lines[2] = "0" * 64  # valid chunk checksum but failed whole-disk readback
                    (work / "manifest").write_text("\n".join(lines) + "\n")
                    run = subprocess.run(["bash", "-c", functions], cwd=work, input=confirm + "\n\n",
                                         capture_output=True, text=True, check=False)
                    self.assertEqual(run.returncode, status, run.stdout + run.stderr)
                    expected = (old if corrupt else new) + recovery + source + b"tail"
                    self.assertEqual((work / "disk").read_bytes(), original if confirm == "n" else expected)

    def test_single_protocol_for_all_operations(self):
        work = self.planning_files()
        data = b"x" * layout.MIB
        for operation in ("xp ntfs", "install ntfs", "switch ntfs", "switch fat",
                          "xp fat", "install fat", "recovery only"):
            with self.subTest(operation=operation):
                files, _ = serve.pack(io.BytesIO(data), len(data), work, operation=operation)
                self.assertEqual(set(files), {"/manifest-v3", "/0.zst"})
                manifest = files["/manifest-v3"].read_bytes()
                self.assertEqual(manifest.splitlines()[0], operation.encode())
                self.assertEqual(serve.QUERY, b"PowerXP NetFlash/3?")
                self.assertEqual(serve.discovery_reply(files), b"PowerXP NetFlash/3 " +
                                 serve.blake3(manifest).hexdigest().encode())

    def test_self_update_and_rollback(self):
        work = self.planning_files()
        header = b"M" * 32768
        volume = b"H" * (16 * layout.MIB - len(header))
        old = bytes(len(volume))
        (work / "new").write_bytes(volume)
        functions = self.client() + """
dev=disk
# Simulate a failed readback on the first attempt or on both attempts.
blockdev() {
    if [ "$failures" -gt 0 ]; then
        failures=$((failures - 1))
        printf '!' | dd of=disk bs=1 seek=32768 conv=notrunc 2>/dev/null
    fi
}
replace_recovery
"""
        for failures, status in ((0, 0), (1, 3), (2, 2)):
            with self.subTest(failures=failures):
                (work / "disk").write_bytes(header + old + b"XP")
                result = subprocess.run(
                    ["bash", "-c", f"failures={failures}\n" + functions],
                    cwd=work, check=False, capture_output=True,
                )
                self.assertEqual(result.returncode, status, result.stderr)
                self.assertEqual((work / "previous").read_bytes(), old)
                disk = (work / "disk").read_bytes()
                self.assertEqual(disk[:len(header)], header)
                self.assertEqual(disk[16 * layout.MIB:], b"XP")
                if failures < 2:
                    self.assertEqual(disk[len(header):-2], old if failures else volume)

        # A failed backup must leave even a short disk untouched.
        for data in (b"short", header + volume + b"XP"):
            (work / "disk").write_bytes(data)
            result = subprocess.run(["bash", "-c", "failures=1\n" + functions],
                                    cwd=work, check=False, capture_output=True)
            self.assertEqual(result.returncode, int(data == b"short"))
            self.assertEqual((work / "disk").read_bytes(), data)

    def test_delta(self):
        work = Path(self.enterContext(tempfile.TemporaryDirectory()))
        mib = layout.MIB
        source = b"x" * (4 * mib) + bytes(4 * mib) + b"y" * mib
        files, ranges = serve.pack(io.BytesIO(source), len(source), work, operation="xp fat")
        manifest = files["/manifest-v3"].read_text().splitlines()
        self.assertEqual(manifest[2], serve.blake3(source).hexdigest())
        self.assertEqual(manifest[4], "xp-blocks-v3")
        self.assertEqual(manifest[5], "data " + serve.xxh32(source[:4 * mib]).hexdigest()
                         + " " + serve.blake3(source[:4 * mib]).hexdigest())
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
        delta = (NETFLASH / "delta").read_text().replace("/ram/", "./").replace("./manifest", "./manifest-v3")
        env = """
set -o pipefail
PATH=.:$PATH
dev=disk offset=16 marker=5 mib=9 url=http://test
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
