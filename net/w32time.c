#define _WIN32_WINNT 0x0501
#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <winsock2.h>
#include <w32timep.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>

#define W32TIME_PARAMS_KEY  L"SYSTEM\\CurrentControlSet\\Services\\W32Time\\Parameters"
#define W32TIME_NTPCLI_KEY  L"SYSTEM\\CurrentControlSet\\Services\\W32Time\\TimeProviders\\NtpClient"
#define DEFAULT_NTP_SERVER  L"time.windows.com,0x1"
#define DEFAULT_POLL_SECS   604800UL

/* Seconds between Windows FILETIME epoch (1601-01-01) and NTP epoch (1900-01-01). */
#define NTP_TO_FILETIME_SECS 9435484800ULL
#define SE_SYSTEMTIME_PRIVILEGE 12UL

extern LONG WINAPI RtlAdjustPrivilege(ULONG Privilege, BOOLEAN Enable, BOOLEAN CurrentThread, BOOLEAN *Enabled);

static uint32_t read_be32(const unsigned char *p)
{
	return ((uint32_t)p[0] << 24) |
	       ((uint32_t)p[1] << 16) |
	       ((uint32_t)p[2] << 8)  |
	       ((uint32_t)p[3]);
}

static void read_ntp_server_reg(WCHAR *out, DWORD cch)
{
	HKEY hk;
	DWORD type = 0, cb = cch * sizeof(WCHAR);

	if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, W32TIME_PARAMS_KEY, 0, KEY_READ, &hk) == ERROR_SUCCESS) {
		if (RegQueryValueExW(hk, L"NtpServer", NULL, &type, (LPBYTE)out, &cb) == ERROR_SUCCESS &&
		    (type == REG_SZ || type == REG_EXPAND_SZ) && cb >= sizeof(WCHAR) && out[0] != L'\0') {
			out[cch - 1] = L'\0';
			RegCloseKey(hk);
			return;
		}
		RegCloseKey(hk);
	}
	wcsncpy(out, DEFAULT_NTP_SERVER, cch - 1);
	out[cch - 1] = L'\0';
}

static DWORD read_poll_interval_reg(void)
{
	HKEY hk;
	DWORD type = 0, val = DEFAULT_POLL_SECS, cb = sizeof(val);

	if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, W32TIME_NTPCLI_KEY, 0, KEY_READ, &hk) == ERROR_SUCCESS) {
		if (RegQueryValueExW(hk, L"SpecialPollInterval", NULL, &type, (LPBYTE)&val, &cb) == ERROR_SUCCESS &&
		    type == REG_DWORD && val > 0) {
			RegCloseKey(hk);
			return val;
		}
		RegCloseKey(hk);
	}
	return DEFAULT_POLL_SECS;
}

static void save_sync_status(const WCHAR *server, uint64_t ft_sync, DWORD err)
{
	HKEY hk;
	if (RegCreateKeyExW(HKEY_LOCAL_MACHINE, W32TIME_PARAMS_KEY, 0, NULL,
	                    REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &hk, NULL) != ERROR_SUCCESS)
		return;
	if (server != NULL && server[0] != L'\0') {
		RegSetValueExW(hk, L"LastSyncServer", 0, REG_SZ,
			(const BYTE *)server, (DWORD)((wcslen(server) + 1) * sizeof(WCHAR)));
	}
	if (ft_sync != 0) {
		RegSetValueExW(hk, L"LastSyncTime", 0, REG_BINARY,
			(const BYTE *)&ft_sync, sizeof(ft_sync));
	}
	RegSetValueExW(hk, L"LastSyncError", 0, REG_DWORD, (const BYTE *)&err, sizeof(err));
	RegCloseKey(hk);
}

static void load_sync_status(WCHAR *server, DWORD cch, uint64_t *ft_sync, DWORD *err)
{
	HKEY hk;
	DWORD type, cb;

	server[0] = L'\0';
	*ft_sync = 0;
	*err = 0;

	if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, W32TIME_PARAMS_KEY, 0, KEY_READ, &hk) != ERROR_SUCCESS)
		return;

	cb = cch * sizeof(WCHAR);
	if (RegQueryValueExW(hk, L"LastSyncServer", NULL, &type, (LPBYTE)server, &cb) != ERROR_SUCCESS ||
	    type != REG_SZ)
		server[0] = L'\0';
	else
		server[cch - 1] = L'\0';

	cb = sizeof(*ft_sync);
	if (RegQueryValueExW(hk, L"LastSyncTime", NULL, &type, (LPBYTE)ft_sync, &cb) != ERROR_SUCCESS ||
	    type != REG_BINARY || cb != sizeof(*ft_sync))
		*ft_sync = 0;

	cb = sizeof(*err);
	if (RegQueryValueExW(hk, L"LastSyncError", NULL, &type, (LPBYTE)err, &cb) != ERROR_SUCCESS ||
	    type != REG_DWORD)
		*err = 0;

	RegCloseKey(hk);
}

static DWORD query_sntp_host(const char *host, uint64_t *out_ft)
{
	struct hostent *he;
	SOCKET s;
	struct sockaddr_in dst;
	unsigned char req[48], rep[64];
	int attempt;
	DWORD last_err = ERROR_TIMEOUT;

	he = gethostbyname(host);
	if (he == NULL || he->h_addr_list == NULL || he->h_addr_list[0] == NULL)
		return ERROR_HOST_UNREACHABLE;

	memset(&dst, 0, sizeof(dst));
	dst.sin_family = AF_INET;
	dst.sin_port = htons(123);
	memcpy(&dst.sin_addr, he->h_addr_list[0], 4);

	s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (s == INVALID_SOCKET)
		return (DWORD)WSAGetLastError();

	for (attempt = 0; attempt < 2; attempt++) {
		fd_set rfds;
		struct timeval tv;
		int sel, rlen;

		memset(req, 0, sizeof(req));
		req[0] = 0x23; /* LI=0, VN=4, Mode=3 (client) */

		if (sendto(s, (const char *)req, sizeof(req), 0, (struct sockaddr *)&dst, sizeof(dst)) != sizeof(req)) {
			last_err = (DWORD)WSAGetLastError();
			continue;
		}

		FD_ZERO(&rfds);
		FD_SET(s, &rfds);
		tv.tv_sec = 4;
		tv.tv_usec = 0;

		sel = select(0, &rfds, NULL, NULL, &tv);
		if (sel <= 0) {
			last_err = ERROR_TIMEOUT;
			continue;
		}

		rlen = recvfrom(s, (char *)rep, sizeof(rep), 0, NULL, NULL);
		if (rlen >= 48) {
			unsigned char mode = rep[0] & 0x07;
			unsigned char stratum = rep[1];
			uint32_t ntp_sec = read_be32(rep + 40);
			uint32_t ntp_frac = read_be32(rep + 44);
			if ((mode == 4 || mode == 5) && stratum > 0 && ntp_sec > 2208988800UL) {
				*out_ft = ((uint64_t)ntp_sec + NTP_TO_FILETIME_SECS) * 10000000ULL +
				          (((uint64_t)ntp_frac * 10000000ULL) >> 32);
				closesocket(s);
				return ERROR_SUCCESS;
			}
		}
		last_err = ERROR_INVALID_DATA;
	}

	closesocket(s);
	return last_err;
}

HRESULT WINAPI W32TimeQueryConfig(
	DWORD dwProperty,
	DWORD *pdwType,
	BYTE *pbConfig,
	DWORD *pdwSize)
{
	if (pdwSize == NULL)
		return E_INVALIDARG;

	if (dwProperty == W32TIME_CONFIG_MANUAL_PEER_LIST) {
		WCHAR srv[256];
		DWORD need;
		read_ntp_server_reg(srv, 256);
		need = (DWORD)((wcslen(srv) + 1) * sizeof(WCHAR));
		if (pdwType != NULL)
			*pdwType = REG_SZ;
		if (pbConfig == NULL || *pdwSize < need) {
			*pdwSize = need;
			return HRESULT_FROM_WIN32(ERROR_MORE_DATA);
		}
		memcpy(pbConfig, srv, need);
		*pdwSize = need;
		return S_OK;
	}

	if (dwProperty == W32TIME_CONFIG_SPECIAL_POLL_INTERVAL) {
		DWORD val = read_poll_interval_reg();
		if (pdwType != NULL)
			*pdwType = REG_DWORD;
		if (pbConfig == NULL || *pdwSize < sizeof(DWORD)) {
			*pdwSize = sizeof(DWORD);
			return HRESULT_FROM_WIN32(ERROR_MORE_DATA);
		}
		memcpy(pbConfig, &val, sizeof(DWORD));
		*pdwSize = sizeof(DWORD);
		return S_OK;
	}

	return HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);
}

HRESULT WINAPI W32TimeSetConfig(
	DWORD dwProperty,
	DWORD dwType,
	BYTE *pbConfig,
	DWORD dwSize)
{
	HKEY hk;
	LONG rc;

	if (pbConfig == NULL || dwSize == 0)
		return E_INVALIDARG;

	if (dwProperty == W32TIME_CONFIG_MANUAL_PEER_LIST) {
		rc = RegCreateKeyExW(HKEY_LOCAL_MACHINE, W32TIME_PARAMS_KEY, 0, NULL,
		                     REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &hk, NULL);
		if (rc != ERROR_SUCCESS)
			return HRESULT_FROM_WIN32(rc);
		rc = RegSetValueExW(hk, L"NtpServer", 0, dwType ? dwType : REG_SZ, pbConfig, dwSize);
		RegCloseKey(hk);
		return (rc == ERROR_SUCCESS) ? S_OK : HRESULT_FROM_WIN32(rc);
	}

	if (dwProperty == W32TIME_CONFIG_SPECIAL_POLL_INTERVAL) {
		rc = RegCreateKeyExW(HKEY_LOCAL_MACHINE, W32TIME_NTPCLI_KEY, 0, NULL,
		                     REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &hk, NULL);
		if (rc != ERROR_SUCCESS)
			return HRESULT_FROM_WIN32(rc);
		rc = RegSetValueExW(hk, L"SpecialPollInterval", 0, REG_DWORD, pbConfig, dwSize);
		RegCloseKey(hk);
		return (rc == ERROR_SUCCESS) ? S_OK : HRESULT_FROM_WIN32(rc);
	}

	return HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);
}

DWORD WINAPI W32TimeSyncNow(
	const WCHAR *wszServer,
	unsigned long ulWaitFlag,
	unsigned long ulFlags)
{
	WSADATA wsa;
	WCHAR peer_list[256];
	WCHAR host_w[128];
	char host_a[128];
	const WCHAR *p;
	uint64_t ft_val = 0;
	DWORD err = ERROR_TIMEOUT;
	FILETIME ft;
	SYSTEMTIME st;
	BOOLEAN was_priv = FALSE;

	(void)wszServer;
	(void)ulWaitFlag;
	(void)ulFlags;

	read_ntp_server_reg(peer_list, 256);

	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
		return ERROR_NETWORK_UNREACHABLE;

	/* Try each space-separated peer in NtpServer, stripping any ",0x..." flags. */
	p = peer_list;
	host_w[0] = L'\0';
	while (*p != L'\0') {
		size_t i = 0;
		while (*p == L' ' || *p == L'\t')
			p++;
		if (*p == L'\0')
			break;
		while (*p != L'\0' && *p != L' ' && *p != L'\t' && *p != L',' && i + 1 < 128) {
			host_w[i] = *p;
			host_a[i] = (char)(*p & 0x7F);
			i++;
			p++;
		}
		host_w[i] = L'\0';
		host_a[i] = '\0';
		while (*p != L'\0' && *p != L' ' && *p != L'\t')
			p++;

		if (i == 0)
			continue;

		err = query_sntp_host(host_a, &ft_val);
		if (err == ERROR_SUCCESS)
			break;
	}

	WSACleanup();

	if (err != ERROR_SUCCESS) {
		save_sync_status(host_w[0] ? host_w : peer_list, 0, (DWORD)HRESULT_FROM_WIN32(err));
		return ResyncResult_NoData;
	}

	ft.dwLowDateTime = (DWORD)(ft_val & 0xFFFFFFFFULL);
	ft.dwHighDateTime = (DWORD)(ft_val >> 32);
	if (!FileTimeToSystemTime(&ft, &st)) {
		save_sync_status(host_w, 0, (DWORD)E_FAIL);
		return ResyncResult_NoData;
	}

	RtlAdjustPrivilege(SE_SYSTEMTIME_PRIVILEGE, TRUE, FALSE, &was_priv);
	if (!SetSystemTime(&st)) {
		DWORD se = GetLastError();
		save_sync_status(host_w, 0, (DWORD)HRESULT_FROM_WIN32(se));
		return se;
	}

	save_sync_status(host_w, ft_val, 0);
	return ResyncResult_Success;
}

DWORD WINAPI W32TimeQueryNTPProviderStatus(
	LPCWSTR pwszServer,
	DWORD dwFlags,
	LPWSTR pwszProvider,
	W32TIME_NTP_PROVIDER_DATA **ppNTPProviderData)
{
	WCHAR srv[256], last_srv[256];
	uint64_t last_sync = 0;
	DWORD last_err = 0;
	DWORD poll_secs;
	size_t name_bytes, total_bytes;
	BYTE *mem;
	W32TIME_NTP_PROVIDER_DATA *pd;
	W32TIME_NTP_PEER_INFO *pi;
	WCHAR *name_dst;

	(void)pwszServer;
	(void)dwFlags;
	(void)pwszProvider;

	if (ppNTPProviderData == NULL)
		return ERROR_INVALID_PARAMETER;

	read_ntp_server_reg(srv, 256);
	load_sync_status(last_srv, 256, &last_sync, &last_err);
	poll_secs = read_poll_interval_reg();

	/* Return the configured peer name so timedate.cpl's ComparePeers() matches it. */
	if (srv[0] == L'\0' && last_srv[0] != L'\0')
		wcsncpy(srv, last_srv, 255);
	srv[255] = L'\0';

	name_bytes = (wcslen(srv) + 1) * sizeof(WCHAR);
	total_bytes = sizeof(W32TIME_NTP_PROVIDER_DATA) + sizeof(W32TIME_NTP_PEER_INFO) + name_bytes;

	mem = (BYTE *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, total_bytes);
	if (mem == NULL)
		return ERROR_OUTOFMEMORY;

	pd = (W32TIME_NTP_PROVIDER_DATA *)mem;
	pi = (W32TIME_NTP_PEER_INFO *)(mem + sizeof(W32TIME_NTP_PROVIDER_DATA));
	name_dst = (WCHAR *)(mem + sizeof(W32TIME_NTP_PROVIDER_DATA) + sizeof(W32TIME_NTP_PEER_INFO));
	memcpy(name_dst, srv, name_bytes);

	pd->ulSize = sizeof(*pd);
	pd->ulError = last_err;
	pd->ulErrorMsgId = 0;
	pd->cPeerInfo = 1;
	pd->pPeerInfo = pi;

	pi->ulSize = sizeof(*pi);
	pi->ulResolveAttempts = (last_err == 0) ? 0 : 1;
	pi->u64TimeRemaining = (uint64_t)poll_secs * 10000000ULL;
	pi->u64LastSuccessfulSync = last_sync;
	pi->ulLastSyncError = last_err;
	pi->ulLastSyncErrorMsgId = 0;
	pi->ulValidDataCounter = (last_sync != 0) ? 1 : 0;
	pi->ulAuthTypeMsgId = 0;
	pi->wszUniqueName = name_dst;
	pi->ulMode = 3;
	pi->ulStratum = 2;
	pi->ulReachability = (last_sync != 0) ? 0xFF : 0;
	pi->ulPeerPollInterval = 10;
	pi->ulHostPollInterval = 10;

	*ppNTPProviderData = pd;
	return ERROR_SUCCESS;
}

void WINAPI W32TimeBufferFree(LPVOID pvBuffer)
{
	if (pvBuffer != NULL)
		HeapFree(GetProcessHeap(), 0, pvBuffer);
}

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
	(void)reserved;
	if (reason == DLL_PROCESS_ATTACH)
		DisableThreadLibraryCalls(hinst);
	return TRUE;
}
