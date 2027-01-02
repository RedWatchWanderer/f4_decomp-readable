// CombatTargetLocation: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatObject.h"
#include "NiPoint3.h"
#include "shared/CombatTargetLocationAngle.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatTargetLocationAngle;
class NiPoint3;

class CombatTargetLocation : public CombatObject
{
public:
    CombatTargetLocation(unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, const CombatTargetLocationAngle &, const NiPoint3 &);
    CombatTargetLocation();
    virtual ~CombatTargetLocation();
    unsigned int QTargetID() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> QOwner() const;
    const NiPoint3 &QLocationOffset() const;
    const CombatTargetLocationAngle &QAngle() const;
    bool CheckPoint(const NiPoint3 &, const NiPoint3 &, float) const;
    bool CheckAngle(const NiPoint3 &, const NiPoint3 &, float) const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hOwner;   // 0x10
    unsigned int uiTargetID;   // 0x14
    CombatTargetLocationAngle Angle;   // 0x18
    NiPoint3 LocationOffset;   // 0x28
};   // 0x38
