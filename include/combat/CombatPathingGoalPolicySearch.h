// CombatPathingGoalPolicySearch: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "combat/BSPathingLOSGridMap.h"
#include "combat/BSPathingLOSMap.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "NiPoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicySearch(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &, const BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> &, const NiPoint3 &);
    CombatPathingGoalPolicySearch();
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &);
    float GetHeuristic(const CombatNavmeshSearchNode &);
    void Setup(CombatNavmeshSearch *);
    bool GetGoalLocation(NiPoint3 &);
    void AddIgnoreLocation(const NiPoint3 &);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
    void operator=(const CombatPathingGoalPolicySearch &);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicySearch");
        return uiclassType;
    }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x8
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;   // 0x10
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;   // 0x18
    NiPoint3 SearchLocation;   // 0x30
    NiPoint3 GoalLocation;   // 0x3c
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;   // 0x48
};   // 0x50
