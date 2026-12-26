//
// PowerPC runtime stack probing (_RtlCheckStack, _RtlCheckStack.12, _chkstk).
//

#include <ksppc.h>

        .text
        .align 5

        LEAF_ENTRY(_RtlCheckStack)
        ALTERNATE_ENTRY(_chkstk)
        ALTERNATE_ENTRY(__chkstk)

        neg     r.12, r.3

        ALTERNATE_ENTRY(_RtlCheckStack.12)

        cmpwi   r.sp, 0
        subi    r.0, r.12, (PAGE_SIZE - 1)
        add     r.0, r.0, r.sp
        bge+    UsrMode

        KIPCR(r.11)
        lwz     r.11, PcInitialStack(r.11)
        subi    r.11, r.11, KERNEL_STACK_SIZE
        b       CommonCode

UsrMode:
        lwz     r.11, TeStackLimit(r.13)

CommonCode:
        sub     r.0, r.11, r.0
        srawi.  r.0, r.0, PAGE_SHIFT
        blelr

        mtctr   r.0

PageLoop:
        lwzu    r.0, -PAGE_SIZE(r.11)
        bdnz    PageLoop

        LEAF_EXIT(_RtlCheckStack)
