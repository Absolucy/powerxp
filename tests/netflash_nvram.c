// Run the installer against a regular file. Only the two PowerMac ioctls
// are simulated. No device nodes or real firmware settings are used.
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <asm/nvram.h>

enum { OFFSET = 64, SIZE = 2048 };
static int syncs, fail_next_sync;
static int mock_ioctl(int fd, unsigned request, int *part) {
    assert(fd >= 0);
    if (request == IOC_NVRAM_GET_OFFSET) {
        assert(*part == pmac_nvram_OF);
        *part = OFFSET;
        return 0;
    }
    assert(request == IOC_NVRAM_SYNC);
    ++syncs;
    if (!fail_next_sync) return 0;
    fail_next_sync = 0;
    return -1;
}

#define ioctl mock_ioctl
#define main unused_installer_main
#include "../netflash/boot-device.c"
#undef main

int main(void) {
    FILE *file = tmpfile();
    assert(file);
    int fd = fileno(file);
    char original[BANK], expected[BANK], actual[BANK];
    memset(original, 0x5a, BANK);
    unsigned char *hdr = (unsigned char *)original + OFFSET - HEADER;
    memset(hdr, 0, HEADER + SIZE);
    hdr[0] = 0x70;
    hdr[3] = SIZE / HEADER + 1;
    memcpy(hdr + 4, "common", 7);
    unsigned sum = 0;
    for (int i = 0; i < HEADER; ++i) sum += hdr[i];
    hdr[1] = (sum % 255) ? sum % 255 : 255;
    const char old[] = "boot-device=hd:,old\0test=foo=bar\0auto-boot?=false\0more=\xff\x03\0";
    const char want[] = "boot-device=hd:4,\\xp-menu\0test=foo=bar\0auto-boot?=true\0more=\xff\x03\0";
    memcpy(original + OFFSET, old, sizeof(old));
    memcpy(expected, original, BANK);
    memcpy(expected + OFFSET, want, sizeof(want));

    assert(pwrite(fd, original, BANK, 0) == BANK);
    fail_next_sync = 1;
    assert(configure(fd) != 0 && syncs == 2);
    assert(pread(fd, actual, BANK, 0) == BANK && !memcmp(original, actual, BANK));
    assert(configure(fd) == 0 && syncs == 3);
    assert(configure(fd) == 0 && syncs == 3);
    assert(pread(fd, actual, BANK, 0) == BANK && !memcmp(expected, actual, BANK));

    hdr[1] ^= 1;
    assert(pwrite(fd, original, BANK, 0) == BANK);
    assert(configure(fd) != 0 && syncs == 3);
    assert(pread(fd, actual, BANK, 0) == BANK && !memcmp(original, actual, BANK));
    fclose(file);

    char absent[128] = "unrelated=yes\0";
    char duplicate[128] = "boot-device=a\0boot-device=b\0";
    char invalid[128] = "unrelated=yes\0\0unknown";
    const char appended[] = "unrelated=yes\0boot-device=hd:4,\\xp-menu\0auto-boot?=true\0";
    assert(prepare(absent, actual, sizeof(absent)) && !memcmp(actual, appended, sizeof(appended)));
    assert(!prepare(absent, actual, 16));
    assert(!prepare(duplicate, actual, sizeof(duplicate)));
    assert(!prepare(invalid, actual, sizeof(invalid)));
    puts("Firmware settings tests passed");
}
