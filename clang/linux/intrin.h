// Stand-in for Visual C++'s <intrin.h> on native Linux. Clang has most of it built in with -fms-extensions; this adds what it does not.
#pragma once
#include <x86intrin.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline void __stosd(unsigned int *d, unsigned int v, size_t n) { __asm__ volatile("rep stosl" : "+D"(d), "+c"(n) : "a"(v) : "memory"); }
#ifdef __cplusplus
}
#endif
