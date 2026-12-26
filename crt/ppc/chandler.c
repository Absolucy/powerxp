/*
 * PowerPC structured exception handling C-specific handler (__C_specific_handler).
 */

#include "nt.h"

LONG
__C_ExecuteExceptionFilter(
	PEXCEPTION_POINTERS ExceptionPointers,
	EXCEPTION_FILTER ExceptionFilter,
	ULONG EstablisherFrame
);

VOID
__C_ExecuteTerminationHandler(
	BOOLEAN AbnormalTermination,
	TERMINATION_HANDLER TerminationHandler,
	ULONG EstablisherFrame
);

EXCEPTION_DISPOSITION
__C_specific_handler(
	IN PEXCEPTION_RECORD ExceptionRecord,
	IN PVOID EstablisherFrame,
	IN OUT PCONTEXT ContextRecord,
	IN OUT PDISPATCHER_CONTEXT DispatcherContext
)
{
	ULONG ControlPc;
	EXCEPTION_FILTER ExceptionFilter;
	EXCEPTION_POINTERS ExceptionPointers;
	PRUNTIME_FUNCTION FunctionEntry;
	ULONG Index;
	PSCOPE_TABLE ScopeTable;
	ULONG TargetPc;
	TERMINATION_HANDLER TerminationHandler;
	LONG Value;

	ControlPc = DispatcherContext->ControlPc;
	FunctionEntry = DispatcherContext->FunctionEntry;
	ScopeTable = (PSCOPE_TABLE)(FunctionEntry->HandlerData);

	if (IS_DISPATCHING(ExceptionRecord->ExceptionFlags)) {
		ExceptionPointers.ExceptionRecord = ExceptionRecord;
		ExceptionPointers.ContextRecord = ContextRecord;

		for (Index = 0; Index < ScopeTable->Count; Index += 1) {
			if ((ControlPc >= ScopeTable->ScopeRecord[Index].BeginAddress) &&
			    (ControlPc < ScopeTable->ScopeRecord[Index].EndAddress) &&
			    (ScopeTable->ScopeRecord[Index].JumpTarget != 0)) {
				ExceptionFilter =
					(EXCEPTION_FILTER)ScopeTable->ScopeRecord[Index].HandlerAddress;
				Value = __C_ExecuteExceptionFilter(
					&ExceptionPointers,
					ExceptionFilter,
					(ULONG)EstablisherFrame
				);

				if (Value < 0) {
					return ExceptionContinueExecution;
				} else if (Value > 0) {
					RtlUnwind(
						EstablisherFrame,
						(PVOID)ScopeTable->ScopeRecord[Index].JumpTarget,
						ExceptionRecord,
						(PVOID)ExceptionRecord->ExceptionCode
					);
				}
			}
		}
	} else {
		TargetPc = ContextRecord->Iar;

		for (Index = 0; Index < ScopeTable->Count; Index += 1) {
			if ((ControlPc >= ScopeTable->ScopeRecord[Index].BeginAddress) &&
			    (ControlPc < ScopeTable->ScopeRecord[Index].EndAddress)) {
				if ((TargetPc >= ScopeTable->ScopeRecord[Index].BeginAddress) &&
				    (TargetPc <= ScopeTable->ScopeRecord[Index].EndAddress)) {
					break;
				}

				if (ScopeTable->ScopeRecord[Index].JumpTarget != 0) {
					if (TargetPc == ScopeTable->ScopeRecord[Index].JumpTarget) {
						break;
					}
				} else {
					DispatcherContext->ControlPc =
						ScopeTable->ScopeRecord[Index].EndAddress + 4;
					TerminationHandler =
						(TERMINATION_HANDLER)ScopeTable->ScopeRecord[Index].HandlerAddress;
					__C_ExecuteTerminationHandler(
						TRUE,
						TerminationHandler,
						(ULONG)EstablisherFrame
					);
				}
			}
		}
	}

	return ExceptionContinueSearch;
}
