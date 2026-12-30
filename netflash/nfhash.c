// Read the XP slot sequentially, without a dd process and pipe per block.
#define _FILE_OFFSET_BITS 64
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <blake3.h>
#define XXH_INLINE_ALL
#include <xxhash.h>

enum { MIB = 1024 * 1024, BLOCK = 4 * MIB };
// Stream each 4 MiB comparison block through the same 64 KiB of memory.
static unsigned char buffer[64 * 1024] __attribute__((aligned(4096)));

static int mib(const char *s) {
    char *end;
    long n = strtol(s, &end, 10);
    return (end == s || *end || n < 0 || n > 2064) ? -1 : (int)n;
}

int main(int argc, char **argv) {
    if (argc != 3 && argc != 5) return 2;
    int scan = !strcmp(argv[1], "scan");
    if (scan ? argc != 5 : strcmp(argv[1], "b3") != 0) return 2;
    int start = argc == 5 ? mib(argv[3]) : 0;
    int count = argc == 5 ? mib(argv[4]) : 0;
    if (start < 0 || count < 0 || start + count > 2064 || (argc == 5 && !count)) return 2;
    int fd = open(argv[2], O_RDONLY);
    if (fd < 0 || (start && lseek(fd, (off_t)start * MIB, SEEK_SET) < 0)) {
        perror(argv[2]);
        return 1;
    }
    blake3_hasher hasher;
    if (!scan) blake3_hasher_init(&hasher);
    off_t left = (off_t)count * MIB;
    XXH32_state_t state;
    struct timespec begin, end;
    if (scan) {
        XXH32_reset(&state, 0);
        clock_gettime(CLOCK_MONOTONIC, &begin);
    }
    while (argc == 3 || left > 0) {
        size_t want = argc == 5 && left < (off_t)sizeof(buffer) ? (size_t)left : sizeof(buffer);
        size_t used = 0;
        while (used < want) {
            ssize_t n = read(fd, buffer + used, want - used);
            if (n < 0) { perror(argv[2]); return 1; }
            if (!n) break;
            used += n;
        }
        if (argc == 5 && used != want) {
            fprintf(stderr, "Short read from %s\n", argv[2]);
            return 1;
        }
        if (argc == 5) left -= used;
        if (scan) {
            XXH32_update(&state, buffer, used);
            off_t checked = (off_t)count * MIB - left;
            if (left == 0 || checked % BLOCK == 0) {
                printf("%08x\n", (unsigned)XXH32_digest(&state));
                XXH32_reset(&state, 0);
            }
            if (checked % (128 * MIB) == 0)
                fprintf(stderr, "Checked %d MiB\n", (int)(checked / MIB));
        } else {
            blake3_hasher_update(&hasher, buffer, used);
        }
        if (used < want) break;
    }
    close(fd);
    if (scan) {
        clock_gettime(CLOCK_MONOTONIC, &end);
        double seconds = end.tv_sec - begin.tv_sec + (end.tv_nsec - begin.tv_nsec) / 1e9;
        if (seconds > 0)
            fprintf(stderr, "xxHash32 scan: %.2f s (%.1f MiB/s)\n", seconds, count / seconds);
    } else {
        unsigned char result[BLAKE3_OUT_LEN];
        blake3_hasher_finalize(&hasher, result, sizeof(result));
        for (size_t i = 0; i < sizeof(result); ++i) printf("%02x", result[i]);
        putchar('\n');
    }
    return fflush(stdout) || ferror(stdout);
}
