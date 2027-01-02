// The formulas of spells, enchantments and potions, shared/formulas/MagicFormulas.cpp in the original source (src: PDB 1.10.155).
#define AUTOMEMCONTEXT_SPECIAL_MEMBERS
#define BSREADWRITELOCK_SPECIAL_MEMBERS
#define SUBGRAPHIDENTIFIER_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include "ActorValue.h"
#include "ActorValueOwner.h"
#include "BSPointerHandleManager.h"
#include "BSQueuedResourceCollection.h"
#include "BSSubGraphDataTypes.h"
#include "MovementDefines.h"
#include "NiPointer.h"
#include "SettingCollectionMap.inl"
#include "bhkconvert.h"
#include "shared/bscoremath.h"
#include "types/BGSDefaultObject.h"
#include "types/BGSEntryPoint.h"
#include "types/MagicFormulas.h"
#include "types/PlayerCharacter.h"

extern NiPointer<PlayerCharacter> pPlayer;

// The game settings of the formulas (MagicFormulas.cpp)
extern SettingT<GameSettingCollection> fMagicAreaBaseCostMult, fMagicDurMagBaseCostMult, fMagicCostScale, fMagicRangeTargetCostMult;
extern SettingT<GameSettingCollection> fMagicCasterSkillCostBase, fMagicCasterSkillCostMult, fMagicSkillCostScale;
extern SettingT<GameSettingCollection> fMagicCasterPCSkillCostBase, fMagicCasterPCSkillCostMult, fMagicPCSkillCostScale;
extern SettingT<GameSettingCollection> fMagicEnchantmentChargeBase, fMagicEnchantmentChargeMult;
extern SettingT<GameSettingCollection> fMagicExplosionPowerBase, fMagicExplosionPowerMult, fMagicExplosionAgilityMult;
extern SettingT<GameSettingCollection> fMagickaReturnBase, fMagickaReturnMult;
extern SettingT<GameSettingCollection> fWortcraftChanceIntDenom, fWortcraftChanceLuckDenom, fWortAlchmult, fWortStrMult;
extern SettingT<GameSettingCollection> fMagicEnchantmentDrainBase, fMagicEnchantmentDrainMult;
extern SettingT<GameSettingCollection> fMagicDiseaseTransferBase, fMagicDiseaseTransferMult;
extern SettingT<GameSettingCollection> fMagicDefaultAccumulatingModifierEffectRate, fMagicWardPowerMaxBase, fMagicWardPowerMaxMult;
extern SettingT<GameSettingCollection> fMagicDualCastingTimeBase, fMagicDualCastingTimeMult;
extern SettingT<GameSettingCollection> fMagicDualCastingEffectivenessBase, fMagicDualCastingEffectivenessMult;
extern SettingT<GameSettingCollection> fMagicDualCastingCostBase, fMagicDualCastingCostMult;
extern SettingT<GameSettingCollection> iLesserSoulActorLevel, iCommonSoulActorLevel, iGreaterSoulActorLevel, iGrandSoulActorLevel;
extern SettingT<GameSettingCollection> iMaxPlayerRunes;

// @f4 0x142a37cf0  shared/formulas/MagicFormulas.cpp:248
// @f4 0x142ba6790
BGSDefaultObject VANSpellObject("VANSpellObject", 25, "Spell used for the VANS perk effect. Should be Concentration on Self.");

// @f4 0x140665c90  shared/formulas/MagicFormulas.cpp:270
float MagicFormulas::GetMagicEffectCost(float afBaseEffectCost, int aiArea, int aiDuration, float afMagnitude, bool abIsRangeTarget, bool abIsConcentration)
{
    float fareaFactor = BSMAX(static_cast<float>(aiArea) * fMagicAreaBaseCostMult.Float(), 1.0f);
    float fmagnitudeFactor = BSMAX(afMagnitude, 1.0f);
    float fdurationFactor = !abIsConcentration && aiDuration >= 1 ? static_cast<float>(aiDuration) * fMagicDurMagBaseCostMult.Float() : 1.0f;
    float fcost = powf(fdurationFactor * fmagnitudeFactor, fMagicCostScale.Float()) * (fareaFactor * afBaseEffectCost);
    return (abIsRangeTarget ? fMagicRangeTargetCostMult.Float() : 1.0f) * fcost;
}

// @f4 0x140665d50  shared/formulas/MagicFormulas.cpp:290
float MagicFormulas::AdjustMagicSpellCost(ActorValueOwner* apActor, float afSpellCost, int aiCasterSkill)
{
    float fskill = static_cast<float>(BSMAX(aiCasterSkill, 0));
    if (apActor && apActor->GetIsPlayerOwner())
        return (1.0f - powf(fMagicCasterPCSkillCostBase.Float() * fskill, fMagicPCSkillCostScale.Float())) * (fMagicCasterPCSkillCostMult.Float() * afSpellCost);
    else
        return (1.0f - powf(fMagicCasterSkillCostBase.Float() * fskill, fMagicSkillCostScale.Float())) * (fMagicCasterSkillCostMult.Float() * afSpellCost);
}

// @f4 0x140665df0  shared/formulas/MagicFormulas.cpp:313
float MagicFormulas::GetEnchantmentCharge(float afSpellCost)
{
    return afSpellCost * fMagicEnchantmentChargeMult.Float() + fMagicEnchantmentChargeBase.Float();
}

// The strength falls with the square of the distance. The last parameter is not used.
// @f4 0x140665e10  shared/formulas/MagicFormulas.cpp:326
float MagicFormulas::CheckExplosionStrength(int aiCost, int aiArea, float afDistance, int aiAgility, int)
{
    float ffactor = 1.0f;
    if (aiArea > 0)
    {
        float fratio = afDistance / static_cast<float>(aiArea);
        ffactor -= fratio * fratio;
    }
    float fstrength = fMagicExplosionPowerMult.Float() * ffactor * static_cast<float>(aiCost);
    fstrength += fMagicExplosionPowerBase.Float();
    fstrength -= static_cast<float>(aiAgility) * fMagicExplosionAgilityMult.Float();
    return fstrength;
}

// @f4 0x140665e70  shared/formulas/MagicFormulas.cpp:358
float MagicFormulas::CalcMagickaReturn(int aiWillpower, int aiStuntedMagicka, float afMaxMagicka)
{
    if (aiStuntedMagicka > 0)
        return 0.0f;
    return (static_cast<float>(aiWillpower) * fMagickaReturnMult.Float() + fMagickaReturnBase.Float()) * (afMaxMagicka * 0.01f);
}

// @f4 0x140665eb0  shared/formulas/MagicFormulas.cpp:368
float MagicFormulas::GetWortcraftChance(int aiAlchemySkill, int aiLuck, int aiIntelligence)
{
    float fskill = static_cast<float>(aiAlchemySkill);
    float fluck = static_cast<float>(aiLuck);
    float fintelligence = static_cast<float>(aiIntelligence);
    return fintelligence * fWortcraftChanceIntDenom.Float() + fskill + fluck * fWortcraftChanceLuckDenom.Float();
}

// @f4 0x140665ef0  shared/formulas/MagicFormulas.cpp:383
float MagicFormulas::GetWortcraftEffectStrength(float afAlchemyLuckModded)
{
    return afAlchemyLuckModded * fWortAlchmult.Float() * fWortStrMult.Float();
}

// @f4 0x140665f10  shared/formulas/MagicFormulas.cpp:396
int MagicFormulas::CalcWortcraftDuration(float afEffectStrength)
{
    return static_cast<int>(afEffectStrength);
}

// @f4 0x140665f60  shared/formulas/MagicFormulas.cpp:416
float MagicFormulas::CalcConstantEffectEnchantmentDrain(float afSpellCost)
{
    return afSpellCost * fMagicEnchantmentDrainMult.Float() + fMagicEnchantmentDrainBase.Float();
}

// @f4 0x140665fc0  shared/formulas/MagicFormulas.cpp:436
float MagicFormulas::CalcDiseaseTransferChance(int aiResistance)
{
    return static_cast<float>(100 - BSMIN(aiResistance, 100)) * fMagicDiseaseTransferMult.Float() + fMagicDiseaseTransferBase.Float();
}

// Beyond the threshold the magnitude stays as it is; below it a power of the distance scales it. With a negative curve that power has no
// limit, so the result is the largest number with the sign of the magnitude.
// @f4 0x140666060  shared/formulas/MagicFormulas.cpp:461
float MagicFormulas::CalcActiveEffectMagnitude(float afEffectMagnitude, float afMeasuredValue, float afTaperThreshold, float afTaperWeight, float afTaperCurve)
{
    if (!(afMeasuredValue >= 0.0f))
        afMeasuredValue = 0.0f;
    if (!(afMeasuredValue >= afTaperThreshold))
    {
        if (afMeasuredValue > 0.0f && !(afTaperCurve >= 0.0f))
            return afEffectMagnitude > 0.0f ? FLT_MAX : -FLT_MAX;
        afEffectMagnitude *= powf(afMeasuredValue / afTaperThreshold, afTaperCurve) * afTaperWeight;
    }
    return afEffectMagnitude;
}

// @f4 0x140665ff0  shared/formulas/MagicFormulas.cpp:490
float MagicFormulas::CalcAccumulatingModifierEffectRate(const ActorValueInfo& arActorValue, float afMaximum, float afSkillLevel)
{
    float frate = fMagicDefaultAccumulatingModifierEffectRate.Float();
    if (&arActorValue == &ActorValue::QWARD_POWER())
        frate = (fMagicWardPowerMaxMult.Float() * afSkillLevel + fMagicWardPowerMaxBase.Float()) * afMaximum;
    return frate;
}

// @f4 0x140666100  shared/formulas/MagicFormulas.cpp:510
float MagicFormulas::CalcDualCastingTime(ActorValueOwner*, float afSingleCastingTime)
{
    return fMagicDualCastingTimeMult.Float() * afSingleCastingTime + fMagicDualCastingTimeBase.Float();
}

// @f4 0x140666120  shared/formulas/MagicFormulas.cpp:521
float MagicFormulas::CalcDualCastingEffectivenessMult(ActorValueOwner*, float afSpellCost)
{
    return fMagicDualCastingEffectivenessMult.Float() * afSpellCost + fMagicDualCastingEffectivenessBase.Float();
}

// @f4 0x140666140  shared/formulas/MagicFormulas.cpp:532
float MagicFormulas::CalcDualCastCost(ActorValueOwner*, float afSpellCost)
{
    return fMagicDualCastingCostMult.Float() * afSpellCost + fMagicDualCastingCostBase.Float();
}

// @f4 0x140666160  shared/formulas/MagicFormulas.cpp:542
SOUL_LEVEL MagicFormulas::GetActorSoulLevel(unsigned int auiActorLevel, bool abActorIsNPC)
{
    if (abActorIsNPC || auiActorLevel >= iGrandSoulActorLevel.UInt())
        return SOUL_GRAND;
    if (auiActorLevel >= iGreaterSoulActorLevel.UInt())
        return SOUL_GREATER;
    if (auiActorLevel >= iCommonSoulActorLevel.UInt())
        return SOUL_COMMON;
    return auiActorLevel < iLesserSoulActorLevel.UInt() ? SOUL_PETTY : SOUL_LESSER;
}

// @f4 0x1406661a0  shared/formulas/MagicFormulas.cpp:563
unsigned int MagicFormulas::CalcMaxPlayerRunes()
{
    unsigned int imax = iMaxPlayerRunes.UInt();
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MODIFY_MAX_PLACEABLE_MINES, pPlayer, &imax);
    return imax;
}

// @f4 0x140666440  shared/ai/ActorValue.h:270
const ActorValueInfo& ActorValue::QWARD_POWER()
{
    return *QInstance().pWARD_POWER;
}

// This file's own copies of functions that the compiler makes from the shared headers

// @f4 0x140665b30  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140665b80  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>;

// @f4 0x140665bf0  bsmain/Setting.h:704
template bool SettingCollectionMap<Setting>::WriteSettings();

// @f4 0x140665c50  bsmain/Setting.h:728
template bool SettingCollectionMap<Setting>::ReadSettings();

// @f4 0x1406661f0  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140666300  bsmain/BSQueuedResourceCollection.h:251
// @f4 0x140666320  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>;

// @f4 0x140666270  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140666390  bsmain/BSQueuedResourceCollection.h:251
// @f4 0x1406663e0  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>;

// @f4 0x142a37c20  bsmain/bspointerhandlemanager.h:615
// @f4 0x142a37c50  bsmain/bspointerhandlemanager.h:614
// @f4 0x142ba66f0
template class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >;

// @f4 0x142a37c60  bsresource/bsresourcestreamer.h:162
// @f4 0x142ba6750
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::HandleType, 16384>;

// @f4 0x142a37c70  bsresource/bsresourcestreamer.h:162
// @f4 0x142ba6760
template struct BSResource::StreamerTraits<BSResource::EntryDB<BShkbHkxDB::DBTraits>::HandleType, 1024>;

// @f4 0x142a37c80  bsresource/bsresourcestreamer.h:162
// @f4 0x142ba6770
template struct BSResource::StreamerTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>::HandleType, 64>;

// @f4 0x142a37c90  bsresource/bsresourcestreamer.h:162
// @f4 0x142ba6780
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSModelDB::DBTraits>::HandleType, 4096>;

// Start-up functions of the constants in the shared headers
// @f4 0x142a37ca0  bscore/bscoremath.h:47
// @f4 0x142a37cc0  bscore/bscoremath.h:44
// @f4 0x142a37ce0  bsanimation/BSSubGraphDataTypes.h:71
// @f4 0x142a37e80  bshavok/bhkconvert.h:58
// @f4 0x142a3ae50  bspathfinding/MovementDefines.h:247
// @f4 0x142a3ba40  bspathfinding/MovementDefines.h:205
// @f4 0x142a3ba60  bspathfinding/MovementDefines.h:208
// @f4 0x142a3c680  bshavok/bhkconvert.h:61
// @f4 0x142a3c6b0  bshavok/bhkconvert.h:55
