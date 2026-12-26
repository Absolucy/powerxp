//
// PowerPC longjmp (supports both unsafe direct restore and SEH-safe RtlUnwind).
//

#include "ksppc.h"

        .extern ..RtlUnwind

        LEAF_ENTRY(longjmp)

        cmpwi   cr.0, r.4, 0
        lwz     r.0, JbType(r.3)
        cmpwi   cr.1, r.0, 0
        bne     cr.0, Lj10
        li      r.4, 1
Lj10:   bne     cr.1, ..L_longjmp_safe

        lfd     f.14, JbFpr14(r.3)
        lfd     f.15, JbFpr15(r.3)
        lfd     f.16, JbFpr16(r.3)
        lfd     f.17, JbFpr17(r.3)
        lfd     f.18, JbFpr18(r.3)
        lfd     f.19, JbFpr19(r.3)
        lfd     f.20, JbFpr20(r.3)
        lfd     f.21, JbFpr21(r.3)
        lfd     f.22, JbFpr22(r.3)
        lfd     f.23, JbFpr23(r.3)
        lfd     f.24, JbFpr24(r.3)
        lfd     f.25, JbFpr25(r.3)
        lfd     f.26, JbFpr26(r.3)
        lfd     f.27, JbFpr27(r.3)
        lfd     f.28, JbFpr28(r.3)
        lfd     f.29, JbFpr29(r.3)
        lfd     f.30, JbFpr30(r.3)
        lfd     f.31, JbFpr31(r.3)

        lwz     r.13, JbGpr13(r.3)
        lwz     r.14, JbGpr14(r.3)
        lwz     r.15, JbGpr15(r.3)
        lwz     r.16, JbGpr16(r.3)
        lwz     r.17, JbGpr17(r.3)
        lwz     r.18, JbGpr18(r.3)
        lwz     r.19, JbGpr19(r.3)
        lwz     r.20, JbGpr20(r.3)
        lwz     r.21, JbGpr21(r.3)
        lwz     r.22, JbGpr22(r.3)
        lwz     r.23, JbGpr23(r.3)
        lwz     r.24, JbGpr24(r.3)
        lwz     r.25, JbGpr25(r.3)
        lwz     r.26, JbGpr26(r.3)
        lwz     r.27, JbGpr27(r.3)
        lwz     r.28, JbGpr28(r.3)
        lwz     r.29, JbGpr29(r.3)
        lwz     r.30, JbGpr30(r.3)
        lwz     r.31, JbGpr31(r.3)

        lwz     r.5, JbIar(r.3)
        lwz     r.6, JbCr(r.3)
        mtlr    r.5
        lwz     r.1, JbGpr1(r.3)
        lwz     r.2, JbGpr2(r.3)
        mtcrf   0xff, r.6
        mr      r.3, r.4
        blr

        DUMMY_EXIT(longjmp)

        NESTED_ENTRY(L_longjmp_safe, STK_MIN_FRAME+8, 0, 0)
        PROLOGUE_END(L_longjmp_safe)

        mr      r.6, r.4
        li      r.5, 0
        lwz     r.4, 4(r.3)
        lwz     r.3, 0(r.3)
        bl      ..RtlUnwind
        nop

        NESTED_EXIT(L_longjmp_safe, STK_MIN_FRAME+8, 0, 0)
