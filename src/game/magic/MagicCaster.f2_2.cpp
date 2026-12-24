// Functions of game/magic/MagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140c65ca0
namespace ns_MagicCaster_ExplodeHitBody {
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
extern const float real_358637bd;
extern const float real_3f800000;
extern const float real_3f000000;

struct ImpulsePoint
{
    float x, y, z;

    float Unitize()
    {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > real_358637bd) {
            const float inverse = real_3f800000 / length;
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
    void* owner;          // 0x10
};

int32_t EffectItem_GetArea(void* settings);
float MagicFormulas_CheckExplosionStrength(int32_t skill, int32_t magnitude, float distance, int32_t mode, int32_t flags);
ImpulseBody* bhkNPCollisionObject_Getbhk_bhkWorld_hknpBodyId(void* space, const uint64_t* key);
float bhkNPCollisionObject_GetMass(ImpulseBody* body);
void bhkWorld_Activate(void* owner, bool activate, bool force, uint32_t flags);
void bhkNPCollisionObject_ApplyLinearImpulse(ImpulseBody* body, const ImpulseVector* impulse);

static inline float GetComponent(const __m128& vector, const __m128& mask)
{
    const __m128 masked = _mm_and_ps(mask, vector);
    const __m128 pair = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair));
}

void MagicCaster_ExplodeHitBody(void* self, ContactPoint* contact, void* space, const ImpulsePoint* center,
                   void* settings, float skill)
{
    const __m128 position = contact->position;
    ImpulsePoint direction;
    direction.x = GetComponent(position, hkVector4fComparison_maskToComparison_4_MagicCaster) * fHk2BSScaleSC_MagicCaster - center->x;
    direction.y = GetComponent(position, hkVector4fComparison_maskToComparison_8_MagicCaster) * fHk2BSScaleSC_MagicCaster - center->y;
    direction.z = GetComponent(position, hkVector4fComparison_maskToComparison_16_MagicCaster) * fHk2BSScaleSC_MagicCaster - center->z;
    const float distance = direction.Unitize();

    const float magnitudeScale = fMagicUnitsPerFoot_uValue_str;
    const int32_t magnitude = static_cast<int32_t>(EffectItem_GetArea(settings) * magnitudeScale);
    float strength = MagicFormulas_CheckExplosionStrength(static_cast<int32_t>(skill), magnitude, distance, 0, 0);
    if (strength > 0.0f) {
        if (strength > fMagicExplosionPowerMax_uValue_str)
            strength = fMagicExplosionPowerMax_uValue_str;
        strength *= fMagicExplosionClutterMult_uValue_str;
        direction.z += real_3f000000;
        direction.x *= strength;
        direction.y *= strength;
        direction.z *= strength;
        direction.x *= fBS2HkScaleSC_MagicCaster;
        direction.y *= fBS2HkScaleSC_MagicCaster;
        direction.z *= fBS2HkScaleSC_MagicCaster;
        ImpulseVector impulse;
        impulse.x = direction.x;
        impulse.y = direction.y;
        impulse.z = direction.z;
        impulse.w = 0.0f;
        if (space) {
            ImpulseBody* body = bhkNPCollisionObject_Getbhk_bhkWorld_hknpBodyId(space, &contact->bodyKey);
            const float scale = bhkNPCollisionObject_GetMass(body);
            const bool activate = true;
            impulse.quad = _mm_mul_ps(impulse.quad, _mm_load1_ps(&scale));
            bhkWorld_Activate(body->owner, activate, activate, 0);
            bhkNPCollisionObject_ApplyLinearImpulse(body, &impulse);
        }
    }
}
}   // namespace ns_MagicCaster_ExplodeHitBody

// @f4 0x140c65f00
namespace ns_MagicCaster_CheckWillKill {
class ActorValueInfo;
class ActorValue {
public:
    char actorValues[0xd8];
    ActorValueInfo *pHEALTH;
};
template <class T> class BSTSingletonImplicit {
public:
    static T &QInstance();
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
class NiAVObject;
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
    return cFormType == 65 ? static_cast<Actor *>(this) : 0;
}
extern Actor *TESObjectREFR_pPlayerRefr;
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
        MagicTarget *target = apTarget->Methods()->GetMagicTarget(apTarget);
        float health = apTarget->GetHealth();
        float totalDamage = 0.0f;
        if (target) {
            ActiveEffectList *list = target->vtable->GetActiveEffectList(target);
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
            bool adjust = actor == TESObjectREFR_pPlayerRefr;
            if (!adjust) {
                Actor *caster = vtable->GetCasterAsActor(this);
                adjust = caster && caster == TESObjectREFR_pPlayerRefr;
            }
            if (adjust) totalDamage = actor->DifficultyLevelAdjustHealthModifier(totalDamage);
        }
        if (totalDamage >= health) return true;
    }
    return false;
}
}   // namespace ns_MagicCaster_CheckWillKill
