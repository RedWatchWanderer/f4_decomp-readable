// Functions of Havok/physics/physics/extensions/vehicle/hknpVehicleInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f96f80
namespace ns_hkMath_quadReciprocal_hknpVehicleInstance {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpVehicleInstance(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hknpVehicleInstance

// @f4 0x141f96fa0
namespace ns_hkMath_quadReciprocalSquareRoot_hknpVehicleInstance {
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot_hknpVehicleInstance(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpVehicleInstance

// @f4 0x141f96fd0
namespace ns_hkMath_quadFabs_hknpVehicleInstance {
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 hkMath_quadFabs_hknpVehicleInstance(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}
}   // namespace ns_hkMath_quadFabs_hknpVehicleInstance

// @f4 0x141f96ff0
namespace ns_hknpVehicleInstance_WheelInfo_init {
// src: PC_PDB_2019 0x141f96ff0 (declaration types; members are read and written at byte offsets)

extern __m128 xmm_0000000000000000000000003f800000;
extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;

void hknpVehicleInstance_WheelInfo_init(uint8_t* self)
{
    __m128 t0;
    __m128 t1;
    t0 = g_vectorfConstants_30_m128_f32_0;
    *(__m128*)(self) = g_vectorfConstants_2_m128_f32_0;
    *(__m128*)(self + 0x10) = t0;
    ((uint64_t*)(self + 0x1c))[0] = (uint64_t)0x3f800000;
    ((uint32_t*)(self + 0x24))[0] = 0x7fffffff;
    *(uint32_t*)(self + 0x28) = 0xffffffffu;
    *(uint32_t*)(self + 0x50) = 0;
    *(__m128*)(self + 0x30) = _mm_setzero_ps();
    *(__m128*)(self + 0x40) = _mm_setzero_ps();
    *(__m128*)(self + 0x60) = _mm_setzero_ps();
    *(__m128*)(self + 0x80) = _mm_setzero_ps();
    *(__m128*)(self + 0x70) = xmm_0000000000000000000000003f800000;
    t1 = g_vectorfConstants_32_m128_f32_0;
    *(uint64_t*)(self + 0xa0) = (uint64_t)0;
    *(uint64_t*)(self + 0xa8) = (uint64_t)0;
    *(uint64_t*)(self + 0xb0) = (uint64_t)0;
    *(uint32_t*)(self + 0xb8) = 0;
    *(__m128*)(self + 0x90) = t1;
}
}   // namespace ns_hknpVehicleInstance_WheelInfo_init
