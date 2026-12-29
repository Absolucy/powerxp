/* Portable x86-layout EFLOAT (lMant/lExp) math and transform helpers for PPC win32k/gdi32.
 *
 * Keeps DC_ATTR and MATRIX_S byte-for-byte identical to x86 Windows XP so
 * retail x86 gdi32.dll under WOWPPC shares DC_ATTR directly with PPC win32k.sys.
 */

extern "C" {
#define __CPLUSPLUS
#include "engine.h"
};

#include "engine.hxx"
#include "xformobj.hxx"

namespace {

typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;

inline void norm_u64(u64 mag, int exp32, bool neg, EFLOAT *out) {
	if (mag == 0) {
		out->i.lMant = 0;
		out->i.lExp = 0;
		return;
	}
	int hb = 63 - __builtin_clzll(mag);
	u32 m;
	int exp;
	if (hb < 30) {
		int shift = 30 - hb;
		m = (u32)(mag << shift);
		exp = exp32 - shift;
	} else if (hb > 30) {
		int shift = hb - 30;
		u64 rounded = (mag + (1ULL << (shift - 1))) >> shift;
		exp = exp32 + shift;
		if (rounded >= 0x80000000ULL) {
			rounded >>= 1;
			exp++;
		}
		m = (u32)rounded;
	} else {
		m = (u32)mag;
		exp = exp32;
	}
	out->i.lMant = neg ? -(LONG)m : (LONG)m;
	out->i.lExp = exp;
}

inline u64 isqrt64(u64 v) {
	u64 rem = 0;
	u64 root = 0;
	for (int i = 0; i < 32; i++) {
		rem = (rem << 2) | (v >> 62);
		v <<= 2;
		root <<= 1;
		u64 trial = (root << 1) | 1ULL;
		if (rem >= trial) {
			rem -= trial;
			root |= 1ULL;
		}
	}
	return root;
}

inline BOOL eftol_core(LONG lMant, LONG lExp, PLONG pl, LONG bRound) {
	if (lExp < 1) {
		*pl = 0;
		return TRUE;
	}
	if (lExp > 32) {
		return FALSE;
	}
	if (lExp == 32) {
		*pl = lMant;
		return TRUE;
	}
	int shift = 31 - lExp;
	i64 v = ((i64)(lMant >> shift) + (bRound ? 1 : 0)) >> 1;
	*pl = (LONG)v;
	return TRUE;
}

} // namespace

extern "C" {

VOID ltoef_c(LONG l, EFLOAT *pef) {
	bool neg = l < 0;
	u64 mag = neg ? (u64)(-(i64)l) : (u64)l;
	norm_u64(mag, 32, neg, pef);
}

VOID fxtoef_c(FIX fx, EFLOAT *pef) {
	bool neg = fx < 0;
	u64 mag = neg ? (u64)(-(i64)fx) : (u64)fx;
	norm_u64(mag, 28, neg, pef);
}

VOID ftoef_c(FLOATL f, EFLOAT *pef) {
	u32 bits = 0;
	__builtin_memcpy(&bits, &f, 4);
	bool neg = (bits >> 31) != 0;
	int be = (int)((bits >> 23) & 0xFFU);
	u32 frac = bits & 0x7FFFFFU;
	if (be == 0) {
		if (frac == 0) {
			pef->i.lMant = 0;
			pef->i.lExp = 0;
		} else {
			norm_u64(frac, -117, neg, pef);
		}
		return;
	}
	if (be == 255) {
		pef->i.lMant = neg ? (LONG)0x80000001 : 0x7FFFFFFF;
		pef->i.lExp = 128;
		return;
	}
	u32 m = (0x800000U | frac) << 7;
	pef->i.lMant = neg ? -(LONG)m : (LONG)m;
	pef->i.lExp = be - 125;
}

BOOL eftol_c(EFLOAT *pef, PLONG pl, LONG bRound) {
	return eftol_core(pef->i.lMant, pef->i.lExp, pl, bRound);
}

BOOL eftofx_c(EFLOAT *pef, PFIX pfx) {
	return eftol_core(pef->i.lMant, pef->i.lExp + 4, pfx, BOOL_ROUND);
}

LONG eftof_c(EFLOAT *pef) {
	LONG lMant = pef->i.lMant;
	if (lMant == 0) {
		return 0;
	}
	u32 sign = (lMant < 0) ? 0x80000000U : 0U;
	u32 mag = (lMant < 0) ? (u32)(-(i64)lMant) : (u32)lMant;
	int exp = pef->i.lExp;
	if (mag == 0x80000000U) {
		mag >>= 1;
		exp++;
	} else {
		int hb = 31 - __builtin_clz(mag);
		if (hb < 30) {
			int shift = 30 - hb;
			mag <<= shift;
			exp -= shift;
		}
	}
	u32 r = (mag + 0x40U) >> 7;
	if (r >= 0x1000000U) {
		r >>= 1;
		exp++;
	}
	int be = exp + 125;
	if (be <= 0) {
		return 0;
	}
	if (be >= 255) {
		return (LONG)(sign | 0x7F800000U);
	}
	return (LONG)(sign | ((u32)be << 23) | (r & 0x7FFFFFU));
}

EFLOAT *fraction_c(EFLOAT *pOut, EFLOAT *pIn) {
	LONG lMant = pIn->i.lMant;
	LONG lExp = pIn->i.lExp;
	if (lMant == 0 || lExp >= 32) {
		pOut->i.lMant = 0;
		pOut->i.lExp = 0;
		return pOut;
	}
	if (lExp > 0) {
		u32 u = ((u32)lMant << lExp) >> 1;
		norm_u64(u, 1, false, pOut);
		return pOut;
	}
	if (lMant >= 0) {
		*pOut = *pIn;
		return pOut;
	}
	int rshift = -lExp;
	u32 u = (rshift < 31) ? ((u32)(lMant >> rshift) >> 1) : 0x7FFFFFFFU;
	norm_u64(u, 1, false, pOut);
	return pOut;
}

EFLOAT *addff3_c(EFLOAT *pRes, EFLOAT *pA, EFLOAT *pB) {
	EFLOAT a = *pA;
	EFLOAT b = *pB;
	if (a.i.lMant == 0) {
		*pRes = b;
		return pRes;
	}
	if (b.i.lMant == 0) {
		*pRes = a;
		return pRes;
	}
	if (a.i.lExp < b.i.lExp) {
		EFLOAT t = a;
		a = b;
		b = t;
	}
	int diff = a.i.lExp - b.i.lExp;
	if (diff >= 34) {
		*pRes = a;
		return pRes;
	}
	i64 sa = (i64)a.i.lMant << 30;
	i64 sb = ((i64)b.i.lMant << 30) >> diff;
	i64 sum = sa + sb;
	bool neg = sum < 0;
	u64 mag = neg ? (u64)(-sum) : (u64)sum;
	norm_u64(mag, a.i.lExp - 30, neg, pRes);
	return pRes;
}

EFLOAT *subff3_c(EFLOAT *pRes, EFLOAT *pA, EFLOAT *pB) {
	EFLOAT nb = *pB;
	nb.vNegate();
	return addff3_c(pRes, pA, &nb);
}

EFLOAT *mulff3_c(EFLOAT *pRes, const EFLOAT *pA, const EFLOAT *pB) {
	if (pA->i.lMant == 0 || pB->i.lMant == 0) {
		pRes->i.lMant = 0;
		pRes->i.lExp = 0;
		return pRes;
	}
	i64 prod = (i64)pA->i.lMant * (i64)pB->i.lMant;
	bool neg = prod < 0;
	u64 mag = neg ? (u64)(-prod) : (u64)prod;
	norm_u64(mag, pA->i.lExp + pB->i.lExp - 32, neg, pRes);
	return pRes;
}

EFLOAT *divff3_c(EFLOAT *pRes, EFLOAT *pA, EFLOAT *pB) {
	if (pA->i.lMant == 0 || pB->i.lMant == 0) {
		pRes->i.lMant = 0;
		pRes->i.lExp = 0;
		return pRes;
	}
	bool neg = (pA->i.lMant < 0) != (pB->i.lMant < 0);
	u64 na = (pA->i.lMant < 0) ? (u64)(-(i64)pA->i.lMant) : (u64)pA->i.lMant;
	u64 nb = (pB->i.lMant < 0) ? (u64)(-(i64)pB->i.lMant) : (u64)pB->i.lMant;
	int exp = pA->i.lExp - pB->i.lExp;
	if (na >= 0x80000000ULL) {
		na >>= 1;
		exp++;
	}
	if (nb >= 0x80000000ULL) {
		nb >>= 1;
		exp--;
	}
	u64 q = ((na << 32) + (nb >> 1)) / nb;
	norm_u64(q, exp, neg, pRes);
	return pRes;
}

EFLOAT *sqrtf2_c(const EFLOAT *pResConst, const EFLOAT *pA) {
	EFLOAT *pRes = const_cast<EFLOAT *>(pResConst);
	if (pA->i.lMant <= 0) {
		pRes->i.lMant = 0;
		pRes->i.lExp = 0;
		return pRes;
	}
	u64 m = (u64)pA->i.lMant;
	int e = pA->i.lExp;
	u64 v;
	int exp32;
	if ((e & 1) == 0) {
		v = m << 32;
		exp32 = e >> 1;
	} else {
		v = m << 31;
		exp32 = (e + 1) >> 1;
	}
	norm_u64(isqrt64(v), exp32, false, pRes);
	return pRes;
}

VOID vEfToLfx(EFLOAT *pefloat, LARGE_INTEGER *plfx) {
	i64 v = (i64)pefloat->i.lMant;
	int exp = pefloat->i.lExp;
	if (exp > 0) {
		v = (i64)((u64)v << (exp & 63));
	} else if (exp < 0) {
		int r = -exp;
		v = (r < 63) ? (v >> r) : (v < 0 ? -1 : 0);
	}
	plfx->QuadPart = v;
}

/* Used by bmfd on non-x86 targets (CV_TRUNCATE=1, CV_TO_FIX=8). */
BOOL bFToL(FLOAT e, PLONG pl, LONG lType) {
	u32 bits = 0;
	__builtin_memcpy(&bits, &e, 4);
	int be = (int)((bits >> 23) & 0xFFU);
	if (be == 0 && (bits & 0x7FFFFFU) == 0) {
		*pl = 0;
		return TRUE;
	}
	int shift = (be - 127) + 9 + ((lType & 8) ? 4 : 0);
	if (shift > 40) {
		return FALSE;
	}
	u64 q = (u64)(0x800000U | (bits & 0x7FFFFFU));
	if (shift >= 0) {
		q <<= shift;
	} else if (-shift < 64) {
		q >>= -shift;
	} else {
		q = 0;
	}
	if (!(lType & 1)) {
		q += 0x80000000ULL;
	}
	LONG mag = (LONG)(q >> 32);
	*pl = (bits & 0x80000000U) ? -mag : mag;
	return TRUE;
}

LONG lCvt(EFLOAT ef, LONG ll) {
	if (ef.i.lMant == 0 || ll == 0) {
		return 0;
	}
	i64 prod = (i64)ef.i.lMant * (i64)ll;
	int shift = 32 - ef.i.lExp;
	if (shift <= 0) {
		return (LONG)((u64)prod << (-shift));
	}
	if (shift >= 63) {
		return 0;
	}
	return (LONG)(((prod >> (shift - 1)) + 1) >> 1);
}

BOOL bCvtPts(PMATRIX pmx, PPOINTL pSrc, PPOINTL pDest, SIZE_T cPtl) {
	switch (pmx->flAccel & (XFORM_SCALE | XFORM_UNITY | XFORM_FORMAT_LTOFX)) {
	case XFORM_SCALE | XFORM_UNITY | XFORM_FORMAT_LTOFX:
		for (; cPtl > 0; cPtl--, pSrc++, pDest++) {
			pDest->x = LTOFX(pSrc->x) + pmx->fxDx;
			pDest->y = LTOFX(pSrc->y) + pmx->fxDy;
		}
		break;

	case XFORM_SCALE:
	case XFORM_SCALE | XFORM_FORMAT_LTOFX:
		for (; cPtl > 0; cPtl--, pSrc++, pDest++) {
			pDest->x = lCvt(pmx->efM11, pSrc->x) + pmx->fxDx;
			pDest->y = lCvt(pmx->efM22, pSrc->y) + pmx->fxDy;
		}
		break;

	case 0:
	case XFORM_FORMAT_LTOFX:
		for (; cPtl > 0; cPtl--, pSrc++, pDest++) {
			EFLOAT x, y, t1, t2, rx, ry;
			FIX fxX = 0, fxY = 0;
			x = pSrc->x;
			y = pSrc->y;
			t1.eqMul(pmx->efM11, x);
			t2.eqMul(pmx->efM21, y);
			rx.eqAdd(t1, t2);
			t1.eqMul(pmx->efM12, x);
			t2.eqMul(pmx->efM22, y);
			ry.eqAdd(t1, t2);
			rx.bEfToL(fxX);
			ry.bEfToL(fxY);
			pDest->x = fxX + pmx->fxDx;
			pDest->y = fxY + pmx->fxDy;
		}
		break;

	case XFORM_SCALE | XFORM_UNITY:
		for (; cPtl > 0; cPtl--, pSrc++, pDest++) {
			pDest->x = FXTOLROUND(pSrc->x) + pmx->fxDx;
			pDest->y = FXTOLROUND(pSrc->y) + pmx->fxDy;
		}
		break;

	default:
		return FALSE;
	}
	return TRUE;
}

BOOL bCvtPts1(PMATRIX pmx, PPOINTL pptl, SIZE_T cPtl) {
	switch (pmx->flAccel & (XFORM_SCALE | XFORM_UNITY | XFORM_FORMAT_LTOFX)) {
	case XFORM_SCALE | XFORM_FORMAT_LTOFX:
		for (; cPtl > 0; cPtl--, pptl++) {
			LONG lx = lCvt(pmx->efM11, pptl->x);
			LONG ly = lCvt(pmx->efM22, pptl->y);
			pptl->x = FXTOLROUND(lx + pmx->fxDx);
			pptl->y = FXTOLROUND(ly + pmx->fxDy);
		}
		break;

	case XFORM_SCALE | XFORM_UNITY | XFORM_FORMAT_LTOFX: {
		LONG lx = FXTOLROUND(pmx->fxDx);
		LONG ly = FXTOLROUND(pmx->fxDy);
		for (; cPtl > 0; cPtl--, pptl++) {
			pptl->x += lx;
			pptl->y += ly;
		}
		break;
	}

	case XFORM_FORMAT_LTOFX:
		for (; cPtl > 0; cPtl--, pptl++) {
			EFLOAT x, y, t1, t2, rx, ry;
			LONG lx = 0, ly = 0;
			x = pptl->x;
			y = pptl->y;
			t1.eqMul(pmx->efM11, x);
			t2.eqMul(pmx->efM21, y);
			rx.eqAdd(t1, t2);
			t1.eqMul(pmx->efM12, x);
			t2.eqMul(pmx->efM22, y);
			ry.eqAdd(t1, t2);
			rx.bEfToL(lx);
			ry.bEfToL(ly);
			pptl->x = FXTOLROUND(lx + pmx->fxDx);
			pptl->y = FXTOLROUND(ly + pmx->fxDy);
		}
		break;

	case XFORM_SCALE:
		for (; cPtl > 0; cPtl--, pptl++) {
			pptl->x = lCvt(pmx->efM11, LTOFX(pptl->x)) + pmx->fxDx;
			pptl->y = lCvt(pmx->efM22, LTOFX(pptl->y)) + pmx->fxDy;
		}
		break;

	case XFORM_SCALE | XFORM_UNITY:
		for (; cPtl > 0; cPtl--, pptl++) {
			pptl->x += pmx->fxDx;
			pptl->y += pmx->fxDy;
		}
		break;

	case 0:
		for (; cPtl > 0; cPtl--, pptl++) {
			EFLOAT x, y, t1, t2, rx, ry;
			LONG lx = 0, ly = 0;
			x = LTOFX(pptl->x);
			y = LTOFX(pptl->y);
			t1.eqMul(pmx->efM11, x);
			t2.eqMul(pmx->efM21, y);
			rx.eqAdd(t1, t2);
			t1.eqMul(pmx->efM12, x);
			t2.eqMul(pmx->efM22, y);
			ry.eqAdd(t1, t2);
			rx.bEfToL(lx);
			ry.bEfToL(ly);
			pptl->x = lx + pmx->fxDx;
			pptl->y = ly + pmx->fxDy;
		}
		break;

	default:
		return FALSE;
	}
	return TRUE;
}

BOOL bCvtVts(PMATRIX pmx, PVECTORL pSrc, PVECTORL pDest, SIZE_T cPtl) {
	switch (pmx->flAccel & (XFORM_SCALE | XFORM_UNITY)) {
	case XFORM_SCALE:
		for (; cPtl > 0; cPtl--, pSrc++, pDest++) {
			pDest->x = lCvt(pmx->efM11, pSrc->x);
			pDest->y = lCvt(pmx->efM22, pSrc->y);
		}
		break;

	case 0:
	case XFORM_FORMAT_LTOFX:
		for (; cPtl > 0; cPtl--, pSrc++, pDest++) {
			EFLOAT x, y, t1, t2, rx, ry;
			x = pSrc->x;
			y = pSrc->y;
			t1.eqMul(pmx->efM11, x);
			t2.eqMul(pmx->efM21, y);
			rx.eqAdd(t1, t2);
			t1.eqMul(pmx->efM12, x);
			t2.eqMul(pmx->efM22, y);
			ry.eqAdd(t1, t2);
			rx.bEfToL(pDest->x);
			ry.bEfToL(pDest->y);
		}
		break;

	default:
		return FALSE;
	}
	return TRUE;
}

BOOL bCvtVts_FlToFl(MATRIX *pmx, VECTORFL *pvtflSrc, VECTORFL *pvtflDest, SIZE_T cPts) {
	for (; cPts > 0; cPts--, pvtflSrc++, pvtflDest++) {
		EFLOAT t1, t2, rx, ry;
		t1.eqMul(pmx->efM11, pvtflSrc->x);
		t2.eqMul(pmx->efM21, pvtflSrc->y);
		rx.eqAdd(t1, t2);
		t1.eqMul(pmx->efM12, pvtflSrc->x);
		t2.eqMul(pmx->efM22, pvtflSrc->y);
		ry.eqAdd(t1, t2);
		pvtflDest->x = rx;
		pvtflDest->y = ry;
	}
	return TRUE;
}

} // extern "C"
