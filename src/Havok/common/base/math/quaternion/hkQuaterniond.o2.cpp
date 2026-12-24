// Functions of Havok/common/base/math/quaternion/hkQuaterniond in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141aac230
namespace ns_hkMath_twoSin {
// src: PC_PDB_2019 0x141aac230
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i hkMath_hkSse_intOne[1];
extern const __m128d hkMath_hkSse_D_sinCoeff0[1];
extern const __m128d hkMath_hkSse_D_sinCoeff1[1];
extern const __m128d hkMath_hkSse_D_sinCoeff2[1];
extern const __m128d hkMath_hkSse_D_sinCoeff3[1];
extern const __m128d hkMath_hkSse_D_sinCoeff4[1];
extern const __m128d hkMath_hkSse_D_sinCoeff5[1];
extern const __m128d hkMath_hkSse_D_cosCoeff0[1];
extern const __m128d hkMath_hkSse_D_cosCoeff1[1];
extern const __m128d hkMath_hkSse_D_cosCoeff2[1];
extern const __m128d hkMath_hkSse_D_cosCoeff3[1];
extern const __m128d hkMath_hkSse_D_cosCoeff4[1];
extern const __m128d hkMath_hkSse_D_cosCoeff5[1];
extern const __m128d hkMath_hkSse_D_fourOverPi[1];
extern const __m128d hkMath_hkSse_D_DP1[1];
extern const __m128d hkMath_hkSse_D_DP2[1];
extern const __m128d hkMath_hkSse_D_DP3[1];
extern const __m128d hkMath_hkSse_doubleHalf[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
}

namespace hkMath {

__m128d twoSin(const __m128d& inX)
{

	__m128d x = _mm_andnot_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);
	__m128d sign_bit = _mm_and_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);


	__m128d y = _mm_mul_pd(x, *(__m128d*)hkMath_hkSse_D_fourOverPi);

	__m128i one = *(__m128i*)hkMath_hkSse_intOne;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);

	__m128i emm0 = _mm_and_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d swap_sign_bit = _mm_castsi128_pd(emm0);
	sign_bit = _mm_xor_pd(sign_bit, swap_sign_bit);

	__m128d xmm1 = *(__m128d*)hkMath_hkSse_D_DP1;
	__m128d xmm2 = *(__m128d*)hkMath_hkSse_D_DP2;
	__m128d xmm3 = *(__m128d*)hkMath_hkSse_D_DP3;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *(__m128d*)hkMath_hkSse_D_cosCoeff0;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff1);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff2);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff3);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff4);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff5);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)hkMath_hkSse_doubleHalf);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	__m128d y2 = *(__m128d*)hkMath_hkSse_D_sinCoeff0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff1);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff2);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff3);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff4);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff5);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);

	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);
	y2 = _mm_and_pd(poly_mask, y2);
	y = _mm_andnot_pd(poly_mask, y);
	y = _mm_or_pd(y,y2);

	y = _mm_min_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	y = _mm_xor_pd(y, sign_bit);

	return y;
}
}  // namespace hkMath
}   // namespace ns_hkMath_twoSin

// @f4 0x141aac400
namespace ns_hkMath_twoCos {
// src: PC_PDB_2019 0x141aac400
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i hkMath_hkSse_intOne[1];
extern const __m128d hkMath_hkSse_D_sinCoeff0[1];
extern const __m128d hkMath_hkSse_D_sinCoeff1[1];
extern const __m128d hkMath_hkSse_D_sinCoeff2[1];
extern const __m128d hkMath_hkSse_D_sinCoeff3[1];
extern const __m128d hkMath_hkSse_D_sinCoeff4[1];
extern const __m128d hkMath_hkSse_D_sinCoeff5[1];
extern const __m128d hkMath_hkSse_D_cosCoeff0[1];
extern const __m128d hkMath_hkSse_D_cosCoeff1[1];
extern const __m128d hkMath_hkSse_D_cosCoeff2[1];
extern const __m128d hkMath_hkSse_D_cosCoeff3[1];
extern const __m128d hkMath_hkSse_D_cosCoeff4[1];
extern const __m128d hkMath_hkSse_D_cosCoeff5[1];
extern const __m128d hkMath_hkSse_D_fourOverPi[1];
extern const __m128d hkMath_hkSse_D_DP1[1];
extern const __m128d hkMath_hkSse_D_DP2[1];
extern const __m128d hkMath_hkSse_D_DP3[1];
extern const __m128d hkMath_hkSse_doubleHalf[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
}

namespace hkMath {

__m128d twoCos(const __m128d& inX)
{

	__m128d x = _mm_andnot_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);


	__m128d y = _mm_mul_pd(x, *(__m128d*)hkMath_hkSse_D_fourOverPi);

	__m128i one = *(__m128i*)hkMath_hkSse_intOne;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);
	emm2 = _mm_sub_epi32(emm2, two);

	__m128i emm0 = _mm_andnot_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d sign_bit = _mm_castsi128_pd(emm0);

	__m128d xmm1 = *(__m128d*)hkMath_hkSse_D_DP1;
	__m128d xmm2 = *(__m128d*)hkMath_hkSse_D_DP2;
	__m128d xmm3 = *(__m128d*)hkMath_hkSse_D_DP3;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *(__m128d*)hkMath_hkSse_D_cosCoeff0;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff1);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff2);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff3);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff4);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff5);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)hkMath_hkSse_doubleHalf);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	__m128d y2 = *(__m128d*)hkMath_hkSse_D_sinCoeff0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff1);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff2);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff3);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff4);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff5);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);

	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);
	y2 = _mm_and_pd(poly_mask, y2);
	y = _mm_andnot_pd(poly_mask, y);
	y = _mm_or_pd(y,y2);

	y = _mm_min_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	y = _mm_xor_pd(y, sign_bit);

	return y;
}
}  // namespace hkMath
}   // namespace ns_hkMath_twoCos

// @f4 0x141aac5b0
namespace ns_hkMath_twoSinCos {
// src: PC_PDB_2019 0x141aac5b0
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i hkMath_hkSse_intOne[1];
extern const __m128d hkMath_hkSse_D_sinCoeff0[1];
extern const __m128d hkMath_hkSse_D_sinCoeff1[1];
extern const __m128d hkMath_hkSse_D_sinCoeff2[1];
extern const __m128d hkMath_hkSse_D_sinCoeff3[1];
extern const __m128d hkMath_hkSse_D_sinCoeff4[1];
extern const __m128d hkMath_hkSse_D_sinCoeff5[1];
extern const __m128d hkMath_hkSse_D_cosCoeff0[1];
extern const __m128d hkMath_hkSse_D_cosCoeff1[1];
extern const __m128d hkMath_hkSse_D_cosCoeff2[1];
extern const __m128d hkMath_hkSse_D_cosCoeff3[1];
extern const __m128d hkMath_hkSse_D_cosCoeff4[1];
extern const __m128d hkMath_hkSse_D_cosCoeff5[1];
extern const __m128d hkMath_hkSse_D_fourOverPi[1];
extern const __m128d hkMath_hkSse_D_DP1[1];
extern const __m128d hkMath_hkSse_D_DP2[1];
extern const __m128d hkMath_hkSse_D_DP3[1];
extern const __m128d hkMath_hkSse_doubleHalf[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
}

namespace hkMath {

void twoSinCos(const __m128d& inX, __m128d& s, __m128d& c)
{

	__m128d x = _mm_andnot_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);
	__m128d sign_bit_sin = _mm_and_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);


	__m128d y = _mm_mul_pd(x, *(__m128d*)hkMath_hkSse_D_fourOverPi);

	__m128i one = *(__m128i*)hkMath_hkSse_intOne;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);

	__m128i emm4 = emm2;
	emm4 = _mm_sub_epi32(emm4, two);
	emm4 = _mm_andnot_si128(emm4, four);
	emm4 = _mm_slli_epi32(emm4, 29);
	emm4 = _mm_move_epi64(emm4);
	emm4 = _mm_shuffle_epi32(emm4, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d sign_bit_cos = _mm_castsi128_pd(emm4);


	__m128i emm0 = _mm_and_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

	__m128d xmm1 = *(__m128d*)hkMath_hkSse_D_DP1;
	__m128d xmm2 = *(__m128d*)hkMath_hkSse_D_DP2;
	__m128d xmm3 = *(__m128d*)hkMath_hkSse_D_DP3;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *(__m128d*)hkMath_hkSse_D_cosCoeff0;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff1);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff2);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff3);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff4);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff5);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)hkMath_hkSse_doubleHalf);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	__m128d y2 = *(__m128d*)hkMath_hkSse_D_sinCoeff0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff1);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff2);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff3);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff4);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff5);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);


	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);


	__m128d ysin2 = _mm_and_pd(poly_mask, y2);
	__m128d ysin1 = _mm_andnot_pd(poly_mask, y);
	y2 = _mm_sub_pd(y2,ysin2);
	y = _mm_sub_pd(y, ysin1);

	xmm1 = _mm_add_pd(ysin1,ysin2);
	xmm2 = _mm_add_pd(y,y2);


	xmm1 = _mm_min_pd(xmm1, *(__m128d*)hkMath_hkSse_doubleOne);
	xmm2 = _mm_min_pd(xmm2, *(__m128d*)hkMath_hkSse_doubleOne);


	s = _mm_xor_pd(xmm1, sign_bit_sin);
	c = _mm_xor_pd(xmm2, sign_bit_cos);
}
}  // namespace hkMath
}   // namespace ns_hkMath_twoSinCos

// @f4 0x141aac7d0
namespace ns_hkMath_twoAsin {
// src: PC_PDB_2019 0x141aac7d0
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128d hkMath_hkSse_D_piOver4[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
extern const __m128d linearLimit_hkQuaterniond[1];
extern const __m128d limit_hkQuaterniond[1];
extern const __m128d morebits_hkQuaterniond[1];
extern const __m128d R0_hkQuaterniond[1];
extern const __m128d R1_hkQuaterniond[1];
extern const __m128d R2_hkQuaterniond[1];
extern const __m128d R3_hkQuaterniond[1];
extern const __m128d R4_hkQuaterniond[1];
extern const __m128d S1_hkQuaterniond[1];
extern const __m128d S2_hkQuaterniond[1];
extern const __m128d S3_hkQuaterniond[1];
extern const __m128d S4_hkQuaterniond[1];
extern const __m128d P0_hkQuaterniond[1];
extern const __m128d P1_hkQuaterniond[1];
extern const __m128d P2_hkQuaterniond[1];
extern const __m128d P3_hkQuaterniond[1];
extern const __m128d P4_hkQuaterniond[1];
extern const __m128d P5_hkQuaterniond[1];
extern const __m128d Q1_hkQuaterniond[1];
extern const __m128d Q2_hkQuaterniond[1];
extern const __m128d Q3_hkQuaterniond[1];
extern const __m128d Q4_hkQuaterniond[1];
extern const __m128d Q5_hkQuaterniond[1];
}

namespace hkMath {

__m128d twoAsin(const __m128d& xx)
{


	__m128d a = _mm_andnot_pd( *(__m128d*)hkMath_hkSse_D_signMask, xx); a = _mm_min_pd(*(__m128d*)hkMath_hkSse_doubleOne,a);
	__m128d sign = _mm_and_pd(*(__m128d*)hkMath_hkSse_D_signMask, xx);


	__m128d lessLimit = _mm_cmplt_pd(a,*(__m128d*)linearLimit_hkQuaterniond);

	__m128d selectGT = _mm_cmpgt_pd(a, *(__m128d*)limit_hkQuaterniond);


	__m128d zGT;
	{
		__m128d zz = _mm_sub_pd(*(__m128d*)hkMath_hkSse_doubleOne, a);

		__m128d polR = _mm_mul_pd(*(__m128d*)R0_hkQuaterniond, zz);
		polR = _mm_add_pd(polR, *(__m128d*)R1_hkQuaterniond);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *(__m128d*)R2_hkQuaterniond);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *(__m128d*)R3_hkQuaterniond);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *(__m128d*)R4_hkQuaterniond);
		polR = _mm_mul_pd(polR, zz);

		__m128d polS = zz;
		polS = _mm_add_pd(polS, *(__m128d*)S1_hkQuaterniond);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *(__m128d*)S2_hkQuaterniond);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *(__m128d*)S3_hkQuaterniond);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *(__m128d*)S4_hkQuaterniond);

		__m128d p = _mm_div_pd(polR,polS);
		zz = _mm_sqrt_pd(_mm_add_pd(zz,zz));
		zGT = _mm_sub_pd(*(__m128d*)hkMath_hkSse_D_piOver4, zz);
		zz = _mm_sub_pd(_mm_mul_pd(zz,p),*(__m128d*)morebits_hkQuaterniond);
		zGT = _mm_sub_pd(zGT,zz);
		zGT = _mm_add_pd(zGT, *(__m128d*)hkMath_hkSse_D_piOver4);
	}


	__m128d zLT;
	{
		__m128d zz = _mm_mul_pd(a,a);

		__m128d polP = _mm_mul_pd(*(__m128d*)P0_hkQuaterniond, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P1_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P2_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P3_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P4_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P5_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);

		__m128d polQ = zz;
		polQ = _mm_add_pd(polQ, *(__m128d*)Q1_hkQuaterniond);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)Q2_hkQuaterniond);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)Q3_hkQuaterniond);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)Q4_hkQuaterniond);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)Q5_hkQuaterniond);

		zLT = _mm_div_pd(polP,polQ);
		zLT = _mm_mul_pd(a,zLT);
		zLT = _mm_add_pd(a,zLT);
	}

	__m128d z;

	z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT),_mm_and_pd(selectGT, zGT));
	z = _mm_or_pd(_mm_andnot_pd(lessLimit, z),_mm_and_pd(lessLimit, a));


	z = _mm_xor_pd(z, sign);

	return z;
}
}  // namespace hkMath
}   // namespace ns_hkMath_twoAsin

// @f4 0x141aacfd0
namespace ns_hkQuaterniond_setAxisAngle_hkVector4d_double {
class hkSimdDouble64
{
public:
    void setFromFloat(const double& x) { m_real = _mm_load1_pd(&x); }

    __m128d m_real;
};

class hkVector4d
{
public:
    __m128d m_quad[2];
};

class hkQuaterniond
{
public:
    void setAxisAngle(const hkVector4d& axis, double angle);
    void setAxisAngle(const hkVector4d& axis, const hkSimdDouble64& angle);
    hkVector4d m_vec;
};

// src: PC_PDB_2019 0x141aacfd0
void hkQuaterniond::setAxisAngle(const hkVector4d& axis, double angle)
{
    hkSimdDouble64 a;
    a.setFromFloat(angle);
    setAxisAngle(axis, a);
}
}   // namespace ns_hkQuaterniond_setAxisAngle_hkVector4d_double
