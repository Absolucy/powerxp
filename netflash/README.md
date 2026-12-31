# PowerXP Ethernet recovery for the iMac G3

The SSD menu boots XP after five seconds. Press **1** for XP or **2** for Ethernet Recovery. NetFlash v3 supports FAT16 and NTFS Windows images. Ethernet Recovery runs from RAM and can update itself without a USB stick.

## Host setup

Use a wired LAN with DHCP, a G3 with 1 GiB RAM and one internal ATA disk of at least 2064 MiB. Install Python 3, mtools and zstd on the host. Serving NTFS also requires `ntfscat` from ntfs-3g and temporary space for a copy of the Windows partition. Run commands from the PowerXP root and substitute the host LAN address for `10.0.0.5`.

```sh
uv pip install --python "$(command -v python3)" --target out/netflash/python -r netflash/requirements.txt
```

The recovery client lists internal ATA models and their removable, read-only and sector-size flags. It requires exactly one writable, non-removable ATA disk with 512-byte logical sectors. An ATAPI Zip drive marked removable can stay connected. If an older stick stops at **Expected exactly one writable internal ATA disk**, rebuild and rewrite the [USB stick](#prepare-a-usb-stick). The disk check runs before any recovery update.

The server takes one snapshot at startup. Stop it with Ctrl+C before changing images or operations. Use a trusted LAN. The server offers the build over plain HTTP to anyone who can reach TCP 8075. Allow UDP 8075 for discovery. The G3 displays link speed and duplex, discovers the server, and checks the HTTP manifest against the advertised BLAKE3 digest. Enter the IPv4 address manually if discovery fails or finds multiple builds. Discovery and checksums do not authenticate the host.

For every write, compare the displayed server, operation, disk model, capacity and digest with the host. Press **Y** and Enter to proceed. Enter alone cancels. Leave the server running until **Verified disk contents** appears. Do not interrupt power during a write.

## Update the installed recovery

```sh
python3 netflash/serve.py 10.0.0.5 --update-recovery
```

Choose **2** on the SSD menu or run `boot hd:4,\flash` in Open Firmware. Check for **Updating only SSD recovery and boot menu**. The update leaves XP, the partition map and firmware settings unchanged. Reboot after verification to run the new client.

This operation replaces only the HFS recovery volume at sectors 64–32767. The client checks the downloaded menu and launchers on a read-only RAM copy, saves the previous HFS bytes in RAM, writes the new volume, flushes the disk and compares every byte. It attempts to restore and verify the previous volume on write or readback failure. A power cut loses the RAM copy. Keep a [recovery stick](#prepare-a-usb-stick) available. If the screen is blank, try the direct Open Firmware command and never confirm a write blind.

## Switch Windows to NTFS

**Switching replaces the entire Windows installation, including local files and registry changes.** Back up anything you want to keep. The client installs a fresh image.

Build the [split USB image](../README.md#ntfs-and-mount-manager) using the current loader and storage drivers, then serve it.

```sh
python3 -P qemu_boot/build_usb.py --ntfs out/xp_usb_ntfs.img
python3 netflash/serve.py 10.0.0.5 --ntfs --switch-layout
```

On the G3, boot Ethernet Recovery v3. Check for **Changing XP from fat to ntfs**. The client requires the original NetFlash partition map, refuses custom maps, and keeps recovery and everything past 2064 MiB. It writes and verifies the complete XP image before changing and verifying the first six sectors. If the XP transfer fails, the old map remains and you can retry from recovery. If the map write is interrupted, boot the recovery stick for diagnosis. To switch back to FAT16, serve a FAT image with `--switch-layout` alone.

## Routine XP updates

| Installed layout | Server command |
| --- | --- |
| NTFS | `python3 netflash/serve.py 10.0.0.5 --ntfs` |
| FAT16 | `python3 netflash/serve.py 10.0.0.5` |

Choose **2** at startup and check for **Replacing XP only**. The client rejects an image with the wrong filesystem. The server selects `out/xp_usb_ntfs.img` with `--ntfs` and `out/xp_usb.img` by default. A second positional argument selects a custom hybrid image from `build_usb.py`. The server detects its layout and checks the partition maps and boot files. With an explicit image, `--ntfs` additionally requires NTFS.

Each update replaces local changes within the image. The PowerPC 750 reads the XP area sequentially through a 64 KiB buffer, computing xxHash32 (seed 0) per 4 MiB block. The client requests changed data blocks, recreates zero blocks locally, and checks BLAKE3 before writing and after flushing and reading back each changed block. Skipped blocks rely on a 32-bit comparison and a collision can leave a change undetected. A no-change result does not verify the entire image with BLAKE3.

## Prepare a USB stick

Use the 16 MiB `out/netflash.img` from `netflash/build.sh`. Check the USB device model, unmount its partitions and substitute the whole stick for `/dev/sdX`. **This erases the selected stick.**

```sh
lsblk -o NAME,SIZE,MODEL,TRAN,MOUNTPOINTS
sudo dd if=out/netflash.img of=/dev/sdX bs=4M conv=fsync status=progress
```

Hold Cmd+Option+O+F at power-on and enter `boot usb0/disk@1:2,\flash`. Use `dev / ls` to find the stick if its path differs.

## Fresh installation

**Initial installation replaces the whole SSD partition map. Back up all existing partitions first.** Prepare the USB stick and start the server. For a new NTFS installation run the following command. Omit `--ntfs` for FAT16.

```sh
python3 netflash/serve.py 10.0.0.5 --ntfs --install-recovery
```

Boot the stick and check for **Installing SSD recovery and XP**. Omitting `--install-recovery` on a fresh disk installs XP alone. The client transfers up to 128 MiB per chunk and verifies the written range. Note the startup result, stop the server after verification, and remove the stick on reboot.

## Automatic startup and manual fallback

After a USB-based recovery installation or update, NetFlash checks the installed menu and launchers and sets `boot-device` to `hd:4,\xp-menu` and `auto-boot?` to `true` through Linux's PowerMac NVRAM driver. The driver can return cached data after syncing, so check that the menu appears on reboot. SSD self-updates and XP writes leave these settings alone.

If automatic setup fails, test `boot hd:4,\xp-menu` in Open Firmware. Press **O** to return to the prompt. If the menu worked, record the existing `printenv boot-device` and `printenv auto-boot?` values and run the following commands.

```forth
setenv boot-device hd:4,\xp-menu
setenv auto-boot? true
reset-all
```

For direct boot, use `boot hd:4,\xp.elf` for XP, `boot hd:4,\flash` for Ethernet Recovery, or `boot hd:2,\System\BootX` for ARC. Restore the saved settings to undo automatic startup.

## Disk layout

| SSD range | FAT16 layout | NTFS layout |
| --- | --- | --- |
| First 16 MiB | Map and HFS recovery at OF partition 4 | Same |
| 16–20 MiB | Inner image map and ARC HFS at OF partition 2 | Same |
| 20–28 MiB | Start of FAT16 Windows at OF partition 3 / MBR 1 | FAT16 loader at OF partition 3 / MBR 1 |
| 28–2064 MiB | Remainder of FAT16 area | NTFS Windows at OF partition 5 / MBR 2 |
| From 2064 MiB (LBA 4227072) | Outside the reserved area | Same |

The XP slot holds a hybrid USB image of at most 2048 MiB. The NTFS layout leaves up to 2036 MiB for Windows. The loader reads `\xp\ntfs.p2` from FAT and boots partition 2 directly. The outer map describes the reserved area. Filesystems keep their original sizes and smaller builds leave old data beyond their end. If adding partitions, leave the required map entries intact and place additional partitions outside the reserved area. Ordinary updates preserve those partitions. Layout switches require the unmodified factory map. Never write a plain XP image to sector zero over a recovery installation.

## Rebuilding

Run `netflash/build.sh` to rebuild the stick. It uses Linux at `~/Code/sources/unix/linux` (tested at `07aa4b02beee`), Clang/LLVM, kernel build dependencies, devkitPPC, Ninja, Cargo, Zig, Bash, curl, ar, tar, xz, gzip, cpio, Python 3 and hfsutils. It downloads checksum-pinned Debian Ports powerpc busybox-static and the zstd 1.5.7 and blake3 1.8.5 source archives. The PowerPC helper uses the bundled xxHash header and upstream portable BLAKE3 C code built with `-mcpu=750 -O3 -flto`. The host-side tests use a C compiler with xxHash and BLAKE3 development headers and libblake3. The maciNTosh checkout needs a configured build.ninja. Override `MACINTOSH` (default `~/Code/random-bs/maciNTosh`), `LINUX`, `CROSS` (devkitPPC prefix), `WORK` (absolute build directory) or `JOBS` as needed.

## Testing

A physical iMac G3 completed the NetFlash switch from FAT16 to NTFS, booted Windows XP from the SSD and reported NTFS on `C:`.

QEMU Mac99 tests use a 750 CPU and 1 GiB RAM. OpenBIOS cannot enumerate the physical USB path in this setup, so the test boots the stick through a read-only emulated CD-ROM with a USB alias. The installed launchers work directly. OpenBIOS lacks Apple firmware words used by the graphical menu and could not set the PowerMac startup variables.
