// Functions of Havok/animation/animation/rig/hkaSkeletonUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1418852c0
namespace ns_hkMath_quadReciprocal_hkaSkeletonUtils {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkaSkeletonUtils(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hkaSkeletonUtils

// @f4 0x1418852e0
namespace ns_hkMath_quadReciprocalSquareRoot_hkaSkeletonUtils {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkaSkeletonUtils(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hkaSkeletonUtils

// @f4 0x141885310
namespace ns_hkMath_countBitsSet_hkaSkeletonUtils {
extern "C" const volatile __m128i xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f;
extern "C" const volatile __m128i xmm_33333333333333333333333333333333;
extern "C" const volatile __m128i xmm_55555555555555555555555555555555;

int hkMath_countBitsSet_hkaSkeletonUtils(unsigned int value) {
    __m128i m55 = _mm_load_si128((const __m128i*)&xmm_55555555555555555555555555555555);
    __m128i m33 = _mm_load_si128((const __m128i*)&xmm_33333333333333333333333333333333);
    __m128i m0f = _mm_load_si128((const __m128i*)&xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f);
    __m128i x = _mm_cvtsi32_si128((int)value);
    __m128i y = x;
    x = _mm_and_si128(x, m55);
    y = _mm_srli_epi16(y, 1);
    y = _mm_and_si128(y, m55);
    y = _mm_add_epi8(y, x);
    x = y;
    y = _mm_and_si128(y, m33);
    x = _mm_srli_epi16(x, 2);
    x = _mm_and_si128(x, m33);
    x = _mm_add_epi8(x, y);
    __m128i z = x;
    z = _mm_srli_epi16(z, 4);
    z = _mm_add_epi8(z, x);
    z = _mm_and_si128(z, m0f);
    __m128i zero = _mm_setzero_si128();
    z = _mm_sad_epu8(z, zero);
    x = _mm_shuffle_epi32(z, 0x4e);
    x = _mm_add_epi32(x, z);
    return _mm_cvtsi128_si32(x);
}
}   // namespace ns_hkMath_countBitsSet_hkaSkeletonUtils

// @f4 0x141885380
namespace ns_hkMath_intInRange {
bool hkMath_intInRange(int value, int low, int high)
{
    return (low <= value) & (value < high);
}
}   // namespace ns_hkMath_intInRange

// @f4 0x1418853a0
namespace ns_hkaSkeletonUtils_transformLocalPoseToModelPose {
extern uint8_t hkQsTransformf_identityStorage_2[];
extern void hkaSkeletonUtils_transformLocalPoseToWorldPose(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkaSkeletonUtils_transformLocalPoseToModelPose(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkaSkeletonUtils_transformLocalPoseToWorldPose((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(hkQsTransformf_identityStorage_2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace ns_hkaSkeletonUtils_transformLocalPoseToModelPose

// @f4 0x141885550
namespace ns_hkaSkeletonUtils_transformModelPoseToLocalPose {
extern uint8_t hkQsTransformf_identityStorage_2[];
extern void hkaSkeletonUtils_transformWorldPoseToLocalPose(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkaSkeletonUtils_transformModelPoseToLocalPose(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkaSkeletonUtils_transformWorldPoseToLocalPose((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(hkQsTransformf_identityStorage_2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace ns_hkaSkeletonUtils_transformModelPoseToLocalPose
