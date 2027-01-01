#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;
extern SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime;

class CombatBehaviorContextChargingMovement
{
public:
    uint64_t spAimController, spTargetLocation, unk10, spChargeTargetLocation, unk20, spPriorityTarget, unk30, unk38;
    uint64_t unk40, unk48;
    float fTimeNearTargetWithoutHitting;   // 0x50
    bool bKeepTryingToFlipThrow;
    float CalcTooLongWithoutHittingChance() const;
};

// src: reasoned name (the chance of the combat behavior tree node "Charging Close Movement (Too Long Without Hitting Target)"; reads fCombatChargingGoCloseIfNotHittingTime)
float CombatBehaviorContextChargingMovement::CalcTooLongWithoutHittingChance() const
{
    if (bKeepTryingToFlipThrow || fCombatChargingGoCloseIfNotHittingTime.Float() > fTimeNearTargetWithoutHitting)
        return 0.0f;
    return 1.0f;
}
