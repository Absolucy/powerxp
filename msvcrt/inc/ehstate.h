#pragma once

#ifndef _INC_EHSTATE
#define _INC_EHSTATE

#ifndef _CRTBLD
#error ERROR: Use of C runtime library internal header file.
#endif

#if defined(_M_PPC)

extern __ehstate_t GetCurrentState(EHRegistrationNode *, DispatcherContext *, FuncInfo *);
extern __ehstate_t GetUnwindState(EHRegistrationNode *, DispatcherContext *, FuncInfo *);
extern VOID SetState(EHRegistrationNode *, DispatcherContext *, FuncInfo *, __ehstate_t);
extern __ehstate_t _StateFromControlPc(FuncInfo *, DispatcherContext *);

#elif defined(_M_AMD64) || defined(_M_IA64)

extern __ehstate_t GetCurrentState(EHRegistrationNode *, DispatcherContext *, FuncInfo *);
extern __ehstate_t GetUnwindState(EHRegistrationNode *, DispatcherContext *, FuncInfo *);
extern VOID SetState(EHRegistrationNode *, DispatcherContext *, FuncInfo *, __ehstate_t);
extern VOID SetUnwindTryBlock(EHRegistrationNode *, DispatcherContext *, FuncInfo *, INT);
extern INT GetUnwindTryBlock(EHRegistrationNode *, DispatcherContext *, FuncInfo *);
extern __ehstate_t _StateFromControlPc(FuncInfo *, DispatcherContext *);
extern __ehstate_t _StateFromIp(FuncInfo *, DispatcherContext *, __int64);

#elif _M_IX86 >= 300

#define GetCurrentState(pRN, pDC, pFuncInfo) ((pRN)->state)
#define SetState(pRN, pDC, pFuncInfo, newState) ((pRN)->state = newState)

#else
#error "State management unknown for this platform"
#endif

#endif
