// Freestanding wrapper around Meta's amalgamated single-file zstd decompressor.
// Compiled in its own C99 translation unit with no NT headers to avoid typedef clashes.

#include <limits.h>
#include <stddef.h>
#include <string.h>

// Simple bump allocator backed by a 512 KiB static BSS arena.
// With ZSTD_d_stableOutBuffer enabled, zstd only allocates DCtx (~128 KiB) + one
// compressed block buffer (~128 KiB), so 512 KiB has >2x headroom and zero fragmentation.
#define BL_ZSTD_ARENA_SIZE (512 * 1024)
static unsigned char s_ZstdArena[BL_ZSTD_ARENA_SIZE];
static size_t s_ZstdArenaOff = 0;

void BlPpcZstdArenaReset(void) {
	s_ZstdArenaOff = 0;
}

static void *BlPpcZstdAlloc(size_t size) {
	size_t aligned = (size + 15u) & ~(size_t)15u;
	if (aligned == 0) {
		aligned = 16;
	}
	if (aligned > BL_ZSTD_ARENA_SIZE - s_ZstdArenaOff) {
		return NULL;
	}
	void *ptr = &s_ZstdArena[s_ZstdArenaOff];
	s_ZstdArenaOff += aligned;
	return ptr;
}

static void *BlPpcZstdCalloc(size_t n, size_t size) {
	if (n != 0 && size > BL_ZSTD_ARENA_SIZE / n) {
		return NULL;
	}
	size_t total = n * size;
	void *ptr = BlPpcZstdAlloc(total);
	if (ptr != NULL) {
		memset(ptr, 0, total);
	}
	return ptr;
}

static void BlPpcZstdFree(void *ptr) {
	(void)ptr;
}

#define ZSTD_DEPS_COMMON
#define ZSTD_memcpy(d, s, l)  __builtin_memcpy((d), (s), (l))
#define ZSTD_memmove(d, s, l) __builtin_memmove((d), (s), (l))
#define ZSTD_memset(p, v, l)  __builtin_memset((p), (v), (l))

#define ZSTD_DEPS_MALLOC
#define ZSTD_malloc(s)    BlPpcZstdAlloc(s)
#define ZSTD_calloc(n, s) BlPpcZstdCalloc((n), (s))
#define ZSTD_free(p)      BlPpcZstdFree(p)

#define ZSTD_DEPS_ASSERT
#define assert(x) ((void)0)

#define ZSTD_DEPS_IO
#define ZSTD_DEBUG_PRINT(...) ((void)0)

#define ZSTD_STATIC_LINKING_ONLY
#include "../third_party/zstd/zstddeclib.c"
