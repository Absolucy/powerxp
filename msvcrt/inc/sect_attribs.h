/*
 * Section attribute macros for PowerPC XP CRT builds under Clang.
 * Marking _CRTALLOC variables as __attribute__((used, section(x))) prevents
 * Clang -O2 from dead-stripping static .CRT$X* initializer/terminator entries.
 */

#define _CRTALLOC(x) __attribute__((used, section(x)))
