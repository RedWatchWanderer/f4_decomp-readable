// CombatCoverSearch.inl: members of CombatCoverSearch and its goal policy that only the search for cover itself has inline
// src: PC_PDB_2019 (names and parameters)
#pragma once
#include "BSLimits.h"
#include "combat/CombatCoverLocation.h"
#include "combat/CombatCoverSearch.h"
#include "combat/CombatCoverSearchResult.h"
#include "combat/CombatPathingPolicies.inl"

inline void CombatCoverSearchResult::ClearResult() { spCoverLocation = nullptr; }

inline const CombatCoverSearchData& CombatCoverSearch::QSearchData() const { return SearchData; }
inline void CombatCoverSearch::StartedSearch()
{
    if (pCoverSearchResult)
        pCoverSearchResult->ClearResult();
}

inline float CombatPathingGoalPolicyFindCover::GetHeuristic(const CombatNavmeshSearchNode& arNode) const
{
    const CombatCoverSearchData& rsearchData = spCoverSearch->QSearchData();
    return rsearchData.OptimalRange.CalculateDistanceFromRangeSquared(CombatUtilities::CalculateDistanceSquared(arNode.Location, rsearchData.ThreatLocation));
}
