//
// PowerPC SEH-safe _setjmpex for user-mode msvcrt.dll.
// Restores msvcrt.dll's TOC (r2) after every cross-DLL call to ntdll.dll.
//

#include "ksppc.h"

        .extern ..RtlLookupFunctionEntry
        .extern ..RtlVirtualUnwind

        .globl  _setjmpexused
        .data
_setjmpexused:
        .long   .._setjmpex

        .struct 0
SjBackChain:    .space  4
                .space  5*4
                .space  8*4
                .align  3
SjCtxt:         .space  ContextFrameLength
SjFl:           .space  4
                .align  3
SjReturnAddr:   .space  4
                .space  4
SetjmpFrameLength:

        NESTED_ENTRY(_setjmpex, SetjmpFrameLength, 1, 0)
        PROLOGUE_END(_setjmpex)

        stw     r.13, CxGpr13 + SjCtxt(r.sp)
        stw     r.14, CxGpr14 + SjCtxt(r.sp)
        stw     r.15, CxGpr15 + SjCtxt(r.sp)
        stw     r.16, CxGpr16 + SjCtxt(r.sp)
        stw     r.17, CxGpr17 + SjCtxt(r.sp)
        stw     r.18, CxGpr18 + SjCtxt(r.sp)
        stw     r.19, CxGpr19 + SjCtxt(r.sp)
        stw     r.20, CxGpr20 + SjCtxt(r.sp)
        stw     r.21, CxGpr21 + SjCtxt(r.sp)
        stw     r.22, CxGpr22 + SjCtxt(r.sp)
        stw     r.23, CxGpr23 + SjCtxt(r.sp)
        stw     r.24, CxGpr24 + SjCtxt(r.sp)
        stw     r.25, CxGpr25 + SjCtxt(r.sp)
        stw     r.26, CxGpr26 + SjCtxt(r.sp)
        stw     r.27, CxGpr27 + SjCtxt(r.sp)
        stw     r.28, CxGpr28 + SjCtxt(r.sp)
        stw     r.29, CxGpr29 + SjCtxt(r.sp)
        stw     r.30, CxGpr30 + SjCtxt(r.sp)
        stw     r.31, CxGpr31 + SjCtxt(r.sp)

        mr      r.31, r.3
        stw     r.toc, 4(r.sp)

        lwz     r.3, SjReturnAddr(r.sp)
        la      r.0, SetjmpFrameLength(r.sp)
        stw     r.0, CxGpr1 + SjCtxt(r.sp)
        stw     r.3, CxIar + SjCtxt(r.sp)
        stw     r.3, 4(r.31)
        stw     r.sp, JbType(r.31)

        subi    r.3, r.3, 4
        bl      ..RtlLookupFunctionEntry
        lwz     r.toc, 4(r.sp)

        cmpwi   r.3, 0
        beq     SjNoEntry

        mr      r.4, r.3
        lwz     r.3, SjReturnAddr(r.sp)
        la      r.5, SjCtxt(r.sp)
        la      r.6, SjFl(r.sp)
        subi    r.3, r.3, 4
        mr      r.7, r.31
        li      r.8, 0
        li      r.9, 0
        li      r.10, -1
        bl      ..RtlVirtualUnwind
        lwz     r.toc, 4(r.sp)

        lwz     r.7, 0(r.31)
        addi    r.8, r.sp, SetjmpFrameLength
        cmplw   r.7, r.8
        bne     SjDone

        addi    r.8, r.3, 4
        stw     r.8, 4(r.31)

        bl      ..RtlLookupFunctionEntry
        lwz     r.toc, 4(r.sp)

        cmpwi   r.3, 0
        beq     SjDone

        mr      r.4, r.3
        lwz     r.3, 4(r.31)
        la      r.5, SjCtxt(r.sp)
        la      r.6, SjFl(r.sp)
        mr      r.7, r.31
        li      r.8, 0
        li      r.9, 0
        li      r.10, -1
        subi    r.3, r.3, 4
        bl      ..RtlVirtualUnwind
        lwz     r.toc, 4(r.sp)
        b       SjDone

SjNoEntry:
        addi    r.8, r.sp, SetjmpFrameLength
        stw     r.8, 0(r.31)

SjDone:
        li      r.3, 0
        NESTED_EXIT(_setjmpex, SetjmpFrameLength, 1, 0)
