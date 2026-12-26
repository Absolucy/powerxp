/*
 * PowerPC 32-bit compiler runtime helpers for Windows NT kernel CRT:
 *   - 64-bit integer division and remainder (__i64div, __u64div, __i64rem, __u64rem)
 *   - 64-bit integer <-> IEEE-754 float/double conversions
 */

static unsigned long long
udivmod64(unsigned long long n, unsigned long long d, unsigned long long *rem_out)
{
	unsigned long long q;
	unsigned long long r;
	unsigned int shift;

	if (d == 0) {
		if (rem_out) {
			*rem_out = 0;
		}
		return 0;
	}

	if (n < d) {
		if (rem_out) {
			*rem_out = n;
		}
		return 0;
	}

	if ((n >> 32) == 0) {
		unsigned int n32 = (unsigned int)n;
		unsigned int d32 = (unsigned int)d;
		unsigned int q32 = n32 / d32;
		if (rem_out) {
			*rem_out = n32 - q32 * d32;
		}
		return q32;
	}

	shift = (unsigned int)(__builtin_clzll(d) - __builtin_clzll(n));
	d <<= shift;
	q = 0;
	r = n;

	for (;;) {
		q <<= 1;
		if (r >= d) {
			r -= d;
			q |= 1ULL;
		}
		if (shift == 0) {
			break;
		}
		d >>= 1;
		shift--;
	}

	if (rem_out) {
		*rem_out = r;
	}
	return q;
}

unsigned long long
__u64div(unsigned long long n, unsigned long long d)
{
	return udivmod64(n, d, (unsigned long long *)0);
}

unsigned long long
__u64rem(unsigned long long n, unsigned long long d)
{
	unsigned long long r;
	udivmod64(n, d, &r);
	return r;
}

long long
__i64div(long long n, long long d)
{
	int neg = 0;
	unsigned long long un;
	unsigned long long ud;
	unsigned long long uq;

	if (n < 0) {
		un = 0ULL - (unsigned long long)n;
		neg = !neg;
	} else {
		un = (unsigned long long)n;
	}

	if (d < 0) {
		ud = 0ULL - (unsigned long long)d;
		neg = !neg;
	} else {
		ud = (unsigned long long)d;
	}

	uq = udivmod64(un, ud, (unsigned long long *)0);
	return neg ? (long long)(0ULL - uq) : (long long)uq;
}

long long
__i64rem(long long n, long long d)
{
	int neg = 0;
	unsigned long long un;
	unsigned long long ud;
	unsigned long long ur;

	if (n < 0) {
		un = 0ULL - (unsigned long long)n;
		neg = 1;
	} else {
		un = (unsigned long long)n;
	}

	if (d < 0) {
		ud = 0ULL - (unsigned long long)d;
	} else {
		ud = (unsigned long long)d;
	}

	udivmod64(un, ud, &ur);
	return neg ? (long long)(0ULL - ur) : (long long)ur;
}

/*
 * 64-bit integer -> IEEE-754 double/float conversions.
 * Both 32-bit halves are exact in double (53-bit significand), so the sum
 * performs a single IEEE rounding step and is exact to nearest-even.
 */
double
__floatundidf(unsigned long long a)
{
	unsigned int hi = (unsigned int)(a >> 32);
	unsigned int lo = (unsigned int)a;
	return (double)hi * 4294967296.0 + (double)lo;
}

double
__floatdidf(long long a)
{
	int hi = (int)(a >> 32);
	unsigned int lo = (unsigned int)a;
	return (double)hi * 4294967296.0 + (double)lo;
}

float
__floatundisf(unsigned long long a)
{
	if (a >= (1ULL << 53)) {
		int shift = 64 - __builtin_clzll(a) - 53;
		unsigned long long mask = (1ULL << shift) - 1ULL;
		unsigned long long sticky = (a & mask) != 0ULL;
		unsigned long long reduced = (a >> shift) | sticky;
		return (float)(__floatundidf(reduced) * (double)(1ULL << shift));
	}
	return (float)__floatundidf(a);
}

float
__floatdisf(long long a)
{
	if (a < 0) {
		return -__floatundisf(0ULL - (unsigned long long)a);
	}
	return __floatundisf((unsigned long long)a);
}

/*
 * IEEE-754 double/float -> 64-bit integer conversions (truncation toward zero).
 */
unsigned long long
__fixunsdfdi(double a)
{
	union {
		double d;
		unsigned long long u;
	} bits;
	unsigned int sign;
	int exp;
	unsigned long long mant;

	bits.d = a;
	sign = (unsigned int)(bits.u >> 63);
	exp = (int)((bits.u >> 52) & 0x7ffULL) - 1023;
	mant = (bits.u & 0x000fffffffffffffULL) | 0x0010000000000000ULL;

	if (sign || exp < 0) {
		return 0ULL;
	}
	if (exp >= 64) {
		return ~0ULL;
	}
	if (exp >= 52) {
		return mant << (exp - 52);
	}
	return mant >> (52 - exp);
}

long long
__fixdfdi(double a)
{
	union {
		double d;
		unsigned long long u;
	} bits;
	unsigned int sign;
	int exp;
	unsigned long long mant;
	unsigned long long mag;

	bits.d = a;
	sign = (unsigned int)(bits.u >> 63);
	exp = (int)((bits.u >> 52) & 0x7ffULL) - 1023;
	mant = (bits.u & 0x000fffffffffffffULL) | 0x0010000000000000ULL;

	if (exp < 0) {
		return 0LL;
	}
	if (exp >= 63) {
		return sign ? (long long)0x8000000000000000ULL : (long long)0x7fffffffffffffffULL;
	}
	if (exp >= 52) {
		mag = mant << (exp - 52);
	} else {
		mag = mant >> (52 - exp);
	}
	return sign ? (long long)(0ULL - mag) : (long long)mag;
}

unsigned long long
__fixunssfdi(float a)
{
	return __fixunsdfdi((double)a);
}

long long
__fixsfdi(float a)
{
	return __fixdfdi((double)a);
}

/* MSVC PowerPC helper aliases */
double
__u64tod(unsigned long long a)
{
	return __floatundidf(a);
}

double
__i64tod(long long a)
{
	return __floatdidf(a);
}

long long
__dtoi64(double a)
{
	return __fixdfdi(a);
}

unsigned long long
__dtou64(double a)
{
	return __fixunsdfdi(a);
}
