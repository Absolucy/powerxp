#define SECURITY_WIN32
#define _WIN32_WINNT 0x0501

#include <windows.h>
#include <wincrypt.h>
#include <sspi.h>
#include <schannel.h>
#include <issperr.h>

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "mbedtls/build_info.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/error.h"
#include "mbedtls/platform.h"
#include "mbedtls/platform_time.h"
#include "mbedtls/platform_util.h"
#include "mbedtls/sha256.h"
#include "mbedtls/ssl.h"
#include "mbedtls/threading.h"
#include "mbedtls/x509_crt.h"
#include "psa/crypto.h"

#include "schannel_shared.h"

#define SCHANNEL_HANDLE_UPPER 0x5343484EUL /* "SCHN" */
#define SCHANNEL_STREAM_HEADER 5U
#define SCHANNEL_STREAM_TRAILER 64U
#define SCHANNEL_MAX_MESSAGE 16384U

#ifndef SECBUFFER_STREAM_TRAILER
#define SECBUFFER_STREAM_TRAILER 6
#endif
#ifndef SECBUFFER_STREAM_HEADER
#define SECBUFFER_STREAM_HEADER 7
#endif
#ifndef SECBUFFER_MISSING
#define SECBUFFER_MISSING 4
#endif
#ifndef SECBUFFER_EXTRA
#define SECBUFFER_EXTRA 5
#endif
#ifndef SEC_I_CONTEXT_EXPIRED
#define SEC_I_CONTEXT_EXPIRED ((SECURITY_STATUS)0x00090317L)
#endif
#ifndef CALG_AES_128
#define CALG_AES_128 (ALG_CLASS_DATA_ENCRYPT | ALG_TYPE_BLOCK | 0x000e)
#endif
#ifndef CALG_AES_256
#define CALG_AES_256 (ALG_CLASS_DATA_ENCRYPT | ALG_TYPE_BLOCK | 0x0010)
#endif

typedef char assert_cs_fits[(sizeof(CRITICAL_SECTION) <= sizeof(((mbedtls_threading_mutex_t *)0)->cs)) ? 1 : -1];

static CRITICAL_SECTION g_init_lock;
static BOOL g_tls_initialized = FALSE;
static BOOL g_ca_loaded = FALSE;
static mbedtls_entropy_context g_entropy;
static mbedtls_ctr_drbg_context g_drbg;
static mbedtls_x509_crt g_ca_chain;
static volatile LONG g_entropy_counter = 0;

static const char *g_alpn_list[] = { "http/1.1", NULL };

/*
 * Prefer ChaCha20-Poly1305 over AES on 32-bit PowerPC G3/G4 (no hardware AES;
 * ChaCha20 is pure 32-bit ARX), with AES-GCM and AES-CBC kept as fallbacks.
 */
static const int g_preferred_ciphersuites[] = {
	MBEDTLS_TLS1_3_CHACHA20_POLY1305_SHA256,
	MBEDTLS_TLS1_3_AES_128_GCM_SHA256,
	MBEDTLS_TLS1_3_AES_256_GCM_SHA384,
	MBEDTLS_TLS_ECDHE_ECDSA_WITH_CHACHA20_POLY1305_SHA256,
	MBEDTLS_TLS_ECDHE_RSA_WITH_CHACHA20_POLY1305_SHA256,
	MBEDTLS_TLS_ECDHE_ECDSA_WITH_AES_128_GCM_SHA256,
	MBEDTLS_TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256,
	MBEDTLS_TLS_ECDHE_ECDSA_WITH_AES_256_GCM_SHA384,
	MBEDTLS_TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384,
	MBEDTLS_TLS_ECDHE_ECDSA_WITH_AES_128_CBC_SHA256,
	MBEDTLS_TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA256,
	MBEDTLS_TLS_ECDHE_ECDSA_WITH_AES_128_CBC_SHA,
	MBEDTLS_TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA,
	MBEDTLS_TLS_RSA_WITH_AES_128_GCM_SHA256,
	MBEDTLS_TLS_RSA_WITH_AES_256_GCM_SHA384,
	MBEDTLS_TLS_RSA_WITH_AES_128_CBC_SHA,
	MBEDTLS_TLS_RSA_WITH_AES_256_CBC_SHA,
	0
};

/* Put X25519 first so TLS 1.3 sends a fast X25519 key_share on the first flight. */
static const uint16_t g_preferred_groups[] = {
	MBEDTLS_SSL_IANA_TLS_GROUP_X25519,
	MBEDTLS_SSL_IANA_TLS_GROUP_SECP256R1,
	MBEDTLS_SSL_IANA_TLS_GROUP_SECP384R1,
	MBEDTLS_SSL_IANA_TLS_GROUP_SECP521R1,
	MBEDTLS_SSL_IANA_TLS_GROUP_NONE
};

static void tls_log(const char *fmt, ...)
{
	char buf[256];
	va_list ap;
	va_start(ap, fmt);
	_vsnprintf(buf, sizeof(buf) - 1, fmt, ap);
	va_end(ap);
	buf[sizeof(buf) - 1] = '\0';
	OutputDebugStringA(buf);
}

/* --- mbedTLS platform hooks (Win32 time, threading, entropy) --- */

long long xp_mbedtls_time(long long *timer)
{
	FILETIME ft;
	ULARGE_INTEGER ui;
	long long secs;

	GetSystemTimeAsFileTime(&ft);
	ui.LowPart = ft.dwLowDateTime;
	ui.HighPart = ft.dwHighDateTime;
	secs = (long long)((ui.QuadPart / 10000000ULL) - 11644473600ULL);
	if (timer != NULL)
		*timer = secs;
	return secs;
}

mbedtls_ms_time_t mbedtls_ms_time(void)
{
	LARGE_INTEGER freq, ctr;
	if (QueryPerformanceFrequency(&freq) && freq.QuadPart > 0 && QueryPerformanceCounter(&ctr))
		return (mbedtls_ms_time_t)((ctr.QuadPart * 1000LL) / freq.QuadPart);
	return (mbedtls_ms_time_t)GetTickCount();
}

struct tm *mbedtls_platform_gmtime_r(const mbedtls_time_t *tt, struct tm *tm_buf)
{
	ULARGE_INTEGER ui;
	FILETIME ft;
	SYSTEMTIME st;

	if (tt == NULL || tm_buf == NULL)
		return NULL;
	if (*tt < -11644473600LL)
		return NULL;

	ui.QuadPart = ((unsigned long long)(*tt + 11644473600LL)) * 10000000ULL;
	ft.dwLowDateTime = ui.LowPart;
	ft.dwHighDateTime = ui.HighPart;
	if (!FileTimeToSystemTime(&ft, &st))
		return NULL;

	memset(tm_buf, 0, sizeof(*tm_buf));
	tm_buf->tm_sec = st.wSecond;
	tm_buf->tm_min = st.wMinute;
	tm_buf->tm_hour = st.wHour;
	tm_buf->tm_mday = st.wDay;
	tm_buf->tm_mon = st.wMonth - 1;
	tm_buf->tm_year = st.wYear - 1900;
	tm_buf->tm_wday = st.wDayOfWeek;
	return tm_buf;
}

static void xp_mutex_init(mbedtls_threading_mutex_t *m)
{
	if (m == NULL)
		return;
	InitializeCriticalSection((CRITICAL_SECTION *)m->cs);
	m->is_valid = 1;
}

static void xp_mutex_free(mbedtls_threading_mutex_t *m)
{
	if (m == NULL || !m->is_valid)
		return;
	DeleteCriticalSection((CRITICAL_SECTION *)m->cs);
	m->is_valid = 0;
}

static int xp_mutex_lock(mbedtls_threading_mutex_t *m)
{
	if (m == NULL || !m->is_valid)
		return MBEDTLS_ERR_THREADING_BAD_INPUT_DATA;
	EnterCriticalSection((CRITICAL_SECTION *)m->cs);
	return 0;
}

static int xp_mutex_unlock(mbedtls_threading_mutex_t *m)
{
	if (m == NULL || !m->is_valid)
		return MBEDTLS_ERR_THREADING_BAD_INPUT_DATA;
	LeaveCriticalSection((CRITICAL_SECTION *)m->cs);
	return 0;
}

int mbedtls_hardware_poll(void *data, unsigned char *output, size_t len, size_t *olen)
{
	unsigned char digest[32];
	size_t off = 0;

	(void)data;
	while (off < len) {
		struct {
			LARGE_INTEGER qpc;
			FILETIME ft;
			DWORD tick;
			DWORD pid;
			DWORD tid;
			LONG seq;
			unsigned long tb;
			uintptr_t stack_addr;
			unsigned char prev[32];
		} seed;
		unsigned long tb = 0;

		memset(&seed, 0, sizeof(seed));
		QueryPerformanceCounter(&seed.qpc);
		GetSystemTimeAsFileTime(&seed.ft);
		seed.tick = GetTickCount();
		seed.pid = GetCurrentProcessId();
		seed.tid = GetCurrentThreadId();
		seed.seq = InterlockedIncrement(&g_entropy_counter);
#if defined(__powerpc__) || defined(_M_PPC)
		__asm__ volatile("mftb %0" : "=r"(tb));
#endif
		seed.tb = tb;
		seed.stack_addr = (uintptr_t)&seed;
		memcpy(seed.prev, digest, sizeof(digest));

		mbedtls_sha256((const unsigned char *)&seed, sizeof(seed), digest, 0);

		{
			size_t chunk = (len - off < sizeof(digest)) ? (len - off) : sizeof(digest);
			memcpy(output + off, digest, chunk);
			off += chunk;
		}
	}

	*olen = len;
	return 0;
}

/* --- Global initialization and CA bundle loading --- */

static void load_ca_bundle_locked(void)
{
	char path[MAX_PATH];
	DWORD sys_len;
	HANDLE hf;
	DWORD fsize, rd;
	unsigned char *buf;
	int ret;

	if (g_ca_loaded)
		return;

	sys_len = GetSystemDirectoryA(path, sizeof(path) - 20);
	if (sys_len > 0 && sys_len < sizeof(path) - 20) {
		if (path[sys_len - 1] != '\\')
			path[sys_len++] = '\\';
		strcpy(path + sys_len, "ca-bundle.pem");
	} else {
		strcpy(path, "C:\\WINDOWS\\system32\\ca-bundle.pem");
	}

	hf = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hf == INVALID_HANDLE_VALUE) {
		tls_log("[schannel] CA bundle not found at %s (err=%lu)\n", path, GetLastError());
		return;
	}

	fsize = GetFileSize(hf, NULL);
	if (fsize == INVALID_FILE_SIZE || fsize == 0 || fsize > 8 * 1024 * 1024) {
		CloseHandle(hf);
		return;
	}

	buf = (unsigned char *)HeapAlloc(GetProcessHeap(), 0, fsize + 1);
	if (buf == NULL) {
		CloseHandle(hf);
		return;
	}

	rd = 0;
	if (!ReadFile(hf, buf, fsize, &rd, NULL) || rd == 0) {
		HeapFree(GetProcessHeap(), 0, buf);
		CloseHandle(hf);
		return;
	}
	CloseHandle(hf);
	buf[rd] = '\0';

	ret = mbedtls_x509_crt_parse(&g_ca_chain, buf, rd + 1);
	HeapFree(GetProcessHeap(), 0, buf);

	if (ret >= 0) {
		g_ca_loaded = TRUE;
		tls_log("[schannel] loaded CA bundle %s (%lu bytes, skipped=%d)\n", path, rd, ret);
	} else {
		tls_log("[schannel] failed to parse CA bundle %s (ret=-0x%04x)\n", path, -ret);
	}
}

static BOOL ensure_tls_globals(void)
{
	int ret;
	psa_status_t pst;
	static const unsigned char pers[] = "xp-ppc-schannel-mbedtls";

	EnterCriticalSection(&g_init_lock);
	if (!g_tls_initialized) {
		mbedtls_threading_set_alt(xp_mutex_init, xp_mutex_free, xp_mutex_lock, xp_mutex_unlock);

		pst = psa_crypto_init();
		if (pst != PSA_SUCCESS) {
			tls_log("[schannel] psa_crypto_init failed (%d)\n", (int)pst);
			LeaveCriticalSection(&g_init_lock);
			return FALSE;
		}

		mbedtls_entropy_init(&g_entropy);
		mbedtls_ctr_drbg_init(&g_drbg);
		mbedtls_x509_crt_init(&g_ca_chain);

		ret = mbedtls_ctr_drbg_seed(&g_drbg, mbedtls_entropy_func, &g_entropy, pers, sizeof(pers) - 1);
		if (ret != 0) {
			tls_log("[schannel] ctr_drbg_seed failed (-0x%04x)\n", -ret);
			LeaveCriticalSection(&g_init_lock);
			return FALSE;
		}

		load_ca_bundle_locked();
		g_tls_initialized = TRUE;
	} else if (!g_ca_loaded) {
		load_ca_bundle_locked();
	}
	LeaveCriticalSection(&g_init_lock);
	return TRUE;
}

/* --- Certificate wrapper + shared Cert* helpers for wininet.dll --- */

static void x509_time_to_filetime(const mbedtls_x509_time *xt, FILETIME *ft)
{
	SYSTEMTIME st;
	memset(&st, 0, sizeof(st));
	st.wYear = (WORD)xt->year;
	st.wMonth = (WORD)xt->mon;
	st.wDay = (WORD)xt->day;
	st.wHour = (WORD)xt->hour;
	st.wMinute = (WORD)xt->min;
	st.wSecond = (WORD)xt->sec;
	if (!SystemTimeToFileTime(&st, ft)) {
		ft->dwLowDateTime = 0;
		ft->dwHighDateTime = 0;
	}
}

static DWORD map_mbedtls_verify_flags(uint32_t mflags)
{
	DWORD out = 0;
	if (mflags == 0)
		return 0;
	if (mflags & MBEDTLS_X509_BADCERT_EXPIRED)
		out |= SCH_VRFY_EXPIRED;
	if (mflags & MBEDTLS_X509_BADCERT_FUTURE)
		out |= SCH_VRFY_FUTURE;
	if (mflags & MBEDTLS_X509_BADCERT_CN_MISMATCH)
		out |= SCH_VRFY_CN_MISMATCH;
	if (mflags & (MBEDTLS_X509_BADCERT_NOT_TRUSTED | MBEDTLS_X509_BADCERT_BAD_KEY |
	              MBEDTLS_X509_BADCERT_BAD_MD | MBEDTLS_X509_BADCERT_BAD_PK))
		out |= SCH_VRFY_NOT_TRUSTED;
	if (out == 0)
		out |= SCH_VRFY_OTHER_ERROR;
	return out;
}

static SCHANNEL_CERT_WRAPPER *build_cert_wrapper(
	const mbedtls_x509_crt *peer,
	uint32_t verify_result,
	const char *host_name)
{
	SCHANNEL_CERT_WRAPPER *w;
	size_t der_len = peer ? peer->raw.len : 0;
	int n;

	w = (SCHANNEL_CERT_WRAPPER *)HeapAlloc(
		GetProcessHeap(), HEAP_ZERO_MEMORY,
		sizeof(SCHANNEL_CERT_WRAPPER) + der_len);
	if (w == NULL)
		return NULL;

	w->magic = SCHANNEL_CERT_MAGIC;
	w->ref_count = 1;
	w->verify_flags = map_mbedtls_verify_flags(verify_result);
	if (host_name != NULL) {
		strncpy(w->host_name, host_name, sizeof(w->host_name) - 1);
		w->host_name[sizeof(w->host_name) - 1] = '\0';
	}

	w->der_len = (DWORD)der_len;
	if (peer != NULL && der_len > 0)
		memcpy(w->der_data, peer->raw.p, der_len);

	/* Populate CERT_CONTEXT fields read by wininet.dll and wintrust.dll. */
	w->ctx.dwCertEncodingType = X509_ASN_ENCODING;
	w->ctx.pbCertEncoded = w->der_data;
	w->ctx.cbCertEncoded = w->der_len;
	w->ctx.pCertInfo = &w->cert_info;
	w->ctx.hCertStore = NULL;

	/* IsCertificateFortezza reads SubjectPublicKeyInfo.Algorithm.pszObjId. */
	strcpy(w->sig_oid, szOID_RSA_RSA);
	w->cert_info.dwVersion = CERT_V3;
	w->cert_info.SubjectPublicKeyInfo.Algorithm.pszObjId = w->sig_oid;

	if (peer != NULL) {
		x509_time_to_filetime(&peer->valid_from, &w->cert_info.NotBefore);
		x509_time_to_filetime(&peer->valid_to, &w->cert_info.NotAfter);

		n = mbedtls_x509_dn_gets(w->subject_str, sizeof(w->subject_str), &peer->subject);
		if (n < 0)
			w->subject_str[0] = '\0';
		n = mbedtls_x509_dn_gets(w->issuer_str, sizeof(w->issuer_str), &peer->issuer);
		if (n < 0)
			w->issuer_str[0] = '\0';
	}

	w->cert_info.Subject.pbData = (BYTE *)w->subject_str;
	w->cert_info.Subject.cbData = (DWORD)strlen(w->subject_str);
	w->cert_info.Issuer.pbData = (BYTE *)w->issuer_str;
	w->cert_info.Issuer.cbData = (DWORD)strlen(w->issuer_str);
	return w;
}

PCCERT_CONTEXT WINAPI SchannelCertDuplicate(PCCERT_CONTEXT pCertContext)
{
	SCHANNEL_CERT_WRAPPER *w;
	if (pCertContext == NULL)
		return NULL;
	w = (SCHANNEL_CERT_WRAPPER *)pCertContext;
	if (w->magic != SCHANNEL_CERT_MAGIC)
		return NULL;
	InterlockedIncrement(&w->ref_count);
	return &w->ctx;
}

BOOL WINAPI SchannelCertFree(PCCERT_CONTEXT pCertContext)
{
	SCHANNEL_CERT_WRAPPER *w;
	if (pCertContext == NULL)
		return TRUE;
	w = (SCHANNEL_CERT_WRAPPER *)pCertContext;
	if (w->magic != SCHANNEL_CERT_MAGIC)
		return FALSE;
	if (InterlockedDecrement(&w->ref_count) <= 0) {
		w->magic = 0;
		HeapFree(GetProcessHeap(), 0, w);
	}
	return TRUE;
}

DWORD WINAPI SchannelCertNameToStrA(
	DWORD dwCertEncodingType,
	PCERT_NAME_BLOB pName,
	DWORD dwStrType,
	LPSTR psz,
	DWORD csz)
{
	DWORD len;
	(void)dwCertEncodingType;
	(void)dwStrType;

	if (pName == NULL || pName->pbData == NULL || pName->cbData == 0) {
		if (psz != NULL && csz > 0)
			psz[0] = '\0';
		return 1;
	}

	len = pName->cbData;
	if (psz == NULL || csz == 0)
		return len + 1;

	if (len >= csz)
		len = csz - 1;
	memcpy(psz, pName->pbData, len);
	psz[len] = '\0';
	return len + 1;
}

/* --- Per-connection SSPI context and memory BIO --- */

typedef struct _SCHANNEL_CRED_OBJ {
	DWORD magic;
	DWORD protocols;
} SCHANNEL_CRED_OBJ;

typedef struct _SCHANNEL_CTX_OBJ {
	DWORD magic;
	mbedtls_ssl_context ssl;
	mbedtls_ssl_config conf;
	BOOL handshake_done;
	char host_name[256];
	SCHANNEL_CERT_WRAPPER *peer_cert;

	BYTE *in_buf;
	size_t in_len;
	size_t in_cap;
	size_t already_ingested;
	size_t decrypt_skip;

	BYTE *out_buf;
	size_t out_len;
	size_t out_cap;

	BYTE plain_tmp[SCHANNEL_MAX_MESSAGE];
} SCHANNEL_CTX_OBJ;

#define SCH_CRED_MAGIC 0x53435244UL /* "SCRD" */
#define SCH_CTX_MAGIC  0x53435458UL /* "SCTX" */

static BOOL buf_append(BYTE **buf, size_t *len, size_t *cap, const BYTE *src, size_t n)
{
	size_t need;
	BYTE *nb;

	if (n == 0)
		return TRUE;
	need = *len + n;
	if (need > *cap) {
		size_t ncap = (*cap == 0) ? 4096 : *cap;
		while (ncap < need)
			ncap *= 2;
		if (*buf == NULL)
			nb = (BYTE *)HeapAlloc(GetProcessHeap(), 0, ncap);
		else
			nb = (BYTE *)HeapReAlloc(GetProcessHeap(), 0, *buf, ncap);
		if (nb == NULL)
			return FALSE;
		*buf = nb;
		*cap = ncap;
	}
	memcpy(*buf + *len, src, n);
	*len += n;
	return TRUE;
}

static int bio_send(void *ctx_ptr, const unsigned char *buf, size_t len)
{
	SCHANNEL_CTX_OBJ *c = (SCHANNEL_CTX_OBJ *)ctx_ptr;
	if (!buf_append(&c->out_buf, &c->out_len, &c->out_cap, buf, len))
		return MBEDTLS_ERR_SSL_ALLOC_FAILED;
	return (int)len;
}

static int bio_recv(void *ctx_ptr, unsigned char *buf, size_t len)
{
	SCHANNEL_CTX_OBJ *c = (SCHANNEL_CTX_OBJ *)ctx_ptr;
	size_t take;

	if (c->in_len == 0)
		return MBEDTLS_ERR_SSL_WANT_READ;
	take = (len < c->in_len) ? len : c->in_len;
	memcpy(buf, c->in_buf, take);
	if (take < c->in_len)
		memmove(c->in_buf, c->in_buf + take, c->in_len - take);
	c->in_len -= take;
	return (int)take;
}

static SCHANNEL_CTX_OBJ *get_ctx(PCtxtHandle h)
{
	SCHANNEL_CTX_OBJ *c;
	if (h == NULL || h->dwUpper != SCHANNEL_HANDLE_UPPER || h->dwLower == 0)
		return NULL;
	c = (SCHANNEL_CTX_OBJ *)(ULONG_PTR)h->dwLower;
	return (c->magic == SCH_CTX_MAGIC) ? c : NULL;
}

/* --- SSPI entry points --- */

static SECURITY_STATUS SEC_ENTRY sspi_EnumerateSecurityPackagesA(
	unsigned long *pcPackages,
	PSecPkgInfoA *ppPackageInfo)
{
	static const char pkg_name[] = UNISP_NAME_A;
	static const char pkg_comment[] = "Modern TLS 1.2/1.3 Security Provider (mbedTLS)";
	size_t total = sizeof(SecPkgInfoA) + sizeof(pkg_name) + sizeof(pkg_comment);
	BYTE *mem;
	PSecPkgInfoA info;

	if (pcPackages == NULL || ppPackageInfo == NULL)
		return SEC_E_INVALID_TOKEN;

	mem = (BYTE *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, total);
	if (mem == NULL)
		return SEC_E_INSUFFICIENT_MEMORY;

	info = (PSecPkgInfoA)mem;
	info->fCapabilities = SECPKG_FLAG_INTEGRITY | SECPKG_FLAG_PRIVACY |
	                      SECPKG_FLAG_CONNECTION | SECPKG_FLAG_STREAM;
	info->wVersion = 1;
	info->wRPCID = 0xFFFF;
	info->cbMaxToken = 16384;
	info->Name = (SEC_CHAR *)(mem + sizeof(SecPkgInfoA));
	info->Comment = info->Name + sizeof(pkg_name);
	memcpy(info->Name, pkg_name, sizeof(pkg_name));
	memcpy(info->Comment, pkg_comment, sizeof(pkg_comment));

	*pcPackages = 1;
	*ppPackageInfo = info;
	return SEC_E_OK;
}

static SECURITY_STATUS SEC_ENTRY sspi_AcquireCredentialsHandleA(
	SEC_CHAR *pszPrincipal,
	SEC_CHAR *pszPackage,
	unsigned long fCredentialUse,
	void *pvLogonId,
	void *pAuthData,
	SEC_GET_KEY_FN pGetKeyFn,
	void *pvGetKeyArgument,
	PCredHandle phCredential,
	PTimeStamp ptsExpiry)
{
	SCHANNEL_CRED_OBJ *cred;
	DWORD protos = SP_PROT_TLS1_CLIENT;

	(void)pszPrincipal;
	(void)pvLogonId;
	(void)pGetKeyFn;
	(void)pvGetKeyArgument;

	if (pszPackage == NULL || phCredential == NULL)
		return SEC_E_INVALID_TOKEN;
	if (!(fCredentialUse & SECPKG_CRED_OUTBOUND))
		return SEC_E_UNSUPPORTED_FUNCTION;
	if (_stricmp(pszPackage, UNISP_NAME_A) != 0)
		return SEC_E_SECPKG_NOT_FOUND;

	if (pAuthData != NULL) {
		PSCHANNEL_CRED sc = (PSCHANNEL_CRED)pAuthData;
		if (sc->dwVersion == SCHANNEL_CRED_VERSION) {
			protos = sc->grbitEnabledProtocols;
			/*
			 * wininet registers a second SSL2-only fallback entry in SecProviders[].
			 * Reject pure SSL2 so failed connections don't retry a dead fallback.
			 */
			if (protos == SP_PROT_SSL2_CLIENT)
				return SEC_E_ALGORITHM_MISMATCH;
		}
	}

	if (!ensure_tls_globals())
		return SEC_E_INTERNAL_ERROR;

	cred = (SCHANNEL_CRED_OBJ *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*cred));
	if (cred == NULL)
		return SEC_E_INSUFFICIENT_MEMORY;

	cred->magic = SCH_CRED_MAGIC;
	cred->protocols = protos;
	phCredential->dwUpper = SCHANNEL_HANDLE_UPPER;
	phCredential->dwLower = (ULONG_PTR)cred;

	if (ptsExpiry != NULL) {
		ptsExpiry->LowPart = 0xFFFFFFFFUL;
		ptsExpiry->HighPart = 0x7FFFFFFFL;
	}
	return SEC_E_OK;
}

static SECURITY_STATUS SEC_ENTRY sspi_FreeCredentialsHandle(PCredHandle phCredential)
{
	SCHANNEL_CRED_OBJ *cred;
	if (phCredential == NULL || phCredential->dwUpper != SCHANNEL_HANDLE_UPPER)
		return SEC_E_INVALID_HANDLE;
	cred = (SCHANNEL_CRED_OBJ *)(ULONG_PTR)phCredential->dwLower;
	if (cred != NULL && cred->magic == SCH_CRED_MAGIC) {
		cred->magic = 0;
		HeapFree(GetProcessHeap(), 0, cred);
	}
	phCredential->dwUpper = 0;
	phCredential->dwLower = 0;
	return SEC_E_OK;
}

static SECURITY_STATUS SEC_ENTRY sspi_DeleteSecurityContext(PCtxtHandle phContext)
{
	SCHANNEL_CTX_OBJ *c = get_ctx(phContext);
	if (c == NULL)
		return SEC_E_INVALID_HANDLE;

	if (c->peer_cert != NULL) {
		SchannelCertFree(&c->peer_cert->ctx);
		c->peer_cert = NULL;
	}
	mbedtls_ssl_free(&c->ssl);
	mbedtls_ssl_config_free(&c->conf);
	if (c->in_buf != NULL)
		HeapFree(GetProcessHeap(), 0, c->in_buf);
	if (c->out_buf != NULL)
		HeapFree(GetProcessHeap(), 0, c->out_buf);
	c->magic = 0;
	HeapFree(GetProcessHeap(), 0, c);
	phContext->dwUpper = 0;
	phContext->dwLower = 0;
	return SEC_E_OK;
}

static SECURITY_STATUS SEC_ENTRY sspi_FreeContextBuffer(void *pvContextBuffer)
{
	if (pvContextBuffer != NULL)
		HeapFree(GetProcessHeap(), 0, pvContextBuffer);
	return SEC_E_OK;
}

static SECURITY_STATUS emit_output_token(
	SCHANNEL_CTX_OBJ *c,
	unsigned long fContextReq,
	PSecBufferDesc pOutput)
{
	PSecBuffer out_tok = NULL;
	ULONG i;

	if (pOutput == NULL || c->out_len == 0)
		return SEC_E_OK;

	for (i = 0; i < pOutput->cBuffers; i++) {
		if (pOutput->pBuffers[i].BufferType == SECBUFFER_TOKEN ||
		    pOutput->pBuffers[i].BufferType == SECBUFFER_EMPTY) {
			out_tok = &pOutput->pBuffers[i];
			break;
		}
	}
	if (out_tok == NULL)
		return SEC_E_BUFFER_TOO_SMALL;

	if (fContextReq & ISC_REQ_ALLOCATE_MEMORY) {
		void *mem = HeapAlloc(GetProcessHeap(), 0, c->out_len);
		if (mem == NULL)
			return SEC_E_INSUFFICIENT_MEMORY;
		memcpy(mem, c->out_buf, c->out_len);
		out_tok->pvBuffer = mem;
		out_tok->cbBuffer = (unsigned long)c->out_len;
		out_tok->BufferType = SECBUFFER_TOKEN;
	} else {
		if (out_tok->pvBuffer == NULL || out_tok->cbBuffer < c->out_len)
			return SEC_E_BUFFER_TOO_SMALL;
		memcpy(out_tok->pvBuffer, c->out_buf, c->out_len);
		out_tok->cbBuffer = (unsigned long)c->out_len;
		out_tok->BufferType = SECBUFFER_TOKEN;
	}

	c->out_len = 0;
	return SEC_E_OK;
}

static SECURITY_STATUS SEC_ENTRY sspi_InitializeSecurityContextA(
	PCredHandle phCredential,
	PCtxtHandle phContext,
	SEC_CHAR *pszTargetName,
	unsigned long fContextReq,
	unsigned long Reserved1,
	unsigned long TargetDataRep,
	PSecBufferDesc pInput,
	unsigned long Reserved2,
	PCtxtHandle phNewContext,
	PSecBufferDesc pOutput,
	unsigned long *pfContextAttr,
	PTimeStamp ptsExpiry)
{
	SCHANNEL_CTX_OBJ *c;
	int ret;
	SECURITY_STATUS status;

	(void)Reserved1;
	(void)TargetDataRep;
	(void)Reserved2;

	if (pfContextAttr != NULL)
		*pfContextAttr = 0;
	if (ptsExpiry != NULL) {
		ptsExpiry->LowPart = 0xFFFFFFFFUL;
		ptsExpiry->HighPart = 0x7FFFFFFFL;
	}

	if (phContext == NULL) {
		if (phCredential == NULL || phCredential->dwUpper != SCHANNEL_HANDLE_UPPER || phNewContext == NULL)
			return SEC_E_INVALID_HANDLE;
		if (!ensure_tls_globals())
			return SEC_E_INTERNAL_ERROR;

		c = (SCHANNEL_CTX_OBJ *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*c));
		if (c == NULL)
			return SEC_E_INSUFFICIENT_MEMORY;
		c->magic = SCH_CTX_MAGIC;

		mbedtls_ssl_init(&c->ssl);
		mbedtls_ssl_config_init(&c->conf);

		ret = mbedtls_ssl_config_defaults(
			&c->conf,
			MBEDTLS_SSL_IS_CLIENT,
			MBEDTLS_SSL_TRANSPORT_STREAM,
			MBEDTLS_SSL_PRESET_DEFAULT);
		if (ret != 0) {
			mbedtls_ssl_free(&c->ssl);
			mbedtls_ssl_config_free(&c->conf);
			HeapFree(GetProcessHeap(), 0, c);
			return SEC_E_INTERNAL_ERROR;
		}

		/*
		 * Always offer TLS 1.2 + TLS 1.3 and negotiate HTTP/1.1 via ALPN.
		 * Use VERIFY_OPTIONAL so wininet can inspect cert errors via WinVerifyTrust.
		 */
		mbedtls_ssl_conf_min_tls_version(&c->conf, MBEDTLS_SSL_VERSION_TLS1_2);
		mbedtls_ssl_conf_max_tls_version(&c->conf, MBEDTLS_SSL_VERSION_TLS1_3);
		mbedtls_ssl_conf_ciphersuites(&c->conf, g_preferred_ciphersuites);
		mbedtls_ssl_conf_groups(&c->conf, g_preferred_groups);
		mbedtls_ssl_conf_authmode(&c->conf, MBEDTLS_SSL_VERIFY_OPTIONAL);
		mbedtls_ssl_conf_ca_chain(&c->conf, &g_ca_chain, NULL);
		mbedtls_ssl_conf_rng(&c->conf, mbedtls_ctr_drbg_random, &g_drbg);
		mbedtls_ssl_conf_alpn_protocols(&c->conf, g_alpn_list);

		ret = mbedtls_ssl_setup(&c->ssl, &c->conf);
		if (ret != 0) {
			mbedtls_ssl_free(&c->ssl);
			mbedtls_ssl_config_free(&c->conf);
			HeapFree(GetProcessHeap(), 0, c);
			return SEC_E_INTERNAL_ERROR;
		}

		if (pszTargetName != NULL && pszTargetName[0] != '\0') {
			strncpy(c->host_name, pszTargetName, sizeof(c->host_name) - 1);
			c->host_name[sizeof(c->host_name) - 1] = '\0';
			mbedtls_ssl_set_hostname(&c->ssl, c->host_name);
		}

		mbedtls_ssl_set_bio(&c->ssl, c, bio_send, bio_recv, NULL);

		phNewContext->dwUpper = SCHANNEL_HANDLE_UPPER;
		phNewContext->dwLower = (ULONG_PTR)c;
	} else {
		c = get_ctx(phContext);
		if (c == NULL)
			return SEC_E_INVALID_HANDLE;
		if (phNewContext != NULL)
			*phNewContext = *phContext;

		/* Append only the new tail of pInput[0] not yet ingested across INCOMPLETE_MESSAGE retries. */
		if (pInput != NULL) {
			ULONG i;
			for (i = 0; i < pInput->cBuffers; i++) {
				if (pInput->pBuffers[i].BufferType == SECBUFFER_TOKEN &&
				    pInput->pBuffers[i].pvBuffer != NULL &&
				    pInput->pBuffers[i].cbBuffer > 0) {
					const BYTE *src = (const BYTE *)pInput->pBuffers[i].pvBuffer;
					size_t total_len = pInput->pBuffers[i].cbBuffer;
					if (total_len > c->already_ingested) {
						size_t delta = total_len - c->already_ingested;
						if (!buf_append(&c->in_buf, &c->in_len, &c->in_cap,
						                src + c->already_ingested, delta))
							return SEC_E_INSUFFICIENT_MEMORY;
						c->already_ingested = total_len;
					}
					break;
				}
			}
		}
	}

	ret = mbedtls_ssl_handshake(&c->ssl);

	if (ret == 0) {
		c->handshake_done = TRUE;
		c->already_ingested = 0;

		if (c->peer_cert != NULL) {
			SchannelCertFree(&c->peer_cert->ctx);
			c->peer_cert = NULL;
		}
		c->peer_cert = build_cert_wrapper(
			mbedtls_ssl_get_peer_cert(&c->ssl),
			mbedtls_ssl_get_verify_result(&c->ssl),
			c->host_name);

		tls_log("[schannel] TLS connected host=%s proto=%s cipher=%s verify=0x%lx\n",
			c->host_name[0] ? c->host_name : "(none)",
			mbedtls_ssl_get_version(&c->ssl),
			mbedtls_ssl_get_ciphersuite(&c->ssl),
			(unsigned long)mbedtls_ssl_get_verify_result(&c->ssl));

		/* Report any unread post-handshake bytes (e.g., TLS 1.3 NewSessionTicket) as SECBUFFER_EXTRA. */
		if (pInput != NULL && c->in_len > 0) {
			ULONG i;
			for (i = 0; i < pInput->cBuffers; i++) {
				if (pInput->pBuffers[i].BufferType == SECBUFFER_EMPTY) {
					pInput->pBuffers[i].BufferType = SECBUFFER_EXTRA;
					pInput->pBuffers[i].cbBuffer = (unsigned long)c->in_len;
					pInput->pBuffers[i].pvBuffer = NULL;
					break;
				}
			}
			c->in_len = 0;
		}

		status = emit_output_token(c, fContextReq, pOutput);
		if (status != SEC_E_OK)
			return status;

		if (pfContextAttr != NULL) {
			*pfContextAttr = ISC_RET_SEQUENCE_DETECT | ISC_RET_REPLAY_DETECT |
			                 ISC_RET_CONFIDENTIALITY | ISC_RET_STREAM;
			if (fContextReq & ISC_REQ_ALLOCATE_MEMORY)
				*pfContextAttr |= ISC_RET_ALLOCATED_MEMORY;
		}
		return SEC_E_OK;
	}

	if (ret == MBEDTLS_ERR_SSL_WANT_READ || ret == MBEDTLS_ERR_SSL_WANT_WRITE) {
		if (c->out_len > 0) {
			/* Handshake emitted a flight to send; wininet will reset its recv buffer afterward. */
			c->already_ingested = 0;
			if (pInput != NULL && c->in_len > 0) {
				ULONG i;
				for (i = 0; i < pInput->cBuffers; i++) {
					if (pInput->pBuffers[i].BufferType == SECBUFFER_EMPTY) {
						pInput->pBuffers[i].BufferType = SECBUFFER_EXTRA;
						pInput->pBuffers[i].cbBuffer = (unsigned long)c->in_len;
						pInput->pBuffers[i].pvBuffer = NULL;
						break;
					}
				}
				c->in_len = 0;
			}
			status = emit_output_token(c, fContextReq, pOutput);
			if (status != SEC_E_OK)
				return status;
			if (pfContextAttr != NULL && (fContextReq & ISC_REQ_ALLOCATE_MEMORY))
				*pfContextAttr = ISC_RET_ALLOCATED_MEMORY;
			return SEC_I_CONTINUE_NEEDED;
		}
		return SEC_E_INCOMPLETE_MESSAGE;
	}

	tls_log("[schannel] handshake failed host=%s ret=-0x%04x\n",
		c->host_name[0] ? c->host_name : "(none)", -ret);
	return SEC_E_UNTRUSTED_ROOT;
}

static SECURITY_STATUS SEC_ENTRY sspi_QueryContextAttributesA(
	PCtxtHandle phContext,
	unsigned long ulAttribute,
	void *pBuffer)
{
	SCHANNEL_CTX_OBJ *c = get_ctx(phContext);
	if (c == NULL)
		return SEC_E_INVALID_HANDLE;
	if (pBuffer == NULL)
		return SEC_E_INVALID_TOKEN;

	switch (ulAttribute) {
	case SECPKG_ATTR_STREAM_SIZES: {
		SecPkgContext_StreamSizes *sz = (SecPkgContext_StreamSizes *)pBuffer;
		sz->cbHeader = SCHANNEL_STREAM_HEADER;
		sz->cbTrailer = SCHANNEL_STREAM_TRAILER;
		sz->cbMaximumMessage = SCHANNEL_MAX_MESSAGE;
		sz->cBuffers = 4;
		sz->cbBlockSize = 1;
		return SEC_E_OK;
	}
	case SECPKG_ATTR_CONNECTION_INFO: {
		SecPkgContext_ConnectionInfo *ci = (SecPkgContext_ConnectionInfo *)pBuffer;
		const char *cs = mbedtls_ssl_get_ciphersuite(&c->ssl);
		BOOL is_256 = (cs != NULL && (strstr(cs, "256") != NULL || strstr(cs, "CHACHA20") != NULL));
		memset(ci, 0, sizeof(*ci));
		/* Report TLS1_CLIENT so XP IE6 recognizes TLS and displays the padlock icon. */
		ci->dwProtocol = SP_PROT_TLS1_CLIENT;
		ci->aiCipher = is_256 ? CALG_AES_256 : CALG_AES_128;
		ci->dwCipherStrength = is_256 ? 256 : 128;
		ci->aiHash = CALG_SHA;
		ci->dwHashStrength = is_256 ? 384 : 256;
		ci->aiExch = CALG_RSA_KEYX;
		ci->dwExchStrength = 256;
		return SEC_E_OK;
	}
	case SECPKG_ATTR_REMOTE_CERT_CONTEXT: {
		PCCERT_CONTEXT *out = (PCCERT_CONTEXT *)pBuffer;
		if (c->peer_cert == NULL)
			return SEC_E_NO_CREDENTIALS;
		*out = SchannelCertDuplicate(&c->peer_cert->ctx);
		return (*out != NULL) ? SEC_E_OK : SEC_E_INTERNAL_ERROR;
	}
	case SECPKG_ATTR_ISSUER_LIST_EX: {
		SecPkgContext_IssuerListInfoEx *il = (SecPkgContext_IssuerListInfoEx *)pBuffer;
		il->aIssuers = NULL;
		il->cIssuers = 0;
		return SEC_E_OK;
	}
	default:
		return SEC_E_UNSUPPORTED_FUNCTION;
	}
}

static SECURITY_STATUS SEC_ENTRY sspi_EncryptMessage(
	PCtxtHandle phContext,
	unsigned long fQOP,
	PSecBufferDesc pMessage,
	unsigned long MessageSeqNo)
{
	SCHANNEL_CTX_OBJ *c = get_ctx(phContext);
	PSecBuffer hdr_buf = NULL, data_buf = NULL, trl_buf = NULL;
	ULONG i;
	size_t sent = 0, plain_len, cap_total;

	(void)fQOP;
	(void)MessageSeqNo;

	if (c == NULL || !c->handshake_done)
		return SEC_E_INVALID_HANDLE;
	if (pMessage == NULL || pMessage->pBuffers == NULL)
		return SEC_E_INVALID_TOKEN;

	for (i = 0; i < pMessage->cBuffers; i++) {
		PSecBuffer b = &pMessage->pBuffers[i];
		if (b->BufferType == SECBUFFER_DATA && data_buf == NULL)
			data_buf = b;
		else if ((b->BufferType == SECBUFFER_TOKEN || b->BufferType == SECBUFFER_STREAM_HEADER) && hdr_buf == NULL)
			hdr_buf = b;
		else if ((b->BufferType == SECBUFFER_TOKEN || b->BufferType == SECBUFFER_STREAM_TRAILER) && trl_buf == NULL)
			trl_buf = b;
	}
	if (hdr_buf == NULL || data_buf == NULL || hdr_buf->pvBuffer == NULL || data_buf->pvBuffer == NULL)
		return SEC_E_INVALID_TOKEN;

	plain_len = data_buf->cbBuffer;
	cap_total = hdr_buf->cbBuffer + plain_len + (trl_buf ? trl_buf->cbBuffer : 0);
	c->out_len = 0;

	while (sent < plain_len) {
		int ret = mbedtls_ssl_write(&c->ssl, (const unsigned char *)data_buf->pvBuffer + sent, plain_len - sent);
		if (ret < 0) {
			if (ret == MBEDTLS_ERR_SSL_WANT_WRITE)
				continue;
			return SEC_E_ENCRYPT_FAILURE;
		}
		sent += (size_t)ret;
	}

	if (c->out_len > cap_total || c->out_len < hdr_buf->cbBuffer)
		return SEC_E_BUFFER_TOO_SMALL;

	/*
	 * ssocket.cxx:3465 sends hdr_buf->pvBuffer with total length
	 * (Sizes.cbHeader + Buffers[1].cbBuffer + Buffers[2].cbBuffer).
	 */
	memcpy(hdr_buf->pvBuffer, c->out_buf, c->out_len);
	data_buf->cbBuffer = (unsigned long)(c->out_len - hdr_buf->cbBuffer);
	if (trl_buf != NULL)
		trl_buf->cbBuffer = 0;
	c->out_len = 0;
	return SEC_E_OK;
}

static SECURITY_STATUS SEC_ENTRY sspi_DecryptMessage(
	PCtxtHandle phContext,
	PSecBufferDesc pMessage,
	unsigned long MessageSeqNo,
	unsigned long *pfQOP)
{
	SCHANNEL_CTX_OBJ *c = get_ctx(phContext);
	BYTE *in_ptr;
	size_t in_len;
	size_t off = 0;

	(void)MessageSeqNo;
	if (pfQOP != NULL)
		*pfQOP = 0;

	if (c == NULL || !c->handshake_done)
		return SEC_E_INVALID_HANDLE;
	if (pMessage == NULL || pMessage->cBuffers < 4 || pMessage->pBuffers == NULL)
		return SEC_E_INVALID_TOKEN;
	if (pMessage->pBuffers[0].BufferType != SECBUFFER_DATA || pMessage->pBuffers[0].pvBuffer == NULL)
		return SEC_E_INVALID_TOKEN;

	in_ptr = (BYTE *)pMessage->pBuffers[0].pvBuffer;
	in_len = pMessage->pBuffers[0].cbBuffer;

	/*
	 * Skip any leading TLS 1.3 post-handshake control records (e.g. NewSessionTicket)
	 * already consumed on an earlier SEC_E_INCOMPLETE_MESSAGE call.
	 */
	if (c->decrypt_skip > in_len)
		c->decrypt_skip = 0;
	off = c->decrypt_skip;

	for (;;) {
		size_t avail = in_len - off;
		size_t rec_len;
		int ret;

		if (avail < 5) {
			/*
			 * Always return SEC_E_INCOMPLETE_MESSAGE when no plaintext was produced yet;
			 * ssocket.cxx:3046 exits Receive_Fsm with 0 bytes on SEC_E_OK + 0 plaintext.
			 */
			c->decrypt_skip = off;
			pMessage->pBuffers[1].BufferType = SECBUFFER_MISSING;
			pMessage->pBuffers[1].cbBuffer = (unsigned long)(5 - avail);
			return SEC_E_INCOMPLETE_MESSAGE;
		}

		rec_len = 5U + (((size_t)in_ptr[off + 3] << 8) | (size_t)in_ptr[off + 4]);
		if (avail < rec_len) {
			c->decrypt_skip = off;
			pMessage->pBuffers[1].BufferType = SECBUFFER_MISSING;
			pMessage->pBuffers[1].cbBuffer = (unsigned long)(rec_len - avail);
			return SEC_E_INCOMPLETE_MESSAGE;
		}

		c->in_len = 0;
		if (!buf_append(&c->in_buf, &c->in_len, &c->in_cap, in_ptr + off, rec_len))
			return SEC_E_INSUFFICIENT_MEMORY;

		ret = mbedtls_ssl_read(&c->ssl, c->plain_tmp, sizeof(c->plain_tmp));
		off += rec_len;
		c->in_len = 0;

		if (ret > 0) {
			size_t plain_len = (size_t)ret;
			c->decrypt_skip = 0;
			/* Plaintext always fits strictly inside the consumed TLS record(s). */
			if (5U + plain_len > off)
				return SEC_E_DECRYPT_FAILURE;
			memcpy(in_ptr + 5, c->plain_tmp, plain_len);

			pMessage->pBuffers[0].BufferType = SECBUFFER_STREAM_HEADER;
			pMessage->pBuffers[0].pvBuffer = in_ptr;
			pMessage->pBuffers[0].cbBuffer = 5;
			pMessage->pBuffers[1].BufferType = SECBUFFER_DATA;
			pMessage->pBuffers[1].pvBuffer = in_ptr + 5;
			pMessage->pBuffers[1].cbBuffer = (unsigned long)plain_len;
			pMessage->pBuffers[2].BufferType = SECBUFFER_STREAM_TRAILER;
			pMessage->pBuffers[2].pvBuffer = in_ptr + 5 + plain_len;
			pMessage->pBuffers[2].cbBuffer = (unsigned long)(off - 5 - plain_len);
			if (off < in_len) {
				pMessage->pBuffers[3].BufferType = SECBUFFER_EXTRA;
				pMessage->pBuffers[3].pvBuffer = in_ptr + off;
				pMessage->pBuffers[3].cbBuffer = (unsigned long)(in_len - off);
			} else {
				pMessage->pBuffers[3].BufferType = SECBUFFER_EMPTY;
				pMessage->pBuffers[3].pvBuffer = NULL;
				pMessage->pBuffers[3].cbBuffer = 0;
			}
			return SEC_E_OK;
		}

		if (ret == 0 || ret == MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY) {
			c->decrypt_skip = 0;
			pMessage->pBuffers[0].BufferType = SECBUFFER_STREAM_HEADER;
			pMessage->pBuffers[0].pvBuffer = in_ptr;
			pMessage->pBuffers[0].cbBuffer = 5;
			pMessage->pBuffers[1].BufferType = SECBUFFER_DATA;
			pMessage->pBuffers[1].pvBuffer = in_ptr + 5;
			pMessage->pBuffers[1].cbBuffer = 0;
			pMessage->pBuffers[2].BufferType = SECBUFFER_STREAM_TRAILER;
			pMessage->pBuffers[2].pvBuffer = in_ptr + 5;
			pMessage->pBuffers[2].cbBuffer = (unsigned long)(off - 5);
			pMessage->pBuffers[3].BufferType = SECBUFFER_EMPTY;
			pMessage->pBuffers[3].pvBuffer = NULL;
			pMessage->pBuffers[3].cbBuffer = 0;
			return SEC_I_CONTEXT_EXPIRED;
		}

		if (ret == MBEDTLS_ERR_SSL_WANT_READ || ret == MBEDTLS_ERR_SSL_RECEIVED_NEW_SESSION_TICKET) {
			c->out_len = 0;
			continue;
		}

		c->decrypt_skip = 0;
		tls_log("[schannel] decrypt failed ret=-0x%04x\n", -ret);
		return SEC_E_DECRYPT_FAILURE;
	}
}

static SecurityFunctionTableA g_sec_table_a = {
	SECURITY_SUPPORT_PROVIDER_INTERFACE_VERSION,
	sspi_EnumerateSecurityPackagesA,
	NULL, /* QueryCredentialsAttributesA */
	sspi_AcquireCredentialsHandleA,
	sspi_FreeCredentialsHandle,
	NULL, /* Reserved2 */
	sspi_InitializeSecurityContextA,
	NULL, /* AcceptSecurityContext */
	NULL, /* CompleteAuthToken */
	sspi_DeleteSecurityContext,
	NULL, /* ApplyControlToken */
	sspi_QueryContextAttributesA,
	NULL, /* ImpersonateSecurityContext */
	NULL, /* RevertSecurityContext */
	NULL, /* MakeSignature */
	NULL, /* VerifySignature */
	sspi_FreeContextBuffer,
	NULL, /* QuerySecurityPackageInfoA */
	(void *)sspi_EncryptMessage, /* Reserved3 == SealMessage */
	(void *)sspi_DecryptMessage, /* Reserved4 == UnsealMessage */
	NULL, /* ExportSecurityContext */
	NULL, /* ImportSecurityContextA */
	NULL, /* AddCredentialsA */
	NULL, /* Reserved8 */
	NULL, /* QuerySecurityContextToken */
	sspi_EncryptMessage,
	sspi_DecryptMessage,
	NULL  /* SetContextAttributesA */
};

PSecurityFunctionTableA SEC_ENTRY InitSecurityInterfaceA(void)
{
	return &g_sec_table_a;
}

PSecurityFunctionTableW SEC_ENTRY InitSecurityInterfaceW(void)
{
	return NULL;
}

/* secinit.cxx requires these two legacy exports to be non-NULL at LoadLibrary time. */
BOOL WINAPI SslCrackCertificate(
	PUCHAR pbCertificate,
	DWORD cbCertificate,
	DWORD dwFlags,
	PX509Certificate *ppCertificate)
{
	(void)pbCertificate;
	(void)cbCertificate;
	(void)dwFlags;
	if (ppCertificate != NULL)
		*ppCertificate = NULL;
	return FALSE;
}

VOID WINAPI SslFreeCertificate(PX509Certificate pCertificate)
{
	(void)pCertificate;
}

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
	(void)hinst;
	(void)reserved;
	if (reason == DLL_PROCESS_ATTACH) {
		DisableThreadLibraryCalls(hinst);
		InitializeCriticalSection(&g_init_lock);
	} else if (reason == DLL_PROCESS_DETACH) {
		if (g_tls_initialized) {
			mbedtls_x509_crt_free(&g_ca_chain);
			mbedtls_ctr_drbg_free(&g_drbg);
			mbedtls_entropy_free(&g_entropy);
			mbedtls_psa_crypto_free();
			mbedtls_threading_free_alt();
			g_tls_initialized = FALSE;
		}
		DeleteCriticalSection(&g_init_lock);
	}
	return TRUE;
}
