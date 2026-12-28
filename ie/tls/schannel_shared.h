#ifndef XP_SCHANNEL_SHARED_H
#define XP_SCHANNEL_SHARED_H

#include <windows.h>
#include <wincrypt.h>

#define SCHANNEL_CERT_MAGIC 0x53434843UL /* "SCHC" */

/*
 * mbedTLS verification result bitmask stored alongside the leaf CERT_CONTEXT.
 * Kept self-contained so wintrust.dll does not need to link mbedTLS headers.
 */
#define SCH_VRFY_EXPIRED        0x00000001UL
#define SCH_VRFY_FUTURE         0x00000002UL
#define SCH_VRFY_CN_MISMATCH    0x00000004UL
#define SCH_VRFY_NOT_TRUSTED    0x00000008UL
#define SCH_VRFY_OTHER_ERROR    0x00000010UL

/*
 * First member MUST be CERT_CONTEXT so a pointer to this wrapper is a valid
 * PCCERT_CONTEXT for wininet.dll, urlmon.dll, and wintrust.dll.
 */
typedef struct _SCHANNEL_CERT_WRAPPER {
	CERT_CONTEXT ctx;
	DWORD magic;
	volatile LONG ref_count;
	DWORD verify_flags;
	CERT_INFO cert_info;
	char sig_oid[64];
	char host_name[256];
	char subject_str[512];
	char issuer_str[512];
	DWORD der_len;
	BYTE der_data[1];
} SCHANNEL_CERT_WRAPPER;

#endif
