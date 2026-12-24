// Functions of gamebryo/corelibs/nianimation/NiBezPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c4c140
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiBezPosKey_Interpolate {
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
class NiBezPosKey : public NiPosKey
{
protected:
    NiPoint3 inTangent;         // 0x10
    NiPoint3 firstCoefficient;  // 0x1c
    NiPoint3 secondCoefficient; // 0x28
    NiPoint3 thirdCoefficient;  // 0x34
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiBezPosKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* /*endKey*/, void* result)
{
    const NiBezPosKey& start = *static_cast<const NiBezPosKey*>(startKey);
    *static_cast<NiPoint3*>(result) = ((start.thirdCoefficient * fraction + start.secondCoefficient) * fraction + start.firstCoefficient) * fraction + start.position;
}
}   // namespace ns_NiBezPosKey_Interpolate
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
