// CombatPathingRequestMultiGoal: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathingRequest.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/CombatPathingLocationWeightedGoal.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
public:
    CombatPathingRequestMultiGoal();
    void AddGoal(const BSPathingLocation &, float, float);
    void SetGoalCost(unsigned int, float);
    unsigned int QChosenGoal() const;
    virtual bool SetupSearch(CombatNavmeshSearch *);
    virtual bool StartSearch(CombatNavmeshSearch *);
    virtual bool FinishSearch(CombatNavmeshSearch *);
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder *CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);

    BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator> GoalArray;   // 0x168
    BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> GoalLocationArray;   // 0x180
    unsigned int uiChosenGoal;   // 0x198
};   // 0x1a0
