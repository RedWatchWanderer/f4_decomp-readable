// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include "ActorValueOwner.h"

// @f4 0x1409cbf70  game/ai/PowerArmor.cpp:1705
class TESObjectREFR;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the object this applies to
extern float fPowerArmorPowerDrainPerActionPoint_uValue_str;   // the push scale

void PowerArmor_DrainPlayerBattery(float push);  // applies the push

// src: reasoned name. For that object only: when moving forward and the change is negative, applies a push against it.
void PowerArmor_HandleActionPointsModified(void* arWearer, float afOriginalValue, float afDelta)
{
    if (arWearer == TESObjectREFR_pPlayerRefr && afOriginalValue > 0.0f && afDelta < 0.0f) {
        PowerArmor_DrainPlayerBattery(-(fPowerArmorPowerDrainPerActionPoint_uValue_str * afDelta));
    }
}

// @f4 0x1409d06a0  game/ai/PowerArmor.cpp:216
// addr: 0x1409d06a0

class ActorValueInfo;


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
class TESObjectARMO_InstanceData;

extern ActorValue& BSTSingletonImplicit_ActorValue_QInstance();
extern float GetArmorDamageResistance(const HitData& arHitData, TESObjectARMO& arArmorObj,
                           const TESObjectARMO_InstanceData& arArmorInstance);

extern SettingT<GameSettingCollection> fPowerArmorLimbDamageFactor;
extern SettingT<GameSettingCollection> fPowerArmorLimbDamageBase;
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorFactor;
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorBase;
extern SettingT<GameSettingCollection> fPowerArmorLimbArmorDmgReductionExp;
extern SettingT<GameSettingCollection> fPowerArmorLimbMinDamageReduction;
extern SettingT<GameSettingCollection> fPowerArmorLimbMaxDamageReduction;

// src: public symbol name, PC_PDB_2019 0x1409d06a0
// CalculateLimbArmorDamage(arHitActor, arHitData, arArmorObj, arArmorInstance)
float CalculateLimbArmorDamage(Actor& arHitActor, const HitData& arHitData,
                    TESObjectARMO& arArmorObj, const TESObjectARMO_InstanceData& arArmorInstance) {
    float fArmorResist = GetArmorDamageResistance(arHitData, arArmorObj, arArmorInstance);
    ActorValueInfo* pValueInfo = BSTSingletonImplicit_ActorValue_QInstance().pDamageResistance;
    float ftotalResistance = arHitActor.kValueOwner.GetActorValue(*pValueInfo) + fArmorResist;

    float fDamage = arHitData.fTotalDamage;
    float fdenominator = fPowerArmorLimbArmorFactor.uValue.f * ftotalResistance + fPowerArmorLimbArmorBase.uValue.f;
    if (fdenominator == 0.0f)
        fdenominator = 1.0f;
    float fdamageAvoided =
        1.0f - powf((fPowerArmorLimbDamageFactor.uValue.f * fDamage + fPowerArmorLimbDamageBase.uValue.f) / fdenominator, fPowerArmorLimbArmorDmgReductionExp.uValue.f);
    if (ftotalResistance != 0.0f) {
        if (fdamageAvoided > fPowerArmorLimbMaxDamageReduction.uValue.f)
            fdamageAvoided = fPowerArmorLimbMaxDamageReduction.uValue.f;
        else if (fdamageAvoided < fPowerArmorLimbMinDamageReduction.uValue.f)
            fdamageAvoided = fPowerArmorLimbMinDamageReduction.uValue.f;
        return (1.0f - fdamageAvoided) * arHitData.fTotalDamage;
    }
    return arHitData.fTotalDamage;
}
