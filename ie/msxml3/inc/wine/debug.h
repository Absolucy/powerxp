#pragma once
#include <stdarg.h>
#include <stdio.h>
#include <windef.h>
#ifndef GUID_DEFINED
#include <guiddef.h>
#endif

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef __WINE_ALLOC_SIZE
#define __WINE_ALLOC_SIZE(x)
#endif
#ifndef __WINE_PRINTF_ATTR
#define __WINE_PRINTF_ATTR(f, a)
#endif

enum __wine_debug_class {
	__WINE_DBCL_FIXME,
	__WINE_DBCL_ERR,
	__WINE_DBCL_WARN,
	__WINE_DBCL_TRACE,
};

struct __wine_debug_channel {
	unsigned char flags;
	char name[15];
};

#define WINE_DEFAULT_DEBUG_CHANNEL(ch) 	static struct __wine_debug_channel __wine_dbch_##ch = { 0, #ch }; 	static struct __wine_debug_channel * const __wine_dbch___default = &__wine_dbch_##ch

#define WINE_DECLARE_DEBUG_CHANNEL(ch) 	static struct __wine_debug_channel __wine_dbch_##ch = { 0, #ch }

#define TRACE_ON(ch) 0
#define WARN_ON(ch) 0
#define FIXME_ON(ch) 0
#define ERR_ON(ch) 0
#define WINE_NO_LOG(...) do { } while (0)
#define TRACE(...) WINE_NO_LOG(__VA_ARGS__)
#define WARN(...) WINE_NO_LOG(__VA_ARGS__)
#define FIXME(...) WINE_NO_LOG(__VA_ARGS__)
#define ERR(...) WINE_NO_LOG(__VA_ARGS__)
#define TRACE_(ch) WINE_NO_LOG
#define WARN_(ch) WINE_NO_LOG
#define FIXME_(ch) WINE_NO_LOG
#define ERR_(ch) WINE_NO_LOG

static inline int __wine_dbg_output(const char *str) { (void)str; return 0; }
static inline int wine_dbg_log(enum __wine_debug_class cls, struct __wine_debug_channel *ch,
	const char *func, const char *fmt, ...)
{ (void)cls; (void)ch; (void)func; (void)fmt; return 0; }
static inline const char *wine_dbg_sprintf(const char *fmt, ...) { (void)fmt; return ""; }
static inline const char *debugstr_w(const WCHAR *s) { (void)s; return ""; }
static inline const char *debugstr_wn(const WCHAR *s, int n) { (void)s; (void)n; return ""; }
static inline const char *debugstr_a(const char *s) { (void)s; return ""; }
static inline const char *debugstr_an(const char *s, int n) { (void)s; (void)n; return ""; }
static inline const char *debugstr_guid(const GUID *id) { (void)id; return ""; }
static inline const char *wine_dbgstr_longlong(ULONGLONG ll) { (void)ll; return ""; }
static inline const char *debugstr_vt(unsigned short vt) { (void)vt; return ""; }
struct tagVARIANT;
static inline const char *debugstr_variant(const struct tagVARIANT *v) { (void)v; return ""; }
