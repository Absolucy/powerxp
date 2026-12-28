#pragma once
#include <stddef.h>
#include <wchar.h>
#include <windows.h>
#include <ole2.h>
#include <commctrl.h>
#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef CP_UTF8
#define CP_UTF8 65001
#endif
#ifndef _countof
#define _countof(x) (sizeof(x) / sizeof((x)[0]))
#endif
#ifndef REBARBANDINFOW_V6_SIZE
#define REBARBANDINFOW_V6_SIZE sizeof(REBARBANDINFOW)
#endif
#ifndef RICHEDIT_CLASS20W
#define RICHEDIT_CLASS20W L"RichEdit20W"
#endif
