// Functions of game/magic/MagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <intrin.h>
#include "BSTSingletonImplicit.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "types/BGSAttackData.h"
#include "MagicTarget.h"
#include "types/ActiveEffect.h"
#include "types/MagicCaster.h"

// @f4 0x140c62ef0  game/magic/MagicCaster.cpp:306
namespace ns_MagicCaster_Update {
class TESBoundObject;
class BGSProjectile {
public:
    static float GetRelaunchInterval(const BGSProjectile* apProjectile);
};

namespace MagicSystem {
enum SoundID { SOUND_DRAW = 0, SOUND_CHARGE = 1, SOUND_READY = 2, SOUND_RELEASE = 3 };
enum CastingType { CONSTANT_EFFECT = 0, FIRE_AND_FORGET = 1, CONCENTRATION = 2 };
enum Delivery { SELF = 0, TOUCH = 1, AIMED = 2 };
}

class MagicItem {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void VUnk060();
    virtual void VUnk061();
    virtual void VUnk062();
    virtual void VUnk063();
    virtual void VUnk064();
    virtual void VUnk065();
    virtual void VUnk066();
    virtual void VUnk067();
    virtual void VUnk068();
    virtual void VUnk069();
    virtual void VUnk070();
    virtual void VUnk071();
    virtual void VUnk072();
    virtual void VUnk073();
    virtual void VUnk074();
    virtual void VUnk075();
    virtual void VUnk076();
    virtual void VUnk077();
    virtual void VUnk078();
    virtual void VUnk079();
    virtual void VUnk080();
    virtual void VUnk081();
    virtual void VUnk082();
    virtual void VUnk083();
    virtual void VUnk084();
    virtual void VUnk085();
    virtual void VUnk086();
    virtual void VUnk087();
    virtual void VUnk088();
    virtual void VUnk089();
    virtual void VUnk090();
    virtual void VUnk091();
    virtual void VUnk092();
    virtual void VUnk093();
    virtual void VUnk094();
    virtual void VUnk095();
    virtual void VUnk096();
    virtual void VUnk097();
    virtual void VUnk098();
    virtual void VUnk099();
    virtual void VUnk100();
    virtual void VUnk101();
    virtual void VUnk102();
    virtual void VUnk103();
    virtual void VUnk104();
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void VUnk106();
    virtual MagicSystem::Delivery GetDelivery() const;
    virtual void VUnk108();
    virtual float GetFixedCastDuration() const;
};

class MagicCaster {
public:
    enum State { STATE_NONE = 0, STATE_FOUND_IDENT = 1, STATE_CHARGING = 2, STATE_READY = 3, STATE_RELEASE = 4, STATE_STOP = 5 };

    virtual void VCaster000();
    virtual void VCaster001();
    virtual void VCaster002();
    virtual void VCaster003();
    virtual void VCaster004();
    virtual void VCaster005();
    virtual void SpellChargeComplete();
    virtual void Update(float afDelta);

    bool ReleaseCast(TESBoundObject* apSource, bool abFromLoop);
    void InterruptCast(bool abRefund);
    void PlaySound(MagicSystem::SoundID aeSound);
    void SendCastingDetectionEvent(MagicItem* apSpell);
    void SetNextTargetUpdate();

    uint64_t hSounds_pBuffer;
    uint64_t hSounds10;
    uint64_t hSounds18;
    uint32_t hDesiredTarget;     // 20
    MagicItem* pCurrentSpell;    // 28
    State eState;                // 30
    float fCastingTimer;         // 34
    float fCurrentSpellCost;     // 38
    float fMagnitudeOverride;    // 3c
    float fNextTargetUpdate;     // 40
    float fProjectileTimer;      // 44

protected:
    BGSProjectile* FireProjectileFromSource();
};

// src: PC_PDB_2019 0x140c62ef0
void MagicCaster::Update(float afDelta) {
    switch (eState) {
    case STATE_CHARGING:
        fCastingTimer -= afDelta;
        if (fCastingTimer <= 0.0f) {
            eState = STATE_READY;
            fCastingTimer = 0.0f;
            fNextTargetUpdate = 0.0f;
            SpellChargeComplete();
            if (eState == STATE_READY)
                PlaySound(MagicSystem::SOUND_READY);
        }
        break;
    case ::MagicCaster::FIND_TARGETS: {
        MagicItem* pcurrentSpell = pCurrentSpell;
        if (pcurrentSpell) {
            fCastingTimer += afDelta;
            if (pcurrentSpell->GetCastingType() == MagicSystem::CONCENTRATION) {
                if (pcurrentSpell->GetDelivery() == MagicSystem::AIMED) {
                    fProjectileTimer -= afDelta;
                    if (fProjectileTimer <= 0.0f) {
                        fProjectileTimer = BGSProjectile::GetRelaunchInterval(FireProjectileFromSource());
                        SendCastingDetectionEvent(pcurrentSpell);
                    }
                }
                float fMaxTime = pcurrentSpell->GetFixedCastDuration();
                if (fMaxTime > 0.0f && fMaxTime < fCastingTimer) {
                    InterruptCast(false);
                } else if (fCastingTimer >= fNextTargetUpdate) {
                    ReleaseCast(0, true);
                    SetNextTargetUpdate();
                }
            }
        }
        break;
    }
    }
}
}   // namespace ns_MagicCaster_Update

// @f4 0x140c65ca0  game/magic/MagicCaster.cpp:1494
// Applies a hit impulse to the rigid body struck at a Havok contact point, pushing it away
// from a centre point with a strength derived from the attacker's settings.

extern const __m128 hkVector4fComparison_maskToComparison_4_MagicCaster;
extern const __m128 hkVector4fComparison_maskToComparison_8_MagicCaster;
extern const __m128 hkVector4fComparison_maskToComparison_16_MagicCaster;
extern float fHk2BSScaleSC_MagicCaster;
extern float fMagicUnitsPerFoot_uValue_str;
extern float fMagicExplosionPowerMax_uValue_str;
extern float fMagicExplosionClutterMult_uValue_str;
extern float fBS2HkScaleSC_MagicCaster;

struct ImpulsePoint
{
    float x, y, z;

    float Unitize()
    {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > 0.000001f) {
            const float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            length = 0.0f;
        }
        return length;
    }
};

union ImpulseVector
{
    __m128 quad;
    struct { float x, y, z, w; };
};

struct ContactPoint
{
    __m128 position;      // 0x00
    __m128 normal;        // 0x10
    float distance;       // 0x20
    uint32_t shapeKey;    // 0x24
    void* bodyA;          // 0x28
    void* bodyB;          // 0x30
    void* collidable;     // 0x38
    uint64_t bodyKey;     // 0x40
};

struct ImpulseBody
{
    void* vtable;         // 0x00
    void* world;          // 0x08
    void* m_pkSceneObject;          // 0x10
};

int32_t EffectItem_GetArea(void* settings);
float MagicFormulas_CheckExplosionStrength(int32_t skill, int32_t magnitude, float distance, int32_t mode, int32_t flags);
ImpulseBody* bhkNPCollisionObject_Getbhk_bhkWorld(void* space, const uint64_t* key);
float bhkNPCollisionObject_GetMass(ImpulseBody* body);
void bhkWorld_Activate(void* owner, bool activate, bool force, uint32_t flags);
void bhkNPCollisionObject_ApplyLinearImpulse(ImpulseBody* body, const ImpulseVector* impulse);

static inline float GetComponent(const __m128& vector, const __m128& mask)
{
    const __m128 masked = _mm_and_ps(mask, vector);
    const __m128 pair = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair));
}

void MagicCaster_ExplodeHitBody(void* self, ContactPoint* apHit, void* apWorld, const ImpulsePoint* aSourceLoc,
                   void* apDominantEffect, float afSpellCost)
{
    const __m128 position = apHit->position;
    ImpulsePoint direction;
    direction.x = GetComponent(position, hkVector4fComparison_maskToComparison_4_MagicCaster) * fHk2BSScaleSC_MagicCaster - aSourceLoc->x;
    direction.y = GetComponent(position, hkVector4fComparison_maskToComparison_8_MagicCaster) * fHk2BSScaleSC_MagicCaster - aSourceLoc->y;
    direction.z = GetComponent(position, hkVector4fComparison_maskToComparison_16_MagicCaster) * fHk2BSScaleSC_MagicCaster - aSourceLoc->z;
    const float distance = direction.Unitize();

    const float magnitudeScale = fMagicUnitsPerFoot_uValue_str;
    const int32_t magnitude = static_cast<int32_t>(EffectItem_GetArea(apDominantEffect) * magnitudeScale);
    float fmagnitude = MagicFormulas_CheckExplosionStrength(static_cast<int32_t>(afSpellCost), magnitude, distance, 0, 0);
    if (fmagnitude > 0.0f) {
        if (fmagnitude > fMagicExplosionPowerMax_uValue_str)
            fmagnitude = fMagicExplosionPowerMax_uValue_str;
        fmagnitude *= fMagicExplosionClutterMult_uValue_str;
        direction.z += 0.5f;
        direction.x *= fmagnitude;
        direction.y *= fmagnitude;
        direction.z *= fmagnitude;
        direction.x *= fBS2HkScaleSC_MagicCaster;
        direction.y *= fBS2HkScaleSC_MagicCaster;
        direction.z *= fBS2HkScaleSC_MagicCaster;
        ImpulseVector forceHK;
        forceHK.x = direction.x;
        forceHK.y = direction.y;
        forceHK.z = direction.z;
        forceHK.w = 0.0f;
        if (apWorld) {
            ImpulseBody* pcol = bhkNPCollisionObject_Getbhk_bhkWorld(apWorld, &apHit->bodyKey);
            const float scale = bhkNPCollisionObject_GetMass(pcol);
            const bool activate = true;
            forceHK.quad = _mm_mul_ps(forceHK.quad, _mm_load1_ps(&scale));
            bhkWorld_Activate(pcol->m_pkSceneObject, activate, activate, 0);
            bhkNPCollisionObject_ApplyLinearImpulse(pcol, &forceHK);
        }
    }
}

// @f4 0x140c65f00  game/magic/MagicCaster.cpp:1315
namespace ns_MagicCaster_CheckWillKill {
class ActorValueInfo;
class ActorValue {
public:
    char actorValues[0xd8];
    ActorValueInfo *pHEALTH;
};
class EffectSetting : public TESForm {
public:
    struct EffectSettingData {
        unsigned iFlags;
        char effectParameters[0x68 - sizeof(unsigned)];
        ActorValueInfo *pPrimaryAV;
        bool HasFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    };
    char formComponents[0x70 - sizeof(TESForm)];
    EffectSettingData data;
};
class MagicItem : public TESForm {
public:
    char spellComponents[0xb0 - sizeof(TESForm)];
    int iHostileCount;
};
class ActiveEffect {
public:
    char effectState[0x48];
    MagicItem *pSpell;
    char effectData[0x7c - 0x50];
    float fDuration;
    EffectSetting *QEffectSetting() const;
    float GetMagnitude() const;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T *pPtr;
    T *operator->() const { return pPtr; }
};
template <class T> class BSTArrayIterator {
public:
    T *current;
    BSTArrayIterator(T *ptr) : current(ptr) {}
    BSTArrayIterator(const BSTArrayIterator &rhs) : current(rhs.current) {}
    T &operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator &rhs) const { return current != rhs.current; }
    BSTArrayIterator &operator++() { ++current; return *this; }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() const { return empty() ? 0 : static_cast<T *>(this->data); }
    BSTArrayIterator<T> end() const { return empty() ? 0 : static_cast<T *>(this->data) + size; }
};
class ActiveEffectList {
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;
    unsigned char ucIterating;
};
class MagicTarget {
public:
    struct VTable {
        void (*baseMethods[7])();
        ActiveEffectList *(*GetActiveEffectList)(MagicTarget *);
    };
    VTable *vtable;
};
class Actor;
class TESObjectREFR : public TESForm {
public:
    struct VTable {
        void (*baseMethods[125])();
        MagicTarget *(*GetMagicTarget)(TESObjectREFR *);
        void (*referenceMethods[14])();
        NiAVObject *(*Get3D)(TESObjectREFR *);
    };
    const VTable *Methods() const { return *reinterpret_cast<const VTable *const *>(this); }
    float GetHealth() const;
    Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
    float DifficultyLevelAdjustHealthModifier(float afValue);
};
inline Actor *TESObjectREFR::AsActor() {
    return cFormType == ACHR_ID ? static_cast<Actor *>(this) : 0;
}
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
inline float ClampDuration(float value, float lo, float hi) {
    if (lo > value) return lo;
    if (hi < value) return hi;
    return value;
}
class MagicCaster {
public:
    struct VTable {
        void (*baseMethods[13])();
        Actor *(*GetCasterAsActor)(const MagicCaster *);
    };
    VTable *vtable;
    bool CheckWillKill(TESObjectREFR *apTarget, MagicItem *apSpell);
};

// src: PC_PDB_2019 0x140c65f00
bool MagicCaster::CheckWillKill(TESObjectREFR *apTarget, MagicItem *apSpell) {
    if (apTarget && apSpell && apTarget->AsActor() && apTarget->Methods()->Get3D(apTarget) &&
        apSpell->iHostileCount > 0) {
        Actor *actor = apTarget->AsActor();
        MagicTarget *pmt = apTarget->Methods()->GetMagicTarget(apTarget);
        float health = apTarget->GetHealth();
        float totalDamage = 0.0f;
        if (pmt) {
            ActiveEffectList *list = pmt->vtable->GetActiveEffectList(pmt);
            if (list) {
                ++list->ucIterating;
                for (auto it = list->DataA.begin(), end = list->DataA.end(); it != end; ++it) {
                    const BSTSmartPointer<ActiveEffect> &effect = *it;
                    if (!effect.pPtr || effect->pSpell != apSpell) continue;
                    ActorValueInfo *primary = effect->QEffectSetting()->data.pPrimaryAV;
                    if (BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH != primary ||
                        !effect->QEffectSetting()->data.HasFlag(2) || effect->QEffectSetting()->data.HasFlag(1)) continue;
                    float magnitude = effect->GetMagnitude();
                    float duration = effect->fDuration;
                    if (duration > 0) {
                        magnitude *= ClampDuration(duration, 0.0f, 4.0f);
                    }
                    totalDamage += magnitude;
                }
                --list->ucIterating;
            }
        }
        if (actor) {
            bool badjustForDifficulty = actor == TESObjectREFR_pPlayerRefr;
            if (!badjustForDifficulty) {
                Actor *caster = vtable->GetCasterAsActor(this);
                badjustForDifficulty = caster && caster == TESObjectREFR_pPlayerRefr;
            }
            if (badjustForDifficulty) totalDamage = actor->DifficultyLevelAdjustHealthModifier(totalDamage);
        }
        if (totalDamage >= health) return true;
    }
    return false;
}
}   // namespace ns_MagicCaster_CheckWillKill

// @f4 0x140c662d0  game/magic/MagicCaster.cpp:2356
namespace ns_MagicCaster_GetCurrentSpellCost {
class Actor;
class MagicTarget;
class TESObjectREFR;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicItem
{
public:
    float GetCost(Actor* apActor) const;
};


class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13

    float GetCurrentSpellCost();

    char pad08[0x20];
    MagicItem* pCurrentSpell;   // 0x28
    char pad30[0x8];
    float fCurrentSpellCost;    // 0x38
};

// The stored cost, or the spell's cost for this caster while the stored one is still 1.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).
// src: PC_PDB_2019 0x140c662d0
float MagicCaster::GetCurrentSpellCost()
{
    if (fCurrentSpellCost == 1.0f) {
        MagicItem* pspell = pCurrentSpell;
        if (pspell) {
            return pspell->GetCost(GetCasterAsActor());
        }
    }
    return fCurrentSpellCost;
}
}   // namespace ns_MagicCaster_GetCurrentSpellCost

// @f4 0x140c684e0  game/magic/MagicCaster.cpp:1165
namespace ns_MagicCaster_CheckPotentialTouchTarget {
class TESObjectREFR
{
public:
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace) const;
    float GetScale() const;
};

class Actor : public TESObjectREFR
{
public:
    float GetReach() const;
};

class CombatUtilities
{
public:
    static float CalculateMeleeDistanceSquared(const Actor* apAttacker, const Actor* apTarget);
    static float GetAttackerTargetExtents(const Actor* apAttacker, const Actor* apTarget);
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngleMult, float* afDelta, bool abStriking);
};

extern float DAT_1437286b8;   // the setting fCombatDistance

class MagicItem;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;   // slot 14

private:
    void CheckPotentialTouchTarget(Actor* apTarget, Actor** apClosestActor, float* afClosestDelta);
};

// Keeps the target if it is in reach, in front of the caster, and closer to straight ahead than the one so far.
// src: PC_PDB_2019 0x140c684e0
void MagicCaster::CheckPotentialTouchTarget(Actor* apTarget, Actor** apClosestActor, float* afClosestDelta)
{
    Actor* pactor = NULL;
    TESObjectREFR* pcaster = GetCasterObjectReference(&pactor);

    float freach;
    if (pactor) {
        freach = pactor->GetReach() * pactor->GetScale();
    } else {
        freach = DAT_1437286b8;
    }

    float frange;
    if (pactor) {
        Actor* pattacker = pactor;
        const float distanceSquared = CombatUtilities::CalculateMeleeDistanceSquared(pattacker, apTarget);
        frange = sqrtf(distanceSquared - CombatUtilities::GetAttackerTargetExtents(pattacker, apTarget));
        if (frange <= 0.0f) {
            frange = 0.0f;
        }
    } else {
        frange = pcaster->GetDistanceFromReference(apTarget, false, false);
    }
    if (frange > freach) {
        return;
    }

    float fdelta = FLT_MAX;
    if (pactor && !CombatUtilities::IsTargetWithinStrikeAngle(pactor, apTarget, NULL, 1.0f, &fdelta, false)) {
        return;
    }
    if (fdelta <= *afClosestDelta) {
        *afClosestDelta = fdelta;
        *apClosestActor = apTarget;
    }
}
}   // namespace ns_MagicCaster_CheckPotentialTouchTarget

// @f4 0x140c68620  game/magic/MagicCaster.cpp:1969
namespace ns_MagicCaster_FindExplosionTargets {
class Actor;
class NiPoint3;
class TESObjectREFR;

template <class T>
class BSScrapArray;

template <class T>
class NiPointer;

class ProcessLists
{
public:
    class GetActorsFilter
    {
    public:
        virtual bool IsValid(Actor* apActor);
    };

    void GetActorsWithinRangeOfPointFilter(const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& aRetArray, GetActorsFilter& arFilter) const;
};

extern ProcessLists* DAT_1458cee98;   // the ProcessLists singleton
extern float DAT_14372d328;           // the setting fMagicUnitsPerFoot

class ActorTargetCheck : public ProcessLists::GetActorsFilter
{
public:
    ActorTargetCheck(const NiPoint3& arExplosionLocation, Actor* apCaster, bool abIgnoreLOS)
        : rExplosionLocation(arExplosionLocation), pCaster(apCaster), bIgnoreLOS(abIgnoreLOS)
    {
    }

    virtual bool IsValid(Actor* apActor);

    const NiPoint3& rExplosionLocation;   // 0x8
    Actor* pCaster;                       // 0x10
    bool bIgnoreLOS;                      // 0x18
};

class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13

private:
    void FindExplosionTargets(BSScrapArray<NiPointer<TESObjectREFR> >& arActorList, const NiPoint3& arExplosionLocation, float afRadius, bool abConvertToWorldUnits, bool abIgnoreLOS);
};

// src: PC_PDB_2019 0x140c68620
void MagicCaster::FindExplosionTargets(BSScrapArray<NiPointer<TESObjectREFR> >& arActorList, const NiPoint3& arExplosionLocation, float afRadius, bool abConvertToWorldUnits, bool abIgnoreLOS)
{
    if (afRadius != 0.0f) {
        if (abConvertToWorldUnits) {
            afRadius *= DAT_14372d328;
        }
        ActorTargetCheck filter(arExplosionLocation, GetCasterAsActor(), abIgnoreLOS);
        DAT_1458cee98->GetActorsWithinRangeOfPointFilter(arExplosionLocation, afRadius, arActorList, filter);
    }
}
}   // namespace ns_MagicCaster_FindExplosionTargets

// @f4 0x140c68b00  game/magic/MagicCaster.cpp:558
namespace ns_MagicCaster_PostCreationCallback_ModifyActiveEffect {
struct NiNode {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct ActiveEffect {
    virtual void Slot0();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation(void* target);
    uint8_t unknown_08[0x38];
    NiNode* spSourceNode;
    uint8_t unknown_48[0x38];
    float fMagnitude;
    uint32_t uiFlags;
};

struct CasterSource {
    virtual void Slot0();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual void GetCastingSource();
    virtual bool GetIsDualCasting();
    virtual void SetDualCasting();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void PrepareSound();
    virtual void AdjustActiveEffect(ActiveEffect* placed, float amount, bool flag);
    uint8_t unknown_08[0x34];
    float fMagnitudeOverride;
};

struct Projectile {
    uint8_t unknown_00[0x260];
    uint64_t uiFlags;
    bool IsBit28() const { return (uiFlags >> 28) & 1; }
};

class TESObjectREFR;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
void ActiveEffect_SetLoadCasting(ActiveEffect* placed, bool flag);

struct MagicCaster {
    struct PostCreationCallback {
        virtual void Slot0();
        virtual void Run(ActiveEffect* placed);

        CasterSource* rCaster;
        uint8_t unknown_10[0x10];
        void* pActorCaster;
        Projectile* pProjectile;
        float fEffectivenessMult;
        void* rLocation;
        bool bLoadCast;
        bool bAdjustOnlyHostileEffectiveness;
        bool bTargetLocationEffectAppliedToCaster;
    };
};

void MagicCaster::PostCreationCallback::Run(ActiveEffect* apActiveEffect)
{
    if (!apActiveEffect) {
        return;
    }
    if (!pProjectile) {
        if (rCaster->GetIsDualCasting()) {
            apActiveEffect->uiFlags |= ::ActiveEffect::DUAL_CAST;
        } else {
            apActiveEffect->uiFlags &= ~::ActiveEffect::DUAL_CAST;
        }
        float scale = rCaster->fMagnitudeOverride;
        if (scale != 0.0f) {
            apActiveEffect->fMagnitude = scale;
        }
        NiNode* newData = rCaster->GetMagicNode();
        NiNode* oldData = apActiveEffect->spSourceNode;
        if (oldData != newData) {
            if (newData) {
                _InterlockedIncrement(reinterpret_cast<long*>(&newData->m_uiRefCount));
            }
            apActiveEffect->spSourceNode = newData;
            if (oldData) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&oldData->m_uiRefCount)) == 0) {
                    oldData->DeleteThis();
                }
            }
        }
    } else if (pProjectile->IsBit28()) {
        apActiveEffect->uiFlags |= ::ActiveEffect::DUAL_CAST;
    } else {
        apActiveEffect->uiFlags &= ~::ActiveEffect::DUAL_CAST;
    }
    if (bLoadCast) {
        ActiveEffect_SetLoadCasting(apActiveEffect, true);
    }
    rCaster->AdjustActiveEffect(apActiveEffect, fEffectivenessMult, bAdjustOnlyHostileEffectiveness);
    if (bTargetLocationEffectAppliedToCaster && pActorCaster && pActorCaster == TESObjectREFR_pPlayerRefr) {
        apActiveEffect->SetLocation(rLocation);
    }
}
}   // namespace ns_MagicCaster_PostCreationCallback_ModifyActiveEffect

// @f4 0x140c68da0  game/magic/MagicCaster.cpp:1332
namespace ns_MagicCaster_lambda_6aec5a6b_operator_call {
class MagicItem;
class ActorValueInfo;

class EffectSetting {
public:
    uint64_t unk00, SourceFiles, unk10, unk18, unk20, strFullName, unk30, pMenuDispObject;
    uint64_t unk40, unk48, pKeywordsA, unk58, pFilterValidationFunction, pFilterValidationItem;
    uint32_t data_iFlags, data_fBaseCost;
    uint64_t data_pAssociatedForm, data_pAssociatedSkill, data_pResistVariable, unk90, data_pLight, unkA0, data_pEffectShader, data_pEnchantEffect;
    uint64_t unkB8, unkC0, unkC8, unkD0;
    ActorValueInfo* data_pPrimaryAV;
};

class ActorValue {
public:
    uint64_t pABSORB_CHANCE, pACTION_POINTS, pAGGRESSION, pAGILITY, pAIM_STABILITY, pALCHEMY, pANIMATION_MULT, pARMOR_PERKS;
    uint64_t pASSISTANCE, pATTACK_DAMAGE_MULT, pBLINDNESS, pBLOCK, pBLOODY_MESS, pBOW_SPEED_BONUS, pBOW_STAGGER_BONUS, pBRAIN_CONDITION;
    uint64_t pCARRY_WEIGHT, pCHARISMA, pCOMBAT_HEALTH_REGEN_MULT, pCONFIDENCE, pCRITICAL_CHANCE, pDAMAGE_RESISTANCE, pDEAFNESS, pENCHANTING;
    uint64_t pENDURANCE, pENDURANCE_CONDITION, pEXPERIENCE;
    ActorValueInfo* pHEALTH;
};


class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
    uint64_t unk00, unk08, unk10, HitEffectController_pEffect, unk20, unk28, PersistentSound, unk38, spSourceNode;
    MagicItem* pSpell;
    uint64_t pEffect, pTarget, pSource, pHitEffects, pDisplacementSpell;
    uint32_t fElapsedSeconds;
    float fDuration;
};

class lambda_6aec5a6bf2d22970d151ad3a3efaefd2 {
    MagicItem*& spell;
    float& total;
public:
    int operator()(ActiveEffect* const& arspEffect) const;
};

// src: PC_PDB_2019 0x140c68da0
int lambda_6aec5a6bf2d22970d151ad3a3efaefd2::operator()(ActiveEffect* const& arspEffect) const
{
    if (arspEffect && arspEffect->pSpell == spell) {
        ActorValueInfo* actorValue = arspEffect->QEffectSetting()->data_pPrimaryAV;
        if (BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH != actorValue ||
            !(static_cast<uint8_t>(arspEffect->QEffectSetting()->data_iFlags >> 2) & 1) ||
            (static_cast<uint8_t>(arspEffect->QEffectSetting()->data_iFlags >> 1) & 1))
            return 1;
        float magnitude = arspEffect->GetMagnitude();
        float duration = arspEffect->fDuration;
        // Q14: normalize duration before testing it, then clamp the multiplier.
        duration = duration <= 0.0f ? 0.0f : duration;
        if (duration != 0.0f) {
            float bounded = duration < 0.0f ? 0.0f : duration;
            magnitude *= bounded > 4.0f ? 4.0f : bounded;
        }
        total += magnitude;
    }
    return 1;
}
}   // namespace ns_MagicCaster_lambda_6aec5a6b_operator_call
