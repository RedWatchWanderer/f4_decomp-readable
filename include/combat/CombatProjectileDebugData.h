// CombatProjectileDebugData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "combat/CombatObject.h"
#include "NiPoint2.h"
#include "NiPoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiPoint2;
class NiPoint3;
class TESObjectREFR;

class CombatProjectileDebugData : public CombatObject
{
public:
    enum STATUS
    {
        PENDING,
        HIT,
        MISSED,
        STATUS_COUNT,
    };

    struct ProjectileData;

    CombatProjectileDebugData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, const NiPoint3 &, const NiPoint3 &, const NiPoint2 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float, float);
    CombatProjectileDebugData();
    virtual ~CombatProjectileDebugData();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSTArray<ProjectileData *, BSTArrayHeapAllocator> ProjectileArray;   // 0x10
    NiPoint3 AttackerLocation;   // 0x28
    NiPoint3 AnticipatedAttackerLocation;   // 0x34
    NiPoint3 AnticipatedFireLocation;   // 0x40
    NiPoint3 ActualAttackerLocation;   // 0x4c
    NiPoint3 ActualFireLocation;   // 0x58
    NiPoint3 TargetLocation;   // 0x64
    NiPoint3 AnticipatedTargetLocation;   // 0x70
    NiPoint3 ActualTargetLocation;   // 0x7c
    NiPoint3 AimLocation;   // 0x88
    NiPoint3 ImpactLocation;   // 0x94
    NiPoint3 AttackerRotation;   // 0xa0
    NiPoint3 AnticipatedAttackerRotation;   // 0xac
    NiPoint3 ActualAttackerRotation;   // 0xb8
    NiPoint2 AttackerAimAngles;   // 0xc4
    NiPoint2 AnticipatedAttackerAimAngles;   // 0xcc
    NiPoint2 ActualAttackerAimAngles;   // 0xd4
    float fAnticipatedFireTime;   // 0xdc
    float fAnticipatedImpactTime;   // 0xe0
    float fActualFireTime;   // 0xe4
    float fActualImpactTime;   // 0xe8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hTarget;   // 0xec
    AITimeStamp fTimeStamp;   // 0xf0
};   // 0xf8
