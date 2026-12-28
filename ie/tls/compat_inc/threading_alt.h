#ifndef XP_THREADING_ALT_H
#define XP_THREADING_ALT_H

/* Opaque storage for Win32 CRITICAL_SECTION (24 bytes on 32-bit PPC). */
typedef struct mbedtls_threading_mutex_t {
	unsigned long cs[8];
	int is_valid;
} mbedtls_threading_mutex_t;

#endif
