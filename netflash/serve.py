#!/usr/bin/env python3
"""Serve a verified snapshot of the latest hybrid PowerXP build to the G3."""

import argparse
import hashlib
import io
import ipaddress
import socket
import struct
import subprocess
import sys
import tempfile
import threading
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path

from layout import MIB, SLOT, prefix

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "out/netflash/python"))
from blake3 import blake3
from xxhash import xxh32

DEFAULT = Path(__file__).resolve().parents[1] / "out/xp_usb.img"
STICK = DEFAULT.with_name("netflash.img")


PORT = 8075
QUERY = b"PowerXP NetFlash/1?"
QUERY2 = b"PowerXP NetFlash/2?"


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
    replies = {
        QUERY: b"PowerXP NetFlash/1 " + hashlib.sha256(files["/manifest"].read_bytes()).hexdigest().encode(),
        QUERY2: b"PowerXP NetFlash/2 " + blake3(files["/manifest-v2"].read_bytes()).hexdigest().encode(),
    }

    def respond():
        while True:
            try:
                data, info, _, peer = udp.recvmsg(128, socket.CMSG_SPACE(12))
                if data not in replies:
                    continue
                for level, kind, packet in info:
                    if (level == socket.IPPROTO_IP and kind == socket.IP_PKTINFO
                            and packet[4:8] == bind.packed):
                        source = struct.pack("=I4s4s", 0, bind.packed, bytes(4))
                        udp.sendmsg([replies[data]], [(level, kind, source)], 0, peer)
                        break
            except OSError as error:
                if udp.fileno() < 0:
                    return
                print(f"Discovery failed: {error}")
                return

    threading.Thread(target=respond, daemon=True).start()
    return udp


def snapshot(image, output, recovery=None):
    size = image.stat().st_size
    with image.open("rb") as src:
        header = src.read(2048)
        if not (4 * MIB < size <= SLOT * 512 and size % MIB == 0
                and header[:2] == b"ER" and header[510:512] == b"\x55\xaa"
                and header[1024:1026] == b"PM" and header[1072:1081] == b"Apple_HFS"
                and header[450] == 6
                and struct.unpack_from("<II", header, 454) == (8192, size // 512 - 8192)):
            raise ValueError("Expected a hybrid build_usb.py image up to 2 GiB")
        for path in ("xp/osloader.exe", "WINDOWS/system32/ntoskrnl.exe"):
            subprocess.run(["mdir", "-i", f"{image}@@4194304", f"::/{path}"],
                           check=True, stdout=subprocess.DEVNULL)
        src.seek(0)
        return pack(src, size, output, prefix(recovery) if recovery else b"", delta=recovery is None)


def pack(src, size, output, first=b"", *, delta=False):
    # Keep the v1 hashes for recovery sticks already in the field.
    digest = hashlib.sha256()
    strong = blake3()
    hashes_v2 = []
    blocks_v2 = []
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
        strong.update(chunk)
        checksum = hashlib.sha256(chunk).hexdigest()
        # Each 128 MiB legacy response is a stream of independent zstd
        # frames. New clients can fetch individual frames from the same file.
        empty = chunk.count(0) == len(chunk)
        hashes.append(("zero " if empty else "") + checksum)
        hashes_v2.append(("zero " if empty else "") + blake3(chunk).hexdigest())
        if empty and not delta:
            continue
        path = output / f"{offset}.zst"
        with path.open("wb") as packed:
            step = 4 if delta else 128
            for index in range(0, len(chunk), step * MIB):
                data = memoryview(chunk)[index:index + step * MIB]
                block = offset + index // MIB
                if delta:
                    digest_block = hashlib.sha256(data).hexdigest()
                    zero = empty or chunk.count(0, index, index + len(data)) == len(data)
                    kind = "zero" if zero else "data"
                    blocks.append(f"{kind} {digest_block}")
                    blocks_v2.append(f"{kind} {xxh32(data).hexdigest()} {blake3(data).hexdigest()}")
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
    manifest = output / "manifest"
    lines = [str(total), digest.hexdigest(), *hashes]
    if delta:
        lines.extend(["xp-blocks-v1", *blocks])
    manifest.write_text("\n".join(lines) + "\n")
    files["/manifest"] = manifest
    v2 = output / "manifest-v2"
    lines = [str(total), strong.hexdigest(), *hashes_v2]
    if delta:
        lines.extend(["xp-blocks-v2", *blocks_v2])
    v2.write_text("\n".join(lines) + "\n")
    files["/manifest-v2"] = v2
    return files, ranges, hashlib.sha256(manifest.read_bytes()).hexdigest()[:12]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bind", type=ipaddress.IPv4Address, help="Host LAN IPv4 address")
    parser.add_argument("image", type=Path, nargs="?", default=DEFAULT)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--update-recovery", action="store_true",
                       help="Update the recovery HFS volume on an existing NetFlash SSD")
    modes.add_argument("--install-recovery", action="store_true",
                        help="One-time installation of the SSD recovery partition and XP")
    args = parser.parse_args()
    if args.bind.is_unspecified or args.bind.is_multicast:
        parser.error("Bind to a specific interface address")
    with tempfile.TemporaryDirectory() as tmp:
        if args.update_recovery:
            data = prefix(STICK)
            files, ranges, code = pack(io.BytesIO(data), len(data), Path(tmp))
            print("Updating only the installed SSD recovery volume. Boot the updated USB stick.")
        else:
            files, ranges, code = snapshot(args.image, Path(tmp), STICK if args.install_recovery else None)
        size, digest, *_ = files["/manifest"].read_text().splitlines()

        strong = files["/manifest-v2"].read_text().splitlines()[1]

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
            wire = sum(p.stat().st_size for p in files.values())
            print(f"{STICK if args.update_recovery else args.image} ({size} MiB, {wire / MIB:.1f} MiB over Ethernet)\nBLAKE3 {strong}\nLegacy SHA-256 {digest}")
            print(f"G3 server IP  {args.bind}\nCheck the target disk and press Y, then Enter.\nOlder clients only: ERASE {code}", flush=True)
            try:
                server.serve_forever()
            except KeyboardInterrupt:
                pass
            finally:
                if udp is not None:
                    udp.close()


if __name__ == "__main__":
    main()
