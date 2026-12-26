/*
 * PowerPC C++ EH IP-to-state lookup and unwind state tracking for XP msvcrt.dll.
 */

extern "C" {
#include <windows.h>
}
#include <mtdll.h>
#include <ehassert.h>
#include <ehdata.h>
#include <trnsctrl.h>
#include <ehstate.h>
#include <eh.h>
#include <ehhooks.h>

#ifdef _MT
#define pFrameInfoChain (*((FRAMEINFO **)&(_getptd()->_pFrameInfoChain)))
#else
extern FRAMEINFO *pFrameInfoChain;
#endif

__ehstate_t
_StateFromControlPc(
	FuncInfo *pFuncInfo,
	DispatcherContext *pDC
)
{
	unsigned int index;
	unsigned int nIPMapEntry;

	DASSERT(pFuncInfo != NULL);
	nIPMapEntry = FUNC_NIPMAPENT(*pFuncInfo);
	if (nIPMapEntry == 0 || FUNC_IPMAP(*pFuncInfo) == NULL) {
		return EH_EMPTY_STATE;
	}

	for (index = 0; index < nIPMapEntry; index++) {
		IptoStateMapEntry *pEntry = FUNC_PIPTOSTATE(*pFuncInfo, index);
		if (pDC->ControlPc < pEntry->Ip) {
			break;
		}
	}

	if (index == 0) {
		return EH_EMPTY_STATE;
	}

	return FUNC_IPTOSTATE(*pFuncInfo, index - 1).State;
}

static FRAMEINFO *
FindMatchingFrameInfo(
	EHRegistrationNode *pFrame,
	DispatcherContext *pDC
)
{
	FRAMEINFO *pInfo;

	if (pDC == NULL) {
		return NULL;
	}

	for (pInfo = pFrameInfoChain; pInfo != NULL; pInfo = pInfo->pNext) {
		if (pInfo->pEstablisherFrame == (PULONG)pFrame &&
		    pInfo->pFunctionEntry == pDC->FunctionEntry) {
			return pInfo;
		}
	}

	return NULL;
}

__ehstate_t
GetCurrentState(
	EHRegistrationNode *pFrame,
	DispatcherContext *pDC,
	FuncInfo *pFuncInfo
)
{
	FRAMEINFO *pInfo = FindMatchingFrameInfo(pFrame, pDC);
	if (pInfo != NULL) {
		return pInfo->state;
	}
	return _StateFromControlPc(pFuncInfo, pDC);
}

__ehstate_t
GetUnwindState(
	EHRegistrationNode *pFrame,
	DispatcherContext *pDC,
	FuncInfo *pFuncInfo
)
{
	FRAMEINFO *pInfo = FindMatchingFrameInfo(pFrame, pDC);
	if (pInfo != NULL) {
		return pInfo->state;
	}
	return _StateFromControlPc(pFuncInfo, pDC);
}

VOID
SetState(
	EHRegistrationNode *pRN,
	DispatcherContext *pDC,
	FuncInfo *pFuncInfo,
	__ehstate_t newState
)
{
	FRAMEINFO *pInfo = FindMatchingFrameInfo(pRN, pDC);
	(void)pFuncInfo;
	if (pInfo != NULL) {
		pInfo->state = newState;
	}
}
