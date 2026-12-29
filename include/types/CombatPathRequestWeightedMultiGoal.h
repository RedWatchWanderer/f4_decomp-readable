// CombatPathRequestWeightedMultiGoal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/CombatPathRequestMultiGoal.h"

class BGSSaveGameBuffer;
class CombatPath;

class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal
{
public:
    void SetupRequest(CombatPath *);
    void SaveGame(BGSSaveGameBuffer *) const;

    BSTArray<float,BSTArrayHeapAllocator> CostArray;   // 0x8
};   // 0x20
