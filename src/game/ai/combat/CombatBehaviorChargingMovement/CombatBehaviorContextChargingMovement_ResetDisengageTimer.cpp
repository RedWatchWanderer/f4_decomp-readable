#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;
extern SettingT<GameSettingCollection> fCombatChargingAllowDisengageDelay;
extern float AITimer_fTimer;   // the present time

class CombatBehaviorContextChargingMovement
{
public:
    uint64_t spAimController, spTargetLocation, unk10, spChargeTargetLocation, unk20, spPriorityTarget, unk30, unk38;
    float AllowChargeRoar_fTimeStamp;
    float AllowDisengage;   // 0x44
    void DelayDisengage();
};

// src: reasoned name (starts the wait given by the setting fCombatChargingAllowDisengageDelay)
void CombatBehaviorContextChargingMovement::DelayDisengage()
{
    AllowDisengage = fCombatChargingAllowDisengageDelay.Float() + AITimer_fTimer;
}
