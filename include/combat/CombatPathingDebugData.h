// CombatPathingDebugData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "combat/CombatObject.h"
#include "shared/CombatFlagsT.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class CombatPathingRequest;

class CombatPathingDebugData : public CombatObject
{
public:
    struct PathData;

    CombatPathingDebugData(const BSFixedString &);
    virtual ~CombatPathingDebugData();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSTArray<PathData *, BSTArrayHeapAllocator> PathDataArray;   // 0x10
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x28
    CombatFlagsT<int> Flags;   // 0x30
    BSFixedString Name;   // 0x38
};   // 0x40
