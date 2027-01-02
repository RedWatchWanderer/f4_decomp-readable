// CombatPathingGoalPolicyFindTargetLocation: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyStandard.h"
#include "combat/CombatTargetLocationSearch.h"
#include "NiPointer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard
{
public:
    CombatPathingGoalPolicyFindTargetLocation(CombatTargetLocationSearch *);
    CombatPathingGoalPolicyFindTargetLocation() {}
    void Setup(CombatNavmeshSearch *);
    bool IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindTargetLocation");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;   // 0x28
};   // 0x30
