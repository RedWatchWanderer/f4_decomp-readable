// Functions of bsanimation/AnimationSpeedInformationUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils

// @f4 0x142ae1f60
namespace ns_init_DEG_15_AnimationSpeedInformationUtils {
extern float DEG_1_AnimationSpeedInformationUtils;
extern float DEG_15_AnimationSpeedInformationUtils;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationSpeedInformationUtils()
{
    DEG_15_AnimationSpeedInformationUtils = DEG_1_AnimationSpeedInformationUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationSpeedInformationUtils

// @f4 0x142ae1f80
namespace ns_init_DEG_1_AnimationSpeedInformationUtils {
extern float DEG_TO_RAD_AnimationSpeedInformationUtils;
extern float DEG_1_AnimationSpeedInformationUtils;

void init_DEG_1_AnimationSpeedInformationUtils()
{
    DEG_1_AnimationSpeedInformationUtils = DEG_TO_RAD_AnimationSpeedInformationUtils;
}
}   // namespace ns_init_DEG_1_AnimationSpeedInformationUtils

// @f4 0x142ae1fa0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSpeedInformationUtils {
extern unsigned char EmptyIdentifierSC_AnimationSpeedInformationUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSpeedInformationUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AnimationSpeedInformationUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSpeedInformationUtils

// @f4 0x142ae1fb0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationUtils {
extern float DEG_15_AnimationSpeedInformationUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationUtils = DEG_15_AnimationSpeedInformationUtils;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationUtils
