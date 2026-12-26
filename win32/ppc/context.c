#include "basedll.h"
#pragma hdrstop

#define _KXPPC_C_HEADER_
#include "kxppc.h"

/*
 * PowerPC thread, process, and fiber initial context setup for XP SP1 kernel32.
 *
 * For processes and threads, Context->Iar holds the function descriptor address
 * (and Context->Gpr2 stays 0) because LdrInitializeThunk unpacks {entry, toc}
 * before transferring control.
 *
 * For fibers, Context->Iar holds the raw code entry point from BaseFiberStart's
 * descriptor because SwitchToFiber jumps via mtlr/blr inside kernel32's TOC.
 */

VOID
BaseInitializeContext(
	OUT PCONTEXT Context,
	IN PVOID Parameter OPTIONAL,
	IN PVOID InitialPc OPTIONAL,
	IN PVOID InitialSp OPTIONAL,
	IN BASE_CONTEXT_TYPE ContextType
	)
{
	RtlZeroMemory((PVOID)Context, sizeof(CONTEXT));

	Context->Gpr1 = (ULONG)(ULONG_PTR)InitialSp - STK_MIN_FRAME;

	Context->Msr =
		MASK_SPR(MSR_ILE, 1) |
		MASK_SPR(MSR_FP, 1)  |
		MASK_SPR(MSR_FE0, 1) |
		MASK_SPR(MSR_FE1, 1) |
		MASK_SPR(MSR_ME, 1)  |
		MASK_SPR(MSR_IR, 1)  |
		MASK_SPR(MSR_DR, 1)  |
		MASK_SPR(MSR_PR, 1)  |
		MASK_SPR(MSR_LE, 1);

	Context->ContextFlags = CONTEXT_FULL;
	Context->Gpr3 = (ULONG)(ULONG_PTR)InitialPc;

	if (ContextType == BaseContextTypeProcess) {
		Context->Iar = (ULONG)(ULONG_PTR)BaseProcessStart;
	} else {
		if (ContextType == BaseContextTypeThread) {
			Context->Iar = (ULONG)(ULONG_PTR)BaseThreadStart;
		} else {
			Context->Iar = *(ULONG *)BaseFiberStart;
		}
		Context->Gpr4 = (ULONG)(ULONG_PTR)Parameter;
	}
}

VOID
BaseFiberStart(
	VOID
	)
{
	PFIBER Fiber;

	Fiber = GetCurrentFiber();
	BaseThreadStart(
		(LPTHREAD_START_ROUTINE)(ULONG_PTR)Fiber->FiberContext.Gpr3,
		(LPVOID)(ULONG_PTR)Fiber->FiberContext.Gpr4
	);
}
