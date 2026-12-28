#define _WIN32_WINNT 0x0501

#include <windows.h>
#include <wincrypt.h>
#include <wintrust.h>
#include <softpub.h>
#include <wininet.h>
#include <stdio.h>
#include <string.h>

#include "schannel_shared.h"

#ifndef DLG_FLAGS_IGNORE_INVALID_CA
#define DLG_FLAGS_IGNORE_INVALID_CA        SECURITY_FLAG_IGNORE_UNKNOWN_CA
#endif
#ifndef DLG_FLAGS_IGNORE_CERT_CN_INVALID
#define DLG_FLAGS_IGNORE_CERT_CN_INVALID   INTERNET_FLAG_IGNORE_CERT_CN_INVALID
#endif
#ifndef DLG_FLAGS_IGNORE_CERT_DATE_INVALID
#define DLG_FLAGS_IGNORE_CERT_DATE_INVALID INTERNET_FLAG_IGNORE_CERT_DATE_INVALID
#endif

static const GUID kHttpsProvAction = HTTPSPROV_ACTION;

static BOOL guid_equal(const GUID *a, const GUID *b)
{
	return (a != NULL && b != NULL && memcmp(a, b, sizeof(GUID)) == 0);
}

LONG WINAPI WinVerifyTrust(HWND hWnd, GUID *pgActionID, LPVOID pWVTData)
{
	WINTRUST_DATA *wtd;
	SCHANNEL_CERT_WRAPPER *w;
	HTTPSPolicyCallbackData *pol;
	DWORD ignore_flags = 0;
	DWORD vflags;
	char logbuf[256];

	(void)hWnd;

	if (!guid_equal(pgActionID, &kHttpsProvAction))
		return TRUST_E_NOSIGNATURE;

	wtd = (WINTRUST_DATA *)pWVTData;
	if (wtd == NULL || wtd->dwUnionChoice != WTD_CHOICE_CERT ||
	    wtd->pCert == NULL || wtd->pCert->psCertContext == NULL)
		return TRUST_E_NOSIGNATURE;

	w = (SCHANNEL_CERT_WRAPPER *)wtd->pCert->psCertContext;
	if (w->magic != SCHANNEL_CERT_MAGIC)
		return CERT_E_UNTRUSTEDROOT;

	pol = (HTTPSPolicyCallbackData *)wtd->pPolicyCallbackData;
	if (pol != NULL)
		ignore_flags = pol->fdwChecks;

	vflags = w->verify_flags;
	if (vflags == 0)
		return ERROR_SUCCESS;

	_snprintf(logbuf, sizeof(logbuf) - 1,
		"[wintrust] host=%s verify_flags=0x%lx ignore=0x%lx\n",
		w->host_name, (unsigned long)vflags, (unsigned long)ignore_flags);
	logbuf[sizeof(logbuf) - 1] = '\0';
	OutputDebugStringA(logbuf);

	if ((vflags & (SCH_VRFY_EXPIRED | SCH_VRFY_FUTURE)) &&
	    !(ignore_flags & DLG_FLAGS_IGNORE_CERT_DATE_INVALID))
		return CERT_E_EXPIRED;

	if ((vflags & SCH_VRFY_CN_MISMATCH) &&
	    !(ignore_flags & DLG_FLAGS_IGNORE_CERT_CN_INVALID))
		return CERT_E_CN_NO_MATCH;

	if ((vflags & (SCH_VRFY_NOT_TRUSTED | SCH_VRFY_OTHER_ERROR)) &&
	    !(ignore_flags & DLG_FLAGS_IGNORE_INVALID_CA))
		return CERT_E_UNTRUSTEDROOT;

	return ERROR_SUCCESS;
}

LONG WINAPI WinVerifyTrustEx(HWND hWnd, GUID *pgActionID, WINTRUST_DATA *pWinTrustData)
{
	return WinVerifyTrust(hWnd, pgActionID, pWinTrustData);
}

CRYPT_PROVIDER_DATA * WINAPI WTHelperProvDataFromStateData(HANDLE hStateData)
{
	(void)hStateData;
	return NULL;
}

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
	(void)reserved;
	if (reason == DLL_PROCESS_ATTACH)
		DisableThreadLibraryCalls(hinst);
	return TRUE;
}
