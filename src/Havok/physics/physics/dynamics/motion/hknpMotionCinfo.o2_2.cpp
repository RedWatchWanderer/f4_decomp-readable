// Functions of Havok/physics/physics/dynamics/motion/hknpMotionCinfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1417225a0
namespace ns_hknpMotionCinfo_ctor_void {
struct Object;

struct Object
{
    unsigned short m0;
    unsigned char m2;
    uint8_t pad3[0x1];
    int m4;
    int m8;
    int mc;
    int m10;
    uint8_t pad14[0xc];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
};

extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;

Object* hknpMotionCinfo_ctor_void(Object* apArg1)
{
    apArg1->m0 = 0xffff;
    (&apArg1->m2)[0] = 1;
    apArg1->m4 = 0x3f800000;
    apArg1->m8 = 0x3f800000;
    __m128 value1 = g_vectorfConstants_3_m128_f32_0;
    apArg1->mc = 0x5f7ffff0;
    apArg1->m10 = 0x5f7ffff0;
    apArg1->m20 = value1;
    apArg1->m30 = _mm_setzero_ps();
    __m128 value2 = g_vectorfConstants_32_m128_f32_0;
    apArg1->m50 = _mm_setzero_ps();
    apArg1->m60 = _mm_setzero_ps();
    apArg1->m40 = value2;
    return apArg1;
}
}   // namespace ns_hknpMotionCinfo_ctor_void
