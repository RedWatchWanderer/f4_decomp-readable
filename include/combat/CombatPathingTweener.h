// CombatPathingTweener: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatObject.h"
#include "NiPoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiPoint3;

class CombatPathingTweener : public CombatObject
{
public:
    CombatPathingTweener(Actor *, const NiPoint3 &, float, float, float);
    CombatPathingTweener();
    void Update();
    bool QFinished() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x10
    NiPoint3 TargetLocation;   // 0x14
    float fTargetAngle;   // 0x20
    float fStartTime;   // 0x24
    float fEndTime;   // 0x28
    float fCurrentTime;   // 0x2c
};   // 0x30
