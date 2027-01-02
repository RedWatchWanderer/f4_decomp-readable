// CombatPathUtilities.inl: the templates of CombatPathUtilities that create a combat path for a request and a destination
// src: PC_PDB_2019 (names, parameters and locals)
#pragma once
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "CombatSharedPathT.h"
#include "NewOverloads.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathUtilities.h"
#include "combat/CombatPathingSearchPolicyStandard.h"

template<class RequestType, class DestinationType>
CombatPath* CombatPathUtilities::CreateCombatPath(Actor* apActor, const RequestType& arRequest, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters)
{
    CombatPath* ppath;
    if (CheckUseCoveredPath(apActor, aParameters))
    {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatCoveredPath>, RequestType, DestinationType>(apActor, arRequest, arDestination, aParameters);
        else
            ppath = new CombatPathT<CombatCoveredPath, RequestType, DestinationType>(apActor, arRequest, arDestination, aParameters);
    }
    else
    {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatPath>, RequestType, DestinationType>(apActor, arRequest, arDestination, aParameters);
        else
            ppath = new CombatPathT<CombatPath, RequestType, DestinationType>(apActor, arRequest, arDestination, aParameters);
    }
    ppath->BuildRequest(aParameters);
    return ppath;
}

template<class RequestType, class DestinationType>
CombatPath* CombatPathUtilities::CreateCombatPath(Actor* apActor, const RequestType& arRequest, CombatFlagsT<__int64> aParameters)
{
    CombatPath* ppath;
    if (CheckUseCoveredPath(apActor, aParameters))
    {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatCoveredPath>, RequestType, DestinationType>(apActor, arRequest, aParameters);
        else
            ppath = new CombatPathT<CombatCoveredPath, RequestType, DestinationType>(apActor, arRequest, aParameters);
    }
    else
    {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatPath>, RequestType, DestinationType>(apActor, arRequest, aParameters);
        else
            ppath = new CombatPathT<CombatPath, RequestType, DestinationType>(apActor, arRequest, aParameters);
    }
    ppath->BuildRequest(aParameters);
    return ppath;
}

template<class RequestType, class DestinationType>
CombatPath* CombatPathUtilities::CreateCombatPath(Actor* apActor, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters)
{
    CombatPath* ppath;
    if (CheckUseCoveredPath(apActor, aParameters))
    {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatCoveredPath>, RequestType, DestinationType>(apActor, arDestination, aParameters);
        else
            ppath = new CombatPathT<CombatCoveredPath, RequestType, DestinationType>(apActor, arDestination, aParameters);
    }
    else
    {
        if (CheckUseSharedPath(apActor, aParameters))
            ppath = new CombatPathT<CombatSharedPathT<CombatPath>, RequestType, DestinationType>(apActor, arDestination, aParameters);
        else
            ppath = new CombatPathT<CombatPath, RequestType, DestinationType>(apActor, arDestination, aParameters);
    }
    ppath->BuildRequest(aParameters);
    return ppath;
}

template<class RequestType, class DestinationType>
CombatPath* CombatPathUtilities::CreateCustomPath(Actor* apActor, const RequestType& arRequest, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters)
{
    return CreateCombatPath(apActor, arRequest, arDestination, aParameters);
}

template<class GoalType, class SearchType, class DestinationType>
CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const GoalType& arGoalPolicy, const SearchType& arSearchPolicy, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters)
{
    return CreateCombatPath(apActor, CombatPathRequestGeneric<GoalType, SearchType>(arGoalPolicy, arSearchPolicy), arDestination, aParameters);
}

template<class GoalType, class SearchType>
CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const GoalType& arGoalPolicy, const SearchType& arSearchPolicy, CombatFlagsT<__int64> aParameters)
{
    return CreateGenericPath(apActor, arGoalPolicy, arSearchPolicy, CombatPathDestinationNone(), aParameters);
}

template<class GoalType>
CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const GoalType& arGoalPolicy, CombatFlagsT<__int64> aParameters)
{
    return CreateGenericPath(apActor, arGoalPolicy, CombatPathingSearchPolicyStandard(), aParameters);
}
