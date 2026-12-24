// Functions of bsanimation/AnimationStanceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0be0
namespace ns_init_AnimationStanceDataType_AnimationBoneTransform {
class BSFixedString;
extern BSFixedString AnimationStanceDataType_AnimationBoneTransform;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_AnimationStanceDataType_AnimationBoneTransform();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "AnimationBoneTransform" string literal.
void InitializeAnimationBoneTransformFixedString()
{
    BSFixedString_ctor_char(&AnimationStanceDataType_AnimationBoneTransform, "AnimationBoneTransform");
    atexit_atonexit(atexit_AnimationStanceDataType_AnimationBoneTransform);
}
}   // namespace ns_init_AnimationStanceDataType_AnimationBoneTransform

// @f4 0x142ae0c10
namespace ns_init_AnimationStanceDataType_NiPoint3 {
class BSFixedString;
extern BSFixedString AnimationStanceDataType_NiPoint3;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_AnimationStanceDataType_NiPoint3();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "NiPoint3" string literal.
void InitializeNiPoint3FixedString()
{
    BSFixedString_ctor_char(&AnimationStanceDataType_NiPoint3, "NiPoint3");
    atexit_atonexit(atexit_AnimationStanceDataType_NiPoint3);
}
}   // namespace ns_init_AnimationStanceDataType_NiPoint3
