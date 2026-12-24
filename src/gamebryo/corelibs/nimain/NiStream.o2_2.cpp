// Functions of gamebryo/corelibs/nimain/NiStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef420
namespace ns_init_NiStream_ms_kCleanupCriticalSection {
extern unsigned char NiStream_ms_kCleanupCriticalSection[];
extern unsigned char atexit_NiStream_ms_kCleanupCriticalSection[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_NiStream_ms_kCleanupCriticalSection()
{
    InitializeCriticalSection(&NiStream_ms_kCleanupCriticalSection);
    atexit_atonexit((void (*)())&atexit_NiStream_ms_kCleanupCriticalSection);
}
}   // namespace ns_init_NiStream_ms_kCleanupCriticalSection

// @f4 0x142aef470
namespace ns_init_ISQRT_FACTOR_NiStream {
// init_ISQRT_FACTOR_NiStream: static initialiser: ISQRT_FACTOR_NiStream = real_bf000000 / (a * sqrt(a)) * real_3f800a31,
// where a = real_3f758559.

extern float real_3f758559;
extern float real_3f800a31;
extern float real_bf000000;
extern float ISQRT_FACTOR_NiStream;

void init_ISQRT_FACTOR_NiStream()
{
    __m128 value = _mm_load_ss(&real_3f758559);
    __m128 numerator = _mm_load_ss(&real_bf000000);
    __m128 scale = _mm_mul_ss(_mm_sqrt_ps(value), value);
    ISQRT_FACTOR_NiStream = _mm_cvtss_f32(_mm_div_ss(numerator, scale)) * real_3f800a31;
}
}   // namespace ns_init_ISQRT_FACTOR_NiStream
