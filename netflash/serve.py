#!/usr/bin/env python3
"""Serve a verified snapshot of the latest hybrid PowerXP build to the G3."""

import argparse
import io
import ipaddress
import os
import socket
import struct
import subprocess
import sys
import tempfile
import threading
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "netflash"))
sys.path.insert(0, str(ROOT / "out/netflash/python"))
from layout import MIB, inspect_image, prefix
from blake3 import blake3
from xxhash import xxh32

DEFAULT = ROOT / "out/xp_usb.img"
NTFS_IMAGE = DEFAULT.with_name("xp_usb_ntfs.img")
STICK = DEFAULT.with_name("netflash.img")


PORT = 8075
QUERY = b"PowerXP NetFlash/3?"
MANIFEST = "/manifest-v3"


def discovery_reply(files):
    digest = blake3(files[MANIFEST].read_bytes()).hexdigest().encode()
    return b"PowerXP NetFlash/3 " + digest


def listen_for_discovery(bind, files):
    # Broadcast reception needs INADDR_ANY. Linux IP_PKTINFO identifies the
    # local address for each packet so only the chosen LAN gets a reply.
    udp = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        udp.setsockopt(socket.IPPROTO_IP, socket.IP_PKTINFO, 1)
        udp.bind(("", PORT))
    except (AttributeError, OSError) as error:
        udp.close()
        print(f"Discovery unavailable ({error}). Enter the server IP manually.")
        return None
    reply = discovery_reply(files)

    def respond():
        while True:
            try:
                data, info, _, peer = udp.recvmsg(128, socket.CMSG_SPACE(12))
                if data != QUERY:
                    continue
                for level, kind, packet in info:
                    if (level == socket.IPPROTO_IP and kind == socket.IP_PKTINFO
                            and packet[4:8] == bind.packed):
                        source = struct.pack("=I4s4s", 0, bind.packed, bytes(4))
                        udp.sendmsg([reply], [(level, kind, source)], 0, peer)
                        break
            except OSError as error:
                if udp.fileno() < 0:
                    return
                print(f"Discovery failed: {error}")
                return

    threading.Thread(target=respond, daemon=True).start()
    return udp


def snapshot(image, output, recovery=None, *, switch=False, require_ntfs=False):
    if switch and recovery:
        raise ValueError("Cannot install recovery while switching the XP layout")
    with image.open("rb") as src:
        before = os.fstat(src.fileno())
        filesystem = inspect_image(image)
        if require_ntfs and filesystem != "ntfs":
            raise ValueError("--ntfs requires a split NTFS image from build_usb.py")
        mode = "install" if recovery else "switch" if switch else "xp"
        first = prefix(recovery, ntfs=filesystem == "ntfs") if recovery else b""
        result = pack(src, before.st_size, output, first, operation=f"{mode} {filesystem}")
        after = image.stat()
        if (not os.path.samestat(before, after)
                or before.st_mtime_ns != after.st_mtime_ns):
            raise ValueError("XP image changed while preparing the snapshot. Retry after rebuilding.")
        return result


def pack(src, size, output, first=b"", *, operation):
    # A bare installation uses whole chunks. An installed XP slot can
    # fetch individual zstd frames from the same files for delta updates.
    delta = operation.startswith("xp ")
    digest = blake3()
    total = (size + len(first)) // MIB
    hashes = []
    blocks = []
    ranges = {}
    files = {}
    for offset in range(0, total, 128):
        chunk = first + src.read(128 * MIB - len(first))
        first = b""
        if len(chunk) != min(128, total - offset) * MIB:
            raise ValueError("Image truncated during compression")
        digest.update(chunk)
        empty = chunk.count(0) == len(chunk)
        hashes.append(("zero " if empty else "") + blake3(chunk).hexdigest())
        if empty and not delta:
            continue
        path = output / f"{offset}.zst"
        with path.open("wb") as packed:
            step = 4 if delta else 128
            for index in range(0, len(chunk), step * MIB):
                data = memoryview(chunk)[index:index + step * MIB]
                block = offset + index // MIB
                if delta:
                    zero = empty or chunk.count(0, index, index + len(data)) == len(data)
                    kind = "zero" if zero else "data"
                    blocks.append(f"{kind} {xxh32(data).hexdigest()} {blake3(data).hexdigest()}")
                if not empty:
                    start = packed.tell()
                    subprocess.run(["zstd", "-q", "-6", "-T0", "-c"], input=data,
                                   stdout=packed, check=True)
                    if delta and not zero:
                        ranges[f"/block/{block}.zst"] = (path, start, packed.tell() - start)
        if not empty:
            files["/" + path.name] = path
    if src.read(1):
        raise ValueError("Image grew during compression")
    manifest = output / "manifest-v3"
    lines = [operation, str(total), digest.hexdigest(), *hashes]
    if delta:
        lines.extend(["xp-blocks-v3", *blocks])
    manifest.write_text("\n".join(lines) + "\n")
    files[MANIFEST] = manifest
    return files, ranges


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bind", type=ipaddress.IPv4Address, help="Host LAN IPv4 address")
    parser.add_argument("image", type=Path, nargs="?", help="Hybrid build_usb.py image (format detected)")
    parser.add_argument("--ntfs", action="store_true", help="Use out/xp_usb_ntfs.img or require NTFS on a specified image")
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--update-recovery", action="store_true",
                       help="Update the recovery HFS volume on an existing NetFlash SSD")
    modes.add_argument("--install-recovery", action="store_true",
                        help="One-time installation of the SSD recovery partition and XP")
    modes.add_argument("--switch-layout", action="store_true",
                       help="Replace XP and switch a stock NetFlash SSD between FAT16 and NTFS")
    args = parser.parse_args()
    if args.update_recovery and (args.image or args.ntfs):
        parser.error("--update-recovery uses only out/netflash.img")
    if not args.image:
        args.image = NTFS_IMAGE if args.ntfs else DEFAULT
    if args.bind.is_unspecified or args.bind.is_multicast:
        parser.error("Bind to a specific interface address")
    with tempfile.TemporaryDirectory() as tmp:
        try:
            if args.update_recovery:
                data = prefix(STICK)
                files, ranges = pack(io.BytesIO(data), len(data), Path(tmp), operation="recovery only")
                print("Updating only SSD recovery. Boot Ethernet Recovery v3 or the v3 USB stick.")
            else:
                files, ranges = snapshot(args.image, Path(tmp), STICK if args.install_recovery else None,
                                         switch=args.switch_layout, require_ntfs=args.ntfs)
        except (OSError, ValueError, subprocess.SubprocessError) as error:
            parser.error(str(error))
        operation, size, strong, *_ = files[MANIFEST].read_text().splitlines()

        class Handler(BaseHTTPRequestHandler):
            timeout = 60

            def do_GET(self):
                if self.path in ranges:
                    path, start, length = ranges[self.path]
                elif self.path in files:
                    path = files[self.path]
                    start, length = 0, path.stat().st_size
                else:
                    self.send_error(404)
                    return
                self.send_response(200)
                self.send_header("Content-Length", str(length))
                self.end_headers()
                with path.open("rb") as packed:
                    sent = self.connection.sendfile(packed, start, length)
                    if sent >= MIB:
                        self.log_message("Sent %.2f MiB", sent / MIB)

        with HTTPServer((str(args.bind), PORT), Handler) as server:
            udp = listen_for_discovery(args.bind, files)
            if args.install_recovery:
                print("SSD installation replaces the partition map. Use only for initial setup.")
            if args.switch_layout:
                print("Layout switch replaces all XP data and updates the factory map after readback.")
            wire = sum(p.stat().st_size for p in files.values())
            print(f"{STICK if args.update_recovery else args.image} ({operation}, {size} MiB, "
                  f"{wire / MIB:.1f} MiB over Ethernet)\nBLAKE3 {strong}")
            print(f"G3 server IP  {args.bind}\nCheck the target disk and press Y, then Enter.", flush=True)
            try:
                server.serve_forever()
            except KeyboardInterrupt:
                pass
            finally:
                if udp is not None:
                    udp.close()


if __name__ == "__main__":
    main()
