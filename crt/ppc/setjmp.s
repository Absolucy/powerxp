//
// PowerPC setjmp / _setjmp (switches to _setjmpex if _setjmpexused is set).
//

#include "ksppc.h"

        .globl  _setjmpexused
        .comm   _setjmpexused, 4

        LEAF_ENTRY(setjmp)
        ALTERNATE_ENTRY(_setjmp)

        lwz     r.4, [toc]_setjmpexused(r.toc)
        lwz     r.0, 0(r.4)
        cmpwi   r.0, 0
        mtctr   r.0
        bnectr

        mflr    r.0
        mfcr    r.4

        stfd    f.14, JbFpr14(r.3)
        stfd    f.15, JbFpr15(r.3)
        stfd    f.16, JbFpr16(r.3)
        stfd    f.17, JbFpr17(r.3)
        stfd    f.18, JbFpr18(r.3)
        stfd    f.19, JbFpr19(r.3)
        stfd    f.20, JbFpr20(r.3)
        stfd    f.21, JbFpr21(r.3)
        stfd    f.22, JbFpr22(r.3)
        stfd    f.23, JbFpr23(r.3)
        stfd    f.24, JbFpr24(r.3)
        stfd    f.25, JbFpr25(r.3)
        stfd    f.26, JbFpr26(r.3)
        stfd    f.27, JbFpr27(r.3)
        stfd    f.28, JbFpr28(r.3)
        stfd    f.29, JbFpr29(r.3)
        stfd    f.30, JbFpr30(r.3)
        stfd    f.31, JbFpr31(r.3)

        stw     r.13, JbGpr13(r.3)
        stw     r.14, JbGpr14(r.3)
        stw     r.15, JbGpr15(r.3)
        stw     r.16, JbGpr16(r.3)
        stw     r.17, JbGpr17(r.3)
        stw     r.18, JbGpr18(r.3)
        stw     r.19, JbGpr19(r.3)
        stw     r.20, JbGpr20(r.3)
        stw     r.21, JbGpr21(r.3)
        stw     r.22, JbGpr22(r.3)
        stw     r.23, JbGpr23(r.3)
        stw     r.24, JbGpr24(r.3)
        stw     r.25, JbGpr25(r.3)
        stw     r.26, JbGpr26(r.3)
        stw     r.27, JbGpr27(r.3)
        stw     r.28, JbGpr28(r.3)
        stw     r.29, JbGpr29(r.3)
        stw     r.30, JbGpr30(r.3)
        stw     r.31, JbGpr31(r.3)

        stw     r.0, JbIar(r.3)
        stw     r.4, JbCr(r.3)
        stw     r.sp, JbGpr1(r.3)
        stw     r.toc, JbGpr2(r.3)
        li      r.0, 0
        stw     r.0, JbType(r.3)

        li      r.3, 0
        LEAF_EXIT(setjmp)
