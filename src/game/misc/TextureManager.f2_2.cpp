// Functions of game/misc/TextureManager in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140d6a5b0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_GetDesiredDegradeLevel {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct PlayerCharacter
{
    uint8_t pad00[0xe00];
    uint8_t flags; // 0xe00
};

struct PlayerSmartPtr
{
    PlayerCharacter* pPlayer;

    PlayerCharacter* operator->() const
    {
        return pPlayer;
    }

    operator bool() const
    {
        return pPlayer != 0;
    }
};

extern PlayerSmartPtr pPlayer_2;
extern NiPoint3 TextureUpdateStage_WorldCenter;
extern float fLevelDistancesDegrade_2[2]; // fLevelDistancesDegrade

// src: PC_PDB_2019 0x140d6a5b0
unsigned int GetDesiredDegradeLevel(const NiPoint3& arLocation, float afAdditionalRadius)
{
    unsigned int uiLevel = 0;
    if (pPlayer_2 && (pPlayer_2->flags & 0x10) != 0)
        return uiLevel + 2;

    float fDistance = (arLocation - TextureUpdateStage_WorldCenter).Length() - afAdditionalRadius;

    const float* pfThreshold = fLevelDistancesDegrade_2;
    do
    {
        if (!(fDistance > *pfThreshold))
            break;
        ++uiLevel;
        pfThreshold = pPlayer_2 ? pfThreshold + 1 : pfThreshold + 1; // Q14:
    } while (uiLevel < 2);
    return uiLevel;
}
}   // namespace ns_GetDesiredDegradeLevel
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
