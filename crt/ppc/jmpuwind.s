//
// PowerPC SEH filter/finally trampolines and __jump_unwind.
//

#include "ksppc.h"

        .extern ..RtlUnwind

        .struct 0
CfBackChain:    .space  4
CfSavedR31:     .space  4
CfSavedRtoc:    .space  4
                .space  3*4

//
// LONG
// __C_ExecuteExceptionFilter (
//    PEXCEPTION_POINTERS ExceptionPointers,  // r.3
//    EXCEPTION_FILTER ExceptionFilter,       // r.4
//    ULONG EstablisherFrame                  // r.5
//    )
//
        SPECIAL_ENTRY(__C_ExecuteExceptionFilter)
        stw     r.31, CfSavedR31(r.sp)
        mtctr   r.4
        mflr    r.31
        stw     r.toc, CfSavedRtoc(r.sp)
        PROLOGUE_END(__C_ExecuteExceptionFilter)
        or      r.toc, r.5, r.5
        bctrl
        mtlr    r.31
        lwz     r.31, CfSavedR31(r.sp)
        lwz     r.toc, CfSavedRtoc(r.sp)
        SPECIAL_EXIT(__C_ExecuteExceptionFilter)

//
// VOID
// __C_ExecuteTerminationHandler (
//    BOOLEAN AbnormalTermination,            // r.3
//    TERMINATION_HANDLER TerminationHandler, // r.4
//    ULONG EstablisherFrame                  // r.5
//    )
//
        SPECIAL_ENTRY(__C_ExecuteTerminationHandler)
        stw     r.31, CfSavedR31(r.sp)
        mtctr   r.4
        mflr    r.31
        stw     r.toc, CfSavedRtoc(r.sp)
        PROLOGUE_END(__C_ExecuteTerminationHandler)
        or      r.toc, r.5, r.5
        bctrl
        mtlr    r.31
        lwz     r.31, CfSavedR31(r.sp)
        lwz     r.toc, CfSavedRtoc(r.sp)
        SPECIAL_EXIT(__C_ExecuteTerminationHandler)

//
// VOID
// __jump_unwind (
//    IN PVOID EstablishFrame,                // r.3
//    IN PVOID TargetPc                       // r.4
//    )
//
        NESTED_ENTRY(__jump_unwind, STK_MIN_FRAME+8, 0, 0)
        PROLOGUE_END(__jump_unwind)

        li      r.5, 0
        li      r.6, 0
        bl      ..RtlUnwind
        nop

        NESTED_EXIT(__jump_unwind, STK_MIN_FRAME+8, 0, 0)
