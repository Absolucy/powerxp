// Small OF client for Apple ROMs that stop loading a large ELF at 4 MiB.
// stick.py extracts the single big-endian Power Mac zImage load segment.
#include <string.h>
#include "arc.h"
#include "ofapi.h"

typedef struct {
    ULONG Magic, Entry, FileSize, MemSize;
} IMAGE;
typedef void (*ENTRY)(ULONG, ULONG, tfpOpenFirmwareCall);

static bool ReadAll(OFIHANDLE file, PUCHAR dest, ULONG left) {
    while (left) {
        ULONG count, size = left > 65536 ? 65536 : left;
        if (ARC_FAIL(OfRead(file, dest, size, &count)) || !count || count > size) return false;
        dest += count;
        left -= count;
    }
    return true;
}

int _start(int argc, char **argv, tfpOpenFirmwareCall of) {
    (void)argc;
    (void)argv;
    char path[512];
    ULONG len = sizeof(path);
    if (!OfInit(of) || ARC_FAIL(OfGetPropString(OfGetChosen(), "bootpath", path, &len))
        || len >= sizeof(path)) return -1;
    char *name = strchr(path, '\\');
    if (!name || (size_t)(name - path) > sizeof(path) - sizeof("\\linux")) return -1;
    strcpy(name, "\\linux");
    OFIHANDLE file = OfOpen(path);
    if (file == OFINULL) return -1;

    IMAGE image;
    PUCHAR base = (PUCHAR)0x400000;
    if (!ReadAll(file, (PUCHAR)&image, sizeof(image)) || image.Magic != 0x4e465850
        || image.Entry >= image.FileSize || image.FileSize > image.MemSize
        || image.MemSize > 16 * 1024 * 1024 || OfClaim(base, image.MemSize, 0) != base) {
        OfClose(file);
        return -1;
    }
    bool loaded = ReadAll(file, base, image.FileSize);
    OfClose(file);
    if (loaded) {
        memset(base + image.FileSize, 0, image.MemSize - image.FileSize);
        for (ULONG i = 0; i < image.FileSize; i += 32)
            __asm__ volatile("dcbst 0,%0" :: "r"(base + i) : "memory");
        __asm__ volatile("sync" ::: "memory");
        for (ULONG i = 0; i < image.FileSize; i += 32)
            __asm__ volatile("icbi 0,%0" :: "r"(base + i) : "memory");
        __asm__ volatile("sync; isync" ::: "memory");
        ((ENTRY)(base + image.Entry))(0, 0, of);
    }
    OfRelease(base, image.MemSize);
    return -1;
}
