/*++

Module Name:

    miscc.c

Abstract:

    Miscellaneous PowerPC RTL support: DebugService2 dispatch and RTL SList
    wrappers forwarding to the Executive interlocked SList primitives.

Environment:

    Kernel mode.

--*/

#include "ntrtlp.h"

VOID
DebugLoadImageSymbols (
    IN PSTRING FileName,
    IN PKD_SYMBOLS_INFO SymbolInfo
    );

VOID
DebugUnLoadImageSymbols (
    IN PSTRING FileName,
    IN PKD_SYMBOLS_INFO SymbolInfo
    );

VOID
DebugCommandString (
    IN PSTRING Name,
    IN PSTRING Command
    );

VOID
DebugService2 (
    IN PVOID Arg1,
    IN PVOID Arg2,
    IN ULONG ServiceClass
    )
{
    switch (ServiceClass) {
    case BREAKPOINT_COMMAND_STRING:
        DebugCommandString((PSTRING)Arg1, (PSTRING)Arg2);
        return;

    case BREAKPOINT_LOAD_SYMBOLS:
        DebugLoadImageSymbols((PSTRING)Arg1, (PKD_SYMBOLS_INFO)Arg2);
        return;

    case BREAKPOINT_UNLOAD_SYMBOLS:
        DebugUnLoadImageSymbols((PSTRING)Arg1, (PKD_SYMBOLS_INFO)Arg2);
        return;

    default:
        return;
    }
}

VOID
NTAPI
RtlInitializeSListHead (
    IN PSLIST_HEADER ListHead
    )
{
    ListHead->Alignment = 0;
}

PSLIST_ENTRY
FirstEntrySList (
    IN const SLIST_HEADER *ListHead
    )
{
    return ListHead->Next.Next;
}

PSLIST_ENTRY
RtlFirstEntrySList (
    IN const SLIST_HEADER *ListHead
    )
{
    return ListHead->Next.Next;
}

USHORT
NTAPI
RtlQueryDepthSList (
    IN PSLIST_HEADER ListHead
    )
{
    return ListHead->Depth;
}

PSLIST_ENTRY
FASTCALL
RtlpInterlockedPopEntrySList (
    IN PSLIST_HEADER ListHead
    )
{
    return InterlockedPopEntrySList(ListHead);
}

PSLIST_ENTRY
NTAPI
RtlInterlockedPopEntrySList (
    IN PSLIST_HEADER ListHead
    )
{
    return InterlockedPopEntrySList(ListHead);
}

PSLIST_ENTRY
FASTCALL
RtlpInterlockedPushEntrySList (
    IN PSLIST_HEADER ListHead,
    IN PSLIST_ENTRY ListEntry
    )
{
    return InterlockedPushEntrySList(ListHead, ListEntry);
}

PSLIST_ENTRY
NTAPI
RtlInterlockedPushEntrySList (
    IN PSLIST_HEADER ListHead,
    IN PSLIST_ENTRY ListEntry
    )
{
    return InterlockedPushEntrySList(ListHead, ListEntry);
}

PSLIST_ENTRY
FASTCALL
RtlpInterlockedFlushSList (
    IN PSLIST_HEADER ListHead
    )
{
    return ExInterlockedFlushSList(ListHead);
}

PSLIST_ENTRY
NTAPI
RtlInterlockedFlushSList (
    IN PSLIST_HEADER ListHead
    )
{
    return ExInterlockedFlushSList(ListHead);
}

PSLIST_ENTRY
FASTCALL
RtlInterlockedPushListSList (
    IN PSLIST_HEADER ListHead,
    IN PSLIST_ENTRY List,
    IN PSLIST_ENTRY ListEnd,
    IN ULONG Count
    )
{
    return InterlockedPushListSList(ListHead, List, ListEnd, Count);
}
