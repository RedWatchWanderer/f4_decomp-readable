#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;
extern SettingT<GameSettingCollection> fCombatChargingChargePastRoarChance;
extern float AITimer_fTimer;   // the present time

class CombatBehaviorContextChargingMovement
{
public:
    uint64_t spAimController, spTargetLocation, unk10, spChargeTargetLocation, unk20, spPriorityTarget, unk30, unk38;
    float AllowChargeRoar;   // 0x40
    float CalcChargePastRoarChance() const;
};

// src: reasoned name (the chance of the combat behavior tree node "Potential Roar (Before Charge)"; reads fCombatChargingChargePastRoarChance)
float CombatBehaviorContextChargingMovement::CalcChargePastRoarChance() const
{
    if (!(AllowChargeRoar - AITimer_fTimer > 0.0f))
        return fCombatChargingChargePastRoarChance.Float();
    return 0.0f;
}
