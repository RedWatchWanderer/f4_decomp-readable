// CombatPathingGoalPolicyLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "types/BSFastNavmeshTriLocation.h"

class CombatNavmeshSearchNode;
class CombatPathingRequest;
class NiPoint3;

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy
{
public:
    bool IsGoal(const CombatNavmeshSearchNode &) const;
    float GetHeuristic(const CombatNavmeshSearchNode &) const;
    bool GetGoalLocation(NiPoint3 &) const;
    void SetupGoal(CombatPathingRequest *);

    BSFastNavmeshTriLocation Goal;   // 0x8
};   // 0x28
