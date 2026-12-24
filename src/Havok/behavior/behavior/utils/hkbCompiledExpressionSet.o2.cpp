// Functions of Havok/behavior/behavior/utils/hkbCompiledExpressionSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141a62470
namespace ns_hkMath_quadSin_hkbCompiledExpressionSet {
// src: PC_PDB_2019 0x14192d7a0
// Source: the shared hkPlanarPrelude.h in the f4check kit defines hkMath::quadSin; this is
// that body with its hkSse_* tables replaced by the game's own data symbols.

extern "C" {
extern const __m128 hkMath_hkSse_sinCoeff0;   // hkSse_sinCoeff0
extern const __m128 hkMath_hkSse_sinCoeff1;   // hkSse_sinCoeff1
extern const __m128 hkMath_hkSse_sinCoeff2;   // hkSse_sinCoeff2
extern const __m128 hkMath_hkSse_cosCoeff0;   // hkSse_cosCoeff0
extern const __m128 hkMath_hkSse_cosCoeff1;   // hkSse_cosCoeff1
extern const __m128 hkMath_hkSse_cosCoeff2;   // hkSse_cosCoeff2
extern const __m128 hkMath_hkSse_signMask;   // hkSse_signMask
extern const __m128 hkMath_hkSse_fourOverPi;   // hkSse_fourOverPi
extern const __m128 hkMath_hkSse_DP1;   // hkSse_DP1
extern const __m128 hkMath_hkSse_DP2;   // hkSse_DP2
extern const __m128 hkMath_hkSse_DP3;   // hkSse_DP3
extern const __m128 hkMath_hkSse_floatOne;   // hkSse_floatOne
extern const __m128 hkMath_hkSse_floatHalf;   // hkSse_floatHalf
extern const __m128i hkMath_hkSse_intOne;  // hkSse_intOne
}

namespace hkMath {

__m128 quadSin(const __m128& inX)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);

    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);
    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);

    __m128 xmm1 = hkMath_hkSse_DP1;
    __m128 xmm2 = hkMath_hkSse_DP2;
    __m128 xmm3 = hkMath_hkSse_DP3;
    xmm1 = _mm_mul_ps(y, xmm1);
    xmm2 = _mm_mul_ps(y, xmm2);
    xmm3 = _mm_mul_ps(y, xmm3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);

    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, tmp);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    y2 = _mm_and_ps(poly_mask, y2);
    y = _mm_andnot_ps(poly_mask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);

    y = _mm_xor_ps(y, sign_bit);

    return y;
}
}  // namespace hkMath
}   // namespace ns_hkMath_quadSin_hkbCompiledExpressionSet

// @f4 0x141a625c0
namespace ns_hkMath_quadCos_hkbCompiledExpressionSet {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141a625c0
__m128 quadCos(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadCos_hkbCompiledExpressionSet

// @f4 0x141a626f0
namespace ns_hkMath_quadAsin_hkbCompiledExpressionSet {
// src: hkMath_quadAsin_hkbCompiledExpressionSet (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
// six polynomial constants, which sit in one 96-byte table per function).
//
// A four-lane evaluation: clamp the input against a shared limit, pick between the delta and the squared
// term with two comparison masks, evaluate a degree-six polynomial in Horner form, blend against sqrt, and
// put the sign lanes back.

extern "C"
{
    extern const __m128 hkMath_hkSse_signMask;   // sign mask
    extern const __m128 hkMath_hkSse_piOver2;   // offset added after the polynomial
    extern const __m128 hkMath_hkSse_floatOne;   // clamp limit
    extern const __m128 hkMath_hkSse_floatHalf;   // delta scale

    extern const __m128 linearLimit_hkbCompiledExpressionSet;   // c0, the first threshold
    extern const __m128 coeff4_hkbCompiledExpressionSet;   // c1
    extern const __m128 coeff3_hkbCompiledExpressionSet;   // c2
    extern const __m128 coeff2_hkbCompiledExpressionSet;   // c3
    extern const __m128 coeff1_hkbCompiledExpressionSet;   // c4
    extern const __m128 coeff0_hkbCompiledExpressionSet;   // c5
}

extern "C" __m128 hkMath_quadAsin_hkbCompiledExpressionSet(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, hkMath_hkSse_signMask);
    const __m128 vClamped = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, linearLimit_hkbCompiledExpressionSet);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, vClamped), hkMath_hkSse_floatHalf);
    const __m128 vOver = _mm_cmplt_ps(hkMath_hkSse_floatHalf, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(coeff4_hkbCompiledExpressionSet, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff3_hkbCompiledExpressionSet);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff2_hkbCompiledExpressionSet);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff1_hkbCompiledExpressionSet);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff0_hkbCompiledExpressionSet);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}
}   // namespace ns_hkMath_quadAsin_hkbCompiledExpressionSet

// @f4 0x141a627f0
namespace ns_hkMath_quadAcos_hkbCompiledExpressionSet {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkbCompiledExpressionSet;
extern "C" const __m128 coeff4_hkbCompiledExpressionSet;
extern "C" const __m128 coeff3_hkbCompiledExpressionSet;
extern "C" const __m128 coeff2_hkbCompiledExpressionSet;
extern "C" const __m128 coeff1_hkbCompiledExpressionSet;
extern "C" const __m128 coeff0_hkbCompiledExpressionSet;

namespace hkMath {

// src: PC_PDB_2019 0x141a627f0
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkbCompiledExpressionSet);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkbCompiledExpressionSet);
    p = _mm_add_ps(p, coeff3_hkbCompiledExpressionSet);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkbCompiledExpressionSet);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkbCompiledExpressionSet);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkbCompiledExpressionSet);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadAcos_hkbCompiledExpressionSet

// @f4 0x141a62910
namespace ns_hkMath_sin_hkbCompiledExpressionSet {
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

__forceinline __m128 quadSinInl(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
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
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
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

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x141a62910
float sin(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_sin_hkbCompiledExpressionSet

// @f4 0x141a62a60
namespace ns_hkMath_cos_hkbCompiledExpressionSet {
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

__forceinline __m128 quadCosInl(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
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
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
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

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x141a62a60
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkbCompiledExpressionSet

// @f4 0x141a62ba0
namespace ns_hkMath_asin_hkbCompiledExpressionSet {
// Reasoned: Havok's hkMath::asin(hkReal), the SSE quadAsin polynomial on lane 0 (the expression set's asin
// operator): |x| clamped to 1; near 0 it returns x itself, above 0.5 it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)),
// otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_hkbCompiledExpressionSet;   // linearLimit
extern const __m128 coeff4_hkbCompiledExpressionSet;   // coeff4
extern const __m128 coeff3_hkbCompiledExpressionSet;   // coeff3
extern const __m128 coeff2_hkbCompiledExpressionSet;   // coeff2
extern const __m128 coeff1_hkbCompiledExpressionSet;   // coeff1
extern const __m128 coeff0_hkbCompiledExpressionSet;   // coeff0

namespace hkMath
{
    float asin(float r);
}

float hkMath::asin(float r)
{
    const __m128 xx = _mm_load_ss(&r);
    const __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, xx);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_hkbCompiledExpressionSet);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_hkbCompiledExpressionSet, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hkbCompiledExpressionSet), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hkbCompiledExpressionSet), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hkbCompiledExpressionSet), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hkbCompiledExpressionSet), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_cvtss_f32(_mm_xor_ps(result, sign));
}
}   // namespace ns_hkMath_asin_hkbCompiledExpressionSet

// @f4 0x141a62cb0
namespace ns_hkMath_acos_hkbCompiledExpressionSet {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_hkbCompiledExpressionSet;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_hkbCompiledExpressionSet;   // coeff4
extern const __m128 coeff3_hkbCompiledExpressionSet;   // coeff3
extern const __m128 coeff2_hkbCompiledExpressionSet;   // coeff2
extern const __m128 coeff1_hkbCompiledExpressionSet;   // coeff1
extern const __m128 coeff0_hkbCompiledExpressionSet;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_hkbCompiledExpressionSet);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_hkbCompiledExpressionSet);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace ns_hkMath_acos_hkbCompiledExpressionSet

// @f4 0x141a62df0
namespace ns_hkbCompiledExpressionSet_ctor_void {
// Stand-in layouts for the Havok classes this constructor initialises.
// hkbCompiledExpressionSet is 56 bytes with hkReferencedObject as its base at 0;
// m_rpn and m_expressionToRpnIndex are the two 24-byte array fields at 0x10 and
// 0x20, and m_numExpressions is the byte at 0x30.
typedef unsigned int hkUint32;

class hkReferencedObject
{
public:
    hkUint32 m_referenceCounterAndFlags;

    hkReferencedObject()
    {
        m_referenceCounterAndFlags = 0xffff0001u;
    }

    virtual ~hkReferencedObject();
};

struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacity;

    void init()
    {
        m_capacity = 0x80000000;
        m_data = 0;
    }
};

class hkbCompiledExpressionSet : public hkReferencedObject
{
public:
    hkArray m_rpn;
    hkArray m_expressionToRpnIndex;
    char m_numExpressions;

    hkbCompiledExpressionSet();

    virtual ~hkbCompiledExpressionSet();
};

// src: PC_PDB_2019 0x141a62df0
hkbCompiledExpressionSet::hkbCompiledExpressionSet()
{
    m_rpn.init();
    m_expressionToRpnIndex.init();
    m_numExpressions = 0;
    m_rpn.m_size = 0;
    m_expressionToRpnIndex.m_size = 0;
}
}   // namespace ns_hkbCompiledExpressionSet_ctor_void
