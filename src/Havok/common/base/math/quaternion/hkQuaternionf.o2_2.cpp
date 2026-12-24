// Functions of Havok/common/base/math/quaternion/hkQuaternionf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x14169ba60
namespace ns_hkQuaternionf_isOk {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

// (1, 1, 1, 1).
extern const __m128 g_vectorfConstants_3_m128_f32_0;

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkBool32 isOk(float epsilon) const;

    hkVector4f m_vec;
};

// True when the quaternion has no NaN and its squared length is within epsilon of 1.
// src: PC_PDB_2019 0x14169ba60
hkBool32 hkQuaternionf::isOk(float epsilon) const
{
    __m128 eps = _mm_load_ss(&epsilon);
    eps = _mm_shuffle_ps(eps, eps, 0);
    const __m128 v = m_vec.m_quad;
    const __m128 x2 = _mm_mul_ps(v, v);
    const __m128 sum1 = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 0, 3, 2)), x2);
    const __m128 lengthSquared = _mm_add_ps(_mm_shuffle_ps(sum1, sum1, _MM_SHUFFLE(2, 3, 0, 1)), sum1);
    __m128 diff = _mm_sub_ps(lengthSquared, g_vectorfConstants_3_m128_f32_0);
    diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    return (_mm_movemask_ps(_mm_cmpord_ps(v, v)) == 0xf) && _mm_ucomilt_ss(diff, eps);
}
}   // namespace ns_hkQuaternionf_isOk

// @f4 0x14169bac0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkQuaternionf_setFlippedRotation {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x14169bac0
void setQuaternionfFlippedRotation(hkQuaternionf& rotation, hkVector4fParameter axis)
{
    hkVector4f perpendicular;
    hkVector4fUtil::calculatePerpendicularVector(axis, perpendicular);
    perpendicular.normalize<3>();
    rotation.m_vec.setXYZ_0(perpendicular);
}
}   // namespace ns_hkQuaternionf_setFlippedRotation
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14169bfa0
namespace ns_hkVector4UtilImpl_float_sinCos_hkSimdFloat32_hkSimdFloat32_hkSimdFloat32 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x14169bfa0
void quadSinCos(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, hkMath_hkSse_signMask);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(xmm1, x);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = hkMath_hkSse_floatHalf;
    tmp = _mm_mul_ps(tmp, z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, hkMath_hkSse_floatOne);
    ys = _mm_min_ps(ys, hkMath_hkSse_floatOne);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace ns_hkVector4UtilImpl_float_sinCos_hkSimdFloat32_hkSimdFloat32_hkSimdFloat32
