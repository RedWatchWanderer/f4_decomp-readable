// Functions of game/interface/hud/XPChangeData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140ae5790  game/interface/hud/XPChangeData.cpp:32
struct TargetStruct
{
    uint32_t PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    uint8_t SyncedXP;
};

extern "C" bool XPChangeData_operator_eq(TargetStruct* self, TargetStruct* arRHS)
{
    if (self->PlayerLevel == arRHS->PlayerLevel)
    {
        if (self->InitialExperiencePoints == arRHS->InitialExperiencePoints)
        {
            if (self->ExperiencePointsAdded == arRHS->ExperiencePointsAdded)
            {
                if (self->SyncedXP == arRHS->SyncedXP)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
