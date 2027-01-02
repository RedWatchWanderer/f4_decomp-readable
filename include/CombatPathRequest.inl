// CombatPathRequest.inl: the members of CombatPathRequest and CombatPathRequestAdapter that hand a request to the actor or
// to the pathing system. Only the sources that hold these functions include it.
#pragma once
#include "CombatPathRequest.h"
#include "Actor.h"
#include "CombatHandlePtr.h"
#include "combat/BSPathing.h"
#include "types/BSPathingSolution.h"

template<class PathingRequest> bool CombatPathRequest<PathingRequest>::Start(CombatPath* apPath)
{
    CombatHandlePtr<Actor> spactor(apPath->QActor());
    bool bresult = true;
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bresult = false;
    return bresult;
}

template<class PathingRequest> bool CombatPathRequest<PathingRequest>::Build(CombatPath* apPath)
{
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath(new BSPathingSolution());
    bool bresult = BSPathing::QInstance().BuildPath(spRequest, sppath);
    return bresult ? CombatPathManager::QInstance().SetPath(apPath, spRequest, sppath) : false;
}

template<class PathingRequest> bool CombatPathRequestAdapter<PathingRequest>::Start(CombatPath* apPath)
{
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spadaptedRequest(GetAdaptedRequest());
    spRequest->BSPathingRequest::CopyTo(spadaptedRequest.GetPtr());
    CombatHandlePtr<Actor> spactor(apPath->QActor());
    bool bresult = true;
    if (!spactor || !spactor->SetPathfindingGoal(spadaptedRequest))
        bresult = false;
    return bresult;
}

template<class PathingRequest> bool CombatPathRequestAdapter<PathingRequest>::Build(CombatPath* apPath)
{
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spadaptedRequest(GetAdaptedRequest());
    spRequest->BSPathingRequest::CopyTo(spadaptedRequest.GetPtr());
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath(new BSPathingSolution());
    bool bresult = BSPathing::QInstance().BuildPath(spadaptedRequest, sppath);
    return bresult ? CombatPathManager::QInstance().SetPath(apPath, spadaptedRequest, sppath) : false;
}
