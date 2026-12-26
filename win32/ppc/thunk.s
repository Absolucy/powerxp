#include "ksppc.h"

        .globl  ..BaseFreeStackAndTerminate

// VOID
// BaseSwitchStackThenTerminate(
//     IN PVOID StackLimit,    // r.3
//     IN PVOID NewStack,      // r.4
//     IN DWORD ExitCode       // r.5
//     )

        LEAF_ENTRY(BaseSwitchStackThenTerminate)

        mr      r.sp, r.4
        mr      r.4, r.5
        b       ..BaseFreeStackAndTerminate

        LEAF_EXIT(BaseSwitchStackThenTerminate)

// VOID
// SwitchToFiber(
//     IN PFIBER NewFiber      // r.3
//     )
//
// Saves nonvolatile GPRs/FPRs, SP, LR, stack limit, ExceptionList, and
// Wx86Tib/TeVdm for the current fiber (TEB in r.13), restores the new
// fiber's state, updates TeFiberData, and returns to the new fiber's IAR.

        LEAF_ENTRY(SwitchToFiber)

        lwz     r.4, TeFiberData(r.13)
        lwz     r.5, TeStackLimit(r.13)
        mflr    r.0

        stw     r.5, FbStackLimit(r.4)

        lwz     r.6, 0(r.13)
        lwz     r.7, TeVdm(r.13)
        stw     r.6, FbExceptionList(r.4)
        stw     r.7, FbWx86Tib(r.4)

        stw     r.14, CxGpr14+FbFiberContext(r.4)
        stw     r.15, CxGpr15+FbFiberContext(r.4)
        stw     r.16, CxGpr16+FbFiberContext(r.4)
        stw     r.17, CxGpr17+FbFiberContext(r.4)
        stw     r.18, CxGpr18+FbFiberContext(r.4)
        stw     r.19, CxGpr19+FbFiberContext(r.4)
        stw     r.20, CxGpr20+FbFiberContext(r.4)
        stw     r.21, CxGpr21+FbFiberContext(r.4)
        stw     r.22, CxGpr22+FbFiberContext(r.4)
        stw     r.23, CxGpr23+FbFiberContext(r.4)
        stw     r.24, CxGpr24+FbFiberContext(r.4)
        stw     r.25, CxGpr25+FbFiberContext(r.4)
        stw     r.26, CxGpr26+FbFiberContext(r.4)
        stw     r.27, CxGpr27+FbFiberContext(r.4)
        stw     r.28, CxGpr28+FbFiberContext(r.4)
        stw     r.29, CxGpr29+FbFiberContext(r.4)
        stw     r.30, CxGpr30+FbFiberContext(r.4)
        stw     r.31, CxGpr31+FbFiberContext(r.4)

        stfd    f.14, CxFpr14+FbFiberContext(r.4)
        stfd    f.15, CxFpr15+FbFiberContext(r.4)
        stfd    f.16, CxFpr16+FbFiberContext(r.4)
        stfd    f.17, CxFpr17+FbFiberContext(r.4)
        stfd    f.18, CxFpr18+FbFiberContext(r.4)
        stfd    f.19, CxFpr19+FbFiberContext(r.4)
        stfd    f.20, CxFpr20+FbFiberContext(r.4)
        stfd    f.21, CxFpr21+FbFiberContext(r.4)
        stfd    f.22, CxFpr22+FbFiberContext(r.4)
        stfd    f.23, CxFpr23+FbFiberContext(r.4)
        stfd    f.24, CxFpr24+FbFiberContext(r.4)
        stfd    f.25, CxFpr25+FbFiberContext(r.4)
        stfd    f.26, CxFpr26+FbFiberContext(r.4)
        stfd    f.27, CxFpr27+FbFiberContext(r.4)
        stfd    f.28, CxFpr28+FbFiberContext(r.4)
        stfd    f.29, CxFpr29+FbFiberContext(r.4)
        stfd    f.30, CxFpr30+FbFiberContext(r.4)
        stfd    f.31, CxFpr31+FbFiberContext(r.4)

        stw     r.1, CxGpr1+FbFiberContext(r.4)
        stw     r.0, CxIar+FbFiberContext(r.4)

        lwz     r.5, FbStackBase(r.3)
        lwz     r.6, FbStackLimit(r.3)
        lwz     r.7, FbDeallocationStack(r.3)
        lwz     r.8, FbExceptionList(r.3)
        lwz     r.9, FbWx86Tib(r.3)
        lwz     r.0, CxIar+FbFiberContext(r.3)

        stw     r.5, TeStackBase(r.13)
        stw     r.6, TeStackLimit(r.13)
        stw     r.7, TeDeallocationStack(r.13)
        stw     r.8, 0(r.13)
        stw     r.9, TeVdm(r.13)

        lwz     r.14, CxGpr14+FbFiberContext(r.3)
        lwz     r.15, CxGpr15+FbFiberContext(r.3)
        lwz     r.16, CxGpr16+FbFiberContext(r.3)
        lwz     r.17, CxGpr17+FbFiberContext(r.3)
        lwz     r.18, CxGpr18+FbFiberContext(r.3)
        lwz     r.19, CxGpr19+FbFiberContext(r.3)
        lwz     r.20, CxGpr20+FbFiberContext(r.3)
        lwz     r.21, CxGpr21+FbFiberContext(r.3)
        lwz     r.22, CxGpr22+FbFiberContext(r.3)
        lwz     r.23, CxGpr23+FbFiberContext(r.3)
        lwz     r.24, CxGpr24+FbFiberContext(r.3)
        lwz     r.25, CxGpr25+FbFiberContext(r.3)
        lwz     r.26, CxGpr26+FbFiberContext(r.3)
        lwz     r.27, CxGpr27+FbFiberContext(r.3)
        lwz     r.28, CxGpr28+FbFiberContext(r.3)
        lwz     r.29, CxGpr29+FbFiberContext(r.3)
        lwz     r.30, CxGpr30+FbFiberContext(r.3)
        lwz     r.31, CxGpr31+FbFiberContext(r.3)

        lfd     f.14, CxFpr14+FbFiberContext(r.3)
        lfd     f.15, CxFpr15+FbFiberContext(r.3)
        lfd     f.16, CxFpr16+FbFiberContext(r.3)
        lfd     f.17, CxFpr17+FbFiberContext(r.3)
        lfd     f.18, CxFpr18+FbFiberContext(r.3)
        lfd     f.19, CxFpr19+FbFiberContext(r.3)
        lfd     f.20, CxFpr20+FbFiberContext(r.3)
        lfd     f.21, CxFpr21+FbFiberContext(r.3)
        lfd     f.22, CxFpr22+FbFiberContext(r.3)
        lfd     f.23, CxFpr23+FbFiberContext(r.3)
        lfd     f.24, CxFpr24+FbFiberContext(r.3)
        lfd     f.25, CxFpr25+FbFiberContext(r.3)
        lfd     f.26, CxFpr26+FbFiberContext(r.3)
        lfd     f.27, CxFpr27+FbFiberContext(r.3)
        lfd     f.28, CxFpr28+FbFiberContext(r.3)
        lfd     f.29, CxFpr29+FbFiberContext(r.3)
        lfd     f.30, CxFpr30+FbFiberContext(r.3)
        lfd     f.31, CxFpr31+FbFiberContext(r.3)

        lwz     r.1, CxGpr1+FbFiberContext(r.3)
        mtlr    r.0
        stw     r.3, TeFiberData(r.13)

        LEAF_EXIT(SwitchToFiber)
