#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <limits.h>
#include "types/TESFaction.h"
#include "types/TESObjectCELL.h"
#include "types/BGSProjectileData.h"
#include "types/TBO_InstanceData.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;

class TESBoundObject : public TESForm {
    char boundData[0x68 - sizeof(TESForm)];
};
class BGSProjectile : public TESBoundObject {
public:
    char components[0xc0 - sizeof(TESBoundObject)];
    BGSProjectileData Data;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        TBO_InstanceData* old = spInstanceData;
        if (old && !old->DecRef())
            delete old;
    }
    TESForm* pObject;
    // The instance owns this reference and releases it at scope exit.
    TBO_InstanceData* spInstanceData;
};

struct ProcessLists {
    char processState[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> highActorHandles;
};
struct ActorVTable {
    void* preceding[126];
    bool (*IsChild)(const Actor*);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern Actor* pPlayer_2;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern const float fMineExteriorRadiusMult_uValue_str;
extern const float fMinesDelayMin_uValue_str;

class Projectile;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle&, NiPointer<TESObjectREFR>&);
extern TESFaction* TESObjectREFR_GetOwnerAsFaction(const TESObjectREFR*);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle&, NiPointer<Actor>&);
extern bool Actor_GetGhost(const Actor*);
extern bool Projectile_GetMineReactsToTarget(Projectile*, Actor*, Actor*, TESFaction*);
// The variadic call passes the entry point as a 32-bit integer.
extern bool BGSEntryPoint_HandleEntryPoint(int, Actor*, ...);
extern unsigned int BSRandom_UnsignedInt_uint(unsigned int);
// GetHandle writes its return object through the second argument and returns that address.
extern RefHandle* TESObjectREFR_GetHandle(TESObjectREFR*, RefHandle*);

static inline float SquaredDistance(const NiPoint3A& a, const NiPoint3A& b)
{
    __declspec(align(16)) NiPoint3A point = a - b;
    __m128 delta = _mm_load_ps(&point.x);
    __m128 square = _mm_mul_ps(delta, delta);
    __m128 yz = _mm_shuffle_ps(square, square, 0x99);
    square = _mm_add_ss(square, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    square = _mm_add_ss(square, yz);
    return _mm_cvtss_f32(_mm_shuffle_ps(square, square, 0));
}

template<class T>
static inline void AssignTarget(Actor*& target, const T& next)
{
    if (target != next) {
        Actor* previous = target;
        if (next)
            next->IncRefCount();
        target = next;
        if (previous)
            previous->DecRefCount();
    }
}

static inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == ACHR_ID ? static_cast<Actor*>(ref) : 0;
}

static inline bool TestActorFlag(const Actor& actor, unsigned int bit)
{
    return (*reinterpret_cast<const unsigned int*>(actor.m_uFlags) >> bit) & 1;
}

class Projectile : public TESObjectREFR {
    char impactAndMotion[0x1a8 - sizeof(TESObjectREFR)];
    RefHandle hShooter;
    RefHandle hDesiredTarget;
    char effects[0x230 - 0x1b0];
    float fExplosionTimer;
    char sourceAndScale[0x260 - 0x234];
    unsigned __int64 uiFlags;
    bool TestFlag(unsigned int bit) const { return (uiFlags >> bit) & 1; }
protected:
    bool CheckExplosionProximity();
};

// src: PC_PDB_2019 0x140fd6c90
bool Projectile::CheckExplosionProximity()
{
    BGSProjectile* base = static_cast<BGSProjectile*>(data.pObjectReference);
    float fproximity = base->Data.fExplosionProximity;
    if (pParentCell && !(pParentCell->sCellFlags & 1))
        fproximity *= fMineExteriorRadiusMult_uValue_str;
    float fsqrProximity = fproximity * fproximity;
    bool bretVal = false;
    TESFaction* pownerFaction = 0;
    Actor* target = 0;
    {
        NiPointer<TESObjectREFR> spshooter;
        RefHandle shooterHandle = hShooter;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(shooterHandle, spshooter);
        Actor* ptestFightActor = spshooter ? AsActor(spshooter) : 0;
        if (!ptestFightActor)
            pownerFaction = TESObjectREFR_GetOwnerAsFaction(this);

        for (unsigned int i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->highActorHandles.size; ++i) {
            {
                const ActorHandle& handle = static_cast<ActorHandle*>(BSTSingletonSDMBase_pinstanceS_ProcessLists->highActorHandles.data)[i];
                NiPointer<Actor> actor;
                BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, actor);
                AssignTarget(target, actor);
            }
            if (!target || (target->nFlyState != 0 && target->nFlyState != 5))
                continue;
            const ActorVTable* table = *reinterpret_cast<const ActorVTable* const*>(target);
            if (table->IsChild(target) || Actor_GetGhost(target) || TestActorFlag(*target, 26))
                continue;
            if (SquaredDistance(target->data.Location, data.Location) < fsqrProximity &&
                Projectile_GetMineReactsToTarget(this, target, ptestFightActor, pownerFaction)) {
                bretVal = true;
                break;
            }
        }

        if (!TestFlag(14) && !bretVal &&
            SquaredDistance(pPlayer_2->data.Location, data.Location) < fsqrProximity &&
            Projectile_GetMineReactsToTarget(this, pPlayer_2, ptestFightActor, pownerFaction)) {
            float ftriggerChance = 100.0f;
            BGSObjectInstance projectileBaseInstance(data.pObjectReference, 0);
            BGSEntryPoint_HandleEntryPoint(3, pPlayer_2, &projectileBaseInstance, &ftriggerChance);
            if (BSRandom_UnsignedInt_uint(UINT_MAX) % 100 < static_cast<unsigned int>(ftriggerChance)) {
                Actor* player = pPlayer_2;
                AssignTarget(target, player);
                bretVal = true;
            } else {
                uiFlags |= 0x4000;
            }
        }
        if (bretVal && target) {
            fExplosionTimer = (target == TESObjectREFR_pPlayerRefr
                ? static_cast<BGSProjectile*>(data.pObjectReference)->Data.fExplosionTimer : 0.0f) + fMinesDelayMin_uValue_str;
            RefHandle handle;
            hDesiredTarget = *TESObjectREFR_GetHandle(target, &handle);
        }
    }
    if (target)
        target->DecRefCount();
    return bretVal;
}
