#include <ntosp.h>

const GUID KSMEDIUMSETID_Standard = {
	0x4747B320u, 0x62CEu, 0x11CFu, { 0xA5, 0xD6, 0x28, 0xDB, 0x04, 0xC1, 0x00, 0x00 }
};

VOID ConvertSecondsToTicks(IN ULONG Seconds, OUT PLARGE_INTEGER Ticks) {
	Ticks->HighPart = 0;
	Ticks->LowPart = (Seconds * 10u * 1000u * 1000u) / KeQueryTimeIncrement();
}
