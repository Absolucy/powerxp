#include <stddef.h>

typedef unsigned int __attribute__((__may_alias__)) u32_a;

void * __cdecl memset(void *dst, int c, size_t count)
{
	unsigned char *p = (unsigned char *)dst;
	unsigned char b = (unsigned char)c;

	if (count >= 16) {
		unsigned int w;
		u32_a *wp;

		while (((size_t)p & 3) != 0) {
			*p++ = b;
			count--;
		}
		w = (unsigned int)b;
		w |= w << 8;
		w |= w << 16;
		wp = (u32_a *)p;
		while (count >= 16) {
			wp[0] = w;
			wp[1] = w;
			wp[2] = w;
			wp[3] = w;
			wp += 4;
			count -= 16;
		}
		while (count >= 4) {
			*wp++ = w;
			count -= 4;
		}
		p = (unsigned char *)wp;
	}
	while (count != 0) {
		*p++ = b;
		count--;
	}
	return dst;
}
