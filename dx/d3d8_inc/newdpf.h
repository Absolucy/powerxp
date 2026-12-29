#ifndef __DEBUGPF_H
#define __DEBUGPF_H

#include <stdarg.h>
#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef DPF_MODNAME
extern char *DPF_MODNAME;
#endif

#define DPF_DECLARE(...)
#define dprintf(...)          ((void)0)
#define DPFINIT(...)          ((void)0)
#define DPFFINI(...)          ((void)0)
#define DPF(...)              ((void)0)
#define DPF_ENTERAPI(...)     ((void)0)
#define DPF_APIRETURNS(...)   ((void)0)
#define DPF_DUMP(...)         ((void)0)
#define DPF_DUMPHEX(...)      ((void)0)
#define DPF_DUMPGUID(...)     ((void)0)
#define DDASSERT(...)         ((void)0)
#define DPF_ERR(...)          ((void)0)
#define DEBUG_BREAK(...)      ((void)0)
#define DPF_MUTEWHEN(...)     ((void)0)
#define DPF_SPEWWHEN(...)     ((void)0)
#define DPF_MUTE(...)         ((void)0)
#define DPF_UNMUTE(...)       ((void)0)
#define DPF_SETTOPICS(...)    ((void)0)
#define DPF_STRUCT(...)       ((void)0)
#define D3D_ERR(...)          ((void)0)
#define D3D_WARN(...)         ((void)0)
#define D3D_INFO(...)         ((void)0)

#define TIMEVAR(t)
#define TIMEZERO(t)
#define TIMESTART(t)
#define TIMESTOP(t)
#define TIMEFMT(t)
#define TIMEOUT(t)

#ifdef __cplusplus
}
#endif

#endif
