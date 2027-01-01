// CombatPathingGoalPolicySearchWander: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer.h"
#include "combat/BSPathingLOSGridMap.h"
#include "combat/BSPathingLOSMap.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "NiPoint3.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class Actor;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;

class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicySearchWander(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &, const BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> &);
    CombatPathingGoalPolicySearchWander() {}
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &);
    float GetHeuristic(const CombatNavmeshSearchNode &);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicySearchWander");
        return uiclassType;
    }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x8
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;   // 0x10
    NiPoint3 WanderLocation;   // 0x18
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;   // 0x28
};   // 0x30
