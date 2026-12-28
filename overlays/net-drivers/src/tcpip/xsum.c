#include <ntddk.h>

ULONG tcpxsum(ULONG Checksum, PUCHAR Source, ULONG Length) {
	ULONG sum = 0;
	ULONG i = 0;
	while (i + 1u < Length) {
		sum += (ULONG)Source[i] | ((ULONG)Source[i + 1u] << 8);
		i += 2u;
	}
	if (i < Length) {
		sum += (ULONG)Source[i];
	}
	sum = (sum & 0xFFFFu) + (sum >> 16);
	sum = (sum & 0xFFFFu) + (sum >> 16);
	Checksum += sum;
	Checksum = (Checksum & 0xFFFFu) + (Checksum >> 16);
	Checksum = (Checksum & 0xFFFFu) + (Checksum >> 16);
	return Checksum & 0xFFFFu;
}
