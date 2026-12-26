/*
 * Live verification suite for Windows XP SP1 PowerPC msvcrt.dll + msvcrt.lib.
 * Exercises CRT startup, global constructors, stdio/file I/O, heap, math,
 * setjmp/longjmp, SEH, C++ RTTI, and full C++ exception handling.
 */

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <setjmp.h>
#include <typeinfo.h>

extern "C" ULONG __cdecl DbgPrint(const char *Format, ...);

static int g_pass = 0;
static int g_fail = 0;
static HANDLE g_log_file = INVALID_HANDLE_VALUE;
static char g_summary_buf[2048];
static int g_summary_len = 0;

static void log_line(const char *line)
{
	DWORD written = 0;
	int len = (int)strlen(line);
	if (g_log_file != INVALID_HANDLE_VALUE) {
		WriteFile(g_log_file, line, (DWORD)len, &written, NULL);
		FlushFileBuffers(g_log_file);
	}
	if (g_summary_len + len < (int)sizeof(g_summary_buf) - 1) {
		memcpy(g_summary_buf + g_summary_len, line, (size_t)len);
		g_summary_len += len;
		g_summary_buf[g_summary_len] = '\0';
	}
	DbgPrint("%s", line);
}

static void check(const char *name, int ok)
{
	char buf[160];
	if (ok) {
		g_pass++;
		sprintf(buf, "[crt_test] PASS: %s\r\n", name);
	} else {
		g_fail++;
		sprintf(buf, "[crt_test] FAIL: %s\r\n", name);
	}
	log_line(buf);
}

/* 1. Global C++ constructor & destructor */
static int g_ctor_ran = 0;
struct GlobalInit {
	GlobalInit() { g_ctor_ran = 0x1337; }
};
static GlobalInit g_init_obj;

/* 2. RAII trace log */
static char g_log[128];
static int g_log_pos = 0;
static void log_reset() { g_log_pos = 0; g_log[0] = '\0'; }
static void log_ch(char c) {
	if (g_log_pos < (int)sizeof(g_log) - 1) {
		g_log[g_log_pos++] = c;
		g_log[g_log_pos] = '\0';
	}
}

struct Guard {
	char tag;
	Guard(char t) : tag(t) { log_ch(t); }
	~Guard() { log_ch((char)(tag + 32)); }
};

__declspec(noinline) static void throw_int_deep(int v)
{
	Guard d('D');
	throw v;
}

__declspec(noinline) static void middle_frame(int v)
{
	Guard c('C');
	throw_int_deep(v);
}

__declspec(noinline) static void outer_frame(int v)
{
	Guard a('A');
	try {
		Guard b('B');
		middle_frame(v);
	} catch (int x) {
		log_ch(x == 42 ? '!' : '?');
	}
}

/* 3. Multiple inheritance + RTTI */
struct Base1 {
	int a;
	Base1(int v) : a(v) {}
	virtual ~Base1() {}
	virtual int val() const { return a; }
};
struct Base2 {
	int b;
	Base2(int v) : b(v) {}
	virtual ~Base2() {}
	virtual int val2() const { return b; }
};
struct Derived : Base1, Base2 {
	int c;
	Derived(int x, int y, int z) : Base1(x), Base2(y), c(z) {}
	virtual int val() const { return a + c; }
	virtual int val2() const { return b + c; }
};

/* 4. Copy constructor & destructor on throw/catch by value */
static int g_copies = 0;
static int g_dtors = 0;
struct ValObj {
	int x;
	ValObj(int v) : x(v) {}
	ValObj(const ValObj &o) : x(o.x + 10) { g_copies++; }
	~ValObj() { g_dtors++; }
};

__declspec(noinline) static void throw_val()
{
	ValObj v(7);
	throw v;
}

/* 5. Rethrow + nested catch + throw from catch */
__declspec(noinline) static void do_rethrow()
{
	try {
		throw 99;
	} catch (int &r) {
		r += 1;
		throw;
	}
}

__declspec(noinline) static void throw_from_catch()
{
	try {
		throw 1;
	} catch (int) {
		Guard m('M');
		throw 2;
	}
}

/* 6. setjmp / longjmp */
static jmp_buf g_jb;
__declspec(noinline) static void do_longjmp(int v)
{
	longjmp(g_jb, v);
}

static int run_seh_guard(const char *tag, void (*fn)(void))
{
	DWORD code = 0, addr = 0, lr = 0, dar = 0;
	__try {
		fn();
		return 1;
	} __except (
		code = GetExceptionCode(),
		addr = (DWORD)(GetExceptionInformation())->ExceptionRecord->ExceptionAddress,
		lr = (GetExceptionInformation())->ContextRecord->Lr,
		dar = (DWORD)(GetExceptionInformation())->ExceptionRecord->ExceptionInformation[1],
		EXCEPTION_EXECUTE_HANDLER
	) {
		char buf[160];
		sprintf(buf, "[crt_test] EXC in %s: code=0x%08lX pc=0x%08lX lr=0x%08lX dar=0x%08lX\r\n", tag, code, addr, lr, dar);
		log_line(buf);
		g_fail++;
		return 0;
	}
}

static void test_stdio_io(void)
{
	FILE *fp = fopen("C:\\crt_io.txt", "wb");
	int io_ok = 0;
	if (fp) {
		fprintf(fp, "XP_MSVCRT_%d", 51);
		fclose(fp);
		fp = fopen("C:\\crt_io.txt", "rb");
		if (fp) {
			char rbuf[32] = {0};
			fread(rbuf, 1, sizeof(rbuf) - 1, fp);
			fclose(fp);
			io_ok = (strcmp(rbuf, "XP_MSVCRT_51") == 0);
		}
	}
	check("stdio_file_io", io_ok);
}

static void test_setjmp(void)
{
	int sj = setjmp(g_jb);
	if (sj == 0) {
		do_longjmp(77);
	}
	check("setjmp_longjmp", sj == 77);
}

static void test_cxx_all(void)
{
	volatile int keep_i = 12345;
	volatile double keep_f = 3.25;
	int caught_val = 0;
	try {
		throw 42;
	} catch (int v) {
		caught_val = v;
	}
	check("cxx_throw_catch_int", caught_val == 42 && keep_i == 12345 && keep_f == 3.25);

	log_reset();
	outer_frame(42);
	check("cxx_raii_unwind", strcmp(g_log, "ABCDdcb!a") == 0);
	if (strcmp(g_log, "ABCDdcb!a") != 0) {
		char b[96]; sprintf(b, "[crt_test]   got log='%s'\r\n", g_log); log_line(b);
	}

	int mi_ok = 0;
	try {
		throw Derived(10, 20, 5);
	} catch (Base2 &b2) {
		Derived *dp = dynamic_cast<Derived *>(&b2);
		mi_ok = (b2.val2() == 25 && dp != NULL && dp->val() == 15);
	}
	check("cxx_mi_catch_and_dynamic_cast", mi_ok);

	Derived d_obj(1, 2, 3);
	Base1 *b1 = &d_obj;
	const char *tname = typeid(*b1).name();
	check("cxx_typeid_name", tname != NULL && strstr(tname, "Derived") != NULL);

	g_copies = 0;
	g_dtors = 0;
	int cv = 0;
	try {
		throw_val();
	} catch (ValObj obj) {
		cv = obj.x;
	}
	check("cxx_catch_by_value", cv == 27 && g_copies == 2 && g_dtors == 3);
	if (!(cv == 27 && g_copies == 2 && g_dtors == 3)) {
		char b[96]; sprintf(b, "[crt_test]   cv=%d copies=%d dtors=%d\r\n", cv, g_copies, g_dtors); log_line(b);
	}

	int rt = 0;
	try {
		do_rethrow();
	} catch (int v) {
		rt = v;
	}
	check("cxx_rethrow", rt == 100);

	log_reset();
	try {
		throw 1;
	} catch (int) {
		log_ch('K');
		try {
			throw 'X';
		} catch (char c) {
			log_ch(c);
		}
		log_ch('k');
	}
	check("cxx_nested_catch", strcmp(g_log, "KXk") == 0);

	log_reset();
	int tfc = 0;
	try {
		throw_from_catch();
	} catch (int v) {
		tfc = v;
		log_ch('Z');
	}
	check("cxx_throw_from_catch", tfc == 2 && strcmp(g_log, "MmZ") == 0);
	if (!(tfc == 2 && strcmp(g_log, "MmZ") == 0)) {
		char b[96]; sprintf(b, "[crt_test]   tfc=%d log='%s'\r\n", tfc, g_log); log_line(b);
	}
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmdLine, int nShow)
{
	(void)hInst; (void)hPrev; (void)lpCmdLine; (void)nShow;
	g_log_file = CreateFileA("C:\\crt_test.log", GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	log_line("[crt_test] START\r\n");

	/* Global ctor */
	check("global_ctor", g_ctor_ran == 0x1337);

	/* Heap + C++ new/delete */
	char *p = (char *)malloc(64);
	strcpy(p, "hello ");
	p = (char *)realloc(p, 128);
	strcat(p, "xp ppc!");
	check("malloc_realloc_str", strcmp(p, "hello xp ppc!") == 0);
	free(p);

	int *arr = new int[8];
	for (int i = 0; i < 8; i++) arr[i] = i * i;
	check("new_delete_array", arr[7] == 49);
	delete[] arr;

	/* sprintf / sscanf / math */
	char buf[128];
	sprintf(buf, "%s:%d:%.3f", "ppc", 2600, sqrt(2.0));
	int ver = 0;
	double d = 0.0;
	char tag[16] = {0};
	sscanf(buf, "%3s:%d:%lf", tag, &ver, &d);
	check("sprintf_sscanf_math", strcmp(tag, "ppc") == 0 && ver == 2600 && fabs(d - 1.414) < 0.002);
	check("trig_pow_log", fabs(sin(0.0)) < 1e-9 && fabs(cos(0.0) - 1.0) < 1e-9 && fabs(pow(2.0, 10.0) - 1024.0) < 1e-6);

	/* stdio file I/O, setjmp, and C++ EH/RTTI guarded so we see all results in one run */
	run_seh_guard("stdio_file_io", test_stdio_io);
	run_seh_guard("setjmp_longjmp", test_setjmp);
	run_seh_guard("cxx_all", test_cxx_all);

	char final_line[128];
	sprintf(final_line, "[crt_test] SUMMARY: %d passed, %d failed\r\n", g_pass, g_fail);
	log_line(final_line);
	if (g_log_file != INVALID_HANDLE_VALUE) {
		CloseHandle(g_log_file);
		g_log_file = INVALID_HANDLE_VALUE;
	}
	MessageBoxA(NULL, g_summary_buf, "XP SP1 PowerPC msvcrt.dll Test", MB_OK);
	Sleep(60000);
	return g_fail;
}
