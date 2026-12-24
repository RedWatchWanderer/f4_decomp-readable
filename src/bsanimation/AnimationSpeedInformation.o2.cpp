// Functions of bsanimation/AnimationSpeedInformation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0d00
namespace ns_init_DEG_120_AnimationSpeedInformation {
extern float DEG_1_AnimationSpeedInformation;
extern float DEG_120_AnimationSpeedInformation;

// Derives one global setting from another at startup.
void init_DEG_120_AnimationSpeedInformation()
{
    DEG_120_AnimationSpeedInformation = DEG_1_AnimationSpeedInformation * 120.0f;
}
}   // namespace ns_init_DEG_120_AnimationSpeedInformation

// @f4 0x142ae0d20
namespace ns_init_DEG_15_AnimationSpeedInformation {
extern float DEG_1_AnimationSpeedInformation;
extern float DEG_15_AnimationSpeedInformation;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationSpeedInformation()
{
    DEG_15_AnimationSpeedInformation = DEG_1_AnimationSpeedInformation * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationSpeedInformation

// @f4 0x142ae0d40
namespace ns_init_DEG_1_AnimationSpeedInformation {
extern float DEG_TO_RAD_AnimationSpeedInformation;
extern float DEG_1_AnimationSpeedInformation;

void init_DEG_1_AnimationSpeedInformation()
{
    DEG_1_AnimationSpeedInformation = DEG_TO_RAD_AnimationSpeedInformation;
}
}   // namespace ns_init_DEG_1_AnimationSpeedInformation

// @f4 0x142ae0d60
namespace ns_init_DEG_90_AnimationSpeedInformation {
extern float DEG_1_AnimationSpeedInformation;
extern float DEG_90_AnimationSpeedInformation;

// Derives one global setting from another at startup.
void init_DEG_90_AnimationSpeedInformation()
{
    DEG_90_AnimationSpeedInformation = DEG_1_AnimationSpeedInformation * 90.0f;
}
}   // namespace ns_init_DEG_90_AnimationSpeedInformation

// @f4 0x142ae0d80
namespace ns_init_fMaxDirectionAngleDifferenceToConsiderForSpeedSC {
extern float DEG_90_AnimationSpeedInformation;
extern float fMaxDirectionAngleDifferenceToConsiderForSpeedSC_AnimationSpeedInformation;

void init_fMaxDirectionAngleDifferenceToConsiderForSpeedSC()
{
    fMaxDirectionAngleDifferenceToConsiderForSpeedSC_AnimationSpeedInformation = DEG_90_AnimationSpeedInformation;
}
}   // namespace ns_init_fMaxDirectionAngleDifferenceToConsiderForSpeedSC

// @f4 0x142ae0da0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformation {
extern float DEG_15_AnimationSpeedInformation;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformation;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformation()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformation = DEG_15_AnimationSpeedInformation;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformation
