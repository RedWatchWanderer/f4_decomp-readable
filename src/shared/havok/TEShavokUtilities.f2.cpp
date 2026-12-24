// Functions of shared/havok/TEShavokUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14063bb20
namespace ns_TESHavokUtilities_ScaleGameplayImpulseForce {
// src: PC_PDB_2019 0x14063bb20
// TESHavokUtilities::ScaleGameplayImpulseForce

class TESHavokUtilities
{
public:
    static float ScaleGameplayImpulseForce(float afBaseForce, unsigned int auiFilter,
                                           float afBodyMass, bool abUseMinMass);
};

extern const float fGameplayImpulseMultTrap_uValue_str;
extern const float fGameplayImpulseMultBiped_uValue_str;
extern const float fGameplayImpulseMultProp_uValue_str;
extern const float fGameplayImpulseMultDebrisLarge_uValue_str;
extern const float fGameplayImpulseMultClutter_uValue_str;
extern const float fGameplayImpulseMinMass_uValue_str;
extern const float fGameplayImpulseScale_uValue_str;

float TESHavokUtilities::ScaleGameplayImpulseForce(float afBaseForce, unsigned int auiFilter,
                                                   float afBodyMass, bool abUseMinMass)
{
    float fFactor;
    int iFilter = auiFilter & 0x7F;
    switch (iFilter)
    {
    case 14:
        fFactor = fGameplayImpulseMultTrap_uValue_str;
        break;
    case 8:
    case 32:
    case 33:
        fFactor = fGameplayImpulseMultBiped_uValue_str;
        break;
    case 10:
        fFactor = fGameplayImpulseMultProp_uValue_str;
        break;
    case 20:
        fFactor = fGameplayImpulseMultDebrisLarge_uValue_str;
        break;
    default:
        fFactor = fGameplayImpulseMultClutter_uValue_str;
        break;
    }

    if (abUseMinMass && afBodyMass < fGameplayImpulseMinMass_uValue_str)
        fFactor *= afBodyMass / fGameplayImpulseMinMass_uValue_str;

    return fGameplayImpulseScale_uValue_str * fFactor * afBaseForce;
}
}   // namespace ns_TESHavokUtilities_ScaleGameplayImpulseForce

// @f4 0x14063bd50
namespace ns_TESHavokUtilities_GetDamageForImpact {
extern float fPhysicsDamage1Mass_uValue_str;
extern float fPhysicsDamage2Mass_uValue_str;
extern float fPhysicsDamage3Mass_uValue_str;
extern float fPhysicsDamage1Damage_uValue_str;
extern float fPhysicsDamage2Damage_uValue_str;
extern float fPhysicsDamage3Damage_uValue_str;
extern float fPhysicsDamageSpeedBase_uValue_str;
extern float fPhysicsDamageSpeedMult_uValue_str;
extern float fPhysicsDamageSpeedMin_uValue_str;

float TESHavokUtilities_GetDamageForImpact(float value, float factor)
{
    float multiplier;
    if (value < fPhysicsDamage1Mass_uValue_str)
        multiplier = 0.0f;
    else if (value < fPhysicsDamage2Mass_uValue_str)
        multiplier = fPhysicsDamage1Damage_uValue_str;
    else if (value < fPhysicsDamage3Mass_uValue_str)
        multiplier = fPhysicsDamage2Damage_uValue_str;
    else
        multiplier = fPhysicsDamage3Damage_uValue_str;

    float result = 0.0f;
    if (factor > fPhysicsDamageSpeedMin_uValue_str)
        result = fPhysicsDamageSpeedMult_uValue_str * factor + fPhysicsDamageSpeedBase_uValue_str;
    return result * multiplier;
}
}   // namespace ns_TESHavokUtilities_GetDamageForImpact
