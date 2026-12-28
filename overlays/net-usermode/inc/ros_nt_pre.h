#pragma once
#include <ntstatus.h>
#define WIN32_NO_STATUS
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#ifndef PAGE_SIZE
#define PAGE_SIZE 0x1000
#endif
#ifndef STATUS_PROTOCOL_NOT_SUPPORTED
#define STATUS_PROTOCOL_NOT_SUPPORTED ((NTSTATUS)0xC0000236L)
#endif
#define UNIMPLEMENTED ((void)0)
#define _In_
#define _In_opt_
#define _Out_
#define _Out_opt_
#define _Inout_
#define _Inout_opt_
#define _In_z_
#define _In_opt_z_
#define _In_reads_(x)
#define _In_reads_opt_(x)
#define _In_reads_bytes_(x)
#define _In_reads_bytes_opt_(x)
#define _Out_writes_(x)
#define _Out_writes_opt_(x)
#define _Out_writes_bytes_(x)
#define _Out_writes_bytes_opt_(x)
#define _Out_writes_bytes_to_(x, y)
#define _Out_writes_bytes_to_opt_(x, y)
#define _Out_writes_to_(x, y)
#define _Out_writes_to_opt_(x, y)
#define _Inout_updates_(x)
#define _Inout_updates_opt_(x)
#define _Inout_updates_bytes_(x)
#define _Inout_updates_bytes_opt_(x)
#define _Inout_updates_bytes_to_(x, y)
#define _Inout_updates_bytes_to_opt_(x, y)
#define _Must_inspect_result_
#define _Ret_maybenull_
#define _Field_size_(x)
#define _Field_size_bytes_(x)
#define _When_(x, y)
#define _Success_(x)
#define _Analysis_assume_(x)
#ifndef _countof
#define _countof(a) (sizeof(a) / sizeof((a)[0]))
#endif
#ifndef ARRAYSIZE
#define ARRAYSIZE(a) (sizeof(a) / sizeof((a)[0]))
#endif
#define _swprintf swprintf
