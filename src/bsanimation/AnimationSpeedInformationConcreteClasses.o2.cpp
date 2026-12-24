// Functions of bsanimation/AnimationSpeedInformationConcreteClasses in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0e30
namespace ns_init_CollectionAnimationSpeedContourNameSC {
class BSFixedString;

extern BSFixedString CollectionAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_CollectionAnimationSpeedContourNameSC();

// src: The initializer's string literal supplies the name.
void InitializeCollectionAnimationSpeedContourNameFixedString()
{
    BSFixedString_ctor_char(&CollectionAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses, "CollectionAnimationSpeedContourName");
    atexit_atonexit(atexit_CollectionAnimationSpeedContourNameSC);
}
}   // namespace ns_init_CollectionAnimationSpeedContourNameSC

// @f4 0x142ae0e60
namespace ns_init_DEG_15_AnimationSpeedInformationConcreteClasses {
extern float DEG_1_AnimationSpeedInformationConcreteClasses;
extern float DEG_15_AnimationSpeedInformationConcreteClasses;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationSpeedInformationConcreteClasses()
{
    DEG_15_AnimationSpeedInformationConcreteClasses = DEG_1_AnimationSpeedInformationConcreteClasses * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationSpeedInformationConcreteClasses

// @f4 0x142ae0e80
namespace ns_init_DEG_1_AnimationSpeedInformationConcreteClasses {
extern float DEG_TO_RAD_AnimationSpeedInformationConcreteClasses;
extern float DEG_1_AnimationSpeedInformationConcreteClasses;

void init_DEG_1_AnimationSpeedInformationConcreteClasses()
{
    DEG_1_AnimationSpeedInformationConcreteClasses = DEG_TO_RAD_AnimationSpeedInformationConcreteClasses;
}
}   // namespace ns_init_DEG_1_AnimationSpeedInformationConcreteClasses

// @f4 0x142ae0ea0
namespace ns_init_IndividualClipAnimationSpeedContourNameSC {
class BSFixedString;

extern BSFixedString IndividualClipAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IndividualClipAnimationSpeedContourNameSC();

// src: The initializer's string literal supplies the name.
void InitializeIndividualClipAnimationSpeedContourFixedString()
{
    BSFixedString_ctor_char(&IndividualClipAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses, "IndividualClipAnimationSpeedContour");
    atexit_atonexit(atexit_IndividualClipAnimationSpeedContourNameSC);
}
}   // namespace ns_init_IndividualClipAnimationSpeedContourNameSC

// @f4 0x142ae0ed0
namespace ns_init_SpeedSampledAnimationSpeedContourNameSC {
class BSFixedString;

extern BSFixedString SpeedSampledAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_SpeedSampledAnimationSpeedContourNameSC();

// src: The initializer's string literal supplies the name.
void InitializeSpeedSampledAnimationSpeedContourFixedString()
{
    BSFixedString_ctor_char(&SpeedSampledAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses, "SpeedSampledAnimationSpeedContour");
    atexit_atonexit(atexit_SpeedSampledAnimationSpeedContourNameSC);
}
}   // namespace ns_init_SpeedSampledAnimationSpeedContourNameSC

// @f4 0x142ae0f00
namespace ns_init_fDirectionAngleDifferenceToUseBinForSC {
extern float DEG_1_AnimationSpeedInformationConcreteClasses;
extern float fDirectionAngleDifferenceToUseBinForSC_AnimationSpeedInformationConcreteClasses;

void init_fDirectionAngleDifferenceToUseBinForSC()
{
    fDirectionAngleDifferenceToUseBinForSC_AnimationSpeedInformationConcreteClasses = DEG_1_AnimationSpeedInformationConcreteClasses;
}
}   // namespace ns_init_fDirectionAngleDifferenceToUseBinForSC

// @f4 0x142ae0f20
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationConcreteClasses {
extern float DEG_15_AnimationSpeedInformationConcreteClasses;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationConcreteClasses;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationConcreteClasses()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationConcreteClasses = DEG_15_AnimationSpeedInformationConcreteClasses;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationConcreteClasses
