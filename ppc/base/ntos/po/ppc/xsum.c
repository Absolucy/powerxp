/*++

Module Name:

    xsum.c

Abstract:

    Portable PowerPC implementation of tcpxsum used by PoSimpleCheck.

Environment:

    Kernel mode.

--*/

#include "pop.h"

ULONG
tcpxsum (
    IN ULONG cksum,
    IN PUCHAR buf,
    IN ULONG_PTR len
    )
{
    ULONGLONG sum = 0;
    BOOLEAN odd_start = FALSE;
    const USHORT *words;
    ULONG_PTR word_count;

    if (len == 0) {
        return cksum & 0xFFFFUL;
    }

    // Align to 2 bytes; if the buffer starts on an odd address, accumulate the
    // leading byte in the high byte and byte-swap the folded 16-bit sum at the end.
    if (((ULONG_PTR)buf & 1) != 0) {
        sum += ((ULONG)(*buf) << 8);
        buf += 1;
        len -= 1;
        odd_start = TRUE;
    }

    words = (const USHORT *)buf;
    word_count = len >> 1;

    while (word_count >= 4) {
        sum += words[0];
        sum += words[1];
        sum += words[2];
        sum += words[3];
        words += 4;
        word_count -= 4;
    }

    while (word_count > 0) {
        sum += *words++;
        word_count -= 1;
    }

    if ((len & 1) != 0) {
        sum += *(const UCHAR *)words;
    }

    // Fold 64-bit accumulator to 16 bits with end-around carry.
    sum = (sum & 0xFFFFFFFFULL) + (sum >> 32);
    sum = (sum & 0xFFFFULL) + (sum >> 16);
    sum = (sum & 0xFFFFULL) + (sum >> 16);

    if (odd_start) {
        sum = ((sum & 0xFFULL) << 8) | ((sum >> 8) & 0xFFULL);
    }

    sum += (cksum & 0xFFFFUL);
    sum = (sum & 0xFFFFULL) + (sum >> 16);

    return (ULONG)sum;
}
