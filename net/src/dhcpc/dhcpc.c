// Standalone RFC 2131 DHCPv4 client for Windows XP SP1 PowerPC.
// Acquires or releases leases for DHCP-enabled Ethernet adapters via tcpip.sys
// (IOCTL_IP_SET_DHCP_INTERFACE + IOCTL_IP_SET_ADDRESS) and iphlpapi.dll.

#define WIN32_LEAN_AND_MEAN
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <winsock2.h>
#include <windows.h>
#include <iphlpapi.h>
#include <ntddip.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DHCP_SERVER_PORT 67
#define DHCP_CLIENT_PORT 68
#define DHCP_MAGIC_0     99
#define DHCP_MAGIC_1     130
#define DHCP_MAGIC_2     83
#define DHCP_MAGIC_3     99

#define DHCP_MSG_DISCOVER 1
#define DHCP_MSG_OFFER    2
#define DHCP_MSG_REQUEST  3
#define DHCP_MSG_DECLINE  4
#define DHCP_MSG_ACK      5
#define DHCP_MSG_NAK      6
#define DHCP_MSG_RELEASE  7

#pragma pack(push, 1)
typedef struct _DHCP_PACKET {
	BYTE  op;
	BYTE  htype;
	BYTE  hlen;
	BYTE  hops;
	DWORD xid;
	WORD  secs;
	WORD  flags;
	DWORD ciaddr;
	DWORD yiaddr;
	DWORD siaddr;
	DWORD giaddr;
	BYTE  chaddr[16];
	BYTE  sname[64];
	BYTE  file[128];
	BYTE  magic[4];
	BYTE  options[308];
} DHCP_PACKET;
#pragma pack(pop)

typedef struct _DHCP_LEASE {
	DWORD ip;
	DWORD mask;
	DWORD gateway;
	DWORD server_id;
	DWORD dns[4];
	int   dns_count;
	DWORD lease_time;
	char  domain[128];
} DHCP_LEASE;

static int g_quiet = 0;

static void serial_log(const char *fmt, ...) {
	char a[256];
	WCHAR w[256];
	UNICODE_STRING u;
	va_list ap;
	int n, i;

	va_start(ap, fmt);
	n = _vsnprintf(a, sizeof(a) - 1, fmt, ap);
	va_end(ap);
	if (n < 0 || n >= (int)sizeof(a) - 1) n = (int)sizeof(a) - 1;
	a[n] = '\0';
	for (i = 0; i < n; i++) w[i] = (WCHAR)(UCHAR)a[i];
	w[n] = L'\0';
	u.Buffer = w;
	u.Length = (USHORT)(n * sizeof(WCHAR));
	u.MaximumLength = (USHORT)((n + 1) * sizeof(WCHAR));
	NtDisplayString(&u);
	if (!g_quiet) {
		fputs(a, stdout);
		fflush(stdout);
	}
}

static void fmt_ip(DWORD ip_net, char *out, size_t cap) {
	const BYTE *b = (const BYTE *)&ip_net;
	_snprintf(out, cap, "%u.%u.%u.%u", b[0], b[1], b[2], b[3]);
	out[cap - 1] = '\0';
}

static HANDLE open_ip_device(void) {
	OBJECT_ATTRIBUTES oa;
	IO_STATUS_BLOCK iosb;
	UNICODE_STRING name;
	HANDLE h = NULL;
	NTSTATUS st;

	RtlInitUnicodeString(&name, DD_IP_DEVICE_NAME);
	InitializeObjectAttributes(&oa, &name, OBJ_CASE_INSENSITIVE, NULL, NULL);
	st = NtCreateFile(
		&h,
		SYNCHRONIZE | FILE_READ_DATA | FILE_WRITE_DATA,
		&oa,
		&iosb,
		NULL,
		FILE_ATTRIBUTE_NORMAL,
		FILE_SHARE_READ | FILE_SHARE_WRITE,
		FILE_OPEN_IF,
		0,
		NULL,
		0);
	if (!NT_SUCCESS(st)) {
		serial_log("[dhcpc] open %ws failed 0x%08lx\n", DD_IP_DEVICE_NAME, (ULONG)st);
		return NULL;
	}
	return h;
}

static NTSTATUS ip_set_dhcp_interface(HANDLE hIp, ULONG nte_context) {
	IO_STATUS_BLOCK iosb;
	IP_SET_DHCP_INTERFACE_REQUEST req;
	NTSTATUS st;

	req.Context = nte_context;
	st = NtDeviceIoControlFile(
		hIp, NULL, NULL, NULL, &iosb,
		IOCTL_IP_SET_DHCP_INTERFACE,
		&req, sizeof(req),
		NULL, 0);
	if (st == STATUS_PENDING) {
		NtWaitForSingleObject(hIp, TRUE, NULL);
		st = iosb.Status;
	} else if (st == STATUS_SUCCESS) {
		st = iosb.Status;
	}
	return st;
}

static NTSTATUS ip_set_address(HANDLE hIp, USHORT nte_context, DWORD ip_net, DWORD mask_net) {
	IO_STATUS_BLOCK iosb;
	IP_SET_ADDRESS_REQUEST req;
	NTSTATUS st;

	req.Context = nte_context;
	req.Address = ip_net;
	req.SubnetMask = mask_net;
	st = NtDeviceIoControlFile(
		hIp, NULL, NULL, NULL, &iosb,
		IOCTL_IP_SET_ADDRESS,
		&req, sizeof(req),
		NULL, 0);
	if (st == STATUS_PENDING) {
		NtWaitForSingleObject(hIp, TRUE, NULL);
		st = iosb.Status;
	} else if (st == STATUS_SUCCESS) {
		st = iosb.Status;
	}
	return st;
}

static DWORD read_nte_context_from_reg(const char *adapter_name) {
	char path[256];
	HKEY hKey = NULL;
	char buf[128];
	DWORD sz = sizeof(buf), type = 0;
	DWORD ctx = 0;

	_snprintf(path, sizeof(path),
		"SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters\\Interfaces\\%s",
		adapter_name);
	if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_READ, &hKey) != ERROR_SUCCESS)
		return 0;
	if (RegQueryValueExA(hKey, "NTEContextList", NULL, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && sz > 0) {
		buf[sizeof(buf) - 1] = '\0';
		ctx = (DWORD)strtoul(buf, NULL, 0);
	}
	RegCloseKey(hKey);
	return ctx;
}

static void reg_set_sz(HKEY hKey, const char *name, const char *val) {
	RegSetValueExA(hKey, name, 0, REG_SZ, (const BYTE *)val, (DWORD)(strlen(val) + 1));
}

static void reg_set_multisz_one(HKEY hKey, const char *name, const char *val) {
	char buf[128];
	size_t len = strlen(val);
	if (len > sizeof(buf) - 2) len = sizeof(buf) - 2;
	memcpy(buf, val, len);
	buf[len] = '\0';
	buf[len + 1] = '\0';
	RegSetValueExA(hKey, name, 0, REG_MULTI_SZ, (const BYTE *)buf, (DWORD)(len + 2));
}

static void save_lease_to_registry(const char *adapter_name, const DHCP_LEASE *lease) {
	char path[256];
	HKEY hKey = NULL;
	char ip_s[32], mask_s[32], gw_s[32], srv_s[32], dns_s[128];
	int i;

	fmt_ip(lease->ip, ip_s, sizeof(ip_s));
	fmt_ip(lease->mask, mask_s, sizeof(mask_s));
	fmt_ip(lease->gateway, gw_s, sizeof(gw_s));
	fmt_ip(lease->server_id, srv_s, sizeof(srv_s));

	dns_s[0] = '\0';
	for (i = 0; i < lease->dns_count; i++) {
		char one[32];
		fmt_ip(lease->dns[i], one, sizeof(one));
		if (i > 0) strncat(dns_s, " ", sizeof(dns_s) - strlen(dns_s) - 1);
		strncat(dns_s, one, sizeof(dns_s) - strlen(dns_s) - 1);
	}

	_snprintf(path, sizeof(path),
		"SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters\\Interfaces\\%s",
		adapter_name);
	if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
		DWORD now_sec = (DWORD)(GetTickCount() / 1000);
		reg_set_sz(hKey, "DhcpIPAddress", ip_s);
		reg_set_sz(hKey, "DhcpSubnetMask", mask_s);
		if (lease->gateway)
			reg_set_multisz_one(hKey, "DhcpDefaultGateway", gw_s);
		else
			reg_set_multisz_one(hKey, "DhcpDefaultGateway", "");
		reg_set_sz(hKey, "DhcpServer", srv_s);
		reg_set_sz(hKey, "DhcpNameServer", dns_s);
		reg_set_sz(hKey, "DhcpDomain", lease->domain);
		RegSetValueExA(hKey, "Lease", 0, REG_DWORD, (const BYTE *)&lease->lease_time, sizeof(DWORD));
		RegSetValueExA(hKey, "LeaseObtainedTime", 0, REG_DWORD, (const BYTE *)&now_sec, sizeof(DWORD));
		RegCloseKey(hKey);
	}

	if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
			"SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters",
			0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
		reg_set_sz(hKey, "DhcpNameServer", dns_s);
		if (lease->domain[0]) reg_set_sz(hKey, "DhcpDomain", lease->domain);
		RegCloseKey(hKey);
	}
}

static void apply_default_gateway(DWORD if_index, DWORD gateway_net) {
	MIB_IPFORWARDROW row;
	DWORD err;

	if (!gateway_net) return;
	memset(&row, 0, sizeof(row));
	row.dwForwardDest = 0;
	row.dwForwardMask = 0;
	row.dwForwardPolicy = 0;
	row.dwForwardNextHop = gateway_net;
	row.dwForwardIfIndex = if_index;
	row.dwForwardType = MIB_IPROUTE_TYPE_INDIRECT;
	row.dwForwardProto = MIB_IPPROTO_NETMGMT;
	row.dwForwardAge = 0;
	row.dwForwardNextHopAS = 0;
	row.dwForwardMetric1 = 20;
	row.dwForwardMetric2 = (DWORD)-1;
	row.dwForwardMetric3 = (DWORD)-1;
	row.dwForwardMetric4 = (DWORD)-1;
	row.dwForwardMetric5 = (DWORD)-1;

	err = CreateIpForwardEntry(&row);
	if (err != NO_ERROR && err != ERROR_OBJECT_ALREADY_EXISTS) {
		err = SetIpForwardEntry(&row);
		if (err != NO_ERROR) {
			serial_log("[dhcpc] Create/SetIpForwardEntry failed err=%lu\n", err);
		}
	}
}

static int parse_dhcp_reply(const DHCP_PACKET *pkt, int pkt_len, DWORD expected_xid,
		const BYTE mac[6], BYTE *out_msg_type, DHCP_LEASE *lease) {
	const BYTE *opt;
	int opt_len, pos = 0;
	BYTE msg_type = 0;

	if (pkt_len < (int)(sizeof(DHCP_PACKET) - sizeof(pkt->options))) return 0;
	if (pkt->op != 2) return 0;
	if (pkt->xid != expected_xid) return 0;
	if (memcmp(pkt->chaddr, mac, 6) != 0) return 0;
	if (pkt->magic[0] != DHCP_MAGIC_0 || pkt->magic[1] != DHCP_MAGIC_1 ||
		pkt->magic[2] != DHCP_MAGIC_2 || pkt->magic[3] != DHCP_MAGIC_3) return 0;

	memset(lease, 0, sizeof(*lease));
	lease->ip = pkt->yiaddr;
	lease->server_id = pkt->siaddr;
	lease->lease_time = 86400;

	opt = pkt->options;
	opt_len = pkt_len - (int)(sizeof(DHCP_PACKET) - sizeof(pkt->options));
	while (pos < opt_len) {
		BYTE code = opt[pos++];
		BYTE len;
		if (code == 0) continue;
		if (code == 255) break;
		if (pos >= opt_len) break;
		len = opt[pos++];
		if (pos + len > opt_len) break;

		switch (code) {
		case 53:
			if (len >= 1) msg_type = opt[pos];
			break;
		case 1:
			if (len >= 4) memcpy(&lease->mask, opt + pos, 4);
			break;
		case 3:
			if (len >= 4) memcpy(&lease->gateway, opt + pos, 4);
			break;
		case 6: {
			int off;
			for (off = 0; off + 4 <= len && lease->dns_count < 4; off += 4) {
				memcpy(&lease->dns[lease->dns_count++], opt + pos + off, 4);
			}
			break;
		}
		case 15: {
			size_t copy = len < sizeof(lease->domain) - 1 ? len : sizeof(lease->domain) - 1;
			memcpy(lease->domain, opt + pos, copy);
			lease->domain[copy] = '\0';
			break;
		}
		case 51:
			if (len >= 4) {
				DWORD lt;
				memcpy(&lt, opt + pos, 4);
				lease->lease_time = ntohl(lt);
			}
			break;
		case 54:
			if (len >= 4) memcpy(&lease->server_id, opt + pos, 4);
			break;
		}
		pos += len;
	}

	if (!msg_type) return 0;
	*out_msg_type = msg_type;
	return 1;
}

static int build_dhcp_packet(DHCP_PACKET *pkt, BYTE msg_type, DWORD xid,
		const BYTE mac[6], DWORD req_ip, DWORD server_id) {
	int pos = 0;

	memset(pkt, 0, sizeof(*pkt));
	pkt->op = 1;
	pkt->htype = 1;
	pkt->hlen = 6;
	pkt->xid = xid;
	pkt->flags = htons(0x8000);
	memcpy(pkt->chaddr, mac, 6);
	pkt->magic[0] = DHCP_MAGIC_0;
	pkt->magic[1] = DHCP_MAGIC_1;
	pkt->magic[2] = DHCP_MAGIC_2;
	pkt->magic[3] = DHCP_MAGIC_3;

	pkt->options[pos++] = 53;
	pkt->options[pos++] = 1;
	pkt->options[pos++] = msg_type;

	pkt->options[pos++] = 61;
	pkt->options[pos++] = 7;
	pkt->options[pos++] = 1;
	memcpy(&pkt->options[pos], mac, 6);
	pos += 6;

	if (msg_type == DHCP_MSG_REQUEST && req_ip) {
		pkt->options[pos++] = 50;
		pkt->options[pos++] = 4;
		memcpy(&pkt->options[pos], &req_ip, 4);
		pos += 4;
	}
	if ((msg_type == DHCP_MSG_REQUEST || msg_type == DHCP_MSG_RELEASE) && server_id) {
		pkt->options[pos++] = 54;
		pkt->options[pos++] = 4;
		memcpy(&pkt->options[pos], &server_id, 4);
		pos += 4;
	}
	if (msg_type == DHCP_MSG_DISCOVER || msg_type == DHCP_MSG_REQUEST) {
		static const BYTE prl[] = { 1, 3, 6, 15, 51, 58, 59 };
		pkt->options[pos++] = 55;
		pkt->options[pos++] = sizeof(prl);
		memcpy(&pkt->options[pos], prl, sizeof(prl));
		pos += sizeof(prl);
	}
	pkt->options[pos++] = 255;

	return (int)(sizeof(DHCP_PACKET) - sizeof(pkt->options)) + pos;
}

static int run_dhcp_for_adapter(HANDLE hIp, PIP_ADAPTER_INFO ad, int do_release) {
	DWORD nte_ctx = ad->IpAddressList.Context;
	SOCKET s = INVALID_SOCKET;
	struct sockaddr_in local_addr, bcast_addr;
	BOOL opt_true = TRUE;
	DWORD rcv_timeout = 2000;
	DWORD xid;
	DHCP_PACKET tx, rx;
	DHCP_LEASE offer, ack;
	int got_offer = 0, got_ack = 0;
	int attempt, tx_len, rx_len;
	NTSTATUS st;

	if (!nte_ctx) nte_ctx = read_nte_context_from_reg(ad->AdapterName);
	if (!nte_ctx) {
		serial_log("[dhcpc] %s: no NTE context\n", ad->AdapterName);
		return 0;
	}

	if (do_release) {
		DHCP_LEASE empty;
		memset(&empty, 0, sizeof(empty));
		st = ip_set_address(hIp, (USHORT)nte_ctx, 0, 0);
		save_lease_to_registry(ad->AdapterName, &empty);
		serial_log("[dhcpc] released %s (status=0x%08lx)\n", ad->AdapterName, (ULONG)st);
		return NT_SUCCESS(st);
	}

	// Clear any stale IP before requesting a fresh broadcast lease.
	if (ad->IpAddressList.IpAddress.String[0] &&
		strcmp(ad->IpAddressList.IpAddress.String, "0.0.0.0") != 0) {
		ip_set_address(hIp, (USHORT)nte_ctx, 0, 0);
	}

	st = ip_set_dhcp_interface(hIp, nte_ctx);
	if (!NT_SUCCESS(st)) {
		serial_log("[dhcpc] SET_DHCP_INTERFACE(%lu) failed 0x%08lx\n", nte_ctx, (ULONG)st);
		return 0;
	}

	s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (s == INVALID_SOCKET) {
		serial_log("[dhcpc] socket() failed wsa=%d\n", WSAGetLastError());
		ip_set_dhcp_interface(hIp, 0xFFFFFFFFu);
		return 0;
	}

	setsockopt(s, SOL_SOCKET, SO_BROADCAST, (const char *)&opt_true, sizeof(opt_true));
	setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt_true, sizeof(opt_true));
	setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&rcv_timeout, sizeof(rcv_timeout));

	memset(&local_addr, 0, sizeof(local_addr));
	local_addr.sin_family = AF_INET;
	local_addr.sin_port = htons(DHCP_CLIENT_PORT);
	local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	// Magic marker checked by tcpip.sys!IsDHCPZeroAddress to set AO_DHCP_FLAG.
	*(DWORD *)local_addr.sin_zero = 0x12345678u;
	if (bind(s, (struct sockaddr *)&local_addr, sizeof(local_addr)) == SOCKET_ERROR) {
		serial_log("[dhcpc] bind(:68) failed wsa=%d\n", WSAGetLastError());
		closesocket(s);
		ip_set_dhcp_interface(hIp, 0xFFFFFFFFu);
		return 0;
	}

	memset(&bcast_addr, 0, sizeof(bcast_addr));
	bcast_addr.sin_family = AF_INET;
	bcast_addr.sin_port = htons(DHCP_SERVER_PORT);
	bcast_addr.sin_addr.s_addr = INADDR_BROADCAST;

	xid = GetTickCount() ^
		((DWORD)ad->Address[2] << 24) ^
		((DWORD)ad->Address[3] << 16) ^
		((DWORD)ad->Address[4] << 8) ^
		(DWORD)ad->Address[5];

	memset(&offer, 0, sizeof(offer));
	for (attempt = 0; attempt < 4 && !got_offer; attempt++) {
		tx_len = build_dhcp_packet(&tx, DHCP_MSG_DISCOVER, xid, ad->Address, 0, 0);
		if (tx_len < 300) tx_len = 300;
		if (sendto(s, (const char *)&tx, tx_len, 0, (struct sockaddr *)&bcast_addr, sizeof(bcast_addr)) == SOCKET_ERROR) {
			serial_log("[dhcpc] DISCOVER sendto failed wsa=%d\n", WSAGetLastError());
			Sleep(500);
			continue;
		}
		for (;;) {
			struct sockaddr_in from;
			int fromlen = sizeof(from);
			BYTE msg_type = 0;
			rx_len = recvfrom(s, (char *)&rx, sizeof(rx), 0, (struct sockaddr *)&from, &fromlen);
			if (rx_len <= 0) break;
			if (parse_dhcp_reply(&rx, rx_len, xid, ad->Address, &msg_type, &offer) &&
				msg_type == DHCP_MSG_OFFER && offer.ip != 0) {
				got_offer = 1;
				break;
			}
		}
	}

	if (!got_offer) {
		serial_log("[dhcpc] no DHCPOFFER on %s\n", ad->AdapterName);
		closesocket(s);
		ip_set_dhcp_interface(hIp, 0xFFFFFFFFu);
		return 0;
	}

	memset(&ack, 0, sizeof(ack));
	for (attempt = 0; attempt < 3 && !got_ack; attempt++) {
		tx_len = build_dhcp_packet(&tx, DHCP_MSG_REQUEST, xid, ad->Address, offer.ip, offer.server_id);
		if (tx_len < 300) tx_len = 300;
		if (sendto(s, (const char *)&tx, tx_len, 0, (struct sockaddr *)&bcast_addr, sizeof(bcast_addr)) == SOCKET_ERROR) {
			Sleep(500);
			continue;
		}
		for (;;) {
			struct sockaddr_in from;
			int fromlen = sizeof(from);
			BYTE msg_type = 0;
			rx_len = recvfrom(s, (char *)&rx, sizeof(rx), 0, (struct sockaddr *)&from, &fromlen);
			if (rx_len <= 0) break;
			if (parse_dhcp_reply(&rx, rx_len, xid, ad->Address, &msg_type, &ack)) {
				if (msg_type == DHCP_MSG_ACK && ack.ip != 0) {
					got_ack = 1;
					break;
				}
				if (msg_type == DHCP_MSG_NAK) {
					attempt = 3;
					break;
				}
			}
		}
	}

	closesocket(s);
	ip_set_dhcp_interface(hIp, 0xFFFFFFFFu);

	if (!got_ack) {
		serial_log("[dhcpc] no DHCPACK on %s\n", ad->AdapterName);
		return 0;
	}

	if (!ack.mask) ack.mask = offer.mask ? offer.mask : 0x00FFFFFFu;
	if (!ack.gateway) ack.gateway = offer.gateway;
	if (!ack.server_id) ack.server_id = offer.server_id;
	if (!ack.dns_count && offer.dns_count) {
		memcpy(ack.dns, offer.dns, sizeof(ack.dns));
		ack.dns_count = offer.dns_count;
	}

	st = ip_set_address(hIp, (USHORT)nte_ctx, ack.ip, ack.mask);
	if (!NT_SUCCESS(st)) {
		serial_log("[dhcpc] SET_ADDRESS failed 0x%08lx\n", (ULONG)st);
		return 0;
	}

	apply_default_gateway(ad->Index, ack.gateway);
	save_lease_to_registry(ad->AdapterName, &ack);

	{
		char ip_s[32], mask_s[32], gw_s[32], dns_s[32];
		fmt_ip(ack.ip, ip_s, sizeof(ip_s));
		fmt_ip(ack.mask, mask_s, sizeof(mask_s));
		fmt_ip(ack.gateway, gw_s, sizeof(gw_s));
		if (ack.dns_count > 0) fmt_ip(ack.dns[0], dns_s, sizeof(dns_s));
		else strcpy(dns_s, "none");
		serial_log("[dhcpc] %s/%s gw=%s dns=%s lease=%lus\n",
			ip_s, mask_s, gw_s, dns_s, (ULONG)ack.lease_time);
	}
	return 1;
}

int main(int argc, char **argv) {
	WSADATA wsa;
	HANDLE hIp;
	PIP_ADAPTER_INFO adapters = NULL, ad;
	ULONG buf_len = 0;
	DWORD err;
	int do_release = 0;
	int i, found_dhcp = 0, ok_count = 0;

	for (i = 1; i < argc; i++) {
		if (_stricmp(argv[i], "/release") == 0 || _stricmp(argv[i], "-release") == 0)
			do_release = 1;
		else if (_stricmp(argv[i], "/quiet") == 0 || _stricmp(argv[i], "-q") == 0)
			g_quiet = 1;
	}

	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
		serial_log("[dhcpc] WSAStartup failed\n");
		return 1;
	}

	err = GetAdaptersInfo(NULL, &buf_len);
	if (err == ERROR_BUFFER_OVERFLOW && buf_len > 0) {
		adapters = (PIP_ADAPTER_INFO)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, buf_len);
		if (adapters) err = GetAdaptersInfo(adapters, &buf_len);
	}
	if (err != ERROR_SUCCESS || !adapters) {
		serial_log("[dhcpc] no network adapters (err=%lu)\n", err);
		if (adapters) HeapFree(GetProcessHeap(), 0, adapters);
		WSACleanup();
		return 0;
	}

	hIp = open_ip_device();
	if (!hIp) {
		HeapFree(GetProcessHeap(), 0, adapters);
		WSACleanup();
		return 1;
	}

	for (ad = adapters; ad; ad = ad->Next) {
		if (ad->Type != MIB_IF_TYPE_ETHERNET || ad->AddressLength != 6) continue;
		if (!ad->DhcpEnabled) {
			serial_log("[dhcpc] %s static (%s), skipping\n",
				ad->AdapterName, ad->IpAddressList.IpAddress.String);
			continue;
		}
		found_dhcp++;
		if (run_dhcp_for_adapter(hIp, ad, do_release)) ok_count++;
	}

	NtClose(hIp);
	HeapFree(GetProcessHeap(), 0, adapters);
	WSACleanup();
	return (found_dhcp == 0 || ok_count > 0) ? 0 : 1;
}
