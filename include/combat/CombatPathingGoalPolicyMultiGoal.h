// CombatPathingGoalPolicyMultiGoal: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyLocation.h"

class CombatNavmeshSearch;

class CombatPathingGoalPolicyMultiGoal : public CombatPathingGoalPolicyLocation
{
public:
    void Setup(CombatNavmeshSearch *);
};   // 0x28
