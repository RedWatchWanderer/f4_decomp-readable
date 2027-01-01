// CombatPathingGoalPolicyFollow: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingGoalPolicyStandard.h"
#include "combat/CombatPathingSolution.h"
#include "NiPoint3.h"
#include "shared/BSTTuple3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathingRequest;
class NiPoint3;

class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicyStandard
{
public:
    CombatPathingGoalPolicyFollow(Actor &, float);
    CombatPathingGoalPolicyFollow() : fTargetAimHeading(0.0f), fTargetRadius(0.0f), fDistance(0.0f), uiDesiredGoalIndex(0xffffffff), uiCurrentGoalIndex(0xffffffff) {}
    void operator=(const CombatPathingGoalPolicyFollow &);
    void Update(CombatPathingRequest *);
    void Setup(CombatNavmeshSearch *);
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &) const;
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFollow");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x28
    float fTargetAimHeading;   // 0x2c
    float fTargetRadius;   // 0x30
    float fDistance;   // 0x34
    BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator> GoalLocationArray;   // 0x38
    unsigned int uiDesiredGoalIndex;   // 0x50
    unsigned int uiCurrentGoalIndex;   // 0x54
    CombatPathingSolution TargetPath;   // 0x58
};   // 0x68
