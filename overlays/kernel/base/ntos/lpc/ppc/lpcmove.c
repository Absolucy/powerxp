/*++

Module Name:

    lpcmove.c

Abstract:

    PowerPC LPC message move routine.

Environment:

    Kernel mode only.

--*/

#include "lpcp.h"

#ifdef ALLOC_PRAGMA
#pragma alloc_text(PAGE, LpcpMoveMessage)
#endif

VOID
LpcpMoveMessage (
    OUT PPORT_MESSAGE DstMsg,
    IN PPORT_MESSAGE SrcMsg,
    IN PVOID SrcMsgData,
    IN ULONG MsgType OPTIONAL,
    IN PCLIENT_ID ClientId OPTIONAL
    )
{
    ULONG Length;
    ULONG NumberDwords;

    Length = SrcMsg->u1.Length;
    DstMsg->u1.Length = Length;
    NumberDwords = ((Length & 0x0000FFFFUL) + 3) >> 2;

    if (MsgType != 0) {
        DstMsg->u2.ZeroInit = (SrcMsg->u2.ZeroInit & 0xFFFF0000UL) | (MsgType & 0x0000FFFFUL);
    } else {
        DstMsg->u2.ZeroInit = SrcMsg->u2.ZeroInit;
    }

    if (ClientId != NULL) {
        DstMsg->ClientId.UniqueProcess = ClientId->UniqueProcess;
        DstMsg->ClientId.UniqueThread = ClientId->UniqueThread;
    } else {
        DstMsg->ClientId = SrcMsg->ClientId;
    }

    DstMsg->MessageId = SrcMsg->MessageId;
    DstMsg->ClientViewSize = SrcMsg->ClientViewSize;

    if (NumberDwords > 0) {
        RtlCopyMemory(DstMsg + 1, SrcMsgData, NumberDwords * sizeof(ULONG));
    }
}
