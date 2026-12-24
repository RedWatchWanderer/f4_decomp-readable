// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e46aa0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_AimAtTarget {
#define NIPOINT3_SPECIAL_MEMBERS

class TESForm;
class TESAmmo;
class BGSAttackData;
class MiddleLowProcessData;
class HighProcessData;

enum ACTOR_LOS_LOCATION
{
    LOS_LOCATION_EYE = 0,
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* get() const { return pObject; }

    T* pObject;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}

    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};

class BGSEquipIndex
{
public:
    BGSEquipIndex() {}

    uint32_t uiIndex;
};

class BGSProjectile
{
public:
    bool GetGravityDisabled() const { return (uiFlags >> 17) & 1; }

    char pad000[0xc0];
    uint32_t uiFlags;   // c0
    float fGravity;     // c4
    float fSpeed;       // c8
};

class TESObjectWEAP
{
public:
    struct InstanceData : public TBO_InstanceData
    {
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;

    bool IsMelee() const { int type = cWeaponType; return type >= -1 && type <= 6; }

    char pad000[0x2cf];
    signed char cWeaponType;   // 2cf
};

class NiAVObject
{
public:
    char pad000[0xa0];
    NiPoint3 kWorldTranslate;   // a0
};

class TESObjectREFR
{
public:
    char pad000[0xd0];
    NiPoint3 kLocation;   // d0
};

class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
    void SetLookAtTarget(const NiPoint3& arPoint, float afTolerance, float afA, float afB);
};

class CombatUtilities
{
public:
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR* apTarget, ACTOR_LOS_LOCATION aeLocation);
    static NiPoint3 GetProjectedPointForTarget(NiPoint3 akReleasePoint, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_LOS_LOCATION aeLocation, bool abHighArc);
    static bool IsTargetWithinStrikeAngle(Actor* apActor, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afScale, float* apAngle, bool abFlag);
    static bool IsTargetWithinFiringArc(Actor* apActor, const NiPoint3& arReleasePoint, const NiPoint3& arTargetPoint, float afTolerance, float afArc);
};

class MiddleHighProcessData
{
public:
    char pad000[0x49b];
    bool bAimingAtTarget;   // 49b
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern const float TWOPI_AIProcess_High;

class AIProcess
{
public:
    bool AimAtTarget(Actor* apActor, TESObjectREFR* apTarget, bool abHighArc, float afAngleTolerance, ACTOR_LOS_LOCATION aeAimLocation);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019
bool AIProcess::AimAtTarget(Actor* apActor, TESObjectREFR* apTarget, bool abHighArc, float afAngleTolerance, ACTOR_LOS_LOCATION aeAimLocation)
{
    if (!pHigh || !apTarget)
        return false;

    NiPoint3 targetPoint;
    targetPoint.x = NiPoint3_ZERO_2;
    targetPoint.y = NiPoint3_ZERO_y;
    targetPoint.z = NiPoint3_ZERO_z;

    BGSEquipIndex weaponEquipIndex = apActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0));
    BGSObjectInstanceT<TESObjectWEAP> weapon = apActor->GetCurrentWeapon(weaponEquipIndex);
    TESObjectWEAP* pweapon = weapon.GetObject();
    TESAmmo* pammo = apActor->GetCurrentAmmo(weaponEquipIndex);
    BGSProjectile* pprojectile = pweapon ? pweapon->GetProjectile(pammo, static_cast<const TESObjectWEAP::InstanceData*>(weapon.spInstanceData.get())) : 0;

    NiAVObject* pfireNode = apActor->GetFireNode(weaponEquipIndex);
    NiPoint3 releasePoint = pfireNode ? pfireNode->kWorldTranslate : apActor->kLocation;

    if (pprojectile)
    {
        float fspeed = (abHighArc ? 0.67f : 1.0f) * pprojectile->fSpeed;
        targetPoint = CombatUtilities::GetProjectedPointForTarget(NiPoint3(releasePoint.x, releasePoint.y, releasePoint.z), apTarget, fspeed, pprojectile->GetGravityDisabled() ? 1.0f : pprojectile->fGravity, aeAimLocation, abHighArc);
    }
    else
        targetPoint = CombatUtilities::GetTargetAttackLocation(apTarget, aeAimLocation);

    apActor->SetLookAtTarget(targetPoint, afAngleTolerance, 1.0f, 1.0f);
    pMiddleHigh->bAimingAtTarget = true;

    bool bresult;
    if (pweapon && !pweapon->IsMelee())
        bresult = CombatUtilities::IsTargetWithinFiringArc(apActor, releasePoint, targetPoint, afAngleTolerance, TWOPI_AIProcess_High);
    else
        bresult = CombatUtilities::IsTargetWithinStrikeAngle(apActor, apTarget, 0, 1.0f, 0, false);
    return bresult;
}
}   // namespace ns_AIProcess_AimAtTarget
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
