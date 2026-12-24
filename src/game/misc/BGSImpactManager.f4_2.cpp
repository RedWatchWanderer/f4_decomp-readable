// Functions of game/misc/BGSImpactManager in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140d19770
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSImpactManager_ProcessEvent_BGSCombatImpactEvent_BSTEventSource_BGSCombatImpactEvent {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BGSImpactDataSet;
class BGSMaterialType;

class TBO_InstanceData : public BSIntrusiveRefCounted
{
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance
{
  public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && !data->DecRef())
            delete data;
    }
};
class TESObjectARMO : public TESForm
{
};
class TESObjectWEAP : public TESForm
{
  public:
    char weaponProperties[0x1f0 - sizeof(TESForm)];
    BGSImpactDataSet* impactDataSet;
    char animationProperties[0x2cf - 0x1f8];
    unsigned char weaponType;
};
class WeaponInstanceData : public TBO_InstanceData
{
  public:
    char weaponProperties[0x48];
    BGSImpactDataSet* impactDataSet;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
  public:
    BGSObjectInstanceT(T* form, TBO_InstanceData* data = nullptr) : BGSObjectInstance(form, data) {}
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
class BGSBlockBashData
{
  public:
    void* formComponent;
    BGSImpactDataSet* impactDataSet;
    BGSMaterialType* materialType;
};
extern const BGSBlockBashData* BGSBlockBashData_GetBlockBashDataForForm(TESForm*, const TBO_InstanceData*);
static inline const BGSBlockBashData* blockData(const BGSObjectInstance& item)
{
    return BGSBlockBashData_GetBlockBashDataForForm(item.object, item.instanceData);
}
static inline BGSImpactDataSet* bashImpact(const BGSObjectInstance& item)
{
    const BGSBlockBashData* data = blockData(item);
    BGSImpactDataSet* impact;
    if (data)
        impact = data->impactDataSet;
    else
        impact = 0;
    return impact;
}
static inline BGSMaterialType* blockMaterial(const BGSObjectInstance& item)
{
    const BGSBlockBashData* data = blockData(item);
    return data ? data->materialType : 0;
}
static inline BGSImpactDataSet* weaponImpact(const Weapon& weapon)
{
    return weapon.instanceData ? static_cast<WeaponInstanceData*>(weapon.instanceData)->impactDataSet
                               : static_cast<TESObjectWEAP*>(weapon.object)->impactDataSet;
}
class BGSEquipIndex
{
  public:
    unsigned index;
};
// The shared Actor layout lacks these methods. Each returns an object through the second argument.
class ImpactActor : public Actor
{
  public:
    BGSEquipIndex Actor_GetWeaponEquipIndex(const Weapon&) const;
    Weapon Actor_GetCurrentWeapon(BGSEquipIndex) const;
    Weapon Actor_GetUnarmedWeapon() const;
    Weapon Actor_GetCurrentMeleeAttackWeapon() const;
    BGSObjectInstanceT<TESObjectARMO> Actor_GetCurrentShield() const;
};
// The race lookup is a virtual call through slot 145 on the primary Actor interface.
struct ActorDispatch
{
    void* beforeRace[145];
    TESRace* (*getRace)(Actor*);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry
{
    unsigned iHandleEntryBits;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle resolver takes the handle by const reference and writes the smart pointer.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& handle, NiPointer<Actor>& smartPointerOut)
{
    const unsigned bits = handle.iBits;
    if (bits)
    {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointerOut = static_cast<Actor*>(entry.object);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (smartPointerOut->m_uiRefCount >> 11) != index)
            smartPointerOut = 0;
    }
    else
    {
        smartPointerOut = 0;
    }
    return smartPointerOut != 0;
}
struct ActorRef
{
    NiPointer<Actor> actor;
    explicit ActorRef(ActorHandle h) { BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(h, actor); }
    ImpactActor* get() const { return static_cast<ImpactActor*>(actor.operator->()); }
    ImpactActor* operator->() const { return get(); }
};
// Both material lookups pass the limb enum as a 32-bit integer after the receiver.
extern BGSMaterialType* TESRace_GetBloodImpactMaterial(const TESRace*, int);
extern BGSMaterialType* Actor_GetBloodImpactMaterial(Actor*, int);
class BGSImpactData
{
  public:
    char impactProperties[0x80];
    void* sound2;
};
extern BGSImpactData* BGSImpactDataSet_GetImpactData_BGSMaterialType(BGSImpactDataSet*, const BGSMaterialType*);
extern Actor* TESObjectREFR_pPlayerRefr;

struct HitData
{
    NiPoint3 hitLocation;
    char contact[0x40 - 12];
    ActorHandle aggressor, target;
    char attack[0x10];
    Weapon weapon;
    char hitInfo[0x18];
    void* ammo;
    char damage[0xc4 - 0x88];
    unsigned flags;
    char damageInfo[8];
    int damagedLimb;
    bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct BGSFootstepEvent;
struct BGSCombatImpactEvent
{
    const HitData* hitData;
};

enum BSEventNotifyControl
{
    kContinue
};
// The event enters through the second base. Its virtual callback adjusts the receiver for sound playback.
struct CombatImpactSink : BSTEventSink<BGSCombatImpactEvent>
{
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent&,
                                              BSTEventSource<BGSCombatImpactEvent>*) = 0;
};
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public CombatImpactSink
{
  public:
    struct ImpactSoundData
    {
        const BGSImpactData& rImpactData;
        const NiPoint3& rLocation;
        void *pObjectToFollow, *pSoundHandle1, *pSoundHandle2;
        bool bPlaySound1, bPlaySound2, bLowPriority;
        void* pPool;

        ImpactSoundData(const BGSImpactData& data, const NiPoint3& location, bool alternate)
            : rImpactData(data), rLocation(location), pObjectToFollow(nullptr),
              pSoundHandle1(nullptr), pSoundHandle2(nullptr), bPlaySound1(!alternate),
              bPlaySound2(alternate), bLowPriority(false), pPool(nullptr)
        {
        }
    };
    struct ImpactSoundDebugData
    {
    };
    bool PlayImpactDataSounds(ImpactSoundData&, const ImpactSoundDebugData&);
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent&,
                                              BSTEventSource<BGSCombatImpactEvent>*);
};

// src: PC_PDB_2019 0x140d19770
BSEventNotifyControl BGSImpactManager::ProcessEvent(const BGSCombatImpactEvent& aEvt,
                                                    BSTEventSource<BGSCombatImpactEvent>*)
{
    ActorRef spaggressor(aEvt.hitData->aggressor);
    ActorRef sptarget(aEvt.hitData->target);
    if (spaggressor.actor && sptarget.actor)
    {
        BGSImpactDataSet* impactSet = 0;
        BGSMaterialType* material;
        if (aEvt.hitData->HasFlag(0))
        {
            if (aEvt.hitData->HasFlag(1))
            {
                ImpactActor* target = sptarget.get();
                Weapon weapon = target->Actor_GetCurrentWeapon(target->Actor_GetWeaponEquipIndex(nullptr));
                material = blockMaterial(weapon);
            }
            else
            {
                auto shield = sptarget->Actor_GetCurrentShield();
                if (shield.object)
                    material = blockMaterial(shield);
                else if (sptarget->pRace)
                {
                    ImpactActor* target = sptarget.get();
                    int limb = aEvt.hitData->damagedLimb;
                    material =
                        TESRace_GetBloodImpactMaterial((*reinterpret_cast<ActorDispatch**>(target))->getRace(target), limb);
                }
                else
                {
                    material = 0;
                }
            }
            Weapon weapon(aEvt.hitData->weapon.object ? aEvt.hitData->weapon : spaggressor->Actor_GetUnarmedWeapon());
            if (aEvt.hitData->HasFlag(15))
            {
                auto shield = spaggressor->Actor_GetCurrentShield();
                impactSet = shield.object ? bashImpact(shield) : bashImpact(weapon);
            }
            else
                impactSet = weaponImpact(weapon);
        }
        else if (aEvt.hitData->HasFlag(15))
        {
            auto melee = sptarget->Actor_GetCurrentMeleeAttackWeapon();
            if (aEvt.hitData->HasFlag(16) && melee.object)
                material = blockMaterial(melee);
            else
                material = Actor_GetBloodImpactMaterial(sptarget.actor, aEvt.hitData->damagedLimb);
            auto shield = spaggressor->Actor_GetCurrentShield();
            if (shield.object)
            {
                const BGSBlockBashData* bash = blockData(shield);
                if (bash)
                    impactSet = bash->impactDataSet;
            }
            else
            {
                Weapon weapon(aEvt.hitData->weapon.object
                                  ? aEvt.hitData->weapon
                                  : spaggressor->Actor_GetCurrentWeapon(spaggressor->Actor_GetWeaponEquipIndex(nullptr)));
                if (weapon.object)
                {
                    const BGSBlockBashData* bash = blockData(weapon);
                    if (bash)
                        impactSet = bash->impactDataSet;
                }
            }
        }
        else
        {
            material = Actor_GetBloodImpactMaterial(sptarget.actor, aEvt.hitData->damagedLimb);
            Weapon weapon(aEvt.hitData->weapon.object ? aEvt.hitData->weapon : spaggressor->Actor_GetUnarmedWeapon());
            unsigned char type = static_cast<TESObjectWEAP*>(weapon.object)->weaponType;
            if ((type == 7 || type == 9) && !aEvt.hitData->ammo)
                impactSet = bashImpact(weapon);
            else
                impactSet = weaponImpact(weapon);
        }
        if (material && impactSet)
        {
            BGSImpactData* impact = BGSImpactDataSet_GetImpactData_BGSMaterialType(impactSet, material);
            if (impact)
            {
                bool second = sptarget.actor == TESObjectREFR_pPlayerRefr && impact->sound2;
                NiPoint3 hitLocation(aEvt.hitData->hitLocation);
                ImpactSoundDebugData debugData;
                PlayImpactDataSounds(ImpactSoundData(*impact, hitLocation, second), debugData);
            }
        }
    }
    return kContinue;
}
}   // namespace ns_BGSImpactManager_ProcessEvent_BGSCombatImpactEvent_BSTEventSource_BGSCombatImpactEvent
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
