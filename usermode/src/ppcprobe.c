#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <stdarg.h>
#include <stdio.h>

static VOID
ProbeLog(const char *fmt, ...)
{
	char ansiBuf[256];
	WCHAR wideBuf[256];
	UNICODE_STRING ustr;
	va_list ap;
	int n;
	int i;

	va_start(ap, fmt);
	n = _vsnprintf(ansiBuf, sizeof(ansiBuf) - 1, fmt, ap);
	va_end(ap);

	if (n < 0 || n >= (int)(sizeof(ansiBuf) - 1)) {
		n = (int)(sizeof(ansiBuf) - 1);
	}
	ansiBuf[n] = '\0';

	DbgPrint("%s", ansiBuf);

	for (i = 0; i < n; i++) {
		wideBuf[i] = (WCHAR)(UCHAR)ansiBuf[i];
	}
	wideBuf[n] = L'\0';
	ustr.Buffer = wideBuf;
	ustr.Length = (USHORT)(n * sizeof(WCHAR));
	ustr.MaximumLength = (USHORT)((n + 1) * sizeof(WCHAR));

	NtDisplayString(&ustr);
}

VOID
NtProcessStartup(
	IN PPEB Peb
	)
{
	LARGE_INTEGER t1;
	LARGE_INTEGER t2;
	LARGE_INTEGER freq;
	LARGE_INTEGER delay;
	LONGLONG delta;
	SYSTEM_BASIC_INFORMATION sbi;
	ULONG retLen = 0;
	NTSTATUS st;
	ULONG beat = 0;

	ProbeLog("[ppcprobe] Windows XP SP1 PowerPC user-mode alive!\n");
	ProbeLog("[ppcprobe] PEB=%p ImageBase=%p OS=%lu.%lu.%u Procs=%lu\n",
		Peb,
		Peb ? Peb->ImageBaseAddress : NULL,
		Peb ? Peb->OSMajorVersion : 0UL,
		Peb ? Peb->OSMinorVersion : 0UL,
		Peb ? (unsigned)Peb->OSBuildNumber : 0U,
		Peb ? Peb->NumberOfProcessors : 0UL);

	t1.QuadPart = 0;
	freq.QuadPart = 0;
	st = NtQueryPerformanceCounter(&t1, &freq);
	ProbeLog("[ppcprobe] NtQueryPerformanceCounter #1: st=0x%08lx t1=0x%08lx%08lx freq=%lu Hz\n",
		st, t1.HighPart, t1.LowPart, freq.LowPart);

	/* Negative relative interval in 100 ns units: -5,000,000 = 500 ms. */
	delay.QuadPart = -5000000LL;
	st = NtDelayExecution(FALSE, &delay);
	ProbeLog("[ppcprobe] NtDelayExecution(500ms): st=0x%08lx\n", st);

	t2.QuadPart = 0;
	st = NtQueryPerformanceCounter(&t2, &freq);
	delta = t2.QuadPart - t1.QuadPart;
	ProbeLog("[ppcprobe] NtQueryPerformanceCounter #2: st=0x%08lx t2=0x%08lx%08lx delta=0x%08lx%08lx\n",
		st,
		t2.HighPart, t2.LowPart,
		(ULONG)((ULONGLONG)delta >> 32),
		(ULONG)(delta & 0xFFFFFFFFULL));

	RtlZeroMemory(&sbi, sizeof(sbi));
	st = NtQuerySystemInformation(SystemBasicInformation, &sbi, sizeof(sbi), &retLen);
	ProbeLog("[ppcprobe] NtQuerySystemInformation(Basic): st=0x%08lx len=%lu PageSize=%lu PhysPages=%lu Range=[%lu..%lu] CPUs=%d\n",
		st,
		retLen,
		sbi.PageSize,
		sbi.NumberOfPhysicalPages,
		sbi.LowestPhysicalPageNumber,
		sbi.HighestPhysicalPageNumber,
		(int)sbi.NumberOfProcessors);

	/* Keep initial session process alive so the kernel does not bugcheck 0xC000021A. */
	delay.QuadPart = -50000000LL; /* 5 seconds */
	for (;;) {
		NtDelayExecution(FALSE, &delay);
		beat++;
		t2.QuadPart = 0;
		NtQueryPerformanceCounter(&t2, NULL);
		ProbeLog("[ppcprobe] heartbeat #%lu qpc=0x%08lx%08lx\n",
			beat, t2.HighPart, t2.LowPart);
	}
}
