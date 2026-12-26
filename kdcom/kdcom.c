/* Mac99 KeyLargo Z85C30 ESCC serial kdcom.dll for Windows XP SP1 PowerPC. */

#include <ntos.h>
#define NOEXTAPI
#include <wdbgexts.h>
#include <ntdbg.h>
#include <kddll.h>
#include <runtime.h>

#define MACIO_DEFAULT_PHYS   0x80000000u
#define MACIO_ESCC_OFFSET    0x00013000u
#define ESCC_CHANA_OFFSET    0x20u
#define ESCC_CTRL_OFF        0x00u
#define ESCC_DATA_OFF        0x10u
#define ESCC_RR0_RX_AVAIL    0x01u
#define ESCC_RR0_TX_EMPTY    0x04u

NTKERNELAPI PVOID KePhase0MapIo(IN ULONG MemoryBase, IN ULONG MemorySize);
NTKERNELAPI PVOID KePhase0DeleteIoMap(IN ULONG MemoryBase, IN ULONG MemorySize);

static PUCHAR s_EsccBase = NULL;
static PUCHAR s_EsccChanA = NULL;
static BOOLEAN s_Phase1Mapped = FALSE;
static BOOLEAN s_EsccDead = FALSE;
static ULONG s_MacIoPhys = MACIO_DEFAULT_PHYS;

static VOID EsccWriteReg(UCHAR reg, UCHAR val)
{
	if (reg != 0u) {
		MmioWrite8(s_EsccChanA + ESCC_CTRL_OFF, reg);
	}
	MmioWrite8(s_EsccChanA + ESCC_CTRL_OFF, val);
}

static UCHAR EsccReadReg0(VOID)
{
	return MmioRead8(s_EsccChanA + ESCC_CTRL_OFF);
}

static VOID EsccPutByte(UCHAR b)
{
	ULONG spin;
	if (s_EsccChanA == NULL || s_EsccDead) {
		return;
	}
	for (spin = 0; spin < 4096u; spin++) {
		UCHAR rr0 = EsccReadReg0();
		if (rr0 == 0xFFu) {
			s_EsccDead = TRUE;
			return;
		}
		if ((rr0 & ESCC_RR0_TX_EMPTY) != 0) {
			MmioWrite8(s_EsccChanA + ESCC_DATA_OFF, b);
			return;
		}
	}
	s_EsccDead = TRUE;
}

static VOID EsccWriteBuf(const UCHAR *buf, ULONG len)
{
	ULONG i;
	if (buf == NULL || s_EsccChanA == NULL) {
		return;
	}
	for (i = 0; i < len; i++) {
		if (buf[i] == '\n') {
			EsccPutByte('\r');
		}
		EsccPutByte(buf[i]);
	}
}

NTSTATUS KdD0Transition(VOID)
{
	return STATUS_SUCCESS;
}

NTSTATUS KdD3Transition(VOID)
{
	return STATUS_SUCCESS;
}

NTSTATUS KdDebuggerInitialize0(IN PLOADER_PARAMETER_BLOCK LoaderBlock)
{
	ULONG baud = 115200u;
	ULONG brg;

	UNREFERENCED_PARAMETER(LoaderBlock);

	if (s_EsccBase == NULL) {
		s_EsccBase = (PUCHAR)KePhase0MapIo(s_MacIoPhys + MACIO_ESCC_OFFSET, PAGE_SIZE);
		if (s_EsccBase == NULL) {
			return STATUS_UNSUCCESSFUL;
		}
		s_EsccChanA = s_EsccBase + ESCC_CHANA_OFFSET;
	}

	/* Z85C30 PCLK = 3.6864 MHz / 16 = 230400 Hz -> BRG = (230400 / (2 * baud)) - 2. */
	brg = (baud + 230400u) / (2u * baud);
	brg = (brg >= 2u) ? (brg - 2u) : 0u;

	EsccWriteReg(9u, 0x80u);
	EsccWriteReg(4u, 0x44u);
	EsccWriteReg(12u, (UCHAR)(brg & 0xFFu));
	EsccWriteReg(13u, (UCHAR)((brg >> 8) & 0xFFu));
	EsccWriteReg(14u, 0x03u);
	EsccWriteReg(3u, 0xC1u);
	EsccWriteReg(5u, 0xEAu);

	EsccWriteBuf((const UCHAR *)"[kdcom] Mac99 ESCC Channel A initialized\n", 41u);
	return STATUS_SUCCESS;
}

NTSTATUS KdDebuggerInitialize1(IN PLOADER_PARAMETER_BLOCK LoaderBlock)
{
	PHYSICAL_ADDRESS phys;
	PUCHAR mapped;

	UNREFERENCED_PARAMETER(LoaderBlock);

	if (s_Phase1Mapped) {
		return STATUS_SUCCESS;
	}

	phys.QuadPart = (LONGLONG)(s_MacIoPhys + MACIO_ESCC_OFFSET);
	mapped = (PUCHAR)MmMapIoSpace(phys, PAGE_SIZE, MmNonCached);
	if (mapped == NULL) {
		return STATUS_INSUFFICIENT_RESOURCES;
	}
	if (s_EsccBase != NULL) {
		KePhase0DeleteIoMap(s_MacIoPhys + MACIO_ESCC_OFFSET, PAGE_SIZE);
	}
	s_EsccBase = mapped;
	s_EsccChanA = mapped + ESCC_CHANA_OFFSET;
	s_Phase1Mapped = TRUE;
	return STATUS_SUCCESS;
}

NTSTATUS KdSave(IN BOOLEAN KdSleepTransition)
{
	UNREFERENCED_PARAMETER(KdSleepTransition);
	return STATUS_SUCCESS;
}

NTSTATUS KdRestore(IN BOOLEAN KdSleepTransition)
{
	UNREFERENCED_PARAMETER(KdSleepTransition);
	return STATUS_SUCCESS;
}

ULONG KdReceivePacket(
	IN ULONG PacketType,
	OUT PSTRING MessageHeader,
	OUT PSTRING MessageData,
	OUT PULONG DataLength,
	IN OUT PKD_CONTEXT KdContext
	)
{
	UNREFERENCED_PARAMETER(PacketType);
	UNREFERENCED_PARAMETER(MessageHeader);
	UNREFERENCED_PARAMETER(MessageData);
	if (DataLength != NULL) {
		*DataLength = 0u;
	}
	if (KdContext != NULL) {
		KdContext->KdpControlCPending = FALSE;
	}
	return KDP_PACKET_TIMEOUT;
}

VOID KdSendPacket(
	IN ULONG PacketType,
	IN PSTRING MessageHeader,
	IN PSTRING MessageData OPTIONAL,
	IN OUT PKD_CONTEXT KdContext
	)
{
	UNREFERENCED_PARAMETER(KdContext);

	/* Forward DbgPrint / KdPrint strings directly to ESCC serial for live headless bring-up logs. */
	if (PacketType == PACKET_TYPE_KD_DEBUG_IO && MessageHeader != NULL &&
	    MessageHeader->Buffer != NULL && MessageHeader->Length >= sizeof(DBGKD_DEBUG_IO)) {
		PDBGKD_DEBUG_IO io = (PDBGKD_DEBUG_IO)MessageHeader->Buffer;
		if (io->ApiNumber == DbgKdPrintStringApi && MessageData != NULL &&
		    MessageData->Buffer != NULL && MessageData->Length > 0) {
			EsccWriteBuf((const UCHAR *)MessageData->Buffer, MessageData->Length);
		}
	}
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
	UNREFERENCED_PARAMETER(DriverObject);
	UNREFERENCED_PARAMETER(RegistryPath);
	return STATUS_SUCCESS;
}
