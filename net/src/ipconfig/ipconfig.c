// Windows XP PowerPC ipconfig.exe using iphlpapi.dll and dhcpc.exe.

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <iphlpapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_mac(const BYTE *addr, UINT len) {
	UINT i;
	for (i = 0; i < len; i++) {
		printf("%02X%s", addr[i], (i + 1 < len) ? "-" : "");
	}
}

static int run_dhcpc(const char *arg) {
	STARTUPINFOA si;
	PROCESS_INFORMATION pi;
	char cmd[128];
	DWORD code = 1;

	memset(&si, 0, sizeof(si));
	memset(&pi, 0, sizeof(pi));
	si.cb = sizeof(si);
	_snprintf(cmd, sizeof(cmd), "C:\\WINDOWS\\system32\\dhcpc.exe %s", arg ? arg : "");
	if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
		printf("Unable to run dhcpc.exe (error %lu).\n", GetLastError());
		return 1;
	}
	WaitForSingleObject(pi.hProcess, 30000);
	GetExitCodeProcess(pi.hProcess, &code);
	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
	return (int)code;
}

static void print_ip_list(const char *label, const IP_ADDR_STRING *head) {
	const IP_ADDR_STRING *p = head;
	int first = 1;
	while (p) {
		if (p->IpAddress.String[0]) {
			if (first) {
				printf("        %-35s : %s\n", label, p->IpAddress.String);
				first = 0;
			} else {
				printf("        %-35s   %s\n", "", p->IpAddress.String);
			}
		}
		p = p->Next;
	}
}

static void print_config(int show_all) {
	PFIXED_INFO fi = NULL;
	PIP_ADAPTER_INFO adapters = NULL, ad;
	ULONG len = 0;
	DWORD err;

	printf("\nWindows IP Configuration\n\n");

	if (show_all) {
		len = 0;
		if (GetNetworkParams(NULL, &len) == ERROR_BUFFER_OVERFLOW && len > 0) {
			fi = (PFIXED_INFO)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, len);
			if (fi && GetNetworkParams(fi, &len) == ERROR_SUCCESS) {
				printf("        Host Name . . . . . . . . . . . . : %s\n", fi->HostName);
				printf("        Primary Dns Suffix  . . . . . . . : %s\n", fi->DomainName);
				printf("        IP Routing Enabled. . . . . . . . : %s\n", fi->EnableRouting ? "Yes" : "No");
				printf("        WINS Proxy Enabled. . . . . . . . : %s\n", fi->EnableProxy ? "Yes" : "No");
				printf("\n");
			}
		}
	}

	len = 0;
	err = GetAdaptersInfo(NULL, &len);
	if (err == ERROR_BUFFER_OVERFLOW && len > 0) {
		adapters = (PIP_ADAPTER_INFO)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, len);
		if (adapters) err = GetAdaptersInfo(adapters, &len);
	}
	if (err != ERROR_SUCCESS || !adapters) {
		printf("No network adapters found.\n");
		if (adapters) HeapFree(GetProcessHeap(), 0, adapters);
		if (fi) HeapFree(GetProcessHeap(), 0, fi);
		return;
	}

	for (ad = adapters; ad; ad = ad->Next) {
		PIP_PER_ADAPTER_INFO per = NULL;
		ULONG per_len = 0;

		printf("Ethernet adapter Local Area Connection:\n\n");
		if (show_all) {
			printf("        Description . . . . . . . . . . . : %s\n",
				ad->Description[0] ? ad->Description : "Apple GMAC Ethernet");
			printf("        Physical Address. . . . . . . . . : ");
			print_mac(ad->Address, ad->AddressLength);
			printf("\n");
			printf("        Dhcp Enabled. . . . . . . . . . . : %s\n", ad->DhcpEnabled ? "Yes" : "No");
		}
		printf("        IP Address. . . . . . . . . . . . : %s\n", ad->IpAddressList.IpAddress.String);
		printf("        Subnet Mask . . . . . . . . . . . : %s\n", ad->IpAddressList.IpMask.String);
		printf("        Default Gateway . . . . . . . . . : %s\n", ad->GatewayList.IpAddress.String);
		if (show_all) {
			if (ad->DhcpEnabled && ad->DhcpServer.IpAddress.String[0]) {
				printf("        DHCP Server . . . . . . . . . . . : %s\n", ad->DhcpServer.IpAddress.String);
			}
			if (GetPerAdapterInfo(ad->Index, NULL, &per_len) == ERROR_BUFFER_OVERFLOW && per_len > 0) {
				per = (PIP_PER_ADAPTER_INFO)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, per_len);
				if (per && GetPerAdapterInfo(ad->Index, per, &per_len) == ERROR_SUCCESS) {
					print_ip_list("DNS Servers . . . . . . . . . . . .", &per->DnsServerList);
				}
				if (per) HeapFree(GetProcessHeap(), 0, per);
			} else if (fi && fi->DnsServerList.IpAddress.String[0]) {
				print_ip_list("DNS Servers . . . . . . . . . . . .", &fi->DnsServerList);
			}
		}
		printf("\n");
	}

	HeapFree(GetProcessHeap(), 0, adapters);
	if (fi) HeapFree(GetProcessHeap(), 0, fi);
}

int main(int argc, char **argv) {
	int show_all = 0;
	int i;

	for (i = 1; i < argc; i++) {
		if (_stricmp(argv[i], "/all") == 0 || _stricmp(argv[i], "-all") == 0) {
			show_all = 1;
		} else if (_stricmp(argv[i], "/renew") == 0 || _stricmp(argv[i], "-renew") == 0) {
			int rc = run_dhcpc("/renew");
			print_config(0);
			return rc;
		} else if (_stricmp(argv[i], "/release") == 0 || _stricmp(argv[i], "-release") == 0) {
			int rc = run_dhcpc("/release");
			print_config(0);
			return rc;
		} else if (_stricmp(argv[i], "/?") == 0 || _stricmp(argv[i], "-h") == 0) {
			printf("USAGE:\n    ipconfig [/all | /renew | /release]\n");
			return 0;
		}
	}

	print_config(show_all);
	return 0;
}
