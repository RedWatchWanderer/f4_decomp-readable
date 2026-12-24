// Functions of Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14200b560
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace ns_GetFwdPlaneAngleToTarget {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: Havok SDK constant names, with addresses from this build.
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatOne
#undef hkSse_piOver2
#undef hkSse_signMask

namespace
{

// src: PC_PDB_2019 0x14200b560
float GetFwdPlaneAngleToTarget(const hkVector4f& arBoneFwdMSC,
    const hkVector4f& arBoneUpMSC, const hkVector4f& arBoneSideMSC,
    const hkVector4f& arVecToTargetMSC)
{
    // Project the target direction onto the plane perpendicular to the bone's up axis.
    hkVector4f planarTarget;
    planarTarget.setSubMul(arVecToTargetMSC, arBoneUpMSC, arVecToTargetMSC.dot<3>(arBoneUpMSC));
    planarTarget.normalize<3>();

    float angle = hkMath::acos(arBoneFwdMSC.dot<3>(planarTarget).getReal());
    if (arBoneSideMSC.dot<3>(planarTarget).getReal() > 0.0f)
        angle = -angle;
    return angle;
}

}
}   // namespace ns_GetFwdPlaneAngleToTarget
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")
