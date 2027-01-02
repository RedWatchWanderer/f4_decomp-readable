// CombatAimController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "combat/CombatAimControllerBase.h"
#include "shared/CombatFlagsT.h"
#include "NiPoint3.h"

class Actor;
class ActorStance;
class BGSEquipIndex;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class CombatTargetPtrProxy;
class NiPoint3;
class TESForm;
class TESObjectREFR;
template<class T> class CombatHandlePtrProxy;

class CombatAimController : public CombatAimControllerBase
{
public:
    enum FLAGS
    {
        ACTIVE = 1,
        DISABLED,
        OFFENSIVE = 4,
        LONG_RANGE = 8,
        DISABLE_AIM = 0x10,
        BLOCKED = 0x20,
        FIRING = 0x40,
        AIMED = 0x80,
        READY = 0x100,
        IGNORE_AIM = 0x200,
        CONTINUOUS = 0x400,
        CHECK_AIM = 0x800,
        USE_SUPPRESSIVE_FIRE = 0x1000,
        FORCE_SUPPRESSIVE_FIRE = 0x2000,
        INACTIVE = 0x4000,
        FAILED = 0x8000,
    };

    enum PRIORITY
    {
        NONE,
        VERY_LOW,
        LOW,
        MEDIUM,
        HIGH,
        VERY_HIGH,
        CRITICAL,
        PRIORITY_COUNT,
    };

    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    CombatAimController(CombatController *, PRIORITY, const NiPoint3 &);
    CombatAimController(CombatController *, PRIORITY);
    CombatAimController();
    virtual ~CombatAimController();
    virtual bool CheckAim(float);
    virtual bool CheckAim(const NiPoint3 &);
    virtual bool CheckAim(const NiPoint3 &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &, TESObjectREFR &);
    virtual bool CheckExactAim(const ActorStance &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    void SetAim(const NiPoint3 &);
    void ClearAim();
    const NiPoint3 &QAimLocation() const;
    virtual const NiPoint3 &GetTargetLocation() const;
    bool QActive() const;
    void SetInactive(bool);
    void SetPriority(PRIORITY);
    unsigned int GetCurrentPriority() const;
    unsigned int GetPriority() const;
    unsigned int CalculatePriority(PRIORITY) const;
    void Enable();
    void Disable();
    void SetEnabled(bool);
    bool QEnabled() const;
    bool QAimEnabled() const;
    void SetOwnerID(TESForm *, unsigned int);
    void SetOwnerID(unsigned int);
    unsigned int QOwnerID() const;
    BGSEquipIndex QEquipIndex() const;
    virtual void Update();
    void Start();
    bool CheckShouldUpdate() const;
    float QUpdateTime() const;
    void SetUpdateTime(float);
    void ForceUpdate();
    CombatHandlePtrProxy<Actor> GetAttacker() const;
    CombatTargetPtrProxy GetTarget() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetTargetHandle() const;
    bool IsCombatTarget() const;
    void SetTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
    bool HasTargetLOS(float) const;
    bool HasTargetLOS() const;
    bool IsTargetKnown(float) const;
    bool IsTargetSuspected(float) const;
    bool IsTargetObstructed() const;
    bool IsTargetSeen() const;
    bool GetTargetLastSeenLocation(NiPoint3 &) const;
    bool GetTargetLastVisibleLocation(NiPoint3 &) const;
    bool GetTargetLastAttackLocation(NiPoint3 &) const;
    bool GetTargetLastKnownLocation(NiPoint3 &) const;
    bool GetTargetLastSuspectedLocation(NiPoint3 &) const;
    bool GetTargetLastDetectedEventLocation(NiPoint3 &) const;
    float GetTargetDistanceSquared() const;
    void TargetChanged();
    void Register();
    void Unregister();
    void SetCombatController(CombatController *);
    virtual void ClearCombatController();
    CombatController *QCombatController() const;
    virtual CombatAimController *Clone() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
    static unsigned int CalculateOwnerID(TESForm *, unsigned int);

    CombatController *pCombatController;   // 0x10
    NiPoint3 AimLocation;   // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x24
    PRIORITY ePriority;   // 0x28
    PRIORITY eCurrentPriority;   // 0x2c
    unsigned int uiOwnerID;   // 0x30
    CombatFlagsT<int> Flags;   // 0x34
    AITimer UpdateTimer;   // 0x38
};   // 0x40
