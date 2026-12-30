// New World PowerMac Open Firmware settings. Linux owns the flash banks,
// generation numbers and bank checksums. Only edit the common payload.
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <asm/nvram.h>

enum { BANK = 8192, HEADER = 16 };
static const char *const settings[] = {"boot-device=hd:4,\\xp-menu", "auto-boot?=true"};

static int payload_size(const unsigned char *header, int offset) {
    if (offset < HEADER || offset >= BANK || offset % HEADER ||
        header[0] != NVRAM_SIG_SYS || memcmp(header + 4, "common", 7))
        return -1;
    unsigned sum = header[0];
    for (int i = 2; i < HEADER; ++i) sum += header[i];
    while (sum > 255) sum = (sum & 255) + (sum >> 8);
    int length = ((header[2] << 8) + header[3] - 1) * HEADER;
    if (header[1] != sum || length <= 0 || length > BANK - offset) return -1;
    return length;
}

static bool prepare(const char *src, char *dst, size_t size) {
    bool seen[2] = {false, false};
    size_t pos = 0, used = 0;
    memset(dst, 0, size);
    while (pos < size && src[pos]) {
        const char *entry = src + pos;
        size_t len = strnlen(entry, size - pos);
        if (len == size - pos || !memchr(entry, '=', len)) return false;
        pos += len + 1;
        for (int i = 0; i < 2; ++i) {
            size_t key = strcspn(settings[i], "=") + 1;
            if (strncmp(entry, settings[i], key)) continue;
            if (seen[i]) return false;
            seen[i] = true;
            printf("Previous %s\n", entry);
            entry = settings[i];
            break;
        }
        size_t n = strlen(entry) + 1;
        if (n >= size - used) return false;
        memcpy(dst + used, entry, n);
        used += n;
    }
    // Refuse to displace any unknown data after the variable list.
    for (; pos < size; ++pos) if (src[pos]) return false;
    for (int i = 0; i < 2; ++i) {
        if (seen[i]) continue;
        size_t n = strlen(settings[i]) + 1;
        if (n >= size - used) return false;
        memcpy(dst + used, settings[i], n);
        used += n;
    }
    return true;
}

// /dev/nvram limits each request to one page.
static bool transfer(int fd, char *buf, int offset, int size, bool write_data) {
    while (size > 0) {
        ssize_t n = write_data ? pwrite(fd, buf, size, offset) : pread(fd, buf, size, offset);
        if (n <= 0) return false;
        buf += n;
        offset += n;
        size -= n;
    }
    return true;
}

static int configure(int fd) {
    int offset = pmac_nvram_OF;
    unsigned char header[HEADER];
    char old[BANK], next[BANK], check[BANK];
    if (ioctl(fd, IOC_NVRAM_GET_OFFSET, &offset) < 0 ||
        offset < HEADER || offset >= BANK ||
        pread(fd, header, HEADER, offset - HEADER) != HEADER) {
        puts("Cannot locate the PowerMac Open Firmware settings.");
        return 1;
    }
    int size = payload_size(header, offset);
    if (size < 0 || !transfer(fd, old, offset, size, false) || !prepare(old, next, size)) {
        puts("Invalid or full Open Firmware settings partition. No changes made.");
        return 1;
    }
    if (!memcmp(old, next, size)) return 0;
    if (transfer(fd, next, offset, size, true) && !ioctl(fd, IOC_NVRAM_SYNC, 0) &&
        transfer(fd, check, offset, size, false) && !memcmp(check, next, size))
        return 0;
    if (!transfer(fd, old, offset, size, true) || ioctl(fd, IOC_NVRAM_SYNC, 0) ||
        !transfer(fd, check, offset, size, false) || memcmp(check, old, size))
        puts("WARNING: could not restore previous Open Firmware settings.");
    return 1;
}

int main(void) {
    int fd = open("/dev/nvram", O_RDWR | O_EXCL);
    if (fd < 0) {
        perror("/dev/nvram");
        return 1;
    }
    int result = configure(fd);
    close(fd);
    return result;
}
