// CombatPathRequestWeightedMultiGoal: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathRequestMultiGoal.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;
template<class T0> class BSScrapArray;

class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal
{
public:
    CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> &);
    CombatPathRequestWeightedMultiGoal();
    void SetupRequest(CombatPath *);
    static const char *GetRequestType() { return "CombatPathRequestWeightedMultiGoal"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType());
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSTArray<float, BSTArrayHeapAllocator> CostArray;   // 0x8
};   // 0x20
