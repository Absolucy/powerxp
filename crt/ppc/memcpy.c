#include <stddef.h>

typedef unsigned int __attribute__((__may_alias__)) u32_a;

void * __cdecl memcpy(void *dst, const void *src, size_t count)
{
	unsigned char *d = (unsigned char *)dst;
	const unsigned char *s = (const unsigned char *)src;

	if (count >= 16 && ((((size_t)d ^ (size_t)s) & 3) == 0)) {
		u32_a *dw;
		const u32_a *sw;

		while (((size_t)d & 3) != 0) {
			*d++ = *s++;
			count--;
		}
		dw = (u32_a *)d;
		sw = (const u32_a *)s;
		while (count >= 16) {
			unsigned int a = sw[0];
			unsigned int b = sw[1];
			unsigned int c = sw[2];
			unsigned int e = sw[3];
			dw[0] = a;
			dw[1] = b;
			dw[2] = c;
			dw[3] = e;
			dw += 4;
			sw += 4;
			count -= 16;
		}
		while (count >= 4) {
			*dw++ = *sw++;
			count -= 4;
		}
		d = (unsigned char *)dw;
		s = (const unsigned char *)sw;
	}
	while (count != 0) {
		*d++ = *s++;
		count--;
	}
	return dst;
}
