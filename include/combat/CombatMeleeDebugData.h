// CombatMeleeDebugData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "combat/CombatObject.h"
#include "NiPoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatMeleeDebugData : public CombatObject
{
public:
    struct AttackData;

    CombatMeleeDebugData(Actor *, Actor *);
    CombatMeleeDebugData();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    NiPoint3 AttackerLocation;   // 0x10
    NiPoint3 AttackerRotation;   // 0x1c
    NiPoint3 TargetLocation;   // 0x28
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x34
    BSTArray<AttackData, BSTArrayHeapAllocator> ResultArray;   // 0x38
};   // 0x50
