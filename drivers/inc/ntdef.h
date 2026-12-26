#pragma once
#include_next <ntdef.h>
#if defined(_M_PPC) && !defined(MIDL_PASS)
#undef DECLSPEC_IMPORT
#define DECLSPEC_IMPORT __declspec(dllimport)
#endif
