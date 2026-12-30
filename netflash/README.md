# PowerXP Ethernet recovery for the iMac G3

The SSD menu starts Windows XP after five seconds. Press **1** for XP immediately or **2** for Ethernet Recovery. Both launchers live on the recovery volume, so the menu survives XP updates.

**Initial installation replaces the whole SSD partition map. Back up all existing partitions first.** Use a wired LAN with DHCP, a G3 with 1 GiB RAM and one internal ATA disk of at least 2064 MiB. The host needs Python 3, mtools, zstd and the packages in `netflash/requirements.txt`. The server offers the build to anyone who can reach TCP 8075 over plain HTTP. Use a trusted LAN. The G3 displays the Ethernet speed and duplex reported by Linux after DHCP. The G3 broadcasts a discovery request on UDP 8075 after DHCP. If exactly one server replies, the G3 checks that the HTTP manifest matches the advertised digest. If discovery fails or finds multiple builds, enter the server IPv4 address manually. Allow TCP and UDP 8075 on the host LAN interface. Discovery and checksums do not authenticate the host.

From the PowerXP root, install the Python packages locally once.

```sh
uv pip install --python "$(command -v python3)" --target out/netflash/python -r netflash/requirements.txt
```

The server provides both manifest versions. An earlier NetFlash stick can install the new SSD recovery using its existing SHA-256 protocol. After the upgrade, use the current server for BLAKE3 discovery and transfers.

New clients ask for **Y** followed by Enter after displaying the server, target disk and operation. Enter alone cancels. An older USB stick still needs the IP and the server's legacy `ERASE` command once. When it installs this new recovery image, future SSD boots use automatic discovery.

## Update the menu on an existing 2 GiB NetFlash SSD

If Ethernet Recovery turns orange then white after menu startup, use the USB procedure below to replace the SSD menu. The updated menu explicitly selects the firmware screen console before launching Linux. Direct `boot hd:4,\flash` bypasses the menu for diagnosis. Only a USB boot can install the recovery update. If the installed client keeps downloading the same update on a blank screen, it may be rejecting the self-update and retrying. Do not confirm a write blind.

Write the new USB stick as in step 1 below. Run `python3 netflash/serve.py 10.0.0.5 --update-recovery` on the host. Boot `usb0/disk@1:2,\flash` from Open Firmware and check the detected server. Confirm that the G3 says **Updating only SSD recovery and boot menu** before pressing **Y** and Enter. This operation requires the new USB stick and a matching installed layout. It writes and checks only HFS sectors 64–32767. Keep the stick in case you need to retry after an interruption.

After verification the installer sets the PowerXP menu as the startup device. Note the previous settings shown on screen, remove the stick and reboot. Skip the fresh installation procedure.

## Fresh installation

1. Use the new 16 MiB `out/netflash.img`. Rewrite any earlier stick to include automatic startup configuration. The installer runs from the stick even if the host has a newer build. Check the USB device model, unmount its partitions and substitute the whole stick for `/dev/sdX`. This erases the stick.

   ```sh
   lsblk -o NAME,SIZE,MODEL,TRAN,MOUNTPOINTS
   sudo dd if=out/netflash.img of=/dev/sdX bs=4M conv=fsync status=progress
   ```

2. From the PowerXP root, start the server with your host's Ethernet IPv4 address.

   ```sh
   python3 netflash/serve.py 10.0.0.5 --install-recovery
   ```

3. Hold Cmd+Option+O+F at power-on and enter `boot usb0/disk@1:2,\flash`. Use `dev / ls` to find the stick if its path differs. Check the detected server IP. Check that the screen says **Installing SSD recovery and XP**. Omitting the flag on a fresh disk installs XP alone.
4. Check the disk model, capacity and the matching host checksum (BLAKE3 or legacy SHA-256). Press **Y** and Enter to write, or Enter alone to cancel. Keep the server running until **Verified**. Wait for the startup result, note any previous firmware settings shown and stop the host with Ctrl+C. Press Enter to reboot and remove the stick. Keep it for recovery.

## Automatic startup and manual fallback

After `--install-recovery` or `--update-recovery` passes disk readback, NetFlash checks the menu and launchers on a read-only copy of the installed HFS volume. It sets `boot-device` to `hd:4,\xp-menu` and `auto-boot?` to `true` through Linux's PowerMac NVRAM driver. XP-only writes leave firmware settings unchanged. The driver can return cached data after syncing, so check that the menu appears on the first hardware reboot.

If automatic setup fails, the verified disk installation remains usable. Hold Cmd+Option+O+F on reboot and test `boot hd:4,\xp-menu`. Press **O** to return to the prompt. If the menu worked, record the existing `printenv boot-device` and `printenv auto-boot?` values and run the following commands.

```forth
setenv boot-device hd:4,\xp-menu
setenv auto-boot? true
reset-all
```

To bypass the menu, use `boot hd:4,\flash` for recovery or `boot hd:2,\System\BootX` for the original ARC menu. To undo the startup change, restore the saved settings with `setenv`.

## Subsequent builds

From the PowerXP root, run `python3 netflash/serve.py 10.0.0.5`. The server takes a snapshot of the current `out/xp_usb.img` on startup. Restart after rebuilding. An optional second positional argument selects another hybrid image produced by `qemu_boot/build_usb.py`.

Press **2** at startup and check the detected host address. Confirm **Replacing XP only** and follow step 4 above. Reboot and let the menu start XP. The dedicated `xp.elf` hands off to the XP loader without the ARC selection step. If ARC appears, check the XP installation.

### Changed blocks

For ordinary XP updates, one PowerPC 750 process reads the live XP area sequentially through a 64 KiB buffer. It computes xxHash32 (seed 0) per 4 MiB block and reports elapsed scan time and throughput. Only changed blocks are requested. Zero blocks are recreated locally. The client checks BLAKE3 before writing and again after flushing the cache and reading back each changed block.

Skipped blocks rely on a 32-bit comparison. A collision can leave a changed block undetected. A no-change report is not a full BLAKE3 verification. Updates overwrite local changes to the registry, user data and other files in the image. Back up anything you want to keep.

To upgrade the installed client, run the recovery-only update from the USB stick. Then start the current server without either recovery flag.

Initial installations and recovery updates use 128 MiB chunks with full readback of the written range. A failure after confirmation can leave XP incomplete. Restart recovery and repeat the transfer. Keep the USB stick available in case a recovery update is interrupted.

## Disk layout

| SSD range | Purpose |
| --- | --- |
| First 16 MiB | Hybrid APM/MBR map, OFScript menu, ARC launchers and HFS recovery at OF partition 4 |
| 16–2064 MiB | Up to 2 GiB per XP image, with HFS ARC at OF partition 2 and FAT16 at OF partition 3 / MBR partition 1 |
| From 2064 MiB (LBA 4227072) | Unallocated, untouched by XP updates |

The XP filesystem keeps the size in the build. Smaller images leave old data beyond their end. The outer map describes the reserved area. No data partition is created or grown. Preserve the first four APM entries and first MBR partition if adding partitions. Keep all additional partitions outside the reserved area. Do not write a plain XP image directly to sector zero after installation.

## Rebuilding

Run `netflash/build.sh` to rebuild the stick. It uses Linux at `~/Code/sources/unix/linux` (tested at `07aa4b02beee`), Clang/LLVM, kernel build dependencies, devkitPPC, Ninja, Cargo, Zig, Bash, curl, ar, tar, xz, gzip, cpio, Python 3 and hfsutils. It downloads checksum-pinned Debian Ports powerpc busybox-static and the zstd 1.5.7 and blake3 1.8.5 source archives. The PowerPC helper uses the bundled xxHash header and upstream portable BLAKE3 C code built with `-mcpu=750 -O3 -flto`. The host-side tests use a C compiler with xxHash and BLAKE3 development headers and libblake3. The maciNTosh checkout needs a configured build.ninja. Override `MACINTOSH` (default `~/Code/random-bs/maciNTosh`), `LINUX`, `CROSS` (devkitPPC prefix), `WORK` (absolute build directory) or `JOBS` as needed.

Testing uses QEMU Mac99 with a 750 CPU and 1 GiB RAM. Physical G3 USB boot, Ethernet and SSD writes remain untested.
