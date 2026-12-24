// Functions of bsanimation/AnimationSpeedInformationSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationSingleton

// @f4 0x142bfc480
namespace ns_atexit_AnimationSpeedInformationDBDataNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationSpeedInformationDBDataNameSC;
void BSFixedString_dtor(void *object);

void atexit_AnimationSpeedInformationDBDataNameSC() { BSFixedString_dtor(&AnimationSpeedInformationDBDataNameSC); }
}   // namespace ns_atexit_AnimationSpeedInformationDBDataNameSC

// @f4 0x142bfc490
namespace ns_atexit_registerAnimationSpeedInformationDBData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSAnimationDBData_vftable;
extern void* registerAnimationSpeedInformationDBData;

void atexit_registerAnimationSpeedInformationDBData()
{
    registerAnimationSpeedInformationDBData = &IBSTCreator_BSAnimationDBData_vftable;
}
}   // namespace ns_atexit_registerAnimationSpeedInformationDBData
