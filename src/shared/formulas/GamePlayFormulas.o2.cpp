// Functions of shared/formulas/GamePlayFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "types/BGSEntryPoint.h"
#include "enums/LOCK_LEVEL.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_BSShaderData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"

// @f4 0x1406639d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GamePlayFormulas_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_3917b636_operator_call

// @f4 0x140663a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool GamePlayFormulas_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_4b841932_operator_call

// @f4 0x140663a90  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int GamePlayFormulas_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140663af0  bsmain/Setting.h:728
// GamePlayFormulas_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              bres;   // 00
    Checker* __this;  // 08

    uint32_t GamePlayFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::GamePlayFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *bres &= __this->Unk04(a_item);
    }
    return 1;
}

// @f4 0x140663b30  shared/formulas/GamePlayFormulas.cpp:618
namespace ns_GamePlayFormulas_GetMovementSpeedBase {
struct ActorValue;
struct ActorValueCatalog
{
    ActorValue* entries[72];
};

struct ActorValueOwner;
struct ValueOwnerDispatch
{
    void (*destroy)(ActorValueOwner*);
    float (*readValue)(ActorValueOwner*, const ActorValue*);
};

struct ActorValueOwner
{
    const ValueOwnerDispatch* dispatch;
};

extern float fMoveWeightMax_uValue_str;
extern float fMoveWeightMin_uValue_str;
extern float fMoveEncumEffect_uValue_str;
ActorValueCatalog* BSTSingletonImplicit_ActorValue_QInstance();

float GamePlayFormulas_GetMovementSpeedBase(ActorValueOwner* apActor, float afMovementBase, float afEquippedWeight, bool)
{
    const float maximum = fMoveWeightMax_uValue_str;
    const float clampedRating = afEquippedWeight > maximum ? maximum : afEquippedWeight;

    const float adjustment = fMoveWeightMin_uValue_str;
    float fspeed = (1.0f - ((adjustment + clampedRating) / (maximum - adjustment)) * fMoveEncumEffect_uValue_str) * afMovementBase;
    ActorValueCatalog* catalog = BSTSingletonImplicit_ActorValue_QInstance();
    const ValueOwnerDispatch* dispatch = apActor->dispatch;
    const float fspeedMult = dispatch->readValue(apActor, catalog->entries[0x238 / sizeof(void*)]) * 0.01f;
    if (fspeedMult > 0.0f)
        fspeed *= fspeedMult;
    return fspeed;
}
}   // namespace ns_GamePlayFormulas_GetMovementSpeedBase

// @f4 0x140663bc0  shared/formulas/GamePlayFormulas.cpp:638
namespace ns_GamePlayFormulas_GetHavokMovementMult {
// addr: 0x140663bc0
// src: public symbols, PC_PDB_2019 0x140663bc0 GamePlayFormulas::GetHavokMovementMult
extern float fMoveWeightMax_uValue_str;
extern float fMoveWeightMin_uValue_str;
extern float fMoveWeightFactorSpeedPercentageMin_uValue_str;
float GamePlayFormulas_GetHavokMovementMult(float afDrawnWeaponWeight) {
    float fresult = 1.0f;
    if (afDrawnWeaponWeight > 0.0f) {
        float hi = fMoveWeightMax_uValue_str;
        float fweightC = afDrawnWeaponWeight;
        if (fweightC >= hi) fweightC = hi;
        float lo = fMoveWeightMin_uValue_str;
        if (!(fweightC > lo)) fweightC = lo;
        fresult = (1.0f - (fweightC - lo) / (hi - lo)) * (1.0f - fMoveWeightFactorSpeedPercentageMin_uValue_str) + fMoveWeightFactorSpeedPercentageMin_uValue_str;
    }
    return fresult;
}
}   // namespace ns_GamePlayFormulas_GetHavokMovementMult

// @f4 0x140663cd0  shared/formulas/GamePlayFormulas.cpp:677
namespace ns_GamePlayFormulas_GetActorRunSpeed {
extern SettingT<GameSettingCollection> fMoveWeightMin, fMoveWeightMax, fMoveEncumEffect, fMoveCharRunBase;

extern float fMoveSprintMult_uValue_str;

class ActorValueInfo;
class ActorValue {
public:
    ActorValueInfo* precedingValues[71];
    ActorValueInfo* speedMult;
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
};
extern class ActorValue& BSTSingletonImplicit_ActorValue_QInstance();

namespace GamePlayFormulas {
// src: PC_PDB_2019 0x140663cd0
float GetActorRunSpeed(ActorValueOwner* apActor, float afEquippedWeight, bool abSneaking, bool abSprinting) {
    float speed = fMoveCharRunBase.uValue.f;
    float maximum = fMoveWeightMax.uValue.f;
    if (afEquippedWeight > maximum)
        afEquippedWeight = maximum;
    float minimum = fMoveWeightMin.uValue.f;
    float encumbrance = (minimum + afEquippedWeight) / (maximum - minimum);
    speed *= 1.0f - encumbrance * fMoveEncumEffect.uValue.f;
    ActorValue& values = BSTSingletonImplicit_ActorValue_QInstance();
    float multiplier = apActor->GetActorValue(*values.speedMult) * 0.01f;
    if (multiplier > 0.0f)
        speed *= multiplier;
    float result = speed;
    if (abSprinting) result = fMoveSprintMult_uValue_str * speed;
    return result;
}
}
}   // namespace ns_GamePlayFormulas_GetActorRunSpeed

// @f4 0x140663da0  shared/formulas/GamePlayFormulas.cpp:695
extern "C" float fMoveFlyWalkMult_uValue_str;

extern "C" float GamePlayFormulas_GetActorWalkSpeed();

float GamePlayFormulas_GetActorFlyWalkSpeed(float scalar)
{
    float flySpeed = GamePlayFormulas_GetActorWalkSpeed();
    float factor = fMoveFlyWalkMult_uValue_str;
    return flySpeed * factor;
}

// @f4 0x140663dd0  shared/formulas/GamePlayFormulas.cpp:708
extern "C" float fMoveFlyRunMult_uValue_str;

extern "C" float GamePlayFormulas_GetActorRunSpeed();

float GamePlayFormulas_GetActorFlyRunSpeed(float scalar)
{
    float flySpeed = GamePlayFormulas_GetActorRunSpeed();
    float factor = fMoveFlyRunMult_uValue_str;
    return flySpeed * factor;
}

// @f4 0x140663e00  shared/formulas/GamePlayFormulas.cpp:584
// Reasoned: a 16-bit value as a float (SSE2 integer conversion).
float GamePlayFormulas_GetActorAmmoDesirability(uint16_t asAmmoDamage)
{
    return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(asAmmoDamage)));
}

// @f4 0x140663e20  shared/formulas/GamePlayFormulas.cpp:592
// Reasoned: an unsigned 32-bit value as a float.
float GamePlayFormulas_GetActorClothingDesirability(uint32_t aiClothingValue)
{
    return (float)aiClothingValue;
}

// @f4 0x140663e40  shared/formulas/GamePlayFormulas.cpp:601
// Adds two floats.
float GamePlayFormulas_GetActorArmorDesirability(float afActorArmorRating, float afHealth)
{
    return afActorArmorRating + afHealth;
}

// @f4 0x140663e50  shared/formulas/GamePlayFormulas.cpp:718
extern "C" float fActorStrengthEncumbranceMult_uValue_str;

extern "C" float GamePlayFormulas_GetActorMaxEncumbrance(float afStrength)
{
    float fMaxEncumbrance = fActorStrengthEncumbranceMult_uValue_str * afStrength;
    return fMaxEncumbrance >= 0.0f ? fMaxEncumbrance : 0.0f;
}

// @f4 0x140663e70  shared/formulas/GamePlayFormulas.cpp:731
// Reasoned: an unsigned 32-bit value as a float.
float GamePlayFormulas_GetActorObjectDesirability(uint32_t aiValue)
{
    return (float)aiValue;
}

// @f4 0x140663e90  shared/formulas/GamePlayFormulas.cpp:740
extern int iLowLevelNPCMaxLevel_uValue_str;
extern float fLowLevelNPCBaseHealthMult_uValue_str;

float GamePlayFormulas_CalcLowLevelNPCHealthMult(int aiCalcLevel)
{
    int count = iLowLevelNPCMaxLevel_uValue_str;
    float result = 1.0f;
    if (aiCalcLevel < count)
    {
        float range = 1.0f - fLowLevelNPCBaseHealthMult_uValue_str;
        float ratio = (float)aiCalcLevel / (float)count;
        result = ratio * range + fLowLevelNPCBaseHealthMult_uValue_str;
    }
    return result;
}

// @f4 0x140663ee0  shared/formulas/GamePlayFormulas.cpp:763
extern float fPCBaseHealthMult_uValue_str; // 2.0

// Reasoned: scales a count by 2 (the scale is a float constant truncated to an integer).
struct GamePlayFormulas_CalcPCBaseHealth_Owner
{
    int32_t GamePlayFormulas_CalcPCBaseHealth(int32_t count) const;
};

int32_t GamePlayFormulas_CalcPCBaseHealth_Owner::GamePlayFormulas_CalcPCBaseHealth(int32_t count) const
{
    return (int32_t)fPCBaseHealthMult_uValue_str * count;
}

// @f4 0x140663f40  shared/formulas/GamePlayFormulas.cpp:780
namespace ns_GamePlayFormulas_GetRepairedCondition {
extern float fRepairMin_uValue_str;
extern float fRepairMax_uValue_str;
extern float fRepairSkillMax_uValue_str;
extern float fRepairScavengeMult_uValue_str;
extern float fRepairSkillBase_uValue_str;

static inline float RoundHalfUp(float f)
{
    int i = (int)f;
    return (float)(i + ((f - (float)i) >= 0.5f ? 1 : 0));
}

namespace GamePlayFormulas { float GetRepairedCondition(int, float, float, int*); }

// src: PC_PDB_2019 0x140663f40
float GamePlayFormulas::GetRepairedCondition(int aiRepairSkill, float afCondition1, float afCondition2, int* apiMinSkillNeeded)
{
    float fSkill = (float)aiRepairSkill;
    afCondition2 *= 0.1f;
    afCondition1 *= 0.1f;
    float fskillFactor = (fRepairMax_uValue_str - fRepairMin_uValue_str) * fSkill * 0.01f;
    float lo = !(afCondition1 >= afCondition2) ? afCondition1 : afCondition2;
    lo *= fRepairScavengeMult_uValue_str;
    float range = fRepairSkillMax_uValue_str - fRepairSkillBase_uValue_str;
    float fskillCap = range * fSkill * 0.01f + fRepairSkillBase_uValue_str;
    float fbestCondition = afCondition1 > afCondition2 ? afCondition1 : afCondition2;
    float fresult = fRepairMin_uValue_str + fbestCondition + fskillFactor + lo;
    if (fresult >= fskillCap)
        fresult = fskillCap;
    if (apiMinSkillNeeded) {
        int hh = (int)RoundHalfUp(fbestCondition * 100.0f);
        int rr = (int)RoundHalfUp(fresult * 100.0f);
        if (rr <= hh)
            *apiMinSkillNeeded = (int)((fbestCondition + 0.1f - fRepairSkillBase_uValue_str) * 100.0f / range);
    }
    return fresult * 10.0f;
}
}   // namespace ns_GamePlayFormulas_GetRepairedCondition

// @f4 0x140664180  shared/formulas/GamePlayFormulas.cpp:850
namespace ns_GamePlayFormulas_CalculatePotionDurationMagnitude {
extern float fPotionT1MagMult_uValue_str;  // fPotionT1MagMult
extern float fMagicCostScale_uValue_str;  // fMagicCostScale
extern float fMagicDurMagBaseCostMult_uValue_str;  // fMagicDurMagBaseCostMult
extern float fPotionT1RetMagMult_uValue_str;  // fPotionT1RetMagMult
extern float fPotionT1RetDurMult_uValue_str;  // fPotionT1RetDurMult
extern float fPotionT1AleMagMult_uValue_str;  // fPotionT1AleMagMult
extern float fPotionT1AleDurMult_uValue_str;  // fPotionT1AleDurMult
extern float fPotionT1CalMagMult_uValue_str;  // fPotionT1CalMagMult

enum ApparatusMode { Retort = 1, Alembic, Calcinator, RetortAndCalcinator, AlembicAndCalcinator };

void GamePlayFormulas_CalculatePotionDurationMagnitude(float& aiMagnitude, float& aiDuration, float afEffectCost, float afPotionStrength,
    int aiEquipment, bool bhostile, float afRetortQuality, float afAlembicQuality, float afCalcinatorQuality, bool abPoison)
{
    aiMagnitude = powf(fPotionT1MagMult_uValue_str * afPotionStrength / afEffectCost, 1.0f / (fMagicCostScale_uValue_str + 1.0f));
    aiDuration = aiMagnitude / fPotionT1MagMult_uValue_str / fMagicDurMagBaseCostMult_uValue_str;
    switch (aiEquipment) {
    case RetortAndCalcinator:
        if (!bhostile && !abPoison) {
            aiMagnitude += aiMagnitude * afRetortQuality * fPotionT1RetMagMult_uValue_str + aiDuration * afCalcinatorQuality * fPotionT1CalMagMult_uValue_str;
            aiDuration += aiDuration * afRetortQuality * fPotionT1RetDurMult_uValue_str + aiDuration * afCalcinatorQuality * fPotionT1CalMagMult_uValue_str;
        } else {
            aiMagnitude += fPotionT1CalMagMult_uValue_str * afCalcinatorQuality * aiMagnitude;
            aiDuration += fPotionT1CalMagMult_uValue_str * afCalcinatorQuality * aiDuration;
        }
        break;
    case Retort:
        if (!bhostile && !abPoison) {
            aiMagnitude *= fPotionT1RetMagMult_uValue_str * afRetortQuality + 1.0f;
            aiDuration *= fPotionT1RetDurMult_uValue_str * afRetortQuality + 1.0f;
        }
        // A harmful effect also receives the alembic adjustment.
    case Alembic:
        if (bhostile && !abPoison) {
            aiMagnitude *= fPotionT1AleMagMult_uValue_str * afAlembicQuality + 1.0f;
            aiDuration *= fPotionT1AleDurMult_uValue_str * afAlembicQuality + 1.0f;
        }
        break;
    case AlembicAndCalcinator:
        if (bhostile && !abPoison) {
            float magnitudeAdjustment = fPotionT1CalMagMult_uValue_str * afCalcinatorQuality * aiMagnitude;
            magnitudeAdjustment += fPotionT1AleMagMult_uValue_str * afAlembicQuality * aiMagnitude;
            aiMagnitude += magnitudeAdjustment;
            float durationAdjustment = fPotionT1CalMagMult_uValue_str * afCalcinatorQuality * aiDuration;
            durationAdjustment += fPotionT1AleDurMult_uValue_str * afAlembicQuality * aiDuration;
            aiDuration += durationAdjustment;
        } else {
            aiMagnitude += fPotionT1CalMagMult_uValue_str * afCalcinatorQuality * aiMagnitude;
            aiDuration += fPotionT1CalMagMult_uValue_str * afCalcinatorQuality * aiDuration;
        }
        // Apply the standalone calcinator adjustment after the combined one.
    case Calcinator:
        aiMagnitude += fPotionT1CalMagMult_uValue_str * afCalcinatorQuality * aiMagnitude;
        aiDuration += fPotionT1CalMagMult_uValue_str * afCalcinatorQuality * aiDuration;
        break;
    }
}
}   // namespace ns_GamePlayFormulas_CalculatePotionDurationMagnitude

// @f4 0x140664580  shared/formulas/GamePlayFormulas.cpp:952
namespace ns_GamePlayFormulas_CalculatePotionMagnitude {
extern float fMagicDurMagBaseCostMult_uValue_str;   // the ratio divisor setting
extern float fMagicCostScale_uValue_str;   // the curve exponent setting (its reciprocal is used)
extern float fPotionT3RetMagMult_uValue_str;   // the first bonus factor setting
extern float fPotionT3CalMagMult_uValue_str;   // the extra bonus factor setting
extern float fPotionT3AleMagMult_uValue_str;   // the second bonus factor setting

// src: reasoned name (a scaled chance; the real name is not known yet).
// The base value is (value / scale / divisor) ^ (1 / exponent); kinds 1-5 add bonuses from the given factors
// unless excluded.
void GamePlayFormulas_CalculatePotionMagnitude(float* aiMagnitude, float afEffectCost, float afPotionStrength, int32_t aiEquipment, bool bhostile, float afRetortQuality, float afAlembicQuality,
                   float afCalcinatorQuality, bool abPoison)
{
    const float base = powf(afPotionStrength / afEffectCost / fMagicDurMagBaseCostMult_uValue_str, 1.0f / fMagicCostScale_uValue_str);
    *aiMagnitude = base;
    switch (aiEquipment) {
    case 1:
        if (!bhostile) {
            if (!abPoison) {
                *aiMagnitude = base * afRetortQuality * fPotionT3RetMagMult_uValue_str + base;
            }
            break;
        }
        // fall through
    case 2:
        if (bhostile && !abPoison) {
            *aiMagnitude = base * afAlembicQuality * fPotionT3AleMagMult_uValue_str + base;
        }
        break;
    case 4:
        if (!bhostile && !abPoison) {
            *aiMagnitude = base * afRetortQuality * fPotionT3RetMagMult_uValue_str * afCalcinatorQuality * fPotionT3CalMagMult_uValue_str + base;
            break;
        }
        // fall through
    case 3:
        *aiMagnitude = base * afCalcinatorQuality * fPotionT3CalMagMult_uValue_str + base;
        break;
    case 5:
        if (bhostile && !abPoison) {
            *aiMagnitude = base * afAlembicQuality * fPotionT3AleMagMult_uValue_str * afCalcinatorQuality * fPotionT3CalMagMult_uValue_str + base;
        } else {
            *aiMagnitude = base * afCalcinatorQuality * fPotionT3CalMagMult_uValue_str + base;
        }
        break;
    }
}
}   // namespace ns_GamePlayFormulas_CalculatePotionMagnitude

// @f4 0x1406646f0  shared/formulas/GamePlayFormulas.cpp:1003
namespace ns_GamePlayFormulas_SwimBreathTime {
extern float fActorSwimBreathTime_uValue_str;

void BGSEntryPoint_HandleEntryPoint(void* unused, void* object, float* outValue);


float GamePlayFormulas_SwimBreathTime(TESObjectREFR& form)
{
    TESObjectREFR* target = 0;
    if (form.cFormType == ACHR_ID)
        target = &form;
    float result = fActorSwimBreathTime_uValue_str;

    if (target != 0)
        BGSEntryPoint_HandleEntryPoint(0, target, &result);

    return result;
}
}   // namespace ns_GamePlayFormulas_SwimBreathTime

// @f4 0x140664730  shared/formulas/GamePlayFormulas.cpp:1020
extern "C" float fActorSwimBreathDamage_uValue_str;

float GamePlayFormulas_SwimBreathDamage(int32_t aiMaxHealth)
{
    float factor = fActorSwimBreathDamage_uValue_str;
    float val = (float)aiMaxHealth;
    return val * factor;
}

// @f4 0x140664750  shared/formulas/GamePlayFormulas.cpp:1046
namespace ns_GamePlayFormulas_CalcImpactShaderAmount {
extern "C" float fImpactShaderMaxDistance_uValue_str;
extern "C" float fImpactShaderMaxMagnitude_uValue_str;
extern "C" float fImpactShaderMinMagnitude_uValue_str;

extern "C" float GamePlayFormulas_CalcImpactShaderAmount(float afDistance)
{
    float limit = fImpactShaderMaxDistance_uValue_str;
    if (afDistance > limit) {
        return 0.0f;
    }
    float t = afDistance / limit;
    float result = (1.0f - t) * (fImpactShaderMaxMagnitude_uValue_str - fImpactShaderMinMagnitude_uValue_str) + fImpactShaderMinMagnitude_uValue_str;
    return result;
}
}   // namespace ns_GamePlayFormulas_CalcImpactShaderAmount

// @f4 0x1406647a0  shared/formulas/GamePlayFormulas.cpp:1306
extern "C" float fLockSkillMult_uValue_str;
extern "C" float fLockSkillBase_uValue_str;
extern "C" float fLockMaxChance_uValue_str;
extern "C" float fLockMinChance_uValue_str;

extern "C" float GamePlayFormulas_GetForceLockChance(float afPlayerPerception, int aiLockLevel)
{
    float v = fLockSkillMult_uValue_str * afPlayerPerception;
    v += fLockSkillBase_uValue_str;
    v -= static_cast<float>(aiLockLevel);
    v *= 0.01f;
    if (v >= fLockMaxChance_uValue_str) {
        v = fLockMaxChance_uValue_str;
    }
    float result = fLockMinChance_uValue_str;
    if (v > result) {
        result = v;
    }
    return result;
}

// @f4 0x1406647f0  shared/formulas/GamePlayFormulas.cpp:1314
namespace ns_GamePlayFormulas_CanPickLockGateCheck {
class PlayerCharacter;
extern PlayerCharacter* pPlayer;

void BGSEntryPoint_HandleEntryPoint(uint32_t id, void* context, float* value);

bool GamePlayFormulas_CanPickLockGateCheck(uint32_t aeLockLevel)
{
    float fplayerLevel = -1.0f;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::GET_PLAYER_GATE_LOCKPICK, pPlayer, &fplayerLevel);
    return fplayerLevel >= (float)(int)aeLockLevel;
}
}   // namespace ns_GamePlayFormulas_CanPickLockGateCheck

// @f4 0x1406648d0  shared/formulas/GamePlayFormulas.cpp:1347
// src: PDB 1.10.155 name GamePlayFormulas::GetHackingWordLength.
// Returns 4 + 2 * index, plus one when the flag is set, capped at 12.
unsigned int GamePlayFormulas_GetHackingWordLength(unsigned int aeLockLevel, bool abHighEnd)
{
    unsigned int uilockval = aeLockLevel * 2 + (abHighEnd ? 1 : 0) + 4;
    return uilockval > 12 ? 12 : uilockval;
}

// @f4 0x1406648f0  shared/formulas/GamePlayFormulas.cpp:1364
namespace ns_GamePlayFormulas_CanHackGateCheck {
extern "C" void BGSEntryPoint_HandleEntryPoint(int id, void* param, float* out);
class PlayerCharacter;
extern "C" PlayerCharacter* pPlayer;

extern "C" bool GamePlayFormulas_CanHackGateCheck(int aeLockLevel)
{
    float fplayerLevel = -1.0f;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::GET_PLAYER_GATE_HACKING, pPlayer, &fplayerLevel);
    return fplayerLevel >= static_cast<float>(aeLockLevel);
}
}   // namespace ns_GamePlayFormulas_CanHackGateCheck

// @f4 0x140664940  shared/formulas/GamePlayFormulas.cpp:1383
float GamePlayFormulas_GetLockXPReward(unsigned int aeLockLevel)
{
	float uResult = 0.0f;
	switch (aeLockLevel)
	{
	case LL_EASY:
		uResult = 30.0f;
		break;
	case LL_AVERAGE:
		uResult = 40.0f;
		break;
	case LL_HARD:
		uResult = 50.0f;
		break;
	case LL_VERYHARD:
		uResult = 60.0f;
		break;
	}
	return uResult;
}

// @f4 0x140664980  shared/formulas/GamePlayFormulas.cpp:1707
extern "C" float fSprintActionPointsWeightMult_uValue_str;
extern "C" float fSprintActionPointsWeightBase_uValue_str;
extern "C" float fSprintActionPointsEndMult_uValue_str;
extern "C" float fSprintActionPointsEndBase_uValue_str;
extern "C" float fSprintActionPointsDrainMult_uValue_str;

extern "C" float GamePlayFormulas_CalcSprintingActionPoints(float afEquippedWeight, float afElapsedTime, float afEndurance)
{
    float a = fSprintActionPointsWeightMult_uValue_str * afEquippedWeight + fSprintActionPointsWeightBase_uValue_str;
    a *= afElapsedTime;
    float fenduranceFactor = fSprintActionPointsEndMult_uValue_str * afEndurance + fSprintActionPointsEndBase_uValue_str;
    return a * fenduranceFactor * fSprintActionPointsDrainMult_uValue_str;
}

// @f4 0x1406649d0  shared/formulas/GamePlayFormulas.cpp:1662
namespace ns_GamePlayFormulas_SetBarterRef {
extern uint32_t nsCalculateItemValue_hBarterRef;

// Stores the value globally.
void GamePlayFormulas_SetBarterRef(const layout::BSPointerHandle_Actor* ahBarterRef)
{
    nsCalculateItemValue_hBarterRef = ahBarterRef->iBits;
}
}   // namespace ns_GamePlayFormulas_SetBarterRef

// @f4 0x1406649e0  shared/formulas/GamePlayFormulas.cpp:1667
// mov byte ptr [rip -> nsCalculateItemValue_bSellingItem], cl. // src: reasoned name

extern "C" { extern unsigned char nsCalculateItemValue_bSellingItem; }

void GamePlayFormulas_SetBarterSelling(char abBarterSelling)
{
    nsCalculateItemValue_bSellingItem = abBarterSelling;
}

// @f4 0x140664b30  shared/formulas/GamePlayFormulas.cpp:1065
extern int iXPBumpBase_uValue_str;
extern int iXPBase_uValue_str;

// src: reasoned name - quadratic response curve
float GamePlayFormulas_GetRequiredExperiencePoints(unsigned int x) {
    float base = (float)iXPBumpBase_uValue_str;
    float x1 = (float)(x - 1);
    float x2 = (float)(x - 2);
    unsigned int product = (x - 1) * iXPBase_uValue_str;
    float extra = (float)product;
    return base * 0.5f * x1 * x2 + extra;
}

// @f4 0x140664c50  shared/formulas/GamePlayFormulas.cpp:1159
namespace ns_GamePlayFormulas_GetDifficultyMultiplier {
extern void** BSTSingletonImplicit_ActorValue_QInstance();
extern Setting* pDiffMultHPToPC[];
extern Setting* pDiffMultHPByPC[];
extern Setting* pDiffMultXP[];

float GamePlayFormulas_GetDifficultyMultiplier(int aeDifficulty, void* arInfo, bool abToPC)
{
    if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()[27]) {
        if (abToPC)
            return pDiffMultHPToPC[aeDifficulty]->uValue.f;
        return pDiffMultHPByPC[aeDifficulty]->uValue.f;
    }
    if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()[26])
        return pDiffMultXP[aeDifficulty]->uValue.f;
    return 1.0f;
}
}   // namespace ns_GamePlayFormulas_GetDifficultyMultiplier

// @f4 0x140664d10  shared/formulas/GamePlayFormulas.cpp:1218
namespace ns_GamePlayFormulas_GetDifficultyLegendaryMultipliers {
struct Entry
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Table
{
    uint8_t unknown000[0x3729fc0];
    Entry* entries[11];
};

extern Table lambda_1472f570_operator_call_helper;

void GamePlayFormulas_GetDifficultyLegendaryMultipliers(int aDifficulty, uint32_t* arChanceMult, uint32_t* arRarityMult)
{
    arChanceMult[0] = lambda_1472f570_operator_call_helper.entries[aDifficulty]->value;
    arRarityMult[0] = lambda_1472f570_operator_call_helper.entries[aDifficulty + 10]->value;
}
}   // namespace ns_GamePlayFormulas_GetDifficultyLegendaryMultipliers

// @f4 0x140664db0  shared/formulas/GamePlayFormulas.cpp:1291
extern "C" float fXPDeathRewardHealthThreshold_uValue_str;

bool GamePlayFormulas_ShouldRewardExperienceForKill(float afPCDamage, float afOriginalHealth)
{
    float threshold = fXPDeathRewardHealthThreshold_uValue_str;
    float limit = afOriginalHealth * threshold;
    return afPCDamage >= limit;
}

// @f4 0x140664dd0  shared/formulas/GamePlayFormulas.cpp:1415
float GamePlayFormulas_GetLockPickSkillUsage(unsigned int auiLockLevel)
{
	float uResult = 0.0f;
	switch (auiLockLevel)
	{
	case 0:
		uResult = 2.0f;
		break;
	case 1:
		uResult = 3.0f;
		break;
	case 2:
		uResult = 4.0f;
		break;
	case 3:
		uResult = 5.0f;
		break;
	}
	return uResult;
}

// @f4 0x140664e10  shared/formulas/GamePlayFormulas.cpp:1443
extern float fSkillUsageLockPickBroken_uValue_str;

float GamePlayFormulas_GetLockPickBrokenSkillUsage()
{
    return fSkillUsageLockPickBroken_uValue_str;
}

// @f4 0x140664e20  shared/formulas/GamePlayFormulas.cpp:1458
// GamePlayFormulas_GetSweetSpotAngle: computes a scaled value: (rate * a_value + offset) * a_scale times the
// multiplier for a_kind (0..3, none otherwise), plus a_count times the per-unit bonus.

extern float fLockpickSkillSweetSpotMult_uValue_str;
extern float fLockpickSkillSweetSpotBase_uValue_str;
extern float fLockpickBrokenPicksMult_uValue_str;
extern float fSweetSpotEasy_uValue_str;
extern float fSweetSpotAverage_uValue_str;
extern float fSweetSpotHard_uValue_str;
extern float fSweetSpotVeryHard_uValue_str;

float GamePlayFormulas_GetSweetSpotAngle(float afPlayerSkill, int auiLockLevel, unsigned int auiNumPicksBroken, float afPerkBonuses)
{
    float fsweetSpotSkillFactor = (fLockpickSkillSweetSpotMult_uValue_str * afPlayerSkill + fLockpickSkillSweetSpotBase_uValue_str) * afPerkBonuses;
    float fbrokenPickFactor = static_cast<float>(auiNumPicksBroken) * fLockpickBrokenPicksMult_uValue_str;
    float fsweetSpotSetting = 0.0f;
    switch (auiLockLevel) {
    case 0:
        fsweetSpotSetting = fSweetSpotEasy_uValue_str;
        break;
    case 1:
        fsweetSpotSetting = fSweetSpotAverage_uValue_str;
        break;
    case 2:
        fsweetSpotSetting = fSweetSpotHard_uValue_str;
        break;
    case 3:
        fsweetSpotSetting = fSweetSpotVeryHard_uValue_str;
        break;
    }
    return fsweetSpotSetting * fsweetSpotSkillFactor + fbrokenPickFactor;
}

// @f4 0x140664eb0  shared/formulas/GamePlayFormulas.cpp:1481
extern float fLockpickSkillPartialPickBase_uValue_str;  // fLockpickSkillPartialPickBase
extern float fLockpickSkillPartialPickMult_uValue_str;  // fLockpickSkillPartialPickMult
extern float fPartialPickEasy_uValue_str;  // fPartialPickEasy
extern float fPartialPickAverage_uValue_str;  // fPartialPickAverage
extern float fPartialPickHard_uValue_str;  // fPartialPickHard
extern float fPartialPickVeryHard_uValue_str;  // fPartialPickVeryHard

// src: PDB 1.10.155
// GamePlayFormulas::GetPartialPickAngle
float GamePlayFormulas_GetPartialPickAngle(float afPlayerSkill, unsigned int auiLockLevel)
{
    float v2 = fLockpickSkillPartialPickMult_uValue_str * afPlayerSkill;
    float fpartialPickSkillFactor = v2 + fLockpickSkillPartialPickBase_uValue_str;
    float f = 0.0f;
    if (auiLockLevel != 0)
    {
        switch (auiLockLevel)
        {
        case 1:
            return fPartialPickAverage_uValue_str * fpartialPickSkillFactor;
        case 2:
            return fPartialPickHard_uValue_str * fpartialPickSkillFactor;
        case 3:
            return fPartialPickVeryHard_uValue_str * fpartialPickSkillFactor;
        default:
            break;
        }
    }
    else
    {
        f = fPartialPickEasy_uValue_str;
    }
    return f * fpartialPickSkillFactor;
}

// @f4 0x140664f20  shared/formulas/GamePlayFormulas.cpp:1507
extern const float fLockpickBreakSkillBase_uValue_str;
extern const float fLockpickBreakSkillMult_uValue_str;
extern const float fLockpickBreakApprentice_uValue_str;
extern const float fLockpickBreakAdept_uValue_str;
extern const float fLockpickBreakExpert_uValue_str;
extern const float fLockpickBreakMaster_uValue_str;

float GamePlayFormulas_GetPickBreakSeconds(float afPlayerSkill, int32_t auiLockLevel, float fPerkBonus)
{
    float flockBreakSecs = 0.0f;
    switch (auiLockLevel)
    {
    case 0: flockBreakSecs = fLockpickBreakApprentice_uValue_str; break;
    case 1: flockBreakSecs = fLockpickBreakAdept_uValue_str; break;
    case 2: flockBreakSecs = fLockpickBreakExpert_uValue_str; break;
    case 3: flockBreakSecs = fLockpickBreakMaster_uValue_str; break;
    }

    return (fLockpickBreakSkillMult_uValue_str * afPlayerSkill + fLockpickBreakSkillBase_uValue_str) * (flockBreakSecs * fPerkBonus);
}

// @f4 0x140664f80  shared/formulas/GamePlayFormulas.cpp:1529
extern int iSkillUsageSneakFullDetection_uValue_str;
extern float fSkillUsageSneakPerSecond_uValue_str;

float GamePlayFormulas_GetSneakPerSecondSkillUsage(int aiDetectionLevel) {
    if (aiDetectionLevel == 0 || aiDetectionLevel >= iSkillUsageSneakFullDetection_uValue_str || aiDetectionLevel == -1000)
        return 0.0f;
    return fSkillUsageSneakPerSecond_uValue_str;
}

// @f4 0x140664fb0  shared/formulas/GamePlayFormulas.cpp:1550
extern "C" float fSkillUsageRechargeMult_uValue_str;

float GamePlayFormulas_GetRechargeSkillUsage(float afSoulGemAmount)
{
    float factor = fSkillUsageRechargeMult_uValue_str;
    return afSoulGemAmount * factor;
}

// @f4 0x140664fd0  shared/formulas/GamePlayFormulas.cpp:1574
namespace ns_GamePlayFormulas_CalculateEnchantingPower {
extern SettingT<GameSettingCollection> fEnchantingSkillFactor;

namespace GamePlayFormulas {
float CalculateEnchantingPower(float afBasePower, float afEnchantingSkill)  // src: PC_PDB_2019 0x140664fd0
{
    const float fskillFactor = (afEnchantingSkill * 0.01f) * (fEnchantingSkillFactor.uValue.f - 1.0f) + 1.0f;
    const float skillScale = (afEnchantingSkill - 14.0f) * (1.0f / 85.0f);
    const float scale = skillScale > 0.01f ? skillScale : 0.01f;
    return ((fskillFactor - 1.0f) * scale + 1.0f) * afBasePower;
}
}
}   // namespace ns_GamePlayFormulas_CalculateEnchantingPower

// @f4 0x140665030  shared/formulas/GamePlayFormulas.cpp:1588
extern float fEnchantingSkillCostBase_uValue_str;
extern float fEnchantingSkillCostScale_uValue_str;
extern float fEnchantingCostExponent_uValue_str;
extern float fEnchantingSkillCostMult_uValue_str;

// Falloff curve: (1 - (k0 * distance)^k1) * strength^k2 * k3.
float GamePlayFormulas_CalculateEnchantingCost(float afBaseCost, float afEnchantingSkill) {
    float falloff = 1.0f - powf(fEnchantingSkillCostBase_uValue_str * afEnchantingSkill, fEnchantingSkillCostScale_uValue_str);
    return falloff * (powf(afBaseCost, fEnchantingCostExponent_uValue_str) * fEnchantingSkillCostMult_uValue_str);
}

// @f4 0x1406652b0  shared/formulas/GamePlayFormulas.cpp:1729
namespace ns_GamePlayFormulas_CalculateVATSCriticalChargeReward {
struct ActorValueInfo;

// Global settings; 0x140 holds the actor value the calculation reads.
struct ActorValue
{
    uint8_t pad000[0x140];
    ActorValueInfo* pLUCK;  // 0x140
};

// Actor value owner; slot 1 reads a value.
class ActorValueOwner
{
public:
    virtual void Function00();
    virtual float GetActorValue(ActorValueInfo* info);
};

struct ItemBase
{
    uint8_t pad000[0x280];
    float weight;  // 0x280
};

struct ItemExtra
{
    uint8_t pad00[0xe8];
    float weight;  // 0xe8
};

// An item and its optional extra data.
struct BGSObjectInstanceT_TESObjectWEAP
{
    ItemBase* pObject;    // 0x00
    ItemExtra* spInstanceData;  // 0x08
};


extern const float fVATSCriticalChargeMult_uValue_str;
extern const float fVATSCriticalChargeBase_uValue_str;
extern const float fVATSCriticalChargeBonusMult_uValue_str;
extern Actor* pPlayer;

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
void BGSEntryPoint_HandleEntryPoint(int entryPoint, Actor* actor, float* value);

// Computes the value from the owner's actor value plus the item's weight, then applies perk entry point 0x77.
float GamePlayFormulas_CalculateVATSCriticalChargeReward(ActorValueOwner* owner, BGSObjectInstanceT_TESObjectWEAP* arWeapon)
{
    float scale = fVATSCriticalChargeMult_uValue_str;
    float offset = fVATSCriticalChargeBase_uValue_str;
    ActorValueInfo* info = BSTSingletonImplicit_ActorValue_QInstance()->pLUCK;
    float fvalue = owner->GetActorValue(info) * scale + offset;
    if (arWeapon->pObject)
    {
        fvalue += (arWeapon->spInstanceData ? arWeapon->spInstanceData->weight : arWeapon->pObject->weight) * fVATSCriticalChargeBonusMult_uValue_str;
    }
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRITICAL_CHARGE, pPlayer, &fvalue);
    return fvalue;
}
}   // namespace ns_GamePlayFormulas_CalculateVATSCriticalChargeReward

// @f4 0x140665520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GamePlayFormulas_lambda_ee28a736_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_ee28a736_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_ee28a736_operator_call

// @f4 0x1406655a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GamePlayFormulas_lambda_8add289a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_8add289a_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_8add289a_operator_call

// @f4 0x140665620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GamePlayFormulas_lambda_a70f166c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_a70f166c_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_a70f166c_operator_call

// @f4 0x1406656a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GamePlayFormulas_lambda_3397413c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, layout::BSResource_Entry_NiTexture* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_3397413c_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiTexture* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_3397413c_operator_call

// @f4 0x140665720  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GamePlayFormulas_lambda_22602310_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, layout::BSResource_Entry_BSShaderData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_22602310_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSShaderData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_22602310_operator_call

// @f4 0x1406657b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_e0316cb8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool GamePlayFormulas_lambda_e0316cb8_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_e0316cb8_operator_call

// @f4 0x1406657d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_e0316cb8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool GamePlayFormulas_lambda_e0316cb8_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_e0316cb8_helper_func_cdecl

// @f4 0x140665840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_ec161006_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool GamePlayFormulas_lambda_ec161006_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_ec161006_operator_call

// @f4 0x140665890  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GamePlayFormulas_lambda_ec161006_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1406658f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_8c3fbd09_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool GamePlayFormulas_lambda_8c3fbd09_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_8c3fbd09_operator_call

// @f4 0x140665940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_8c3fbd09_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GamePlayFormulas_lambda_8c3fbd09_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_8c3fbd09_helper_func_cdecl

// @f4 0x1406659a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_1e7dba1c_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool GamePlayFormulas_lambda_1e7dba1c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_1e7dba1c_operator_call

// @f4 0x1406659c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_1e7dba1c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool GamePlayFormulas_lambda_1e7dba1c_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_1e7dba1c_helper_func_cdecl

// @f4 0x1406659f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_2810fcd9_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool GamePlayFormulas_lambda_2810fcd9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_2810fcd9_operator_call

// @f4 0x140665a10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GamePlayFormulas_lambda_2810fcd9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool GamePlayFormulas_lambda_2810fcd9_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_2810fcd9_helper_func_cdecl

// @f4 0x140665a80  shared/ai/ActorValue.h:217
namespace ns_ActorValue_QEXPERIENCE {
// ActorValue_QEXPERIENCE: the pointer at +0xD0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    uint64_t pDAMAGE_RESISTANCE;  // A8
    uint64_t pDEAFNESS;  // B0
    uint64_t pENCHANTING;  // B8
    uint64_t pENDURANCE;  // C0
    uint64_t pENDURANCE_CONDITION;  // C8
    void*    pEXPERIENCE;  // D0
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QEXPERIENCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pEXPERIENCE;
}
}   // namespace ns_ActorValue_QEXPERIENCE

// @f4 0x140665aa0  shared/ai/ActorValue.h:231
namespace ns_ActorValue_QLUCK {
// ActorValue_QLUCK: the pointer at +0x140 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    uint64_t pDAMAGE_RESISTANCE;  // A8
    uint64_t pDEAFNESS;  // B0
    uint64_t pENCHANTING;  // B8
    uint64_t pENDURANCE;  // C0
    uint64_t pENDURANCE_CONDITION;  // C8
    uint64_t pEXPERIENCE;  // D0
    uint64_t pHEALTH;  // D8
    uint64_t pHEAL_RATE_MULT;  // E0
    uint64_t pIDLE_CHATTER_TIME_MIN;  // E8
    uint64_t pIDLE_CHATTER_TIME_MAX;  // F0
    uint64_t pIGNORE_CRIPPLED_LIMBS;  // F8
    uint64_t pINTELLIGENCE;  // 100
    uint64_t pINVISIBILITY;  // 108
    uint64_t pKARMA;  // 110
    uint64_t pLEFT_ATTACK_CONDITION;  // 118
    uint64_t pLEFT_ITEM_CHARGE;  // 120
    uint64_t pLEFT_MOBILITY_CONDITION;  // 128
    uint64_t pLEFT_WEAPON_SPEED_MULT;  // 130
    uint64_t pLOCKPICKING;  // 138
    void*    pLUCK;  // 140
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLUCK()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pLUCK;
}
}   // namespace ns_ActorValue_QLUCK

// @f4 0x142a297e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas

// @f4 0x142a29810  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GamePlayFormulas(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a29820  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// Original: dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity'. src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a29870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas

// @f4 0x142a29880  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas

// @f4 0x142a29890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas

// @f4 0x142a298a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas

// @f4 0x142a298b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas

// @f4 0x142a298c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas

// @f4 0x142a298d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_GamePlayFormulas {
extern float DEG_1_GamePlayFormulas;
extern float DEG_15_GamePlayFormulas;

void init_DEG_15_GamePlayFormulas()
{
	DEG_15_GamePlayFormulas = 15.0f * DEG_1_GamePlayFormulas;
}
}   // namespace ns_init_DEG_15_GamePlayFormulas

// @f4 0x142a298f0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_GamePlayFormulas;
extern float DEG_1_GamePlayFormulas;

void init_DEG_1_GamePlayFormulas()
{
    DEG_1_GamePlayFormulas = DEG_TO_RAD_GamePlayFormulas;
}

// @f4 0x142a29910  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_GamePlayFormulas[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_GamePlayFormulas()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_GamePlayFormulas, 0);
}

// @f4 0x142a29f40  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_GamePlayFormulas {
extern float fHk2BSScaleSC_GamePlayFormulas;
extern float fBS2HkScaleSC_GamePlayFormulas;

void init_bhkConvert_fBS2HkScaleSC_GamePlayFormulas()
{
    fBS2HkScaleSC_GamePlayFormulas = 1.0f / fHk2BSScaleSC_GamePlayFormulas;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_GamePlayFormulas

// @f4 0x142a2f9f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GamePlayFormulas {
extern float DEG_15_GamePlayFormulas;
extern float fMaxAngleToConsiderForwardC_GamePlayFormulas;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_GamePlayFormulas()
{
    fMaxAngleToConsiderForwardC_GamePlayFormulas = DEG_15_GamePlayFormulas;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GamePlayFormulas

// @f4 0x142a33c90  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_GamePlayFormulas {
extern float DEG_1_GamePlayFormulas;
extern float fSmallAngleS_GamePlayFormulas;

void init_Movement_Constants_fSmallAngleS_GamePlayFormulas()
{
    fSmallAngleS_GamePlayFormulas = DEG_1_GamePlayFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_GamePlayFormulas

// @f4 0x142a33cb0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GamePlayFormulas {
extern float DEG_1_GamePlayFormulas;
extern float fSmallAngleSpeedS_GamePlayFormulas;

void init_Movement_Constants_fSmallAngleSpeedS_GamePlayFormulas()
{
    fSmallAngleSpeedS_GamePlayFormulas = DEG_1_GamePlayFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GamePlayFormulas

// @f4 0x142a358d0  shared/formulas/GamePlayFormulas.cpp:1657
namespace ns_init_nsCalculateItemValue_hBarterRef {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int nsCalculateItemValue_hBarterRef;

void init_nsCalculateItemValue_hBarterRef()
{
	nsCalculateItemValue_hBarterRef = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_nsCalculateItemValue_hBarterRef

// @f4 0x142a37bc0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_GamePlayFormulas {
extern float fBS2HkScaleSC_GamePlayFormulas;
extern float vBS2HkScaleSC_GamePlayFormulas;
extern float vBS2HkScaleSC_m128_f32_1_GamePlayFormulas;
extern float vBS2HkScaleSC_m128_f32_2_GamePlayFormulas;

void init_bhkConvert_vBS2HkScaleSC_GamePlayFormulas()
{
	vBS2HkScaleSC_GamePlayFormulas = fBS2HkScaleSC_GamePlayFormulas;
	vBS2HkScaleSC_m128_f32_1_GamePlayFormulas = fBS2HkScaleSC_GamePlayFormulas;
	vBS2HkScaleSC_m128_f32_2_GamePlayFormulas = fBS2HkScaleSC_GamePlayFormulas;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_GamePlayFormulas

// @f4 0x142a37bf0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_GamePlayFormulas;
extern float vHk2BSScaleSC_GamePlayFormulas;
extern float vHk2BSScaleSC_m128_f32_1_GamePlayFormulas;
extern float vHk2BSScaleSC_m128_f32_2_GamePlayFormulas;

void init_bhkConvert_vHk2BSScaleSC_GamePlayFormulas()
{
	vHk2BSScaleSC_GamePlayFormulas = fHk2BSScaleSC_GamePlayFormulas;
	vHk2BSScaleSC_m128_f32_1_GamePlayFormulas = fHk2BSScaleSC_GamePlayFormulas;
	vHk2BSScaleSC_m128_f32_2_GamePlayFormulas = fHk2BSScaleSC_GamePlayFormulas;
}

// @f4 0x142b9e1b0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long refCount; // 0x08
};

// One entry of the handle table.
struct HandleEntry
{
    ~HandleEntry()
    {
        BSHandleRefObject* released = object;
        if (released && ((_InterlockedExchangeAdd(&released->refCount, -1) - 1) & 0x3FF) == 0)
        {
            released->DeleteThis();
        }
    }

    BSHandleRefObject* object; // 0x00
    uint64_t           uiTimestamp;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Static destructor: releases every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas()
{
    int32_t i = 0x1FFFFF;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        --entry;
        entry->~HandleEntry();
    } while (--i >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas

// @f4 0x142b9e210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas

// @f4 0x142b9e220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas

// @f4 0x142b9e230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMater...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas

// @f4 0x142b9e240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas

// @f4 0x142b9e250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas

// @f4 0x142b9e260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas

// @f4 0x142ba1d70
namespace ns_atexit_PowerArmor_fNewBatteryCapacity {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fNewBatteryCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *PowerArmor_fNewBatteryCapacity;

void SettingDestructor_fNewBatteryCapacity()
{
    PowerArmor_fNewBatteryCapacity = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&PowerArmor_fNewBatteryCapacity);

    Setting_dtor(&PowerArmor_fNewBatteryCapacity);
}
}   // namespace ns_atexit_PowerArmor_fNewBatteryCapacity

// @f4 0x142ba35f0
namespace ns_atexit_fPowerArmorLowBatterySoundThreshold {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPowerArmorLowBatterySoundThreshold" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fPowerArmorLowBatterySoundThreshold;

void SettingDestructor_fPowerArmorLowBatterySoundThreshold()
{
    fPowerArmorLowBatterySoundThreshold = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&fPowerArmorLowBatterySoundThreshold);

    Setting_dtor(&fPowerArmorLowBatterySoundThreshold);
}
}   // namespace ns_atexit_fPowerArmorLowBatterySoundThreshold

// @f4 0x142ba3630
namespace ns_atexit_PowerArmor_fPowerArmorNPCArmorDamageMultiplier {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPowerArmorNPCArmorDamageMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *PowerArmor_fPowerArmorNPCArmorDamageMultiplier;

void SettingDestructor_fPowerArmorNPCArmorDamageMultiplier()
{
    PowerArmor_fPowerArmorNPCArmorDamageMultiplier = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&PowerArmor_fPowerArmorNPCArmorDamageMultiplier);

    Setting_dtor(&PowerArmor_fPowerArmorNPCArmorDamageMultiplier);
}
}   // namespace ns_atexit_PowerArmor_fPowerArmorNPCArmorDamageMultiplier

// @f4 0x142ba3670
namespace ns_atexit_PowerArmor_fPowerArmorPCArmorDamageMultiplier {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPowerArmorPCArmorDamageMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *PowerArmor_fPowerArmorPCArmorDamageMultiplier;

void SettingDestructor_fPowerArmorPCArmorDamageMultiplier()
{
    PowerArmor_fPowerArmorPCArmorDamageMultiplier = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&PowerArmor_fPowerArmorPCArmorDamageMultiplier);

    Setting_dtor(&PowerArmor_fPowerArmorPCArmorDamageMultiplier);
}
}   // namespace ns_atexit_PowerArmor_fPowerArmorPCArmorDamageMultiplier
