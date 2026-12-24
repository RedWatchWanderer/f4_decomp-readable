// Functions of lib/BSHavok/hkaBlender in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201b9a0
namespace ns_hkaBlender_blend_hkaBlender_4 {
// src: Havok 2014.1.0 r1 hkaBlender.h:14-22, hkaIndividualBlenderUtils.inl:114-210, hkaIndividualBlender.inl:272-316; PDB 1.10.155 0x14201b9a0

namespace hkaIndividualBlenderUtilities
{
	// src: Havok 2014.1.0 r1 hkaIndividualBlenderUtils.inl:114-164 (HK_FORCE_INLINE)
	static __forceinline void computeBlendFactorAndWeights1(
		hkReal& alphaOut, hkReal& weightOut,
		const hkReal alpha,
		const hkReal weightL, const hkReal weightR )
	{
		const hkSimdFloat32 alphaS = hkSimdFloat32::fromFloat(alpha);
		const hkSimdFloat32 weightLS = hkSimdFloat32::fromFloat(weightL);
		const hkSimdFloat32 weightRS = hkSimdFloat32::fromFloat(weightR);

		const hkVector4fComparison wR_gt0 = weightRS.greaterZero();

		hkSimdFloat32 alphaOutS1, weightOutS1;
		{
			const hkVector4fComparison L_gt_R = weightLS.greater(weightRS);
			hkSimdFloat32 alphaTmp;
			alphaTmp.setSelect(
				L_gt_R,
				alphaS * ( weightRS / weightLS ),
				hkSimdFloat32::getConstant<HK_QUADREAL_1>() - ( hkSimdFloat32::getConstant<HK_QUADREAL_1>() - alphaS ) * ( weightLS / weightRS ) );
			hkSimdFloat32 weightTmp = ( hkSimdFloat32::getConstant<HK_QUADREAL_1>() - alphaTmp ) * weightLS + alphaTmp * weightRS;

			alphaOutS1.setSelect(wR_gt0, alphaTmp, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			weightOutS1.setSelect(wR_gt0, weightTmp, weightLS);
		}

		hkSimdFloat32 alphaOutS2, weightOutS2;
		{
			weightOutS2.setSelect(wR_gt0, weightRS, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			alphaOutS2.setSelect(wR_gt0, hkSimdFloat32::getConstant<HK_QUADREAL_1>(), alphaS);
		}

		hkSimdFloat32 alphaOutS, weightOutS;
		{
			const hkVector4fComparison wL_gt0 = weightLS.greaterZero();
			alphaOutS.setSelect(wL_gt0, alphaOutS1, alphaOutS2);
			weightOutS.setSelect(wL_gt0, weightOutS1, weightOutS2);
		}

		alphaOutS.store<1>(&alphaOut);
		weightOutS.store<1>(&weightOut);
	}

	// src: Havok 2014.1.0 r1 hkaIndividualBlenderUtils.inl:201-210 (HK_FORCE_INLINE)
	static __forceinline void computeBlendFactorAndWeightsAdditive1(
		hkReal& alphaOut, hkReal& weightOut,
		hkReal alpha, hkReal weightL, hkReal weightR )
	{
		alphaOut = alpha * weightR;
		weightOut = weightL;
	}
}

namespace hkaBlender
{
	// src: Havok 2014.1.0 r1 hkaBlender.h:17-22
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	// src: Havok 2014.1.0 r1 hkaIndividualBlender.inl:272-316; PDB 1.10.155 hkaBlender::blend
	void blend(
		hkReal* __restrict dst,
		hkReal* __restrict weightsOut,
		const hkReal* __restrict srcL,
		const hkReal* __restrict weightsL,
		const hkReal* __restrict srcR,
		const hkReal* __restrict weightsR,
		const hkSimdFloat32& alphaIn,
		int n,
		BLEND_MODE blendMode )
	{
		hkReal alpha;

		switch ( blendMode )
		{
		case NORMAL:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
				hkSimdFloat32 srcLi; srcLi.load<1>(&srcL[i]);
				hkSimdFloat32 srcRi; srcRi.load<1>(&srcR[i]);
				hkSimdFloat32 a; a.setFromFloat(alpha);
				hkSimdFloat32 dsti; dsti.setInterpolate(srcLi, srcRi, a);
				dsti.store<1>(&dst[ i ]);
			}
			break;

		case ADDITIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
				hkSimdFloat32 srcLi; srcLi.load<1>(&srcL[i]);
				hkSimdFloat32 srcRi; srcRi.load<1>(&srcR[i]);
				hkSimdFloat32 a; a.setFromFloat(alpha);
				hkSimdFloat32 dsti = srcLi + srcRi * a;
				dsti.store<1>(&dst[ i ]);
			}
			break;

		case SUBTRACTIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
				hkSimdFloat32 srcLi; srcLi.load<1>(&srcL[i]);
				hkSimdFloat32 srcRi; srcRi.load<1>(&srcR[i]);
				hkSimdFloat32 a; a.setFromFloat(alpha);
				hkSimdFloat32 dsti = srcLi - srcRi * a;
				dsti.store<1>(&dst[ i ]);
			}
			break;
		}
	}
}
}   // namespace ns_hkaBlender_blend_hkaBlender_4

// @f4 0x14201d5b0
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_mul_float_float_float_int {
// src: PC_PDB_2019 0x14201d5b0
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace hkaBlender {

// src: PC_PDB_2019 0x14201d5b0
void mul(hkFloat32* __restrict dst, const hkFloat32* __restrict srcL, const hkFloat32* __restrict srcR, int n) {
    for (int i = 0; i < n; ++i) {
        dst[i] = srcL[i] * srcR[i];
    }
}

} // namespace hkaBlender
}   // namespace ns_hkaBlender_mul_float_float_float_int
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201dcd0
namespace ns_hkaBlender_rotate {
// src: PC_PDB_2019 0x14201dcd0
// hkaBlender::rotate(hkVector4f* dst, hkQuaternionf const* srcL, hkVector4f const* srcR, int n)
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0;

namespace hkaBlender {
void rotate(hkVector4f* __restrict dst, hkQuaternionf const* __restrict srcL, hkVector4f const* __restrict srcR, int n)
{
    for (int i = 0; i < n; ++i) {
        const hkQuaternionf& q = srcL[i];
        const hkVector4f& dir = srcR[i];
        const hkVector4f& imag = q.getImag();
        hkSimdFloat32 qreal = q.m_vec.getComponent<3>();
        hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
        hkVector4f ret; ret.setMul(dir, q2minus1);
        hkSimdFloat32 imagDotDir = imag.dot<3>(dir);
        ret.addMul(imag, imagDotDir);
        hkVector4f cross; cross.setCross(imag, dir);
        ret.addMul(cross, qreal);

        dst[i].setAdd(ret, ret);
    }
}
}
}   // namespace ns_hkaBlender_rotate

// @f4 0x14201dd90
namespace ns_hkaBlender_rotateInv {
// src: PC_PDB_2019 0x14201dd90

extern const __m128 g_vectorfConstants_18_m128_f32_0;

static __forceinline void rotateInvOne(hkVector4f& dst, const hkQuaternionf& quat, const hkVector4f& direction)
{
    hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    hkSimdFloat32 half;
    half.m_real = g_vectorfConstants_18_m128_f32_0;
    hkSimdFloat32 q2minus1 = qreal * qreal - half;

    hkVector4f ret;
    ret.setMul(direction, q2minus1);
    hkSimdFloat32 imagDotDir = quat.getImag().dot<3>(direction);
    ret.addMul(quat.getImag(), imagDotDir);

    hkVector4f imagCrossDir;
    imagCrossDir.setCross(direction, quat.getImag());
    ret.addMul(imagCrossDir, qreal);

    dst.setAdd(ret, ret);
}

namespace hkaBlender {
void rotateInv(hkVector4f* __restrict dst, const hkQuaternionf* __restrict srcL, const hkVector4f* __restrict srcR, int n)
{
    for (int i = 0; i < n; ++i)
    {
        rotateInvOne(dst[i], srcL[i], srcR[i]);
    }
}
}
}   // namespace ns_hkaBlender_rotateInv

// @f4 0x14201de50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_transform {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
void transform(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201de50
void hkaBlender::transform(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i]._setTransformedPos(srcL[i], srcR[i]);
}
}   // namespace ns_hkaBlender_transform
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201df10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_transformInv {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
void transformInv(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201df10
void hkaBlender::transformInv(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i]._setTransformedInversePos(srcL[i], srcR[i]);
}
}   // namespace ns_hkaBlender_transformInv
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201e420
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaIndividualBlenderUtilities_computeBlendFactorAndWeights1 {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkaIndividualBlenderUtilities
{
public:
    static void computeBlendFactorAndWeights1(float& alphaOut, float& weightOut, float alpha, float weightL, float weightR);
};

// src: PC_PDB_2019 0x14201e420
void hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1(float& alphaOut, float& weightOut, float alpha, float weightL, float weightR)
{
    hkSimdFloat32 blend; blend.setFromFloat(alpha);
    hkSimdFloat32 left; left.setFromFloat(weightL);
    hkSimdFloat32 right; right.setFromFloat(weightR);

    const hkVector4fComparison rightPositive = right.greaterZero();
    const hkVector4fComparison leftPositive = left.greaterZero();
    const hkVector4fComparison rightLess = right.less(left);

    // Blend factor when the right weight dominates.
    hkSimdFloat32 leftOverRight; leftOverRight.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(left, right);
    hkSimdFloat32 factorRight; factorRight.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - blend) * leftOverRight);
    // Blend factor when the left weight dominates.
    hkSimdFloat32 rightOverLeft; rightOverLeft.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(right, left);
    hkSimdFloat32 factorLeft; factorLeft.setMul(rightOverLeft, blend);

    hkSimdFloat32 factor; factor.setSelect(rightLess, factorLeft, factorRight);

    hkSimdFloat32 weight; weight.setAdd((hkSimdFloat32::getConstant<HK_QUADREAL_1>() - factor) * left, factor * right);

    hkSimdFloat32 alphaBoth; alphaBoth.setSelect(rightPositive, factor, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 alphaRightOnly; alphaRightOnly.setSelect(rightPositive, hkSimdFloat32::getConstant<HK_QUADREAL_1>(), blend);
    hkSimdFloat32 weightBoth; weightBoth.setSelect(rightPositive, weight, left);
    hkSimdFloat32 weightRightOnly; weightRightOnly.setSelect(rightPositive, right, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkSimdFloat32 resultAlpha; resultAlpha.setSelect(leftPositive, alphaBoth, alphaRightOnly);
    hkSimdFloat32 resultWeight; resultWeight.setSelect(leftPositive, weightBoth, weightRightOnly);

    resultAlpha.store<1>(&alphaOut);
    resultWeight.store<1>(&weightOut);
}
}   // namespace ns_hkaIndividualBlenderUtilities_computeBlendFactorAndWeights1
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
