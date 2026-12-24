// Functions of Havok/physics/physics/collide/narrowphase/hknpCollidePipeline in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418f2370
namespace ns_hkMath_quadReciprocalSquareRoot_hknpCollidePipeline {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpCollidePipeline(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpCollidePipeline

// @f4 0x1418f23a0
namespace ns_hkMath_prefetch128_hknpCollidePipeline {
void hkMath_prefetch128_hknpCollidePipeline(const void* p)
{
    _mm_prefetch((const char*)p, _MM_HINT_NTA);
}
}   // namespace ns_hkMath_prefetch128_hknpCollidePipeline

// @f4 0x1418f23b0
namespace ns_hkMath_min2_int_int_hknpCollidePipeline {
int hkMath_min2_int_int_hknpCollidePipeline(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_min2_int_int_hknpCollidePipeline
