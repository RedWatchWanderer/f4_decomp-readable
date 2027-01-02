// CombatNavmeshSearchT.inl: the member functions of CombatNavmeshSearchT
// src: PC_PDB_2019 (names and parameters; in the original they are in CombatPathBuilder.inl)
#pragma once
#include "NiMathConstants.h"
#include "CombatNavmeshSearchT.h"
#include "AStarSearch.inl"
#include "combat/CombatPathingPolicies.inl"
#include "BSLimits.h"
#include "BSNavmesh.inl"
#include "BSScrapArray.inl"
#include "BSTArray.inl"
#include "BSTArrayFind.h"
#include "Setting.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatPathingSearchArea.h"

extern SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost;
extern SettingT<GameSettingCollection> fCombatPathingLocationCenterOffsetMult;
extern SettingT<GameSettingCollection> fCombatPathingPreferredAreaCostMult;

inline const NiPoint3& BSPathingLocation::GetLocation() const { return Location; }
inline bool BSPathingSearchParameters::QFlag(int aiFlag) const { return (uiFlags & aiFlag) != 0; }
inline bool CombatPathingRequest::CheckLocation(const NiPoint3& arLocation) const { return !spSearchArea || spSearchArea->CheckLocation(arLocation, GetActorRadius()); }
inline bool CombatPathingRequest::CheckLocationPreferred(const NiPoint3& arLocation) const { return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, GetActorRadius()); }
inline bool CombatPathingRequest::CheckGoalLocation(const NiPoint3& arLocation, float afGoalRadius) const { return CheckLocation(arLocation) && !CheckLocationBlocked(arLocation, afGoalRadius); }

inline CombatNavmeshSearchNode CombatNavmeshSearch::CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
{
    return CombatNavmeshSearchNode::CreateNode(arSearchNode, afDistance, ausUserData, aucGoalIndex, aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
}

inline CombatPathingRequest* CombatPathingGoalPolicy::QRequest() const { return pSearch->QRequest().GetPtr(); }
inline CombatPathBuilder& CombatPathingSearchPolicy::QBuilder() const { return QSearch().QBuilder(); }
inline CombatPathingRequest* CombatPathingSearchPolicy::QRequest() const { return QSearch().QRequest().GetPtr(); }
inline unsigned int CombatPathingSearchPolicy::GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return BSNavmesh::GetKey(arNode); }

template<class GoalType, class SearchType>
CombatNavmeshSearchT<GoalType, SearchType>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->SetupSearch(this))
        eState = CombatNavmeshSearch::FAILED;
    GoalType::Setup(this);
    SearchType::Setup(this);
}

template<class GoalType, class SearchType>
CombatNavmeshSearch::NodeT* CombatNavmeshSearchT<GoalType, SearchType>::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, 0);
    unsigned int uikey = SearchType::GetNodeKey(node);
    return AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddStartNode(uikey, node, afCost, GoalType::GetHeuristic(node));
}

template<class GoalType, class SearchType>
void CombatNavmeshSearchT<GoalType, SearchType>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodeArray)
{
    for (const BSFastNavmeshTriLocation& rstartNode : arStartNodeArray)
        AddStartNode(rstartNode, 0.0f);
}

template<class GoalType, class SearchType>
CombatNavmeshSearch::NodeT* CombatNavmeshSearchT<GoalType, SearchType>::AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, NodeT* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->QNodeData();
    float fcost = SearchType::CalculateCost(parentNode, arNode, arLink, (parentNode.Location - arNode.Location).Length());
    BSClamp(fcost, 0.0f, fCombatPathingAddNodeMaxCost.Float());
    fcost *= afCostMult;
    fcost += apParentNode->QCost();
    unsigned int uikey = SearchType::GetNodeKey(arNode);
    NodeT* pnode = AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uikey, arNode, fcost, GoalType::GetHeuristic(arNode));
    if (pnode)
    {
        pnode->SetParentNode(apParentNode);
        pnode->SetParentLink(arLink);
    }
    return pnode;
}

template<class GoalType, class SearchType>
CombatNavmeshSearch::NodeT* CombatNavmeshSearchT<GoalType, SearchType>::AddGoalNode(NodeT& arNode, const NiPoint3& arLocation, unsigned short ausUserData)
{
    NodeT* pgoalNode = nullptr;
    CombatNavmeshSearchNode goalNode = CreateSearchNode(arNode.QNodeData(), arNode.QNodeData().QDistance(), ausUserData, arNode.QNodeData().QGoalIndex(), arNode.QNodeData().QFlags() | CombatNavmeshSearchNode::PROCESSED | CombatNavmeshSearchNode::GOAL);
    goalNode.Location = arLocation;
    float fgoalHeuristic = arNode.QNodeData().QFlag(CombatNavmeshSearchNode::PREFERRED) ? fCombatPathingPreferredAreaCostMult.Float() : 1.0f;
    fgoalHeuristic *= GoalType::GetGoalHeuristic(goalNode);
    if (fgoalHeuristic < NI_INFINITY)
    {
        NodeT& previousNode = arNode.QParentNode() ? *arNode.QParentNode() : arNode;
        float fdistance = (goalNode.Location - previousNode.QNodeData().Location).Length();
        float fgoalCost = SearchType::CalculateCost(previousNode.QNodeData(), goalNode, BSFastNavmeshEdgeHandle(), fdistance);
        if (fgoalCost < NI_INFINITY)
        {
            goalNode.SetDistance(previousNode.QNodeData().QDistance() + fdistance);
            goalNode.IncrementGoalIndex();
            pgoalNode = AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddGoalNode(goalNode, previousNode.QCost() + fgoalCost, fgoalHeuristic);
            pgoalNode->SetParentNode(&previousNode);
            pgoalNode->SetParentLink(arNode.QParentLink());
        }
    }
    return pgoalNode;
}

template<class GoalType, class SearchType>
CombatNavmeshSearch::STATE CombatNavmeshSearchT<GoalType, SearchType>::Search()
{
    if (eState != CombatNavmeshSearch::FAILED)
    {
        STATE eresult = CombatNavmeshSearch::FAILED;
        SetupSearch();
        if (StartSearch())
        {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(NodeArray, LinkArray, spRequest->GetAllowIncompletePath()))
                eresult = CombatNavmeshSearch::FINISHED;
            else
            {
                eresult = QSearchFinished() ? CombatNavmeshSearch::FAILED : CombatNavmeshSearch::NONE;
                if (eresult == CombatNavmeshSearch::FAILED && pAlternateGoalNode)
                {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    eresult = CombatNavmeshSearch::FINISHED;
                }
            }
            if (eresult == CombatNavmeshSearch::FINISHED && NodeArray.size != 0)
            {
                if (NodeArray.size == 2 && BSFastNavmeshTriHandle(NodeArray.GetFirst()) == BSFastNavmeshTriHandle(NodeArray.GetLast()))
                    LinkArray.Clear(false);
                NiPoint3 goalLocation;
                if (GoalType::GetGoalLocation(goalLocation))
                {
                    if (NodeArray.size == 1)
                        NodeArray.Add(NodeArray[0]);
                    if (spRequest->CheckGoalLocation(goalLocation, CombatNavmeshSearch::QBuilder().GetGoalRadius()))
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    else
                        eresult = CombatNavmeshSearch::FAILED;
                }
            }
        }
        eState = eresult;
    }
    if (eState != CombatNavmeshSearch::NONE)
        FinishSearch();
    return eState;
}

template<class GoalType, class SearchType>
CombatPathingGoalPolicy* CombatNavmeshSearchT<GoalType, SearchType>::GetGoalPolicy(unsigned int auiType)
{
    return GoalType::GetClassType() == auiType ? &QGoalPolicy() : nullptr;
}

template<class GoalType, class SearchType>
CombatPathingSearchPolicy* CombatNavmeshSearchT<GoalType, SearchType>::GetSearchPolicy(unsigned int auiType)
{
    return SearchType::GetClassType() == auiType ? &QSearchPolicy() : nullptr;
}

template<class GoalType, class SearchType>
bool CombatNavmeshSearchT<GoalType, SearchType>::StartSearch()
{
    bool bresult = QSearchStarted();
    if (!bresult && spRequest->StartSearch(this))
    {
        bresult = true;
        GoalType::StartSearch(this);
        SearchType::StartSearch(this);
    }
    return bresult;
}

template<class GoalType, class SearchType>
void CombatNavmeshSearchT<GoalType, SearchType>::FinishSearch()
{
    if (!spRequest->FinishSearch(this))
        eState = CombatNavmeshSearch::FAILED;
    GoalType::FinishSearch(this);
    SearchType::FinishSearch(this);
}

template<class GoalType, class SearchType>
CombatNavmeshSearch::NodeT* CombatNavmeshSearchT<GoalType, SearchType>::CreateNode(const NodeT* apParentNode, const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink)
{
    NodeT* pnode = nullptr;
    if (apParentNode
        && (spRequest->QSearchRadius() >= NI_INFINITY || (arNode.Location - spRequest->QStart().Location.GetLocation()).SqrLength() <= spRequest->QSearchRadius() * spRequest->QSearchRadius()))
    {
        float fdistance = (arNode.Location - apParentNode->QNodeData().Location).Length();
        float ftotalDistance = fdistance + apParentNode->QNodeData().QDistance();
        if (ftotalDistance <= spRequest->QSearchDistance())
        {
            float fcost = SearchType::CalculateCost(apParentNode->QNodeData(), arNode, arLink, fdistance);
            if (fcost < NI_INFINITY)
            {
                fcost += apParentNode->QCost();
                switch (GetOrCreateAStarNode(SearchType::GetNodeKey(arNode), fcost, pnode))
                {
                case ASTAR_CREATED_NEW_NODE:
                    pnode->SetNodeData(arNode);
                    pnode->QNodeData().SetDistance(ftotalDistance);
                    pnode->SetHeuristic(GoalType::GetHeuristic(arNode));
                    pnode->SetParentLink(arLink);
                    break;
                case ASTAR_MUST_SET_LINKDATA:
                    pnode->SetParentLink(arLink);
                    pnode->QNodeData().Location = arNode.Location;
                    pnode->QNodeData().SetDistance(ftotalDistance);
                    break;
                default:
                    pnode = nullptr;
                    break;
                }
            }
        }
    }
    return pnode;
}

template<class GoalType, class SearchType>
bool CombatNavmeshSearchT<GoalType, SearchType>::GetNodeConnections(const NodeT* apNode, BSTSmallArray<NodeT*, 3>& arNodes)
{
    BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > nodeArray(3);
    if (!QCurrentNode().QNodeData().QFlag(CombatNavmeshSearchNode::PROCESSED) && !SearchType::GetNodeConnections(apNode, nodeArray))
    {
        const BSFastNavmeshTriHandle& parentTriangle = apNode->QParentNode() ? apNode->QParentNode()->QNodeData() : BSFastNavmeshTriHandle(nullptr, 0xffff);
        for (unsigned int i = 0; i < 3; ++i)
        {
            BSFastNavmeshEdgeHandle hedge(apNode->QNodeData(), i);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            if (!BSNavmesh::GetMatchingEdge(hedge, hmatchingEdge))
                continue;
            BSFastNavmeshTriHandle hmatchingTriangle(hmatchingEdge);
            if (parentTriangle == hmatchingTriangle || IsInArray(SearchType::QBuilder().QBadLinkArray(), hedge) || !SearchType::CanCrossEdge(hedge, hmatchingEdge))
                continue;

            // the place on the edge that is nearest to the node, moved towards the middle of the next triangle
            NiPoint3 edgeVertexArray[2];
            static_cast<BSNavmesh*>(hmatchingEdge.pNavMesh)->GetEdgeVertices(hmatchingEdge.usTriangle, hmatchingEdge.iEdgeIndex, &edgeVertexArray[0], &edgeVertexArray[1]);
            NiPoint3 vec = edgeVertexArray[1] - edgeVertexArray[0];
            float fvecSquaredLength = BSMAX(vec.SqrLength(), FPERROR);
            float fdot = BSLimit((apNode->QNodeData().Location - edgeVertexArray[0]).Dot(vec) / fvecSquaredLength, 0.0f, 1.0f);
            NiPoint3 triangleLocation = edgeVertexArray[0] + vec * fdot;
            triangleLocation += (BSNavmesh::GetCenter(hmatchingTriangle) - triangleLocation) * fCombatPathingLocationCenterOffsetMult.Float();
            if (spRequest->CheckLocation(triangleLocation))
                nodeArray.Add(CreateSearchNode(BSFastNavmeshTriLocation(hmatchingTriangle, triangleLocation), 0.0f, 0, 0, 0), hedge);
        }
    }
    for (unsigned int i = 0; i < nodeArray.size; ++i)
    {
        NodeT* pnode = CreateNode(apNode, nodeArray[i].First, nodeArray[i].Second);
        if (pnode)
            arNodes.Add(pnode);
    }
    QCurrentNode().QNodeData().SetFlag(CombatNavmeshSearchNode::PROCESSED, true);
    return true;
}

template<class GoalType, class SearchType>
bool CombatNavmeshSearchT<GoalType, SearchType>::IsGoalNode(const NodeT* apNode)
{
    CombatPathingGoalPolicy::RESULT eresult = static_cast<CombatPathingGoalPolicy::RESULT>(GoalType::IsGoal(apNode->QNodeData()));
    if (eresult == CombatPathingGoalPolicy::WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eresult == CombatPathingGoalPolicy::ALTERNATE_GOAL)
        pAlternateGoalNode = apNode;
    else if (eresult == CombatPathingGoalPolicy::POTENTIAL_GOAL)
    {
        NodeT& goalNode = QCurrentNode();
        float fgoalHeuristic = GoalType::GetGoalHeuristic(goalNode.QNodeData());
        if (fgoalHeuristic < NI_INFINITY)
        {
            goalNode.SetHeuristic(fgoalHeuristic);
            goalNode.QNodeData().IncrementGoalIndex();
            AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(&goalNode);
        }
    }
    return eresult == CombatPathingGoalPolicy::GOAL;
}
