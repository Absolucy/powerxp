//
// PowerPC C++ EH low-level transfer helpers for XP msvcrt.dll.
//

#include "ksppc.h"

//
// PVOID
// _CallSettingFrame(
//     PVOID handler,              // r.3 - raw code address of funclet
//     PULONG pEstablisher,        // r.4 - parent EstablisherFrame (passed in r.2)
//     ULONG NLG_CODE              // r.5
// )
//
        NESTED_ENTRY(_CallSettingFrame, STK_MIN_FRAME+16, 0, 0)
        stw     r.toc, 4(r.sp)
        PROLOGUE_END(_CallSettingFrame)

        mtctr   r.3
        mr      r.toc, r.4
        bctrl
        lwz     r.toc, 4(r.sp)

        NESTED_EXIT(_CallSettingFrame, STK_MIN_FRAME+16, 0, 0)

//
// VOID
// _GetNextInstrOffset(
//     PVOID *ppReturnPoint        // r.3
// )
//
        LEAF_ENTRY(_GetNextInstrOffset)
        mflr    r.0
        stw     r.0, 0(r.3)
        LEAF_EXIT(_GetNextInstrOffset)

//
// VOID
// _GetStackLimits(
//     PULONG pLowLimit,           // r.3
//     PULONG pHighLimit           // r.4
// )
//
        LEAF_ENTRY(_GetStackLimits)
        lwz     r.5, TeStackLimit(r.13)
        lwz     r.6, TeStackBase(r.13)
        stw     r.5, 0(r.3)
        stw     r.6, 0(r.4)
        LEAF_EXIT(_GetStackLimits)
