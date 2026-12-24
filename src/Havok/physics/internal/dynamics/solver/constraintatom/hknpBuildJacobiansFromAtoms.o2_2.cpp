// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpBuildJacobiansFromAtoms in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419d2900
namespace ns_hkMath_quadAtan_hknpBuildJacobiansFromAtoms {
// hkMath::quadAtan
// src: PC_PDB_2019 0x1419d2900
typedef int hkInt32;
extern const __m128 hkMath_hkSse_signMask; // hkMath::hkSse_signMask
extern const __m128 hkMath_hkSse_piOver2; // hkMath::hkSse_piOver2
extern const __m128 hkMath_hkSse_floatOne; // hkMath::hkSse_floatOne
extern const __m128 hkMath_hkSse_floatTwo; // hkMath::hkSse_floatTwo
extern const __m128 a1_hknpBuildJacobiansFromAtoms; // a1
extern const __m128 a0_hknpBuildJacobiansFromAtoms; // a0
extern const __m128 b1_hknpBuildJacobiansFromAtoms; // b1
extern const __m128 b0_hknpBuildJacobiansFromAtoms; // b0
extern const __m128 d1_hknpBuildJacobiansFromAtoms; // d1
extern const __m128 d0_hknpBuildJacobiansFromAtoms; // d0
extern const __m128 e1_hknpBuildJacobiansFromAtoms; // e1
extern const __m128 e0_hknpBuildJacobiansFromAtoms; // e0
namespace hkMath
{

    __forceinline __m128 quadReciprocal(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(hkMath_hkSse_floatTwo, rbr);
        return _mm_mul_ps(rb, d);
    }

}
    __m128 hkMath_quadAtan_hknpBuildJacobiansFromAtoms(const __m128& inX)
    {

        __m128 x = inX;
        __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, x);
        __m128 xabs = _mm_andnot_ps(hkMath_hkSse_signMask, x);
        __m128 inv_x = hkMath::quadReciprocal(x);
        inv_x = _mm_xor_ps(inv_x, hkMath_hkSse_signMask);
        __m128 select = _mm_cmpgt_ps(xabs, hkMath_hkSse_floatOne);
        sign = _mm_or_ps(sign, hkMath_hkSse_piOver2);
        __m128 bias = _mm_and_ps(sign, select);
        x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));
        __m128 z = _mm_mul_ps(x, x);
        __m128 zm = _mm_mul_ps(z, x);
        bias = _mm_add_ps(bias, x);
        __m128 y = _mm_add_ps(_mm_mul_ps(z, a1_hknpBuildJacobiansFromAtoms), a0_hknpBuildJacobiansFromAtoms);
        __m128 z0 = _mm_add_ps(z, b1_hknpBuildJacobiansFromAtoms);
        __m128 z1 = _mm_add_ps(z, d1_hknpBuildJacobiansFromAtoms);
        __m128 z2 = _mm_add_ps(z, e1_hknpBuildJacobiansFromAtoms);
        __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0_hknpBuildJacobiansFromAtoms);
        __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0_hknpBuildJacobiansFromAtoms);
        __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0_hknpBuildJacobiansFromAtoms);
        y = _mm_mul_ps(zm, y);
        y0 = _mm_mul_ps(y1, y0);
        y2 = _mm_mul_ps(y, y2);
        y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);
        return y0;
    }
}   // namespace ns_hkMath_quadAtan_hknpBuildJacobiansFromAtoms

// @f4 0x1419d29d0
namespace ns_hkMath_quadAtan2_hknpBuildJacobiansFromAtoms {
extern "C" {
extern const __declspec(align(16)) int hkMath_hkSse_signMask[4];
extern const __declspec(align(16)) int hkMath_hkSse_pi[4];
extern const __declspec(align(16)) int hkMath_hkSse_piOver2[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatOne[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatTwo[4];
extern const __declspec(align(16)) int a1_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int a0_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int b1_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int b0_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int d1_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int d0_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int e1_hknpBuildJacobiansFromAtoms[4];
extern const __declspec(align(16)) int e0_hknpBuildJacobiansFromAtoms[4];
}

static __forceinline __m128 quadAtan(const __m128& inX)
{
    const __m128 signMask = *reinterpret_cast<const __m128*>(hkMath_hkSse_signMask);
    const __m128 one = *reinterpret_cast<const __m128*>(hkMath_hkSse_floatOne);
    const __m128 two = *reinterpret_cast<const __m128*>(hkMath_hkSse_floatTwo);
    const __m128 piOver2 = *reinterpret_cast<const __m128*>(hkMath_hkSse_piOver2);
    const __m128 a1 = *reinterpret_cast<const __m128*>(a1_hknpBuildJacobiansFromAtoms);
    const __m128 a0 = *reinterpret_cast<const __m128*>(a0_hknpBuildJacobiansFromAtoms);
    const __m128 b1 = *reinterpret_cast<const __m128*>(b1_hknpBuildJacobiansFromAtoms);
    const __m128 b0 = *reinterpret_cast<const __m128*>(b0_hknpBuildJacobiansFromAtoms);
    const __m128 d1 = *reinterpret_cast<const __m128*>(d1_hknpBuildJacobiansFromAtoms);
    const __m128 d0 = *reinterpret_cast<const __m128*>(d0_hknpBuildJacobiansFromAtoms);
    const __m128 e1 = *reinterpret_cast<const __m128*>(e1_hknpBuildJacobiansFromAtoms);
    const __m128 e0 = *reinterpret_cast<const __m128*>(e0_hknpBuildJacobiansFromAtoms);

    __m128 x = inX;
    __m128 sign = _mm_and_ps(signMask, x);
    __m128 xabs = _mm_andnot_ps(signMask, x);
    __m128 inv_x = _mm_rcp_ps(x);
    inv_x = _mm_mul_ps(inv_x, _mm_sub_ps(two, _mm_mul_ps(x, inv_x)));
    inv_x = _mm_xor_ps(inv_x, signMask);
    __m128 select = _mm_cmpgt_ps(xabs, one);
    sign = _mm_or_ps(sign, piOver2);
    __m128 bias = _mm_and_ps(sign, select);
    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));
    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);
    __m128 y = _mm_add_ps(_mm_mul_ps(z, a1), a0);
    __m128 z0 = _mm_add_ps(z, b1);
    __m128 z1 = _mm_add_ps(z, d1);
    __m128 z2 = _mm_add_ps(z, e1);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);
    return y0;
}

namespace hkMath {

// src: PC_PDB_2019 0x1419d29d0
__m128 __cdecl quadAtan2(const __m128& y, const __m128& x)
{
    const __m128 signMask = *reinterpret_cast<const __m128*>(hkMath_hkSse_signMask);
    const __m128 pi = *reinterpret_cast<const __m128*>(hkMath_hkSse_pi);
    const __m128 piOver2 = *reinterpret_cast<const __m128*>(hkMath_hkSse_piOver2);
    __m128 xIsZero = _mm_cmpeq_ps(x, _mm_setzero_ps());
    __m128 yIsZero = _mm_cmpeq_ps(y, _mm_setzero_ps());
    __m128 xIsNeg = _mm_cmplt_ps(x, _mm_setzero_ps());
    __m128 ySign = _mm_and_ps(signMask, y);
    __m128 ratio = _mm_div_ps(y, x);
    __m128 z = quadAtan(ratio);
    z = _mm_andnot_ps(_mm_or_ps(xIsZero, yIsZero), z);
    __m128 wx = _mm_and_ps(xIsNeg, pi);
    wx = _mm_xor_ps(wx, ySign);
    __m128 wy = _mm_xor_ps(piOver2, ySign);
    wy = _mm_andnot_ps(yIsZero, wy);
    __m128 w = _mm_or_ps(_mm_and_ps(xIsZero, wy), _mm_andnot_ps(xIsZero, wx));
    return _mm_add_ps(w, z);
}

}
}   // namespace ns_hkMath_quadAtan2_hknpBuildJacobiansFromAtoms
