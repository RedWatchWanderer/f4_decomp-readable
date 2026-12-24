// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <xmmintrin.h>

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
extern "C" void BGSObjectInstance_ctor_BGSObjectInstance(BGSObjectInstance* apInstance, const BGSObjectInstanceT<TESObjectWEAP>* apWeapon);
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
		BGSObjectInstance_ctor_BGSObjectInstance(&unarmedInstance, pUnarmedWeapon);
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

uint32_t BSRandom_UnsignedInt_u_int(uint32_t max);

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
            unsigned int roll = BSRandom_UnsignedInt_u_int(0xFFFFFFFFu) % 1000;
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
