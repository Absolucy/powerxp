#!/usr/bin/env bash
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
out="$here/../out"
work=${WORK:-"$out/netflash"}
linux=${LINUX:-"$HOME/Code/sources/unix/linux"}
cross=${CROSS:-/opt/devkitpro/devkitPPC/bin/powerpc-eabi-}
mkdir -p "$work" "$out"
cd "$work"
work=$PWD
export ARCH=powerpc LLVM=1 KBUILD_OUTPUT="$work/kernel"

package=busybox-static_1.38.0-3_powerpc.deb
if [[ ! -f "$package" ]]; then
    curl -fL "https://deb.debian.org/debian-ports/pool-powerpc/main/b/busybox/$package" -o "$package.tmp"
    mv "$package.tmp" "$package"
fi
echo "a0326ff75b3aaa94b0a5e3edec8a7160230a622dab9723ec41cc4c49b6c60d3f  $package" | sha256sum -c -
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT
mkdir -p "$stage"/{bin,dev,proc,sys,tmp,ram}
ar p "$package" data.tar.xz | tar xJOf - ./usr/bin/busybox >"$stage/bin/busybox"
chmod 755 "$stage/bin/busybox"
ln -s busybox "$stage/bin/sh"
archive=zstd-1.5.7.tar.gz
if [[ ! -f "$archive" ]]; then
    curl -fL "https://github.com/facebook/zstd/releases/download/v1.5.7/$archive" -o "$archive.tmp"
    mv "$archive.tmp" "$archive"
fi
echo "eb33e51f49a15e023950cd7825ca74a4a2b43db8354825ac24fc1b7ee09e6fa3  $archive" | sha256sum -c -
tar xzf "$archive"
make -C zstd-1.5.7/programs zstd-decompress CC="zig cc -target powerpc-linux-musleabihf -mcpu=750 -static" CFLAGS="-O3 -s"
install -m755 zstd-1.5.7/programs/zstd-decompress "$stage/bin/zstd"
zig cc -target powerpc-linux-musleabihf -mcpu=750 -static -Os -s -Wall -Wextra \
    "$here/boot-device.c" -o "$stage/bin/boot-device"
zig cc -target powerpc-linux-musleabihf -mcpu=750 -static -Os -s -Wall -Wextra \
    "$here/discover.c" -o "$stage/bin/discover"
archive=blake3-1.8.5.crate
if [[ ! -f "$archive" ]]; then
    curl -fL "https://static.crates.io/crates/blake3/$archive" -o "$archive.tmp"
    mv "$archive.tmp" "$archive"
fi
echo "0aa83c34e62843d924f905e0f5c866eb1dd6545fc4d719e803d9ba6030371fce  $archive" | sha256sum -c -
tar xzf "$archive"
b3=blake3-1.8.5/c
zig cc -target powerpc-linux-musleabihf -mcpu=750 -static -O3 -flto -s -Wall -Wextra     -I"$b3" -Izstd-1.5.7/lib/common "$here/nfhash.c"     "$b3"/{blake3,blake3_dispatch,blake3_portable}.c -o "$stage/bin/nfhash"
python3 "$here/layout.py" "$stage/ssd-map-fat"
# The NTFS layout has one more APM entry. Include the empty sector on FAT.
truncate -s 3072 "$stage/ssd-map-fat"
python3 "$here/layout.py" "$stage/ssd-map-ntfs" --ntfs
install -m755 "$here"/{init,dhcp,delta} "$stage"
mkdir -p kernel/arch/powerpc/boot
(cd "$stage"; find . | cpio -o -H newc | gzip -1) >kernel/arch/powerpc/boot/ramdisk.image.gz

cd "$linux"
make pmac32_defconfig
# The stick is already in memory. Leave USB mass storage out so it cannot be a target.
config=(scripts/config --file "$KBUILD_OUTPUT/.config")
"${config[@]}" -d MODULES -d SMP -d ALTIVEC -d SOUND -d DRM -d WLAN -d WIRELESS \
    -d NETFILTER -d IPV6 -d NFS_FS -d NETWORK_FILESYSTEMS -d EXT4_FS -d EXT2_FS \
    -d BTRFS_FS -d XFS_FS -d MD -d MEDIA_SUPPORT -d USB_STORAGE -d DEBUG_KERNEL \
    -d SECURITY -d DEBUG_INFO -d ATA_GENERIC -d SCSI_LOWLEVEL -d MAC_PARTITION \
    -d BLK_DEV_RAM -e BLK_DEV_INITRD -e DEVTMPFS -e TMPFS -e PROC_FS -e SYSFS \
    -e USB_HID -e HID_GENERIC -e INPUT_KEYBOARD -e USB_OHCI_HCD_PCI -e PACKET \
    -e UNIX -e INET -e RD_GZIP -e SERIAL_PMACZILOG_CONSOLE -e IKCONFIG -e IKCONFIG_PROC \
    -e NVRAM -e BLK_DEV_LOOP -e HFS_FS
for fb in CONTROL PLATINUM VALKYRIE CT65550 IMSTT NVIDIA MATROX RADEON ATY128 ATY 3DFX; do
    "${config[@]}" -d "FB_$fb"
done
make olddefconfig
make -j"${JOBS:-$(nproc)}" CROSSWRAP="-C $cross" zImage.initrd.pmac
mac=${MACINTOSH:-"$HOME/Code/random-bs/maciNTosh"}
ninja -C "$mac" arcloader_unin/stage1.elf arcunin/stage2.elf
"${cross}gcc" -mcpu=750 -m32 -mno-eabi -mno-sdata -ffreestanding -Os -Wall -Wextra \
    -I"$mac/baselibc/include" -I"$mac/arcloader_unin/source" -nostdlib -n -s \
    -Wl,--gc-sections -T "$mac/arcloader_unin/of.ld" "$here/flash.c" \
    "$mac/build/arcloader_unin/ofapi.o" "$mac/baselibc/libcbase.a" -lgcc -o "$work/flash"
cargo run --release --locked --manifest-path "$mac/ofscript/Cargo.toml" -- \
    --chrp --description PowerXP "$mac/ofscript/bootmenu/bootmenu.ofs" -o "$work/xp-menu"
python3 "$here/stick.py" "$KBUILD_OUTPUT/arch/powerpc/boot/zImage.initrd.pmac" "$out/netflash.img" \
    "$work/xp-menu" "$mac" "$work/flash"
