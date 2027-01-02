// CombatPathingGoalPolicyInvestigateLocation: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingGoalPolicyFindCover.h"
#include "combat/CombatPathingGoalPolicyLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatCoverSearch;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    CombatPathingGoalPolicyInvestigateLocation(CombatCoverSearch *, float);
    CombatPathingGoalPolicyInvestigateLocation() {}
    void SetData(CombatCoverSearch *, float);
    void Setup(CombatNavmeshSearch *);
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const;
    float GetHeuristic(const CombatNavmeshSearchNode &) const;
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyInvestigateLocation");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
    {
        CombatPathingGoalPolicyFindCover::SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->SaveData(&fLOSDistance, sizeof(fLOSDistance), 0);
    }
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadData(&fLOSDistance, sizeof(fLOSDistance));
    }

    CombatPathingGoalPolicyLocation GoalLocation;   // 0x10
    float fLOSDistance;   // 0x38
};   // 0x40
