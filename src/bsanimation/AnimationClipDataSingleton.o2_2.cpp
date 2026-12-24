// Functions of bsanimation/AnimationClipDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton

// @f4 0x142bfc0c0
namespace ns_atexit_SingleAnimationFilenameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SingleAnimationFilenameSC_AnimationClipDataSingleton;
void BSFixedString_dtor(void *object);

void atexit_SingleAnimationFilenameSC() { BSFixedString_dtor(&SingleAnimationFilenameSC_AnimationClipDataSingleton); }
}   // namespace ns_atexit_SingleAnimationFilenameSC

// @f4 0x142bfc0d0
namespace ns_atexit_SubgraphClipDataDBDataNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SubgraphClipDataDBDataNameSC;
void BSFixedString_dtor(void *object);

void atexit_SubgraphClipDataDBDataNameSC() { BSFixedString_dtor(&SubgraphClipDataDBDataNameSC); }
}   // namespace ns_atexit_SubgraphClipDataDBDataNameSC

// @f4 0x142bfc0e0
namespace ns_atexit_registerASubgraphAndOffsetDBData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSAnimationDBData_vftable;
extern void* registerASubgraphAndOffsetDBData;

void atexit_registerASubgraphAndOffsetDBData()
{
    registerASubgraphAndOffsetDBData = &IBSTCreator_BSAnimationDBData_vftable;
}
}   // namespace ns_atexit_registerASubgraphAndOffsetDBData
