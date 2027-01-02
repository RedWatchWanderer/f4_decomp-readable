// CombatTargetLocationSearch.inl: members of CombatTargetLocationSearch and its goal policy that only the search for the target has inline
// src: PC_PDB_2019 (names and parameters)
#pragma once
#include "combat/CombatPathingPolicies.inl"

inline void CombatTargetLocationSearch::GetGoalLocation(NiPoint3& arGoalLocation) const { arGoalLocation = GoalLocationArray[uiGoalLocationIndex].Location; }

// the location of the target, or the locations around it if there is a search for them
inline bool CombatPathingGoalPolicyFindTargetLocation::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    if (spTargetLocationSearch)
        return spTargetLocationSearch->FindGoal(arNode, pSearch);
    return CombatPathingGoalPolicyLocation::IsGoal(arNode);
}
inline bool CombatPathingGoalPolicyFindTargetLocation::GetGoalLocation(NiPoint3& arGoalLocation)
{
    if (spTargetLocationSearch)
        spTargetLocationSearch->GetGoalLocation(arGoalLocation);
    else
        arGoalLocation = QGoal().Location;
    return true;
}
