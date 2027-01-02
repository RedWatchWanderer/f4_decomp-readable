// CombatPathingGoalPolicyCovered: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyFindCover.h"

class CombatNavmeshSearch;

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
public:
    void FinishSearch(CombatNavmeshSearch *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyCovered");
        return uiclassType;
    }
};   // 0x10
