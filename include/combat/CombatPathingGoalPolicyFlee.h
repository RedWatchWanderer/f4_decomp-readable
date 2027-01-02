// CombatPathingGoalPolicyFlee: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyRetreat.h"

class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
public:
    CombatPathingGoalPolicyFlee(const NiPoint3 &, float);
    CombatPathingGoalPolicyFlee() {}
    bool IsGoal(const CombatNavmeshSearchNode &);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFlee");
        return uiclassType;
    }
};   // 0x18
