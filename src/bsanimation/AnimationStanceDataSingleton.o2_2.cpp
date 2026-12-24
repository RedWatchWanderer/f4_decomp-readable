// Functions of bsanimation/AnimationStanceDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc680
namespace ns_atexit_AnimationStanceDBDataNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationStanceDBDataNameSC;
void BSFixedString_dtor(void *object);

void atexit_AnimationStanceDBDataNameSC() { BSFixedString_dtor(&AnimationStanceDBDataNameSC); }
}   // namespace ns_atexit_AnimationStanceDBDataNameSC

// @f4 0x142bfc690
namespace ns_atexit_BSTSingletonImplicit_instance_AnimationStanceDataSingleton {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_AnimationStanceDataSingleton;
void BSTScatterTableBase_dtor_AnimationStanceDataSingleton(void *object);

void atexit_BSTSingletonImplicit_instance_AnimationStanceDataSingleton() { BSTScatterTableBase_dtor_AnimationStanceDataSingleton(&instance_at_8_AnimationStanceDataSingleton); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_AnimationStanceDataSingleton

// @f4 0x142bfc6a0
namespace ns_atexit_registerAnimationStanceDataSingletonDBData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSAnimationDBData_vftable;
extern void* registerAnimationStanceDataSingletonDBData;

void atexit_registerAnimationStanceDataSingletonDBData()
{
    registerAnimationStanceDataSingletonDBData = &IBSTCreator_BSAnimationDBData_vftable;
}
}   // namespace ns_atexit_registerAnimationStanceDataSingletonDBData
