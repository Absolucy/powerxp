#ifndef POWERXP_WOWCOM_SHARED_H
#define POWERXP_WOWCOM_SHARED_H

#define WOWCOM_SECTION L"PowerXpWowComState"
#define WOWCOM_RELEASE L"PowerXpWowComRelease"
#define WOWCOM_STOPPED L"PowerXpWowComStopped"

/* The same little-endian 32-bit layout is used by x86 and PowerPC. */
typedef struct WOWCOM_STATE {
	volatile LONG server_pid;
	volatile LONG server_creates;
	volatile LONG expected_creates;
} WOWCOM_STATE;

/* A class hosted by the native test controller. */
#define WOWCOM_PPC_CLSID { 0xda9d5bb1, 0xecb8, 0x43c7, { 0xa9, 0x29, 0x74, 0x51, 0x89, 0xb3, 0xc2, 0x8b } }
/* A class hosted by the x86 executable. */
#define WOWCOM_X86_CLSID { 0x6823dd0a, 0x1c33, 0x4595, { 0xb6, 0x08, 0x31, 0x21, 0x78, 0xc2, 0x3e, 0x58 } }

#endif
