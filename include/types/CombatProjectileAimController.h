// CombatProjectileAimController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSFixedString.h"
#include "enums/ACTOR_LOS_LOCATION.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/CombatRange.h"
#include "types/CombatAimController.h"

class Actor;
class ActorStance;
class BGSEquipIndex;
class BGSLoadGameBuffer;
class BGSObjectInstance;
class BGSProjectile;
class BGSSaveGameBuffer;
class CombatController;
class CombatRange;
class NiAVObject;
class NiPoint2;
class NiPoint3;
class TESObjectREFR;

class CombatProjectileAimController : public CombatAimController
{
public:
    CombatProjectileAimController(CombatController *, BGSProjectile *, const BGSObjectInstance &, NiAVObject *, float, CombatAimController::PRIORITY);
    CombatProjectileAimController();
    virtual void Update();
    void SetAim(const NiPoint3 &);
    bool CheckRange();
    bool CheckFiringArc(float);
    virtual bool CheckAim(float);
    virtual bool CheckAim(const NiPoint3 &);
    virtual bool CheckAim(const NiPoint3 &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &, TESObjectREFR &);
    bool CheckExactAim(Actor &, TESObjectREFR &, const ActorStance &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    virtual bool CheckExactAim(const ActorStance &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    bool CheckProjectileAim(Actor *, TESObjectREFR *, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &) const;
    virtual const NiPoint3 &GetTargetLocation() const;
    void SetFireTime(float);
    float QFireTime() const;
    const NiPoint3 &QImpactLocation() const;
    float QImpactTime() const;
    void SetProjectileSpeed(float);
    void SetProjectileDelay(float);
    void SetAimVariance(float);
    void SetMinRange(float);
    void SetMaxRange(float);
    const CombatRange &QRange() const;
    void StartFiring();
    void StopFiring();
    void SetReady(bool);
    float QBlockedTime() const;
    void CalculateFireLocation(Actor *, const NiPoint3 &, const NiPoint3 &, const NiPoint2 &, NiPoint3 &) const;
    static bool CalculateFireLocation(const Actor *, BGSEquipIndex, const ActorStance &, const NiPoint3 &, const NiPoint3 &, const NiPoint2 &, NiPoint3 &);
    static bool CalculateFireLocation(const Actor *, BGSEquipIndex, const ActorStance &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &);
    static bool CalculateFireLocationOffset(const Actor *, BGSEquipIndex, const ActorStance &, const NiPoint2 &, NiPoint3 &);
    virtual CombatProjectileAimController *Clone() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    void CalculateAimLocation(const NiPoint3 &, const NiPoint3 &, NiPoint3 &);
    void CalculateAimLocation(const NiPoint3 &, TESObjectREFR &, const NiPoint3 &, bool, NiPoint3 &, NiPoint3 &, float &);
    void CalculateAimLocation();
    void CalculateSuppressiveFireLocation();
    void CalculateAimOffset(Actor *, const NiPoint3 &, ACTOR_LOS_LOCATION);

public:
    BGSProjectile *pProjectile;   // 0x40
    float fProjectileSpeed;   // 0x48
    float fProjectileRadius;   // 0x4c
    float fProjectileDelay;   // 0x50
    NiPoint3 AnticipatedLocation;   // 0x54
    NiPoint3 AnticipatedRotation;   // 0x60
    NiPoint2 AnticipatedAimAngles;   // 0x6c
    NiPoint3 AnticipatedFireLocation;   // 0x74
    NiPoint3 TargetLocation;   // 0x80
    NiPoint3 TargetLocationOffset;   // 0x8c
    NiPoint3 AimOffset;   // 0x98
    float fImpactTime;   // 0xa4
    float fFireTime;   // 0xa8
    CombatRange Range;   // 0xac
    float fAimVariance;   // 0xb4
    NiPointer<NiAVObject> spFireNode;   // 0xb8
    AITimeStamp fBlockedTimeStamp;   // 0xc0
    BSFixedString FireNodeName;   // 0xc8
};   // 0xd0
