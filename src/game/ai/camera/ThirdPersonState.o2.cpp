// Functions of game/ai/camera/ThirdPersonState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141254790
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ThirdPersonState_GetSideCastPosition {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;
class bhkWorld;

namespace CameraCaster {
    bool Pick(bhkWorld* apWorld, const NiPoint3& arOrigin, NiPoint3& arEnd, Actor*& arpHitActor, float afRadius);
}

extern volatile float real_3e99999a;   // power armor side cast blend
extern volatile float real_3f000000;   // side cast blend
extern float real_41800000;   // side cast radius

class ThirdPersonState {
public:
    void GetSideCastPosition(NiPoint3& arSideOffset, NiPoint3& arCasterOrigin, const NiPoint3& arCasterEnd, bhkWorld* apWorld, bool aInPowerArmor, bool aUseScreenSpaceMovement);
};

// src: PC_PDB_2019 0x141254790
void ThirdPersonState::GetSideCastPosition(NiPoint3& arSideOffset, NiPoint3& arCasterOrigin, const NiPoint3& arCasterEnd, bhkWorld* apWorld, bool aInPowerArmor, bool aUseScreenSpaceMovement)
{
    const NiPoint3 kDiff = arCasterOrigin - arCasterEnd;
    const float fBlend = aInPowerArmor ? real_3e99999a : real_3f000000;
    Actor* unusedActor = 0;
    NiPoint3 sideCastEndPoint;
    sideCastEndPoint.z = kDiff.z * fBlend + arCasterEnd.z;
    sideCastEndPoint.y = kDiff.y * fBlend + arCasterEnd.y;
    sideCastEndPoint.x = kDiff.x * fBlend + arCasterEnd.x;
    const NiPoint3 kCastEnd = sideCastEndPoint;
    if (CameraCaster::Pick(apWorld, arCasterOrigin, sideCastEndPoint, unusedActor, real_41800000) && !aUseScreenSpaceMovement)
        arSideOffset = sideCastEndPoint - kCastEnd;
    arCasterOrigin = sideCastEndPoint;
}
}   // namespace ns_ThirdPersonState_GetSideCastPosition
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
