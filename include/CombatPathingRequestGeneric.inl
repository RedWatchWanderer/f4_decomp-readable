// CombatPathingRequestGeneric.inl: the members of CombatPathingRequestGeneric that work with the search and the builder of the path
// src: PC_PDB_2019 (names, parameters and locals)
#pragma once
#include "CombatPathBuilderUtilities.h"
#include "CombatPathingRequestGeneric.h"
#include "combat/CombatNavmeshSearch.h"

template<class GoalType, class SearchType>
bool CombatPathingRequestGeneric<GoalType, SearchType>::SetupSearch(CombatNavmeshSearch* apSearch)
{
    bool bresult = CombatPathingRequest::SetupSearch(apSearch);
    if (bresult)
    {
        GoalType* pgoalPolicy = apSearch->GetGoalPolicy<GoalType>();
        if (pgoalPolicy)
            *pgoalPolicy = GoalData;
        SearchType* psearchPolicy = apSearch->GetSearchPolicy<SearchType>();
        if (psearchPolicy)
            *psearchPolicy = SearchData;
    }
    return bresult;
}

template<class GoalType, class SearchType>
unsigned int CombatPathingRequestGeneric<GoalType, SearchType>::GetBuilderType() const
{
    return CombatPathBuilderUtilities::GetBuilderType(this);
}

template<class GoalType, class SearchType>
CombatPathBuilder* CombatPathingRequestGeneric<GoalType, SearchType>::CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution)
{
    return CombatPathBuilderUtilities::CreateBuilder(this, arspSolution);
}
