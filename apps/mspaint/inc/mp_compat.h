#pragma once
#include <stddef.h>
#include <stdint.h>
#include <limits.h>
#include <wchar.h>
#include <sal.h>
#include <windows.h>
#include <winnetwk.h>

#ifndef _countof
#define _countof(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef __analysis_noreturn
#define __analysis_noreturn
#endif
#ifndef __MINGW_ATTRIB_UNUSED
#define __MINGW_ATTRIB_UNUSED
#endif
#ifndef _ASSERTE
#define _ASSERTE(x) ((void)0)
#endif
#ifndef _TRUNCATE
#define _TRUNCATE ((size_t)-1)
#endif
#ifndef _vswprintf
#define _vswprintf vswprintf
#endif
#ifndef UNREACHABLE
#define UNREACHABLE __builtin_unreachable()
#endif

#ifdef __cplusplus
extern "C" {
#endif
BOOL WINAPI GdiTransparentBlt(HDC, int, int, int, int, HDC, int, int, int, int, UINT);

typedef struct _MapiFileDescW {
	ULONG ulReserved;
	ULONG flFlags;
	ULONG nPosition;
	PWSTR lpszPathName;
	PWSTR lpszFileName;
	PVOID lpFileType;
} MapiFileDescW, *lpMapiFileDescW;

typedef struct _MapiMessageW {
	ULONG ulReserved;
	PWSTR lpszSubject;
	PWSTR lpszNoteText;
	PWSTR lpszMessageType;
	PWSTR lpszDateReceived;
	PWSTR lpszConversationID;
	ULONG flFlags;
	PVOID lpOriginator;
	ULONG nRecipCount;
	PVOID lpRecips;
	ULONG nFileCount;
	lpMapiFileDescW lpFiles;
} MapiMessageW, *lpMapiMessageW;
#ifdef __cplusplus
}
#endif
