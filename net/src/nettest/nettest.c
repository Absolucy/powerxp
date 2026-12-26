// End-to-end networking verification tool for Windows XP SP1 PowerPC.
// Tests: GetAdaptersInfo/DHCP lease, ICMP Echo (icmp.dll), DNS (gethostbyname +
// getaddrinfo + hosts), and bidirectional TCP/HTTP via Winsock 2.

#define WIN32_LEAN_AND_MEAN
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>
#include <ipexport.h>
#include <icmpapi.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_serial = 0;

static void tlog(const char *fmt, ...) {
	char a[512];
	va_list ap;
	int n;

	va_start(ap, fmt);
	n = _vsnprintf(a, sizeof(a) - 1, fmt, ap);
	va_end(ap);
	if (n < 0 || n >= (int)sizeof(a) - 1) n = (int)sizeof(a) - 1;
	a[n] = '\0';
	if (g_serial) {
		WCHAR w[512];
		UNICODE_STRING u;
		int i;
		for (i = 0; i < n; i++) w[i] = (WCHAR)(UCHAR)a[i];
		w[n] = L'\0';
		u.Buffer = w;
		u.Length = (USHORT)(n * sizeof(WCHAR));
		u.MaximumLength = (USHORT)((n + 1) * sizeof(WCHAR));
		NtDisplayString(&u);
	}
	fputs(a, stdout);
	fflush(stdout);
}

static int test_adapters(char *gw_out, size_t gw_cap) {
	PIP_ADAPTER_INFO ads = NULL, ad;
	ULONG len = 0;
	DWORD err;
	int found = 0;

	gw_out[0] = '\0';
	err = GetAdaptersInfo(NULL, &len);
	if (err == ERROR_BUFFER_OVERFLOW && len > 0) {
		ads = (PIP_ADAPTER_INFO)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, len);
		if (ads) err = GetAdaptersInfo(ads, &len);
	}
	if (err != ERROR_SUCCESS || !ads) {
		tlog("[nettest] FAIL GetAdaptersInfo err=%lu\n", err);
		if (ads) HeapFree(GetProcessHeap(), 0, ads);
		return 0;
	}
	for (ad = ads; ad; ad = ad->Next) {
		tlog("[nettest] adapter %s ip=%s mask=%s gw=%s dhcp=%u\n",
			ad->AdapterName,
			ad->IpAddressList.IpAddress.String,
			ad->IpAddressList.IpMask.String,
			ad->GatewayList.IpAddress.String,
			ad->DhcpEnabled);
		if (ad->IpAddressList.IpAddress.String[0] &&
			strcmp(ad->IpAddressList.IpAddress.String, "0.0.0.0") != 0) {
			found = 1;
			if (!gw_out[0] && ad->GatewayList.IpAddress.String[0]) {
				strncpy(gw_out, ad->GatewayList.IpAddress.String, gw_cap - 1);
				gw_out[gw_cap - 1] = '\0';
			}
		}
	}
	HeapFree(GetProcessHeap(), 0, ads);
	return found;
}

static int test_icmp(const char *target_ip) {
	HANDLE hIcmp;
	DWORD ip = inet_addr(target_ip);
	char send_buf[32] = "xp-ppc-icmp-ping-payload-123456";
	BYTE reply_buf[sizeof(ICMP_ECHO_REPLY) + 64];
	DWORD count;

	hIcmp = IcmpCreateFile();
	if (hIcmp == INVALID_HANDLE_VALUE) {
		tlog("[nettest] FAIL IcmpCreateFile err=%lu\n", GetLastError());
		return 0;
	}
	count = IcmpSendEcho(hIcmp, ip, send_buf, (WORD)sizeof(send_buf), NULL, reply_buf, sizeof(reply_buf), 3000);
	IcmpCloseHandle(hIcmp);
	if (count == 0) {
		tlog("[nettest] FAIL IcmpSendEcho(%s) err=%lu\n", target_ip, GetLastError());
		return 0;
	}
	{
		PICMP_ECHO_REPLY rep = (PICMP_ECHO_REPLY)reply_buf;
		struct in_addr a;
		a.s_addr = rep->Address;
		tlog("[nettest] ICMP OK from=%s status=%lu rtt=%lums bytes=%u\n",
			inet_ntoa(a), rep->Status, rep->RoundTripTime, rep->DataSize);
		return rep->Status == IP_SUCCESS;
	}
}

static int test_dns(const char *host) {
	struct hostent *he;
	struct addrinfo hints, *res = NULL;
	int rc;

	he = gethostbyname("localhost");
	if (!he || !he->h_addr_list || !he->h_addr_list[0]) {
		tlog("[nettest] FAIL gethostbyname(localhost) wsa=%d\n", WSAGetLastError());
		return 0;
	}
	tlog("[nettest] hosts OK localhost -> %s\n", inet_ntoa(*(struct in_addr *)he->h_addr_list[0]));

	he = gethostbyname(host);
	if (!he || !he->h_addr_list || !he->h_addr_list[0]) {
		tlog("[nettest] FAIL gethostbyname(%s) wsa=%d\n", host, WSAGetLastError());
		return 0;
	}
	tlog("[nettest] DNS gethostbyname OK %s -> %s\n", host, inet_ntoa(*(struct in_addr *)he->h_addr_list[0]));

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	rc = getaddrinfo(host, "80", &hints, &res);
	if (rc != 0 || !res) {
		tlog("[nettest] FAIL getaddrinfo(%s) rc=%d\n", host, rc);
		return 0;
	}
	{
		struct sockaddr_in *sin = (struct sockaddr_in *)res->ai_addr;
		tlog("[nettest] DNS getaddrinfo OK %s -> %s\n", host, inet_ntoa(sin->sin_addr));
	}
	freeaddrinfo(res);
	return 1;
}

static int test_tcp_http(const char *host_ip, int port) {
	SOCKET s;
	struct sockaddr_in sa;
	char req[256], resp[1024];
	int n, total = 0;

	s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (s == INVALID_SOCKET) {
		tlog("[nettest] FAIL socket() wsa=%d\n", WSAGetLastError());
		return 0;
	}
	memset(&sa, 0, sizeof(sa));
	sa.sin_family = AF_INET;
	sa.sin_port = htons((u_short)port);
	sa.sin_addr.s_addr = inet_addr(host_ip);

	if (connect(s, (struct sockaddr *)&sa, sizeof(sa)) == SOCKET_ERROR) {
		tlog("[nettest] FAIL connect(%s:%d) wsa=%d\n", host_ip, port, WSAGetLastError());
		closesocket(s);
		return 0;
	}

	_snprintf(req, sizeof(req),
		"GET /xp-ppc-net-test HTTP/1.0\r\nHost: %s:%d\r\nUser-Agent: XP-PPC-NetTest/1.0\r\n\r\n",
		host_ip, port);
	if (send(s, req, (int)strlen(req), 0) == SOCKET_ERROR) {
		tlog("[nettest] FAIL send() wsa=%d\n", WSAGetLastError());
		closesocket(s);
		return 0;
	}

	while (total < (int)sizeof(resp) - 1) {
		n = recv(s, resp + total, (int)sizeof(resp) - 1 - total, 0);
		if (n <= 0) break;
		total += n;
	}
	resp[total] = '\0';
	closesocket(s);

	if (strstr(resp, "200 OK") && strstr(resp, "XP_PPC_NETWORK_ALIVE")) {
		tlog("[nettest] TCP/HTTP OK %s:%d (%d bytes, payload verified)\n", host_ip, port, total);
		return 1;
	}
	tlog("[nettest] FAIL TCP/HTTP %s:%d (%d bytes): %.80s\n", host_ip, port, total, resp);
	return 0;
}

int main(int argc, char **argv) {
	WSADATA wsa;
	char gw[64];
	int port = 18080;
	const char *dns_host = "example.com";
	int ok_ip = 0, ok_icmp = 0, ok_dns = 0, ok_tcp = 0;
	int wait_ms;

	int i;
	for (i = 1; i < argc; i++) {
		if (_stricmp(argv[i], "/serial") == 0) g_serial = 1;
		else if (port == 18080 && atoi(argv[i]) > 0) port = atoi(argv[i]);
		else dns_host = argv[i];
	}

	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
		tlog("[nettest] FAIL WSAStartup\n");
		return 1;
	}

	// Wait up to 10s for background dhcpc.exe to finish acquiring a lease.
	for (wait_ms = 0; wait_ms < 10000; wait_ms += 500) {
		ok_ip = test_adapters(gw, sizeof(gw));
		if (ok_ip) break;
		Sleep(500);
	}
	if (!gw[0]) strcpy(gw, "10.0.2.2");

	if (ok_ip) {
		ok_icmp = test_icmp(gw);
		ok_dns = test_dns(dns_host);
		ok_tcp = test_tcp_http(gw, port);
	}

	tlog("[nettest] SUMMARY ip=%d icmp=%d dns=%d tcp=%d -> %s\n",
		ok_ip, ok_icmp, ok_dns, ok_tcp,
		(ok_ip && ok_icmp && ok_dns && ok_tcp) ? "ALL PASS" : "FAIL");
	WSACleanup();
	return (ok_ip && ok_icmp && ok_dns && ok_tcp) ? 0 : 1;
}
