// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include "Setting.h"
#include <emmintrin.h>

// @f4 0x14065ef90
namespace ns_CombatFormulas_GetDamageSkillMultiplier {
struct Object;

struct Object
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual unsigned char unk50();
};

extern float fDamageSkillMin_uValue_str;
extern float fDamageSkillMax_uValue_str;
extern float fDamagePCSkillMin_uValue_str;
extern float fDamagePCSkillMax_uValue_str;

float CombatFormulas_GetDamageSkillMultiplier(Object* apArg1, float apArg2)
{
    if (apArg1 != 0)
    {
        if (apArg1->unk50() != 0)
        {
            return ((fDamagePCSkillMax_uValue_str - fDamagePCSkillMin_uValue_str) * (apArg2 * 0.01f)) + fDamagePCSkillMin_uValue_str;
        }
    }
    return ((fDamageSkillMax_uValue_str - fDamageSkillMin_uValue_str) * (apArg2 * 0.01f)) + fDamageSkillMin_uValue_str;
}
}   // namespace ns_CombatFormulas_GetDamageSkillMultiplier

// @f4 0x14065f010
namespace ns_CombatFormulas_CalcWeaponDamage {
void CombatFormulas_CalcWeaponDamage_TESAmmo(void* a, void* b, void* c, float d, float e);

// Reasoned: CombatFormulas_CalcWeaponDamage_TESAmmo without the third argument.
void CombatFormulas_CalcWeaponDamage(void* a, void* b, float d, float e)
{
    CombatFormulas_CalcWeaponDamage_TESAmmo(a, b, NULL, d, e);
}
}   // namespace ns_CombatFormulas_CalcWeaponDamage

// @f4 0x14065f030
namespace ns_CombatFormulas_CalcWeaponDamage_TESAmmo {
class TESAmmo;
class ActorValueInfo {
public:
  char definition[0x170];
  int eAVType;
};
class ActorValue {
public:
  char attributes[0x150];
  ActorValueInfo *pMELEE_DAMAGE;
  char damageValues[0xf0];
  ActorValueInfo *pSTRENGTH;
  char specialValues[0x10];
  ActorValueInfo *pUNARMED_DAMAGE;
};
class ActorValueOwner;
struct ActorValueOps {
  void (*destroy)(ActorValueOwner *);
  float (*getValue)(const ActorValueOwner *, const ActorValueInfo &);
  void (*otherValueOperations[8])();
  bool (*isPlayer)(const ActorValueOwner *);
};
class ActorValueOwner {
public:
  ActorValueOps *ops;
  float get(const ActorValueInfo *value) const {
    return ops->getValue(this, *value);
  }
};
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
  const ActorValueOwner *valueOwner() const {
    if (formType == 45)
      return reinterpret_cast<const ActorValueOwner *>(
          reinterpret_cast<const char *>(this) + 0x130);
    return reinterpret_cast<const ActorValueOwner *>(
        reinterpret_cast<const char *>(this) + 0x58);
  }
};
class TESObjectWEAP {
public:
  struct InstanceData {
    char attackData[0x120];
    ActorValueInfo *pSkill;
    char weaponProperties[0xf];
    signed char eType;
  };
};
extern float GamePlayFormulas_CalculateItemHealthDamageBonus(float);
extern float CombatFormulas_GetDamageSkillMultiplier(const ActorValueOwner *, float);
extern float TESObjectWEAP_CalculateAttackDamage(const TESObjectWEAP::InstanceData &,
                           const TESAmmo *);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern float ActorValueOwner_GetClampedActorValue(const ActorValueOwner *, const ActorValueInfo &);
extern float fDamageWeaponMult_uValue_str, fDamageStrengthMult_uValue_str, fDamageStrengthBase_uValue_str;
class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *,
                                const TESObjectWEAP::InstanceData *,
                                const TESAmmo *, float, float);
};
// src: PC_PDB_2019 0x14065f030
float CombatFormulas::CalcWeaponDamage(
    const TESForm *apActorForm, const TESObjectWEAP::InstanceData *apWeapon,
    const TESAmmo *apAmmo, float afCondition, float afDamageMultiplier) {
  const ActorValueInfo *skill = apWeapon ? apWeapon->pSkill : 0;
  const ActorValueOwner *actor = apActorForm ? apActorForm->valueOwner() : 0;
  float bonus = 0, meleeMult = 1, conditionBonus = 0;
  if (apWeapon) {
    switch (apWeapon->eType) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      if (actor)
        meleeMult += actor->get(BSTSingletonImplicit_ActorValue_QInstance().pMELEE_DAMAGE);
      break;
    case -1:
    case 0:
      if (actor)
        bonus = actor->get(BSTSingletonImplicit_ActorValue_QInstance().pUNARMED_DAMAGE);
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      break;
    case 7:
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      break;
    case 9:
      if (actor && !apAmmo)
        meleeMult += actor->get(BSTSingletonImplicit_ActorValue_QInstance().pMELEE_DAMAGE);
      break;
    }
  } else if (actor && !apAmmo) {
    bonus = actor->get(BSTSingletonImplicit_ActorValue_QInstance().pUNARMED_DAMAGE);
  }
  float skillValue = actor && skill && skill->eAVType == 2
                         ? ActorValueOwner_GetClampedActorValue(actor, *skill)
                         : 100.0f;
  float skillMult = actor && skill && skill->eAVType == 2
                        ? CombatFormulas_GetDamageSkillMultiplier(actor, skillValue)
                        : 1.0f;
  float multiplier = skillMult * afDamageMultiplier * meleeMult;
  float damage = 0;
  if (apWeapon) {
    float baseMultiplier = fDamageWeaponMult_uValue_str;
    damage = TESObjectWEAP_CalculateAttackDamage(*apWeapon, apAmmo) * baseMultiplier;
  }
  if (actor && actor->ops->isPlayer(actor) && apWeapon &&
      apWeapon->eType == 0) {
    float strengthMult = fDamageStrengthMult_uValue_str;
    const ActorValueInfo *value = BSTSingletonImplicit_ActorValue_QInstance().pSTRENGTH;
    float strengthBase = fDamageStrengthBase_uValue_str;
    damage *= actor->get(value) * strengthMult + strengthBase;
  }
  return (damage + conditionBonus + bonus) * multiplier;
}
}   // namespace ns_CombatFormulas_CalcWeaponDamage_TESAmmo

// @f4 0x14065f2f0
namespace ns_CombatFormulas_CalcWeaponDamagePerSecond {
extern "C" float HitData_PredictBaseDamage(void* self, void* arg);
extern "C" float CombatFormulas_CalcWeaponAttacksPerSecond(void* self, void* arg);

extern "C" float CombatFormulas_CalcWeaponDamagePerSecond(void* self, void* arg, void* arg2)
{
    float scale = HitData_PredictBaseDamage(self, arg);
    float value = CombatFormulas_CalcWeaponAttacksPerSecond(self, arg2);
    return value * scale;
}
}   // namespace ns_CombatFormulas_CalcWeaponDamagePerSecond

// @f4 0x14065f6d0
namespace ns_CombatFormulas_CalcWeaponAccuracy {
struct BGSAimModel {
  unsigned char form[0x20];
  float minCone, maxCone;
  float coneIncreasePerShot, coneDecreasePerSecond;
  unsigned coneDecreaseDelay;
  float sneakMultiplier, recoilSpring, recoilSights;
  float maxRecoil, minRecoil, hipMultiplier;
  unsigned shotsForRunaway;
  float recoilArc, recoilRotation, ironSightsMultiplier, stability;
};

struct WeaponData {
  unsigned char handling[0x88];
  BGSAimModel *aimModel;
  unsigned char properties[0xa6];
  unsigned char accuracyBonus;
  signed char type;
};
struct TESObjectWEAP {
  unsigned char form[0x198];
  WeaponData data;
};
struct WeaponInstance {
  TESObjectWEAP *weapon;
  WeaponData *instance;
  BGSAimModel *aimModel() const {
    return instance ? instance->aimModel : weapon->data.aimModel;
  }
  unsigned char bonus() const {
    return instance ? instance->accuracyBonus : weapon->data.accuracyBonus;
  }
};
struct Actor;
extern void BGSEntryPoint_HandleEntryPoint(unsigned, Actor *, const WeaponInstance *, float &);
extern float TESObjectWEAP_GetShotsPerSecond(TESObjectWEAP *, WeaponData *);
extern float TESObjectWEAP_GetIronSightFOV(TESObjectWEAP *, WeaponData *);
extern float fWeaponAccuracyConeOfFireNormalizationMin_uValue_str, fWeaponAccuracyConeOfFireNormalizationMax_uValue_str, fWeaponAccuracyRecoilNormalizationMin_uValue_str, fWeaponAccuracyRecoilNormalizationMax_uValue_str;
extern float fWeaponAccuracyFOVNormalizationMin_uValue_str, fWeaponAccuracyFOVNormalizationMax_uValue_str, fWeaponAccuracyConeOfFireWeight_uValue_str, fWeaponAccuracyRecoilWeight_uValue_str,
    fWeaponAccuracyFOVWeight_uValue_str;
extern float fVATSMeleeChanceToHit_uValue_str;
inline float normalizedAccuracy(float value, float minimum, float maximum) {
  float fraction = (value - minimum) / (maximum - minimum);
  if (fraction > 0.0f) {
    if (fraction >= 1.0f)
      return 1.0f;
  } else {
    fraction = 0.0f;
  }
  return fraction;
}

// src: weapon accuracy game settings and the public aim model layout
float ComputeWeaponAccuracy(const WeaponInstance *weapon, Actor *actor) {
  float score = 0.0f;
  BGSAimModel *aim = weapon->aimModel();
  if (aim) {
    float modifier = 1.0f;
    if (actor)
      BGSEntryPoint_HandleEntryPoint(0x86, actor, weapon, modifier);
    float cone =
        (aim->minCone + aim->maxCone) * aim->ironSightsMultiplier * modifier;
    float coneScore =
        1.0f - normalizedAccuracy(cone, fWeaponAccuracyConeOfFireNormalizationMin_uValue_str, fWeaponAccuracyConeOfFireNormalizationMax_uValue_str);
    float recoilMultiplier = TESObjectWEAP_GetShotsPerSecond(weapon->weapon, weapon->instance);
    float shots = float(aim->shotsForRunaway);
    float recoil = (aim->maxRecoil + aim->minRecoil) * recoilMultiplier /
                   (shots > 0.0f ? shots : 1.0f);
    float recoilScore =
        1.0f - normalizedAccuracy(recoil, fWeaponAccuracyRecoilNormalizationMin_uValue_str, fWeaponAccuracyRecoilNormalizationMax_uValue_str);
    float viewScore =
        normalizedAccuracy(TESObjectWEAP_GetIronSightFOV(weapon->weapon, weapon->instance),
                           fWeaponAccuracyFOVNormalizationMin_uValue_str, fWeaponAccuracyFOVNormalizationMax_uValue_str);
    score = fWeaponAccuracyConeOfFireWeight_uValue_str * coneScore + fWeaponAccuracyRecoilWeight_uValue_str * recoilScore +
            fWeaponAccuracyFOVWeight_uValue_str * viewScore;
    score += weapon->bonus() * 0.01f;
  } else {
    int type = weapon->weapon->data.type;
    if (static_cast<unsigned>(type + 1) <= 7)
      score = fVATSMeleeChanceToHit_uValue_str;
  }
  return score;
}
}   // namespace ns_CombatFormulas_CalcWeaponAccuracy

// @f4 0x14065f920
namespace ns_CombatFormulas_CalcCombatWeaponDPS {
// Per-weapon noise data: multipliers at +0x2C, +0x34 and +0x3C.
struct N_F920Data {
    char unk00[0x2C];        // 00
    float moving;            // 2C
    char unk30[0x04];        // 30
    float sneaking;          // 34
    char unk38[0x04];        // 38
    float still;             // 3C
};

// The weapon as this code reads it: slot 104 (vtable offset 0x340) gives its noise data, +0x1B8 its mods.
class N_F920Weapon {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual N_F920Data* GetNoiseData();  // 104

    char unk008[0x1B0];      // 008
    void* mods;              // 1B8
};

// The base object a type-0x41 item gives through slot 51 (its weapon at +0xE0).
struct N_F920Base {
    char unk000[0xE0];       // 000
    N_F920Weapon* weapon;    // 0E0
};

// The item: its type at +0x1A; slot 51 (vtable offset 0x198) gives its base.
class N_F920Item {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual N_F920Base* GetBase();  // 51

    char unk08[0x12];        // 08
    uint8_t formType;        // 1A
};

// The actor making the noise: flags at +0x2A8 (bit 6: silent, bit 13: loud) and its stance at +0x2CF.
struct N_F920Actor {
    char unk000[0x2A8];      // 000
    uint32_t flags;          // 2A8
    char unk2AC[0x23];       // 2AC
    int8_t stance;           // 2CF
};

// What the noise is computed for.
struct N_F920Context {
    N_F920Actor* actor;      // 00
};

extern float fDamageUnarmedPenalty_uValue_str;  // the silenced multiplier
extern float fCombatBoundWeaponDPSBonus_uValue_str;  // the loud bonus

float HitData_PredictBaseDamage(N_F920Item* item);                           // the item's base noise
float CombatFormulas_CalcWeaponAttacksPerSecond(N_F920Item* item, N_F920Context* context);   // the context's noise factor
N_F920Data* Actor_GetCombatStyle(N_F920Item* item);                     // a type-0x41 item's noise data
bool TESRace_QCanUseMeleeWeapons(void* mods);                                  // whether the mods silence the weapon

inline bool N_F920Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (the noise an item makes; the real name is not known yet).
// 0 for a silent actor; otherwise the item's noise times the context factor, silenced by the weapon's mods unless the
// actor has a stance, scaled by the noise data for the stance and raised for a loud actor.
float CombatFormulas_CalcCombatWeaponDPS(N_F920Item* item, void* unused1, N_F920Context* context, void* unused2, N_F920Data* data)
{
    if (context->actor && N_F920Bit(context->actor->flags, 6)) {
        return 0.0f;
    }
    const float base = HitData_PredictBaseDamage(item);
    float noise = CombatFormulas_CalcWeaponAttacksPerSecond(item, context) * base;
    N_F920Weapon* weapon;
    if (item->formType == 0x2D) {
        weapon = reinterpret_cast<N_F920Weapon*>(item);
    } else if (item->formType == 0x41) {
        weapon = item->GetBase()->weapon;
    } else {
        weapon = NULL;
    }
    if (!data) {
        if (item->formType == 0x41) {
            data = Actor_GetCombatStyle(item);
        } else if (weapon) {
            data = weapon->GetNoiseData();
        } else {
            goto done;
        }
    }
    if (weapon && !(context->actor && context->actor->stance) && weapon->mods && TESRace_QCanUseMeleeWeapons(weapon->mods)) {
        noise *= fDamageUnarmedPenalty_uValue_str;
    }
    if (data) {
        const int32_t stance = context->actor ? context->actor->stance : 0;
        if (stance) {
            if (static_cast<uint32_t>(stance - 7) <= 3) {
                noise *= data->sneaking;
            } else {
                noise *= data->moving;
            }
        } else {
            noise *= data->still;
        }
    }
done:
    if (context->actor && N_F920Bit(context->actor->flags, 13)) {
        noise += fCombatBoundWeaponDPSBonus_uValue_str;
    }
    return noise;
}
}   // namespace ns_CombatFormulas_CalcCombatWeaponDPS

// @f4 0x14065fef0
namespace ns_CombatFormulas_CalcArmorSkillFactor {
struct Object;

struct Object
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual unsigned char unk50();
};

extern float fArmorRatingMax_uValue_str;
extern float fArmorRatingBase_uValue_str;
extern float fArmorRatingPCMax_uValue_str;
extern float fArmorRatingPCBase_uValue_str;

float CombatFormulas_CalcArmorSkillFactor(Object* apArg1, float apArg2)
{
    if (apArg1 != 0)
    {
        if (apArg1->unk50() != 0)
        {
            return ((fArmorRatingPCMax_uValue_str - fArmorRatingPCBase_uValue_str) * (apArg2 * 0.01f)) + fArmorRatingPCBase_uValue_str;
        }
    }
    return ((fArmorRatingMax_uValue_str - fArmorRatingBase_uValue_str) * (apArg2 * 0.01f)) + fArmorRatingBase_uValue_str;
}
}   // namespace ns_CombatFormulas_CalcArmorSkillFactor

// @f4 0x14065ff70
namespace ns_CombatFormulas_CalcBlock {
extern float fArmorRatingMax_uValue_str;
extern float fArmorRatingBase_uValue_str;
extern float real_3c23d70a;
extern float fShieldScalingFactor_uValue_str;
extern float fShieldBaseFactor_uValue_str;
extern float fBlockWeaponScaling_uValue_str;
extern float fBlockWeaponBase_uValue_str;
extern float fBlockPowerAttackMult_uValue_str;

float CombatFormulas_CalcBlock(float scale, float factor, float bonus, bool firstFlag, bool secondFlag, bool finalFlag)
{
    float value = (fArmorRatingMax_uValue_str - fArmorRatingBase_uValue_str) * factor * real_3c23d70a + fArmorRatingBase_uValue_str;

    if (!secondFlag && !firstFlag) {
        value = (value + bonus) * scale * fShieldScalingFactor_uValue_str + fShieldBaseFactor_uValue_str;
    }
    else {
        value = value * scale * fBlockWeaponScaling_uValue_str + fBlockWeaponBase_uValue_str;
    }

    if (finalFlag)
        value = value * fBlockPowerAttackMult_uValue_str;

    return value;
}
}   // namespace ns_CombatFormulas_CalcBlock

// @f4 0x14065fff0
namespace ns_CombatFormulas_CalcWeaponReach {
extern "C" float fCombatDistance_uValue_str;

float CombatFormulas_CalcWeaponReach(float scalar)
{
    float factor = fCombatDistance_uValue_str;
    return scalar * factor;
}
}   // namespace ns_CombatFormulas_CalcWeaponReach

// @f4 0x1406601f0
namespace ns_CombatFormulas_CalcExplosionStagger {
uint64_t CombatFormulas_CalcStagger(uint32_t, uint64_t, uint32_t, uint64_t);

extern float fCombatExplosionStaggerPowerThreshold_uValue_str;

uint64_t CombatFormulas_CalcExplosionStagger(uint64_t arg1, uint64_t arg2, float arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x140);
    if (!(value1 == 0)) {
        const float value2 = fCombatExplosionStaggerPowerThreshold_uValue_str;
        if (!(!(arg3 > value2))) {
            return CombatFormulas_CalcStagger(0, arg1, value1, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_CombatFormulas_CalcExplosionStagger

// @f4 0x140660220
namespace ns_CombatFormulas_CalcStagger {
class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();
    ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESActorBase {
public:
    uint8_t unk00[0x1ac];
    int iLevel;
};

class Actor {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void vfunc58();
    virtual void vfunc59();
    virtual void vfunc60();
    virtual void vfunc61();
    virtual void vfunc62();
    virtual void vfunc63();
    virtual void vfunc64();
    virtual void vfunc65();
    virtual void vfunc66();
    virtual void vfunc67();
    virtual void vfunc68();
    virtual void vfunc69();
    virtual void vfunc70();
    virtual void vfunc71();
    virtual void vfunc72();
    virtual void vfunc73();
    virtual void vfunc74();
    virtual void vfunc75();
    virtual void vfunc76();
    virtual void vfunc77();
    virtual void vfunc78();
    virtual void vfunc79();
    virtual void vfunc80();
    virtual void vfunc81();
    virtual void vfunc82();
    virtual void vfunc83();
    virtual void vfunc84();
    virtual void vfunc85();
    virtual void vfunc86();
    virtual void vfunc87();
    virtual void vfunc88();
    virtual void vfunc89();
    virtual void vfunc90();
    virtual void vfunc91();
    virtual void vfunc92();
    virtual void vfunc93();
    virtual void vfunc94();
    virtual void vfunc95();
    virtual void vfunc96();
    virtual void vfunc97();
    virtual void vfunc98();
    virtual void vfunc99();
    virtual void vfunc100();
    virtual void vfunc101();
    virtual void vfunc102();
    virtual void vfunc103();
    virtual void vfunc104();
    virtual void vfunc105();
    virtual void vfunc106();
    virtual void vfunc107();
    virtual void vfunc108();
    virtual void vfunc109();
    virtual void vfunc110();
    virtual void vfunc111();
    virtual void vfunc112();
    virtual void vfunc113();
    virtual void vfunc114();
    virtual void vfunc115();
    virtual void vfunc116();
    virtual void vfunc117();
    virtual void vfunc118();
    virtual void vfunc119();
    virtual void vfunc120();
    virtual void vfunc121();
    virtual void vfunc122();
    virtual void vfunc123();
    virtual void vfunc124();
    virtual void vfunc125();
    virtual void vfunc126();
    virtual void vfunc127();
    virtual void vfunc128();
    virtual void vfunc129();
    virtual void vfunc130();
    virtual void vfunc131();
    virtual void vfunc132();
    virtual void vfunc133();
    virtual void vfunc134();
    virtual void vfunc135();
    virtual void vfunc136();
    virtual void vfunc137();
    virtual void vfunc138();
    virtual void vfunc139();
    virtual void vfunc140();
    virtual void vfunc141();
    virtual void vfunc142();
    virtual void vfunc143();
    virtual void vfunc144();
    virtual TESActorBase* GetActorBase() throw();
};

class ActorValueOwner {
public:
    virtual void vfunc00();
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        kModStaggerTarget = 0x21,
        kModStaggerAttacker = 0x22
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};

enum STAGGER_MAGNITUDE {
    kStaggerNone = 0,
    kStaggerLarge = 4
};

class CombatFormulas {
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude);
};

static inline Actor* ActorFromOwner(ActorValueOwner* apOwner)
{
    return apOwner ? (Actor*)((char*)apOwner - 0x58) : 0;
}

// src: PC_PDB_2019 0x140660220
STAGGER_MAGNITUDE CombatFormulas::CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude)
{
    Actor* attacker = ActorFromOwner(apAttacker);
    Actor* target = ActorFromOwner(apTarget);
    int attackerLevel = attacker ? attacker->GetActorBase()->iLevel : 1;
    aiStaggerMagnitude += attackerLevel;
    int targetLevel = target ? target->GetActorBase()->iLevel : 1;
    float ftempMagnitude = (float)(aiStaggerMagnitude - targetLevel);
    BGSObjectInstance attackerInstance((TESForm*)attacker, 0);
    BGSObjectInstance targetInstance((TESForm*)target, 0);
    if (attackerInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerAttacker, (Actor*)attackerInstance.pObject, &targetInstance, &ftempMagnitude);
    if (targetInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerTarget, (Actor*)targetInstance.pObject, &attackerInstance, &ftempMagnitude);
    int result = (int)ftempMagnitude;
    if (result > 4)
        result = 4;
    else if (result < 0)
        result = 0;
    return (STAGGER_MAGNITUDE)result;
}
}   // namespace ns_CombatFormulas_CalcStagger

// @f4 0x140660370
namespace ns_CombatFormulas_CalcAttackActionPointsDrain {
extern const float real_3f800000;
extern float fActionPointsBashBase_uValue_str;
extern float fActionPointsPowerBashBase_uValue_str;
extern float fActionPointsAttackWeaponBase_uValue_str;
extern float fActionPointsAttackWeaponMult_uValue_str;
extern float fPowerAttackActionPointsPenalty_uValue_str;

class Actor;
class ActorValueOwner;
class BGSEquipSlot;
class BGSKeyword;
class SpellItem;
class TESForm;
class TESObjectWEAP;

// src: PDB 1.10.155
class TBO_InstanceData
{
public:
	virtual void Release(int a_delete);
	long iRefCount;  // 08
};

// src: PDB 1.10.155
template <class T>
class BSTSmartPointer
{
public:
	T* pPtr;  // 00
};

// src: PDB 1.10.155
class BGSObjectInstance
{
public:
	TESForm* pObject;                                  // 00
	BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 08
};

// src: PDB 1.10.155
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PDB 1.10.155
class NiRefObject
{
public:
	virtual void dtr_NiRefObject();
	long iRefCount;  // 08
};

// src: PDB 1.10.155
struct AttackData
{
	float fDamageMult;            // 00
	float fAttackChance;          // 04
	SpellItem* pAttackSpell;      // 08
	unsigned int uiFlags;         // 10
	float fAttackAngle;           // 14
	float fStrikeAngle;           // 18
	int iStaggerOffset;           // 1C
	BGSKeyword* pAttackType;      // 20
	float fKnockdown;             // 28
	float fRecoveryTime;          // 2C
	float fActionPointsMult;      // 30
};

// src: PDB 1.10.155
class BGSAttackData : public NiRefObject
{
public:
	BSFixedString Event;               // 10
	AttackData Data;                   // 18
	BGSEquipSlot* pWeaponEquipSlot;    // 50
	BGSEquipSlot* pRequiredEquipSlot;  // 58
};

extern "C" float TESWeightForm_GetFormWeight(TESForm* apObject, TBO_InstanceData* apInstanceData);
extern "C" const BGSObjectInstanceT<TESObjectWEAP>* Actor_GetUnarmedWeapon(Actor* apActor, BGSObjectInstanceT<TESObjectWEAP>* apResult);
extern "C" void BGSObjectInstance_ctor(BGSObjectInstance* apInstance, const BGSObjectInstanceT<TESObjectWEAP>* apWeapon);
extern "C" void BGSEntryPoint_HandleEntryPoint(int aiEntryPoint, Actor* apActor, const BGSObjectInstance* apInstance, float* apValue);

static inline void ReleaseInstanceData(TBO_InstanceData* apInstanceData)
{
	if (apInstanceData != nullptr && _InterlockedDecrement(&apInstanceData->iRefCount) == 0)
		apInstanceData->Release(1);
}

struct CombatFormulas
{
	// src: PC_PDB_2019 0x140660370
	static float CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

float CombatFormulas::CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
	float fActionPoints = 0.0f;

	// ActorValueOwner is a base subobject at offset 0x58 inside Actor
	Actor* pActor = apActor != nullptr ? reinterpret_cast<Actor*>(reinterpret_cast<char*>(apActor) - 0x58) : nullptr;

	if (((unsigned char)(apAttackData->Data.uiFlags >> 1) & 1) != 0)
	{
		if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
			fActionPoints = fActionPointsPowerBashBase_uValue_str;
		else
			fActionPoints = fActionPointsBashBase_uValue_str;
	}
	else if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
	{
		BGSObjectInstanceT<TESObjectWEAP> weaponInstance;
		BGSObjectInstance unarmedInstance;

		float fFormWeight = TESWeightForm_GetFormWeight(arWeapon.pObject, arWeapon.spInstanceData.pPtr);
		fFormWeight = fFormWeight > 0.0f ? fFormWeight : real_3f800000;
		fActionPoints = (fActionPointsAttackWeaponMult_uValue_str * fFormWeight + fActionPointsAttackWeaponBase_uValue_str) * fPowerAttackActionPointsPenalty_uValue_str;

		const BGSObjectInstanceT<TESObjectWEAP>* pUnarmedWeapon = Actor_GetUnarmedWeapon(pActor, &weaponInstance);
		BGSObjectInstance_ctor(&unarmedInstance, pUnarmedWeapon);
		ReleaseInstanceData(weaponInstance.spInstanceData.pPtr);

		const BGSObjectInstance* pInstance = &unarmedInstance;
		if (arWeapon.pObject != nullptr)
			pInstance = &arWeapon;

		BGSEntryPoint_HandleEntryPoint(27, pActor, pInstance, &fActionPoints);

		ReleaseInstanceData(unarmedInstance.spInstanceData.pPtr);
	}

	return fActionPoints * apAttackData->Data.fActionPointsMult;
}
}   // namespace ns_CombatFormulas_CalcAttackActionPointsDrain

// @f4 0x1406604c0
namespace ns_CombatFormulas_CalcBlockActionPointsDrain {
extern "C" float fActionPointsBlockStaggerMult_uValue_str;
extern "C" float fActionPointsBlockDmgMult_uValue_str;
extern "C" float fActionPointsBlockBase_uValue_str;

struct CombatFormulas_CalcBlockActionPointsDrain_Struct {
    uint8_t unk00[0x94];
    float unk94;
    uint8_t unk98[0x08];
    float unka0;
    uint8_t unka4[0x08];
    int32_t unkac;
};

extern "C" float CombatFormulas_CalcBlockActionPointsDrain(CombatFormulas_CalcBlockActionPointsDrain_Struct* self)
{
    float a = self->unka0 * self->unk94;
    float b = (float)self->unkac * fActionPointsBlockStaggerMult_uValue_str + fActionPointsBlockBase_uValue_str;
    return a * fActionPointsBlockDmgMult_uValue_str + b;
}
}   // namespace ns_CombatFormulas_CalcBlockActionPointsDrain

// @f4 0x140660500
namespace ns_CombatFormulas_CheckKnockdown {
extern float real_42c80000;
extern float fKnockdownBaseHealthThreshold_uValue_str;
extern float fKnockdownCurrentHealthThreshold_uValue_str;
extern float fKnockdownDamageMult_uValue_str;
extern float fKnockdownAgilMult_uValue_str;
extern float fKnockdownChance_uValue_str;
extern float real_42480000;
extern float fKnockdownDamageBase_uValue_str;
extern float fKnockdownAgilBase_uValue_str;
extern float real_447a0000;

struct Value {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

Value* BSTSingletonImplicit_ActorValue_QInstance();

struct Object {
    virtual void unk00();
    virtual float unk08(uint64_t id);
    virtual void unk10();
    virtual float unk18(uint64_t id);
};

uint32_t BSRandom_UnsignedInt_uint(uint32_t max);

bool CombatFormulas_CheckKnockdown(Object* owner, int arg)
{
    bool result = false;
    uint64_t id = BSTSingletonImplicit_ActorValue_QInstance()->unkd8;
    float value = owner->unk08(id);
    if (value > 0.0f && (value - static_cast<float>(arg)) > 0.0f) {
        id = BSTSingletonImplicit_ActorValue_QInstance()->unkd8;
        float max = owner->unk18(id);
        if (static_cast<float>(arg) / max * real_42c80000 > fKnockdownBaseHealthThreshold_uValue_str) {
            result = true;
        } else if (static_cast<float>(arg) / value * real_42c80000 > fKnockdownCurrentHealthThreshold_uValue_str) {
            float chance = (static_cast<float>(arg) * fKnockdownDamageMult_uValue_str + fKnockdownDamageBase_uValue_str) /
                           (real_42480000 * fKnockdownAgilMult_uValue_str + fKnockdownAgilBase_uValue_str);
            if (chance >= fKnockdownChance_uValue_str)
                (&chance)[0] = fKnockdownChance_uValue_str;
            unsigned int roll = BSRandom_UnsignedInt_uint(0xFFFFFFFFu) % 1000;
            chance *= real_447a0000;
            if (static_cast<int>(roll) < static_cast<int>(chance))
                result = true;
        }
    }
    return result;
}
}   // namespace ns_CombatFormulas_CheckKnockdown

// @f4 0x140660660
namespace ns_CombatFormulas_GetKnockbackSpeed {
extern float fKnockbackAgilMult_uValue_str;
extern const float real_42480000;
extern float fKnockbackAgilBase_uValue_str;
extern float fKnockbackDamageMult_uValue_str;
extern float fKnockbackDamageBase_uValue_str;
// src: reasoned — evaluates an integer-scaled value with shared affine factors.
float EvaluateScaledIntegerValue(void *context, int32_t value) {
  (void)context;
  float factor = real_42480000 * fKnockbackAgilMult_uValue_str + fKnockbackAgilBase_uValue_str;
  float result = static_cast<float>(value) * fKnockbackDamageMult_uValue_str + fKnockbackDamageBase_uValue_str;
  return result * factor;
}
}   // namespace ns_CombatFormulas_GetKnockbackSpeed

// @f4 0x1406606d0
namespace ns_CombatFormulas_GetArrowGravity {
extern "C" float fArrowGravityMult_uValue_str;
extern "C" float fArrowGravityBase_uValue_str;
extern "C" float real_3f800000;
extern "C" float fArrowWeakGravity_uValue_str;

extern "C" float CombatFormulas_GetArrowGravity(float a, float b)
{
    float t = (fArrowGravityBase_uValue_str - fArrowGravityMult_uValue_str * b) * a + (real_3f800000 - a) * fArrowWeakGravity_uValue_str;
    return t >= 0.0f ? t : 0.0f;
}
}   // namespace ns_CombatFormulas_GetArrowGravity

// @f4 0x140660720
namespace ns_CombatFormulas_CalcArrowPower {
extern float fArrowBowMinTime_uValue_str;
extern float real_3f800000;
extern float fArrowMinPower_uValue_str;
extern float fBowDrawTime_uValue_str;

float CombatFormulas_CalcArrowPower(float value, float range, float fallbackRange)
{
    float low = fArrowBowMinTime_uValue_str;
    float delta = value - low;
    float result = real_3f800000;

    if (!(0.0f < delta))
        return fArrowMinPower_uValue_str;

    if (!(0.0f < range))
        range = result;

    float span = (fBowDrawTime_uValue_str - low) / range;

    if (!(span <= delta))
    {
        result = (result - fArrowMinPower_uValue_str) * (delta / span) + fArrowMinPower_uValue_str;
    }

    return result;
}
}   // namespace ns_CombatFormulas_CalcArrowPower

// @f4 0x140660790
namespace ns_CombatFormulas_GetArrowPowerSpeedMult {
extern float fArrowMinPower_uValue_str;
extern float real_3f800000;
extern float fArrowMinVelocity_uValue_str;

float CombatFormulas_GetArrowPowerSpeedMult(float value)
{
    return (value - fArrowMinPower_uValue_str) / (real_3f800000 - fArrowMinPower_uValue_str) * (real_3f800000 - fArrowMinVelocity_uValue_str) + fArrowMinVelocity_uValue_str;
}
}   // namespace ns_CombatFormulas_GetArrowPowerSpeedMult

// @f4 0x1406607d0
namespace ns_CombatFormulas_GetArrowWeaponSpeedMult {
extern uint32_t S5_CombatFormulas;
extern float fconst;
extern float fArrowBowFastMult_uValue_str;
extern float fArrowBowSlowMult_uValue_str;
extern float real_3f800000;
extern float fArrowMinBowVelocity_uValue_str;

float CombatFormulas_GetArrowWeaponSpeedMult(float value)
{
    float upper = fArrowBowFastMult_uValue_str;
    float lower = fArrowBowSlowMult_uValue_str;
    float one = real_3f800000;
    float clamped = value;
    float scale;

    if ((S5_CombatFormulas & 1) == 0)
    {
        scale = (one - fArrowMinBowVelocity_uValue_str) / (upper - lower);
        S5_CombatFormulas |= 1;
        fconst = scale;
    }
    else
    {
        scale = fconst;
    }

    if (clamped >= upper)
        clamped = upper;
    if (clamped > lower)
        ;
    else
        clamped = lower;

    return one + (lower - clamped) * scale;
}
}   // namespace ns_CombatFormulas_GetArrowWeaponSpeedMult

// @f4 0x1406608f0
namespace ns_CombatFormulas_GetInitialTargetValue {
// addr: 0x1406608f0
// src: reasoned from disassembly, names from PC_PDB_2019 0x1406608f0
extern "C" float powf(float, float);
extern "C" float fCombatDistanceMin_uValue_str;
extern "C" float fCombatVulnerabilityMod_uValue_str;
extern "C" float fCombatRelativeDamageMod_uValue_str;
extern "C" float real_3c23d70a;
extern "C" float real_3f800000;
extern "C" float fCombatDamageScale_uValue_str;
float CombatFormulas_GetInitialTargetValue(float afTargetBaseHealth, float afTargetCurrentHealth, float afActorBaseHealth, float afTargetModfiedDamage, float afDistance) {
    float fHealthLost = (afTargetBaseHealth - afTargetCurrentHealth) * fCombatVulnerabilityMod_uValue_str;
    float fDamageRatio = (afTargetModfiedDamage / afActorBaseHealth) * fCombatRelativeDamageMod_uValue_str;
    float fDist = afDistance - fCombatDistanceMin_uValue_str;
    float fScaled = (fDist > 0.0f ? fDist : 0.0f) * real_3c23d70a;
    return powf(real_3f800000 / (fScaled + real_3f800000), fCombatDamageScale_uValue_str) * (fDamageRatio + fHealthLost);
}
}   // namespace ns_CombatFormulas_GetInitialTargetValue

// @f4 0x140660980
namespace ns_CombatFormulas_GetCriticalChance {
extern void *BSTSingletonImplicit_ActorValue_QInstance();
// src: reasoned — evaluates an optional object's interface with a shared
// context.
float EvaluateOptionalObjectInterface(void *object) {
  if (object) {
    void *manager = BSTSingletonImplicit_ActorValue_QInstance();
    void *context =
        *reinterpret_cast<void **>(static_cast<uint8_t *>(manager) + 0xA0);
    void *component = static_cast<uint8_t *>(object) + 0x58;
    typedef float (*Evaluate)(void *, void *);
    Evaluate *methods = *static_cast<Evaluate **>(component);
    return methods[1](component, context);
  }
  return 0.0f;
}
}   // namespace ns_CombatFormulas_GetCriticalChance

// @f4 0x140660af0
namespace ns_CombatFormulas_CalcExplosionPower {
// The unit value.  src: reasoned name
extern "C" float real_3f800000;

// Blends a value between two bounds and returns the falloff weight.
// src: reasoned name
float CombatFormulas_CalcExplosionPower(float value, float upper, float limit)
{
    if (value >= limit)
        return real_3f800000;

    if (upper >= limit) {
        float t = (limit - value) / (upper - value);
        return real_3f800000 - t * t;
    }

    return 0.0f;
}
}   // namespace ns_CombatFormulas_CalcExplosionPower

// @f4 0x140660ba0
namespace ns_CombatFormulas_GetGrenadeBounceTime {
extern float fCombatGrenadeBounceTimeMin_uValue_str;
extern float fCombatGrenadeBounceTimeMax_uValue_str;

float CombatFormulas_GetGrenadeBounceTime()
{
    return ((fCombatGrenadeBounceTimeMax_uValue_str - fCombatGrenadeBounceTimeMin_uValue_str) * 0.5f) + fCombatGrenadeBounceTimeMin_uValue_str;
}
}   // namespace ns_CombatFormulas_GetGrenadeBounceTime

// @f4 0x140660bd0
namespace ns_CombatFormulas_GetBaseChanceToHitFromSize {
// Does nothing (an empty override or callback).
void CombatFormulas_GetBaseChanceToHitFromSize()
{
}
}   // namespace ns_CombatFormulas_GetBaseChanceToHitFromSize

// @f4 0x140660c80
namespace ns_CombatFormulas_GetScreenSplatterCount {
extern float fBloodSplatterCountRandomMargin_uValue_str;
extern float fBloodSplatterCountBase_uValue_str;
extern float fBloodSplatterCountDamageMult_uValue_str;
extern float fBloodSplatterCountDamageBase_uValue_str;

float BSRandom_Float(float lo, float hi);

int CombatFormulas_GetScreenSplatterCount(float level)
{
    float range = fBloodSplatterCountRandomMargin_uValue_str;
    float offset = fBloodSplatterCountBase_uValue_str;
    float base = fBloodSplatterCountDamageMult_uValue_str * level + fBloodSplatterCountDamageBase_uValue_str;
    float rnd = BSRandom_Float(-range, range);
    int value = (int)((base + offset) + rnd);
    return value < 0 ? 0 : value;
}
}   // namespace ns_CombatFormulas_GetScreenSplatterCount

// @f4 0x140661300
namespace ns_CombatFormulas_CalculateActorAccuracyMult {
struct ValueHolder {
    char pad[0x78];
    float value;
};

struct FlagData {
    char pad[0x21];
    uint8_t flag;
};

struct SubObject {
    char pad[0x48];
    FlagData* flag;
};

struct Owner {
    char pad[0x328];
    SubObject* sub;
};

extern float fCombatAccuracyGroupMultMin_uValue_str;
extern float fCombatAccuracyGroupMultMax_uValue_str;
extern float fCombatAccuracyBlindFireMult_uValue_str;
extern float fCombatAccuracyTargetLostMult_uValue_str;

extern ValueHolder* Actor_GetCombatStyle();
extern float CombatAIFormulas_CalcGroupOffensiveMult(Owner* owner);
extern float CombatAIFormulas_Interpolate(float a, float b, float c);
extern bool Actor_IsBlindFiring(Owner* owner);

float CombatFormulas_CalculateActorAccuracyMult(Owner* owner) {
    float result = Actor_GetCombatStyle()->value;
    result *= CombatAIFormulas_Interpolate(CombatAIFormulas_CalcGroupOffensiveMult(owner), fCombatAccuracyGroupMultMin_uValue_str, fCombatAccuracyGroupMultMax_uValue_str);
    if (Actor_IsBlindFiring(owner))
        result *= fCombatAccuracyBlindFireMult_uValue_str;
    SubObject* sub = owner->sub;
    if (sub && sub->flag->flag != 0)
        result *= fCombatAccuracyTargetLostMult_uValue_str;
    return result;
}
}   // namespace ns_CombatFormulas_CalculateActorAccuracyMult

// @f4 0x140661380
namespace ns_CombatFormulas_CalculateActorAimStability {
extern SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty;

class ActorValueInfo;
class BGSBodyPartData;

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// The table of the game's actor value forms; this function reads the one at +0x20.
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown00;
    ActorValueInfo* pUnknown08;
    ActorValueInfo* pUnknown10;
    ActorValueInfo* pUnknown18;
    ActorValueInfo* pUnknown20;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// Everything of Actor before its ActorValueOwner base (+0x58).
class ActorBase58 {
public:
    virtual ~ActorBase58();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
};

class Actor : public ActorBase58, public ActorValueOwner {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

// <lambda_057807cb1de61585380160c06cc4c0cd>: counts the actor's crippled arm parts. Its third capture is not read by
// the ForEachPart instance this function calls.
struct CrippledArmCounter {
    uint32_t& ruiCrippledArms;
    const Actor& rActor;
    uint16_t& rusUnused;
};

class BGSBodyPartData {
public:
    // BGSBodyPartData::ForEachPart<<lambda_057807cb1de61585380160c06cc4c0cd> >
    void BGSBodyPartData_ForEachPart_lambda_057807cb(const CrippledArmCounter& arFunctor);
};

class CombatFormulas {
public:
    static float CalculateActorAimStability(const Actor& arActor);
};

// src: PC_PDB_2019 0x140661380
float CombatFormulas::CalculateActorAimStability(const Actor& arActor) {
    const ActorValueInfo& rStabilityInfo = *ActorValue::QInstance().pUnknown20;
    float fBaseStability = arActor.GetBaseActorValue(rStabilityInfo);
    uint32_t uiCrippledArms = 0;
    uint16_t usUnused;
    BGSBodyPartData* pBodyPartData = arActor.GetBodyPartData();
    if (pBodyPartData) {
        CrippledArmCounter counter = { uiCrippledArms, arActor, usUnused };
        pBodyPartData->BGSBodyPartData_ForEachPart_lambda_057807cb(counter);
    }
    float fStability = static_cast<float>(uiCrippledArms) * fAimStabilityCrippledArmPenalty.uValue.f + fBaseStability;
    if (fStability > 1.0f) {
        return 1.0f;
    }
    if (fStability >= 0.0f) {
        return fStability;
    }
    return 0.0f;
}
}   // namespace ns_CombatFormulas_CalculateActorAimStability

// @f4 0x140661430
namespace ns_CombatFormulas_CalculateAimModelWobble {
class ActorValueInfo;
class AIProcess;

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown000;
    ActorValueInfo* pUnknown008;
    ActorValueInfo* pUnknown010;
    ActorValueInfo* pUnknown018;
    ActorValueInfo* pUnknown020;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    unsigned int uiRefCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pUnknown08;
    void* pUnknown10;
};

class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
public:
    unsigned int GetFlags2Bits11() const { return (uiFlags2 >> 11) & 7; }

    unsigned int uiFlags1;
    unsigned int uiFlags2;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    AIProcess* pCurrentProcess;    // +0x300
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    void* pUnknown408;
    void* pUnknown410;
    void* pUnknown418;
    void* pUnknown420;
    void* pUnknown428;
    void* pUnknown430;
    void* pUnknown438;
    void* pUnknown440;
    void* pUnknown448;
    void* pUnknown450;
    void* pUnknown458;
    void* pUnknown460;
    void* pUnknown468;
    void* pUnknown470;
    void* pUnknown478;
    void* pUnknown480;
    void* pUnknown488;
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class PlayerCharacter : public Actor {
public:
    UnknownBlock100 Unknown490[9];
    void* pUnknownD90;
    void* pUnknownD98;
    void* pUnknownDA0;
    void* pUnknownDA8;
    void* pUnknownDB0;
    void* pUnknownDB8;
    void* pUnknownDC0;
    void* pUnknownDC8;
    void* pUnknownDD0;
    void* pUnknownDD8;
    void* pUnknownDE0;
    void* pUnknownDE8;
    void* pUnknownDF0;
    void* pUnknownDF8;
    unsigned char ucUnknownE00;
    unsigned char ucFlagsE01;
};

// Actor pointer in uninitialized data (set at runtime).
extern Actor* TESObjectREFR_pPlayerRefr;

// PlayerCharacter pointer in uninitialized data (set at runtime).
extern PlayerCharacter* pPlayer_2;

// Multiplier applied to the stability factor in the case below (initialized data; 1.0 in the file).
extern float fAimStabilityCrouchedScopeMult_uValue_str;

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// Capture chain of the per-item callback. AIProcess_ForEachEquippedItem_lambda_54d8df1c (AIProcess::ForEachEquippedItem<lambda>) visits the
// equipped items whose form type matches (0x2b here) and, through this chain, lowers *pStability to a per-item
// float (item entry +0x20, then +0x20, then +0x3c) when that is smaller.
struct WeaponStabilityCallback {
    float* pStability;
};

struct EquippedWeaponCallback {
    WeaponStabilityCallback* pCallback;
};

struct EquippedItemCallback {
    EquippedWeaponCallback* pCallback;
};

void AIProcess_ForEachEquippedItem_lambda_54d8df1c(AIProcess* apProcess, unsigned char aeFormType, EquippedItemCallback& arCallback);

class CombatFormulas {
public:
    static float CalculateAimModelWobble(Actor& arActor);
};

// src: PC_PDB_2019 0x140661430
float CombatFormulas::CalculateAimModelWobble(Actor& arActor)
{
    ActorValue& rActorValue = ActorValue::QInstance();
    float factorStability = arActor.GetActorValue(*rActorValue.pUnknown020);
    if (&arActor == TESObjectREFR_pPlayerRefr && arActor.GetFlags2Bits11() - 1 <= 3 && (pPlayer_2->ucFlagsE01 & 4)) {
        factorStability *= fAimStabilityCrouchedScopeMult_uValue_str;
    }

    float fweaponStability = 1.0f;
    if (arActor.pCurrentProcess) {
        WeaponStabilityCallback kStability = {&fweaponStability};
        EquippedWeaponCallback kWeapon = {&kStability};
        EquippedItemCallback kItem = {&kWeapon};
        AIProcess_ForEachEquippedItem_lambda_54d8df1c(arActor.pCurrentProcess, 0x2b, kItem);
    }
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x66), &arActor, &factorStability);

    float fWobble = 1.0f - fweaponStability * factorStability;
    if (fWobble > 1.0f) {
        return 1.0f;
    }
    return fWobble >= 0.0f ? fWobble : 0.0f;
}
}   // namespace ns_CombatFormulas_CalculateAimModelWobble

// @f4 0x140661530
namespace ns_CombatFormulas_CalculateAimCrippleWobble {
// addr: 0x140661530
// src: reasoned; PC_PDB_2019 0x140661530 (CombatFormulas::CalculateAimCrippleWobble, param arActor, local weapon)

struct BGSBodyPartData;

// weapon flag word
struct WeaponFlags {
    uint32_t uiLow : 21;
    uint32_t bFlag21 : 1;
};

// BSIntrusiveRefCounted with a virtual deleting destructor
struct LocalBSIntrusiveRefCounted {
    virtual void DeleteThis(unsigned int aFlags);
    long m_uiRefCount;
};

// TESObjectWEAP::InstanceData
struct WeaponInstanceData : LocalBSIntrusiveRefCounted {
    char pad10[0x100];
    WeaponFlags flags;
};

// TESObjectWEAP
struct LocalTESObjectWEAP {
    char pad00[0x2a8];
    WeaponFlags flags;
};

// BGSObjectInstanceT<TESObjectWEAP>
struct LocalBGSObjectInstanceT {
    LocalTESObjectWEAP* pObject;
    WeaponInstanceData* spInstanceData;

    ~LocalBGSObjectInstanceT() throw() {
        WeaponInstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->m_uiRefCount) == 0) {
                data->DeleteThis(1);
            }
        }
    }
};

// BGSEquipIndex
struct LocalBGSEquipIndex {
    uint32_t uiIndex;
};

// Actor
struct LocalActor {
    char pad00[0x134];
    uint32_t uiStateFlags;

    // GetBodyPartData
    BGSBodyPartData* Actor_GetBodyPartData() const;
    // GetCurrentWeapon
    LocalBGSObjectInstanceT Actor_GetCurrentWeapon(LocalBGSEquipIndex aIndex) const;
};

struct EmptyFunctor {
};

// captured lambda state
struct Closure {
    uint32_t* pCount;
    LocalActor* pActor;
    EmptyFunctor* pFunctor;
};

void BGSBodyPartData_ForEachPart_lambda_057807cb(BGSBodyPartData* apData, Closure& arClosure);

extern float fAimCrippleWobbleMultipleLimbs_uValue_str;
extern float fAimCrippleWobbleSingleLimb_uValue_str;
extern float fAimCrippleWobbleScopeMult_uValue_str;
extern float fAimCrippleWobbleIronSightMult_uValue_str;
extern float fAimCrippleWobbleHipMult_uValue_str;
extern LocalBGSEquipIndex BGSEquipIndex_DEFAULT;

float CombatFormulas_CalculateAimCrippleWobble(LocalActor& arActor) {
    uint32_t count = 0;
    BGSBodyPartData* data = arActor.Actor_GetBodyPartData();
    if (data) {
        EmptyFunctor functor;
        Closure closure;
        closure.pCount = &count;
        closure.pActor = &arActor;
        closure.pFunctor = &functor;
        BGSBodyPartData_ForEachPart_lambda_057807cb(data, closure);
    }
    float wobble;
    if (count > 1) {
        wobble = fAimCrippleWobbleMultipleLimbs_uValue_str;
    } else if (count != 0) {
        wobble = fAimCrippleWobbleSingleLimb_uValue_str;
    } else {
        wobble = 0.0f;
    }
    LocalBGSObjectInstanceT weapon = arActor.Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    uint32_t state = (arActor.uiStateFlags >> 14) & 0xf;
    if (((state - 6) & 0xfffffffd) == 0) {
        bool flagSet = false;
        if (weapon.pObject) {
            if (weapon.spInstanceData) {
                flagSet = weapon.spInstanceData->flags.bFlag21;
            } else {
                flagSet = weapon.pObject->flags.bFlag21;
            }
        }
        if (flagSet) {
            wobble *= fAimCrippleWobbleScopeMult_uValue_str;
        } else {
            wobble *= fAimCrippleWobbleIronSightMult_uValue_str;
        }
    } else {
        wobble *= fAimCrippleWobbleHipMult_uValue_str;
    }
    return wobble;
}
}   // namespace ns_CombatFormulas_CalculateAimCrippleWobble

// @f4 0x140661640
namespace ns_CombatFormulas_GetNumCrippledForCondition {
struct Slot {
    char pad[0x100];
    void* link;
};

struct Mgr {
    char pad[0x58];
    Slot* slots[26];
};

Mgr* Actor_GetBodyPartData();
bool Actor_IsCrippled(void* self, void* link);

int CombatFormulas_GetNumCrippledForCondition(void* self, void* match) {
    int count = 0;
    Mgr* mgr = Actor_GetBodyPartData();
    if (mgr) {
        for (int i = 0; i < 26; ++i) {
            Slot* s = mgr->slots[i];
            if (s && s->link && s->link == match) {
                if (Actor_IsCrippled(self, s->link))
                    ++count;
            }
        }
    }
    return count;
}
}   // namespace ns_CombatFormulas_GetNumCrippledForCondition

// @f4 0x1406616d0
namespace ns_CombatFormulas_IsConditionCrippled {
// src: PC_PDB_2019 0x1406616d0

class ActorValueInfo;

class BGSBodyPart {
public:
    uint8_t unk000[0x100];
    const ActorValueInfo* pActorValue;
};

class BGSBodyPartData {
public:
    uint8_t unk00[0x58];
    BGSBodyPart* PartDataA[26];
};

class ActorValueOwner {
public:
    virtual void V00();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class Actor {
public:
    virtual void V00();
    BGSBodyPartData* GetBodyPartData() const;

    uint8_t unk08[0x58 - 0x08];
    ActorValueOwner ValueOwner;
};

class CombatFormulas {
public:
    static bool IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue);
};

// True when a body part tracked by this condition value has the value at or below zero.
bool CombatFormulas::IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue)
{
    bool bCrippled = false;
    BGSBodyPartData* pData = arActor.GetBodyPartData();
    if (pData) {
        bool bContinue = true;
        for (uint32_t i = 0; i < 26 && bContinue; ++i) {
            BGSBodyPart* pPart = pData->PartDataA[i];
            if (pPart) {
                const ActorValueInfo* pValue = pPart->pActorValue;
                if (pValue && pValue == &arActorValue) {
                    if (!(arActor.ValueOwner.GetActorValue(*pValue) > 0.0f))
                        bCrippled = true;
                }
                bContinue = !bCrippled;
            }
        }
    }
    return bCrippled;
}
}   // namespace ns_CombatFormulas_IsConditionCrippled

// @f4 0x140661790
namespace ns_CombatFormulas_GetNumCrippledAttackConditions {
struct Functor
{
    int* result;
    void* self;
    bool* found;
};

void* Actor_GetBodyPartData();
void BGSBodyPartData_ForEachPart_lambda_057807cb(void* obj, Functor* f);

int CombatFormulas_GetNumCrippledAttackConditions(void* self)
{
    bool found;
    int result = 0;
    void* obj = Actor_GetBodyPartData();
    if (obj) {
        Functor f = { &result, self, &found };
        BGSBodyPartData_ForEachPart_lambda_057807cb(obj, &f);
    }
    return result;
}
}   // namespace ns_CombatFormulas_GetNumCrippledAttackConditions

// @f4 0x140661a00
namespace ns_CombatFormulas_CalcWeaponRanges {
extern "C" void BGSEntryPoint_HandleEntryPoint(int a, void* b, void* c, float* d);
extern "C" float real_3f800000;

struct Cls {
    void* unk00;
    uint8_t* unk08;
};

extern "C" void CombatFormulas_CalcWeaponRanges(void* a, Cls* b, float* outX, float* outY)
{
    *outY = 0.0f;
    *outX = 0.0f;
    if (b->unk00 == nullptr) {
        return;
    }
    float scale = real_3f800000;
    if (a != nullptr) {
        BGSEntryPoint_HandleEntryPoint(0x8d, a, b, &scale);
    }
    uint8_t* p = b->unk08;
    float v0;
    if (p != nullptr) {
        v0 = *reinterpret_cast<float*>(p + 0xd0);
    } else {
        v0 = *reinterpret_cast<float*>(static_cast<uint8_t*>(b->unk00) + 0x268);
    }
    *outX = v0 * scale;
    float v1;
    if (p != nullptr) {
        v1 = *reinterpret_cast<float*>(p + 0xd4);
    } else {
        v1 = *reinterpret_cast<float*>(static_cast<uint8_t*>(b->unk00) + 0x26c);
    }
    *outY = v1 * scale;
}
}   // namespace ns_CombatFormulas_CalcWeaponRanges

// @f4 0x140661be0
namespace ns_CombatFormulas_CalcScopeSteadyActionPointDrain {
struct ObjectReference;
extern const float real_3f800000;
extern float fScopeSteadyAPDrainPerSec_uValue_str;

bool BGSEntryPoint_HandleEntryPoint(int32_t condition, ObjectReference* subject, float* result, ...);

float CombatFormulas_CalcScopeSteadyActionPointDrain(ObjectReference* subject, float magnitude)
{
    float multiplier = real_3f800000;
    BGSEntryPoint_HandleEntryPoint(0x8e, subject, &multiplier);
    return -(fScopeSteadyAPDrainPerSec_uValue_str * multiplier * magnitude);
}
}   // namespace ns_CombatFormulas_CalcScopeSteadyActionPointDrain

// @f4 0x140661c40
namespace ns_CombatFormulas_GetWeaponDisplayDamage {
class TESForm;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct TESFormVtbl {
  void *slots[0x57];
  TBO_InstanceData *(*GetBaseInstanceData)(const TESForm *);
};
class TESForm {
public:
  TESFormVtbl *vtbl;
  TBO_InstanceData *GetBaseInstanceData() const {
    return vtbl->GetBaseInstanceData(this);
  }
};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  float GetValue(const ActorValueInfo &info) const { return GetActorValue(info); }
};
class TESObjectREFR : public TESForm {
public:
  char refrData[0x58 - 8];
  ActorValueOwner actorValues;
  float GetActorValue(const ActorValueInfo &info) const {
    return actorValues.GetActorValue(info);
  }
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer_2;
inline PlayerCharacter *GetPlayer() { return pPlayer_2; }

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
  char values[0x48];
  ActorValueInfo *pDamageValue;
};

class TESAmmo;
class BGSExplosion {
public:
  char formData[0x120];
  float fDamage;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned int uiFlags;
  char projectileData[0xe8 - 0xc4];
  BGSExplosion *pExplosionType;
  bool IsExplosion() const { return (uiFlags >> 1) & 1; }
  BGSExplosion *GetExplosion() const {
    if (IsExplosion() && pExplosionType)
      return pExplosionType;
    return 0;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : public TBO_InstanceData {};
  BGSProjectile *GetProjectile(const TESAmmo *apAmmo,
                               const InstanceData *apData) const throw();
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && _InterlockedDecrement(&data->refCount) == 0)
      delete data;
  }
  TBO_InstanceData *GetInstanceData() const {
    if (pInstanceData)
      return pInstanceData;
    return pObject ? pObject->GetBaseInstanceData() : 0;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class BGSEntryPoint {
public:
  enum ENTRY_POINT { MOD_WEAPON_DAMAGE = 0x23, MOD_EXPLOSION_DAMAGE = 0x63 };
  static bool HandleEntryPoint(ENTRY_POINT aEntryPoint, Actor *apPerkOwner,
                               ...) throw();
};

extern const float real_3f800000;

class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *apActorForm,
                                const TESObjectWEAP::InstanceData *apWeapon,
                                const TESAmmo *apAmmo, float afCondition,
                                float afDamageMultiplier) throw();
  static float
  GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                         const TESAmmo *apAmmo, float aCondition);
};

static inline float ModExplosionDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDamage) {
  BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_EXPLOSION_DAMAGE, pPlayer_2, &arWeapon, &afDamage);
  return afDamage;
}
// src: PC_PDB_2019 0x140661c40
float CombatFormulas::GetWeaponDisplayDamage(
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const TESAmmo *apAmmo,
    float aCondition) {
  float fretVal = 0.0f;
  float explosionDmg = 0.0f;
  fretVal = CalcWeaponDamage(
      pPlayer_2,
      static_cast<const TESObjectWEAP::InstanceData *>(
          arWeapon.GetInstanceData()),
      apAmmo, aCondition, real_3f800000);
  if (arWeapon.pObject) {
    BGSObjectInstance playerInstance(pPlayer_2, 0);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_WEAPON_DAMAGE,
                                    pPlayer_2, &arWeapon, 0, &fretVal);
  }
  fretVal *= GetPlayer()->actorValues.GetValue(*ActorValue::QInstance().pDamageValue);
  BGSProjectile *projectile = arWeapon.pObject ? static_cast<TESObjectWEAP *>(arWeapon.pObject)->GetProjectile(apAmmo, static_cast<const TESObjectWEAP::InstanceData *>(arWeapon.pInstanceData)) : 0;
  BGSExplosion *explosion = projectile ? projectile->GetExplosion() : 0;
  if (explosion)
    explosionDmg = explosion->fDamage;
  fretVal += ModExplosionDamage(arWeapon, explosionDmg);
  return fretVal;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayDamage

// @f4 0x140661dd0
namespace ns_CombatFormulas_GetWeaponDisplayRange {
class Actor;
class TESForm;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};

class TESObjectWEAP {
public:
    class InstanceData {
    public:
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        void* pUnknown28;
        void* pUnknown30;
        void* pUnknown38;
        void* pUnknown40;
        void* pUnknown48;
        void* pUnknown50;
        void* pUnknown58;
        void* pUnknown60;
        void* pUnknown68;
        void* pUnknown70;
        void* pUnknown78;
        void* pUnknown80;
        void* pUnknown88;
        void* pUnknown90;
        void* pUnknown98;
        void* pUnknownA0;
        void* pUnknownA8;
        void* pUnknownB0;
        void* pUnknownB8;
        void* pUnknownC0;
        void* pUnknownC8;
        float fMinRange;
        float fMaxRange;
    };

    static float GetMinRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMinRange : arWeapon.GetObject()->weaponData.fMinRange;
    }
    static float GetMaxRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMaxRange : arWeapon.GetObject()->weaponData.fMaxRange;
    }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    InstanceData weaponData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class CombatFormulas {
public:
    static float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// Actor pointer in uninitialized data (set at runtime), passed as HandleEntryPoint's Actor argument.
extern Actor* pPlayer_2;
extern SettingT<GameSettingCollection> fDispRangeMinRangeMult;
extern SettingT<GameSettingCollection> fDispRangeMaxRangeMult;

// src: PC_PDB_2019 0x140661dd0
float CombatFormulas::GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
    float fMinRange;
    float fMaxRange;
    fMinRange = fMaxRange = 0.0f;
    if (arWeapon.pObject) {
        float fRangeMult = 1.0f;
        if (pPlayer_2) {
            BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x8D), pPlayer_2, &arWeapon, &fRangeMult);
        }
        fMinRange = TESObjectWEAP::GetMinRange(arWeapon) * fRangeMult;
        fMaxRange = TESObjectWEAP::GetMaxRange(arWeapon) * fRangeMult;
    }
    return fDispRangeMaxRangeMult.uValue.f * fMaxRange + fDispRangeMinRangeMult.uValue.f * fMinRange;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayRange

// @f4 0x140661e80
namespace ns_CombatFormulas_GetWeaponDisplayRateOfFire {
extern "C" float fDispRoFMult_uValue_str;

extern "C" float TESObjectWEAP_GetShotsPerSecond();

float CombatFormulas_GetWeaponDisplayRateOfFire(float scalar)
{
    float val = TESObjectWEAP_GetShotsPerSecond();
    float factor = fDispRoFMult_uValue_str;
    return val * factor;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayRateOfFire

// @f4 0x140661eb0
namespace ns_CombatFormulas_GetWeaponDisplayAccuracy {
extern "C" float CombatFormulas_CalcWeaponAccuracy(void* self);

// The tag word of the shared value object.  src: reasoned name
extern "C" const uint64_t IgnoreWeapAccBonusInUI_pForm;

// Per-unit conversion factors: -0.01 and 100.  src: reasoned name
extern "C" const float real_bc23d70a;
extern "C" const float real_42c80000;

// The embedded object the node exposes at +0x08.  src: reasoned name
struct NodeInner
{
    virtual void v0();
    virtual bool Check(uint64_t uiTag, void* pOwner);   // slot +0x08
};

// The node returned by the holder's query.  src: reasoned name
struct Node
{
    uint64_t  m_uiUnknown00;
    NodeInner m_inner;      // +0x08
};

// The holder stored at owner+0x08.  src: reasoned name
struct Holder
{
    virtual void v0();
    virtual Node* Query();   // slot +0x08
    uint8_t m_auGap08[0x136 - 8];
    uint8_t m_ucIndex136;    // +0x136
};

// The owner's alternate source of the index.  src: reasoned name
struct Fallback
{
    uint8_t m_auGap00[0x2ce];
    uint8_t m_ucIndex2ce;    // +0x2ce
};

// The object this conversion runs on.  src: reasoned name
struct Unit
{
    Fallback* m_pFallback;   // +0x00
    Holder*   m_pHolder;     // +0x08
};

// Returns the unit's condition offset scaled to a percentage.  src: reasoned name
float CombatFormulas_GetWeaponDisplayAccuracy(Unit* self)
{
    float fValue = CombatFormulas_CalcWeaponAccuracy(self);

    if (self->m_pHolder != 0)
    {
        Node* pNode = self->m_pHolder->Query();
        if (pNode != 0 && pNode->m_inner.Check(IgnoreWeapAccBonusInUI_pForm, self->m_pHolder))
        {
            uint8_t ucIndex;
            if (self->m_pHolder != 0)
                ucIndex = self->m_pHolder->m_ucIndex136;
            else
                ucIndex = self->m_pFallback->m_ucIndex2ce;

            fValue += (float)ucIndex * real_bc23d70a;
        }
    }

    float& refValue = fValue;
    refValue *= real_42c80000;
    return fValue;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayAccuracy

// @f4 0x140661f60
namespace ns_CombatFormulas_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CombatFormulas_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_CombatFormulas_lambda_3917b636_operator_call

// @f4 0x140661fb0
namespace ns_CombatFormulas_lambda_4b841932_operator_call {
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

bool CombatFormulas_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_CombatFormulas_lambda_4b841932_operator_call

// @f4 0x140662020
namespace ns_CombatFormulas_lambda_b4f61d57_operator_call {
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

int CombatFormulas_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace ns_CombatFormulas_lambda_b4f61d57_operator_call

// @f4 0x140662080
namespace ns_CombatFormulas_lambda_8070c6ed_operator_call {
// CombatFormulas_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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

    uint32_t CombatFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::CombatFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_CombatFormulas_lambda_8070c6ed_operator_call

// @f4 0x1406620d0
namespace ns_CombatFormulas_lambda_b9c944ed_operator_call {
// BSTArray<EquippedItem, BSScrapArrayAllocator>::Add; adds one item and returns its index.  // src: PDB 1.10.155
extern "C" int BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, const void* item);

// CombatFormulas_lambda_b9c944ed_operator_call  // src: PDB 1.10.155 (<lambda_b9c944ed12adca13f3e08d8c84a6d106>::operator())
__int64 CombatFormulas_lambda_b9c944ed_operator_call(void** arEquippedItem, const void* item) {
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*arEquippedItem, item);
    return 1;
}
}   // namespace ns_CombatFormulas_lambda_b9c944ed_operator_call

// @f4 0x140662100
namespace ns_CombatFormulas_lambda_30d350e1_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatFormulas_lambda_30d350e1_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_CombatFormulas_lambda_30d350e1_operator_call

// @f4 0x140662210
namespace ns_GetResistanceFactors {
struct ActorValueInfo {
    enum { Resistance = 4 };
    unsigned char formAndValueData[0x16c];
    unsigned flagBits : 24;
    unsigned percentage : 1;
    unsigned upperFlags : 7;
    unsigned valueType;
};

struct ActorValueRegistry {
    enum Builtin {
        Physical = 21, Poison = 49, Fire = 92, Electrical = 93, Frost = 94,
        RadiationIngestion = 96, RadiationExposure = 97, Energy = 99
    };
    ActorValueInfo* values[132];
};
ActorValueRegistry* BSTSingletonImplicit_ActorValue_QInstance();

struct ResistanceSettings {
    float damageFactor, damageBase;
    float armorFactor, armorBase, reductionExponent;
    float minReduction, maxReduction;
};

// Physical resistance settings.
extern float fPhysicalDamageFactor_uValue_str, fPhysicalDamageBase_uValue_str, fPhysicalArmorFactor_uValue_str, fPhysicalArmorBase_uValue_str, fPhysicalArmorDmgReductionExp_uValue_str, fPhysicalMaxDamageReduction_uValue_str, fPhysicalMinDamageReduction_uValue_str;

// Fire resistance settings.
extern float fFireDamageFactor_uValue_str, fFireDamageBase_uValue_str, fFireArmorFactor_uValue_str, fFireArmorBase_uValue_str, fFireArmorDmgReductionExp_uValue_str, fFireMaxDamageReduction_uValue_str, fFireMinDamageReduction_uValue_str;

// Frost resistance settings.
extern float fFrostDamageFactor_uValue_str, fFrostDamageBase_uValue_str, fFrostArmorFactor_uValue_str, fFrostArmorBase_uValue_str, fFrostArmorDmgReductionExp_uValue_str, fFrostMaxDamageReduction_uValue_str, fFrostMinDamageReduction_uValue_str;

// Energy resistance settings.
extern float fEnergyDamageFactor_uValue_str, fEnergyDamageBase_uValue_str, fEnergyArmorFactor_uValue_str, fEnergyArmorBase_uValue_str, fEnergyArmorDmgReductionExp_uValue_str, fEnergyMaxDamageReduction_uValue_str, fEnergyMinDamageReduction_uValue_str;

// Electrical resistance settings.
extern float fShockDamageFactor_uValue_str, fShockDamageBase_uValue_str, fShockArmorFactor_uValue_str, fShockArmorBase_uValue_str, fShockArmorDmgReductionExp_uValue_str, fShockMaxDamageReduction_uValue_str, fShockMinDamageReduction_uValue_str;

// Radiation resistance settings.
extern float fRadsDamageFactor_uValue_str, fRadsDamageBase_uValue_str, fRadsArmorFactor_uValue_str, fRadsArmorBase_uValue_str, fRadsArmorDmgReductionExp_uValue_str, fRadsMaxDamageReduction_uValue_str, fRadsMinDamageReduction_uValue_str;

// Poison resistance settings.
extern float fPoisonDamageFactor_uValue_str, fPoisonDamageBase_uValue_str, fPoisonArmorFactor_uValue_str, fPoisonArmorBase_uValue_str, fPoisonArmorDmgReductionExp_uValue_str, fPoisonMaxDamageReduction_uValue_str, fPoisonMinDamageReduction_uValue_str;

bool GetResistanceFactors(const ActorValueInfo* value, ResistanceSettings* settings)
{
    bool found = false;
    if (!value->percentage && value->valueType == ActorValueInfo::Resistance) {
        found = true;
        if (value == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Physical]) {
            settings->damageFactor = fPhysicalDamageFactor_uValue_str;
            settings->damageBase = fPhysicalDamageBase_uValue_str;
            settings->armorFactor = fPhysicalArmorFactor_uValue_str;
            settings->armorBase = fPhysicalArmorBase_uValue_str;
            settings->reductionExponent = fPhysicalArmorDmgReductionExp_uValue_str;
            settings->minReduction = fPhysicalMinDamageReduction_uValue_str;
            settings->maxReduction = fPhysicalMaxDamageReduction_uValue_str;
        } else if (value == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Fire]) {
            settings->damageFactor = fFireDamageFactor_uValue_str;
            settings->damageBase = fFireDamageBase_uValue_str;
            settings->armorFactor = fFireArmorFactor_uValue_str;
            settings->armorBase = fFireArmorBase_uValue_str;
            settings->reductionExponent = fFireArmorDmgReductionExp_uValue_str;
            settings->minReduction = fFireMinDamageReduction_uValue_str;
            settings->maxReduction = fFireMaxDamageReduction_uValue_str;
        } else if (value == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Frost]) {
            settings->damageFactor = fFrostDamageFactor_uValue_str;
            settings->damageBase = fFrostDamageBase_uValue_str;
            settings->armorFactor = fFrostArmorFactor_uValue_str;
            settings->armorBase = fFrostArmorBase_uValue_str;
            settings->reductionExponent = fFrostArmorDmgReductionExp_uValue_str;
            settings->minReduction = fFrostMinDamageReduction_uValue_str;
            settings->maxReduction = fFrostMaxDamageReduction_uValue_str;
        } else if (value == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Energy]) {
            settings->damageFactor = fEnergyDamageFactor_uValue_str;
            settings->damageBase = fEnergyDamageBase_uValue_str;
            settings->armorFactor = fEnergyArmorFactor_uValue_str;
            settings->armorBase = fEnergyArmorBase_uValue_str;
            settings->reductionExponent = fEnergyArmorDmgReductionExp_uValue_str;
            settings->minReduction = fEnergyMinDamageReduction_uValue_str;
            settings->maxReduction = fEnergyMaxDamageReduction_uValue_str;
        } else if (value == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Electrical]) {
            settings->damageFactor = fShockDamageFactor_uValue_str;
            settings->damageBase = fShockDamageBase_uValue_str;
            settings->armorFactor = fShockArmorFactor_uValue_str;
            settings->armorBase = fShockArmorBase_uValue_str;
            settings->reductionExponent = fShockArmorDmgReductionExp_uValue_str;
            settings->minReduction = fShockMinDamageReduction_uValue_str;
            settings->maxReduction = fShockMaxDamageReduction_uValue_str;
        } else if (value == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::RadiationIngestion] ||
                   value == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::RadiationExposure]) {
            settings->damageFactor = fRadsDamageFactor_uValue_str;
            settings->damageBase = fRadsDamageBase_uValue_str;
            settings->armorFactor = fRadsArmorFactor_uValue_str;
            settings->armorBase = fRadsArmorBase_uValue_str;
            settings->reductionExponent = fRadsArmorDmgReductionExp_uValue_str;
            settings->minReduction = fRadsMinDamageReduction_uValue_str;
            settings->maxReduction = fRadsMaxDamageReduction_uValue_str;
        } else if (value == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Poison]) {
            settings->damageFactor = fPoisonDamageFactor_uValue_str;
            settings->damageBase = fPoisonDamageBase_uValue_str;
            settings->armorFactor = fPoisonArmorFactor_uValue_str;
            settings->armorBase = fPoisonArmorBase_uValue_str;
            settings->reductionExponent = fPoisonArmorDmgReductionExp_uValue_str;
            settings->minReduction = fPoisonMinDamageReduction_uValue_str;
            settings->maxReduction = fPoisonMaxDamageReduction_uValue_str;
        } else {
            found = false;
        }
    }
    return found;
}
}   // namespace ns_GetResistanceFactors

// @f4 0x140662680
namespace ns_CombatFormulas_lambda_c6672402_operator_call {
// The float combiner.  src: traced callee
extern "C" float CombatFormulas_lambda_a0c20160_operator_call(void* p0, float value, void* p20);

// The argument object.  src: reasoned name
struct ArgObject {
    uint8_t m_pad000[0x1a];
    uint8_t m_ucKind1a;   // +0x1a
    uint8_t m_pad01b[5];
    void* m_pField20;     // +0x20
};

// The accumulator object.  src: reasoned name
struct Accumulator {
    void* m_pField0;   // +0x00
    float* m_pField8;  // +0x08
};

// Combines the float into the accumulator.  src: reasoned name
uint32_t CombatFormulas_lambda_c6672402_operator_call(Accumulator* self, ArgObject* arg, float value)
{
    if (arg && arg->m_ucKind1a == 0xc) {
        float result = value;
        if (arg->m_pField20)
            result = CombatFormulas_lambda_a0c20160_operator_call(self->m_pField0, value, arg->m_pField20);

        float* pOut = self->m_pField8;
        *pOut += result;
    }
    return 1;
}
}   // namespace ns_CombatFormulas_lambda_c6672402_operator_call

// @f4 0x140662740
namespace ns_CombatFormulas_lambda_3309ef2b_operator_call {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint8_t CombatFormulas_lambda_3309ef2b_operator_call(uint64_t argument1,int64_t argument2)

{

  int64_t value1;

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  if (*(int64_t *)(value1 + 0x1f8) != argument2) {

    value1 = BSTSingletonImplicit_ActorValue_QInstance();

    if (*(int64_t *)(value1 + 0x118) != argument2) {

      value1 = BSTSingletonImplicit_ActorValue_QInstance();

      if (*(int64_t *)(value1 + 0x328) != argument2) {

        value1 = BSTSingletonImplicit_ActorValue_QInstance();

        if (*(int64_t *)(value1 + 0x330) != argument2) {

          return 0;

        }

      }

    }

  }

  return 1;

}
}   // namespace ns_CombatFormulas_lambda_3309ef2b_operator_call

// @f4 0x1406627a0
namespace ns_CombatFormulas_lambda_3309ef2b_helper_func_cdecl {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint8_t CombatFormulas_lambda_3309ef2b_helper_func_cdecl(int64_t argument1)

{

  int64_t value1;

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  if (*(int64_t *)(value1 + 0x1f8) != argument1) {

    value1 = BSTSingletonImplicit_ActorValue_QInstance();

    if (*(int64_t *)(value1 + 0x118) != argument1) {

      value1 = BSTSingletonImplicit_ActorValue_QInstance();

      if (*(int64_t *)(value1 + 0x328) != argument1) {

        value1 = BSTSingletonImplicit_ActorValue_QInstance();

        if (*(int64_t *)(value1 + 0x330) != argument1) {

          return 0;

        }

      }

    }

  }

  return 1;

}
}   // namespace ns_CombatFormulas_lambda_3309ef2b_helper_func_cdecl

// @f4 0x140662830
namespace ns_CombatFormulas_lambda_ccbd8470_operator_call {
typedef float (*MemberCallback_27)(uint64_t, uint64_t);

uint64_t CombatFormulas_lambda_ccbd8470_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
    if (!(value61 == 0)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value61 != value211)) {
            const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value271 + 0x58);
            const float callResult391 = (*reinterpret_cast<const MemberCallback_27*>(value311 + 0x8))((value271 + 0x58), value61);
            if (!(callResult391 > _mm_cvtss_f32(_mm_setzero_ps()))) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value501) = 1;
            }
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value611 = *reinterpret_cast<const uint8_t*>(value561);
    return static_cast<uint8_t>(value611 == static_cast<uint8_t>(0));
}
}   // namespace ns_CombatFormulas_lambda_ccbd8470_operator_call

// @f4 0x140662890
namespace ns_CombatFormulas_lambda_d02714e6_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CombatFormulas_lambda_d02714e6_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_CombatFormulas_lambda_d02714e6_operator_call

// @f4 0x140662910
namespace ns_CombatFormulas_lambda_055bd46b_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CombatFormulas_lambda_055bd46b_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_CombatFormulas_lambda_055bd46b_operator_call

// @f4 0x1406629a0
namespace ns_CombatFormulas_lambda_2238e371_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatFormulas_lambda_2238e371_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatFormulas_lambda_2238e371_operator_call

// @f4 0x1406629c0
namespace ns_CombatFormulas_lambda_2238e371_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CombatFormulas_lambda_2238e371_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_CombatFormulas_lambda_2238e371_helper_func_cdecl

// @f4 0x140662a30
namespace ns_CombatFormulas_lambda_9505c0fb_operator_call {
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

bool CombatFormulas_lambda_9505c0fb_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_CombatFormulas_lambda_9505c0fb_operator_call

// @f4 0x140662a80
namespace ns_CombatFormulas_lambda_9505c0fb_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatFormulas_lambda_9505c0fb_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatFormulas_lambda_9505c0fb_helper_func_cdecl

// @f4 0x140662b00
namespace ns_CombatFormulas_lambda_82c4be2d_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_CombatFormulas_lambda_82c4be2d_operator_call

// @f4 0x140662b40
namespace ns_CombatFormulas_lambda_c6a13caa_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatFormulas_lambda_c6a13caa_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_CombatFormulas_lambda_c6a13caa_operator_call

// @f4 0x140662bd0
namespace ns_CombatFormulas_lambda_8b8b7bb9_operator_call {
// The object the counter lives on.  src: reasoned name
struct CountHolder
{
    int* m_pCounter;   // +0x00
    void* m_pField8;   // +0x08
    void* m_pField10;  // +0x10
};

// The candidate that is checked.  src: reasoned name
struct CountCandidate
{
    char pad0[0x100];
    void* m_pField100;  // +0x100
};

bool Actor_IsCrippled(void* aField8, void* aCandidate);

// Counts the candidate when it is the current one.  src: reasoned name
bool CombatFormulas_lambda_8b8b7bb9_operator_call(CountHolder* self, CountCandidate* aCandidate)
{
    void* candidate = aCandidate->m_pField100;
    if (candidate)
    {
        if (candidate == *(void**)self->m_pField10)
        {
            if (Actor_IsCrippled(self->m_pField8, candidate))
                ++*self->m_pCounter;
        }
    }
    return true;
}
}   // namespace ns_CombatFormulas_lambda_8b8b7bb9_operator_call

// @f4 0x140662c30
namespace ns_CombatFormulas_lambda_057807cb_operator_call {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();
uint64_t Actor_IsCrippled(uint64_t, uint64_t);

uint8_t CombatFormulas_lambda_057807cb_operator_call(uint64_t *argument1,int64_t argument2)

{
  int64_t value1;
  char value2;
  int64_t value3;

  value1 = *(int64_t *)(argument2 + 0x100);
  if (value1 != 0) {
    value3 = BSTSingletonImplicit_ActorValue_QInstance();
    if ((((*(int64_t *)(value3 + 0x1f8) != value1) &&
         (value3 = BSTSingletonImplicit_ActorValue_QInstance(), *(int64_t *)(value3 + 0x118) != value1)) &&
        (value3 = BSTSingletonImplicit_ActorValue_QInstance(), *(int64_t *)(value3 + 0x328) != value1)) &&
       (value3 = BSTSingletonImplicit_ActorValue_QInstance(), *(int64_t *)(value3 + 0x330) != value1)) {
      return static_cast<uint8_t>(1);
    }
    value2 = (char)(Actor_IsCrippled((uint64_t)(argument1[1]),(uint64_t)(value1)));
    if (value2 != '\0') {
      *(int *)*argument1 = *(int *)*argument1 + 1;
    }
  }
  return static_cast<uint8_t>(1);
}
}   // namespace ns_CombatFormulas_lambda_057807cb_operator_call

// @f4 0x140662cd0
namespace ns_CombatFormulas_lambda_1f64d414_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CombatFormulas_lambda_1f64d414_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_CombatFormulas_lambda_1f64d414_operator_call

// @f4 0x140662e80
namespace ns_AIProcess_ForEachAimModel_lambda_db94416c {
void AIProcess_ForEachEquippedItem_lambda_54d8df1c(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem_lambda_54d8df1c with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachAimModel_lambda_db94416c(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem_lambda_54d8df1c(owner, 0x2b, &pointer);
}
}   // namespace ns_AIProcess_ForEachAimModel_lambda_db94416c

// @f4 0x140662fa0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_94251721 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_54d8df1c(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_94251721(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_54d8df1c(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_94251721

// @f4 0x140662fc0
namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_c6672402 {
struct Form
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    void* ptr;
};

struct ElementPair
{
    Form* object;
    uint32_t valueBits;
};

struct PairArray
{
    ElementPair* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Context
{
    void* unk00;
    float* total;
};

extern "C" float CombatFormulas_lambda_a0c20160_operator_call(void* target, float value, void* data);

void BGSTypedFormValuePair_ForEachPairFloat_lambda_c6672402(Context* context, PairArray* array)
{
    if (!array)
        return;

    ElementPair* end = 0;
    ElementPair* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }

    for (ElementPair* pair = begin; pair != end; ++pair)
    {
        uint32_t valueBits = pair->valueBits;
        Form* form = pair->object;
        if (form && form->formType == 0xc)
        {
            void* ptr = form->ptr;
            float value;
            if (ptr)
                value = CombatFormulas_lambda_a0c20160_operator_call(context->unk00, *(float*)&valueBits, ptr);
            else
                value = *(float*)&valueBits;
            *context->total = value + *context->total;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_c6672402

// @f4 0x140663060
namespace ns_BGSBodyPartData_ForEachPart_lambda_057807cb {
// An entry in the owner's tracked-reference table.  The interesting handle is kept at +0x100.
struct TrackedRef {
    char beforeHandle[0x100];
    void* handle; // +0x100
};

// The owner of the tracked-reference table.
struct RefOwner {
    char beforeRefs[0x58];
    TrackedRef* refs[26]; // +0x58
};

// The shared reference registry queried by BSTSingletonImplicit_ActorValue_QInstance.
struct RefRegistry {
    char beforeNear[0x118];
    void* nearRef;      // +0x118
    char beforePrimary[0xd8];
    void* primaryRef;   // +0x1f8
    char beforeExtra[0x128];
    void* extraRef;     // +0x328
    void* extraRef2;    // +0x330
};

// State supplied by the caller: a counter to bump and a probe reference.
struct CountState {
    int* count;   // +0x0
    void* probe;  // +0x8
};

extern RefRegistry* BSTSingletonImplicit_ActorValue_QInstance();
extern bool Actor_IsCrippled(void* probe, void* handle);

// BGSBodyPartData_ForEachPart_lambda_057807cb
void BGSBodyPartData_ForEachPart_lambda_057807cb(RefOwner* owner, CountState* state)
{
    for (int i = 0; i < 26; ++i) {
        TrackedRef* ref = owner->refs[i];
        if (!ref)
            continue;
        void* handle = ref->handle;
        if (!handle)
            continue;
        if (BSTSingletonImplicit_ActorValue_QInstance()->primaryRef == handle ||
            BSTSingletonImplicit_ActorValue_QInstance()->nearRef == handle ||
            BSTSingletonImplicit_ActorValue_QInstance()->extraRef == handle ||
            BSTSingletonImplicit_ActorValue_QInstance()->extraRef2 == handle) {
            if (Actor_IsCrippled(state->probe, handle))
                ++*state->count;
        }
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_057807cb

// @f4 0x140663110
namespace ns_BGSBodyPartData_ForEachPart_lambda_ccbd8470 {
typedef float (*Callback)(__int64, __int64);
unsigned char BGSBodyPartData_ForEachPart_lambda_ccbd8470(__int64 obj, __int64 obj2)
{
    unsigned char result;
    unsigned int index;
    __int64 cursor;
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    result = 1;
    index = 0;
    cursor = obj + 88;
    again:
    if (result != 0) {
        ptr = *(__int64*)cursor;
        if (ptr != 0) {
            value = *(__int64*)((char*)ptr + 0x100);
            if (value != 0) {
                if (value == *(__int64*)((char*)obj2 + 0x10)) {
                    ptr2 = *(__int64*)((char*)obj2 + 8);
                    if (!(((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr2 + 0x58) + 8))(ptr2 + 88, value) > (float)0)) {
                        *(unsigned char*)*(__int64*)obj2 = 1;
                    }
                }
            }
            result = *(unsigned char*)*(__int64*)obj2 == 0;
        }
        ++index;
        cursor += 8;
        if (index < 26) goto again;
    }
    return result;
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_ccbd8470

// @f4 0x1406631a0
namespace ns_BGSBodyPartData_ForEachPart_lambda_8b8b7bb9 {
// Forward declarations
struct BGSBodyPart; // src: PDB 1.10.155
struct ActorValueInfo; // src: PDB 1.10.155
struct Actor; // src: PDB 1.10.155

struct BGSBodyPartData // src: PDB 1.10.155
{
    char pad[0x58];
    BGSBodyPart *pPartArray[26];
};

struct BGSBodyPart // src: reasoned
{
    char pad[0x100];
    const ActorValueInfo *pActorValue;
};

// Lambda captured by value for GetCount (offsets from disassembly) // src: reasoned
struct Lambda_8b8b7bb
{
    unsigned int *uiCount;          // +0
    Actor *arActor;                 // +8
    const ActorValueInfo **arActorValue; // +0x10 (pointer to pointer, per disassembly)
};

// Actor::IsCrippled // src: PDB 1.10.155
char __fastcall Actor_IsCrippled(Actor *actor, const ActorValueInfo *pActorValue);

// BGSBodyPartData::ForEachPart<<lambda_8b8b7bb...>> // src: PDB 1.10.155
void __fastcall BGSBodyPartData_ForEachPart_lambda_8b8b7bb9(BGSBodyPartData *thisPtr, const Lambda_8b8b7bb *arFunctor)
{
    BGSBodyPart **pPartArray = thisPtr->pPartArray;
    for (__int64 i = 26; i != 0; --i)
    {
        if (*pPartArray != nullptr)
        {
            const ActorValueInfo *pActorValue = (*pPartArray)->pActorValue;
            if (pActorValue != nullptr
                && pActorValue == *arFunctor->arActorValue
                && Actor_IsCrippled(arFunctor->arActor, pActorValue))
            {
                ++*arFunctor->uiCount;
            }
        }
        ++pPartArray;
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_8b8b7bb9

// @f4 0x140663210
namespace ns_GetCount_lambda_3309ef2b {
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t BGSBodyPartData_ForEachPart_lambda_057807cb(uint64_t, uint64_t);

uint32_t GetCount_lambda_3309ef2b(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    uint32_t localState2;
    localState2 = 0;
    const uint64_t callResult1 = Actor_GetBodyPartData(arg2);
    if (callResult1 == 0) {
        const uint32_t value3 = localState2;
        return value3;
    }
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(&localState2);
    localState1.value3 = arg1;
    BGSBodyPartData_ForEachPart_lambda_057807cb(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    const uint32_t value7 = localState2;
    return value7;
}
}   // namespace ns_GetCount_lambda_3309ef2b

// @f4 0x140663270
namespace ns_GetCount_lambda_5e3d6897 {
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t Actor_IsCrippled(uint64_t, uint64_t);

int GetCount_lambda_5e3d6897(int64_t *arg1,uint64_t arg2)
{
  int64_t value1;
  uint64_t value2;
  int64_t *value3;
  int64_t value4;
  int value5;

  value5 = 0;
  value1 = Actor_GetBodyPartData((uint64_t)(arg2));
  if (value1 != 0) {
    value4 = 0x1a;
    value3 = (int64_t *)(value1 + 0x58);
    do {
      if ((((*value3 != 0) && (value1 = *(int64_t *)(*value3 + 0x100), value1 != 0)) &&
          (value1 == *arg1)) && (value2 = Actor_IsCrippled((uint64_t)(arg2), (uint64_t)(value1)), (char)value2 != 0)) {
        value5 = value5 + 1;
      }
      value3 = value3 + 1;
      value4 = value4 + -1;
    } while (value4 != 0);
  }
  return value5;
}
}   // namespace ns_GetCount_lambda_5e3d6897

// @f4 0x140663400
namespace ns_TESObjectWEAP_GetFireTime {
// The default value.  src: reasoned name
extern "C" float TESObjectWEAP_fDefaultFireSeconds;

// The value holder.  src: reasoned name
struct Holder
{
    char pad000[8];
    float m_f8;   // 0x08
};

// The optional source.  src: reasoned name
struct Some
{
    char pad000[0x98];
    Holder* m_p98;   // 0x98
    char pad0a0[0x28];
    float m_fC8;     // 0xc8
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x230];
    Holder* m_p230;   // 0x230
    char pad238[0x28];
    float m_f260;     // 0x260
};

// Picks the value and divides it by the matching scale.
// src: reasoned name
float TESObjectWEAP_GetFireTime(Self* self, Some* a2)
{
    float v = TESObjectWEAP_fDefaultFireSeconds;

    if (a2 != NULL && a2->m_p98 != NULL)
        v = a2->m_p98->m_f8;
    else if (self->m_p230 != NULL)
        v = self->m_p230->m_f8;

    float d = (a2 != NULL) ? a2->m_fC8 : self->m_f260;
    return v / d;
}
}   // namespace ns_TESObjectWEAP_GetFireTime

// @f4 0x140663450
namespace ns_TESObjectWEAP_GetFullPowerSeconds {
struct Obj {
    uint8_t unk00[0x290];
    float value290;
};

struct Sub {
    uint8_t unk00[0xf8];
    float valuef8;
};

extern "C" float TESObjectWEAP_GetFullPowerSeconds(Obj* self, Sub* sub)
{
    if (sub != nullptr) {
        return sub->valuef8;
    }
    return self->value290;
}
}   // namespace ns_TESObjectWEAP_GetFullPowerSeconds

// @f4 0x140663470
namespace ns_BGSBodyPart_GetHealthPercent {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x116.
uint8_t BGSBodyPart_GetHealthPercent(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x116);
}
}   // namespace ns_BGSBodyPart_GetHealthPercent

// @f4 0x140663480
namespace ns_TESObjectWEAP_GetHitBehavior {
struct TargetStruct
{
    uint64_t unk00[0x2b0 / 8];
    uint32_t unk2b0;
};

struct SourceStruct
{
    uint64_t unk00[0x118 / 8];
    uint32_t unk118;
};

extern "C" int32_t TESObjectWEAP_GetHitBehavior(TargetStruct* self, SourceStruct* source)
{
    if (source != nullptr)
    {
        return (int32_t)source->unk118;
    }

    return (int32_t)self->unk2b0;
}
}   // namespace ns_TESObjectWEAP_GetHitBehavior

// @f4 0x1406634a0
namespace ns_TESObjectWEAP_GetMaxRange {
// src: reasoned name. Returns the effective value held by the optional source
// record, falling back to this object's own value when no source is supplied.
struct ValueSource {
    char pad[0xd4];
    float value;
};

struct ValueHolder {
    char pad[0x26c];
    float value;

    float GetEffectiveValue(const ValueSource* source) const;
};

float ValueHolder::GetEffectiveValue(const ValueSource* source) const {
    return source ? source->value : this->value;
}
}   // namespace ns_TESObjectWEAP_GetMaxRange

// @f4 0x1406634c0
namespace ns_TESObjectWEAP_GetMinRange {
struct Obj {
    uint8_t unk00[0x268];
    float value268;
};

struct Sub {
    uint8_t unk00[0xd0];
    float valued0;
};

extern "C" float TESObjectWEAP_GetMinRange(Obj* self, Sub* sub)
{
    if (sub != nullptr) {
        return sub->valued0;
    }
    return self->value268;
}
}   // namespace ns_TESObjectWEAP_GetMinRange

// @f4 0x1406634e0
namespace ns_BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData {
class BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Source
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();    virtual void* GetValue(); // 0x2b8
};

// Reasoned: the cached value (0x08), else the source's value, else none.
struct BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Object
{
    void* BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData() const;

    BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Source* source; // 0x00
    void*                 cached; // 0x08
};

void* BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Object::BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData() const
{
    if (cached)
        return cached;
    if (source)
        return source->GetValue();
    return NULL;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData

// @f4 0x140663500
namespace ns_BGSBodyPart_GetToHitChance {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x117.
uint8_t BGSBodyPart_GetToHitChance(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x117);
}
}   // namespace ns_BGSBodyPart_GetToHitChance

// @f4 0x140663510
namespace ns_ActorState_IsCrouching {
bool ActorState_IsCrouching(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    return (((value1 >> 11) & 7) - 1) <= 3;
}
}   // namespace ns_ActorState_IsCrouching

// @f4 0x140663530
namespace ns_TESObjectWEAP_IsVariablePowerWeapon {
struct UnknownData
{
    uint8_t unknown000[0xf8];
    float unknown0f8;
    uint8_t unknown0fc[0x194];
    float unknown290;
    uint8_t unknown294[0x3b];
    uint8_t unknown2cf;
};

bool TESObjectWEAP_IsVariablePowerWeapon(UnknownData* object, UnknownData* other)
{
    return object->unknown2cf == 7 ||
           (other != nullptr ? other->unknown0f8 : object->unknown290) > 0.0f;
}
}   // namespace ns_TESObjectWEAP_IsVariablePowerWeapon

// @f4 0x140663560
namespace ns_NiMax_int {
// Returns the larger of the two values.
int NiMax(int a, int b) {
    return a > b ? a : b;
}
}   // namespace ns_NiMax_int

// @f4 0x140663570
namespace ns_ActorValue_QAIM_STABILITY {
// The engine's process-wide singleton. Only the fields this unit touches are named.
struct UnkSingleton {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

UnkSingleton* BSTSingletonImplicit_ActorValue_QInstance();

// Returns the pointer stored at offset 0x20 of the process-wide singleton.
void* ActorValue_QAIM_STABILITY()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->unk20;
}
}   // namespace ns_ActorValue_QAIM_STABILITY

// @f4 0x140663590
namespace ns_ActorValue_QATTACK_CONDITION_ALT1 {
// ActorValue_QATTACK_CONDITION_ALT1: the pointer at +0x328 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    void*    value;  // 328
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QATTACK_CONDITION_ALT1()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QATTACK_CONDITION_ALT1

// @f4 0x1406635b0
namespace ns_ActorValue_QATTACK_CONDITION_ALT2 {
// ActorValue_QATTACK_CONDITION_ALT2: the pointer at +0x330 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    void*    value;  // 330
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QATTACK_CONDITION_ALT2()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QATTACK_CONDITION_ALT2

// @f4 0x1406635d0
namespace ns_ActorValue_QATTACK_DAMAGE_MULT {
struct Ret {
    char m_pad_0x0[0x48];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QATTACK_DAMAGE_MULT() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x48); }
}   // namespace ns_ActorValue_QATTACK_DAMAGE_MULT

// @f4 0x140663610
namespace ns_ActorValue_QBLOCK {
struct Ret {
    char m_pad_0x0[0x58];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBLOCK() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x58); }
}   // namespace ns_ActorValue_QBLOCK

// @f4 0x140663630
namespace ns_ActorValue_QCRITICAL_CHANCE {
// ActorValue_QCRITICAL_CHANCE: the pointer at +0xA0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    void*    value;  // A0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QCRITICAL_CHANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QCRITICAL_CHANCE

// @f4 0x140663690
namespace ns_ActorValue_QELECTRICAL_RESISTANCE {
struct ActorValue;

struct ActorValueCatalog {
    enum { ValueIndex = 0x5d };
    ActorValue* entries[ValueIndex + 1];
};

ActorValueCatalog* BSTSingletonImplicit_ActorValue_QInstance();

ActorValue* ActorValue_QELECTRICAL_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->entries[ActorValueCatalog::ValueIndex];
}
}   // namespace ns_ActorValue_QELECTRICAL_RESISTANCE

// @f4 0x1406636b0
namespace ns_ActorValue_QENERGY_RESISTANCE {
// ActorValue_QENERGY_RESISTANCE: the pointer at +0x318 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    void*    value;  // 318
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QENERGY_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QENERGY_RESISTANCE

// @f4 0x1406636e0
namespace ns_ActorValue_QFIRE_RESISTANCE {
// ActorValue_QFIRE_RESISTANCE: the pointer at +0x2E0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    void*    value;  // 2E0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QFIRE_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QFIRE_RESISTANCE

// @f4 0x140663700
namespace ns_ActorValue_QFROST_RESISTANCE {
// ActorValue_QFROST_RESISTANCE: the pointer at +0x2F0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    void*    value;  // 2F0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QFROST_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QFROST_RESISTANCE

// @f4 0x140663720
namespace ns_ActorValue_QLEFT_ATTACK_CONDITION {
// ActorValue_QLEFT_ATTACK_CONDITION: the pointer at +0x118 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    void*    value;  // 118
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLEFT_ATTACK_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QLEFT_ATTACK_CONDITION

// @f4 0x140663740
namespace ns_ActorValue_QLEFT_WEAPON_SPEED_MULT {
// ActorValue_QLEFT_WEAPON_SPEED_MULT: the pointer at +0x130 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    void*    value;  // 130
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLEFT_WEAPON_SPEED_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QLEFT_WEAPON_SPEED_MULT

// @f4 0x140663770
namespace ns_ActorValue_QMELEE_DAMAGE {
struct UnkStruct {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk150;
};

extern "C" UnkStruct* BSTSingletonImplicit_ActorValue_QInstance();

extern "C" uint64_t ActorValue_QMELEE_DAMAGE()
{
    UnkStruct* ptr = BSTSingletonImplicit_ActorValue_QInstance();
    return ptr->unk150;
}
}   // namespace ns_ActorValue_QMELEE_DAMAGE

// @f4 0x1406637b0
namespace ns_ActorValue_QPERCEPTION {
// ActorValue_QPERCEPTION: the pointer at +0x170 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    void*    value;  // 170
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QPERCEPTION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QPERCEPTION

// @f4 0x1406637d0
namespace ns_ActorValue_QPOISON_RESISTANCE {
// ActorValue_QPOISON_RESISTANCE: the pointer at +0x188 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    void*    value;  // 188
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QPOISON_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QPOISON_RESISTANCE

// @f4 0x140663800
namespace ns_ActorValue_QRAD_EXPOSURE_RESISTANCE {
// ActorValue_QRAD_EXPOSURE_RESISTANCE: the pointer at +0x308 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    void*    value;  // 308
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRAD_EXPOSURE_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRAD_EXPOSURE_RESISTANCE

// @f4 0x140663820
namespace ns_ActorValue_QRAD_INGESTION_RESISTANCE {
struct UnkStruct {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t unk300;
};

extern "C" UnkStruct* BSTSingletonImplicit_ActorValue_QInstance();

extern "C" uint64_t ActorValue_QRAD_INGESTION_RESISTANCE()
{
    UnkStruct* ptr = BSTSingletonImplicit_ActorValue_QInstance();
    return ptr->unk300;
}
}   // namespace ns_ActorValue_QRAD_INGESTION_RESISTANCE

// @f4 0x140663840
namespace ns_ActorValue_QRIGHT_ATTACK_CONDITION {
// ActorValue_QRIGHT_ATTACK_CONDITION: the pointer at +0x1F8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    void*    value;  // 1F8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRIGHT_ATTACK_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRIGHT_ATTACK_CONDITION

// @f4 0x1406638b0
namespace ns_CombatState_QTargetLost {
struct Record
{
    unsigned char unknown[0x21];
    unsigned char value;
};

unsigned char CombatState_QTargetLost(const Record* self)
{
    return self->value;
}
}   // namespace ns_CombatState_QTargetLost

// @f4 0x1406638d0
namespace ns_ActorValue_QUNARMED_DAMAGE {
void *BSTSingletonImplicit_ActorValue_QInstance();

void *ActorValue_QUNARMED_DAMAGE() {
  char *result = static_cast<char *>(BSTSingletonImplicit_ActorValue_QInstance());
  return *reinterpret_cast<void **>(result + 0x260);
}
}   // namespace ns_ActorValue_QUNARMED_DAMAGE

// @f4 0x142a14910
namespace ns_init_ActionAttackMissed {
extern unsigned char ActionAttackMissed[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionAttackMissed();

void init_ActionAttackMissed()
{
    BGSDefaultObject_ctor(ActionAttackMissed, "ActionAttackMissed_DO", 6, "Action sent when the actor performs an attack, but misses");
    atexit_atonexit(atexit_ActionAttackMissed);
}
}   // namespace ns_init_ActionAttackMissed

// @f4 0x142a14950
namespace ns_init_ActionLegsCritical {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition ActionLegsCritical;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                   const char* description);
void atexit_ActionLegsCritical();
int atexit_atonexit(void (*cleanup)());

int init_ActionLegsCritical()
{
    BGSDefaultObject_ctor(&ActionLegsCritical, "ActionLegsCritical_DO", 6,
                   "Action performed when an actor's legs hit critical condition");
    return atexit_atonexit(atexit_ActionLegsCritical);
}
}   // namespace ns_init_ActionLegsCritical

// @f4 0x142a14990
namespace ns_init_ActionLegsHeal {
extern unsigned char ActionLegsHeal[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionLegsHeal();

void init_ActionLegsHeal()
{
    BGSDefaultObject_ctor(ActionLegsHeal, "ActionLegsHeal_DO", 6, "Action performed when an actor's legs recover from critical condition");
    atexit_atonexit(atexit_ActionLegsHeal);
}
}   // namespace ns_init_ActionLegsHeal

// @f4 0x142a149d0
namespace ns_init_ActorAllowSubsegmentDamage_DO {
extern unsigned char ActorAllowSubsegmentDamage_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorAllowSubsegmentDamage_DO();

void init_ActorAllowSubsegmentDamage_DO()
{
    BGSDefaultObject_ctor(ActorAllowSubsegmentDamage_DO, "ActorAllowSubsegmentDamage_DO", 4, "Actors with this keyword will take subsegment damage even if they are the player's teammate.");
    atexit_atonexit(atexit_ActorAllowSubsegmentDamage_DO);
}
}   // namespace ns_init_ActorAllowSubsegmentDamage_DO

// @f4 0x142a14a10
namespace ns_init_ActorPreventSubsegmentDamage_DO {
extern unsigned char ActorPreventSubsegmentDamage_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorPreventSubsegmentDamage_DO();

void init_ActorPreventSubsegmentDamage_DO()
{
    BGSDefaultObject_ctor(ActorPreventSubsegmentDamage_DO, "ActorPreventSubsegmentDamage_DO", 4, "Actors with this keyword will not take subsegment damage.");
    atexit_atonexit(atexit_ActorPreventSubsegmentDamage_DO);
}
}   // namespace ns_init_ActorPreventSubsegmentDamage_DO

// @f4 0x142a14a50
namespace ns_init_AttackInjuredAlt1 {
struct StringSetting;
extern StringSetting AttackInjuredAlt1;
extern const char str_Keyword_applied_to_indicate_actor_s_Alt1;

void BGSDefaultObject_ctor(StringSetting* setting, const char* key, uint8_t type, const char* defaultValue);
void atexit_AttackInjuredAlt1();
int atexit_atonexit(void (*cleanup)());

int init_AttackInjuredAlt1()
{
    BGSDefaultObject_ctor(&AttackInjuredAlt1, "AttackInjuredAlt1", 4, &str_Keyword_applied_to_indicate_actor_s_Alt1);
    return atexit_atonexit(atexit_AttackInjuredAlt1);
}
}   // namespace ns_init_AttackInjuredAlt1

// @f4 0x142a14a90
namespace ns_init_AttackInjuredAlt2 {
extern unsigned char AttackInjuredAlt2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AttackInjuredAlt2();

void init_AttackInjuredAlt2()
{
    BGSDefaultObject_ctor(AttackInjuredAlt2, "AttackInjuredAlt2", 4, "Keyword applied to indicate actor's Alt2 attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredAlt2);
}
}   // namespace ns_init_AttackInjuredAlt2

// @f4 0x142a14ad0
namespace ns_init_AttackInjuredLeft {
extern unsigned char AttackInjuredLeft[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AttackInjuredLeft();

void init_AttackInjuredLeft()
{
    BGSDefaultObject_ctor(AttackInjuredLeft, "AttackInjuredLeft", 4, "Keyword applied to indicate actor's left attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredLeft);
}
}   // namespace ns_init_AttackInjuredLeft

// @f4 0x142a14b10
namespace ns_init_AttackInjuredRight {
extern unsigned char AttackInjuredRight[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AttackInjuredRight();

void init_AttackInjuredRight()
{
    BGSDefaultObject_ctor(AttackInjuredRight, "AttackInjuredRight", 4, "Keyword applied to indicate actor's right attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredRight);
}
}   // namespace ns_init_AttackInjuredRight

// @f4 0x142a14b50
namespace ns_init_CombatGunButtImageSpaceModifier_DO {
extern unsigned char CombatGunButtImageSpaceModifier_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatGunButtImageSpaceModifier_DO();

void init_CombatGunButtImageSpaceModifier_DO()
{
    BGSDefaultObject_ctor(CombatGunButtImageSpaceModifier_DO, "CombatGunButtImageSpaceModifier_DO", 0x5d, "Imagespace modifier applied when a gun butt attack is used.");
    atexit_atonexit(atexit_CombatGunButtImageSpaceModifier_DO);
}
}   // namespace ns_init_CombatGunButtImageSpaceModifier_DO

// @f4 0x142a14b90
namespace ns_init_DEG_15_CombatFormulas {
extern float DEG_1_CombatFormulas;
extern float real_41700000;
extern float DEG_15_CombatFormulas;

void init_DEG_15_CombatFormulas()
{
	DEG_15_CombatFormulas = real_41700000 * DEG_1_CombatFormulas;
}
}   // namespace ns_init_DEG_15_CombatFormulas

// @f4 0x142a14bb0
namespace ns_init_DEG_1_CombatFormulas {
extern float DEG_TO_RAD_CombatFormulas;
extern float DEG_1_CombatFormulas;

void init_DEG_1_CombatFormulas()
{
    DEG_1_CombatFormulas = DEG_TO_RAD_CombatFormulas;
}
}   // namespace ns_init_DEG_1_CombatFormulas

// @f4 0x142a14bd0
namespace ns_init_DeathclawAOEAttackExplosion {
extern unsigned char DeathclawAOEAttackExplosion[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DeathclawAOEAttackExplosion();

void init_DeathclawAOEAttackExplosion()
{
    BGSDefaultObject_ctor(DeathclawAOEAttackExplosion, "DeathclawAOEAttackExplosion_DO", 0x5a, "Explosion effect used by the deathclaw's area-of-effect attack");
    atexit_atonexit(atexit_DeathclawAOEAttackExplosion);
}
}   // namespace ns_init_DeathclawAOEAttackExplosion

// @f4 0x142a14c10
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatFormulas {
extern unsigned char EmptyIdentifierSC_CombatFormulas[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatFormulas()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatFormulas, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatFormulas

// @f4 0x142a14c20
namespace ns_init_FailSafeCameraPath_DO {
extern unsigned char FailSafeCameraPath_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FailSafeCameraPath_DO();

void init_FailSafeCameraPath_DO()
{
    BGSDefaultObject_ctor(FailSafeCameraPath_DO, "FailSafeCameraPath_DO", 0x64, "Dialogue CameraPath to use if all else fails");
    atexit_atonexit(atexit_FailSafeCameraPath_DO);
}
}   // namespace ns_init_FailSafeCameraPath_DO

// @f4 0x142a14c60
namespace ns_init_FatManExplosionsFormList_DO {
extern unsigned char FatManExplosionsFormList_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FatManExplosionsFormList_DO();

void init_FatManExplosionsFormList_DO()
{
    BGSDefaultObject_ctor(FatManExplosionsFormList_DO, "FatManExplosionsFormList_DO", 0x5e, "The list of explosions which can spawn from a fatman shell.");
    atexit_atonexit(atexit_FatManExplosionsFormList_DO);
}
}   // namespace ns_init_FatManExplosionsFormList_DO

// @f4 0x142a14ca0
namespace ns_init_IgnoreExplosionKnockdownAV_DO {
extern unsigned char IgnoreExplosionKnockdownAV_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IgnoreExplosionKnockdownAV_DO();

void init_IgnoreExplosionKnockdownAV_DO()
{
    BGSDefaultObject_ctor(IgnoreExplosionKnockdownAV_DO, "IgnoreExplosionKnockdownAV_DO", 0x62, "if not zero for an actor, the actor will never be knocked down by explosions");
    atexit_atonexit(atexit_IgnoreExplosionKnockdownAV_DO);
}
}   // namespace ns_init_IgnoreExplosionKnockdownAV_DO

// @f4 0x142a14ce0
namespace ns_init_IgnoreWeapAccBonusInUI {
// Initialises the global default object named "IgnoreWeapAccBonusInUI" and
// registers its destructor.  src: string in the executable

extern char IgnoreWeapAccBonusInUI;              // storage of the global default object
extern const char str_If_a_weapon_has_this_keyword_its_accurac[];      // description text of that object
extern void atexit_IgnoreWeapAccBonusInUI();            // destructor thunk for the global

void* BGSDefaultObject_ctor(void* storage, const char* name, unsigned char formType, const char* description);
int atexit_atonexit(void (*function)());

void init_IgnoreWeapAccBonusInUI()
{
    BGSDefaultObject_ctor(&IgnoreWeapAccBonusInUI, "IgnoreWeapAccBonusInUI", 4, str_If_a_weapon_has_this_keyword_its_accurac);
    atexit_atonexit(atexit_IgnoreWeapAccBonusInUI);
}
}   // namespace ns_init_IgnoreWeapAccBonusInUI

// @f4 0x142a14d20
namespace ns_init_KeywordCanBeThrownDO_SC {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject KeywordCanBeThrownDO_SC;
extern const char str_Keyword_used_to_denote_movable_statics_t[];

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_atonexit(void (*function)());
void atexit_KeywordCanBeThrownDO_SC();

// Dynamic initializer: registers the "KeywordCanBeThrown_DO" keyword slot and its release at exit.
void init_KeywordCanBeThrownDO_SC()
{
    BGSDefaultObject_ctor(&KeywordCanBeThrownDO_SC, "KeywordCanBeThrown_DO", 4, str_Keyword_used_to_denote_movable_statics_t);
    atexit_atonexit(atexit_KeywordCanBeThrownDO_SC);
}
}   // namespace ns_init_KeywordCanBeThrownDO_SC

// @f4 0x142a14d60
namespace ns_init_KeywordCanUnarmedBlock_DO {
extern unsigned char KeywordCanUnarmedBlock_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordCanUnarmedBlock_DO();

void init_KeywordCanUnarmedBlock_DO()
{
    BGSDefaultObject_ctor(KeywordCanUnarmedBlock_DO, "KeywordCanUnarmedBlock_DO", 4, "Keyword to indicate an unarmed weapon can be used for blocking");
    atexit_atonexit(atexit_KeywordCanUnarmedBlock_DO);
}
}   // namespace ns_init_KeywordCanUnarmedBlock_DO

// @f4 0x142a14da0
namespace ns_init_KeywordCannotUsePowerArmor_DO {
extern unsigned char KeywordCannotUsePowerArmor_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordCannotUsePowerArmor_DO();

void init_KeywordCannotUsePowerArmor_DO()
{
    BGSDefaultObject_ctor(KeywordCannotUsePowerArmor_DO, "KeywordCannotUsePowerArmor_DO", 4, "Keyword for preventing an actor from being able to use power armor");
    atexit_atonexit(atexit_KeywordCannotUsePowerArmor_DO);
}
}   // namespace ns_init_KeywordCannotUsePowerArmor_DO

// @f4 0x142a14de0
namespace ns_init_KeywordDisableTunneling_DO {
extern unsigned char KeywordDisableTunneling_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordDisableTunneling_DO();

void init_KeywordDisableTunneling_DO()
{
    BGSDefaultObject_ctor(KeywordDisableTunneling_DO, "KeywordDisableTunneling_DO", 4, "Keyword used to disable tunneling for an actor");
    atexit_atonexit(atexit_KeywordDisableTunneling_DO);
}
}   // namespace ns_init_KeywordDisableTunneling_DO

// @f4 0x142a14e20
namespace ns_init_KeywordTeammateDontUseAmmo_DO {
extern unsigned char KeywordTeammateDontUseAmmo_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordTeammateDontUseAmmo_DO();

void init_KeywordTeammateDontUseAmmo_DO()
{
    BGSDefaultObject_ctor(KeywordTeammateDontUseAmmo_DO, "KeywordTeammateDontUseAmmo_DO", 4, "Keyword to indicate a teammate who shouldn't use ammo");
    atexit_atonexit(atexit_KeywordTeammateDontUseAmmo_DO);
}
}   // namespace ns_init_KeywordTeammateDontUseAmmo_DO

// @f4 0x142a14e60
namespace ns_init_MobilityInjuredLeft {
extern unsigned char MobilityInjuredLeft[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MobilityInjuredLeft();

void init_MobilityInjuredLeft()
{
    BGSDefaultObject_ctor(MobilityInjuredLeft, "MobilityInjuredLeft", 4, "Keyword applied to indicate actor's left mobility condition has been injured");
    atexit_atonexit(atexit_MobilityInjuredLeft);
}
}   // namespace ns_init_MobilityInjuredLeft

// @f4 0x142a14ea0
namespace ns_init_MobilityInjuredRight {
extern unsigned char MobilityInjuredRight[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MobilityInjuredRight();

void init_MobilityInjuredRight()
{
    BGSDefaultObject_ctor(MobilityInjuredRight, "MobilityInjuredRight", 4, "Keyword applied to indicate actor's right mobility condition has been injured");
    atexit_atonexit(atexit_MobilityInjuredRight);
}
}   // namespace ns_init_MobilityInjuredRight

// @f4 0x142a14ee0
namespace ns_init_OneHandBlockEquipSlot {
extern unsigned char OneHandBlockEquipSlot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_OneHandBlockEquipSlot();

void init_OneHandBlockEquipSlot()
{
    BGSDefaultObject_ctor(OneHandBlockEquipSlot, "OneHandBlockEquipSlot_DO", 0x7c, "Equip slot used for blocking with one-handed weapons");
    atexit_atonexit(atexit_OneHandBlockEquipSlot);
}
}   // namespace ns_init_OneHandBlockEquipSlot

// @f4 0x142a14f20
namespace ns_init_PlayerCoverSoundWeaponAIn {
extern unsigned char PlayerCoverSoundWeaponAIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponAIn();

void init_PlayerCoverSoundWeaponAIn()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAIn, "PlayerCoverSoundWeaponAIn", 0x84, "Sound played when entering cover with Weapon A");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponAIn);
}
}   // namespace ns_init_PlayerCoverSoundWeaponAIn

// @f4 0x142a14f60
namespace ns_init_PlayerCoverSoundWeaponAKeyword {
extern unsigned char PlayerCoverSoundWeaponAKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponAKeyword();

void init_PlayerCoverSoundWeaponAKeyword()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAKeyword, "PlayerCoverSoundWeaponAKeyword", 4, "Keyword used to identify weapons that play cover sounds");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponAKeyword);
}
}   // namespace ns_init_PlayerCoverSoundWeaponAKeyword

// @f4 0x142a14fa0
namespace ns_init_PlayerCoverSoundWeaponAOut {
extern unsigned char PlayerCoverSoundWeaponAOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponAOut();

void init_PlayerCoverSoundWeaponAOut()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAOut, "PlayerCoverSoundWeaponAOut", 0x84, "Sound played when exiting cover with Weapon A");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponAOut);
}
}   // namespace ns_init_PlayerCoverSoundWeaponAOut

// @f4 0x142a14fe0
namespace ns_init_PlayerCoverSoundWeaponDefaultIn {
extern unsigned char PlayerCoverSoundWeaponDefaultIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponDefaultIn();

void init_PlayerCoverSoundWeaponDefaultIn()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponDefaultIn, "PlayerCoverSoundWeaponDefaultIn", 0x84, "Sound played when entering cover with default weapon");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponDefaultIn);
}
}   // namespace ns_init_PlayerCoverSoundWeaponDefaultIn

// @f4 0x142a15020
namespace ns_init_PlayerCoverSoundWeaponDefaultOut {
extern unsigned char PlayerCoverSoundWeaponDefaultOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponDefaultOut();

void init_PlayerCoverSoundWeaponDefaultOut()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponDefaultOut, "PlayerCoverSoundWeaponDefaultOut", 0x84, "Sound played when exiting cover with default weapon");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponDefaultOut);
}
}   // namespace ns_init_PlayerCoverSoundWeaponDefaultOut

// @f4 0x142a15060
namespace ns_init_PlayerGrenadeMineArmedSound_DO {
extern unsigned char PlayerGrenadeMineArmedSound_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerGrenadeMineArmedSound_DO();

void init_PlayerGrenadeMineArmedSound_DO()
{
    BGSDefaultObject_ctor(PlayerGrenadeMineArmedSound_DO, "PlayerGrenadeMineArmedSound_DO", 0x84, "Sound played when the player's grenade/mine is armed and ready to throw");
    atexit_atonexit(atexit_PlayerGrenadeMineArmedSound_DO);
}
}   // namespace ns_init_PlayerGrenadeMineArmedSound_DO

// @f4 0x142a150a0
namespace ns_init_StumbleStartAction {
extern unsigned char StumbleStartAction[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_StumbleStartAction();

void init_StumbleStartAction()
{
    BGSDefaultObject_ctor(StumbleStartAction, "ActionStumbleStart_DO", 6, "Action sent when the actor should attempt to stumble after being hit.");
    atexit_atonexit(atexit_StumbleStartAction);
}
}   // namespace ns_init_StumbleStartAction

// @f4 0x142a150e0
namespace ns_init_SubsegmentDefaultExplosion {
extern unsigned char SubsegmentDefaultExplosion[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_SubsegmentDefaultExplosion();

void init_SubsegmentDefaultExplosion()
{
    BGSDefaultObject_ctor(SubsegmentDefaultExplosion, "SubsegmentDefaultExplosion_DO", 0x5a, "Default explosion effect used when we remove a subsegment based on limb damage.");
    atexit_atonexit(atexit_SubsegmentDefaultExplosion);
}
}   // namespace ns_init_SubsegmentDefaultExplosion

// @f4 0x142a15120
namespace ns_init_VATSStrangerChance {
extern unsigned char VATSStrangerChance[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSStrangerChance();

void init_VATSStrangerChance()
{
    BGSDefaultObject_ctor(VATSStrangerChance, "VATSStrangerChance", 0xb, "Global variable for odds of Mysterious Stranger");
    atexit_atonexit(atexit_VATSStrangerChance);
}
}   // namespace ns_init_VATSStrangerChance

// @f4 0x142a17a00
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatFormulas {
extern float fHk2BSScaleSC_CombatFormulas;
extern float fBS2HkScaleSC_CombatFormulas;

float init_bhkConvert_fBS2HkScaleSC_CombatFormulas()
{
    fBS2HkScaleSC_CombatFormulas = 1.0f / fHk2BSScaleSC_CombatFormulas;
    return 1.0f / fHk2BSScaleSC_CombatFormulas;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatFormulas

// @f4 0x142a209a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatFormulas {
extern float DEG_15_CombatFormulas;
extern float fMaxAngleToConsiderForwardC_CombatFormulas;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatFormulas()
{
    fMaxAngleToConsiderForwardC_CombatFormulas = DEG_15_CombatFormulas;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatFormulas

// @f4 0x142a209c0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas {
extern float DEG_15_CombatFormulas;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas = DEG_15_CombatFormulas;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas

// @f4 0x142a23df0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatFormulas {
extern float DEG_1_CombatFormulas;
extern float fSmallAngleS_CombatFormulas;

void init_Movement_Constants_fSmallAngleS_CombatFormulas()
{
    fSmallAngleS_CombatFormulas = DEG_1_CombatFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatFormulas

// @f4 0x142a23e10
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatFormulas {
extern float DEG_1_CombatFormulas;
extern float fSmallAngleSpeedS_CombatFormulas;

void init_Movement_Constants_fSmallAngleSpeedS_CombatFormulas()
{
    fSmallAngleSpeedS_CombatFormulas = DEG_1_CombatFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatFormulas

// @f4 0x142a29780
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatFormulas {
// A point or scale vector.
struct Point3
{
    float x;
    float y;
    float z;
};

extern float fBS2HkScaleSC_CombatFormulas;
extern Point3 vBS2HkScaleSC_CombatFormulas;

// Static initializer: a uniform vector built from the base value.
void init_bhkConvert_vBS2HkScaleSC_CombatFormulas()
{
    float value = fBS2HkScaleSC_CombatFormulas;
    vBS2HkScaleSC_CombatFormulas.x = value;
    vBS2HkScaleSC_CombatFormulas.y = value;
    vBS2HkScaleSC_CombatFormulas.z = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatFormulas

// @f4 0x142a297b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatFormulas {
extern float fHk2BSScaleSC_CombatFormulas;
extern float vHk2BSScaleSC_CombatFormulas;
extern float vHk2BSScaleSC_m128_f32_1_CombatFormulas;
extern float vHk2BSScaleSC_m128_f32_2_CombatFormulas;

void init_bhkConvert_vHk2BSScaleSC_CombatFormulas()
{
	vHk2BSScaleSC_CombatFormulas = fHk2BSScaleSC_CombatFormulas;
	vHk2BSScaleSC_m128_f32_1_CombatFormulas = fHk2BSScaleSC_CombatFormulas;
	vHk2BSScaleSC_m128_f32_2_CombatFormulas = fHk2BSScaleSC_CombatFormulas;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatFormulas

// @f4 0x142b92290
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatFormulas {
struct HandleObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceState;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[HandleSlotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatFormulas() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + HandleSlotCount;
    do {
        HandleObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatFormulas

// @f4 0x142b92330
namespace ns_atexit_ActionAttackMissed {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionAttackMissed;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionAttackMissed() { BGSDefaultObject_dtor(&ActionAttackMissed); }
}   // namespace ns_atexit_ActionAttackMissed

// @f4 0x142b92340
namespace ns_atexit_ActionLegsCritical {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionLegsCritical;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionLegsCritical() { BGSDefaultObject_dtor(&ActionLegsCritical); }
}   // namespace ns_atexit_ActionLegsCritical

// @f4 0x142b92350
namespace ns_atexit_ActionLegsHeal {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionLegsHeal;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionLegsHeal() { BGSDefaultObject_dtor(&ActionLegsHeal); }
}   // namespace ns_atexit_ActionLegsHeal

// @f4 0x142b92360
namespace ns_atexit_ActorAllowSubsegmentDamage_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorAllowSubsegmentDamage_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorAllowSubsegmentDamage_DO() { BGSDefaultObject_dtor(&ActorAllowSubsegmentDamage_DO); }
}   // namespace ns_atexit_ActorAllowSubsegmentDamage_DO

// @f4 0x142b92370
namespace ns_atexit_ActorPreventSubsegmentDamage_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorPreventSubsegmentDamage_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorPreventSubsegmentDamage_DO() { BGSDefaultObject_dtor(&ActorPreventSubsegmentDamage_DO); }
}   // namespace ns_atexit_ActorPreventSubsegmentDamage_DO

// @f4 0x142b92380
namespace ns_atexit_AttackInjuredAlt1 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredAlt1;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredAlt1() { BGSDefaultObject_dtor(&AttackInjuredAlt1); }
}   // namespace ns_atexit_AttackInjuredAlt1

// @f4 0x142b92390
namespace ns_atexit_AttackInjuredAlt2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredAlt2;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredAlt2() { BGSDefaultObject_dtor(&AttackInjuredAlt2); }
}   // namespace ns_atexit_AttackInjuredAlt2

// @f4 0x142b923a0
namespace ns_atexit_AttackInjuredLeft {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredLeft;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredLeft() { BGSDefaultObject_dtor(&AttackInjuredLeft); }
}   // namespace ns_atexit_AttackInjuredLeft

// @f4 0x142b923b0
namespace ns_atexit_AttackInjuredRight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredRight;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredRight() { BGSDefaultObject_dtor(&AttackInjuredRight); }
}   // namespace ns_atexit_AttackInjuredRight

// @f4 0x142b923c0
namespace ns_atexit_CombatGunButtImageSpaceModifier_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatGunButtImageSpaceModifier_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_CombatGunButtImageSpaceModifier_DO() { BGSDefaultObject_dtor(&CombatGunButtImageSpaceModifier_DO); }
}   // namespace ns_atexit_CombatGunButtImageSpaceModifier_DO

// @f4 0x142b923d0
namespace ns_atexit_DeathclawAOEAttackExplosion {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DeathclawAOEAttackExplosion;
void BGSDefaultObject_dtor(void *object);

void atexit_DeathclawAOEAttackExplosion() { BGSDefaultObject_dtor(&DeathclawAOEAttackExplosion); }
}   // namespace ns_atexit_DeathclawAOEAttackExplosion

// @f4 0x142b923e0
namespace ns_atexit_FailSafeCameraPath_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FailSafeCameraPath_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FailSafeCameraPath_DO() { BGSDefaultObject_dtor(&FailSafeCameraPath_DO); }
}   // namespace ns_atexit_FailSafeCameraPath_DO

// @f4 0x142b923f0
namespace ns_atexit_FatManExplosionsFormList_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FatManExplosionsFormList_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FatManExplosionsFormList_DO() { BGSDefaultObject_dtor(&FatManExplosionsFormList_DO); }
}   // namespace ns_atexit_FatManExplosionsFormList_DO

// @f4 0x142b92400
namespace ns_atexit_IgnoreExplosionKnockdownAV_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IgnoreExplosionKnockdownAV_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_IgnoreExplosionKnockdownAV_DO() { BGSDefaultObject_dtor(&IgnoreExplosionKnockdownAV_DO); }
}   // namespace ns_atexit_IgnoreExplosionKnockdownAV_DO

// @f4 0x142b92410
namespace ns_atexit_IgnoreWeapAccBonusInUI {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IgnoreWeapAccBonusInUI;
void BGSDefaultObject_dtor(void *object);

void atexit_IgnoreWeapAccBonusInUI() { BGSDefaultObject_dtor(&IgnoreWeapAccBonusInUI); }
}   // namespace ns_atexit_IgnoreWeapAccBonusInUI

// @f4 0x142b92420
namespace ns_atexit_KeywordCanBeThrownDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCanBeThrownDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCanBeThrownDO_SC() { BGSDefaultObject_dtor(&KeywordCanBeThrownDO_SC); }
}   // namespace ns_atexit_KeywordCanBeThrownDO_SC

// @f4 0x142b92430
namespace ns_atexit_KeywordCanUnarmedBlock_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCanUnarmedBlock_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCanUnarmedBlock_DO() { BGSDefaultObject_dtor(&KeywordCanUnarmedBlock_DO); }
}   // namespace ns_atexit_KeywordCanUnarmedBlock_DO

// @f4 0x142b92440
namespace ns_atexit_KeywordCannotUsePowerArmor_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCannotUsePowerArmor_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCannotUsePowerArmor_DO() { BGSDefaultObject_dtor(&KeywordCannotUsePowerArmor_DO); }
}   // namespace ns_atexit_KeywordCannotUsePowerArmor_DO

// @f4 0x142b92450
namespace ns_atexit_KeywordDisableTunneling_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordDisableTunneling_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordDisableTunneling_DO() { BGSDefaultObject_dtor(&KeywordDisableTunneling_DO); }
}   // namespace ns_atexit_KeywordDisableTunneling_DO

// @f4 0x142b92460
namespace ns_atexit_KeywordTeammateDontUseAmmo_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordTeammateDontUseAmmo_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordTeammateDontUseAmmo_DO() { BGSDefaultObject_dtor(&KeywordTeammateDontUseAmmo_DO); }
}   // namespace ns_atexit_KeywordTeammateDontUseAmmo_DO

// @f4 0x142b92470
namespace ns_atexit_MobilityInjuredLeft {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MobilityInjuredLeft;
void BGSDefaultObject_dtor(void *object);

void atexit_MobilityInjuredLeft() { BGSDefaultObject_dtor(&MobilityInjuredLeft); }
}   // namespace ns_atexit_MobilityInjuredLeft

// @f4 0x142b92480
namespace ns_atexit_MobilityInjuredRight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MobilityInjuredRight;
void BGSDefaultObject_dtor(void *object);

void atexit_MobilityInjuredRight() { BGSDefaultObject_dtor(&MobilityInjuredRight); }
}   // namespace ns_atexit_MobilityInjuredRight

// @f4 0x142b92490
namespace ns_atexit_OneHandBlockEquipSlot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OneHandBlockEquipSlot;
void BGSDefaultObject_dtor(void *object);

void atexit_OneHandBlockEquipSlot() { BGSDefaultObject_dtor(&OneHandBlockEquipSlot); }
}   // namespace ns_atexit_OneHandBlockEquipSlot

// @f4 0x142b924a0
namespace ns_atexit_PlayerCoverSoundWeaponAIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponAIn;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponAIn() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAIn); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponAIn

// @f4 0x142b924b0
namespace ns_atexit_PlayerCoverSoundWeaponAKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponAKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponAKeyword() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAKeyword); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponAKeyword

// @f4 0x142b924c0
namespace ns_atexit_PlayerCoverSoundWeaponAOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponAOut;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponAOut() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAOut); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponAOut

// @f4 0x142b924d0
namespace ns_atexit_PlayerCoverSoundWeaponDefaultIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponDefaultIn;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponDefaultIn() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponDefaultIn); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponDefaultIn

// @f4 0x142b924e0
namespace ns_atexit_PlayerCoverSoundWeaponDefaultOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponDefaultOut;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponDefaultOut() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponDefaultOut); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponDefaultOut

// @f4 0x142b924f0
namespace ns_atexit_PlayerGrenadeMineArmedSound_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerGrenadeMineArmedSound_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerGrenadeMineArmedSound_DO() { BGSDefaultObject_dtor(&PlayerGrenadeMineArmedSound_DO); }
}   // namespace ns_atexit_PlayerGrenadeMineArmedSound_DO

// @f4 0x142b92500
namespace ns_atexit_StumbleStartAction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StumbleStartAction;
void BGSDefaultObject_dtor(void *object);

void atexit_StumbleStartAction() { BGSDefaultObject_dtor(&StumbleStartAction); }
}   // namespace ns_atexit_StumbleStartAction

// @f4 0x142b92510
namespace ns_atexit_SubsegmentDefaultExplosion {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SubsegmentDefaultExplosion;
void BGSDefaultObject_dtor(void *object);

void atexit_SubsegmentDefaultExplosion() { BGSDefaultObject_dtor(&SubsegmentDefaultExplosion); }
}   // namespace ns_atexit_SubsegmentDefaultExplosion

// @f4 0x142b92520
namespace ns_atexit_VATSStrangerChance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSStrangerChance;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSStrangerChance() { BGSDefaultObject_dtor(&VATSStrangerChance); }
}   // namespace ns_atexit_VATSStrangerChance
