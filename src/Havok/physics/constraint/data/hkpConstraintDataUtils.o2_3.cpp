// Functions of Havok/physics/constraint/data/hkpConstraintDataUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417bf590
namespace ns_hkMath_quadAsin_hkpConstraintDataUtils {
// src: PC_PDB_2019 0x1417bf590
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128d hkMath_hkSse_signMask[1];
extern const __m128d hkMath_hkSse_piOver2[1];
extern const __m128d hkMath_hkSse_floatOne[1];
extern const __m128d hkMath_hkSse_floatHalf[1];
extern const __m128d linearLimit_hkpConstraintDataUtils[1];
extern const __m128d coeff4_hkpConstraintDataUtils[1];
extern const __m128d coeff3_hkpConstraintDataUtils[1];
extern const __m128d coeff2_hkpConstraintDataUtils[1];
extern const __m128d coeff1_hkpConstraintDataUtils[1];
extern const __m128d coeff0_hkpConstraintDataUtils[1];
}

namespace hkMath {

__m128 quadAsin(const __m128& xx)
{

	__m128 a = _mm_andnot_ps( *(__m128*)hkMath_hkSse_signMask, xx); a = _mm_min_ps(*(__m128*)hkMath_hkSse_floatOne,a);
	__m128 sign = _mm_and_ps(*(__m128*)hkMath_hkSse_signMask, xx);


	__m128 lessLimit = _mm_cmplt_ps(a,*(__m128*)linearLimit_hkpConstraintDataUtils);


	__m128 zGT = _mm_mul_ps(*(__m128*)hkMath_hkSse_floatHalf, _mm_sub_ps(*(__m128*)hkMath_hkSse_floatOne, a));
	__m128 xGT = _mm_sqrt_ps(zGT);


	__m128 xLE = a;
	__m128 zLE = _mm_mul_ps(xLE,xLE);


	__m128 rangeMask = _mm_cmpgt_ps(a, *(__m128*)hkMath_hkSse_floatHalf);

	__m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE),_mm_and_ps(rangeMask, xGT));
	__m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE),_mm_and_ps(rangeMask, zGT));


	__m128 zz = _mm_mul_ps(*(__m128*)coeff4_hkpConstraintDataUtils, z);
	zz = _mm_add_ps(*(__m128*)coeff3_hkpConstraintDataUtils, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_add_ps(*(__m128*)coeff2_hkpConstraintDataUtils, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_add_ps(*(__m128*)coeff1_hkpConstraintDataUtils, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_add_ps(*(__m128*)coeff0_hkpConstraintDataUtils, zz);
	zz = _mm_mul_ps(zz,z);
	zz = _mm_mul_ps(zz,x);
	zz = _mm_add_ps(zz,x);


	__m128 zzGT = _mm_add_ps(zz,zz);
	zzGT = _mm_sub_ps(*(__m128*)hkMath_hkSse_piOver2,zzGT);


	zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz),_mm_and_ps(rangeMask, zzGT));

	zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz),_mm_and_ps(lessLimit, a));


	zz = _mm_xor_ps(zz, sign);

	return zz;
}
}  // namespace hkMath
}   // namespace ns_hkMath_quadAsin_hkpConstraintDataUtils

// @f4 0x1417bf690
namespace ns_hkMath_quadAcos_hkpConstraintDataUtils {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkpConstraintDataUtils;
extern "C" const __m128 coeff4_hkpConstraintDataUtils;
extern "C" const __m128 coeff3_hkpConstraintDataUtils;
extern "C" const __m128 coeff2_hkpConstraintDataUtils;
extern "C" const __m128 coeff1_hkpConstraintDataUtils;
extern "C" const __m128 coeff0_hkpConstraintDataUtils;

namespace hkMath {

// src: PC_PDB_2019 0x1417bf690
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkpConstraintDataUtils);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkpConstraintDataUtils);
    p = _mm_add_ps(p, coeff3_hkpConstraintDataUtils);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkpConstraintDataUtils);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkpConstraintDataUtils);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkpConstraintDataUtils);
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
}   // namespace ns_hkMath_quadAcos_hkpConstraintDataUtils
