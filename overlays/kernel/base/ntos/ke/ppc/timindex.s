//++
//
// Module Name:
//
//    timindex.s
//
// Abstract:
//
//    This module implements KiComputeTimerTableIndex using reciprocal
//    multiplication.
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

        .extern KiTimeIncrementReciprocal
        .extern KiTimeIncrementShiftCount

//++
//
// ULONG
// KiComputeTimerTableIndex (
//    IN LARGE_INTEGER Interval,
//    IN LARGE_INTEGER CurrentTime,
//    IN PKTIMER Timer
//    )
//
// Arguments:
//
//    Interval    (r.3, r.4) - Relative expiration time (negative).
//    CurrentTime (r.5, r.6) - Current interrupt time.
//    Timer       (r.7)      - Timer object pointer.
//
// Return Value:
//
//    Timer table index in r.3; DueTime stored in Timer->DueTime.
//
//--

        LEAF_ENTRY(KiComputeTimerTableIndex)

        lwz     r.11, [toc]KiTimeIncrementReciprocal(r.toc)
        lwz     r.10, [toc]KiTimeIncrementShiftCount(r.toc)

        lwz     r.12, 4(r.11)                   // high part of magic divisor
        lwz     r.11, 0(r.11)                   // low part of magic divisor

        // DueTime = CurrentTime - Interval, result in {r.3, r.4}
        subfc   r.3, r.3, r.5
        subfe   r.4, r.4, r.6

        lbz     r.10, 0(r.10)                   // shift count

        stw     r.3, TiDueTime(r.7)
        stw     r.4, TiDueTime+4(r.7)

        // 64 x 64 -> high 64-bit product
        mulhwu  r.0, r.3, r.11

        mullw   r.6, r.3, r.12
        mulhwu  r.7, r.3, r.12

        mullw   r.8, r.4, r.11
        mulhwu  r.9, r.4, r.11

        mullw   r.3, r.4, r.12
        mulhwu  r.4, r.4, r.12

        addc    r.0, r.6, r.0
        adde    r.7, r.9, r.7
        addze   r.4, r.4
        addc    r.0, r.8, r.0
        adde    r.3, r.3, r.7
        addze   r.4, r.4

        subfic  r.11, r.10, 32
        srw     r.3, r.3, r.10
        slw     r.4, r.4, r.11
        or      r.3, r.4, r.3
        rlwinm  r.3, r.3, 0, TIMER_TABLE_SIZE - 1

        LEAF_EXIT(KiComputeTimerTableIndex)
