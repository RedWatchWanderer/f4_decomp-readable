// Functions of gamebryo/corelibs/nianimation/NiStepPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c518f0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiStepPosKey_InterpolateD1 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiPosKey : public NiAnimationKey
{
protected:
    NiPoint3 position;  // 0x04
};
class NiStepPosKey : public NiPosKey
{
protected:
    static void InterpolateD1(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (InterpolateD1 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepPosKey::InterpolateD1(float /*fraction*/, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    *static_cast<NiPoint3*>(result) = static_cast<const NiStepPosKey*>(startKey)->position - static_cast<const NiStepPosKey*>(endKey)->position;
}
}   // namespace ns_NiStepPosKey_InterpolateD1
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
