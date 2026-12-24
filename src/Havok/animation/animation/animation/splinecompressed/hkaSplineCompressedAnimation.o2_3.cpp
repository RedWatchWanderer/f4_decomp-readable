// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec3ce0
namespace ns_hkMath_quadReciprocal_hkaSplineCompressedAnimation {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkaSplineCompressedAnimation(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hkaSplineCompressedAnimation

// @f4 0x141ec3d00
namespace ns_hkMath_quadFloor_hkaSplineCompressedAnimation {
extern "C" __m128 two23_hkaSplineCompressedAnimation;

extern "C" __m128 hkMath_quadFloor_hkaSplineCompressedAnimation(__m128* self)
{
    __m128 xmm3 = two23_hkaSplineCompressedAnimation;
    __m128 xmm4 = *self;
    __m128 xmm2 = _mm_sub_ps(xmm4, xmm3);
    __m128i xmm0i = _mm_slli_epi32(_mm_castps_si128(xmm4), 1);
    xmm0i = _mm_srli_epi32(xmm0i, 1);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_sub_ps(xmm2, xmm3);
    __m128 xmm0 = _mm_castsi128_ps(xmm0i);
    xmm3 = _mm_cmplt_ps(xmm3, xmm0);
    xmm0 = xmm4;
    xmm4 = _mm_and_ps(xmm4, xmm3);
    xmm0 = _mm_cmplt_ps(xmm0, xmm2);
    __m128 xmm1 = _mm_cvtepi32_ps(_mm_castps_si128(xmm0));
    xmm0 = xmm3;
    xmm1 = _mm_add_ps(xmm1, xmm2);
    xmm0 = _mm_andnot_ps(xmm0, xmm1);
    xmm0 = _mm_or_ps(xmm0, xmm4);
    return xmm0;
}
}   // namespace ns_hkMath_quadFloor_hkaSplineCompressedAnimation

// @f4 0x141ec3d50
namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation {
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

// Answers (as a one-byte boolean returned by value) whether the kind is at most 5.
Bool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation(uint32_t kind)
{
    return Bool(kind <= 5);
}
}   // namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation

// @f4 0x141ec3d70
namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation_2 {
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

// Answers (as a one-byte boolean returned by value) whether the kind is 0 or 1.
Bool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation_2(uint32_t kind)
{
    return Bool(kind <= 1);
}
}   // namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_hkaSplineCompressedAnimation_2
