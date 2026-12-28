#pragma once
#include <math.h>
#include <float.h>

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif

#ifndef __WINE_ALLOC_SIZE
#define __WINE_ALLOC_SIZE(x)
#endif

#ifndef isnan
#define isnan(x) __builtin_isnan(x)
#endif

#ifndef isinf
#define isinf(x) __builtin_isinf(x)
#endif

#ifndef isfinite
#define isfinite(x) __builtin_isfinite(x)
#endif

#ifndef finite
#define finite(x) __builtin_isfinite(x)
#endif

static inline double jscript_round(double x)
{
	if (!__builtin_isfinite(x))
		return x;
	return x >= 0.0 ? floor(x + 0.5) : ceil(x - 0.5);
}

static inline double jscript_rint(double x)
{
	if (!__builtin_isfinite(x))
		return x;
	double f = floor(x);
	double d = x - f;
	if (d > 0.5)
		return f + 1.0;
	if (d < 0.5)
		return f;
	/* ties to even */
	return fmod(f, 2.0) == 0.0 ? f : f + 1.0;
}

#ifndef round
#define round(x) jscript_round(x)
#endif

#ifndef rint
#define rint(x) jscript_rint(x)
#endif
