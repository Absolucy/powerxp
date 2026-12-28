/*++

Module Name:

    byteswap.c

Abstract:

    Endian byte-swap routines for Windows NT 5.1 (PowerPC).

Environment:

    Any mode.

--*/

#include "nt.h"
#include "ntrtlp.h"

#undef RtlUshortByteSwap
USHORT
FASTCALL
RtlUshortByteSwap (
    IN USHORT Source
    )
{
    return (USHORT)((Source << 8) | (Source >> 8));
}

#undef RtlUlongByteSwap
ULONG
FASTCALL
RtlUlongByteSwap (
    IN ULONG Source
    )
{
    return ((Source)              << 24) |
           ((Source & 0x0000FF00) << 8)  |
           ((Source & 0x00FF0000) >> 8)  |
           ((Source)              >> 24);
}

#undef RtlUlonglongByteSwap
ULONGLONG
FASTCALL
RtlUlonglongByteSwap (
    IN ULONGLONG Source
    )
{
    return ((Source)                              << 56) |
           ((Source & 0x000000000000FF00ULL)      << 40) |
           ((Source & 0x0000000000FF0000ULL)      << 24) |
           ((Source & 0x00000000FF000000ULL)      << 8)  |
           ((Source & 0x000000FF00000000ULL)      >> 8)  |
           ((Source & 0x0000FF0000000000ULL)      >> 24) |
           ((Source & 0x00FF000000000000ULL)      >> 40) |
           ((Source)                              >> 56);
}
