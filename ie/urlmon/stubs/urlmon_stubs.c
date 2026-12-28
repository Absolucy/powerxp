/* Clean fallback stubs for urlmon.dll (optional MPR + local w4vsprintf IAT). */
extern int w4vsprintf(char *buf, const char *fmt, void *va);
void * const __imp_w4vsprintf = (void *)&w4vsprintf;

unsigned long WNetGetConnectionA(const char *local, char *remote, unsigned long *len) {
	(void)local; (void)remote; (void)len;
	return 2250UL; /* ERROR_NOT_CONNECTED */
}
