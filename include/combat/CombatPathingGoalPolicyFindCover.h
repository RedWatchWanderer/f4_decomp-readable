// CombatPathingGoalPolicyFindCover: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "combat/CombatCoverSearch.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "NiPointer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathBuilder;
class NiPoint3;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    enum GOAL_INDEX
    {
        CHECK_COVER,
        CHECK_EDGE,
        CHECK_LOCATION,
    };

    CombatPathingGoalPolicyFindCover(CombatCoverSearch *);
    CombatPathingGoalPolicyFindCover() {}
    void SetCoverSearch(CombatCoverSearch *);
    void Setup(CombatNavmeshSearch *);
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const;
    float GetHeuristic(const CombatNavmeshSearchNode &) const;
    bool GetGoalLocation(NiPoint3 &) const;
    void StartSearch(CombatNavmeshSearch *);
    void FinishSearch(CombatNavmeshSearch *);
    void FinishPath(CombatPathBuilder *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindCover");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    NiPointer<CombatCoverSearch> spCoverSearch;   // 0x8
};   // 0x10
