// CombatCoveredPathDebugData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "combat/CombatObject.h"
#include "NiPointer.h"
#include "shared/BSTTuple.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class BSPathingSolution;
class CombatCoverSearchDebugData;

class CombatCoveredPathDebugData : public CombatObject
{
public:
    CombatCoveredPathDebugData(const BSFixedString &);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;   // 0x10
    BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> CoverSearchDataArray;   // 0x18
    BSFixedString Name;   // 0x30
};   // 0x38
