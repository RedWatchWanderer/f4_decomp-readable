// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x1409cbf70
namespace ns_PowerArmor_HandleActionPointsModified {
extern void* TESObjectREFR_pPlayerRefr;   // the object this applies to
extern float fPowerArmorPowerDrainPerActionPoint_uValue_str;   // the push scale

void PowerArmor_DrainPlayerBattery(float push);  // applies the push

// src: reasoned name. For that object only: when moving forward and the change is negative, applies a push against it.
void PowerArmor_HandleActionPointsModified(void* object, float forward, float change)
{
    if (object == TESObjectREFR_pPlayerRefr && forward > 0.0f && change < 0.0f) {
        PowerArmor_DrainPlayerBattery(-(fPowerArmorPowerDrainPerActionPoint_uValue_str * change));
    }
}
}   // namespace ns_PowerArmor_HandleActionPointsModified

// @f4 0x1409d06a0
namespace ns_CalculateLimbArmorDamage {
// addr: 0x1409d06a0

class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class ActorValue {
public:
    char pad000[0xa8];
    ActorValueInfo* pDamageResistance;  // +0xa8
};

class Actor {
public:
    char pad000[0x58];
    ActorValueOwner kValueOwner;  // +0x58
};

class HitData {
public:
    char pad000[0x94];
    float fTotalDamage;  // +0x94
};

class TESObjectARMO;
class ArmorInstanceData;

extern ActorValue& BSTSingletonImplicit_ActorValue_QInstance();
extern float GetArmorDamageResistance_HitData_TESObjectARMO_TESObjectARMO_InstanceData(const HitData& arHitData, TESObjectARMO& arArmorObj,
                           const ArmorInstanceData& arArmorInstance);

extern SettingT<GameSettingCollection> fPowerArmorLimbDamageFactor_2;
extern SettingT<GameSettingCollection> fPowerArmorLimbDamageBase_2;
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorFactor_2;
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorBase_2;
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorDmgReductionExp_2;
extern SettingT<GameSettingCollection> fPowerArmorLimbMinDamageReduction_2;
extern SettingT<GameSettingCollection> fPowerArmorLimbMaxDamageReduction_2;

// src: public symbol name, PC_PDB_2019 0x1409d06a0
// CalculateLimbArmorDamage(arHitActor, arHitData, arArmorObj, arArmorInstance)
float CalculateLimbArmorDamage_Actor_HitData_TESObjectARMO_TESObjectARMO_InstanceData(Actor& arHitActor, const HitData& arHitData,
                    TESObjectARMO& arArmorObj, const ArmorInstanceData& arArmorInstance) {
    float fArmorResist = GetArmorDamageResistance_HitData_TESObjectARMO_TESObjectARMO_InstanceData(arHitData, arArmorObj, arArmorInstance);
    ActorValueInfo* pValueInfo = BSTSingletonImplicit_ActorValue_QInstance().pDamageResistance;
    float fResist = arHitActor.kValueOwner.GetActorValue(*pValueInfo) + fArmorResist;

    float fDamage = arHitData.fTotalDamage;
    float fDenom = fPowerArmorLimbArmorFactor_2.uValue.f * fResist + fPowerArmorLimbArmorBase_2.uValue.f;
    if (fDenom == 0.0f)
        fDenom = 1.0f;
    float fReduction =
        1.0f - powf((fPowerArmorLimbDamageFactor_2.uValue.f * fDamage + fPowerArmorLimbDamageBase_2.uValue.f) / fDenom, fPowerArmorLimbArmorDmgReductionExp_2.uValue.f);
    if (fResist != 0.0f) {
        if (fReduction > fPowerArmorLimbMaxDamageReduction_2.uValue.f)
            fReduction = fPowerArmorLimbMaxDamageReduction_2.uValue.f;
        else if (fReduction < fPowerArmorLimbMinDamageReduction_2.uValue.f)
            fReduction = fPowerArmorLimbMinDamageReduction_2.uValue.f;
        return (1.0f - fReduction) * arHitData.fTotalDamage;
    }
    return arHitData.fTotalDamage;
}
}   // namespace ns_CalculateLimbArmorDamage
