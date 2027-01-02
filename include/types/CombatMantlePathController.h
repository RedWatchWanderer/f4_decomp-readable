// CombatMantlePathController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/BSTTuple.h"
#include "shared/CombatPathController.h"
#include "types/bhkCollisionQueryResultHandle.h"

class CombatCoverLocation;
class CombatPath;

class CombatMantlePathController : public CombatPathController
{
public:
    CombatMantlePathController(CombatCoverLocation *);
    virtual ~CombatMantlePathController();
    virtual void Start(CombatPath *);
    virtual void Update(CombatPath *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator> CollisionQueryArray;   // 0x18
    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x30
};   // 0x38
