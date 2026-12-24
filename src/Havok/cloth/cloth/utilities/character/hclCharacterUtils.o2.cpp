// Functions of Havok/cloth/cloth/utilities/character/hclCharacterUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dde820
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclCharacterUtils_calculateWorldDelta_hkQsTransformf_hkQsTransformf_float_float_hkQsTransformf {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclCharacterUtils {
    static void _calculateWorldDelta(hkQsTransformf& worldFromOldModelTransform,
        hkQsTransformf& worldFromNewModelTransform, float blendAmountTranslation,
        float blendAmountRotation, hkQsTransformf& worldDeltaOut);
};

// src: PC_PDB_2019 0x141dde820
void hclCharacterUtils::_calculateWorldDelta(hkQsTransformf& worldFromOldModelTransform,
    hkQsTransformf& worldFromNewModelTransform, float blendAmountTranslation,
    float blendAmountRotation, hkQsTransformf& worldDeltaOut)
{
    hkQsTransformf oldModelFromWorld;
    oldModelFromWorld.setInverse(worldFromOldModelTransform);
    hkQsTransformf delta;
    delta.setMul(oldModelFromWorld, worldFromNewModelTransform);

    hkQsTransformf blendDelta;
    blendDelta.setIdentity();
    blendDelta.m_translation.setMul(hkSimdFloat32(blendAmountTranslation), delta.m_translation);
    if (delta.m_rotation.hasValidAxis()) {
        hkVector4f axis;
        delta.m_rotation.getAxis(axis);
        hkQuaternionf newRotation;
        newRotation.setAxisAngle(axis, blendAmountRotation * delta.m_rotation.getAngle());
        blendDelta.m_rotation = newRotation;
    }
    __declspec(align(16)) float D[16];
    blendDelta.get4x4ColumnMajor(D);
    hkQsTransformf worldFromBlendedModel;
    worldFromBlendedModel.setMul(worldFromOldModelTransform, blendDelta);
    worldDeltaOut.setMul(worldFromBlendedModel, oldModelFromWorld);
}
}   // namespace ns_hclCharacterUtils_calculateWorldDelta_hkQsTransformf_hkQsTransformf_float_float_hkQsTransformf
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dded60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclCharacterUtils_calculateWorldDelta_hkQsTransformf_hkQsTransformf_hkQsTransformf {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hclCharacterUtils {
public:
    static void _calculateWorldDelta(const hkQsTransformf& worldFromOldModelTransform,
                                     const hkQsTransformf& worldFromNewModelTransform, hkQsTransformf& worldDeltaOut);
};

// src: PC_PDB_2019 0x141dded60
void hclCharacterUtils::_calculateWorldDelta(const hkQsTransformf& worldFromOldModelTransform,
                                             const hkQsTransformf& worldFromNewModelTransform,
                                             hkQsTransformf& worldDeltaOut) {
    hkQsTransformf oldModelFromWorld;
    oldModelFromWorld.setInverse(worldFromOldModelTransform);
    worldDeltaOut.setMul(worldFromNewModelTransform, oldModelFromWorld);
}
}   // namespace ns_hclCharacterUtils_calculateWorldDelta_hkQsTransformf_hkQsTransformf_hkQsTransformf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
