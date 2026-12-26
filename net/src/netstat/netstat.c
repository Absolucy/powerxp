// Windows XP PowerPC netstat.exe using iphlpapi.dll (no inetmib1/SNMP dependency).
// Supports: -a (all), -n (numeric), -r (routing table), -e (Ethernet stats), -s (protocol stats).

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <iphlpapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *tcp_state_name(DWORD st) {
	switch (st) {
	case MIB_TCP_STATE_CLOSED:     return "CLOSED";
	case MIB_TCP_STATE_LISTEN:     return "LISTENING";
	case MIB_TCP_STATE_SYN_SENT:   return "SYN_SENT";
	case MIB_TCP_STATE_SYN_RCVD:   return "SYN_RECEIVED";
	case MIB_TCP_STATE_ESTAB:      return "ESTABLISHED";
	case MIB_TCP_STATE_FIN_WAIT1:  return "FIN_WAIT_1";
	case MIB_TCP_STATE_FIN_WAIT2:  return "FIN_WAIT_2";
	case MIB_TCP_STATE_CLOSE_WAIT: return "CLOSE_WAIT";
	case MIB_TCP_STATE_CLOSING:    return "CLOSING";
	case MIB_TCP_STATE_LAST_ACK:   return "LAST_ACK";
	case MIB_TCP_STATE_TIME_WAIT:  return "TIME_WAIT";
	case MIB_TCP_STATE_DELETE_TCB: return "DELETE_TCB";
	default:                       return "UNKNOWN";
	}
}

static void fmt_ip(DWORD ip, char *out, size_t cap) {
	const BYTE *b = (const BYTE *)&ip;
	_snprintf(out, cap, "%u.%u.%u.%u", b[0], b[1], b[2], b[3]);
	out[cap - 1] = '\0';
}

static void fmt_ep(DWORD ip, DWORD port_net, char *out, size_t cap) {
	char ips[32];
	fmt_ip(ip, ips, sizeof(ips));
	_snprintf(out, cap, "%s:%u", ips, (unsigned)ntohs((u_short)port_net));
	out[cap - 1] = '\0';
}

static void show_connections(int show_all) {
	PMIB_TCPTABLE tcp = NULL;
	PMIB_UDPTABLE udp = NULL;
	ULONG sz = 0, i;

	printf("\nActive Connections\n\n");
	printf("  Proto  Local Address          Foreign Address        State\n");

	if (GetTcpTable(NULL, &sz, TRUE) == ERROR_INSUFFICIENT_BUFFER && sz > 0) {
		tcp = (PMIB_TCPTABLE)HeapAlloc(GetProcessHeap(), 0, sz);
		if (tcp && GetTcpTable(tcp, &sz, TRUE) == NO_ERROR) {
			for (i = 0; i < tcp->dwNumEntries; i++) {
				MIB_TCPROW *r = &tcp->table[i];
				char loc[48], rem[48];
				if (!show_all && r->dwState == MIB_TCP_STATE_LISTEN) continue;
				fmt_ep(r->dwLocalAddr, r->dwLocalPort, loc, sizeof(loc));
				if (r->dwState == MIB_TCP_STATE_LISTEN)
					fmt_ep(r->dwRemoteAddr, 0, rem, sizeof(rem));
				else
					fmt_ep(r->dwRemoteAddr, r->dwRemotePort, rem, sizeof(rem));
				printf("  %-6s %-22s %-22s %s\n", "TCP", loc, rem, tcp_state_name(r->dwState));
			}
		}
		if (tcp) HeapFree(GetProcessHeap(), 0, tcp);
	}

	if (show_all) {
		sz = 0;
		if (GetUdpTable(NULL, &sz, TRUE) == ERROR_INSUFFICIENT_BUFFER && sz > 0) {
			udp = (PMIB_UDPTABLE)HeapAlloc(GetProcessHeap(), 0, sz);
			if (udp && GetUdpTable(udp, &sz, TRUE) == NO_ERROR) {
				for (i = 0; i < udp->dwNumEntries; i++) {
					MIB_UDPROW *r = &udp->table[i];
					char loc[48];
					fmt_ep(r->dwLocalAddr, r->dwLocalPort, loc, sizeof(loc));
					printf("  %-6s %-22s %-22s\n", "UDP", loc, "*:*");
				}
			}
			if (udp) HeapFree(GetProcessHeap(), 0, udp);
		}
	}
}

static void show_routes(void) {
	PMIB_IPFORWARDTABLE ft = NULL;
	ULONG sz = 0, i;

	printf("\nActive Routes:\n");
	printf("%-16s %-16s %-16s %-10s %s\n",
		"Network Dest", "Netmask", "Gateway", "Interface", "Metric");

	if (GetIpForwardTable(NULL, &sz, TRUE) == ERROR_INSUFFICIENT_BUFFER && sz > 0) {
		ft = (PMIB_IPFORWARDTABLE)HeapAlloc(GetProcessHeap(), 0, sz);
		if (ft && GetIpForwardTable(ft, &sz, TRUE) == NO_ERROR) {
			for (i = 0; i < ft->dwNumEntries; i++) {
				MIB_IPFORWARDROW *r = &ft->table[i];
				char dst[32], mask[32], gw[32];
				fmt_ip(r->dwForwardDest, dst, sizeof(dst));
				fmt_ip(r->dwForwardMask, mask, sizeof(mask));
				fmt_ip(r->dwForwardNextHop, gw, sizeof(gw));
				printf("%-16s %-16s %-16s %-10lu %lu\n",
					dst, mask, gw, r->dwForwardIfIndex, r->dwForwardMetric1);
			}
		}
		if (ft) HeapFree(GetProcessHeap(), 0, ft);
	}
}

static void show_eth_stats(void) {
	PMIB_IFTABLE it = NULL;
	ULONG sz = 0, i;
	DWORD in_oct = 0, out_oct = 0, in_ucast = 0, out_ucast = 0, in_nucast = 0, out_nucast = 0;
	DWORD in_disc = 0, out_disc = 0, in_err = 0, out_err = 0;

	if (GetIfTable(NULL, &sz, FALSE) == ERROR_INSUFFICIENT_BUFFER && sz > 0) {
		it = (PMIB_IFTABLE)HeapAlloc(GetProcessHeap(), 0, sz);
		if (it && GetIfTable(it, &sz, FALSE) == NO_ERROR) {
			for (i = 0; i < it->dwNumEntries; i++) {
				MIB_IFROW *r = &it->table[i];
				if (r->dwType == MIB_IF_TYPE_LOOPBACK) continue;
				in_oct += r->dwInOctets;
				out_oct += r->dwOutOctets;
				in_ucast += r->dwInUcastPkts;
				out_ucast += r->dwOutUcastPkts;
				in_nucast += r->dwInNUcastPkts;
				out_nucast += r->dwOutNUcastPkts;
				in_disc += r->dwInDiscards;
				out_disc += r->dwOutDiscards;
				in_err += r->dwInErrors;
				out_err += r->dwOutErrors;
			}
		}
		if (it) HeapFree(GetProcessHeap(), 0, it);
	}
	printf("\nInterface Statistics\n\n");
	printf("                           Received            Sent\n");
	printf("Bytes                  %12lu    %12lu\n", in_oct, out_oct);
	printf("Unicast packets        %12lu    %12lu\n", in_ucast, out_ucast);
	printf("Non-unicast packets    %12lu    %12lu\n", in_nucast, out_nucast);
	printf("Discards               %12lu    %12lu\n", in_disc, out_disc);
	printf("Errors                 %12lu    %12lu\n", in_err, out_err);
}

static void show_proto_stats(void) {
	MIB_IPSTATS ips;
	MIB_TCPSTATS tcps;
	MIB_UDPSTATS udps;
	MIB_ICMP icmps;

	if (GetIpStatistics(&ips) == NO_ERROR) {
		printf("\nIPv4 Statistics\n");
		printf("  Packets Received                   = %lu\n", ips.dwInReceives);
		printf("  Packets Delivered                  = %lu\n", ips.dwInDelivers);
		printf("  Output Requests                    = %lu\n", ips.dwOutRequests);
	}
	if (GetIcmpStatistics(&icmps) == NO_ERROR) {
		printf("\nICMPv4 Statistics\n");
		printf("  Messages Received                  = %lu\n", icmps.stats.icmpInStats.dwMsgs);
		printf("  Messages Sent                      = %lu\n", icmps.stats.icmpOutStats.dwMsgs);
	}
	if (GetTcpStatistics(&tcps) == NO_ERROR) {
		printf("\nTCP Statistics for IPv4\n");
		printf("  Active Opens                       = %lu\n", tcps.dwActiveOpens);
		printf("  Passive Opens                      = %lu\n", tcps.dwPassiveOpens);
		printf("  Current Connections                = %lu\n", tcps.dwCurrEstab);
		printf("  Segments Received                  = %lu\n", tcps.dwInSegs);
		printf("  Segments Sent                      = %lu\n", tcps.dwOutSegs);
	}
	if (GetUdpStatistics(&udps) == NO_ERROR) {
		printf("\nUDP Statistics for IPv4\n");
		printf("  Datagrams Received                 = %lu\n", udps.dwInDatagrams);
		printf("  Datagrams Sent                     = %lu\n", udps.dwOutDatagrams);
	}
}

int main(int argc, char **argv) {
	int opt_a = 0, opt_r = 0, opt_e = 0, opt_s = 0;
	int i;

	for (i = 1; i < argc; i++) {
		if (argv[i][0] == '-' || argv[i][0] == '/') {
			const char *p = argv[i] + 1;
			while (*p) {
				switch (*p++) {
				case 'a': case 'A': opt_a = 1; break;
				case 'r': case 'R': opt_r = 1; break;
				case 'e': case 'E': opt_e = 1; break;
				case 's': case 'S': opt_s = 1; break;
				case 'n': case 'N': break;
				case '?': case 'h': case 'H':
					printf("Usage: netstat [-a] [-e] [-n] [-r] [-s]\n");
					return 0;
				}
			}
		}
	}

	if (opt_e) show_eth_stats();
	if (opt_r) show_routes();
	if (opt_s) show_proto_stats();
	if (!opt_e && !opt_r && !opt_s) show_connections(opt_a);
	return 0;
}
