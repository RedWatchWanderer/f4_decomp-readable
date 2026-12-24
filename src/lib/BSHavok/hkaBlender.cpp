// Functions of lib/BSHavok/hkaBlender in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201ab60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSimdReal_1")
namespace ns_hkaBlender_blend_hkaBlender_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// hkMathHeaderConstantDefinitions.h (Havok 2014.1)
#define hkSimdReal_1 (hkSimdReal::getConstant<HK_QUADREAL_1>())

// hkaBlender.h (Havok 2014.1 Animation)
namespace hkaBlender
{
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	enum ROTATION_MODE
	{
		LERP = 0,
		SLERP = 1
	};

	void blend( hkQuaternion* __restrict dst, const hkQuaternion* __restrict srcL, const hkQuaternion* __restrict srcR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode );
}

// hkaIndividualBlenderUtils.inl (Havok 2014.1 Animation)
namespace hkaIndividualBlenderUtilities
{
	__forceinline void qlerp( hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR )
	{
		const hkSimdReal dot = srcL.m_vec.dot<4>( srcR.m_vec );
		const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
		hkSimdReal beta; beta.setFlipSign(hkSimdReal_1 - alpha, dot.lessZero());
		hkQuaternion tmp;
		tmp.m_vec.setMul( alpha, srcR.m_vec );
		tmp.m_vec.addMul( beta, srcL.m_vec );
		dst = tmp;
	}
}

// hkaIndividualBlender.inl (Havok 2014.1 Animation)
// src: PC_PDB_2019 0x14201ab60
void hkaBlender::blend( hkQuaternion* __restrict dst, const hkQuaternion* __restrict srcL, const hkQuaternion* __restrict srcR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode )
{
	if ( rotationMode == SLERP )
	{
		// SLERP
		switch ( blendMode )
		{
		case NORMAL:
			for ( int i = 0; i < n; i++ )
			{
				dst[ i ].setSlerp( srcL[ i ], srcR[ i ], alpha );
			}
			break;

		case ADDITIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMul( srcL[ i ], srcR[ i ] );
				dst[ i ].setSlerp( srcL[ i ], comp, alpha );
			}
			break;

		case SUBTRACTIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMulInverse( srcL[ i ], srcR[ i ] );
				dst[ i ].setSlerp( srcL[ i ], comp, alpha );
			}
			break;
		}
	}
	else
	{
		// LERP
		switch ( blendMode )
		{
		case NORMAL:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::qlerp( dst[ i ], srcL[ i ], srcR[ i ], alpha.getReal() );
			}
			break;

		case ADDITIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMul( srcL[ i ], srcR[ i ] );
				hkaIndividualBlenderUtilities::qlerp( dst[ i ], srcL[ i ], comp, alpha.getReal() );
			}
			break;

		case SUBTRACTIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMulInverse( srcL[ i ], srcR[ i ] );
				hkaIndividualBlenderUtilities::qlerp( dst[ i ], srcL[ i ], comp, alpha.getReal() );
			}
			break;
		}
	}
}
}   // namespace ns_hkaBlender_blend_hkaBlender_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSimdReal_1")

// @f4 0x14201b060
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaBlender_blend_hkaBlender_3 {
// Note: __forceinline on qlerp is the Havok SDK's own HK_FORCE_INLINE: hkaIndividualBlenderUtils.inl:61 (declaration) and :212 (definition), Havok 2014.1.0 r1; HK_FORCE_INLINE is __forceinline on MSVC (Common/Base/Types/hkBaseDefs.h:464).
// src: PC_PDB_2019 0x14201b060
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Animation/Animation/Playback/Utilities/hkaIndividualBlender.inl:177
// hkaBlender::blend for hkQsTransforms. x64 has 16 SIMD registers, so hkaBlender.h picks the individual (not batch) blender.
// qlerp is from hkaIndividualBlenderUtils.inl:212. Types from the shared hkPlanarPrelude.h.
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkaBlender
{
    enum BLEND_MODE
    {
        NORMAL = 0,
        ADDITIVE = 1,
        SUBTRACTIVE = -1
    };

    enum ROTATION_MODE
    {
        LERP = 0,
        SLERP = 1
    };

    void blend(hkQsTransform* __restrict dst, const hkQsTransform* __restrict srcL, const hkQsTransform* __restrict srcR,
               const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode);
}

namespace hkaIndividualBlenderUtilities
{
    // Linearly interpolates two quaternions, keeping polarity into account
    __forceinline void qlerp(hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR)
    {
        const hkSimdReal dot = srcL.m_vec.dot<4>(srcR.m_vec);
        const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
        hkSimdReal beta; beta.setFlipSign(hkSimdReal::getConstant<HK_QUADREAL_1>() - alpha, dot.lessZero());
        hkQuaternion tmp;
        tmp.m_vec.setMul(alpha, srcR.m_vec);
        tmp.m_vec.addMul(beta, srcL.m_vec);
        dst = tmp;
    }
}

// Interpolates n hkQsTransform pairs with a single alpha
void hkaBlender::blend(hkQsTransform* __restrict dst, const hkQsTransform* __restrict srcL, const hkQsTransform* __restrict srcR,
                       const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode)
{
    hkQsTransform const* __restrict srcLPtr = srcL;
    hkQsTransform const* __restrict srcRPtr = srcR;
    hkQsTransform* __restrict dstPtr = dst;

    if (rotationMode == SLERP)
    {
        // SLERP
        switch (blendMode)
        {
        case NORMAL:
            for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
            {
                dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, alpha);
                dstPtr->m_rotation.setSlerp(srcLPtr->m_rotation, srcRPtr->m_rotation, alpha);
                dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, srcRPtr->m_scale, alpha);
            }
            break;

        case ADDITIVE:
            for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
            {
                hkQsTransform comp;
                comp.setMul(srcL[i], srcR[i]);
                dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                dstPtr->m_rotation.setSlerp(srcLPtr->m_rotation, comp.m_rotation, alpha);
                dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
            }
            break;

        case SUBTRACTIVE:
            for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
            {
                hkQsTransform comp;
                comp.setMulMulInverse(srcL[i], srcR[i]);
                dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                dstPtr->m_rotation.setSlerp(srcLPtr->m_rotation, comp.m_rotation, alpha);
                dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
            }
            break;
        }
    }
    else
    {
        // LERP
        switch (blendMode)
        {
        case NORMAL:
            {
                for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
                {
                    dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, alpha);
                    hkaIndividualBlenderUtilities::qlerp(dstPtr->m_rotation, srcLPtr->m_rotation, srcRPtr->m_rotation, alpha.getReal());
                    dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, srcRPtr->m_scale, alpha);
                }
            }
            break;

        case ADDITIVE:
            {
                for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
                {
                    hkQsTransform comp;
                    comp.setMul(*srcLPtr, *srcRPtr);

                    dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                    hkaIndividualBlenderUtilities::qlerp(dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha.getReal());
                    dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
                }
            }
            break;

        case SUBTRACTIVE:
            {
                for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
                {
                    hkQsTransform comp;
                    comp.setMulMulInverse(*srcLPtr, *srcRPtr);

                    dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                    hkaIndividualBlenderUtilities::qlerp(dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha.getReal());
                    dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
                }
            }
            break;
        }
    }
}
}   // namespace ns_hkaBlender_blend_hkaBlender_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14201c0c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaBlender_blend_hkaBlender_6 {
// Note: __forceinline on computeBlendFactorAndWeights1, computeBlendFactorAndWeightsAdditive1 and qlerp is the Havok SDK's own HK_FORCE_INLINE: hkaIndividualBlenderUtils.inl:51/56/61 (declarations) and :114/:201/:212 (definitions), Havok 2014.1.0 r1; HK_FORCE_INLINE is __forceinline on MSVC (Common/Base/Types/hkBaseDefs.h:464).
// src: PC_PDB_2019 0x14201c0c0
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Animation/Animation/Playback/Utilities/hkaIndividualBlender.inl:357
// hkaBlender::blend for weighted quaternions. x64 has 16 SIMD registers, so hkaBlender.h picks the individual (not batch)
// blender. The helpers are from hkaIndividualBlenderUtils.inl (SIMD branch of computeBlendFactorAndWeights1).
// Types from the shared hkPlanarPrelude.h.
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkaBlender
{
    enum BLEND_MODE
    {
        NORMAL = 0,
        ADDITIVE = 1,
        SUBTRACTIVE = -1
    };

    enum ROTATION_MODE
    {
        LERP = 0,
        SLERP = 1
    };

    void blend(hkQuaternion* __restrict dst, hkReal* __restrict weightsOut, const hkQuaternion* __restrict srcL,
               const hkReal* __restrict weightsL, const hkQuaternion* __restrict srcR, const hkReal* __restrict weightsR,
               const hkSimdReal& alphaIn, int n,
               BLEND_MODE blendMode, ROTATION_MODE rotationMode);
}

namespace hkaIndividualBlenderUtilities
{
    // Computes new blend amount alphaOut from the given alpha and weights
    __forceinline void computeBlendFactorAndWeights1(hkReal& alphaOut, hkReal& weightOut, const hkReal alpha,
                                                     const hkReal weightL, const hkReal weightR)
    {
        const hkSimdReal alphaS = hkSimdReal::fromFloat(alpha);
        const hkSimdReal weightLS = hkSimdReal::fromFloat(weightL);
        const hkSimdReal weightRS = hkSimdReal::fromFloat(weightR);

        const hkVector4Comparison wR_gt0 = weightRS.greaterZero();

        hkSimdReal alphaOutS1, weightOutS1;
        {
            // first col
            const hkVector4Comparison L_gt_R = weightLS.greater(weightRS);
            hkSimdReal alphaTmp; alphaTmp.setSelect(L_gt_R, alphaS * (weightRS / weightLS), hkSimdReal::getConstant<HK_QUADREAL_1>() - (hkSimdReal::getConstant<HK_QUADREAL_1>() - alphaS) * (weightLS / weightRS));
            hkSimdReal weightTmp = (hkSimdReal::getConstant<HK_QUADREAL_1>() - alphaTmp) * weightLS + alphaTmp * weightRS;

            alphaOutS1.setSelect(wR_gt0, alphaTmp, hkSimdReal::getConstant<HK_QUADREAL_0>());
            weightOutS1.setSelect(wR_gt0, weightTmp, weightLS);
        }

        hkSimdReal alphaOutS2, weightOutS2;
        {
            // second col
            weightOutS2.setSelect(wR_gt0, weightRS, hkSimdReal::getConstant<HK_QUADREAL_0>());
            alphaOutS2.setSelect(wR_gt0, hkSimdReal::getConstant<HK_QUADREAL_1>(), alphaS);
        }

        hkSimdReal alphaOutS, weightOutS;
        {
            const hkVector4Comparison wL_gt0 = weightLS.greaterZero();
            alphaOutS.setSelect(wL_gt0, alphaOutS1, alphaOutS2);
            weightOutS.setSelect(wL_gt0, weightOutS1, weightOutS2);
        }

        alphaOutS.store<1>(&alphaOut);
        weightOutS.store<1>(&weightOut);
    }

    // Output alpha is input alpha * right weight, output weight is the left weight
    __forceinline void computeBlendFactorAndWeightsAdditive1(hkReal& alphaOut, hkReal& weightOut, hkReal alpha,
                                                             hkReal weightL, hkReal weightR)
    {
        alphaOut = alpha * weightR;
        weightOut = weightL;
    }

    // Linearly interpolates two quaternions, keeping polarity into account
    __forceinline void qlerp(hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR)
    {
        const hkSimdReal dot = srcL.m_vec.dot<4>(srcR.m_vec);
        const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
        hkSimdReal beta; beta.setFlipSign(hkSimdReal::getConstant<HK_QUADREAL_1>() - alpha, dot.lessZero());
        hkQuaternion tmp;
        tmp.m_vec.setMul(alpha, srcR.m_vec);
        tmp.m_vec.addMul(beta, srcL.m_vec);
        dst = tmp;
    }
}

// Interpolates n hkQuaternion pairs with n weight pairs and a single alpha
void hkaBlender::blend(hkQuaternion* __restrict dst, hkReal* weightsOut, const hkQuaternion* __restrict srcL, const hkReal* weightsL,
                       const hkQuaternion* __restrict srcR, const hkReal* weightsR, const hkSimdReal& alphaIn, int n,
                       BLEND_MODE blendMode, ROTATION_MODE rotationMode)
{
    hkReal alpha;

    if (rotationMode == SLERP)
    {
        // SLERP
        switch (blendMode)
        {
        case NORMAL:
            for (int i = 0; i < n; i++)
            {
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkSimdReal a; a.setFromFloat(alpha);
                dst[i].setSlerp(srcL[i], srcR[i], a);
            }
            break;

        case ADDITIVE:
            for (int i = 0; i < n; i++)
            {
                hkQuaternion comp;
                comp.setMul(srcL[i], srcR[i]);
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkSimdReal a; a.setFromFloat(alpha);
                dst[i].setSlerp(srcL[i], comp, a);
            }
            break;

        case SUBTRACTIVE:
            for (int i = 0; i < n; i++)
            {
                hkQuaternion comp;
                comp.setMulInverse(srcL[i], srcR[i]);
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkSimdReal a; a.setFromFloat(alpha);
                dst[i].setSlerp(srcL[i], comp, a);
            }
            break;
        }
    }
    else
    {
        // LERP
        switch (blendMode)
        {
        case NORMAL:
            for (int i = 0; i < n; i++)
            {
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkaIndividualBlenderUtilities::qlerp(dst[i], srcL[i], srcR[i], alpha);
            }
            break;

        case ADDITIVE:
            for (int i = 0; i < n; i++)
            {
                hkQuaternion comp;
                comp.setMul(srcL[i], srcR[i]);
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkaIndividualBlenderUtilities::qlerp(dst[i], srcL[i], comp, alpha);
            }
            break;

        case SUBTRACTIVE:
            for (int i = 0; i < n; i++)
            {
                hkQuaternion comp;
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                comp.setMulInverse(srcL[i], srcR[i]);
                hkaIndividualBlenderUtilities::qlerp(dst[i], srcL[i], comp, alpha);
            }
            break;
        }
    }
}
}   // namespace ns_hkaBlender_blend_hkaBlender_6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14201c8f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSimdReal_0")
#pragma push_macro("hkSimdReal_1")
namespace ns_hkaBlender_blend_hkaBlender_7 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// hkMathHeaderConstantDefinitions.h (Havok 2014.1)
#define hkSimdReal_0 (hkSimdReal::getConstant<HK_QUADREAL_0>())
#define hkSimdReal_1 (hkSimdReal::getConstant<HK_QUADREAL_1>())

// hkaAnimationBinding.h (Havok 2014.1 Animation)
namespace hkaAnimationBinding
{
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2,
	};
}

// hkaAdditiveAnimationUtility.h / .inl (Havok 2014.1 Animation)
class hkaAdditiveAnimationUtility
{
	public:
		template<hkaAnimationBinding::BlendHint>
		static void applyAdditiveTransform( const hkQsTransform& poseTransform, const hkQsTransform& additiveTransform, hkQsTransform& resultOut );
};

template <hkaAnimationBinding::BlendHint B>
void __forceinline hkaAdditiveAnimationUtility::applyAdditiveTransform( const hkQsTransform& poseTransform, const hkQsTransform& additiveTransform, hkQsTransform& resultOut )
{
	switch (B)
	{
	case hkaAnimationBinding::ADDITIVE:
		{
			resultOut.setMul( poseTransform, additiveTransform );
			break;
		}
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		{
			resultOut.setMul( additiveTransform, poseTransform );
			break;
		}
	default:
		{
		}
	}
}

// hkaBlender.h (Havok 2014.1 Animation)
namespace hkaBlender
{
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	enum ROTATION_MODE
	{
		LERP = 0,
		SLERP = 1
	};

	void blend( hkQsTransform* __restrict dstOut, hkReal* __restrict weightsOut, const hkQsTransform* __restrict srcL, const hkReal* __restrict weightL, const hkQsTransform* __restrict srcR, const hkReal* __restrict weightR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode );
}

// hkaIndividualBlenderUtils.inl (Havok 2014.1 Animation)
namespace hkaIndividualBlenderUtilities
{
	__forceinline void computeBlendFactorAndWeights1(
		hkReal& alphaOut, hkReal& weightOut,
		const hkReal alpha,
		const hkReal weightL, const hkReal weightR )
	{
		const hkSimdReal alphaS = hkSimdReal::fromFloat(alpha);
		const hkSimdReal weightLS = hkSimdReal::fromFloat(weightL);
		const hkSimdReal weightRS = hkSimdReal::fromFloat(weightR);

		const hkVector4Comparison wR_gt0 = weightRS.greaterZero();

		hkSimdReal alphaOutS1, weightOutS1;
		{
			// first col
			const hkVector4Comparison L_gt_R = weightLS.greater(weightRS);
			hkSimdReal alphaTmp; alphaTmp.setSelect(L_gt_R, alphaS * ( weightRS / weightLS ), hkSimdReal_1 - ( hkSimdReal_1 - alphaS ) * ( weightLS / weightRS ));
			hkSimdReal weightTmp = ( hkSimdReal_1 - alphaTmp ) * weightLS + alphaTmp * weightRS;

			alphaOutS1.setSelect(wR_gt0, alphaTmp, hkSimdReal_0);
			weightOutS1.setSelect(wR_gt0, weightTmp, weightLS);
		}

		hkSimdReal alphaOutS2, weightOutS2;
		{
			// second col
			weightOutS2.setSelect(wR_gt0, weightRS, hkSimdReal_0);
			alphaOutS2.setSelect(wR_gt0, hkSimdReal_1, alphaS);
		}

		hkSimdReal alphaOutS, weightOutS;
		{
			const hkVector4Comparison wL_gt0 = weightLS.greaterZero();
			alphaOutS.setSelect(wL_gt0, alphaOutS1, alphaOutS2);
			weightOutS.setSelect(wL_gt0, weightOutS1, weightOutS2);
		}

		alphaOutS.store<1>(&alphaOut);
		weightOutS.store<1>(&weightOut);
	}

	__forceinline void computeBlendFactorAndWeightsAdditive1(
		hkReal& alphaOut, hkReal& weightOut,
		hkReal alpha, hkReal weightL, hkReal weightR )
	{
		// Output alpha is input alpha * right weights
		alphaOut = alpha * weightR;

		// Output weights are the same as the left weights
		weightOut = weightL;
	}

	__forceinline void qlerp( hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR )
	{
		const hkSimdReal dot = srcL.m_vec.dot<4>( srcR.m_vec );
		const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
		hkSimdReal beta; beta.setFlipSign(hkSimdReal_1 - alpha, dot.lessZero());
		hkQuaternion tmp;
		tmp.m_vec.setMul( alpha, srcR.m_vec );
		tmp.m_vec.addMul( beta, srcL.m_vec );
		dst = tmp;
	}
}

// hkaIndividualBlender.inl (Havok 2014.1 Animation)
// src: PC_PDB_2019 0x14201c8f0
void hkaBlender::blend( hkQsTransform* __restrict dst, hkReal* weightsOut,const hkQsTransform* __restrict srcL, const hkReal* weightsL, const hkQsTransform* __restrict srcR, const hkReal* weightsR, const hkSimdReal& alphaIn, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode )
{
	hkReal alpha;
	hkQsTransform const* __restrict srcLPtr = srcL;
	hkQsTransform const* __restrict srcRPtr = srcR;
	hkQsTransform* __restrict dstPtr = dst;
	hkReal const* weightsLPtr = weightsL;
	hkReal const* weightsRPtr = weightsR;
	hkReal* weightsOutPtr = weightsOut;

	if ( rotationMode == SLERP )
	{
		// SLERP
		switch ( blendMode )
		{
		case NORMAL:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, a);
				dstPtr->m_rotation.setSlerp( srcLPtr->m_rotation, srcRPtr->m_rotation, a );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, srcRPtr->m_scale, a );
			}
			break;

		case ADDITIVE:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkQsTransform comp;
				hkaAdditiveAnimationUtility::applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( *srcLPtr, *srcRPtr, comp );
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, a);
				dstPtr->m_rotation.setSlerp( srcLPtr->m_rotation, comp.m_rotation, a );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, comp.m_scale, a );
			}
			break;

		case SUBTRACTIVE:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkQsTransform comp;
				comp.setMulMulInverse( *srcLPtr, *srcRPtr );
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, a);
				dstPtr->m_rotation.setSlerp( srcLPtr->m_rotation, comp.m_rotation, a );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, comp.m_scale, a );
			}
			break;
		}
	}
	else
	{
		// LERP
		switch ( blendMode )
		{
		case NORMAL:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, a);
				hkaIndividualBlenderUtilities::qlerp( dstPtr->m_rotation, srcLPtr->m_rotation, srcRPtr->m_rotation, alpha );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, srcRPtr->m_scale, a );
			}
			break;

		case ADDITIVE:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkQsTransform comp;
				hkaAdditiveAnimationUtility::applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( *srcLPtr, *srcRPtr, comp );
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, a);
				hkaIndividualBlenderUtilities::qlerp( dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, comp.m_scale, a );
			}
			break;

		case SUBTRACTIVE:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkQsTransform comp;
				comp.setMulMulInverse( *srcLPtr, *srcRPtr );
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, a);
				hkaIndividualBlenderUtilities::qlerp( dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, comp.m_scale, a );
			}
			break;
		}
	}
}
}   // namespace ns_hkaBlender_blend_hkaBlender_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSimdReal_0")
#pragma pop_macro("hkSimdReal_1")

// @f4 0x14201d770
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaBlender_mul_hkQuaternionf_hkQuaternionf_hkQuaternionf_int {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkaBlender
{
// src: PC_PDB_2019 0x14201d770
void mul(hkQuaternionf* __restrict dst, const hkQuaternionf* __restrict srcL, const hkQuaternionf* __restrict srcR, int n)
{
    for (int index = 0; index < n; ++index)
    {
        dst[index].setMul(srcL[index], srcR[index]);
    }
}
}
}   // namespace ns_hkaBlender_mul_hkQuaternionf_hkQuaternionf_hkQuaternionf_int
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14201d820
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_mul_hkQsTransformf_hkQsTransformf_hkQsTransformf_int {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
void mul(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201d820
void hkaBlender::mul(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i].setMul(srcL[i], srcR[i]);
}
}   // namespace ns_hkaBlender_mul_hkQsTransformf_hkQsTransformf_hkQsTransformf_int
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201d9f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_mulInv {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
void mulInv(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201d9f0
void hkaBlender::mulInv(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i].setMulMulInverse(srcL[i], srcR[i]);
}
}   // namespace ns_hkaBlender_mulInv
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
