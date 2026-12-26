/* Compiler-intrinsic fallbacks emitted under -fno-builtin for PPC NT drivers. */

unsigned short _byteswap_ushort(unsigned short x) {
	return __builtin_bswap16(x);
}

unsigned long _byteswap_ulong(unsigned long x) {
	return __builtin_bswap32(x);
}

unsigned long long _byteswap_uint64(unsigned long long x) {
	return __builtin_bswap64(x);
}
