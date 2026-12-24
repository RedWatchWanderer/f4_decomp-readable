// Functions of shared/formulas/GamePlayFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>

// @f4 0x1406639d0
namespace ns_GamePlayFormulas_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_3917b636_operator_call

// @f4 0x140663a20
namespace ns_GamePlayFormulas_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool GamePlayFormulas_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_4b841932_operator_call

// @f4 0x140663a90
namespace ns_GamePlayFormulas_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int GamePlayFormulas_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_b4f61d57_operator_call

// @f4 0x140663af0
namespace ns_GamePlayFormulas_lambda_8070c6ed_operator_call {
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
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t GamePlayFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::GamePlayFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_GamePlayFormulas_lambda_8070c6ed_operator_call

// @f4 0x140663b30
namespace ns_GamePlayFormulas_GetMovementSpeedBase {
struct ActorValue;
struct ActorValueCatalog
{
    ActorValue* entries[72];
};

struct ValueOwner;
struct ValueOwnerDispatch
{
    void (*destroy)(ValueOwner*);
    float (*readValue)(ValueOwner*, const ActorValue*);
};

struct ValueOwner
{
    const ValueOwnerDispatch* dispatch;
};

extern float fMoveWeightMax_uValue_str;
extern float fMoveWeightMin_uValue_str;
extern float fMoveEncumEffect_uValue_str;
ActorValueCatalog* BSTSingletonImplicit_ActorValue_QInstance();

float GamePlayFormulas_GetMovementSpeedBase(ValueOwner* owner, float baseAmount, float rating)
{
    const float maximum = fMoveWeightMax_uValue_str;
    const float clampedRating = rating > maximum ? maximum : rating;

    const float adjustment = fMoveWeightMin_uValue_str;
    float amount = (1.0f - ((adjustment + clampedRating) / (maximum - adjustment)) * fMoveEncumEffect_uValue_str) * baseAmount;
    ActorValueCatalog* catalog = BSTSingletonImplicit_ActorValue_QInstance();
    const ValueOwnerDispatch* dispatch = owner->dispatch;
    const float multiplier = dispatch->readValue(owner, catalog->entries[0x238 / sizeof(void*)]) * 0.01f;
    if (multiplier > 0.0f)
        amount *= multiplier;
    return amount;
}
}   // namespace ns_GamePlayFormulas_GetMovementSpeedBase

// @f4 0x140663bc0
namespace ns_GamePlayFormulas_GetHavokMovementMult {
// addr: 0x140663bc0
// src: public symbols, PC_PDB_2019 0x140663bc0 GamePlayFormulas::GetHavokMovementMult
extern float real_3f800000;
extern float fMoveWeightMax_uValue_str;
extern float fMoveWeightMin_uValue_str;
extern float fMoveWeightFactorSpeedPercentageMin_uValue_str;
float GamePlayFormulas_GetHavokMovementMult(float afDrawnWeaponWeight) {
    float result = real_3f800000;
    if (afDrawnWeaponWeight > 0.0f) {
        float hi = fMoveWeightMax_uValue_str;
        float w = afDrawnWeaponWeight;
        if (w >= hi) w = hi;
        float lo = fMoveWeightMin_uValue_str;
        if (!(w > lo)) w = lo;
        result = (real_3f800000 - (w - lo) / (hi - lo)) * (real_3f800000 - fMoveWeightFactorSpeedPercentageMin_uValue_str) + fMoveWeightFactorSpeedPercentageMin_uValue_str;
    }
    return result;
}
}   // namespace ns_GamePlayFormulas_GetHavokMovementMult

// @f4 0x140663cd0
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

// @f4 0x140663da0
namespace ns_GamePlayFormulas_GetActorFlyWalkSpeed {
extern "C" float fMoveFlyWalkMult_uValue_str;

extern "C" float GamePlayFormulas_GetActorWalkSpeed();

float GamePlayFormulas_GetActorFlyWalkSpeed(float scalar)
{
    float val = GamePlayFormulas_GetActorWalkSpeed();
    float factor = fMoveFlyWalkMult_uValue_str;
    return val * factor;
}
}   // namespace ns_GamePlayFormulas_GetActorFlyWalkSpeed

// @f4 0x140663dd0
namespace ns_GamePlayFormulas_GetActorFlyRunSpeed {
extern "C" float fMoveFlyRunMult_uValue_str;

extern "C" float GamePlayFormulas_GetActorRunSpeed();

float GamePlayFormulas_GetActorFlyRunSpeed(float scalar)
{
    float val = GamePlayFormulas_GetActorRunSpeed();
    float factor = fMoveFlyRunMult_uValue_str;
    return val * factor;
}
}   // namespace ns_GamePlayFormulas_GetActorFlyRunSpeed

// @f4 0x140663e00
namespace ns_GamePlayFormulas_GetActorAmmoDesirability {
// Reasoned: a 16-bit value as a float (SSE2 integer conversion).
float GamePlayFormulas_GetActorAmmoDesirability(uint16_t value)
{
    return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(value)));
}
}   // namespace ns_GamePlayFormulas_GetActorAmmoDesirability

// @f4 0x140663e20
namespace ns_GamePlayFormulas_GetActorClothingDesirability {
// Reasoned: an unsigned 32-bit value as a float.
float GamePlayFormulas_GetActorClothingDesirability(uint32_t value)
{
    return (float)value;
}
}   // namespace ns_GamePlayFormulas_GetActorClothingDesirability

// @f4 0x140663e40
namespace ns_GamePlayFormulas_GetActorArmorDesirability {
// Adds two floats.
float GamePlayFormulas_GetActorArmorDesirability(float left, float right)
{
    return left + right;
}
}   // namespace ns_GamePlayFormulas_GetActorArmorDesirability

// @f4 0x140663e50
namespace ns_GamePlayFormulas_GetActorMaxEncumbrance {
extern "C" float fActorStrengthEncumbranceMult_uValue_str;

extern "C" float GamePlayFormulas_GetActorMaxEncumbrance(float a)
{
    float b = fActorStrengthEncumbranceMult_uValue_str * a;
    return b >= 0.0f ? b : 0.0f;
}
}   // namespace ns_GamePlayFormulas_GetActorMaxEncumbrance

// @f4 0x140663e70
namespace ns_GamePlayFormulas_GetActorObjectDesirability {
// Reasoned: an unsigned 32-bit value as a float.
float GamePlayFormulas_GetActorObjectDesirability(uint32_t value)
{
    return (float)value;
}
}   // namespace ns_GamePlayFormulas_GetActorObjectDesirability

// @f4 0x140663e90
namespace ns_GamePlayFormulas_CalcLowLevelNPCHealthMult {
extern int iLowLevelNPCMaxLevel_uValue_str;
extern float fLowLevelNPCBaseHealthMult_uValue_str;

float GamePlayFormulas_CalcLowLevelNPCHealthMult(int index)
{
    int count = iLowLevelNPCMaxLevel_uValue_str;
    float result = 1.0f;
    if (index < count)
    {
        float range = 1.0f - fLowLevelNPCBaseHealthMult_uValue_str;
        float ratio = (float)index / (float)count;
        result = ratio * range + fLowLevelNPCBaseHealthMult_uValue_str;
    }
    return result;
}
}   // namespace ns_GamePlayFormulas_CalcLowLevelNPCHealthMult

// @f4 0x140663ee0
namespace ns_GamePlayFormulas_CalcPCBaseHealth {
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
}   // namespace ns_GamePlayFormulas_CalcPCBaseHealth

// @f4 0x140663f40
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
    afCondition2 = afCondition2 * 0.1f;
    afCondition1 = afCondition1 * 0.1f;
    float skillBonus = (fRepairMax_uValue_str - fRepairMin_uValue_str) * fSkill * 0.01f;
    float lo = !(afCondition1 >= afCondition2) ? afCondition1 : afCondition2;
    lo = lo * fRepairScavengeMult_uValue_str;
    float range = fRepairSkillMax_uValue_str - fRepairSkillBase_uValue_str;
    float cap = range * fSkill * 0.01f + fRepairSkillBase_uValue_str;
    float hi = afCondition1 > afCondition2 ? afCondition1 : afCondition2;
    float result = fRepairMin_uValue_str + hi + skillBonus + lo;
    if (result >= cap)
        result = cap;
    if (apiMinSkillNeeded) {
        int hh = (int)RoundHalfUp(hi * 100.0f);
        int rr = (int)RoundHalfUp(result * 100.0f);
        if (rr <= hh)
            *apiMinSkillNeeded = (int)((hi + 0.1f - fRepairSkillBase_uValue_str) * 100.0f / range);
    }
    return result * 10.0f;
}
}   // namespace ns_GamePlayFormulas_GetRepairedCondition

// @f4 0x140664180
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

void GamePlayFormulas_CalculatePotionDurationMagnitude(float& magnitude, float& duration, float baseCost, float potionValue,
    int apparatus, bool harmful, float retort, float alembic, float calcinator, bool suppress)
{
    magnitude = powf(fPotionT1MagMult_uValue_str * potionValue / baseCost, 1.0f / (fMagicCostScale_uValue_str + 1.0f));
    duration = magnitude / fPotionT1MagMult_uValue_str / fMagicDurMagBaseCostMult_uValue_str;
    switch (apparatus) {
    case RetortAndCalcinator:
        if (!harmful && !suppress) {
            magnitude += magnitude * retort * fPotionT1RetMagMult_uValue_str + duration * calcinator * fPotionT1CalMagMult_uValue_str;
            duration += duration * retort * fPotionT1RetDurMult_uValue_str + duration * calcinator * fPotionT1CalMagMult_uValue_str;
        } else {
            magnitude += fPotionT1CalMagMult_uValue_str * calcinator * magnitude;
            duration += fPotionT1CalMagMult_uValue_str * calcinator * duration;
        }
        break;
    case Retort:
        if (!harmful && !suppress) {
            magnitude *= fPotionT1RetMagMult_uValue_str * retort + 1.0f;
            duration *= fPotionT1RetDurMult_uValue_str * retort + 1.0f;
        }
        // A harmful effect also receives the alembic adjustment.
    case Alembic:
        if (harmful && !suppress) {
            magnitude *= fPotionT1AleMagMult_uValue_str * alembic + 1.0f;
            duration *= fPotionT1AleDurMult_uValue_str * alembic + 1.0f;
        }
        break;
    case AlembicAndCalcinator:
        if (harmful && !suppress) {
            float magnitudeAdjustment = fPotionT1CalMagMult_uValue_str * calcinator * magnitude;
            magnitudeAdjustment += fPotionT1AleMagMult_uValue_str * alembic * magnitude;
            magnitude += magnitudeAdjustment;
            float durationAdjustment = fPotionT1CalMagMult_uValue_str * calcinator * duration;
            durationAdjustment += fPotionT1AleDurMult_uValue_str * alembic * duration;
            duration += durationAdjustment;
        } else {
            magnitude += fPotionT1CalMagMult_uValue_str * calcinator * magnitude;
            duration += fPotionT1CalMagMult_uValue_str * calcinator * duration;
        }
        // Apply the standalone calcinator adjustment after the combined one.
    case Calcinator:
        magnitude += fPotionT1CalMagMult_uValue_str * calcinator * magnitude;
        duration += fPotionT1CalMagMult_uValue_str * calcinator * duration;
        break;
    }
}
}   // namespace ns_GamePlayFormulas_CalculatePotionDurationMagnitude

// @f4 0x140664580
namespace ns_GamePlayFormulas_CalculatePotionMagnitude {
extern float fMagicDurMagBaseCostMult_uValue_str;   // the ratio divisor setting
extern float fMagicCostScale_uValue_str;   // the curve exponent setting (its reciprocal is used)
extern float fPotionT3RetMagMult_uValue_str;   // the first bonus factor setting
extern float fPotionT3CalMagMult_uValue_str;   // the extra bonus factor setting
extern float fPotionT3AleMagMult_uValue_str;   // the second bonus factor setting

// src: reasoned name (a scaled chance; the real name is not known yet).
// The base value is (value / scale / divisor) ^ (1 / exponent); kinds 1-5 add bonuses from the given factors
// unless excluded.
void GamePlayFormulas_CalculatePotionMagnitude(float* result, float scale, float value, int32_t kind, bool second, float first, float secondValue,
                   float extra, bool excluded)
{
    const float base = powf(value / scale / fMagicDurMagBaseCostMult_uValue_str, 1.0f / fMagicCostScale_uValue_str);
    *result = base;
    switch (kind) {
    case 1:
        if (!second) {
            if (!excluded) {
                *result = base * first * fPotionT3RetMagMult_uValue_str + base;
            }
            break;
        }
        // fall through
    case 2:
        if (second && !excluded) {
            *result = base * secondValue * fPotionT3AleMagMult_uValue_str + base;
        }
        break;
    case 4:
        if (!second && !excluded) {
            *result = base * first * fPotionT3RetMagMult_uValue_str * extra * fPotionT3CalMagMult_uValue_str + base;
            break;
        }
        // fall through
    case 3:
        *result = base * extra * fPotionT3CalMagMult_uValue_str + base;
        break;
    case 5:
        if (second && !excluded) {
            *result = base * secondValue * fPotionT3AleMagMult_uValue_str * extra * fPotionT3CalMagMult_uValue_str + base;
        } else {
            *result = base * extra * fPotionT3CalMagMult_uValue_str + base;
        }
        break;
    }
}
}   // namespace ns_GamePlayFormulas_CalculatePotionMagnitude

// @f4 0x1406646f0
namespace ns_GamePlayFormulas_SwimBreathTime {
extern float fActorSwimBreathTime_uValue_str;

void BGSEntryPoint_HandleEntryPoint(void* unused, void* object, float* outValue);

struct FormWithType {
    uint8_t unk00[0x1a];
    uint8_t typeCode;
};

float GamePlayFormulas_SwimBreathTime(FormWithType* form)
{
    float value;
    FormWithType* target = 0;
    if (form->typeCode == 0x41)
        target = form;
    value = fActorSwimBreathTime_uValue_str;

    if (target != 0)
        BGSEntryPoint_HandleEntryPoint(0, target, &value);

    return value;
}
}   // namespace ns_GamePlayFormulas_SwimBreathTime

// @f4 0x140664730
namespace ns_GamePlayFormulas_SwimBreathDamage {
extern "C" float fActorSwimBreathDamage_uValue_str;

float GamePlayFormulas_SwimBreathDamage(int32_t scalar)
{
    float factor = fActorSwimBreathDamage_uValue_str;
    float val = (float)scalar;
    return val * factor;
}
}   // namespace ns_GamePlayFormulas_SwimBreathDamage

// @f4 0x140664750
namespace ns_GamePlayFormulas_CalcImpactShaderAmount {
extern "C" float fImpactShaderMaxDistance_uValue_str;
extern "C" float real_3f800000;
extern "C" float fImpactShaderMaxMagnitude_uValue_str;
extern "C" float fImpactShaderMinMagnitude_uValue_str;

extern "C" float GamePlayFormulas_CalcImpactShaderAmount(float x)
{
    float limit = fImpactShaderMaxDistance_uValue_str;
    if (x > limit) {
        return 0.0f;
    }
    float t = x / limit;
    float result = (real_3f800000 - t) * (fImpactShaderMaxMagnitude_uValue_str - fImpactShaderMinMagnitude_uValue_str) + fImpactShaderMinMagnitude_uValue_str;
    return result;
}
}   // namespace ns_GamePlayFormulas_CalcImpactShaderAmount

// @f4 0x1406647a0
namespace ns_GamePlayFormulas_GetForceLockChance {
extern "C" float fLockSkillMult_uValue_str;
extern "C" float fLockSkillBase_uValue_str;
extern "C" float fLockMaxChance_uValue_str;
extern "C" float real_3c23d70a;
extern "C" float fLockMinChance_uValue_str;

extern "C" float GamePlayFormulas_GetForceLockChance(float xmm0, int edx)
{
    float v = fLockSkillMult_uValue_str * xmm0;
    v = v + fLockSkillBase_uValue_str;
    v = v - static_cast<float>(edx);
    v = v * real_3c23d70a;
    if (v >= fLockMaxChance_uValue_str) {
        v = fLockMaxChance_uValue_str;
    }
    float result = fLockMinChance_uValue_str;
    if (v > result) {
        result = v;
    }
    return result;
}
}   // namespace ns_GamePlayFormulas_GetForceLockChance

// @f4 0x1406647f0
namespace ns_GamePlayFormulas_CanPickLockGateCheck {
extern float real_bf800000;
extern void* pPlayer_2;

void BGSEntryPoint_HandleEntryPoint(uint32_t id, void* context, float* value);

bool GamePlayFormulas_CanPickLockGateCheck(uint32_t threshold)
{
    float value = real_bf800000;
    BGSEntryPoint_HandleEntryPoint(0x3e, pPlayer_2, &value);
    return value >= (float)(int)threshold;
}
}   // namespace ns_GamePlayFormulas_CanPickLockGateCheck

// @f4 0x1406648d0
namespace ns_GamePlayFormulas_GetHackingWordLength {
// Returns 4 + 2 * index, plus one when the flag is set, capped at 12.  src: reasoned name
unsigned int GetClampedSlot(unsigned int index, bool flag)
{
    unsigned int slot = index * 2 + (flag ? 1 : 0) + 4;
    return slot > 12 ? 12 : slot;
}
}   // namespace ns_GamePlayFormulas_GetHackingWordLength

// @f4 0x1406648f0
namespace ns_GamePlayFormulas_CanHackGateCheck {
extern "C" void BGSEntryPoint_HandleEntryPoint(int id, void* param, float* out);
extern "C" float real_bf800000;
extern "C" void* pPlayer_2;

extern "C" bool GamePlayFormulas_CanHackGateCheck(int value)
{
    float result = real_bf800000;
    BGSEntryPoint_HandleEntryPoint(0x62, pPlayer_2, &result);
    return result >= static_cast<float>(value);
}
}   // namespace ns_GamePlayFormulas_CanHackGateCheck

// @f4 0x140664940
namespace ns_GamePlayFormulas_GetLockXPReward {
float GamePlayFormulas_GetLockXPReward(unsigned int auiArg0)
{
	float uResult = 0.0f;
	switch (auiArg0)
	{
	case 0:
		uResult = 30.0f;
		break;
	case 1:
		uResult = 40.0f;
		break;
	case 2:
		uResult = 50.0f;
		break;
	case 3:
		uResult = 60.0f;
		break;
	}
	return uResult;
}
}   // namespace ns_GamePlayFormulas_GetLockXPReward

// @f4 0x140664980
namespace ns_GamePlayFormulas_CalcSprintingActionPoints {
extern "C" float fSprintActionPointsWeightMult_uValue_str;
extern "C" float fSprintActionPointsWeightBase_uValue_str;
extern "C" float fSprintActionPointsEndMult_uValue_str;
extern "C" float fSprintActionPointsEndBase_uValue_str;
extern "C" float fSprintActionPointsDrainMult_uValue_str;

extern "C" float GamePlayFormulas_CalcSprintingActionPoints(float x, float y, float z)
{
    float a = fSprintActionPointsWeightMult_uValue_str * x + fSprintActionPointsWeightBase_uValue_str;
    a *= y;
    float b = fSprintActionPointsEndMult_uValue_str * z + fSprintActionPointsEndBase_uValue_str;
    return a * b * fSprintActionPointsDrainMult_uValue_str;
}
}   // namespace ns_GamePlayFormulas_CalcSprintingActionPoints

// @f4 0x1406649d0
namespace ns_GamePlayFormulas_SetBarterRef {
extern uint32_t nsCalculateItemValue_hBarterRef;

// Stores the value globally.
void GamePlayFormulas_SetBarterRef(const uint32_t* value)
{
    nsCalculateItemValue_hBarterRef = *value;
}
}   // namespace ns_GamePlayFormulas_SetBarterRef

// @f4 0x1406649e0
namespace ns_GamePlayFormulas_SetBarterSelling {
// mov byte ptr [rip -> nsCalculateItemValue_bSellingItem], cl. // src: reasoned name

extern "C" { extern unsigned char nsCalculateItemValue_bSellingItem; }

void GamePlayFormulas_SetBarterSelling(char v)
{
    nsCalculateItemValue_bSellingItem = v;
}
}   // namespace ns_GamePlayFormulas_SetBarterSelling

// @f4 0x140664b30
namespace ns_GamePlayFormulas_GetRequiredExperiencePoints {
extern int iXPBumpBase_uValue_str;
extern int iXPBase_uValue_str;
extern float real_3f000000;

// src: reasoned name - quadratic response curve
float GamePlayFormulas_GetRequiredExperiencePoints(unsigned int x) {
    float base = (float)iXPBumpBase_uValue_str;
    float x1 = (float)(x - 1);
    float x2 = (float)(x - 2);
    unsigned int product = (x - 1) * iXPBase_uValue_str;
    float extra = (float)product;
    return base * real_3f000000 * x1 * x2 + extra;
}
}   // namespace ns_GamePlayFormulas_GetRequiredExperiencePoints

// @f4 0x140664c50
namespace ns_GamePlayFormulas_GetDifficultyMultiplier {
extern void** BSTSingletonImplicit_ActorValue_QInstance();
extern Setting* pDiffMultHPToPC[];
extern Setting* pDiffMultHPByPC[];
extern Setting* pDiffMultXP[];
extern float real_3f800000;

float GamePlayFormulas_GetDifficultyMultiplier(int index, void* key, bool flag)
{
    if (key == BSTSingletonImplicit_ActorValue_QInstance()[27]) {
        if (flag)
            return pDiffMultHPToPC[index]->uValue.f;
        return pDiffMultHPByPC[index]->uValue.f;
    }
    if (key == BSTSingletonImplicit_ActorValue_QInstance()[26])
        return pDiffMultXP[index]->uValue.f;
    return real_3f800000;
}
}   // namespace ns_GamePlayFormulas_GetDifficultyMultiplier

// @f4 0x140664d10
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

void GamePlayFormulas_GetDifficultyLegendaryMultipliers(int index, uint32_t* firstOut, uint32_t* secondOut)
{
    firstOut[0] = lambda_1472f570_operator_call_helper.entries[index]->value;
    secondOut[0] = lambda_1472f570_operator_call_helper.entries[index + 10]->value;
}
}   // namespace ns_GamePlayFormulas_GetDifficultyLegendaryMultipliers

// @f4 0x140664db0
namespace ns_GamePlayFormulas_ShouldRewardExperienceForKill {
extern "C" float fXPDeathRewardHealthThreshold_uValue_str;

bool GamePlayFormulas_ShouldRewardExperienceForKill(float val, float scalar)
{
    float threshold = fXPDeathRewardHealthThreshold_uValue_str;
    float limit = scalar * threshold;
    return val >= limit;
}
}   // namespace ns_GamePlayFormulas_ShouldRewardExperienceForKill

// @f4 0x140664dd0
namespace ns_GamePlayFormulas_GetLockPickSkillUsage {
float GamePlayFormulas_GetLockPickSkillUsage(unsigned int auiArg0)
{
	float uResult = 0.0f;
	switch (auiArg0)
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
}   // namespace ns_GamePlayFormulas_GetLockPickSkillUsage

// @f4 0x140664e10
namespace ns_GamePlayFormulas_GetLockPickBrokenSkillUsage {
extern float fSkillUsageLockPickBroken_uValue_str;

float GamePlayFormulas_GetLockPickBrokenSkillUsage()
{
    return fSkillUsageLockPickBroken_uValue_str;
}
}   // namespace ns_GamePlayFormulas_GetLockPickBrokenSkillUsage

// @f4 0x140664e20
namespace ns_GamePlayFormulas_GetSweetSpotAngle {
// GamePlayFormulas_GetSweetSpotAngle: computes a scaled value: (rate * a_value + offset) * a_scale times the
// multiplier for a_kind (0..3, none otherwise), plus a_count times the per-unit bonus.

extern float fLockpickSkillSweetSpotMult_uValue_str;
extern float fLockpickSkillSweetSpotBase_uValue_str;
extern float fLockpickBrokenPicksMult_uValue_str;
extern float fSweetSpotEasy_uValue_str;
extern float fSweetSpotAverage_uValue_str;
extern float fSweetSpotHard_uValue_str;
extern float fSweetSpotVeryHard_uValue_str;

float GamePlayFormulas_GetSweetSpotAngle(float a_value, int a_kind, unsigned int a_count, float a_scale)
{
    float base = (fLockpickSkillSweetSpotMult_uValue_str * a_value + fLockpickSkillSweetSpotBase_uValue_str) * a_scale;
    float bonus = static_cast<float>(a_count) * fLockpickBrokenPicksMult_uValue_str;
    float multiplier = 0.0f;
    switch (a_kind) {
    case 0:
        multiplier = fSweetSpotEasy_uValue_str;
        break;
    case 1:
        multiplier = fSweetSpotAverage_uValue_str;
        break;
    case 2:
        multiplier = fSweetSpotHard_uValue_str;
        break;
    case 3:
        multiplier = fSweetSpotVeryHard_uValue_str;
        break;
    }
    return multiplier * base + bonus;
}
}   // namespace ns_GamePlayFormulas_GetSweetSpotAngle

// @f4 0x140664eb0
namespace ns_GamePlayFormulas_GetPartialPickAngle {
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
    float v4 = v2 + fLockpickSkillPartialPickBase_uValue_str;
    float f = 0.0f;
    if (auiLockLevel != 0)
    {
        switch (auiLockLevel)
        {
        case 1:
            return fPartialPickAverage_uValue_str * v4;
        case 2:
            return fPartialPickHard_uValue_str * v4;
        case 3:
            return fPartialPickVeryHard_uValue_str * v4;
        default:
            break;
        }
    }
    else
    {
        f = fPartialPickEasy_uValue_str;
    }
    return f * v4;
}
}   // namespace ns_GamePlayFormulas_GetPartialPickAngle

// @f4 0x140664f20
namespace ns_GamePlayFormulas_GetPickBreakSeconds {
extern const float fLockpickBreakSkillBase_uValue_str;
extern const float fLockpickBreakSkillMult_uValue_str;
extern const float fLockpickBreakApprentice_uValue_str;
extern const float fLockpickBreakAdept_uValue_str;
extern const float fLockpickBreakExpert_uValue_str;
extern const float fLockpickBreakMaster_uValue_str;

float GamePlayFormulas_GetPickBreakSeconds(float input, int32_t level, float scale)
{
    float levelScale = 0.0f;
    switch (level)
    {
    case 0: levelScale = fLockpickBreakApprentice_uValue_str; break;
    case 1: levelScale = fLockpickBreakAdept_uValue_str; break;
    case 2: levelScale = fLockpickBreakExpert_uValue_str; break;
    case 3: levelScale = fLockpickBreakMaster_uValue_str; break;
    }

    return (fLockpickBreakSkillMult_uValue_str * input + fLockpickBreakSkillBase_uValue_str) * (levelScale * scale);
}
}   // namespace ns_GamePlayFormulas_GetPickBreakSeconds

// @f4 0x140664f80
namespace ns_GamePlayFormulas_GetSneakPerSecondSkillUsage {
extern int iSkillUsageSneakFullDetection_uValue_str;
extern float fSkillUsageSneakPerSecond_uValue_str;

float GamePlayFormulas_GetSneakPerSecondSkillUsage(int a1) {
    if (a1 == 0 || a1 >= iSkillUsageSneakFullDetection_uValue_str || a1 == -1000)
        return 0.0f;
    return fSkillUsageSneakPerSecond_uValue_str;
}
}   // namespace ns_GamePlayFormulas_GetSneakPerSecondSkillUsage

// @f4 0x140664fb0
namespace ns_GamePlayFormulas_GetRechargeSkillUsage {
extern "C" float fSkillUsageRechargeMult_uValue_str;

float GamePlayFormulas_GetRechargeSkillUsage(float scalar)
{
    float factor = fSkillUsageRechargeMult_uValue_str;
    return scalar * factor;
}
}   // namespace ns_GamePlayFormulas_GetRechargeSkillUsage

// @f4 0x140664fd0
namespace ns_GamePlayFormulas_CalculateEnchantingPower {
extern SettingT<GameSettingCollection> fEnchantingSkillFactor;

namespace GamePlayFormulas {
float CalculateEnchantingPower(float basePower, float skill)  // src: PC_PDB_2019 0x140664fd0
{
    const float skillPower = (skill * 0.01f) * (fEnchantingSkillFactor.uValue.f - 1.0f) + 1.0f;
    const float skillScale = (skill - 14.0f) * (1.0f / 85.0f);
    const float scale = skillScale > 0.01f ? skillScale : 0.01f;
    return ((skillPower - 1.0f) * scale + 1.0f) * basePower;
}
}
}   // namespace ns_GamePlayFormulas_CalculateEnchantingPower

// @f4 0x140665030
namespace ns_GamePlayFormulas_CalculateEnchantingCost {
extern float fEnchantingSkillCostBase_uValue_str;
extern float fEnchantingSkillCostScale_uValue_str;
extern float fEnchantingCostExponent_uValue_str;
extern float fEnchantingSkillCostMult_uValue_str;
extern const float real_3f800000;

// Falloff curve: (1 - (k0 * distance)^k1) * strength^k2 * k3.
float GamePlayFormulas_CalculateEnchantingCost(float strength, float distance) {
    float falloff = real_3f800000 - powf(fEnchantingSkillCostBase_uValue_str * distance, fEnchantingSkillCostScale_uValue_str);
    return falloff * (powf(strength, fEnchantingCostExponent_uValue_str) * fEnchantingSkillCostMult_uValue_str);
}
}   // namespace ns_GamePlayFormulas_CalculateEnchantingCost

// @f4 0x1406652b0
namespace ns_GamePlayFormulas_CalculateVATSCriticalChargeReward {
struct ActorValueInfo;

// Global settings; 0x140 holds the actor value the calculation reads.
struct GameSettings
{
    uint8_t pad000[0x140];
    ActorValueInfo* actorValue;  // 0x140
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
struct ItemData
{
    ItemBase* base;    // 0x00
    ItemExtra* extra;  // 0x08
};

struct Actor;

extern const float fVATSCriticalChargeMult_uValue_str;
extern const float fVATSCriticalChargeBase_uValue_str;
extern const float fVATSCriticalChargeBonusMult_uValue_str;
extern Actor* pPlayer_2;

GameSettings* BSTSingletonImplicit_ActorValue_QInstance();
void BGSEntryPoint_HandleEntryPoint(int entryPoint, Actor* actor, float* value);

// Computes the value from the owner's actor value plus the item's weight, then applies perk entry point 0x77.
float GamePlayFormulas_CalculateVATSCriticalChargeReward(ActorValueOwner* owner, ItemData* item)
{
    float scale = fVATSCriticalChargeMult_uValue_str;
    float offset = fVATSCriticalChargeBase_uValue_str;
    ActorValueInfo* info = BSTSingletonImplicit_ActorValue_QInstance()->actorValue;
    float value = owner->GetActorValue(info) * scale + offset;
    if (item->base)
    {
        value += (item->extra ? item->extra->weight : item->base->weight) * fVATSCriticalChargeBonusMult_uValue_str;
    }
    BGSEntryPoint_HandleEntryPoint(0x77, pPlayer_2, &value);
    return value;
}
}   // namespace ns_GamePlayFormulas_CalculateVATSCriticalChargeReward

// @f4 0x140665520
namespace ns_GamePlayFormulas_lambda_ee28a736_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_ee28a736_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_ee28a736_operator_call

// @f4 0x1406655a0
namespace ns_GamePlayFormulas_lambda_8add289a_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_8add289a_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_8add289a_operator_call

// @f4 0x140665620
namespace ns_GamePlayFormulas_lambda_a70f166c_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_a70f166c_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_a70f166c_operator_call

// @f4 0x1406656a0
namespace ns_GamePlayFormulas_lambda_3397413c_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_3397413c_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_3397413c_operator_call

// @f4 0x140665720
namespace ns_GamePlayFormulas_lambda_22602310_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool GamePlayFormulas_lambda_22602310_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_GamePlayFormulas_lambda_22602310_operator_call

// @f4 0x1406657b0
namespace ns_GamePlayFormulas_lambda_e0316cb8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool GamePlayFormulas_lambda_e0316cb8_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_e0316cb8_operator_call

// @f4 0x1406657d0
namespace ns_GamePlayFormulas_lambda_e0316cb8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool GamePlayFormulas_lambda_e0316cb8_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_e0316cb8_helper_func_cdecl

// @f4 0x140665840
namespace ns_GamePlayFormulas_lambda_ec161006_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool GamePlayFormulas_lambda_ec161006_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_ec161006_operator_call

// @f4 0x140665890
namespace ns_GamePlayFormulas_lambda_ec161006_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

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
}   // namespace ns_GamePlayFormulas_lambda_ec161006_helper_func_cdecl

// @f4 0x1406658f0
namespace ns_GamePlayFormulas_lambda_8c3fbd09_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool GamePlayFormulas_lambda_8c3fbd09_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_8c3fbd09_operator_call

// @f4 0x140665940
namespace ns_GamePlayFormulas_lambda_8c3fbd09_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GamePlayFormulas_lambda_8c3fbd09_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_8c3fbd09_helper_func_cdecl

// @f4 0x1406659a0
namespace ns_GamePlayFormulas_lambda_1e7dba1c_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool GamePlayFormulas_lambda_1e7dba1c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_1e7dba1c_operator_call

// @f4 0x1406659c0
namespace ns_GamePlayFormulas_lambda_1e7dba1c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool GamePlayFormulas_lambda_1e7dba1c_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, object);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_1e7dba1c_helper_func_cdecl

// @f4 0x1406659f0
namespace ns_GamePlayFormulas_lambda_2810fcd9_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool GamePlayFormulas_lambda_2810fcd9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_2810fcd9_operator_call

// @f4 0x140665a10
namespace ns_GamePlayFormulas_lambda_2810fcd9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool GamePlayFormulas_lambda_2810fcd9_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, object);
    return true;
}
}   // namespace ns_GamePlayFormulas_lambda_2810fcd9_helper_func_cdecl

// @f4 0x140665a80
namespace ns_ActorValue_QEXPERIENCE {
// ActorValue_QEXPERIENCE: the pointer at +0xD0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    void*    value;  // D0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QEXPERIENCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QEXPERIENCE

// @f4 0x140665aa0
namespace ns_ActorValue_QLUCK {
// ActorValue_QLUCK: the pointer at +0x140 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    void*    value;  // 140
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLUCK()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QLUCK

// @f4 0x142a297e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GamePlayFormulas

// @f4 0x142a29810
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GamePlayFormulas {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GamePlayFormulas(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GamePlayFormulas

// @f4 0x142a29820
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GamePlayFormulas {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GamePlayFormulas

// @f4 0x142a29870
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas

// @f4 0x142a29880
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas

// @f4 0x142a29890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas

// @f4 0x142a298a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas

// @f4 0x142a298b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas

// @f4 0x142a298c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas

// @f4 0x142a298d0
namespace ns_init_DEG_15_GamePlayFormulas {
extern float DEG_1_GamePlayFormulas;
extern float real_41700000;
extern float DEG_15_GamePlayFormulas;

void init_DEG_15_GamePlayFormulas()
{
	DEG_15_GamePlayFormulas = real_41700000 * DEG_1_GamePlayFormulas;
}
}   // namespace ns_init_DEG_15_GamePlayFormulas

// @f4 0x142a298f0
namespace ns_init_DEG_1_GamePlayFormulas {
extern float DEG_TO_RAD_GamePlayFormulas;
extern float DEG_1_GamePlayFormulas;

void init_DEG_1_GamePlayFormulas()
{
    DEG_1_GamePlayFormulas = DEG_TO_RAD_GamePlayFormulas;
}
}   // namespace ns_init_DEG_1_GamePlayFormulas

// @f4 0x142a29910
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_GamePlayFormulas {
extern unsigned char EmptyIdentifierSC_GamePlayFormulas[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_GamePlayFormulas()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_GamePlayFormulas, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_GamePlayFormulas

// @f4 0x142a29f40
namespace ns_init_bhkConvert_fBS2HkScaleSC_GamePlayFormulas {
extern float fHk2BSScaleSC_GamePlayFormulas;
extern float fBS2HkScaleSC_GamePlayFormulas;

float init_bhkConvert_fBS2HkScaleSC_GamePlayFormulas()
{
    fBS2HkScaleSC_GamePlayFormulas = 1.0f / fHk2BSScaleSC_GamePlayFormulas;
    return 1.0f / fHk2BSScaleSC_GamePlayFormulas;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_GamePlayFormulas

// @f4 0x142a2f9f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GamePlayFormulas {
extern float DEG_15_GamePlayFormulas;
extern float fMaxAngleToConsiderForwardC_GamePlayFormulas;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_GamePlayFormulas()
{
    fMaxAngleToConsiderForwardC_GamePlayFormulas = DEG_15_GamePlayFormulas;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GamePlayFormulas

// @f4 0x142a33c90
namespace ns_init_Movement_Constants_fSmallAngleS_GamePlayFormulas {
extern float DEG_1_GamePlayFormulas;
extern float fSmallAngleS_GamePlayFormulas;

void init_Movement_Constants_fSmallAngleS_GamePlayFormulas()
{
    fSmallAngleS_GamePlayFormulas = DEG_1_GamePlayFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_GamePlayFormulas

// @f4 0x142a33cb0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GamePlayFormulas {
extern float DEG_1_GamePlayFormulas;
extern float fSmallAngleSpeedS_GamePlayFormulas;

void init_Movement_Constants_fSmallAngleSpeedS_GamePlayFormulas()
{
    fSmallAngleSpeedS_GamePlayFormulas = DEG_1_GamePlayFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GamePlayFormulas

// @f4 0x142a358d0
namespace ns_init_nsCalculateItemValue_hBarterRef {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int nsCalculateItemValue_hBarterRef;

void init_nsCalculateItemValue_hBarterRef()
{
	nsCalculateItemValue_hBarterRef = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_nsCalculateItemValue_hBarterRef

// @f4 0x142a37bc0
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

// @f4 0x142a37bf0
namespace ns_init_bhkConvert_vHk2BSScaleSC_GamePlayFormulas {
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
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_GamePlayFormulas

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
    uint64_t           unk08;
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
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GamePlayFormulas

// @f4 0x142b9e220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GamePlayFormulas

// @f4 0x142b9e230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_GamePlayFormulas

// @f4 0x142b9e240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_GamePlayFormulas

// @f4 0x142b9e250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_GamePlayFormulas

// @f4 0x142b9e260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_GamePlayFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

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
    virtual void v1();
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
    virtual void v1();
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
    virtual void v1();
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
    virtual void v1();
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
