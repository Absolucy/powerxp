/*
 * ATI Rage 128 / Rage 128 Pro standalone video driver (r128mp.sys) for XP SP1 PPC.
 *
 * Scans Uni-North PCI buses for an ATI Rage 128 controller, exposes \Device\Video0
 * directly to win32k.sys (no videoprt.sys dependency), programs CRTC/PLL/DDA/DAC
 * and the 2D engine, and registers an Inbv reset callback so bugchecks restore
 * Open Firmware's boot display mode cleanly.
 */

#include <ntddk.h>
#include <devioctl.h>
#include <ntddvdeo.h>
#include <stdio.h>
#include <stdarg.h>
#include <runtime.h>
#include <macinfo.h>
#include "r128_xp_regs.h"
#include "r128_cce_ucode.h"

typedef BOOLEAN (*INBV_RESET_DISPLAY_PARAMETERS)(ULONG Columns, ULONG Rows);
NTSYSAPI VOID NTAPI InbvNotifyDisplayOwnershipLost(INBV_RESET_DISPLAY_PARAMETERS ResetDisplayParameters);
NTSYSAPI BOOLEAN NTAPI InbvDisplayString(PUCHAR Str);
NTSYSAPI NTSTATUS NTAPI ZwAllocateVirtualMemory(
	HANDLE ProcessHandle, PVOID *BaseAddress, ULONG_PTR ZeroBits,
	PSIZE_T RegionSize, ULONG AllocationType, ULONG Protect);
NTSYSAPI NTSTATUS NTAPI ZwFreeVirtualMemory(
	HANDLE ProcessHandle, PVOID *BaseAddress, PSIZE_T RegionSize, ULONG FreeType);

static BOOLEAN R128IsImacG3(VOID);

static VOID
R128Log(
	const char *Fmt,
	...
	)
{
	char buf[192];
	va_list ap;
	int n;

	va_start(ap, Fmt);
	n = _vsnprintf(buf, sizeof(buf) - 1, Fmt, ap);
	va_end(ap);
	if (n < 0 || n >= (int)sizeof(buf) - 1) {
		n = (int)sizeof(buf) - 1;
	}
	buf[n] = '\0';
	DbgPrint("%s", buf);
	InbvDisplayString((PUCHAR)buf);
}

#define R128_MMIO_SIZE      0x4000u
#define R128_MAX_VRAM_MAP   0x02000000u // up to 32 MB (falls back 32 -> 16 -> 8 MB)
#define R128_MAX_PCI_BUSES  16u

typedef struct _R128_TIMING {
	ULONG Width;
	ULONG Height;
	ULONG RefreshHz;
	ULONG PixelClock10k; // 10 kHz units (e.g. 6500 = 65.00 MHz)
	ULONG HTotal;
	ULONG HSyncStart;
	ULONG HSyncWidth;
	BOOLEAN HSyncNeg;
	ULONG VTotal;
	ULONG VSyncStart;
	ULONG VSyncWidth;
	BOOLEAN VSyncNeg;
} R128_TIMING, *PR128_TIMING;

static const R128_TIMING s_Timings[] = {
	// 640x480 @ 60 Hz (25.175 MHz)
	{ 640,  480,  60,  2518,  800,  656,  96, TRUE,   525,  490, 2, TRUE  },
	// 640x480 @ 75 Hz (31.500 MHz)
	{ 640,  480,  75,  3150,  840,  656,  64, TRUE,   500,  481, 3, TRUE  },
	// 800x600 @ 60 Hz (40.000 MHz)
	{ 800,  600,  60,  4000, 1056,  840, 128, FALSE,  628,  601, 4, FALSE },
	// 800x600 @ 75 Hz (49.500 MHz)
	{ 800,  600,  75,  4950, 1056,  816,  80, FALSE,  625,  601, 3, FALSE },
	// 1024x768 @ 60 Hz (65.000 MHz)
	{ 1024, 768,  60,  6500, 1344, 1048, 136, TRUE,   806,  771, 6, TRUE  },
	// 1024x768 @ 75 Hz (78.750 MHz, 60.0 kHz H) - VESA 75 Hz & slot-loading iMac G3 CRT
	{ 1024, 768,  75,  7875, 1312, 1040,  96, FALSE,  800,  769, 3, FALSE },
	// 1152x864 @ 75 Hz (108.000 MHz)
	{ 1152, 864,  75, 10800, 1600, 1216, 128, FALSE,  900,  865, 3, FALSE },
	// 1280x960 @ 60 Hz (108.000 MHz)
	{ 1280, 960,  60, 10800, 1800, 1376, 112, FALSE, 1000,  961, 3, FALSE },
	// 1280x1024 @ 60 Hz (108.000 MHz)
	{ 1280, 1024, 60, 10800, 1688, 1328, 112, FALSE, 1066, 1025, 3, FALSE },
	// 1280x1024 @ 75 Hz (135.000 MHz)
	{ 1280, 1024, 75, 13500, 1688, 1296, 144, FALSE, 1066, 1025, 3, FALSE },
	// 1600x1200 @ 60 Hz (162.000 MHz)
	{ 1600, 1200, 60, 16200, 2160, 1664, 192, FALSE, 1250, 1201, 3, FALSE },
};

#define R128_NUM_TIMINGS (sizeof(s_Timings) / sizeof(s_Timings[0]))
#define R128_NUM_MODES   (R128_NUM_TIMINGS * 3u) // 32bpp, 16bpp, 8bpp per timing

typedef struct _R128_BOOT_STATE {
	BOOLEAN Valid;
	ULONG CrtcGenCntl;
	ULONG CrtcExtCntl;
	ULONG DacCntl;
	ULONG CrtcHTotalDisp;
	ULONG CrtcHSyncStrtWid;
	ULONG CrtcVTotalDisp;
	ULONG CrtcVSyncStrtWid;
	ULONG CrtcOffset;
	ULONG CrtcOffsetCntl;
	ULONG CrtcPitch;
	ULONG DdaConfig;
	ULONG DdaOnOff;
	ULONG ConfigCntl;
	ULONG SurfaceCntl;
	ULONG ClockCntlIndex;
	ULONG PpllCntl;
	ULONG PpllRefDiv;
	ULONG PpllDiv[4];
	ULONG HTotalCntl;
	ULONG VclkEcpCntl;
} R128_BOOT_STATE, *PR128_BOOT_STATE;

typedef struct _R128_DEVICE_EXT {
	USHORT VendorId;
	USHORT DeviceId;
	ULONG BusNumber;
	ULONG SlotNumber;
	PHYSICAL_ADDRESS VramPhys;
	PVOID VramBase;
	ULONG VramMappedLength;
	ULONG VramMapCount;
	ULONG VramApertureSize;
	ULONG VramSize;
	PHYSICAL_ADDRESS MmioPhys;
	PUCHAR MmioBase;
	BOOLEAN BusIsLittleEndian;
	BOOLEAN IsPro;
	BOOLEAN ModeWasSet;
	BOOLEAN VramWriteCombined;
	BOOLEAN CcePioReady;
	R128_BOOT_STATE BootState;
	ULONG RefClk10k;    // Crystal frequency in 10 kHz (2950 = 29.50 MHz on Mac99)
	ULONG XClk10k;      // Memory/engine clock in 10 kHz
	ULONG PllMin10k;
	ULONG PllMax10k;
	ULONG CurrentMode;
	ULONG NumModes;
	ULONG ModeTimingIdx[R128_NUM_MODES];
	VIDEO_MODE_INFORMATION Modes[R128_NUM_MODES];
} R128_DEVICE_EXT, *PR128_DEVICE_EXT;

static PR128_DEVICE_EXT s_R128Ext = NULL;

static PVOID
R128MapPhysical(
	PR128_DEVICE_EXT Ext,
	ULONG PhysAddr,
	ULONG Length,
	MEMORY_CACHING_TYPE CacheType
	)
{
	PHYSICAL_ADDRESS busAddr, translated;
	ULONG addrSpace = 0;

	busAddr.QuadPart = (LONGLONG)(ULONGLONG)PhysAddr;
	if (!HalTranslateBusAddress(PCIBus, Ext->BusNumber, busAddr, &addrSpace, &translated)) {
		translated = busAddr;
	}
	return MmMapIoSpace(translated, Length, CacheType);
}

static BOOLEAN
R128DetectBusLittleEndian(VOID)
{
	ULONG ibat3l = 0;
	__asm__ __volatile__("mfspr %0, 535" : "=r"(ibat3l));
	return (BOOLEAN)((ibat3l & 1u) == 0);
}

static ULONG
R128Read32(
	PR128_DEVICE_EXT Ext,
	ULONG Offset
	)
{
	ULONG addr = (ULONG)(ULONG_PTR)Ext->MmioBase + Offset;
	ULONG val;
	if (Ext->BusIsLittleEndian) {
		__asm__ __volatile__("lwz %0, 0(%1) ; sync" : "=r"(val) : "b"(addr) : "memory");
		return val;
	}
	addr ^= 4u;
	__asm__ __volatile__("lwbrx %0, 0, %1 ; sync" : "=r"(val) : "r"(addr) : "memory");
	return val;
}

static VOID
R128Write32(
	PR128_DEVICE_EXT Ext,
	ULONG Offset,
	ULONG Value
	)
{
	ULONG addr = (ULONG)(ULONG_PTR)Ext->MmioBase + Offset;
	if (Ext->BusIsLittleEndian) {
		__asm__ __volatile__("stw %0, 0(%1) ; eieio" : : "r"(Value), "b"(addr) : "memory");
		return;
	}
	addr ^= 4u;
	__asm__ __volatile__("stwbrx %0, 0, %1 ; eieio" : : "r"(Value), "r"(addr) : "memory");
}

static ULONG
R128ReadPll(
	PR128_DEVICE_EXT Ext,
	UCHAR Index
	)
{
	ULONG idx = R128Read32(Ext, R128_CLOCK_CNTL_INDEX);
	idx = (idx & ~0xBFu) | (ULONG)(Index & 0x3Fu);
	R128Write32(Ext, R128_CLOCK_CNTL_INDEX, idx);
	return R128Read32(Ext, R128_CLOCK_CNTL_DATA);
}

static VOID
R128WritePll(
	PR128_DEVICE_EXT Ext,
	UCHAR Index,
	ULONG Value
	)
{
	ULONG idx = R128Read32(Ext, R128_CLOCK_CNTL_INDEX);
	idx = (idx & ~0x3Fu) | (ULONG)(Index & 0x3Fu) | R128_PLL_WR_EN;
	R128Write32(Ext, R128_CLOCK_CNTL_INDEX, idx);
	R128Write32(Ext, R128_CLOCK_CNTL_DATA, Value);
}

static VOID
R128PllWaitUpdate(
	PR128_DEVICE_EXT Ext
	)
{
	ULONG timeout;
	for (timeout = 0; timeout < 1000u; timeout++) {
		if ((R128ReadPll(Ext, R128_PLL_PPLL_REF_DIV) & R128_PPLL_ATOMIC_UPDATE_R) == 0) {
			return;
		}
		KeStallExecutionProcessor(10);
	}
}

static VOID
R128PllLatchUpdate(
	PR128_DEVICE_EXT Ext
	)
{
	ULONG refDiv;
	R128PllWaitUpdate(Ext);
	refDiv = R128ReadPll(Ext, R128_PLL_PPLL_REF_DIV);
	R128WritePll(Ext, R128_PLL_PPLL_REF_DIV, refDiv | R128_PPLL_ATOMIC_UPDATE_R);
}

static BOOLEAN
R128IsSupportedDeviceId(
	USHORT DeviceId,
	BOOLEAN *IsProOut
	)
{
	BOOLEAN isPro = FALSE;
	switch (DeviceId) {
	// Rage 128 Pro (Sawtooth G4 AGP = 0x5046, iMac G3 2000/2001, Cube, etc.)
	case 0x5041: case 0x5042: case 0x5043: case 0x5044:
	case 0x5045: case 0x5046: case 0x5047: case 0x5048:
	case 0x5049: case 0x504A: case 0x504B: case 0x504C:
	case 0x504D: case 0x504E: case 0x504F: case 0x5050:
	case 0x5051: case 0x5052: case 0x5053: case 0x5054:
	case 0x5055: case 0x5056: case 0x5057: case 0x5058:
	case 0x5446: case 0x544C: case 0x5452: case 0x5453:
	case 0x5454: case 0x5455:
		isPro = TRUE;
		break;
	// Rage 128 GL / VR (1999 slot-loading iMac G3, B&W G3)
	case 0x5245: case 0x5246: case 0x5247: case 0x524B: case 0x524C:
	case 0x5345: case 0x5346: case 0x5347: case 0x5348:
	case 0x534B: case 0x534C: case 0x534D: case 0x534E:
	// Rage 128 Mobility M3 / M4 (PowerBook G3 Pismo, iBook)
	case 0x4C45: case 0x4C46: case 0x4D46: case 0x4D4C:
		isPro = FALSE;
		break;
	default:
		return FALSE;
	}
	if (IsProOut != NULL) {
		*IsProOut = isPro;
	}
	return TRUE;
}

static VOID
R128ProbeClocks(
	PR128_DEVICE_EXT Ext
	)
{
	static const ULONG kXclkPostDiv[8] = { 0, 1, 2, 4, 8, 3, 6, 12 };
	ULONG xmRefFb, xclkCntl, refDiv, xFbDiv, postDiv;

	// Apple PowerPC Rage 128 cards use a 29.50 MHz reference crystal.
	Ext->RefClk10k = 2950u;
	Ext->PllMin10k = 12500u;
	Ext->PllMax10k = 25000u;

	xmRefFb = R128ReadPll(Ext, R128_PLL_X_MPLL_REF_FB_DIV);
	xclkCntl = R128ReadPll(Ext, R128_PLL_XCLK_CNTL) & 0x07u;
	refDiv = xmRefFb & 0xFFu;
	xFbDiv = (xmRefFb >> 8) & 0xFFu;
	postDiv = kXclkPostDiv[xclkCntl];
	if (refDiv != 0 && xFbDiv != 0 && postDiv != 0) {
		ULONG den = refDiv * postDiv;
		Ext->XClk10k = (Ext->RefClk10k * 2u * xFbDiv + den / 2u) / den;
	} else {
		Ext->XClk10k = 0;
	}
	if (Ext->XClk10k < 5000u || Ext->XClk10k > 25000u) {
		Ext->XClk10k = Ext->IsPro ? 12500u : 10000u;
	}
}

static VOID
R128BuildModeTable(
	PR128_DEVICE_EXT Ext
	)
{
	static const ULONG kBpps[3] = { 32u, 16u, 8u };
	ULONG t, idx = 0;

	for (t = 0; t < R128_NUM_TIMINGS; t++) {
		const R128_TIMING *tm = &s_Timings[t];
		ULONG d;
		for (d = 0; d < 3u; d++) {
			ULONG bpp = kBpps[d];
			ULONG stride = tm->Width * (bpp / 8u);
			ULONG fbBytes = stride * tm->Height;
			PVIDEO_MODE_INFORMATION m;

			// Reserve 64 KB at the top of mapped VRAM for the hardware cursor.
			if (fbBytes + 0x10000u > Ext->VramApertureSize) {
				continue;
			}

			m = &Ext->Modes[idx];
			RtlZeroMemory(m, sizeof(*m));
			m->Length = sizeof(VIDEO_MODE_INFORMATION);
			m->ModeIndex = idx;
			m->VisScreenWidth = tm->Width;
			m->VisScreenHeight = tm->Height;
			m->ScreenStride = stride;
			m->NumberOfPlanes = 1;
			m->BitsPerPlane = bpp;
			m->Frequency = tm->RefreshHz;
			m->XMillimeter = 300;
			m->YMillimeter = 225;
			m->AttributeFlags = VIDEO_MODE_COLOR | VIDEO_MODE_GRAPHICS;

			if (bpp == 32u) {
				m->NumberRedBits = 8;
				m->NumberGreenBits = 8;
				m->NumberBlueBits = 8;
				m->RedMask = 0x00FF0000u;
				m->GreenMask = 0x0000FF00u;
				m->BlueMask = 0x000000FFu;
			} else if (bpp == 16u) {
				m->NumberRedBits = 5;
				m->NumberGreenBits = 6;
				m->NumberBlueBits = 5;
				m->RedMask = 0x0000F800u;
				m->GreenMask = 0x000007E0u;
				m->BlueMask = 0x0000001Fu;
			} else {
				m->AttributeFlags |= VIDEO_MODE_PALETTE_DRIVEN | VIDEO_MODE_MANAGED_PALETTE;
				m->NumberRedBits = 8;
				m->NumberGreenBits = 8;
				m->NumberBlueBits = 8;
				m->RedMask = 0;
				m->GreenMask = 0;
				m->BlueMask = 0;
			}

			m->VideoMemoryBitmapWidth = tm->Width;
			m->VideoMemoryBitmapHeight = tm->Height;
			Ext->ModeTimingIdx[idx] = t;
			idx++;
		}
	}

	Ext->NumModes = idx;
	Ext->CurrentMode = 0;
}

static VOID
R128ProgramPll(
	PR128_DEVICE_EXT Ext,
	ULONG PixelClock10k
	)
{
	static const struct { ULONG Div; ULONG Code; } kPostDivs[] = {
		{ 1, 0 }, { 2, 1 }, { 4, 2 }, { 8, 3 }, { 3, 4 }, { 6, 6 }, { 12, 7 }
	};
	ULONG refDiv, fbDiv, postCode = 1;
	ULONG i, vco, ppllCntl, clkIdx, div3;

	refDiv = R128ReadPll(Ext, R128_PLL_PPLL_REF_DIV) & R128_PPLL_REF_DIV_MASK;
	if (refDiv < 2u || refDiv > 255u) {
		refDiv = 0x3Bu;
	}

	for (i = 0; i < sizeof(kPostDivs) / sizeof(kPostDivs[0]); i++) {
		vco = PixelClock10k * kPostDivs[i].Div;
		if (vco >= Ext->PllMin10k && vco <= Ext->PllMax10k) {
			postCode = kPostDivs[i].Code;
			break;
		}
	}
	if (i == sizeof(kPostDivs) / sizeof(kPostDivs[0])) {
		vco = PixelClock10k * 2u;
		postCode = 1u;
	}

	fbDiv = (vco * refDiv + (Ext->RefClk10k / 2u)) / Ext->RefClk10k;
	if (fbDiv < 4u) fbDiv = 4u;
	if (fbDiv > R128_PPLL_FB3_DIV_MASK) fbDiv = R128_PPLL_FB3_DIV_MASK;

	clkIdx = R128Read32(Ext, R128_CLOCK_CNTL_INDEX);
	R128Write32(Ext, R128_CLOCK_CNTL_INDEX, (clkIdx & ~R128_PPLL_DIV_SEL_MASK) | R128_PPLL_DIV_SEL_3);

	ppllCntl = R128ReadPll(Ext, R128_PLL_PPLL_CNTL);
	ppllCntl |= R128_PPLL_RESET | R128_PPLL_ATOMIC_UPDATE_EN;
	ppllCntl &= ~R128_PPLL_SLEEP;
	R128WritePll(Ext, R128_PLL_PPLL_CNTL, ppllCntl);

	R128PllWaitUpdate(Ext);
	R128WritePll(Ext, R128_PLL_PPLL_REF_DIV, refDiv);
	R128PllLatchUpdate(Ext);

	div3 = R128ReadPll(Ext, R128_PLL_PPLL_DIV_3);
	div3 &= ~(R128_PPLL_FB3_DIV_MASK | R128_PPLL_POST3_DIV_MASK);
	div3 |= (fbDiv & R128_PPLL_FB3_DIV_MASK) | (postCode << R128_PPLL_POST3_DIV_SHIFT);
	R128PllWaitUpdate(Ext);
	R128WritePll(Ext, R128_PLL_PPLL_DIV_3, div3);
	R128PllLatchUpdate(Ext);

	R128PllWaitUpdate(Ext);
	R128WritePll(Ext, R128_PLL_HTOTAL_CNTL, 0);
	R128PllLatchUpdate(Ext);

	R128PllWaitUpdate(Ext);
	ppllCntl = R128ReadPll(Ext, R128_PLL_PPLL_CNTL);
	ppllCntl &= ~(R128_PPLL_RESET | R128_PPLL_SLEEP |
	              R128_PPLL_ATOMIC_UPDATE_EN | R128_PPLL_VGA_ATOMIC_UPDATE_EN);
	R128WritePll(Ext, R128_PLL_PPLL_CNTL, ppllCntl);
	R128WritePll(Ext, R128_PLL_VCLK_ECP_CNTL,
		(R128ReadPll(Ext, R128_PLL_VCLK_ECP_CNTL) & ~R128_VCLK_SRC_SEL_MASK) | R128_VCLK_SRC_SEL_PPLLCLK);
}

static VOID
R128ProgramDda(
	PR128_DEVICE_EXT Ext,
	ULONG PixelClock10k,
	ULONG Bpp
	)
{
	static const struct { ULONG mb, trcd, trp, twr, cl, tr2w, rloop; } kMemCfg[4] = {
		{ 4, 3, 3, 1, 3, 1, 16 }, // 0: 128-bit SDR SGRAM (1:1)
		{ 4, 1, 2, 1, 2, 1, 16 }, // 1: 64-bit SDR SGRAM (2:1)
		{ 4, 3, 3, 2, 3, 1, 16 }, // 2: 64-bit DDR SGRAM
		{ 4, 1, 2, 1, 2, 1, 16 }, // 3: fallback
	};
	const ULONG fifoWidth = 128u;
	const ULONG fifoDepth = 32u;
	ULONG memType = R128Read32(Ext, R128_MEM_CNTL) & 0x03u;
	ULONG n = Ext->XClk10k * fifoWidth;
	ULONG d = PixelClock10k * Bpp;
	ULONG x, tmp, b, p, shift, ron, roff;

	if (d == 0) {
		return;
	}
	x = (n + d / 2u) / d;
	ron = 4u * kMemCfg[memType].mb +
	      3u * ((kMemCfg[memType].trcd > 2u) ? (kMemCfg[memType].trcd - 2u) : 0u) +
	      2u * kMemCfg[memType].trp +
	      kMemCfg[memType].twr +
	      kMemCfg[memType].cl +
	      kMemCfg[memType].tr2w +
	      x;

	b = 0;
	tmp = x;
	while (tmp != 0) {
		tmp >>= 1;
		b++;
	}
	p = b + 1u;
	if (p > 11u) p = 11u;
	shift = 11u - p;

	ron <<= shift;
	x = ((n << shift) + d / 2u) / d;
	if (x > 0x7FFu) x = 0x7FFu;
	roff = x * (fifoDepth - 4u);
	if (ron > 0xFFFFu) ron = 0xFFFFu;
	if (roff > 0xFFFFu) roff = 0xFFFFu;
	if (ron + kMemCfg[memType].rloop >= roff && roff > 32u) {
		ron = roff / 2u;
	}

	R128Write32(Ext, R128_DDA_CONFIG, (kMemCfg[memType].rloop << 20) | (p << 16) | (x & 0x7FFu));
	R128Write32(Ext, R128_DDA_ON_OFF, (ron << 16) | (roff & 0xFFFFu));
}

static VOID
R128LoadGammaLut(
	PR128_DEVICE_EXT Ext,
	ULONG Bpp
	)
{
	ULONG i;
	R128Write32(Ext, R128_PALETTE_INDEX, 0);
	for (i = 0; i < 256u; i++) {
		ULONG r = i, g = i, b = i;
		if (Bpp == 16u) {
			r = (i & 0xF8u) | (i >> 5);
			g = (i & 0xFCu) | (i >> 6);
			b = (i & 0xF8u) | (i >> 5);
		}
		R128Write32(Ext, R128_PALETTE_DATA, (r << 16) | (g << 8) | b);
	}
}

static VOID
R128StopCcePio(
	PR128_DEVICE_EXT Ext
	)
{
	ULONG i;
	if (Ext == NULL || Ext->MmioBase == NULL || !Ext->CcePioReady) {
		return;
	}
	for (i = 0; i < 100000u; i++) {
		if ((R128Read32(Ext, R128_PM4_STAT) & (R128_PM4_BUSY | R128_PM4_GUI_ACTIVE)) == 0) {
			break;
		}
	}
	R128Write32(Ext, R128_PM4_MICRO_CNTL, 0);
	R128Write32(Ext, R128_PM4_BUFFER_CNTL, R128_PM4_NONPM4 | R128_PM4_BUFFER_CNTL_NOUPDATE);
	Ext->CcePioReady = FALSE;
}

static VOID
R128TryInitCcePio(
	PR128_DEVICE_EXT Ext
	)
{
	ULONG i;

	Ext->CcePioReady = FALSE;
	// QEMU ati-vga has no CCE/PM4 microengine; only arm CCE PIO on real hardware / full R128 emulators.
	if (RUNTIME_BLOCK[RUNTIME_IN_EMULATOR] != NULL) {
		return;
	}

	R128Write32(Ext, R128_PM4_MICRO_CNTL, 0);
	R128Write32(Ext, R128_PM4_BUFFER_CNTL, R128_PM4_NONPM4 | R128_PM4_BUFFER_CNTL_NOUPDATE);

	R128Write32(Ext, R128_PM4_MICROCODE_ADDR, 0);
	for (i = 0; i < R128_CCE_UCODE_ENTRIES; i++) {
		R128Write32(Ext, R128_PM4_MICROCODE_DATAH, s_R128CceUcode[i * 2u]);
		R128Write32(Ext, R128_PM4_MICROCODE_DATAL, s_R128CceUcode[i * 2u + 1u]);
	}

	R128Write32(Ext, R128_PM4_BUFFER_CNTL,
		R128_PM4_64PIO_64VCPIO_64INDPIO | R128_PM4_BUFFER_CNTL_NOUPDATE);
	(VOID)R128Read32(Ext, R128_PM4_BUFFER_ADDR);
	R128Write32(Ext, R128_PM4_MICRO_CNTL, R128_PM4_MICRO_FREERUN);

	// Self-test CCE PIO by writing a sentinel to GUI_SCRATCH_REG0 through PM4_FIFO_DATA_EVEN/ODD.
	R128Write32(Ext, R128_GUI_SCRATCH_REG0, 0x12345678u);
	for (i = 0; i < 10000u; i++) {
		if ((R128Read32(Ext, R128_PM4_STAT) & R128_PM4_FIFOCNT_MASK) >= 4u) {
			break;
		}
	}
	if ((R128Read32(Ext, R128_PM4_STAT) & R128_PM4_FIFOCNT_MASK) < 4u) {
		goto fail;
	}

	R128Write32(Ext, R128_PM4_FIFO_DATA_EVEN, R128_CCE_PACKET0(R128_GUI_SCRATCH_REG0, 0));
	R128Write32(Ext, R128_PM4_FIFO_DATA_ODD, 0xA55A1280u);

	for (i = 0; i < 50000u; i++) {
		if ((R128Read32(Ext, R128_PM4_STAT) & (R128_PM4_BUSY | R128_PM4_GUI_ACTIVE)) == 0 &&
		    R128Read32(Ext, R128_GUI_SCRATCH_REG0) == 0xA55A1280u) {
			Ext->CcePioReady = TRUE;
			R128Log("[r128mp] CCE PIO microcode active (self-test ok)\n");
			return;
		}
	}

fail:
	R128Write32(Ext, R128_PM4_MICRO_CNTL, 0);
	R128Write32(Ext, R128_PM4_BUFFER_CNTL, R128_PM4_NONPM4 | R128_PM4_BUFFER_CNTL_NOUPDATE);
	R128Log("[r128mp] CCE PIO self-test failed (stat=%08lx scratch=%08lx); using MMIO 2D\n",
		R128Read32(Ext, R128_PM4_STAT), R128Read32(Ext, R128_GUI_SCRATCH_REG0));
}

static VOID
R128Init2DEngine(
	PR128_DEVICE_EXT Ext,
	ULONG PitchPixels
	)
{
	ULONG i, clkIdx, mclkCntl, resetCntl;

	R128StopCcePio(Ext);

	R128Write32(Ext, R128_SCALE_3D_CNTL, 0);
	R128Write32(Ext, R128_PC_NGUI_CTLSTAT,
		R128Read32(Ext, R128_PC_NGUI_CTLSTAT) | R128_PC_FLUSH_ALL);
	for (i = 0; i < 10000u; i++) {
		if ((R128Read32(Ext, R128_PC_NGUI_CTLSTAT) & R128_PC_BUSY) == 0) {
			break;
		}
	}

	// Force GUI engine clocks on during soft-reset (required on real Rage 128 silicon).
	clkIdx = R128Read32(Ext, R128_CLOCK_CNTL_INDEX);
	mclkCntl = R128ReadPll(Ext, R128_PLL_MCLK_CNTL);
	R128WritePll(Ext, R128_PLL_MCLK_CNTL, mclkCntl | 0x00030000u);

	resetCntl = R128Read32(Ext, R128_GEN_RESET_CNTL);
	R128Write32(Ext, R128_GEN_RESET_CNTL, resetCntl | R128_SOFT_RESET_GUI);
	(VOID)R128Read32(Ext, R128_GEN_RESET_CNTL);
	R128Write32(Ext, R128_GEN_RESET_CNTL, resetCntl & ~R128_SOFT_RESET_GUI);
	(VOID)R128Read32(Ext, R128_GEN_RESET_CNTL);

	R128WritePll(Ext, R128_PLL_MCLK_CNTL, mclkCntl);
	R128Write32(Ext, R128_CLOCK_CNTL_INDEX, clkIdx);
	R128Write32(Ext, R128_GEN_RESET_CNTL, resetCntl);

	R128Write32(Ext, R128_PM4_MICRO_CNTL, 0);
	R128Write32(Ext, R128_PM4_BUFFER_CNTL, R128_PM4_NONPM4 | R128_PM4_BUFFER_CNTL_NOUPDATE);

	for (i = 0; i < 10000u; i++) {
		if ((R128Read32(Ext, R128_GUI_STAT) & R128_GUI_FIFOCNT_MASK) >= 16u) {
			break;
		}
	}

	R128Write32(Ext, R128_DEFAULT_OFFSET, 0);
	R128Write32(Ext, R128_DEFAULT_PITCH, PitchPixels >> 3);
	R128Write32(Ext, R128_AUX_SC_CNTL, 0);
	R128Write32(Ext, R128_DEFAULT_SC_BOTTOM_RIGHT, 0x1FFF1FFFu);
	R128Write32(Ext, R128_SC_TOP_LEFT, 0x00000000u);
	R128Write32(Ext, R128_SC_BOTTOM_RIGHT, 0x1FFF1FFFu);
	R128Write32(Ext, R128_DP_WRITE_MASK, 0xFFFFFFFFu);
	R128Write32(Ext, R128_DP_CNTL, R128_DST_X_LEFT_TO_RIGHT | R128_DST_Y_TOP_TO_BOTTOM);
	R128Write32(Ext, R128_DP_DATATYPE, R128Read32(Ext, R128_DP_DATATYPE) & ~R128_HOST_BIG_ENDIAN_EN);

	R128TryInitCcePio(Ext);
}

static VOID
R128SaveBootState(
	PR128_DEVICE_EXT Ext
	)
{
	PR128_BOOT_STATE bs = &Ext->BootState;
	ULONG crtcGen;

	RtlZeroMemory(bs, sizeof(*bs));
	if (Ext->MmioBase == NULL) {
		return;
	}

	crtcGen = R128Read32(Ext, R128_CRTC_GEN_CNTL);
	if ((crtcGen & R128_CRTC_EN) == 0) {
		return;
	}

	bs->CrtcGenCntl = crtcGen;
	bs->CrtcExtCntl = R128Read32(Ext, R128_CRTC_EXT_CNTL);
	bs->DacCntl = R128Read32(Ext, R128_DAC_CNTL);
	bs->CrtcHTotalDisp = R128Read32(Ext, R128_CRTC_H_TOTAL_DISP);
	bs->CrtcHSyncStrtWid = R128Read32(Ext, R128_CRTC_H_SYNC_STRT_WID);
	bs->CrtcVTotalDisp = R128Read32(Ext, R128_CRTC_V_TOTAL_DISP);
	bs->CrtcVSyncStrtWid = R128Read32(Ext, R128_CRTC_V_SYNC_STRT_WID);
	bs->CrtcOffset = R128Read32(Ext, R128_CRTC_OFFSET);
	bs->CrtcOffsetCntl = R128Read32(Ext, R128_CRTC_OFFSET_CNTL);
	bs->CrtcPitch = R128Read32(Ext, R128_CRTC_PITCH);
	bs->DdaConfig = R128Read32(Ext, R128_DDA_CONFIG);
	bs->DdaOnOff = R128Read32(Ext, R128_DDA_ON_OFF);
	bs->ConfigCntl = R128Read32(Ext, R128_CONFIG_CNTL);
	bs->SurfaceCntl = R128Read32(Ext, R128_SURFACE_CNTL);

	bs->ClockCntlIndex = R128Read32(Ext, R128_CLOCK_CNTL_INDEX);
	bs->PpllCntl = R128ReadPll(Ext, R128_PLL_PPLL_CNTL);
	bs->PpllRefDiv = R128ReadPll(Ext, R128_PLL_PPLL_REF_DIV);
	bs->PpllDiv[0] = R128ReadPll(Ext, R128_PLL_PPLL_DIV_0);
	bs->PpllDiv[1] = R128ReadPll(Ext, R128_PLL_PPLL_DIV_1);
	bs->PpllDiv[2] = R128ReadPll(Ext, R128_PLL_PPLL_DIV_2);
	bs->PpllDiv[3] = R128ReadPll(Ext, R128_PLL_PPLL_DIV_3);
	bs->HTotalCntl = R128ReadPll(Ext, R128_PLL_HTOTAL_CNTL);
	bs->VclkEcpCntl = R128ReadPll(Ext, R128_PLL_VCLK_ECP_CNTL);
	R128Write32(Ext, R128_CLOCK_CNTL_INDEX, bs->ClockCntlIndex);

	bs->Valid = TRUE;
}

static VOID
R128RestoreBootState(
	PR128_DEVICE_EXT Ext
	)
{
	PR128_BOOT_STATE bs = &Ext->BootState;
	ULONG i, ppllCntl;

	if (Ext == NULL || Ext->MmioBase == NULL || !bs->Valid || !Ext->ModeWasSet) {
		return;
	}

	R128StopCcePio(Ext);

	for (i = 0; i < 4000u; i++) {
		if ((R128Read32(Ext, R128_GUI_STAT) & R128_GUI_ACTIVE) == 0) {
			break;
		}
	}
	R128Write32(Ext, R128_PC_NGUI_CTLSTAT,
		R128Read32(Ext, R128_PC_NGUI_CTLSTAT) | R128_PC_FLUSH_ALL);
	for (i = 0; i < 2000u; i++) {
		if ((R128Read32(Ext, R128_PC_NGUI_CTLSTAT) & R128_PC_BUSY) == 0) {
			break;
		}
	}

	R128Write32(Ext, R128_CRTC_EXT_CNTL, bs->CrtcExtCntl | R128_CRTC_DISPLAY_DIS);
	R128Write32(Ext, R128_CRTC_GEN_CNTL, bs->CrtcGenCntl & ~R128_CRTC_CUR_EN);
	R128Write32(Ext, R128_CRTC_H_TOTAL_DISP, bs->CrtcHTotalDisp);
	R128Write32(Ext, R128_CRTC_H_SYNC_STRT_WID, bs->CrtcHSyncStrtWid);
	R128Write32(Ext, R128_CRTC_V_TOTAL_DISP, bs->CrtcVTotalDisp);
	R128Write32(Ext, R128_CRTC_V_SYNC_STRT_WID, bs->CrtcVSyncStrtWid);
	R128Write32(Ext, R128_CRTC_PITCH, bs->CrtcPitch);
	R128Write32(Ext, R128_CRTC_OFFSET, bs->CrtcOffset);
	R128Write32(Ext, R128_CRTC_OFFSET_CNTL, bs->CrtcOffsetCntl);

	ppllCntl = bs->PpllCntl | R128_PPLL_RESET | R128_PPLL_ATOMIC_UPDATE_EN;
	ppllCntl &= ~R128_PPLL_SLEEP;
	R128WritePll(Ext, R128_PLL_PPLL_CNTL, ppllCntl);

	R128PllWaitUpdate(Ext);
	R128WritePll(Ext, R128_PLL_PPLL_REF_DIV, bs->PpllRefDiv & ~R128_PPLL_ATOMIC_UPDATE_R);
	R128PllLatchUpdate(Ext);

	for (i = 0; i < 4u; i++) {
		R128PllWaitUpdate(Ext);
		R128WritePll(Ext, (UCHAR)(R128_PLL_PPLL_DIV_0 + i), bs->PpllDiv[i]);
		R128PllLatchUpdate(Ext);
	}

	R128PllWaitUpdate(Ext);
	R128WritePll(Ext, R128_PLL_HTOTAL_CNTL, bs->HTotalCntl);
	R128PllLatchUpdate(Ext);

	R128PllWaitUpdate(Ext);
	R128Write32(Ext, R128_CLOCK_CNTL_INDEX, bs->ClockCntlIndex);
	R128WritePll(Ext, R128_PLL_PPLL_CNTL,
		bs->PpllCntl & ~(R128_PPLL_RESET | R128_PPLL_SLEEP |
		                 R128_PPLL_ATOMIC_UPDATE_EN | R128_PPLL_VGA_ATOMIC_UPDATE_EN));
	R128WritePll(Ext, R128_PLL_VCLK_ECP_CNTL, bs->VclkEcpCntl);
	R128Write32(Ext, R128_CLOCK_CNTL_INDEX, bs->ClockCntlIndex);

	R128Write32(Ext, R128_DDA_CONFIG, bs->DdaConfig);
	R128Write32(Ext, R128_DDA_ON_OFF, bs->DdaOnOff);
	R128Write32(Ext, R128_CONFIG_CNTL, bs->ConfigCntl);
	R128Write32(Ext, R128_SURFACE_CNTL, bs->SurfaceCntl);
	R128Write32(Ext, R128_DAC_CNTL, bs->DacCntl);
	R128LoadGammaLut(Ext, 32u);
	R128Write32(Ext, R128_CRTC_EXT_CNTL, bs->CrtcExtCntl);

	Ext->ModeWasSet = FALSE;
}

static BOOLEAN
R128InbvResetDisplay(
	ULONG Columns,
	ULONG Rows
	)
{
	UNREFERENCED_PARAMETER(Columns);
	UNREFERENCED_PARAMETER(Rows);
	R128RestoreBootState(s_R128Ext);
	return TRUE;
}

static NTSTATUS
R128SetMode(
	PR128_DEVICE_EXT Ext,
	ULONG ModeIndex
	)
{
	const R128_TIMING *tm;
	PVIDEO_MODE_INFORMATION mode;
	PR128_BOOT_STATE bs = &Ext->BootState;
	ULONG bpp, pixWidthBits;
	ULONG hTotalDisp, hSyncStrtWid, vTotalDisp, vSyncStrtWid;
	ULONG crtcGen, crtcExt, dacCntl;
	BOOLEAN keepBootTiming = FALSE;

	if (ModeIndex >= Ext->NumModes) {
		return STATUS_INVALID_PARAMETER;
	}

	mode = &Ext->Modes[ModeIndex];
	tm = &s_Timings[Ext->ModeTimingIdx[ModeIndex]];
	bpp = mode->BitsPerPlane;
	if (bpp == 32u) {
		pixWidthBits = R128_CRTC_PIX_WIDTH_32BPP;
	} else if (bpp == 16u) {
		pixWidthBits = R128_CRTC_PIX_WIDTH_16BPP;
	} else {
		pixWidthBits = R128_CRTC_PIX_WIDTH_8BPP;
	}

	// Preserve Apple Open Firmware's factory-calibrated CRT timings and PLL on slot-loading
	// iMac G3 whenever the requested resolution matches the boot mode (typically 1024x768 @ 75 Hz).
	if (R128IsImacG3() && bs->Valid) {
		ULONG bootW = (((bs->CrtcHTotalDisp >> 16) & 0xFFu) + 1u) * 8u;
		ULONG bootH = ((bs->CrtcVTotalDisp >> 16) & 0x7FFu) + 1u;
		if (tm->Width == bootW && tm->Height == bootH) {
			keepBootTiming = TRUE;
		}
	}

	// Hand display ownership from bootvid to win32k, keeping boot-state restore for bugchecks.
	InbvNotifyDisplayOwnershipLost(R128InbvResetDisplay);

	R128Write32(Ext, R128_OVR_CLR, 0);
	R128Write32(Ext, R128_OVR_WID_LEFT_RIGHT, 0);
	R128Write32(Ext, R128_OVR_WID_TOP_BOTTOM, 0);
	R128Write32(Ext, R128_OV0_SCALE_CNTL, 0);
	R128Write32(Ext, R128_GEN_INT_CNTL, 0);

	if (keepBootTiming) {
		if (Ext->ModeWasSet) {
			ULONG i, ppllCntl;
			R128Write32(Ext, R128_CRTC_EXT_CNTL, bs->CrtcExtCntl | R128_CRTC_DISPLAY_DIS);
			R128Write32(Ext, R128_CRTC_H_TOTAL_DISP, bs->CrtcHTotalDisp);
			R128Write32(Ext, R128_CRTC_H_SYNC_STRT_WID, bs->CrtcHSyncStrtWid);
			R128Write32(Ext, R128_CRTC_V_TOTAL_DISP, bs->CrtcVTotalDisp);
			R128Write32(Ext, R128_CRTC_V_SYNC_STRT_WID, bs->CrtcVSyncStrtWid);

			ppllCntl = bs->PpllCntl | R128_PPLL_RESET | R128_PPLL_ATOMIC_UPDATE_EN;
			ppllCntl &= ~R128_PPLL_SLEEP;
			R128WritePll(Ext, R128_PLL_PPLL_CNTL, ppllCntl);

			R128PllWaitUpdate(Ext);
			R128WritePll(Ext, R128_PLL_PPLL_REF_DIV, bs->PpllRefDiv & ~R128_PPLL_ATOMIC_UPDATE_R);
			R128PllLatchUpdate(Ext);

			for (i = 0; i < 4u; i++) {
				R128PllWaitUpdate(Ext);
				R128WritePll(Ext, (UCHAR)(R128_PLL_PPLL_DIV_0 + i), bs->PpllDiv[i]);
				R128PllLatchUpdate(Ext);
			}

			R128PllWaitUpdate(Ext);
			R128WritePll(Ext, R128_PLL_HTOTAL_CNTL, bs->HTotalCntl);
			R128PllLatchUpdate(Ext);

			R128PllWaitUpdate(Ext);
			R128Write32(Ext, R128_CLOCK_CNTL_INDEX, bs->ClockCntlIndex);
			R128WritePll(Ext, R128_PLL_PPLL_CNTL,
				bs->PpllCntl & ~(R128_PPLL_RESET | R128_PPLL_SLEEP |
				                 R128_PPLL_ATOMIC_UPDATE_EN | R128_PPLL_VGA_ATOMIC_UPDATE_EN));
			R128WritePll(Ext, R128_PLL_VCLK_ECP_CNTL, bs->VclkEcpCntl);
			R128Write32(Ext, R128_CLOCK_CNTL_INDEX, bs->ClockCntlIndex);
		}

		crtcGen = (bs->CrtcGenCntl & ~((7u << 8) | R128_CRTC_CUR_EN)) |
		          pixWidthBits | R128_CRTC_EXT_DISP_EN | R128_CRTC_EN;
		R128Write32(Ext, R128_CRTC_GEN_CNTL, crtcGen);
		R128Write32(Ext, R128_CRTC_PITCH, tm->Width >> 3);
		R128Write32(Ext, R128_CRTC_OFFSET, 0);
		R128Write32(Ext, R128_CRTC_OFFSET_CNTL, bs->CrtcOffsetCntl & ~(1u << 15));

		if ((bs->CrtcGenCntl & (7u << 8)) == pixWidthBits) {
			R128Write32(Ext, R128_DDA_CONFIG, bs->DdaConfig);
			R128Write32(Ext, R128_DDA_ON_OFF, bs->DdaOnOff);
		} else {
			R128ProgramDda(Ext, tm->PixelClock10k, bpp);
		}

		// Disable host-aperture byte swapping so VRAM holds native LE pixels for CRTC and 2D engine.
		R128Write32(Ext, R128_CONFIG_CNTL, R128Read32(Ext, R128_CONFIG_CNTL) & ~0x0Fu);
		R128Write32(Ext, R128_SURFACE_CNTL, 0);

		dacCntl = R128Read32(Ext, R128_DAC_CNTL);
		dacCntl = (dacCntl & ~(R128_DAC_PDWN | R128_DAC_BLANKING)) |
		          R128_DAC_8BIT_EN | R128_DAC_MASK_ALL | R128_DAC_PALETTE2_SNOOP_EN;
		R128Write32(Ext, R128_DAC_CNTL, dacCntl);
		R128LoadGammaLut(Ext, bpp);

		if (Ext->ModeWasSet) {
			R128Write32(Ext, R128_CRTC_EXT_CNTL, bs->CrtcExtCntl);
		}
	} else {
		crtcExt = R128Read32(Ext, R128_CRTC_EXT_CNTL);
		R128Write32(Ext, R128_CRTC_EXT_CNTL, crtcExt | R128_CRTC_DISPLAY_DIS);

		hTotalDisp = (((tm->HTotal / 8u) - 1u) & 0x1FFu) |
		             ((((tm->Width / 8u) - 1u) & 0xFFu) << 16);
		hSyncStrtWid = ((tm->HSyncStart - 8u) & 0xFFFu) |
		               (((tm->HSyncWidth / 8u) & 0x3Fu) << 16) |
		               (tm->HSyncNeg ? R128_CRTC_H_SYNC_POL : 0u);
		vTotalDisp = ((tm->VTotal - 1u) & 0x7FFu) |
		             (((tm->Height - 1u) & 0x7FFu) << 16);
		vSyncStrtWid = ((tm->VSyncStart - 1u) & 0x7FFu) |
		               ((tm->VSyncWidth & 0x1Fu) << 16) |
		               (tm->VSyncNeg ? R128_CRTC_V_SYNC_POL : 0u);

		crtcGen = pixWidthBits | R128_CRTC_EXT_DISP_EN | R128_CRTC_EN;
		R128Write32(Ext, R128_CRTC_GEN_CNTL, crtcGen);
		R128Write32(Ext, R128_CRTC_H_TOTAL_DISP, hTotalDisp);
		R128Write32(Ext, R128_CRTC_H_SYNC_STRT_WID, hSyncStrtWid);
		R128Write32(Ext, R128_CRTC_V_TOTAL_DISP, vTotalDisp);
		R128Write32(Ext, R128_CRTC_V_SYNC_STRT_WID, vSyncStrtWid);
		R128Write32(Ext, R128_CRTC_PITCH, tm->Width >> 3);
		R128Write32(Ext, R128_CRTC_OFFSET, 0);
		R128Write32(Ext, R128_CRTC_OFFSET_CNTL, 0x00010000u);

		R128ProgramPll(Ext, tm->PixelClock10k);
		R128ProgramDda(Ext, tm->PixelClock10k, bpp);

		// Disable host-aperture byte swapping so VRAM holds native LE pixels for CRTC and 2D engine.
		R128Write32(Ext, R128_CONFIG_CNTL, R128Read32(Ext, R128_CONFIG_CNTL) & ~0x0Fu);
		R128Write32(Ext, R128_SURFACE_CNTL, 0);

		dacCntl = R128Read32(Ext, R128_DAC_CNTL);
		dacCntl = (dacCntl & ~(R128_DAC_PDWN | R128_DAC_BLANKING)) |
		          R128_DAC_8BIT_EN | R128_DAC_MASK_ALL | R128_DAC_PALETTE2_SNOOP_EN;
		R128Write32(Ext, R128_DAC_CNTL, dacCntl);
		R128LoadGammaLut(Ext, bpp);

		crtcExt = (crtcExt & ~(R128_CRTC_DISPLAY_DIS | R128_CRTC_HSYNC_DIS | R128_CRTC_VSYNC_DIS)) |
		          R128_VGA_ATI_LINEAR | R128_XCRT_CNT_EN | R128_CRTC_CRT_ON;
		R128Write32(Ext, R128_CRTC_EXT_CNTL, crtcExt);
	}

	R128Init2DEngine(Ext, tm->Width);

	Ext->CurrentMode = ModeIndex;
	Ext->ModeWasSet = TRUE;
	R128Log("[r128mp] mode %lu set: %lux%lux%lu @ %luHz (%s)\n",
		ModeIndex, tm->Width, tm->Height, bpp, tm->RefreshHz,
		keepBootTiming ? "of-timing" : "prog");
	return STATUS_SUCCESS;
}

static NTSTATUS
R128CreateClose(
	IN PDEVICE_OBJECT DeviceObject,
	IN PIRP Irp
	)
{
	UNREFERENCED_PARAMETER(DeviceObject);
	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = 0;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);
	return STATUS_SUCCESS;
}

static NTSTATUS
R128DeviceControl(
	IN PDEVICE_OBJECT DeviceObject,
	IN PIRP Irp
	)
{
	PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(Irp);
	PR128_DEVICE_EXT ext = (PR128_DEVICE_EXT)DeviceObject->DeviceExtension;
	PVOID buf = Irp->AssociatedIrp.SystemBuffer;
	ULONG inLen = irpSp->Parameters.DeviceIoControl.InputBufferLength;
	ULONG outLen = irpSp->Parameters.DeviceIoControl.OutputBufferLength;
	NTSTATUS status = STATUS_SUCCESS;
	ULONG_PTR info = 0;

	switch (irpSp->Parameters.DeviceIoControl.IoControlCode) {
	case IOCTL_VIDEO_INIT_WIN32K_CALLBACKS:
		if (outLen < sizeof(VIDEO_WIN32K_CALLBACKS) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_WIN32K_CALLBACKS cb = (PVIDEO_WIN32K_CALLBACKS)buf;
			cb->bACPI = FALSE;
			cb->pPhysDeviceObject = NULL;
			cb->DualviewFlags = 0;
			info = sizeof(VIDEO_WIN32K_CALLBACKS);
		}
		break;

	case IOCTL_VIDEO_USE_DEVICE_IN_SESSION:
		if (outLen >= sizeof(VIDEO_DEVICE_SESSION_STATUS) && buf != NULL) {
			PVIDEO_DEVICE_SESSION_STATUS st = (PVIDEO_DEVICE_SESSION_STATUS)buf;
			st->bSuccess = TRUE;
			info = sizeof(VIDEO_DEVICE_SESSION_STATUS);
		}
		break;

	case IOCTL_VIDEO_QUERY_NUM_AVAIL_MODES:
		if (outLen < sizeof(VIDEO_NUM_MODES) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_NUM_MODES nm = (PVIDEO_NUM_MODES)buf;
			nm->NumModes = ext->NumModes;
			nm->ModeInformationLength = sizeof(VIDEO_MODE_INFORMATION);
			info = sizeof(VIDEO_NUM_MODES);
		}
		break;

	case IOCTL_VIDEO_QUERY_AVAIL_MODES: {
		ULONG bytes = ext->NumModes * sizeof(VIDEO_MODE_INFORMATION);
		if (outLen < bytes || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			RtlCopyMemory(buf, ext->Modes, bytes);
			info = bytes;
		}
		break;
	}

	case IOCTL_VIDEO_QUERY_CURRENT_MODE:
		if (outLen < sizeof(VIDEO_MODE_INFORMATION) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			RtlCopyMemory(buf, &ext->Modes[ext->CurrentMode], sizeof(VIDEO_MODE_INFORMATION));
			info = sizeof(VIDEO_MODE_INFORMATION);
		}
		break;

	case IOCTL_VIDEO_SET_CURRENT_MODE:
		if (inLen < sizeof(VIDEO_MODE) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			ULONG modeIdx = ((PVIDEO_MODE)buf)->RequestedMode & 0x0FFFFFFFu;
			status = R128SetMode(ext, modeIdx);
			if (NT_SUCCESS(status) && outLen >= sizeof(ULONG)) {
				*(PULONG)buf = 0;
				info = sizeof(ULONG);
			}
		}
		break;

	case IOCTL_VIDEO_RESET_DEVICE:
		if (ext->MmioBase != NULL) {
			R128StopCcePio(ext);
			R128Write32(ext, R128_CRTC_GEN_CNTL,
				R128Read32(ext, R128_CRTC_GEN_CNTL) & ~R128_CRTC_CUR_EN);
		}
		break;

	case IOCTL_VIDEO_MAP_VIDEO_MEMORY:
		if (inLen < sizeof(VIDEO_MEMORY) || outLen < sizeof(VIDEO_MEMORY_INFORMATION) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_MEMORY_INFORMATION outMem = (PVIDEO_MEMORY_INFORMATION)buf;
			if (ext->VramBase == NULL) {
				ULONG mapLen = ext->VramApertureSize;
				ext->VramWriteCombined = FALSE;
				// Prefer MmWriteCombined (WIMG=0100) for G3/G4 32-byte store gathering.
				while (mapLen >= 0x00800000u && ext->VramBase == NULL) {
					ext->VramBase = R128MapPhysical(ext, ext->VramPhys.LowPart, mapLen, MmWriteCombined);
					if (ext->VramBase != NULL) {
						ext->VramWriteCombined = TRUE;
						break;
					}
					ext->VramBase = R128MapPhysical(ext, ext->VramPhys.LowPart, mapLen, MmNonCached);
					if (ext->VramBase != NULL) {
						break;
					}
					mapLen >>= 1;
				}
				if (ext->VramBase != NULL) {
					ext->VramMappedLength = mapLen;
					ext->VramMapCount = 0;
					R128Log("[r128mp] mapped %lu MB VRAM at %p (%s)\n",
						mapLen >> 20, ext->VramBase,
						ext->VramWriteCombined ? "write-combined" : "non-cached");
				}
			}
			if (ext->VramBase != NULL) {
				ext->VramMapCount++;
				outMem->VideoRamBase = ext->VramBase;
				outMem->VideoRamLength = ext->VramMappedLength;
				outMem->FrameBufferBase = ext->VramBase;
				outMem->FrameBufferLength = ext->VramMappedLength;
				info = sizeof(VIDEO_MEMORY_INFORMATION);
			} else {
				status = STATUS_INSUFFICIENT_RESOURCES;
			}
		}
		break;

	case IOCTL_VIDEO_UNMAP_VIDEO_MEMORY:
		if (inLen < sizeof(VIDEO_MEMORY) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_MEMORY inMem = (PVIDEO_MEMORY)buf;
			if (ext->VramBase != NULL &&
			    (inMem->RequestedVirtualAddress == ext->VramBase || inMem->RequestedVirtualAddress == NULL)) {
				if (ext->VramMapCount > 0) {
					ext->VramMapCount--;
				}
				if (ext->VramMapCount == 0) {
					MmUnmapIoSpace(ext->VramBase, ext->VramMappedLength);
					ext->VramBase = NULL;
					ext->VramMappedLength = 0;
				}
			}
		}
		break;

	case IOCTL_VIDEO_SHARE_VIDEO_MEMORY:
		if (inLen < sizeof(VIDEO_SHARE_MEMORY) || outLen < sizeof(VIDEO_SHARE_MEMORY_INFORMATION) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_SHARE_MEMORY inShare = (PVIDEO_SHARE_MEMORY)buf;
			PVIDEO_SHARE_MEMORY_INFORMATION outShare = (PVIDEO_SHARE_MEMORY_INFORMATION)buf;
			HANDLE procHandle = inShare->ProcessHandle ? inShare->ProcessHandle : NtCurrentProcess();
			ULONG viewOffset = inShare->ViewOffset;
			ULONG viewSize = inShare->ViewSize;
			ULONG maxLen = ext->VramMappedLength ? ext->VramMappedLength : ext->VramApertureSize;

			if (viewSize == 0 || viewOffset >= maxLen) {
				status = STATUS_INVALID_PARAMETER;
			} else {
				if (viewSize > maxLen - viewOffset) {
					viewSize = maxLen - viewOffset;
				}
				viewSize = (viewSize + 0xFFFFu) & ~0xFFFFu;
				if (viewSize > maxLen - viewOffset) {
					viewSize = (maxLen - viewOffset) & ~0xFFFFu;
				}
				if (viewSize == 0) {
					status = STATUS_INVALID_PARAMETER;
				} else if (ext->BusIsLittleEndian) {
					// True little-endian PCI bridge: map BAR0 directly into user space (write-combined).
					UNICODE_STRING physName;
					OBJECT_ATTRIBUTES oa;
					HANDLE hSection = NULL;
					PHYSICAL_ADDRESS busAddr, translated;
					ULONG addrSpace = 0;
					LARGE_INTEGER secOff;
					PVOID baseAddr = NULL;
					SIZE_T mapSize = viewSize;
					ULONG protect = PAGE_READWRITE | (ext->VramWriteCombined ? PAGE_WRITECOMBINE : PAGE_NOCACHE);

					RtlInitUnicodeString(&physName, L"\\Device\\PhysicalMemory");
					InitializeObjectAttributes(&oa, &physName, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);
					status = ZwOpenSection(&hSection, SECTION_ALL_ACCESS, &oa);
					if (NT_SUCCESS(status)) {
						busAddr.QuadPart = ext->VramPhys.QuadPart + (LONGLONG)viewOffset;
						if (!HalTranslateBusAddress(PCIBus, ext->BusNumber, busAddr, &addrSpace, &translated)) {
							translated = busAddr;
						}
						secOff.QuadPart = translated.QuadPart;
						status = ZwMapViewOfSection(
							hSection, procHandle, &baseAddr, 0,
							mapSize, &secOff, &mapSize, ViewUnmap, 0, protect);
						if (!NT_SUCCESS(status) && (protect & PAGE_WRITECOMBINE)) {
							baseAddr = NULL;
							mapSize = viewSize;
							secOff.QuadPart = translated.QuadPart;
							status = ZwMapViewOfSection(
								hSection, procHandle, &baseAddr, 0,
								mapSize, &secOff, &mapSize, ViewUnmap, 0,
								PAGE_READWRITE | PAGE_NOCACHE);
						}
						ZwClose(hSection);
						if (NT_SUCCESS(status)) {
							outShare->SharedViewOffset = viewOffset;
							outShare->SharedViewSize = (ULONG)mapSize;
							outShare->VirtualAddress = baseAddr;
							info = sizeof(VIDEO_SHARE_MEMORY_INFORMATION);
						}
					}
				} else {
					// Uni-North BE PCI bridge under MSR_LE=1: raw user stores to BAR0 would be
					// doubleword-munged (^4) and byte-swapped. Give the process a demand-zero LE
					// virtual staging aperture; DdLock/DdUnlock sync only locked rects with stwbrx.
					PVOID baseAddr = NULL;
					SIZE_T allocSize = viewSize;
					status = ZwAllocateVirtualMemory(
						procHandle, &baseAddr, 0, &allocSize,
						MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
					if (NT_SUCCESS(status)) {
						outShare->SharedViewOffset = viewOffset;
						outShare->SharedViewSize = (ULONG)allocSize;
						outShare->VirtualAddress = baseAddr;
						info = sizeof(VIDEO_SHARE_MEMORY_INFORMATION);
					}
				}
			}
		}
		break;

	case IOCTL_VIDEO_UNSHARE_VIDEO_MEMORY:
		if (inLen < sizeof(VIDEO_SHARE_MEMORY) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_SHARE_MEMORY inShare = (PVIDEO_SHARE_MEMORY)buf;
			HANDLE procHandle = inShare->ProcessHandle ? inShare->ProcessHandle : NtCurrentProcess();
			PVOID baseAddr = inShare->RequestedVirtualAddress;
			if (baseAddr != NULL) {
				if (ext->BusIsLittleEndian) {
					status = ZwUnmapViewOfSection(procHandle, baseAddr);
				} else {
					SIZE_T zeroSize = 0;
					status = ZwFreeVirtualMemory(procHandle, &baseAddr, &zeroSize, MEM_RELEASE);
				}
			}
		}
		break;

	case IOCTL_VIDEO_SET_COLOR_REGISTERS:
		if (inLen < sizeof(VIDEO_CLUT) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PVIDEO_CLUT clut = (PVIDEO_CLUT)buf;
			ULONG count = clut->NumEntries;
			ULONG first = clut->FirstEntry;
			ULONG needed = FIELD_OFFSET(VIDEO_CLUT, LookupTable) + count * sizeof(ULONG);
			if (count == 0) {
				status = STATUS_SUCCESS;
			} else if (inLen < needed || first + count > 256u) {
				status = STATUS_INVALID_PARAMETER;
			} else {
				const VIDEO_CLUTDATA *entries = (const VIDEO_CLUTDATA *)(
					(const UCHAR *)clut + FIELD_OFFSET(VIDEO_CLUT, LookupTable));
				ULONG i;
				R128Write32(ext, R128_PALETTE_INDEX, first);
				for (i = 0; i < count; i++) {
					ULONG r = entries[i].Red;
					ULONG g = entries[i].Green;
					ULONG b = entries[i].Blue;
					R128Write32(ext, R128_PALETTE_DATA, (r << 16) | (g << 8) | b);
				}
			}
		}
		break;

	case IOCTL_R128_GET_HW_INFO:
		if (outLen < sizeof(R128_HW_INFO) || buf == NULL) {
			status = STATUS_BUFFER_TOO_SMALL;
		} else {
			PR128_HW_INFO hwInfo = (PR128_HW_INFO)buf;
			ULONG caps = R128_CAP_2D_BASIC;
			if (RUNTIME_BLOCK[RUNTIME_IN_EMULATOR] == NULL) {
				caps |= R128_CAP_2D_FULL;
			}
			if (ext->CcePioReady) {
				caps |= R128_CAP_CCE_3D;
			}
			if (ext->VramWriteCombined) {
				caps |= R128_CAP_VRAM_WC;
			}
			hwInfo->MmioBase = ext->MmioBase;
			hwInfo->VramSize = (ext->VramMappedLength != 0) ? ext->VramMappedLength : ext->VramApertureSize;
			hwInfo->DeviceId = ext->DeviceId;
			hwInfo->BusIsLittleEndian = ext->BusIsLittleEndian ? 1u : 0u;
			hwInfo->AccelEnabled = caps;
			info = sizeof(R128_HW_INFO);
		}
		break;

	default:
		status = STATUS_NOT_IMPLEMENTED;
		break;
	}

	Irp->IoStatus.Status = status;
	Irp->IoStatus.Information = info;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);
	return status;
}

static BOOLEAN
R128IsImacG3(VOID)
{
	const MAC_BOOT *mb = (const MAC_BOOT *)RUNTIME_BLOCK[MAC_SLOT];
	if (mb == NULL || mb->Magic != MAC_BOOT_MAGIC) {
		return FALSE;
	}
	// Slot-loading iMac G3 models report "PowerMac2,1", "PowerMac2,2", or "PowerMac4,1".
	return (mb->Model[0] == 'P' && mb->Model[1] == 'o' && mb->Model[2] == 'w' &&
	        mb->Model[3] == 'e' && mb->Model[4] == 'r' && mb->Model[5] == 'M' &&
	        mb->Model[6] == 'a' && mb->Model[7] == 'c' &&
	        (mb->Model[8] == '2' || mb->Model[8] == '4') && mb->Model[9] == ',');
}

static NTSTATUS
R128RegisterDeviceMapAndInfo(
	PR128_DEVICE_EXT Ext
	)
{
	static WCHAR regPath[] = L"\\Registry\\Machine\\System\\CurrentControlSet\\Services\\r128mp\\Device0";
	static WCHAR kChipPro[] = L"ATI Rage 128 Pro";
	static WCHAR kChipVr[] = L"ATI Rage 128";
	static WCHAR kDac[] = L"Internal DAC (250MHz)";
	static WCHAR kAdapter[] = L"ATI Rage 128 (Mac99)";
	PWSTR chipStr = Ext->IsPro ? kChipPro : kChipVr;
	ULONG chipLen = Ext->IsPro ? sizeof(kChipPro) : sizeof(kChipVr);
	ULONG maxObj = 0;
	NTSTATUS st;

	RtlWriteRegistryValue(RTL_REGISTRY_SERVICES, L"r128mp\\Device0",
		L"HardwareInformation.ChipType", REG_BINARY, chipStr, chipLen);
	RtlWriteRegistryValue(RTL_REGISTRY_SERVICES, L"r128mp\\Device0",
		L"HardwareInformation.DacType", REG_BINARY, kDac, sizeof(kDac));
	RtlWriteRegistryValue(RTL_REGISTRY_SERVICES, L"r128mp\\Device0",
		L"HardwareInformation.AdapterString", REG_BINARY, kAdapter, sizeof(kAdapter));
	RtlWriteRegistryValue(RTL_REGISTRY_SERVICES, L"r128mp\\Device0",
		L"HardwareInformation.MemorySize", REG_BINARY, &Ext->VramSize, sizeof(Ext->VramSize));

	// Slot-loading iMac G3's internal CRT is fixed ~60 kHz H-sync -> 1024x768 @ 75 Hz.
	if (R128IsImacG3()) {
		ULONG refresh = 75u;
		RtlWriteRegistryValue(RTL_REGISTRY_SERVICES, L"r128mp\\Device0",
			L"DefaultSettings.VRefresh", REG_DWORD, &refresh, sizeof(refresh));
	}

	st = RtlCreateRegistryKey(RTL_REGISTRY_DEVICEMAP, L"VIDEO");
	if (!NT_SUCCESS(st)) {
		return st;
	}
	RtlWriteRegistryValue(
		RTL_REGISTRY_DEVICEMAP,
		L"VIDEO",
		L"MaxObjectNumber",
		REG_DWORD,
		&maxObj,
		sizeof(maxObj)
	);
	RtlWriteRegistryValue(
		RTL_REGISTRY_DEVICEMAP,
		L"VIDEO",
		L"\\Device\\Video0",
		REG_SZ,
		regPath,
		sizeof(regPath)
	);
	return STATUS_SUCCESS;
}

static BOOLEAN
R128FindPciAdapter(
	USHORT *VendorOut,
	USHORT *DeviceOut,
	BOOLEAN *IsProOut,
	ULONG *BusOut,
	ULONG *SlotOut,
	ULONG *Bar0Out,
	ULONG *Bar2Out
	)
{
	ULONG bus, dev, func;

	for (bus = 0; bus < R128_MAX_PCI_BUSES; bus++) {
		for (dev = 0; dev < PCI_MAX_DEVICES; dev++) {
			ULONG maxFunc = 1;
			for (func = 0; func < maxFunc; func++) {
				PCI_SLOT_NUMBER slot;
				PCI_COMMON_CONFIG cfg;
				ULONG ret;
				BOOLEAN isPro = FALSE;

				slot.u.AsULONG = 0;
				slot.u.bits.DeviceNumber = dev;
				slot.u.bits.FunctionNumber = func;

				RtlZeroMemory(&cfg, sizeof(cfg));
				ret = HalGetBusDataByOffset(
					PCIConfiguration,
					bus,
					slot.u.AsULONG,
					&cfg,
					0,
					PCI_COMMON_HDR_LENGTH
				);
				if (ret == 0) {
					// Bus does not exist; stop scanning higher buses.
					return FALSE;
				}
				if (ret < PCI_COMMON_HDR_LENGTH || cfg.VendorID == PCI_INVALID_VENDORID) {
					if (func == 0) break;
					continue;
				}
				if (func == 0 && (cfg.HeaderType & 0x80) != 0) {
					maxFunc = PCI_MAX_FUNCTION;
				}
				if (cfg.VendorID == R128_PCI_VENDOR_ATI &&
				    R128IsSupportedDeviceId(cfg.DeviceID, &isPro)) {
					ULONG bar0 = cfg.u.type0.BaseAddresses[0] & ~0xFu;
					ULONG bar2 = cfg.u.type0.BaseAddresses[2] & ~0xFu;
					if (bar0 == 0 || bar2 == 0) {
						continue;
					}
					if ((cfg.Command & (PCI_ENABLE_MEMORY_SPACE | PCI_ENABLE_BUS_MASTER)) !=
					    (PCI_ENABLE_MEMORY_SPACE | PCI_ENABLE_BUS_MASTER)) {
						USHORT cmd = cfg.Command | PCI_ENABLE_MEMORY_SPACE | PCI_ENABLE_BUS_MASTER;
						HalSetBusDataByOffset(
							PCIConfiguration,
							bus,
							slot.u.AsULONG,
							&cmd,
							FIELD_OFFSET(PCI_COMMON_CONFIG, Command),
							sizeof(cmd)
						);
					}
					*VendorOut = cfg.VendorID;
					*DeviceOut = cfg.DeviceID;
					*IsProOut = isPro;
					*BusOut = bus;
					*SlotOut = slot.u.AsULONG;
					*Bar0Out = bar0;
					*Bar2Out = bar2;
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

NTSTATUS
DriverEntry(
	IN PDRIVER_OBJECT DriverObject,
	IN PUNICODE_STRING RegistryPath
	)
{
	USHORT vendorId = 0, deviceId = 0;
	BOOLEAN isPro = FALSE;
	ULONG busNum = 0, slotNum = 0, bar0 = 0, bar2 = 0;
	PDEVICE_OBJECT devObj = NULL;
	PR128_DEVICE_EXT ext;
	UNICODE_STRING devName;
	ULONG vramSize;
	NTSTATUS st;

	UNREFERENCED_PARAMETER(RegistryPath);

	if (!R128FindPciAdapter(&vendorId, &deviceId, &isPro, &busNum, &slotNum, &bar0, &bar2)) {
		DbgPrint("[r128mp] no ATI Rage 128 PCI adapter found\n");
		return STATUS_DEVICE_DOES_NOT_EXIST;
	}

	RtlInitUnicodeString(&devName, L"\\Device\\Video0");
	st = IoCreateDevice(
		DriverObject,
		sizeof(R128_DEVICE_EXT),
		&devName,
		FILE_DEVICE_VIDEO,
		0,
		FALSE,
		&devObj
	);
	if (!NT_SUCCESS(st)) {
		DbgPrint("[r128mp] IoCreateDevice(\\Device\\Video0) failed: 0x%08lx\n", st);
		return st;
	}

	ext = (PR128_DEVICE_EXT)devObj->DeviceExtension;
	RtlZeroMemory(ext, sizeof(*ext));
	ext->VendorId = vendorId;
	ext->DeviceId = deviceId;
	ext->IsPro = isPro;
	ext->BusNumber = busNum;
	ext->SlotNumber = slotNum;
	ext->BusIsLittleEndian = R128DetectBusLittleEndian();
	ext->VramPhys.QuadPart = (LONGLONG)(ULONGLONG)bar0;
	ext->MmioPhys.QuadPart = (LONGLONG)(ULONGLONG)bar2;

	ext->MmioBase = (PUCHAR)R128MapPhysical(ext, bar2, R128_MMIO_SIZE, MmNonCached);
	if (ext->MmioBase == NULL) {
		DbgPrint("[r128mp] MmMapIoSpace(BAR2=%08lx) failed\n", bar2);
		IoDeleteDevice(devObj);
		return STATUS_INSUFFICIENT_RESOURCES;
	}

	R128SaveBootState(ext);

	vramSize = R128Read32(ext, R128_CONFIG_MEMSIZE) & 0x1FFFFFFFu;
	if (vramSize < 0x00400000u || vramSize > 0x04000000u) {
		vramSize = 0x01000000u; // Default 16 MB
	}
	ext->VramSize = vramSize;
	ext->VramApertureSize = (vramSize > R128_MAX_VRAM_MAP) ? R128_MAX_VRAM_MAP : vramSize;

	R128ProbeClocks(ext);
	R128BuildModeTable(ext);

	devObj->Flags |= DO_BUFFERED_IO;
	devObj->Flags &= ~DO_DEVICE_INITIALIZING;

	DriverObject->MajorFunction[IRP_MJ_CREATE] = R128CreateClose;
	DriverObject->MajorFunction[IRP_MJ_CLOSE] = R128CreateClose;
	DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = R128DeviceControl;

	s_R128Ext = ext;
	st = R128RegisterDeviceMapAndInfo(ext);
	R128Log("[r128mp] ready: PCI %04x:%04x bus=%lu slot=%lu bar0=%08lx bar2=%08lx vram=%luMB modes=%lu le=%u devmap=0x%08lx\n",
		ext->VendorId, ext->DeviceId, ext->BusNumber, ext->SlotNumber,
		bar0, bar2, ext->VramSize >> 20, ext->NumModes,
		ext->BusIsLittleEndian ? 1u : 0u, st);
	return STATUS_SUCCESS;
}
