// CombatCoverSearchDebugData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "combat/CombatObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatCoverSearch;
class CombatPathingDebugData;
class CombatPathingSearchArea;

class CombatCoverSearchDebugData : public CombatObject
{
public:
    struct EdgeData;

    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    NiPointer<CombatCoverSearch> spCoverSearch;   // 0x10
    NiPointer<CombatPathingDebugData> spPathingDebugData;   // 0x18
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 0x20
    BSTArray<EdgeData, BSTArrayHeapAllocator> ResultArray;   // 0x28
    NiPoint3 ThreatLocation;   // 0x40
    NiPoint3 ThreatAimLocation;   // 0x4c
};   // 0x58
