#pragma once

static void *g_rgjunc8 = NULL;
static void *g_rgjunc565 = NULL;
static void *g_rgjunc24 = NULL;
static void *g_rgjunc32 = NULL;

static __inline HRESULT InitializeJunctions(DWORD dwFlags)
{
	(void)dwFlags;
	return DD_OK;
}
