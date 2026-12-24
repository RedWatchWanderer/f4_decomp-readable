// Functions of bsanimation/AnimationStanceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc6b0
namespace ns_atexit_AnimationStanceDataType_AnimationBoneTransform {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationStanceDataType_AnimationBoneTransform;
void BSFixedString_dtor(void *object);

void atexit_AnimationStanceDataType_AnimationBoneTransform() { BSFixedString_dtor(&AnimationStanceDataType_AnimationBoneTransform); }
}   // namespace ns_atexit_AnimationStanceDataType_AnimationBoneTransform

// @f4 0x142bfc6c0
namespace ns_atexit_AnimationStanceDataType_NiPoint3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationStanceDataType_NiPoint3;
void BSFixedString_dtor(void *object);

void atexit_AnimationStanceDataType_NiPoint3() { BSFixedString_dtor(&AnimationStanceDataType_NiPoint3); }
}   // namespace ns_atexit_AnimationStanceDataType_NiPoint3

// @f4 0x142bfc6d0
namespace ns_atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_AnimationBoneTransform {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IAnimationStanceData_vftable;
extern void* registerAnimationStanceData_AnimationBoneTransform;

void atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_AnimationBoneTransform()
{
    registerAnimationStanceData_AnimationBoneTransform = &IBSTCreator_IAnimationStanceData_vftable;
}
}   // namespace ns_atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_AnimationBoneTransform

// @f4 0x142bfc6e0
namespace ns_atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_NiPoint3 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IAnimationStanceData_vftable;
extern void* registerAnimationStanceData_NiPoint3;

void atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_NiPoint3()
{
    registerAnimationStanceData_NiPoint3 = &IBSTCreator_IAnimationStanceData_vftable;
}
}   // namespace ns_atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_NiPoint3
