/* Optimized scalar C implementations of the rsa32k primitives used by ksecdd.sys
 * (DES, DES-X, CBC, RC4, SHA-1 + NoSwap, MD4, MD5, HMAC-MD5).
 *
 * Tuned for 32-bit little-endian PowerPC (G3 750 and G4 74xx):
 * - DES uses Hoey bitwise IP/FP and a 2 KiB pre-combined SP-box table (fits in
 *   L1D cache) with 16 unrolled rounds so each S-box lookup compiles to rlwinm + lwzx.
 * - SHA-1 and MD5 use fully unrolled 4-phase round blocks with immediate rotates
 *   (single-cycle rlwinm) and a 16-word circular SHA-1 message schedule.
 * - Word loads/stores take the aligned fast path (lwz/lwbrx) and fall back to
 *   bytes when unaligned to avoid PPC alignment exceptions on 74xx cores. */

#include <string.h>

#ifdef RSA32K_HOST_TEST
#include <stdint.h>
typedef uint8_t UCHAR;
typedef uint32_t ULONG;
#define UINT4 uint32_t
typedef uintptr_t ULONG_PTR;
#else
typedef unsigned char UCHAR;
typedef unsigned long ULONG;
typedef unsigned long ULONG_PTR;
#endif
#define RSA32API

#include <des.h>
#include <modes.h>
#include <rc4.h>
#include <sha.h>
#include <md4.h>
#include <md5.h>
#include <hmac.h>

static __inline ULONG
rotl32(ULONG x, unsigned int n)
{
	return (x << n) | (x >> (32U - n));
}

static __inline ULONG
rotr32(ULONG x, unsigned int n)
{
	return (x >> n) | (x << (32U - n));
}

static __inline ULONG
load_le32_unaligned(const UCHAR *p)
{
	return ((ULONG)p[0])
		| ((ULONG)p[1] << 8)
		| ((ULONG)p[2] << 16)
		| ((ULONG)p[3] << 24);
}

static __inline ULONG
load_le32(const UCHAR *p)
{
	if (((ULONG_PTR)p & 3U) == 0)
		return *(const ULONG *)p;
	return load_le32_unaligned(p);
}

static __inline void
store_le32(UCHAR *p, ULONG v)
{
	if (((ULONG_PTR)p & 3U) == 0) {
		*(ULONG *)p = v;
		return;
	}
	p[0] = (UCHAR)(v & 0xFF);
	p[1] = (UCHAR)((v >> 8) & 0xFF);
	p[2] = (UCHAR)((v >> 16) & 0xFF);
	p[3] = (UCHAR)((v >> 24) & 0xFF);
}

static __inline ULONG
load_be32_unaligned(const UCHAR *p)
{
	return ((ULONG)p[0] << 24)
		| ((ULONG)p[1] << 16)
		| ((ULONG)p[2] << 8)
		| ((ULONG)p[3]);
}

static __inline ULONG
load_be32(const UCHAR *p)
{
	if (((ULONG_PTR)p & 3U) == 0)
		return __builtin_bswap32(*(const ULONG *)p);
	return load_be32_unaligned(p);
}

static __inline void
store_be32(UCHAR *p, ULONG v)
{
	if (((ULONG_PTR)p & 3U) == 0) {
		*(ULONG *)p = __builtin_bswap32(v);
		return;
	}
	p[0] = (UCHAR)((v >> 24) & 0xFF);
	p[1] = (UCHAR)((v >> 16) & 0xFF);
	p[2] = (UCHAR)((v >> 8) & 0xFF);
	p[3] = (UCHAR)(v & 0xFF);
}

/* --- DES (FIPS 46-3) and DES-X --- */

static const UCHAR des_pc1[56] = {
	57, 49, 41, 33, 25, 17,  9,  1, 58, 50, 42, 34, 26, 18,
	10,  2, 59, 51, 43, 35, 27, 19, 11,  3, 60, 52, 44, 36,
	63, 55, 47, 39, 31, 23, 15,  7, 62, 54, 46, 38, 30, 22,
	14,  6, 61, 53, 45, 37, 29, 21, 13,  5, 28, 20, 12,  4,
};

static const UCHAR des_pc2[48] = {
	14, 17, 11, 24,  1,  5,  3, 28, 15,  6, 21, 10,
	23, 19, 12,  4, 26,  8, 16,  7, 27, 20, 13,  2,
	41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48,
	44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32,
};

static const UCHAR des_shifts[16] = {
	1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1,
};

/* Combined S-box + P-permutation, pre-rotated right by 1 bit to match the
 * pre-rotated Feistel halves (2 KiB total, stays hot in G3/G4 L1D). */
static const ULONG des_sp[8][64] = {
	{ /* S1 */
		0x00404100UL, 0x00000000UL, 0x00004000UL, 0x00404101UL, 0x00404001UL, 0x00004101UL, 0x00000001UL, 0x00004000UL,
		0x00000100UL, 0x00404100UL, 0x00404101UL, 0x00000100UL, 0x00400101UL, 0x00404001UL, 0x00400000UL, 0x00000001UL,
		0x00000101UL, 0x00400100UL, 0x00400100UL, 0x00004100UL, 0x00004100UL, 0x00404000UL, 0x00404000UL, 0x00400101UL,
		0x00004001UL, 0x00400001UL, 0x00400001UL, 0x00004001UL, 0x00000000UL, 0x00000101UL, 0x00004101UL, 0x00400000UL,
		0x00004000UL, 0x00404101UL, 0x00000001UL, 0x00404000UL, 0x00404100UL, 0x00400000UL, 0x00400000UL, 0x00000100UL,
		0x00404001UL, 0x00004000UL, 0x00004100UL, 0x00400001UL, 0x00000100UL, 0x00000001UL, 0x00400101UL, 0x00004101UL,
		0x00404101UL, 0x00004001UL, 0x00404000UL, 0x00400101UL, 0x00400001UL, 0x00000101UL, 0x00004101UL, 0x00404100UL,
		0x00000101UL, 0x00400100UL, 0x00400100UL, 0x00000000UL, 0x00004001UL, 0x00004100UL, 0x00000000UL, 0x00404001UL,
	},
	{ /* S2 */
		0x20042008UL, 0x20002000UL, 0x00002000UL, 0x00042008UL, 0x00040000UL, 0x00000008UL, 0x20040008UL, 0x20002008UL,
		0x20000008UL, 0x20042008UL, 0x20042000UL, 0x20000000UL, 0x20002000UL, 0x00040000UL, 0x00000008UL, 0x20040008UL,
		0x00042000UL, 0x00040008UL, 0x20002008UL, 0x00000000UL, 0x20000000UL, 0x00002000UL, 0x00042008UL, 0x20040000UL,
		0x00040008UL, 0x20000008UL, 0x00000000UL, 0x00042000UL, 0x00002008UL, 0x20042000UL, 0x20040000UL, 0x00002008UL,
		0x00000000UL, 0x00042008UL, 0x20040008UL, 0x00040000UL, 0x20002008UL, 0x20040000UL, 0x20042000UL, 0x00002000UL,
		0x20040000UL, 0x20002000UL, 0x00000008UL, 0x20042008UL, 0x00042008UL, 0x00000008UL, 0x00002000UL, 0x20000000UL,
		0x00002008UL, 0x20042000UL, 0x00040000UL, 0x20000008UL, 0x00040008UL, 0x20002008UL, 0x20000008UL, 0x00040008UL,
		0x00042000UL, 0x00000000UL, 0x20002000UL, 0x00002008UL, 0x20000000UL, 0x20040008UL, 0x20042008UL, 0x00042000UL,
	},
	{ /* S3 */
		0x00000082UL, 0x02008080UL, 0x00000000UL, 0x02008002UL, 0x02000080UL, 0x00000000UL, 0x00008082UL, 0x02000080UL,
		0x00008002UL, 0x02000002UL, 0x02000002UL, 0x00008000UL, 0x02008082UL, 0x00008002UL, 0x02008000UL, 0x00000082UL,
		0x02000000UL, 0x00000002UL, 0x02008080UL, 0x00000080UL, 0x00008080UL, 0x02008000UL, 0x02008002UL, 0x00008082UL,
		0x02000082UL, 0x00008080UL, 0x00008000UL, 0x02000082UL, 0x00000002UL, 0x02008082UL, 0x00000080UL, 0x02000000UL,
		0x02008080UL, 0x02000000UL, 0x00008002UL, 0x00000082UL, 0x00008000UL, 0x02008080UL, 0x02000080UL, 0x00000000UL,
		0x00000080UL, 0x00008002UL, 0x02008082UL, 0x02000080UL, 0x02000002UL, 0x00000080UL, 0x00000000UL, 0x02008002UL,
		0x02000082UL, 0x00008000UL, 0x02000000UL, 0x02008082UL, 0x00000002UL, 0x00008082UL, 0x00008080UL, 0x02000002UL,
		0x02008000UL, 0x02000082UL, 0x00000082UL, 0x02008000UL, 0x00008082UL, 0x00000002UL, 0x02008002UL, 0x00008080UL,
	},
	{ /* S4 */
		0x40200800UL, 0x40000820UL, 0x40000820UL, 0x00000020UL, 0x00200820UL, 0x40200020UL, 0x40200000UL, 0x40000800UL,
		0x00000000UL, 0x00200800UL, 0x00200800UL, 0x40200820UL, 0x40000020UL, 0x00000000UL, 0x00200020UL, 0x40200000UL,
		0x40000000UL, 0x00000800UL, 0x00200000UL, 0x40200800UL, 0x00000020UL, 0x00200000UL, 0x40000800UL, 0x00000820UL,
		0x40200020UL, 0x40000000UL, 0x00000820UL, 0x00200020UL, 0x00000800UL, 0x00200820UL, 0x40200820UL, 0x40000020UL,
		0x00200020UL, 0x40200000UL, 0x00200800UL, 0x40200820UL, 0x40000020UL, 0x00000000UL, 0x00000000UL, 0x00200800UL,
		0x00000820UL, 0x00200020UL, 0x40200020UL, 0x40000000UL, 0x40200800UL, 0x40000820UL, 0x40000820UL, 0x00000020UL,
		0x40200820UL, 0x40000020UL, 0x40000000UL, 0x00000800UL, 0x40200000UL, 0x40000800UL, 0x00200820UL, 0x40200020UL,
		0x40000800UL, 0x00000820UL, 0x00200000UL, 0x40200800UL, 0x00000020UL, 0x00200000UL, 0x00000800UL, 0x00200820UL,
	},
	{ /* S5 */
		0x00000040UL, 0x00820040UL, 0x00820000UL, 0x10800040UL, 0x00020000UL, 0x00000040UL, 0x10000000UL, 0x00820000UL,
		0x10020040UL, 0x00020000UL, 0x00800040UL, 0x10020040UL, 0x10800040UL, 0x10820000UL, 0x00020040UL, 0x10000000UL,
		0x00800000UL, 0x10020000UL, 0x10020000UL, 0x00000000UL, 0x10000040UL, 0x10820040UL, 0x10820040UL, 0x00800040UL,
		0x10820000UL, 0x10000040UL, 0x00000000UL, 0x10800000UL, 0x00820040UL, 0x00800000UL, 0x10800000UL, 0x00020040UL,
		0x00020000UL, 0x10800040UL, 0x00000040UL, 0x00800000UL, 0x10000000UL, 0x00820000UL, 0x10800040UL, 0x10020040UL,
		0x00800040UL, 0x10000000UL, 0x10820000UL, 0x00820040UL, 0x10020040UL, 0x00000040UL, 0x00800000UL, 0x10820000UL,
		0x10820040UL, 0x00020040UL, 0x10800000UL, 0x10820040UL, 0x00820000UL, 0x00000000UL, 0x10020000UL, 0x10800000UL,
		0x00020040UL, 0x00800040UL, 0x10000040UL, 0x00020000UL, 0x00000000UL, 0x10020000UL, 0x00820040UL, 0x10000040UL,
	},
	{ /* S6 */
		0x08000004UL, 0x08100000UL, 0x00001000UL, 0x08101004UL, 0x08100000UL, 0x00000004UL, 0x08101004UL, 0x00100000UL,
		0x08001000UL, 0x00101004UL, 0x00100000UL, 0x08000004UL, 0x00100004UL, 0x08001000UL, 0x08000000UL, 0x00001004UL,
		0x00000000UL, 0x00100004UL, 0x08001004UL, 0x00001000UL, 0x00101000UL, 0x08001004UL, 0x00000004UL, 0x08100004UL,
		0x08100004UL, 0x00000000UL, 0x00101004UL, 0x08101000UL, 0x00001004UL, 0x00101000UL, 0x08101000UL, 0x08000000UL,
		0x08001000UL, 0x00000004UL, 0x08100004UL, 0x00101000UL, 0x08101004UL, 0x00100000UL, 0x00001004UL, 0x08000004UL,
		0x00100000UL, 0x08001000UL, 0x08000000UL, 0x00001004UL, 0x08000004UL, 0x08101004UL, 0x00101000UL, 0x08100000UL,
		0x00101004UL, 0x08101000UL, 0x00000000UL, 0x08100004UL, 0x00000004UL, 0x00001000UL, 0x08100000UL, 0x00101004UL,
		0x00001000UL, 0x00100004UL, 0x08001004UL, 0x00000000UL, 0x08101000UL, 0x08000000UL, 0x00100004UL, 0x08001004UL,
	},
	{ /* S7 */
		0x00080000UL, 0x81080000UL, 0x81000200UL, 0x00000000UL, 0x00000200UL, 0x81000200UL, 0x80080200UL, 0x01080200UL,
		0x81080200UL, 0x00080000UL, 0x00000000UL, 0x81000000UL, 0x80000000UL, 0x01000000UL, 0x81080000UL, 0x80000200UL,
		0x01000200UL, 0x80080200UL, 0x80080000UL, 0x01000200UL, 0x81000000UL, 0x01080000UL, 0x01080200UL, 0x80080000UL,
		0x01080000UL, 0x00000200UL, 0x80000200UL, 0x81080200UL, 0x00080200UL, 0x80000000UL, 0x01000000UL, 0x00080200UL,
		0x01000000UL, 0x00080200UL, 0x00080000UL, 0x81000200UL, 0x81000200UL, 0x81080000UL, 0x81080000UL, 0x80000000UL,
		0x80080000UL, 0x01000000UL, 0x01000200UL, 0x00080000UL, 0x01080200UL, 0x80000200UL, 0x80080200UL, 0x01080200UL,
		0x80000200UL, 0x81000000UL, 0x81080200UL, 0x01080000UL, 0x00080200UL, 0x00000000UL, 0x80000000UL, 0x81080200UL,
		0x00000000UL, 0x80080200UL, 0x01080000UL, 0x00000200UL, 0x81000000UL, 0x01000200UL, 0x00000200UL, 0x80080000UL,
	},
	{ /* S8 */
		0x04000410UL, 0x00000400UL, 0x00010000UL, 0x04010410UL, 0x04000000UL, 0x04000410UL, 0x00000010UL, 0x04000000UL,
		0x00010010UL, 0x04010000UL, 0x04010410UL, 0x00010400UL, 0x04010400UL, 0x00010410UL, 0x00000400UL, 0x00000010UL,
		0x04010000UL, 0x04000010UL, 0x04000400UL, 0x00000410UL, 0x00010400UL, 0x00010010UL, 0x04010010UL, 0x04010400UL,
		0x00000410UL, 0x00000000UL, 0x00000000UL, 0x04010010UL, 0x04000010UL, 0x04000400UL, 0x00010410UL, 0x00010000UL,
		0x00010410UL, 0x00010000UL, 0x04010400UL, 0x00000400UL, 0x00000010UL, 0x04010010UL, 0x00000400UL, 0x00010410UL,
		0x04000400UL, 0x00000010UL, 0x04000010UL, 0x04010000UL, 0x04010010UL, 0x04000000UL, 0x00010000UL, 0x04000410UL,
		0x00000000UL, 0x04010410UL, 0x00010010UL, 0x04000010UL, 0x04010000UL, 0x04000400UL, 0x04000410UL, 0x00000000UL,
		0x04010410UL, 0x00010400UL, 0x00010400UL, 0x00000410UL, 0x00000410UL, 0x00010010UL, 0x04000000UL, 0x04010400UL,
	},
};

static unsigned int
des_get_bit64(ULONG hi, ULONG lo, unsigned int bit1)
{
	if (bit1 <= 32)
		return (hi >> (32 - bit1)) & 1U;
	return (lo >> (64 - bit1)) & 1U;
}

void RSA32API
deskey(DESTable *ktab, unsigned char *key)
{
	ULONG kh = load_be32(key);
	ULONG kl = load_be32(key + 4);
	ULONG c = 0, d = 0;
	unsigned int i, r;

	for (i = 0; i < 28; i++)
		c = (c << 1) | des_get_bit64(kh, kl, des_pc1[i]);
	for (i = 28; i < 56; i++)
		d = (d << 1) | des_get_bit64(kh, kl, des_pc1[i]);

	for (r = 0; r < 16; r++) {
		unsigned int s = des_shifts[r];
		ULONG sk[8];
		unsigned int box;

		c = ((c << s) | (c >> (28 - s))) & 0x0FFFFFFFUL;
		d = ((d << s) | (d >> (28 - s))) & 0x0FFFFFFFUL;

		for (box = 0; box < 8; box++) {
			ULONG v = 0;
			for (i = 0; i < 6; i++) {
				unsigned int pos = des_pc2[box * 6 + i];
				unsigned int bit = (pos <= 28)
					? ((c >> (28 - pos)) & 1U)
					: ((d >> (56 - pos)) & 1U);
				v = (v << 1) | bit;
			}
			sk[box] = v;
		}
		ktab->keytab[r][0] = (sk[0] << 26) | (sk[2] << 18) | (sk[4] << 10) | (sk[6] << 2);
		ktab->keytab[r][1] = (sk[1] << 26) | (sk[3] << 18) | (sk[5] << 10) | (sk[7] << 2);
	}
}

#define DES_PERM_OP(a, b, t, n, m) do { \
	(t) = ((((a) >> (n)) ^ (b)) & (m)); \
	(b) ^= (t); \
	(a) ^= ((t) << (n)); \
} while (0)

#define DES_ROUND(dst, src, k0, k1) do { \
	ULONG _t0 = (src) ^ (k0); \
	ULONG _t1 = rotl32((src), 4) ^ (k1); \
	(dst) ^= des_sp[0][(_t0 >> 26) & 0x3FU] \
		| des_sp[2][(_t0 >> 18) & 0x3FU] \
		| des_sp[4][(_t0 >> 10) & 0x3FU] \
		| des_sp[6][(_t0 >>  2) & 0x3FU] \
		| des_sp[1][(_t1 >> 26) & 0x3FU] \
		| des_sp[3][(_t1 >> 18) & 0x3FU] \
		| des_sp[5][(_t1 >> 10) & 0x3FU] \
		| des_sp[7][(_t1 >>  2) & 0x3FU]; \
} while (0)

void RSA32API
des(UCHAR *pbOut, UCHAR *pbIn, void *key, int op)
{
	const DESTable *ktab = (const DESTable *)key;
	ULONG l = load_be32(pbIn);
	ULONG r = load_be32(pbIn + 4);
	ULONG t;

	/* Hoey bitwise Initial Permutation (FIPS 46-3). */
	DES_PERM_OP(l, r, t, 4, 0x0F0F0F0FUL);
	DES_PERM_OP(l, r, t, 16, 0x0000FFFFUL);
	DES_PERM_OP(r, l, t, 2, 0x33333333UL);
	DES_PERM_OP(r, l, t, 8, 0x00FF00FFUL);
	DES_PERM_OP(l, r, t, 1, 0x55555555UL);
	l = rotr32(l, 1);
	r = rotr32(r, 1);

	if (op == ENCRYPT) {
		DES_ROUND(l, r, ktab->keytab[ 0][0], ktab->keytab[ 0][1]);
		DES_ROUND(r, l, ktab->keytab[ 1][0], ktab->keytab[ 1][1]);
		DES_ROUND(l, r, ktab->keytab[ 2][0], ktab->keytab[ 2][1]);
		DES_ROUND(r, l, ktab->keytab[ 3][0], ktab->keytab[ 3][1]);
		DES_ROUND(l, r, ktab->keytab[ 4][0], ktab->keytab[ 4][1]);
		DES_ROUND(r, l, ktab->keytab[ 5][0], ktab->keytab[ 5][1]);
		DES_ROUND(l, r, ktab->keytab[ 6][0], ktab->keytab[ 6][1]);
		DES_ROUND(r, l, ktab->keytab[ 7][0], ktab->keytab[ 7][1]);
		DES_ROUND(l, r, ktab->keytab[ 8][0], ktab->keytab[ 8][1]);
		DES_ROUND(r, l, ktab->keytab[ 9][0], ktab->keytab[ 9][1]);
		DES_ROUND(l, r, ktab->keytab[10][0], ktab->keytab[10][1]);
		DES_ROUND(r, l, ktab->keytab[11][0], ktab->keytab[11][1]);
		DES_ROUND(l, r, ktab->keytab[12][0], ktab->keytab[12][1]);
		DES_ROUND(r, l, ktab->keytab[13][0], ktab->keytab[13][1]);
		DES_ROUND(l, r, ktab->keytab[14][0], ktab->keytab[14][1]);
		DES_ROUND(r, l, ktab->keytab[15][0], ktab->keytab[15][1]);
	} else {
		DES_ROUND(l, r, ktab->keytab[15][0], ktab->keytab[15][1]);
		DES_ROUND(r, l, ktab->keytab[14][0], ktab->keytab[14][1]);
		DES_ROUND(l, r, ktab->keytab[13][0], ktab->keytab[13][1]);
		DES_ROUND(r, l, ktab->keytab[12][0], ktab->keytab[12][1]);
		DES_ROUND(l, r, ktab->keytab[11][0], ktab->keytab[11][1]);
		DES_ROUND(r, l, ktab->keytab[10][0], ktab->keytab[10][1]);
		DES_ROUND(l, r, ktab->keytab[ 9][0], ktab->keytab[ 9][1]);
		DES_ROUND(r, l, ktab->keytab[ 8][0], ktab->keytab[ 8][1]);
		DES_ROUND(l, r, ktab->keytab[ 7][0], ktab->keytab[ 7][1]);
		DES_ROUND(r, l, ktab->keytab[ 6][0], ktab->keytab[ 6][1]);
		DES_ROUND(l, r, ktab->keytab[ 5][0], ktab->keytab[ 5][1]);
		DES_ROUND(r, l, ktab->keytab[ 4][0], ktab->keytab[ 4][1]);
		DES_ROUND(l, r, ktab->keytab[ 3][0], ktab->keytab[ 3][1]);
		DES_ROUND(r, l, ktab->keytab[ 2][0], ktab->keytab[ 2][1]);
		DES_ROUND(l, r, ktab->keytab[ 1][0], ktab->keytab[ 1][1]);
		DES_ROUND(r, l, ktab->keytab[ 0][0], ktab->keytab[ 0][1]);
	}

	/* Undo pre-rotation and feed (R16, L16) = (r, l) into Final Permutation. */
	l = rotl32(l, 1);
	r = rotl32(r, 1);
	DES_PERM_OP(r, l, t, 1, 0x55555555UL);
	DES_PERM_OP(l, r, t, 8, 0x00FF00FFUL);
	DES_PERM_OP(l, r, t, 2, 0x33333333UL);
	DES_PERM_OP(r, l, t, 16, 0x0000FFFFUL);
	DES_PERM_OP(r, l, t, 4, 0x0F0F0F0FUL);

	store_be32(pbOut, r);
	store_be32(pbOut + 4, l);
}

void RSA32API
desxkey(DESXTable *k, UCHAR *key)
{
	deskey(&k->desTable, key);
	memcpy(k->inWhitening, key + 8, 8);
	memcpy(k->outWhitening, key + 16, 8);
}

void RSA32API
desx(UCHAR *pbOut, UCHAR *pbIn, void *keyin, int op)
{
	DESXTable *k = (DESXTable *)keyin;
	UCHAR tmp[8];
	ULONG w0, w1;

	if (op == ENCRYPT) {
		w0 = load_le32(pbIn) ^ load_le32(k->inWhitening);
		w1 = load_le32(pbIn + 4) ^ load_le32(k->inWhitening + 4);
		store_le32(tmp, w0);
		store_le32(tmp + 4, w1);
		des(tmp, tmp, &k->desTable, ENCRYPT);
		store_le32(pbOut, load_le32(tmp) ^ load_le32(k->outWhitening));
		store_le32(pbOut + 4, load_le32(tmp + 4) ^ load_le32(k->outWhitening + 4));
	} else {
		w0 = load_le32(pbIn) ^ load_le32(k->outWhitening);
		w1 = load_le32(pbIn + 4) ^ load_le32(k->outWhitening + 4);
		store_le32(tmp, w0);
		store_le32(tmp + 4, w1);
		des(tmp, tmp, &k->desTable, DECRYPT);
		store_le32(pbOut, load_le32(tmp) ^ load_le32(k->inWhitening));
		store_le32(pbOut + 4, load_le32(tmp + 4) ^ load_le32(k->inWhitening + 4));
	}
}

void RSA32API
CBC(
	void RSA32API Cipher(UCHAR *, UCHAR *, void *, int),
	ULONG dwBlockLen,
	UCHAR *output,
	UCHAR *input,
	void *keyTable,
	int op,
	UCHAR *feedback
	)
{
	UCHAR saved[32];
	ULONG i;

	if (dwBlockLen > sizeof(saved))
		return;

	if (op == ENCRYPT) {
		for (i = 0; i < dwBlockLen; i++)
			saved[i] = input[i] ^ feedback[i];
		Cipher(output, saved, keyTable, ENCRYPT);
		memcpy(feedback, output, dwBlockLen);
	} else {
		/* input and output often alias (e.g., KsecEncryptMemory). */
		memcpy(saved, input, dwBlockLen);
		Cipher(output, saved, keyTable, DECRYPT);
		for (i = 0; i < dwBlockLen; i++)
			output[i] ^= feedback[i];
		memcpy(feedback, saved, dwBlockLen);
	}
}

/* --- RC4 --- */

void RSA32API
rc4_key(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pbKey)
{
	unsigned char *S = pKS->S;
	unsigned int i;
	unsigned char j = 0;

	for (i = 0; i < 256; i++)
		S[i] = (unsigned char)i;
	pKS->i = 0;
	pKS->j = 0;
	if (!dwLen)
		return;

	for (i = 0; i < 256; i++) {
		unsigned char si = S[i];
		j = (unsigned char)(j + si + pbKey[i % dwLen]);
		S[i] = S[j];
		S[j] = si;
	}
}

#define RC4_STEP(byte_dst) do { \
	unsigned char _si, _sj; \
	i = (unsigned char)(i + 1); \
	_si = S[i]; \
	j = (unsigned char)(j + _si); \
	_sj = S[j]; \
	S[i] = _sj; \
	S[j] = _si; \
	(byte_dst) ^= S[(unsigned char)(_si + _sj)]; \
} while (0)

void RSA32API
rc4(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pbuf)
{
	unsigned char *S = pKS->S;
	unsigned char i = pKS->i;
	unsigned char j = pKS->j;

	while (dwLen >= 4) {
		RC4_STEP(pbuf[0]);
		RC4_STEP(pbuf[1]);
		RC4_STEP(pbuf[2]);
		RC4_STEP(pbuf[3]);
		pbuf += 4;
		dwLen -= 4;
	}
	while (dwLen--) {
		RC4_STEP(*pbuf);
		pbuf++;
	}
	pKS->i = i;
	pKS->j = j;
}

/* --- SHA-1 (FIPS 180-1) + NoSwap variant --- */

#define SHA1_W(i) (w[(i) & 15] = rotl32(w[((i) + 13) & 15] ^ w[((i) + 8) & 15] ^ w[((i) + 2) & 15] ^ w[(i) & 15], 1))
#define SHA1_R0(v, w0, x, y, z, i) do { \
	(z) += ((((w0) & ((x) ^ (y))) ^ (y)) + w[i] + 0x5A827999UL + rotl32((v), 5)); \
	(w0) = rotl32((w0), 30); \
} while (0)
#define SHA1_R1(v, w0, x, y, z, i) do { \
	(z) += ((((w0) & ((x) ^ (y))) ^ (y)) + SHA1_W(i) + 0x5A827999UL + rotl32((v), 5)); \
	(w0) = rotl32((w0), 30); \
} while (0)
#define SHA1_R2(v, w0, x, y, z, i) do { \
	(z) += (((w0) ^ (x) ^ (y)) + SHA1_W(i) + 0x6ED9EBA1UL + rotl32((v), 5)); \
	(w0) = rotl32((w0), 30); \
} while (0)
#define SHA1_R3(v, w0, x, y, z, i) do { \
	(z) += (((((w0) | (x)) & (y)) | ((w0) & (x))) + SHA1_W(i) + 0x8F1BBCDCUL + rotl32((v), 5)); \
	(w0) = rotl32((w0), 30); \
} while (0)
#define SHA1_R4(v, w0, x, y, z, i) do { \
	(z) += (((w0) ^ (x) ^ (y)) + SHA1_W(i) + 0xCA62C1D6UL + rotl32((v), 5)); \
	(w0) = rotl32((w0), 30); \
} while (0)

#define SHA1_ROUNDS() do { \
	SHA1_R0(a, b, c, d, e,  0); SHA1_R0(e, a, b, c, d,  1); SHA1_R0(d, e, a, b, c,  2); SHA1_R0(c, d, e, a, b,  3); SHA1_R0(b, c, d, e, a,  4); \
	SHA1_R0(a, b, c, d, e,  5); SHA1_R0(e, a, b, c, d,  6); SHA1_R0(d, e, a, b, c,  7); SHA1_R0(c, d, e, a, b,  8); SHA1_R0(b, c, d, e, a,  9); \
	SHA1_R0(a, b, c, d, e, 10); SHA1_R0(e, a, b, c, d, 11); SHA1_R0(d, e, a, b, c, 12); SHA1_R0(c, d, e, a, b, 13); SHA1_R0(b, c, d, e, a, 14); \
	SHA1_R0(a, b, c, d, e, 15); SHA1_R1(e, a, b, c, d, 16); SHA1_R1(d, e, a, b, c, 17); SHA1_R1(c, d, e, a, b, 18); SHA1_R1(b, c, d, e, a, 19); \
	SHA1_R2(a, b, c, d, e, 20); SHA1_R2(e, a, b, c, d, 21); SHA1_R2(d, e, a, b, c, 22); SHA1_R2(c, d, e, a, b, 23); SHA1_R2(b, c, d, e, a, 24); \
	SHA1_R2(a, b, c, d, e, 25); SHA1_R2(e, a, b, c, d, 26); SHA1_R2(d, e, a, b, c, 27); SHA1_R2(c, d, e, a, b, 28); SHA1_R2(b, c, d, e, a, 29); \
	SHA1_R2(a, b, c, d, e, 30); SHA1_R2(e, a, b, c, d, 31); SHA1_R2(d, e, a, b, c, 32); SHA1_R2(c, d, e, a, b, 33); SHA1_R2(b, c, d, e, a, 34); \
	SHA1_R2(a, b, c, d, e, 35); SHA1_R2(e, a, b, c, d, 36); SHA1_R2(d, e, a, b, c, 37); SHA1_R2(c, d, e, a, b, 38); SHA1_R2(b, c, d, e, a, 39); \
	SHA1_R3(a, b, c, d, e, 40); SHA1_R3(e, a, b, c, d, 41); SHA1_R3(d, e, a, b, c, 42); SHA1_R3(c, d, e, a, b, 43); SHA1_R3(b, c, d, e, a, 44); \
	SHA1_R3(a, b, c, d, e, 45); SHA1_R3(e, a, b, c, d, 46); SHA1_R3(d, e, a, b, c, 47); SHA1_R3(c, d, e, a, b, 48); SHA1_R3(b, c, d, e, a, 49); \
	SHA1_R3(a, b, c, d, e, 50); SHA1_R3(e, a, b, c, d, 51); SHA1_R3(d, e, a, b, c, 52); SHA1_R3(c, d, e, a, b, 53); SHA1_R3(b, c, d, e, a, 54); \
	SHA1_R3(a, b, c, d, e, 55); SHA1_R3(e, a, b, c, d, 56); SHA1_R3(d, e, a, b, c, 57); SHA1_R3(c, d, e, a, b, 58); SHA1_R3(b, c, d, e, a, 59); \
	SHA1_R4(a, b, c, d, e, 60); SHA1_R4(e, a, b, c, d, 61); SHA1_R4(d, e, a, b, c, 62); SHA1_R4(c, d, e, a, b, 63); SHA1_R4(b, c, d, e, a, 64); \
	SHA1_R4(a, b, c, d, e, 65); SHA1_R4(e, a, b, c, d, 66); SHA1_R4(d, e, a, b, c, 67); SHA1_R4(c, d, e, a, b, 68); SHA1_R4(b, c, d, e, a, 69); \
	SHA1_R4(a, b, c, d, e, 70); SHA1_R4(e, a, b, c, d, 71); SHA1_R4(d, e, a, b, c, 72); SHA1_R4(c, d, e, a, b, 73); SHA1_R4(b, c, d, e, a, 74); \
	SHA1_R4(a, b, c, d, e, 75); SHA1_R4(e, a, b, c, d, 76); SHA1_R4(d, e, a, b, c, 77); SHA1_R4(c, d, e, a, b, 78); SHA1_R4(b, c, d, e, a, 79); \
} while (0)

static void
sha1_transform_be(ULONG state[5], const UCHAR block[64])
{
	ULONG w[16];
	ULONG a = state[0], b = state[1], c = state[2], d = state[3], e = state[4];
	unsigned int i;

	if (((ULONG_PTR)block & 3U) == 0) {
		const ULONG *src = (const ULONG *)block;
		for (i = 0; i < 16; i++)
			w[i] = __builtin_bswap32(src[i]);
	} else {
		for (i = 0; i < 16; i++)
			w[i] = load_be32_unaligned(block + i * 4);
	}

	SHA1_ROUNDS();

	state[0] += a;
	state[1] += b;
	state[2] += c;
	state[3] += d;
	state[4] += e;
}

static void
sha1_transform_ns(ULONG state[5], const UCHAR block[64])
{
	ULONG w[16];
	ULONG a = state[0], b = state[1], c = state[2], d = state[3], e = state[4];
	unsigned int i;

	if (((ULONG_PTR)block & 3U) == 0) {
		const ULONG *src = (const ULONG *)block;
		for (i = 0; i < 16; i++)
			w[i] = src[i];
	} else {
		for (i = 0; i < 16; i++)
			w[i] = load_le32_unaligned(block + i * 4);
	}

	SHA1_ROUNDS();

	state[0] += a;
	state[1] += b;
	state[2] += c;
	state[3] += d;
	state[4] += e;
}

void RSA32API
A_SHAInit(A_SHA_CTX *ctx)
{
	ctx->FinishFlag = 0;
	ctx->count[0] = 0;
	ctx->count[1] = 0;
	ctx->state[0] = 0x67452301UL;
	ctx->state[1] = 0xEFCDAB89UL;
	ctx->state[2] = 0x98BADCFEUL;
	ctx->state[3] = 0x10325476UL;
	ctx->state[4] = 0xC3D2E1F0UL;
}

static void
sha1_update_impl(
	A_SHA_CTX *ctx,
	const UCHAR *data,
	unsigned int len,
	void (*transform)(ULONG state[5], const UCHAR block[64])
	)
{
	unsigned int idx = (unsigned int)(ctx->count[1] & 63U);
	ULONG old_lo = ctx->count[1];

	ctx->count[1] += len;
	if (ctx->count[1] < old_lo)
		ctx->count[0]++;

	if (idx && idx + len >= 64) {
		unsigned int take = 64 - idx;
		memcpy(ctx->buffer + idx, data, take);
		transform(ctx->state, ctx->buffer);
		data += take;
		len -= take;
		idx = 0;
	}
	while (len >= 64) {
		transform(ctx->state, data);
		data += 64;
		len -= 64;
	}
	if (len)
		memcpy(ctx->buffer + idx, data, len);
}

static void
sha1_final_impl(A_SHA_CTX *ctx, UCHAR digest[A_SHA_DIGEST_LEN], int no_swap)
{
	UCHAR bits[8];
	UCHAR pad[64];
	unsigned int idx, pad_len, i;
	ULONG hi_bits = (ctx->count[0] << 3) | (ctx->count[1] >> 29);
	ULONG lo_bits = ctx->count[1] << 3;
	void (*transform)(ULONG state[5], const UCHAR block[64]) = no_swap ? sha1_transform_ns : sha1_transform_be;

	if (no_swap) {
		store_le32(bits, hi_bits);
		store_le32(bits + 4, lo_bits);
	} else {
		store_be32(bits, hi_bits);
		store_be32(bits + 4, lo_bits);
	}

	idx = (unsigned int)(ctx->count[1] & 63U);
	pad_len = (idx < 56) ? (56 - idx) : (120 - idx);
	memset(pad, 0, sizeof(pad));
	pad[0] = 0x80;
	sha1_update_impl(ctx, pad, pad_len, transform);
	sha1_update_impl(ctx, bits, 8, transform);

	for (i = 0; i < 5; i++) {
		if (no_swap)
			store_le32(ctx->HashVal + i * 4, ctx->state[i]);
		else
			store_be32(ctx->HashVal + i * 4, ctx->state[i]);
	}
	ctx->FinishFlag = 1;
	memcpy(digest, ctx->HashVal, A_SHA_DIGEST_LEN);
}

void RSA32API
A_SHAUpdate(A_SHA_CTX *ctx, unsigned char *data, unsigned int len)
{
	sha1_update_impl(ctx, data, len, sha1_transform_be);
}

void RSA32API
A_SHAFinal(A_SHA_CTX *ctx, unsigned char digest[A_SHA_DIGEST_LEN])
{
	sha1_final_impl(ctx, digest, 0);
}

void RSA32API
A_SHAUpdateNS(A_SHA_CTX *ctx, unsigned char *data, unsigned int len)
{
	sha1_update_impl(ctx, data, len, sha1_transform_ns);
}

void RSA32API
A_SHAFinalNS(A_SHA_CTX *ctx, unsigned char digest[A_SHA_DIGEST_LEN])
{
	sha1_final_impl(ctx, digest, 1);
}

/* --- MD4 (RFC 1320) --- */

#define MD4_F(x, y, z) (((x) & (y)) | ((~(x)) & (z)))
#define MD4_G(x, y, z) (((x) & (y)) | ((x) & (z)) | ((y) & (z)))
#define MD4_H(x, y, z) ((x) ^ (y) ^ (z))
#define MD4_FF(a, b, c, d, x, s) do { (a) = rotl32((a) + MD4_F(b, c, d) + (x), (s)); } while (0)
#define MD4_GG(a, b, c, d, x, s) do { (a) = rotl32((a) + MD4_G(b, c, d) + (x) + 0x5A827999UL, (s)); } while (0)
#define MD4_HH(a, b, c, d, x, s) do { (a) = rotl32((a) + MD4_H(b, c, d) + (x) + 0x6ED9EBA1UL, (s)); } while (0)

static void
md4_transform(ULONG state[4], const UCHAR block[64])
{
	ULONG x[16];
	ULONG a = state[0], b = state[1], c = state[2], d = state[3];
	unsigned int i;

	if (((ULONG_PTR)block & 3U) == 0) {
		const ULONG *src = (const ULONG *)block;
		for (i = 0; i < 16; i++)
			x[i] = src[i];
	} else {
		for (i = 0; i < 16; i++)
			x[i] = load_le32_unaligned(block + i * 4);
	}

	MD4_FF(a, b, c, d, x[ 0],  3); MD4_FF(d, a, b, c, x[ 1],  7);
	MD4_FF(c, d, a, b, x[ 2], 11); MD4_FF(b, c, d, a, x[ 3], 19);
	MD4_FF(a, b, c, d, x[ 4],  3); MD4_FF(d, a, b, c, x[ 5],  7);
	MD4_FF(c, d, a, b, x[ 6], 11); MD4_FF(b, c, d, a, x[ 7], 19);
	MD4_FF(a, b, c, d, x[ 8],  3); MD4_FF(d, a, b, c, x[ 9],  7);
	MD4_FF(c, d, a, b, x[10], 11); MD4_FF(b, c, d, a, x[11], 19);
	MD4_FF(a, b, c, d, x[12],  3); MD4_FF(d, a, b, c, x[13],  7);
	MD4_FF(c, d, a, b, x[14], 11); MD4_FF(b, c, d, a, x[15], 19);

	MD4_GG(a, b, c, d, x[ 0],  3); MD4_GG(d, a, b, c, x[ 4],  5);
	MD4_GG(c, d, a, b, x[ 8],  9); MD4_GG(b, c, d, a, x[12], 13);
	MD4_GG(a, b, c, d, x[ 1],  3); MD4_GG(d, a, b, c, x[ 5],  5);
	MD4_GG(c, d, a, b, x[ 9],  9); MD4_GG(b, c, d, a, x[13], 13);
	MD4_GG(a, b, c, d, x[ 2],  3); MD4_GG(d, a, b, c, x[ 6],  5);
	MD4_GG(c, d, a, b, x[10],  9); MD4_GG(b, c, d, a, x[14], 13);
	MD4_GG(a, b, c, d, x[ 3],  3); MD4_GG(d, a, b, c, x[ 7],  5);
	MD4_GG(c, d, a, b, x[11],  9); MD4_GG(b, c, d, a, x[15], 13);

	MD4_HH(a, b, c, d, x[ 0],  3); MD4_HH(d, a, b, c, x[ 8],  9);
	MD4_HH(c, d, a, b, x[ 4], 11); MD4_HH(b, c, d, a, x[12], 15);
	MD4_HH(a, b, c, d, x[ 2],  3); MD4_HH(d, a, b, c, x[10],  9);
	MD4_HH(c, d, a, b, x[ 6], 11); MD4_HH(b, c, d, a, x[14], 15);
	MD4_HH(a, b, c, d, x[ 1],  3); MD4_HH(d, a, b, c, x[ 9],  9);
	MD4_HH(c, d, a, b, x[ 5], 11); MD4_HH(b, c, d, a, x[13], 15);
	MD4_HH(a, b, c, d, x[ 3],  3); MD4_HH(d, a, b, c, x[11],  9);
	MD4_HH(c, d, a, b, x[ 7], 11); MD4_HH(b, c, d, a, x[15], 15);

	state[0] += a;
	state[1] += b;
	state[2] += c;
	state[3] += d;
}

void RSA32API
MD4Init(MD4_CTX *ctx)
{
	ctx->count[0] = 0;
	ctx->count[1] = 0;
	ctx->state[0] = 0x67452301UL;
	ctx->state[1] = 0xEFCDAB89UL;
	ctx->state[2] = 0x98BADCFEUL;
	ctx->state[3] = 0x10325476UL;
}

void RSA32API
MD4Update(MD4_CTX *ctx, unsigned char *input, unsigned int len)
{
	unsigned int idx = (unsigned int)((ctx->count[0] >> 3) & 63U);
	ULONG add = (ULONG)len << 3;

	ctx->count[0] += add;
	if (ctx->count[0] < add)
		ctx->count[1]++;
	ctx->count[1] += (ULONG)len >> 29;

	if (idx && idx + len >= 64) {
		unsigned int take = 64 - idx;
		memcpy(ctx->buffer + idx, input, take);
		md4_transform(ctx->state, ctx->buffer);
		input += take;
		len -= take;
		idx = 0;
	}
	while (len >= 64) {
		md4_transform(ctx->state, input);
		input += 64;
		len -= 64;
	}
	if (len)
		memcpy(ctx->buffer + idx, input, len);
}

void RSA32API
MD4Final(MD4_CTX *ctx)
{
	UCHAR bits[8];
	UCHAR pad[64];
	unsigned int idx = (unsigned int)((ctx->count[0] >> 3) & 63U);
	unsigned int pad_len = (idx < 56) ? (56 - idx) : (120 - idx);
	unsigned int i;

	store_le32(bits, ctx->count[0]);
	store_le32(bits + 4, ctx->count[1]);
	memset(pad, 0, sizeof(pad));
	pad[0] = 0x80;
	MD4Update(ctx, pad, pad_len);
	MD4Update(ctx, bits, 8);

	for (i = 0; i < 4; i++)
		store_le32(ctx->digest + i * 4, ctx->state[i]);
}

/* --- MD5 (RFC 1321) and HMAC-MD5 (RFC 2104) --- */

#define MD5_FF(a, b, c, d, x, s, ac) do { \
	(a) += (((b) & (c)) | ((~(b)) & (d))) + (x) + (ac); \
	(a) = rotl32((a), (s)) + (b); \
} while (0)
#define MD5_GG(a, b, c, d, x, s, ac) do { \
	(a) += (((b) & (d)) | ((c) & (~(d)))) + (x) + (ac); \
	(a) = rotl32((a), (s)) + (b); \
} while (0)
#define MD5_HH(a, b, c, d, x, s, ac) do { \
	(a) += ((b) ^ (c) ^ (d)) + (x) + (ac); \
	(a) = rotl32((a), (s)) + (b); \
} while (0)
#define MD5_II(a, b, c, d, x, s, ac) do { \
	(a) += ((c) ^ ((b) | (~(d)))) + (x) + (ac); \
	(a) = rotl32((a), (s)) + (b); \
} while (0)

static void
md5_transform(ULONG buf[4], const UCHAR block[64])
{
	ULONG x[16];
	ULONG a = buf[0], b = buf[1], c = buf[2], d = buf[3];
	unsigned int i;

	if (((ULONG_PTR)block & 3U) == 0) {
		const ULONG *src = (const ULONG *)block;
		for (i = 0; i < 16; i++)
			x[i] = src[i];
	} else {
		for (i = 0; i < 16; i++)
			x[i] = load_le32_unaligned(block + i * 4);
	}

	MD5_FF(a, b, c, d, x[ 0],  7, 0xD76AA478UL); MD5_FF(d, a, b, c, x[ 1], 12, 0xE8C7B756UL);
	MD5_FF(c, d, a, b, x[ 2], 17, 0x242070DBUL); MD5_FF(b, c, d, a, x[ 3], 22, 0xC1BDCEEEUL);
	MD5_FF(a, b, c, d, x[ 4],  7, 0xF57C0FAFUL); MD5_FF(d, a, b, c, x[ 5], 12, 0x4787C62AUL);
	MD5_FF(c, d, a, b, x[ 6], 17, 0xA8304613UL); MD5_FF(b, c, d, a, x[ 7], 22, 0xFD469501UL);
	MD5_FF(a, b, c, d, x[ 8],  7, 0x698098D8UL); MD5_FF(d, a, b, c, x[ 9], 12, 0x8B44F7AFUL);
	MD5_FF(c, d, a, b, x[10], 17, 0xFFFF5BB1UL); MD5_FF(b, c, d, a, x[11], 22, 0x895CD7BEUL);
	MD5_FF(a, b, c, d, x[12],  7, 0x6B901122UL); MD5_FF(d, a, b, c, x[13], 12, 0xFD987193UL);
	MD5_FF(c, d, a, b, x[14], 17, 0xA679438EUL); MD5_FF(b, c, d, a, x[15], 22, 0x49B40821UL);

	MD5_GG(a, b, c, d, x[ 1],  5, 0xF61E2562UL); MD5_GG(d, a, b, c, x[ 6],  9, 0xC040B340UL);
	MD5_GG(c, d, a, b, x[11], 14, 0x265E5A51UL); MD5_GG(b, c, d, a, x[ 0], 20, 0xE9B6C7AAUL);
	MD5_GG(a, b, c, d, x[ 5],  5, 0xD62F105DUL); MD5_GG(d, a, b, c, x[10],  9, 0x02441453UL);
	MD5_GG(c, d, a, b, x[15], 14, 0xD8A1E681UL); MD5_GG(b, c, d, a, x[ 4], 20, 0xE7D3FBC8UL);
	MD5_GG(a, b, c, d, x[ 9],  5, 0x21E1CDE6UL); MD5_GG(d, a, b, c, x[14],  9, 0xC33707D6UL);
	MD5_GG(c, d, a, b, x[ 3], 14, 0xF4D50D87UL); MD5_GG(b, c, d, a, x[ 8], 20, 0x455A14EDUL);
	MD5_GG(a, b, c, d, x[13],  5, 0xA9E3E905UL); MD5_GG(d, a, b, c, x[ 2],  9, 0xFCEFA3F8UL);
	MD5_GG(c, d, a, b, x[ 7], 14, 0x676F02D9UL); MD5_GG(b, c, d, a, x[12], 20, 0x8D2A4C8AUL);

	MD5_HH(a, b, c, d, x[ 5],  4, 0xFFFA3942UL); MD5_HH(d, a, b, c, x[ 8], 11, 0x8771F681UL);
	MD5_HH(c, d, a, b, x[11], 16, 0x6D9D6122UL); MD5_HH(b, c, d, a, x[14], 23, 0xFDE5380CUL);
	MD5_HH(a, b, c, d, x[ 1],  4, 0xA4BEEA44UL); MD5_HH(d, a, b, c, x[ 4], 11, 0x4BDECFA9UL);
	MD5_HH(c, d, a, b, x[ 7], 16, 0xF6BB4B60UL); MD5_HH(b, c, d, a, x[10], 23, 0xBEBFBC70UL);
	MD5_HH(a, b, c, d, x[13],  4, 0x289B7EC6UL); MD5_HH(d, a, b, c, x[ 0], 11, 0xEAA127FAUL);
	MD5_HH(c, d, a, b, x[ 3], 16, 0xD4EF3085UL); MD5_HH(b, c, d, a, x[ 6], 23, 0x04881D05UL);
	MD5_HH(a, b, c, d, x[ 9],  4, 0xD9D4D039UL); MD5_HH(d, a, b, c, x[12], 11, 0xE6DB99E5UL);
	MD5_HH(c, d, a, b, x[15], 16, 0x1FA27CF8UL); MD5_HH(b, c, d, a, x[ 2], 23, 0xC4AC5665UL);

	MD5_II(a, b, c, d, x[ 0],  6, 0xF4292244UL); MD5_II(d, a, b, c, x[ 7], 10, 0x432AFF97UL);
	MD5_II(c, d, a, b, x[14], 15, 0xAB9423A7UL); MD5_II(b, c, d, a, x[ 5], 21, 0xFC93A039UL);
	MD5_II(a, b, c, d, x[12],  6, 0x655B59C3UL); MD5_II(d, a, b, c, x[ 3], 10, 0x8F0CCC92UL);
	MD5_II(c, d, a, b, x[10], 15, 0xFFEFF47DUL); MD5_II(b, c, d, a, x[ 1], 21, 0x85845DD1UL);
	MD5_II(a, b, c, d, x[ 8],  6, 0x6FA87E4FUL); MD5_II(d, a, b, c, x[15], 10, 0xFE2CE6E0UL);
	MD5_II(c, d, a, b, x[ 6], 15, 0xA3014314UL); MD5_II(b, c, d, a, x[13], 21, 0x4E0811A1UL);
	MD5_II(a, b, c, d, x[ 4],  6, 0xF7537E82UL); MD5_II(d, a, b, c, x[11], 10, 0xBD3AF235UL);
	MD5_II(c, d, a, b, x[ 2], 15, 0x2AD7D2BBUL); MD5_II(b, c, d, a, x[ 9], 21, 0xEB86D391UL);

	buf[0] += a;
	buf[1] += b;
	buf[2] += c;
	buf[3] += d;
}

void RSA32API
MD5Init(MD5_CTX *ctx)
{
	ctx->i[0] = 0;
	ctx->i[1] = 0;
	ctx->buf[0] = 0x67452301UL;
	ctx->buf[1] = 0xEFCDAB89UL;
	ctx->buf[2] = 0x98BADCFEUL;
	ctx->buf[3] = 0x10325476UL;
	ctx->FinishFlag = 0;
}

void RSA32API
MD5Update(MD5_CTX *ctx, const unsigned char *input, unsigned int len)
{
	unsigned int idx = (unsigned int)((ctx->i[0] >> 3) & 63U);
	ULONG add = (ULONG)len << 3;

	ctx->i[0] += add;
	if (ctx->i[0] < add)
		ctx->i[1]++;
	ctx->i[1] += (ULONG)len >> 29;

	if (idx && idx + len >= 64) {
		unsigned int take = 64 - idx;
		memcpy(ctx->in + idx, input, take);
		md5_transform(ctx->buf, ctx->in);
		input += take;
		len -= take;
		idx = 0;
	}
	while (len >= 64) {
		md5_transform(ctx->buf, input);
		input += 64;
		len -= 64;
	}
	if (len)
		memcpy(ctx->in + idx, input, len);
}

void RSA32API
MD5Final(MD5_CTX *ctx)
{
	UCHAR bits[8];
	UCHAR pad[64];
	unsigned int idx = (unsigned int)((ctx->i[0] >> 3) & 63U);
	unsigned int pad_len = (idx < 56) ? (56 - idx) : (120 - idx);
	unsigned int i;

	store_le32(bits, ctx->i[0]);
	store_le32(bits + 4, ctx->i[1]);
	memset(pad, 0, sizeof(pad));
	pad[0] = 0x80;
	MD5Update(ctx, pad, pad_len);
	MD5Update(ctx, bits, 8);

	for (i = 0; i < 4; i++)
		store_le32(ctx->digest + i * 4, ctx->buf[i]);
	ctx->FinishFlag = 1;
}

void RSA32API
HMACMD5Init(HMACMD5_CTX *pCtx, unsigned char *pKey, unsigned int cKey)
{
	UCHAR key_block[64];
	UCHAR ipad[64];
	UCHAR opad[64];
	unsigned int i;

	memset(key_block, 0, sizeof(key_block));
	if (cKey > 64) {
		MD5_CTX tmp;
		MD5Init(&tmp);
		MD5Update(&tmp, pKey, cKey);
		MD5Final(&tmp);
		memcpy(key_block, tmp.digest, MD5DIGESTLEN);
	} else if (cKey > 0) {
		memcpy(key_block, pKey, cKey);
	}

	for (i = 0; i < 64; i++) {
		ipad[i] = key_block[i] ^ 0x36;
		opad[i] = key_block[i] ^ 0x5C;
	}

	MD5Init(&pCtx->context_ipad);
	MD5Update(&pCtx->context_ipad, ipad, 64);
	MD5Init(&pCtx->context_opad);
	MD5Update(&pCtx->context_opad, opad, 64);
}

void RSA32API
HMACMD5Update(HMACMD5_CTX *pCtx, unsigned char *pMsg, unsigned int cMsg)
{
	MD5Update(&pCtx->context_ipad, pMsg, cMsg);
}

void RSA32API
HMACMD5Final(HMACMD5_CTX *pCtx, unsigned char Hash[MD5DIGESTLEN])
{
	MD5_CTX outer = pCtx->context_opad;

	MD5Final(&pCtx->context_ipad);
	MD5Update(&outer, pCtx->context_ipad.digest, MD5DIGESTLEN);
	MD5Final(&outer);
	memcpy(Hash, outer.digest, MD5DIGESTLEN);
}

unsigned __cdecl
DES_ECB_LM(
	unsigned Option,
	const char *Key,
	unsigned char *Src,
	unsigned char *Dst
	)
{
	const UCHAR *k = (const UCHAR *)Key;
	UCHAR key8[8];
	DESTable tab;

	if (!k || !Src || !Dst)
		return 1;
	key8[0] = k[0];
	key8[1] = (UCHAR)((k[0] << 7) | (k[1] >> 1));
	key8[2] = (UCHAR)((k[1] << 6) | (k[2] >> 2));
	key8[3] = (UCHAR)((k[2] << 5) | (k[3] >> 3));
	key8[4] = (UCHAR)((k[3] << 4) | (k[4] >> 4));
	key8[5] = (UCHAR)((k[4] << 3) | (k[5] >> 5));
	key8[6] = (UCHAR)((k[5] << 2) | (k[6] >> 6));
	key8[7] = (UCHAR)(k[6] << 1);
	deskey(&tab, key8);
	des(Dst, Src, &tab, (Option == 0) ? DECRYPT : ENCRYPT);
	return 0;
}
