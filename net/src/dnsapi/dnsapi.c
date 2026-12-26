// Standalone RFC 1035 DNS client DLL (dnsapi.dll) for Windows XP PowerPC.
// Reads configured NameServer / DhcpNameServer from HKLM\...\Tcpip\Parameters,
// checks %SystemRoot%\System32\drivers\etc\hosts, and queries DNS over UDP/53.

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <windns.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int dns_is_ipv4_literal(const char *s, DWORD *out_addr) {
	unsigned int a, b, c, d;
	char extra;
	if (!s || !*s) return 0;
	if (sscanf(s, "%u.%u.%u.%u%c", &a, &b, &c, &d, &extra) != 4) return 0;
	if (a > 255 || b > 255 || c > 255 || d > 255) return 0;
	*out_addr = (DWORD)(a | (b << 8) | (c << 16) | (d << 24));
	return 1;
}

static int dns_parse_ip_list(const char *str, DWORD *servers, int max_servers, int cur) {
	const char *p = str;
	while (p && *p && cur < max_servers) {
		char tok[64];
		int n = 0;
		DWORD ip;
		while (*p == ' ' || *p == ',' || *p == ';' || *p == '\t') p++;
		while (*p && *p != ' ' && *p != ',' && *p != ';' && *p != '\t' && n < 63) {
			tok[n++] = *p++;
		}
		tok[n] = '\0';
		if (n > 0 && dns_is_ipv4_literal(tok, &ip) && ip != 0) {
			int dup = 0, i;
			for (i = 0; i < cur; i++) {
				if (servers[i] == ip) { dup = 1; break; }
			}
			if (!dup) servers[cur++] = ip;
		}
	}
	return cur;
}

static int dns_get_servers(DWORD *servers, int max_servers) {
	HKEY hKey = NULL, hIfs = NULL;
	char buf[512];
	DWORD sz, type;
	int count = 0;

	if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
			"SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters\\Interfaces",
			0, KEY_READ, &hIfs) == ERROR_SUCCESS) {
		char sub[128];
		DWORD idx = 0, subLen;
		for (;; idx++) {
			HKEY hSub = NULL;
			subLen = sizeof(sub);
			if (RegEnumKeyExA(hIfs, idx, sub, &subLen, NULL, NULL, NULL, NULL) != ERROR_SUCCESS)
				break;
			if (RegOpenKeyExA(hIfs, sub, 0, KEY_READ, &hSub) == ERROR_SUCCESS) {
				sz = sizeof(buf) - 1;
				if (RegQueryValueExA(hSub, "NameServer", NULL, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && sz > 0) {
					buf[sz] = '\0';
					count = dns_parse_ip_list(buf, servers, max_servers, count);
				}
				sz = sizeof(buf) - 1;
				if (RegQueryValueExA(hSub, "DhcpNameServer", NULL, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && sz > 0) {
					buf[sz] = '\0';
					count = dns_parse_ip_list(buf, servers, max_servers, count);
				}
				RegCloseKey(hSub);
			}
		}
		RegCloseKey(hIfs);
	}

	if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
			"SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters",
			0, KEY_READ, &hKey) == ERROR_SUCCESS) {
		sz = sizeof(buf) - 1;
		if (RegQueryValueExA(hKey, "NameServer", NULL, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && sz > 0) {
			buf[sz] = '\0';
			count = dns_parse_ip_list(buf, servers, max_servers, count);
		}
		sz = sizeof(buf) - 1;
		if (RegQueryValueExA(hKey, "DhcpNameServer", NULL, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && sz > 0) {
			buf[sz] = '\0';
			count = dns_parse_ip_list(buf, servers, max_servers, count);
		}
		RegCloseKey(hKey);
	}
	return count;
}

static PDNS_RECORD dns_alloc_a_record(const char *name, DWORD ip, DWORD ttl, int wide) {
	PDNS_RECORD rec = (PDNS_RECORD)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(DNS_RECORD));
	if (!rec) return NULL;
	if (wide) {
		int len = MultiByteToWideChar(CP_ACP, 0, name, -1, NULL, 0);
		WCHAR *w = (WCHAR *)HeapAlloc(GetProcessHeap(), 0, (SIZE_T)len * sizeof(WCHAR));
		if (!w) { HeapFree(GetProcessHeap(), 0, rec); return NULL; }
		MultiByteToWideChar(CP_ACP, 0, name, -1, w, len);
		rec->pName = (PSTR)w;
		rec->Flags.S.CharSet = DnsCharSetUnicode;
	} else {
		SIZE_T len = strlen(name) + 1;
		char *a = (char *)HeapAlloc(GetProcessHeap(), 0, len);
		if (!a) { HeapFree(GetProcessHeap(), 0, rec); return NULL; }
		memcpy(a, name, len);
		rec->pName = a;
		rec->Flags.S.CharSet = DnsCharSetAnsi;
	}
	rec->wType = DNS_TYPE_A;
	rec->wDataLength = sizeof(DNS_A_DATA);
	rec->Flags.S.Section = DnsSectionAnswer;
	rec->dwTtl = ttl;
	rec->Data.A.IpAddress = ip;
	return rec;
}

static PDNS_RECORD dns_alloc_str_record(const char *name, WORD wType, const char *target, DWORD ttl, int wide) {
	PDNS_RECORD rec = (PDNS_RECORD)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(DNS_RECORD));
	if (!rec) return NULL;
	if (wide) {
		int nlen = MultiByteToWideChar(CP_ACP, 0, name, -1, NULL, 0);
		int tlen = MultiByteToWideChar(CP_ACP, 0, target, -1, NULL, 0);
		WCHAR *wn = (WCHAR *)HeapAlloc(GetProcessHeap(), 0, (SIZE_T)nlen * sizeof(WCHAR));
		WCHAR *wt = (WCHAR *)HeapAlloc(GetProcessHeap(), 0, (SIZE_T)tlen * sizeof(WCHAR));
		if (!wn || !wt) {
			if (wn) HeapFree(GetProcessHeap(), 0, wn);
			if (wt) HeapFree(GetProcessHeap(), 0, wt);
			HeapFree(GetProcessHeap(), 0, rec);
			return NULL;
		}
		MultiByteToWideChar(CP_ACP, 0, name, -1, wn, nlen);
		MultiByteToWideChar(CP_ACP, 0, target, -1, wt, tlen);
		rec->pName = (PSTR)wn;
		rec->Data.PTR.pNameHost = (PSTR)wt;
		rec->Flags.S.CharSet = DnsCharSetUnicode;
	} else {
		SIZE_T nlen = strlen(name) + 1, tlen = strlen(target) + 1;
		char *an = (char *)HeapAlloc(GetProcessHeap(), 0, nlen);
		char *at = (char *)HeapAlloc(GetProcessHeap(), 0, tlen);
		if (!an || !at) {
			if (an) HeapFree(GetProcessHeap(), 0, an);
			if (at) HeapFree(GetProcessHeap(), 0, at);
			HeapFree(GetProcessHeap(), 0, rec);
			return NULL;
		}
		memcpy(an, name, nlen);
		memcpy(at, target, tlen);
		rec->pName = an;
		rec->Data.PTR.pNameHost = at;
		rec->Flags.S.CharSet = DnsCharSetAnsi;
	}
	rec->wType = wType;
	rec->wDataLength = sizeof(DNS_PTR_DATA);
	rec->Flags.S.Section = DnsSectionAnswer;
	rec->dwTtl = ttl;
	return rec;
}

static int dns_lookup_hosts(const char *name, WORD wType, int wide, PDNS_RECORD *out) {
	char path[MAX_PATH];
	HANDLE hf;
	char buf[4096];
	DWORD rd = 0;
	char *p;

	if (wType != DNS_TYPE_A) return 0;
	if (_stricmp(name, "localhost") == 0) {
		*out = dns_alloc_a_record("localhost", 0x0100007Fu, 3600, wide);
		return *out != NULL;
	}
	if (!GetSystemDirectoryA(path, sizeof(path) - 32)) return 0;
	strcat(path, "\\drivers\\etc\\hosts");
	hf = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hf == INVALID_HANDLE_VALUE) return 0;
	if (!ReadFile(hf, buf, sizeof(buf) - 1, &rd, NULL)) rd = 0;
	CloseHandle(hf);
	buf[rd] = '\0';

	p = buf;
	while (*p) {
		char *eol = p;
		char *q;
		char ip_tok[64];
		int n = 0;
		DWORD ip;
		while (*eol && *eol != '\n' && *eol != '\r') eol++;
		if (*eol) *eol++ = '\0';
		q = p;
		while (*q == ' ' || *q == '\t') q++;
		if (*q && *q != '#') {
			while (*q && *q != ' ' && *q != '\t' && *q != '#' && n < 63) ip_tok[n++] = *q++;
			ip_tok[n] = '\0';
			if (dns_is_ipv4_literal(ip_tok, &ip)) {
				while (*q && *q != '#') {
					char host_tok[256];
					int hn = 0;
					while (*q == ' ' || *q == '\t') q++;
					while (*q && *q != ' ' && *q != '\t' && *q != '#' && hn < 255) host_tok[hn++] = *q++;
					host_tok[hn] = '\0';
					if (hn > 0 && _stricmp(host_tok, name) == 0) {
						*out = dns_alloc_a_record(host_tok, ip, 3600, wide);
						return *out != NULL;
					}
				}
			}
		}
		p = eol;
	}
	return 0;
}

static int dns_encode_qname(const char *name, unsigned char *dst, int dst_cap) {
	const char *p = name;
	int out = 0;
	while (*p) {
		const char *dot = strchr(p, '.');
		int len = dot ? (int)(dot - p) : (int)strlen(p);
		if (len == 0) {
			if (!dot) break;
			p = dot + 1;
			continue;
		}
		if (len > 63 || out + 1 + len + 1 > dst_cap) return -1;
		dst[out++] = (unsigned char)len;
		memcpy(dst + out, p, (size_t)len);
		out += len;
		if (!dot) break;
		p = dot + 1;
	}
	if (out + 1 > dst_cap) return -1;
	dst[out++] = 0;
	return out;
}

static int dns_decode_name(const unsigned char *pkt, int pkt_len, int off, char *out, int out_cap) {
	int pos = off;
	int jumped = 0;
	int ret_pos = -1;
	int out_len = 0;
	int hops = 0;

	while (pos < pkt_len && hops < 64) {
		unsigned char len = pkt[pos];
		if (len == 0) {
			if (!jumped) ret_pos = pos + 1;
			break;
		}
		if ((len & 0xC0) == 0xC0) {
			int ptr;
			if (pos + 1 >= pkt_len) return -1;
			ptr = ((len & 0x3F) << 8) | pkt[pos + 1];
			if (!jumped) ret_pos = pos + 2;
			pos = ptr;
			jumped = 1;
			hops++;
			continue;
		}
		pos++;
		if (pos + len > pkt_len) return -1;
		if (out_len > 0 && out_len + 1 < out_cap) out[out_len++] = '.';
		if (out_len + len < out_cap) {
			memcpy(out + out_len, pkt + pos, len);
			out_len += len;
		}
		pos += len;
	}
	if (out_len < out_cap) out[out_len] = '\0';
	else if (out_cap > 0) out[out_cap - 1] = '\0';
	return ret_pos;
}

static DNS_STATUS dns_query_core(const char *name, WORD wType, DWORD fOptions, PDNS_RECORD *ppResult, int wide) {
	DWORD ip_lit;
	DWORD servers[8];
	int num_servers, sidx;
	unsigned char req[512], resp[1500];
	int qname_len, req_len;
	WORD txid;
	WSADATA wsa;
	int wsa_init = 0;
	SOCKET sock = INVALID_SOCKET;
	PDNS_RECORD head = NULL, tail = NULL;
	DNS_STATUS status = DNS_ERROR_RCODE_NAME_ERROR;

	(void)fOptions;
	if (!ppResult) return ERROR_INVALID_PARAMETER;
	*ppResult = NULL;
	if (!name || !*name) return ERROR_INVALID_NAME;

	if (wType == DNS_TYPE_A && dns_is_ipv4_literal(name, &ip_lit)) {
		*ppResult = dns_alloc_a_record(name, ip_lit, 3600, wide);
		return *ppResult ? ERROR_SUCCESS : ERROR_NOT_ENOUGH_MEMORY;
	}
	if (dns_lookup_hosts(name, wType, wide, ppResult)) {
		return ERROR_SUCCESS;
	}

	num_servers = dns_get_servers(servers, 8);
	if (num_servers == 0) {
		return DNS_ERROR_NO_DNS_SERVERS;
	}

	memset(req, 0, sizeof(req));
	txid = (WORD)(GetTickCount() ^ (GetCurrentProcessId() << 4));
	req[0] = (unsigned char)(txid >> 8);
	req[1] = (unsigned char)(txid & 0xFF);
	req[2] = 0x01; // RD=1
	req[3] = 0x00;
	req[4] = 0x00; req[5] = 0x01; // QDCOUNT=1
	qname_len = dns_encode_qname(name, req + 12, sizeof(req) - 16);
	if (qname_len < 0) return ERROR_INVALID_NAME;
	req_len = 12 + qname_len;
	req[req_len++] = (unsigned char)(wType >> 8);
	req[req_len++] = (unsigned char)(wType & 0xFF);
	req[req_len++] = 0x00;
	req[req_len++] = 0x01; // CLASS IN

	if (WSAStartup(MAKEWORD(2, 2), &wsa) == 0) wsa_init = 1;
	sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (sock == INVALID_SOCKET) {
		if (wsa_init) WSACleanup();
		return ERROR_NETWORK_UNREACHABLE;
	}
	{
		DWORD tv = 2000;
		setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof(tv));
	}

	for (sidx = 0; sidx < num_servers && head == NULL; sidx++) {
		struct sockaddr_in dst;
		int attempt;
		memset(&dst, 0, sizeof(dst));
		dst.sin_family = AF_INET;
		dst.sin_port = htons(53);
		dst.sin_addr.s_addr = servers[sidx];

		for (attempt = 0; attempt < 2 && head == NULL; attempt++) {
			int rlen, qdcount, ancount, pos, i;
			int rcode;
			struct sockaddr_in from;
			int fromlen = sizeof(from);

			if (sendto(sock, (const char *)req, req_len, 0, (struct sockaddr *)&dst, sizeof(dst)) <= 0)
				continue;
			rlen = recvfrom(sock, (char *)resp, sizeof(resp), 0, (struct sockaddr *)&from, &fromlen);
			if (rlen < 12) {
				status = ERROR_TIMEOUT;
				continue;
			}
			if (resp[0] != req[0] || resp[1] != req[1]) continue;
			rcode = resp[3] & 0x0F;
			if (rcode == 3) { status = DNS_ERROR_RCODE_NAME_ERROR; break; }
			if (rcode != 0) { status = DNS_ERROR_RCODE_SERVER_FAILURE; break; }

			qdcount = (resp[4] << 8) | resp[5];
			ancount = (resp[6] << 8) | resp[7];
			pos = 12;
			for (i = 0; i < qdcount && pos >= 0 && pos < rlen; i++) {
				char qskip[256];
				pos = dns_decode_name(resp, rlen, pos, qskip, sizeof(qskip));
				if (pos < 0 || pos + 4 > rlen) { pos = -1; break; }
				pos += 4;
			}
			for (i = 0; i < ancount && pos >= 0 && pos < rlen; i++) {
				char rname[256];
				WORD rtype, rclass, rdlen;
				DWORD rttl;
				PDNS_RECORD rec = NULL;

				pos = dns_decode_name(resp, rlen, pos, rname, sizeof(rname));
				if (pos < 0 || pos + 10 > rlen) break;
				rtype = (WORD)((resp[pos] << 8) | resp[pos + 1]);
				rclass = (WORD)((resp[pos + 2] << 8) | resp[pos + 3]);
				rttl = ((DWORD)resp[pos + 4] << 24) | ((DWORD)resp[pos + 5] << 16) |
				       ((DWORD)resp[pos + 6] << 8) | resp[pos + 7];
				rdlen = (WORD)((resp[pos + 8] << 8) | resp[pos + 9]);
				pos += 10;
				if (pos + rdlen > rlen) break;

				if (rclass == 1) {
					if (rtype == DNS_TYPE_A && rdlen == 4) {
						DWORD ip = (DWORD)resp[pos] | ((DWORD)resp[pos + 1] << 8) |
						           ((DWORD)resp[pos + 2] << 16) | ((DWORD)resp[pos + 3] << 24);
						rec = dns_alloc_a_record(rname, ip, rttl, wide);
					} else if (rtype == DNS_TYPE_CNAME || rtype == DNS_TYPE_PTR || rtype == DNS_TYPE_NS) {
						char target[256];
						if (dns_decode_name(resp, rlen, pos, target, sizeof(target)) >= 0) {
							rec = dns_alloc_str_record(rname, rtype, target, rttl, wide);
						}
					}
				}
				if (rec) {
					if (!head) head = tail = rec;
					else { tail->pNext = rec; tail = rec; }
				}
				pos += rdlen;
			}
			if (head) status = ERROR_SUCCESS;
			else status = DNS_INFO_NO_RECORDS;
			break;
		}
	}

	closesocket(sock);
	if (wsa_init) WSACleanup();
	*ppResult = head;
	return status;
}

DNS_STATUS WINAPI DnsQuery_A(PCSTR pszName, WORD wType, DWORD fOptions, PIP4_ARRAY aipServers, PDNS_RECORD *ppQueryResults, PVOID *pReserved) {
	(void)aipServers;
	if (pReserved) *pReserved = NULL;
	return dns_query_core(pszName, wType, fOptions, ppQueryResults, 0);
}

DNS_STATUS WINAPI DnsQuery_UTF8(PCSTR pszName, WORD wType, DWORD fOptions, PIP4_ARRAY aipServers, PDNS_RECORD *ppQueryResults, PVOID *pReserved) {
	return DnsQuery_A(pszName, wType, fOptions, aipServers, ppQueryResults, pReserved);
}

DNS_STATUS WINAPI DnsQuery_W(PCWSTR pszName, WORD wType, DWORD fOptions, PIP4_ARRAY aipServers, PDNS_RECORD *ppQueryResults, PVOID *pReserved) {
	char aname[260];
	(void)aipServers;
	if (pReserved) *pReserved = NULL;
	if (!pszName) return ERROR_INVALID_NAME;
	if (!WideCharToMultiByte(CP_ACP, 0, pszName, -1, aname, sizeof(aname), NULL, NULL))
		return ERROR_INVALID_NAME;
	return dns_query_core(aname, wType, fOptions, ppQueryResults, 1);
}

VOID WINAPI DnsRecordListFree(PDNS_RECORD pRecordList, DNS_FREE_TYPE FreeType) {
	PDNS_RECORD cur = pRecordList;
	(void)FreeType;
	while (cur) {
		PDNS_RECORD next = cur->pNext;
		if (cur->pName) HeapFree(GetProcessHeap(), 0, cur->pName);
		if ((cur->wType == DNS_TYPE_CNAME || cur->wType == DNS_TYPE_PTR || cur->wType == DNS_TYPE_NS) &&
				cur->Data.PTR.pNameHost) {
			HeapFree(GetProcessHeap(), 0, cur->Data.PTR.pNameHost);
		}
		HeapFree(GetProcessHeap(), 0, cur);
		cur = next;
	}
}

VOID WINAPI DnsFree(PVOID pData, DNS_FREE_TYPE FreeType) {
	if (FreeType == DnsFreeRecordList) {
		DnsRecordListFree((PDNS_RECORD)pData, FreeType);
	} else if (pData) {
		HeapFree(GetProcessHeap(), 0, pData);
	}
}

BOOL WINAPI DnsNameCompare_A(LPSTR pName1, LPSTR pName2) {
	if (!pName1 || !pName2) return pName1 == pName2;
	return _stricmp(pName1, pName2) == 0;
}

BOOL WINAPI DnsNameCompare_W(LPWSTR pName1, LPWSTR pName2) {
	if (!pName1 || !pName2) return pName1 == pName2;
	return _wcsicmp(pName1, pName2) == 0;
}

DNS_STATUS WINAPI DnsValidateName_A(PCSTR pszName, DNS_NAME_FORMAT Format) {
	(void)Format;
	return (pszName && *pszName) ? ERROR_SUCCESS : ERROR_INVALID_NAME;
}

DNS_STATUS WINAPI DnsValidateName_W(PCWSTR pszName, DNS_NAME_FORMAT Format) {
	(void)Format;
	return (pszName && *pszName) ? ERROR_SUCCESS : ERROR_INVALID_NAME;
}

BOOL WINAPI DllMain(HINSTANCE hInst, DWORD reason, LPVOID reserved) {
	(void)hInst; (void)reason; (void)reserved;
	return TRUE;
}
