// Functions of game/interface/hud/HUDNotificationEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a64350  game/interface/hud/HUDNotificationEvents.cpp:39
struct TargetStruct
{
    uint32_t XPAmount;
    float ProgressPercent;
    uint8_t ShowLevelUp;
    uint8_t SyncedXP;
};

extern "C" bool ExperienceMeterDisplayData_operator_eq(TargetStruct* self, TargetStruct* arRHS)
{
    if (self->XPAmount == arRHS->XPAmount)
    {
        if (self->ProgressPercent == arRHS->ProgressPercent)
        {
            if (self->ShowLevelUp == arRHS->ShowLevelUp)
            {
                if (self->SyncedXP != 0)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

// @f4 0x140a64420  game/interface/hud/HUDNotificationEvents.cpp:68
extern "C" bool XPChangeData_operator_eq(void* self, void* other);

struct Cls {
    uint8_t unk00[0x10];
    float FinalExperiencePoints;
    float CurrentLevelThreshhold;
    float NextLevelThresshold;
    float PointsInThisLevel;
    float InitialLevelProgress;
    float FinalLevelProgress;
};

extern "C" bool ExperienceModelData_operator_eq(Cls* self, Cls* arRHS)
{
    if (XPChangeData_operator_eq(self, arRHS) &&
        self->FinalExperiencePoints == arRHS->FinalExperiencePoints &&
        self->CurrentLevelThreshhold == arRHS->CurrentLevelThreshhold &&
        self->NextLevelThresshold == arRHS->NextLevelThresshold &&
        self->PointsInThisLevel == arRHS->PointsInThisLevel &&
        self->InitialLevelProgress == arRHS->InitialLevelProgress &&
        self->FinalLevelProgress == arRHS->FinalLevelProgress) {
        return true;
    }
    return false;
}
