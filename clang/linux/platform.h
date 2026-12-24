// Native Linux: says "64-bit Windows" to one Microsoft header. Include it before and after that header; everything else sees Linux.
#ifndef _M_X64
#pragma push_macro("_mm_prefetch")
#undef _mm_prefetch
#define _WIN32 1
#define _WIN64 1
#define _M_AMD64 100
#define _M_X64 100
#define _AMD64_ 1
#else
#undef _WIN32
#undef _WIN64
#undef _M_AMD64
#undef _M_X64
#undef _AMD64_
#pragma pop_macro("_mm_prefetch")
#endif
