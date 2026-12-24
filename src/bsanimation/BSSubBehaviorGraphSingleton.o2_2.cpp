// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae11f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton

// @f4 0x142ae1200
namespace ns_init_DEG_15_BSSubBehaviorGraphSingleton {
extern float DEG_1_BSSubBehaviorGraphSingleton;
extern float DEG_15_BSSubBehaviorGraphSingleton;

// Derives one global setting from another at startup.
void init_DEG_15_BSSubBehaviorGraphSingleton()
{
    DEG_15_BSSubBehaviorGraphSingleton = DEG_1_BSSubBehaviorGraphSingleton * 15.0f;
}
}   // namespace ns_init_DEG_15_BSSubBehaviorGraphSingleton

// @f4 0x142ae1220
namespace ns_init_DEG_1_BSSubBehaviorGraphSingleton {
extern float DEG_TO_RAD_BSSubBehaviorGraphSingleton;
extern float DEG_1_BSSubBehaviorGraphSingleton;

void init_DEG_1_BSSubBehaviorGraphSingleton()
{
    DEG_1_BSSubBehaviorGraphSingleton = DEG_TO_RAD_BSSubBehaviorGraphSingleton;
}
}   // namespace ns_init_DEG_1_BSSubBehaviorGraphSingleton

// @f4 0x142ae1240
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorGraphSingleton {
extern unsigned char EmptyIdentifierSC_BSSubBehaviorGraphSingleton[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorGraphSingleton()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSSubBehaviorGraphSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorGraphSingleton

// @f4 0x142ae1250
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton {
extern float DEG_15_BSSubBehaviorGraphSingleton;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton = DEG_15_BSSubBehaviorGraphSingleton;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton
