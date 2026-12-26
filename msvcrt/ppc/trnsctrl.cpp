/*
 * PowerPC C++ EH transfer-of-control and frame management for XP msvcrt.dll.
 *
 * Matches the NT PowerPC ABI and Clang powerpcle-pc-windows-msvc codegen:
 * - Parent EH frames save module TOC r2 at EstablisherFrame + 8 (outside stack).
 * - Catch funclets save parent EstablisherFrame in r2 at EstablisherFrame + 8
 *   (inside the thread stack limits), allowing _GetEstablisherFrame to walk back
 *   to the root parent frame and compute catch nesting depth.
 * - FuncInfo and subtables use 32-bit absolute virtual addresses (magic 0x19930520).
 */

extern "C" {
#include <windows.h>
}
#include <winnt.h>
#include <mtdll.h>
#include <ehassert.h>
#include <ehdata.h>
#include <trnsctrl.h>
#include <ehstate.h>
#include <eh.h>
#include <ehhooks.h>

#ifdef _MT
#define pFrameInfoChain (*((FRAMEINFO **)&(_getptd()->_pFrameInfoChain)))
#define pUnwindContext  (*((CONTEXT **)&(_getptd()->_pUnwindContext)))
#else
FRAMEINFO *pFrameInfoChain = NULL;
static CONTEXT *pUnwindContext = NULL;
#endif

extern "C" void _GetNextInstrOffset(PVOID *);
extern "C" void __FrameUnwindToState(EHRegistrationNode *, DispatcherContext *, FuncInfo *, __ehstate_t);
extern "C" VOID RtlCaptureContext(PCONTEXT ContextRecord);
extern "C" LONG __stdcall NtContinue(PCONTEXT ContextRecord, BOOLEAN TestAlert);

extern "C" EXCEPTION_DISPOSITION __cdecl __InternalCxxFrameHandler(
	EHExceptionRecord *pExcept,
	EHRegistrationNode *pRN,
	CONTEXT *pContext,
	DispatcherContext *pDC,
	FuncInfo *pFuncInfo,
	int CatchDepth,
	EHRegistrationNode *pMarkerRN,
	BOOLEAN recursive
);

extern "C" VOID
_SaveUnwindContext(CONTEXT *pContext)
{
	pUnwindContext = pContext;
}

extern "C" CONTEXT *
_GetUnwindContext(VOID)
{
	return pUnwindContext;
}

/*
 * Walk catch funclet TOC slots back to the root parent EstablisherFrame.
 * A catch funclet saves the parent's EstablisherFrame at pEF[TOC_LINK] (offset +8),
 * which lies inside the thread stack; a parent frame saves its module TOC there.
 */
EHRegistrationNode *
_GetEstablisherFrame(
	DispatcherContext *pDC,
	int *pCatchDepth
)
{
	ULONG LowLimit = 0;
	ULONG HighLimit = 0;
	PULONG pEF = (PULONG)pDC->EstablisherFrame;
	int depth = 0;

	_GetStackLimits(&LowLimit, &HighLimit);

	while (pEF != NULL) {
		ULONG link = pEF[TOC_LINK] & ~1UL;
		if (link >= LowLimit && link < HighLimit && link > (ULONG)pEF) {
			pEF = (PULONG)link;
			depth++;
		} else {
			break;
		}
	}

	if (pCatchDepth != NULL) {
		*pCatchDepth = depth;
	}
	return (EHRegistrationNode *)pEF;
}

static TryBlockMapEntry *
FindEnclosingCatchTryBlock(
	FuncInfo *pFuncInfo,
	__ehstate_t curState
)
{
	unsigned num_of_try_blocks = FUNC_NTRYBLOCKS(*pFuncInfo);
	for (unsigned index = 0; index < num_of_try_blocks; index++) {
		TryBlockMapEntry *pEntry = FUNC_PTRYBLOCK(*pFuncInfo, index);
		if (curState > TBME_HIGH(*pEntry) && curState <= TBME_CATCHHIGH(*pEntry)) {
			return pEntry;
		}
	}
	return NULL;
}

/*
 * Drop any FrameInfo records whose stack storage lies strictly below
 * targetSp (dead stack frames that have been or are being unwound away).
 * pFrameInfoChain is strictly ascending in stack address from head to tail.
 */
static VOID
PruneFrameInfoBelow(
	ULONG_PTR targetSp
)
{
	while (pFrameInfoChain != NULL &&
	       (ULONG_PTR)pFrameInfoChain < targetSp) {
		pFrameInfoChain = pFrameInfoChain->pNext;
	}
}

VOID
__FrameUnwindToEmptyState(
	EHRegistrationNode *pRN,
	DispatcherContext *pDC,
	FuncInfo *pFuncInfo
)
{
	int catchDepth = 0;
	EHRegistrationNode *pEstablisher = _GetEstablisherFrame(pDC, &catchDepth);
	__ehstate_t curState = _StateFromControlPc(pFuncInfo, pDC);
	TryBlockMapEntry *pEntry = FindEnclosingCatchTryBlock(pFuncInfo, curState);

	if (catchDepth > 0 && pEntry != NULL) {
		/*
		 * Unwinding a catch funclet: only destroy objects constructed inside
		 * the catch block itself (stop at the try's outer state so parent's
		 * unwind pass handles outer objects once).
		 */
		__ehstate_t targetState = (FUNC_UNWIND(*pFuncInfo, TBME_LOW(*pEntry))).toState;
		__FrameUnwindToState(pEstablisher, pDC, pFuncInfo, targetState);
	} else {
		__FrameUnwindToState(pEstablisher, pDC, pFuncInfo, EH_EMPTY_STATE);
		/* Parent frame is completely unwound; drop any FrameInfo records below it. */
		PruneFrameInfoBelow((ULONG_PTR)pEstablisher);
	}
}

BOOL
_UnwindNestedCatch(
	EHRegistrationNode *pRN,
	DispatcherContext *pDC
)
{
	(void)pRN;
	(void)pDC;
	return FALSE;
}

FRAMEINFO *
_CreateFrameInfo(
	FRAMEINFO *pFrameInfo,
	DispatcherContext *pDC,
	PULONG pEstablisherFrame,
	CONTEXT *pExitCtx,
	__ehstate_t state
)
{
	pFrameInfo->pEstablisherFrame = pEstablisherFrame;
	pFrameInfo->ControlPc = pDC->ControlPc;
	pFrameInfo->pFunctionEntry = pDC->FunctionEntry;
	pFrameInfo->pExitContext = pExitCtx;
	pFrameInfo->state = state;
	PruneFrameInfoBelow((ULONG_PTR)pFrameInfo + 1);
	pFrameInfo->pNext = pFrameInfoChain;
	pFrameInfoChain = pFrameInfo;
	return pFrameInfo;
}

FRAMEINFO *
_FindFrameInfo(
	ULONG ControlPc,
	FRAMEINFO *pFrameInfo
)
{
	PRUNTIME_FUNCTION pTargetEntry = RtlLookupFunctionEntry(ControlPc);
	for (; pFrameInfo != NULL; pFrameInfo = pFrameInfo->pNext) {
		if (pTargetEntry == pFrameInfo->pFunctionEntry &&
		    ControlPc > pFrameInfo->pFunctionEntry->BeginAddress &&
		    ControlPc <= pFrameInfo->pFunctionEntry->EndAddress) {
			return pFrameInfo;
		}
	}
	return NULL;
}

CONTEXT *
_FindAndUnlinkFrame(
	PVOID pContinuation,
	FRAMEINFO *pFrameInfo
)
{
	if (pContinuation == NULL) {
		/* Rethrow: unlink this frame info from the chain. */
		if (pFrameInfoChain == pFrameInfo) {
			pFrameInfoChain = pFrameInfo->pNext;
		} else {
			for (FRAMEINFO *cur = pFrameInfoChain; cur != NULL; cur = cur->pNext) {
				if (cur->pNext == pFrameInfo) {
					cur->pNext = pFrameInfo->pNext;
					break;
				}
			}
		}
		return NULL;
	}

	ULONG targetPc = (ULONG)(ULONG_PTR)pContinuation;
	PRUNTIME_FUNCTION pContRfe = RtlLookupFunctionEntry(targetPc);

	for (FRAMEINFO *cur = pFrameInfo; cur != NULL; cur = cur->pNext) {
		if (pContRfe == cur->pFunctionEntry &&
		    targetPc >= cur->pFunctionEntry->BeginAddress &&
		    targetPc <= cur->pFunctionEntry->EndAddress) {
			CONTEXT *pCtx = cur->pExitContext;
			pFrameInfoChain = cur->pNext;
			if (pCtx != NULL) {
				PruneFrameInfoBelow((ULONG_PTR)pCtx->Gpr1);
			}
			return pCtx;
		}
	}

	/*
	 * Continuation inside a catch funclet trampoline: its .pdata may belong
	 * to the catch funclet while sharing the parent's FuncInfo. Match by
	 * FuncInfo pointer as fallback.
	 */
	if (pContRfe != NULL) {
		for (FRAMEINFO *cur = pFrameInfo; cur != NULL; cur = cur->pNext) {
			if (cur->pFunctionEntry != NULL &&
			    cur->pFunctionEntry->HandlerData == pContRfe->HandlerData) {
				CONTEXT *pCtx = cur->pExitContext;
				pFrameInfoChain = cur->pNext;
				if (pCtx != NULL) {
					PruneFrameInfoBelow((ULONG_PTR)pCtx->Gpr1);
				}
				return pCtx;
			}
		}
	}

	if (pFrameInfo != NULL) {
		CONTEXT *pCtx = pFrameInfo->pExitContext;
		pFrameInfoChain = pFrameInfo->pNext;
		if (pCtx != NULL) {
			PruneFrameInfoBelow((ULONG_PTR)pCtx->Gpr1);
		}
		return pCtx;
	}
	return NULL;
}

extern "C" VOID
_JumpToContinuation(
	ULONG TargetAddress,
	CONTEXT *pContext
)
{
	pContext->Iar = TargetAddress;
	NtContinue(pContext, FALSE);
}

extern "C" _CRTIMP EXCEPTION_DISPOSITION
__CxxFrameHandler(
	EHExceptionRecord *pExcept,
	PVOID EstablisherFrame,
	CONTEXT *pContext,
	DispatcherContext *pDC
)
{
	FuncInfo *pFuncInfo = (FuncInfo *)(pDC->FunctionEntry->HandlerData);
	int catchDepth = 0;

	_GetEstablisherFrame(pDC, &catchDepth);
	return __InternalCxxFrameHandler(
		pExcept,
		(EHRegistrationNode *)EstablisherFrame,
		pContext,
		pDC,
		pFuncInfo,
		catchDepth,
		NULL,
		FALSE
	);
}

BOOL
_CallSETranslator(
	EHExceptionRecord *pExcept,
	EHRegistrationNode *pRN,
	CONTEXT *pContext,
	DispatcherContext *pDC,
	FuncInfo *pFuncInfo,
	ULONG CatchDepth,
	EHRegistrationNode *pMarkerRN
)
{
	(void)pRN;
	(void)pDC;
	(void)pFuncInfo;
	(void)CatchDepth;
	(void)pMarkerRN;

	_EXCEPTION_POINTERS excptr = { (PEXCEPTION_RECORD)pExcept, pContext };
	__pSETranslator(PER_CODE(pExcept), &excptr);
	return FALSE;
}

TryBlockMapEntry *
_GetRangeOfTrysToCheck(
	FuncInfo *pFuncInfo,
	int CatchDepth,
	__ehstate_t curState,
	unsigned *pStart,
	unsigned *pEnd
)
{
	TryBlockMapEntry *pEntry;
	unsigned num_of_try_blocks = FUNC_NTRYBLOCKS(*pFuncInfo);

	(void)CatchDepth;
	DASSERT(num_of_try_blocks > 0);

	for (unsigned index = 0; index < num_of_try_blocks; index++) {
		pEntry = FUNC_PTRYBLOCK(*pFuncInfo, index);
		if (curState >= TBME_LOW(*pEntry) && curState <= TBME_HIGH(*pEntry)) {
			*pStart = index;
			*pEnd = num_of_try_blocks;
			return pEntry;
		}
	}

	*pStart = 0;
	*pEnd = 0;
	return NULL;
}

extern "C" void
_UnwindNestedFrames(
	EHRegistrationNode *pFrame,
	EHExceptionRecord *pExcept,
	CONTEXT *pContext
)
{
	CONTEXT LocalContext;
	volatile int Unwound = FALSE;
	PVOID pReturnPoint = NULL;

	(void)pContext;
	RtlCaptureContext(&LocalContext);
	/* RtlCaptureContext runs in ntdll.dll and captures ntdll's r2; restore msvcrt's r2. */
	__asm__ volatile("mr %0, 2" : "=r"(LocalContext.Gpr2));
	_GetNextInstrOffset(&pReturnPoint);
	if (Unwound) {
		goto LAB_UNWOUND;
	}

	LocalContext.Iar = (ULONG)(ULONG_PTR)pReturnPoint;
	pUnwindContext = &LocalContext;
	Unwound = TRUE;
	RtlUnwind((PVOID)pFrame, pReturnPoint, (PEXCEPTION_RECORD)pExcept, NULL);

LAB_UNWOUND:
	PruneFrameInfoBelow((ULONG_PTR)pFrame);
	PER_FLAGS(pExcept) &= ~EXCEPTION_UNWINDING;
	pUnwindContext = NULL;
}
