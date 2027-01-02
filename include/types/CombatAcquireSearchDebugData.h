// CombatAcquireSearchDebugData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "shared/CombatRange.h"
#include "types/CombatObject.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatRange;

class CombatAcquireSearchDebugData : public CombatObject
{
public:
    struct ObjectData;

    CombatAcquireSearchDebugData(Actor *, Actor *, const CombatRange &);
    virtual ~CombatAcquireSearchDebugData();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectDataArray;   // 0x10
    NiPoint3 AttackerLocation;   // 0x28
    NiPoint3 TargetLocation;   // 0x34
    CombatRange AcquireRange;   // 0x40
};   // 0x48
