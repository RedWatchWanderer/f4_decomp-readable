// CombatPathingGoalPolicyLocation: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "types/BSFastNavmeshTriLocation.h"

class CombatNavmeshSearchNode;
class CombatPathingRequest;
class NiPoint3;

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyLocation() {}
    bool IsGoal(const CombatNavmeshSearchNode &) const;
    float GetHeuristic(const CombatNavmeshSearchNode &) const;
    bool GetGoalLocation(NiPoint3 &) const;
    const BSFastNavmeshTriLocation &QGoal() const;
    void SetGoal(const BSFastNavmeshTriLocation &);
    void SetupGoal(CombatPathingRequest *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyLocation");
        return uiclassType;
    }

    BSFastNavmeshTriLocation Goal;   // 0x8
};   // 0x28
