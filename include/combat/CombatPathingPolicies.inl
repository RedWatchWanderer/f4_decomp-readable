// CombatPathingPolicies.inl: members of the goal and search policies that the combat searches have inline
// src: PC_PDB_2019 (names and parameters)
#pragma once
#include "NiMathConstants.h"
#include "Setting.h"
#include "AStarSearch.h"
#include "BSLimits.h"
#include "types/BSPathingSolution.h"
#include "types/BSPathingStart.h"
#include "combat/CombatPathingSolution.h"
#include "combat/CombatChargingSearchData.h"
#include "combat/CombatCoverSearch.h"
#include "combat/CombatFlankingSearchData.h"
#include "combat/CombatNavmeshSearch.h"
#include "combat/CombatNavmeshSearchNode.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatPathingGoalPolicyCharge.h"
#include "combat/CombatPathingGoalPolicyCovered.h"
#include "combat/CombatPathingGoalPolicyDistract.h"
#include "combat/CombatPathingGoalPolicyFindAttackLocation.h"
#include "combat/CombatPathingGoalPolicyFindCover.h"
#include "combat/CombatPathingGoalPolicyFindFlankCover.h"
#include "combat/CombatPathingGoalPolicyFindTargetLocation.h"
#include "combat/CombatPathingGoalPolicyFindValidLocation.h"
#include "combat/CombatPathingGoalPolicyFlank.h"
#include "combat/CombatPathingGoalPolicyFlankDistant.h"
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingGoalPolicyInvestigateLocation.h"
#include "combat/CombatPathingGoalPolicyLocation.h"
#include "combat/CombatPathingGoalPolicyMultiGoal.h"
#include "combat/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "combat/CombatPathingGoalPolicySearch.h"
#include "combat/CombatPathingGoalPolicySearchWander.h"
#include "combat/CombatPathingGoalPolicyWithdraw.h"
#include "combat/CombatPathingRequest.h"
#include "combat/CombatPathingSearchPolicyCharge.h"
#include "combat/CombatPathingSearchPolicyCovered.h"
#include "combat/CombatPathingSearchPolicyDistract.h"
#include "combat/CombatPathingSearchPolicyFlank.h"
#include "combat/CombatRange.h"
#include "combat/CombatTargetLocationSearch.h"
#include "types/CombatUtilities.h"

extern SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangeMult;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty;
extern SettingT<GameSettingCollection> fCombatSearchLocationLOSGoalHeuristic;

inline float CombatUtilities::CalculateDistanceSquared(const NiPoint3& arLocation1, const NiPoint3& arLocation2) { return (arLocation1 - arLocation2).SqrLength(); }

inline float CombatRange::CalculateDistanceFromRangeSquared(float afDistanceSquared) const
{
    if (afDistanceSquared < fMinRange * fMinRange)
        return fMinRange - BSSqrt(afDistanceSquared);
    if (afDistanceSquared > fMaxRange * fMaxRange)
        return BSSqrt(afDistanceSquared) - fMaxRange;
    return 0.0f;
}

inline bool CombatCoverSearch::GetCoverLocation(NiPoint3& arCoverLocation)
{
    arCoverLocation = CoverLocation;
    return eResult == COVER_RESULT_SELECTED;
}

inline const NiPoint3& CombatChargingSearchData::QChosenLocation() const { return ChosenLocation; }
inline void CombatChargingSearchData::SetDirection(unsigned int auiDirection) { uiDirection = auiDirection; }
inline unsigned int CombatChargingSearchData::QDirection() const { return uiDirection; }
inline const NiPoint3& CombatFlankingSearchData::QChosenLocation() const { return ChosenLocation; }
inline void CombatFlankingSearchData::SetDirection(unsigned int auiDirection) { uiDirection = auiDirection; }
inline unsigned int CombatFlankingSearchData::QDirection() const { return uiDirection; }

inline CombatTargetLocationSearch::STATE CombatTargetLocationSearch::QState() const { return eState; }

// a goal that is one location
inline const BSFastNavmeshTriLocation& CombatPathingGoalPolicyLocation::QGoal() const { return Goal; }
inline bool CombatPathingGoalPolicyLocation::IsGoal(const CombatNavmeshSearchNode& arNode) const { return arNode.BSFastNavmeshTriHandle::operator==(Goal); }   // the triangle decides, not the place on it
inline float CombatPathingGoalPolicyLocation::GetHeuristic(const CombatNavmeshSearchNode& arNode) const { return (arNode.Location - Goal.Location).Length(); }
inline bool CombatPathingGoalPolicyLocation::GetGoalLocation(NiPoint3& arLocation) const
{
    arLocation = Goal.Location;
    return true;
}

inline CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyCharge::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    RESULT eresult = NONE;
    if (spTargetLocationSearch)
    {
        if (spTargetLocationSearch->QState() == CombatTargetLocationSearch::SUCCESS)
            eresult = GOAL;
    }
    else
        eresult = static_cast<RESULT>(CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode));
    if (eresult == GOAL)
        spSearchData->SetDirection(pSearch->QCurrentNode().QKey() & 0xf);
    return eresult;
}
inline bool CombatPathingGoalPolicyCharge::GetGoalLocation(NiPoint3& arGoalLocation)
{
    if (spTargetLocationSearch && spSearchData->QChosenLocation() != NiPoint3::ZERO)
    {
        arGoalLocation = spSearchData->QChosenLocation();
        return true;
    }
    return CombatPathingGoalPolicyFindTargetLocation::GetGoalLocation(arGoalLocation);
}

inline CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFlank::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    RESULT eresult = NONE;
    if (spTargetLocationSearch)
    {
        if (spTargetLocationSearch->QState() == CombatTargetLocationSearch::SUCCESS)
            eresult = GOAL;
    }
    else
        eresult = static_cast<RESULT>(CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode));
    if (eresult == GOAL)
        spSearchData->SetDirection(pSearch->QCurrentNode().QKey() & 0xf);
    return eresult;
}
inline bool CombatPathingGoalPolicyFlank::GetGoalLocation(NiPoint3& arGoalLocation)
{
    if (spTargetLocationSearch && spSearchData->QChosenLocation() != NiPoint3::ZERO)
    {
        arGoalLocation = spSearchData->QChosenLocation();
        return true;
    }
    return CombatPathingGoalPolicyFindTargetLocation::GetGoalLocation(arGoalLocation);
}

inline CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyDistract::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    RESULT eresult = spSearchData->QChosenLocation() == arNode.Location ? GOAL : NONE;
    if (eresult == GOAL)
        spSearchData->SetDirection(pSearch->QCurrentNode().QKey() & 0xf);
    return eresult;
}
inline bool CombatPathingGoalPolicyDistract::GetGoalLocation(NiPoint3& arGoalLocation) const
{
    arGoalLocation = spSearchData->QChosenLocation();
    return true;
}

// the distance from the range in which the attack is best
inline float CombatPathingGoalPolicyFindAttackLocation::GetHeuristic(const CombatNavmeshSearchNode& arNode) const
{
    return OptimalRange.CalculateDistanceFromRangeSquared(CombatUtilities::CalculateDistanceSquared(arNode.Location, Goal.Location));
}
inline float CombatPathingGoalPolicyFindAttackLocation::GetGoalHeuristic(const CombatNavmeshSearchNode&) const
{
    float fheuristic = pSearch->QCurrentNode().QHeuristic();
    if (fheuristic > 0.0f)
        return fheuristic * fCombatFindAttackLocationGoalHeuristicOutsideRangeMult.Float() + fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty.Float();
    return 0.0f;
}
inline bool CombatPathingGoalPolicyFindAttackLocation::GetGoalLocation(NiPoint3& arGoalLocation)
{
    arGoalLocation = GoalLocation;
    return true;
}

inline bool CombatPathingGoalPolicyFindCover::GetGoalLocation(NiPoint3& arGoalLocation) const { return spCoverSearch->GetCoverLocation(arGoalLocation); }
inline void CombatPathingGoalPolicyFindCover::StartSearch(CombatNavmeshSearch*) { spCoverSearch->StartedSearch(); }
inline void CombatPathingGoalPolicyFindCover::FinishSearch(CombatNavmeshSearch*) { spCoverSearch->FinishedSearch(); }

inline CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFindFlankCover::IsGoal(const CombatNavmeshSearchNode& arNode) const
{
    return arNode.QGoalIndex() == CHECK_EDGE || CheckAngle(arNode.Location) ? CombatPathingGoalPolicyFindCover::IsGoal(arNode) : NONE;
}

inline float CombatPathingGoalPolicyInvestigateLocation::GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const
{
    return arNode.QUserData() == 0xffff ? fCombatSearchLocationLOSGoalHeuristic.Float() : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
}

inline bool CombatPathingGoalPolicyFindValidLocation::GetGoalLocation(NiPoint3& arLocation) const
{
    arLocation = GoalLocation;
    return true;
}
inline bool CombatPathingGoalPolicyReturnToCombatArea::GetGoalLocation(NiPoint3& arLocation)
{
    arLocation = GoalLocation;
    return true;
}

inline float CombatPathingGoalPolicySearch::GetHeuristic(const CombatNavmeshSearchNode& arNode)
{
    return SearchLocation != NiPoint3::ZERO ? (arNode.Location - SearchLocation).Length() : 0.0f;
}
inline bool CombatPathingGoalPolicySearch::GetGoalLocation(NiPoint3& arLocation)
{
    arLocation = GoalLocation;
    return true;
}
inline float CombatPathingGoalPolicySearchWander::GetHeuristic(const CombatNavmeshSearchNode& arNode) { return (arNode.Location - WanderLocation).Length(); }

// the key of a node is its place and the direction around the target (0 to 15)
inline unsigned int CombatPathingSearchPolicyCharge::GetNodeKey(const CombatNavmeshSearchNode& arNode)
{
    unsigned int uidirection = QSearch().QSearchStarted() ? QSearch().QCurrentNode().QKey() & 0xf : spSearchData->QDirection();
    return (static_cast<int>(arNode.Location.x) & 0x3fff) << 18 | (static_cast<int>(arNode.Location.y) & 0x3fff) << 4 | uidirection;
}
inline unsigned int CombatPathingSearchPolicyFlank::GetNodeKey(const CombatNavmeshSearchNode& arNode)
{
    unsigned int uidirection;
    if (QSearch().QSearchStarted())
    {
        const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& rnode = QSearch().QCurrentNode();
        if (rnode.QParentNode() && static_cast<const BSFastNavmeshTriHandle&>(rnode.QParentLink()) == BSFastNavmeshTriHandle(nullptr, 0xffff))
            uidirection = 15;
        else
            uidirection = rnode.QKey() & 0xf;
    }
    else
        uidirection = spSearchData->QDirection();
    return (static_cast<int>(arNode.Location.x) & 0x3fff) << 18 | (static_cast<int>(arNode.Location.y) & 0x3fff) << 4 | uidirection;
}

inline const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& CombatPathBuilder::QPath() const { return spSolution; }
inline const BSPathingGoal& BSPathingRequest::QGoal() const { return Goal; }
// before a search: the policy gets its search and takes the goal from the request
inline void CombatPathingGoalPolicyFindCover::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingGoalPolicy::Setup(apSearch);
    spCoverSearch->SetRequest(QRequest());
}
inline void CombatPathingGoalPolicyInvestigateLocation::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingGoalPolicyFindCover::Setup(apSearch);
    GoalLocation.CombatPathingGoalPolicy::Setup(apSearch);
    GoalLocation.SetupGoal(QRequest());
}
inline void CombatPathingGoalPolicyDistract::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingGoalPolicy::Setup(apSearch);
    SetupGoal(QRequest());
}
inline void CombatPathingGoalPolicyReturnToCombatArea::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingGoalPolicy::Setup(apSearch);
    SetupGoal(QRequest());
    pSearch->QBuilder().QPath()->bRequestGoalUnused = true;
}
inline void CombatPathingGoalPolicyWithdraw::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingGoalPolicy::Setup(apSearch);
    const CombatPathingRequest* prequest = QRequest();
    StartLocation = prequest->QStart().Location.GetLocation();
    GoalLocation = prequest->QGoal().Location.GetLocation();
    pSearch->QBuilder().QPath()->bRequestGoalUnused = true;
}
inline void CombatPathingGoalPolicyFlankDistant::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingGoalPolicy::Setup(apSearch);
    const CombatPathingRequest* prequest = QRequest();
    StartLocation = prequest->QStart().Location.GetLocation();
    GoalLocation = prequest->QGoal().Location.GetLocation();
    pSearch->QBuilder().QPath()->bRequestGoalUnused = true;
}
inline void CombatPathingGoalPolicyMultiGoal::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingGoalPolicy::Setup(apSearch);
    if (!apSearch->QRequest()->QFlag(CombatPathingRequest::BUILT))
        Goal = BSFastNavmeshTriLocation(BSFastNavmeshTriHandle(nullptr, 0xffff), apSearch->QRequest()->QStart().Location.GetLocation());
}

inline bool CombatPathingGoalPolicyFollow::GetGoalLocation(NiPoint3& arGoalLocation) const
{
    arGoalLocation = GoalLocationArray[uiCurrentGoalIndex].third;
    return true;
}

// no goal location of their own
inline bool CombatPathingGoalPolicyWithdraw::GetGoalLocation(NiPoint3&) { return false; }
inline bool CombatPathingGoalPolicyFlankDistant::GetGoalLocation(NiPoint3&) { return false; }
inline void CombatPathingGoalPolicyCovered::FinishSearch(CombatNavmeshSearch*) {}

// after a search: the path may begin in any direction again
inline void CombatPathingSearchPolicyFlank::FinishSearch(CombatNavmeshSearch*)
{
    BSPathingStart& rstart = QRequest()->Start;
    rstart.Location.uiClientData &= 0xfc;
    rstart.Tangent = NI_INFINITY;
}

inline CombatPathingSearchPolicyCovered::CombatPathingSearchPolicyCovered() : Start(NiPoint3::ZERO), fDirection(0.0f) {}
