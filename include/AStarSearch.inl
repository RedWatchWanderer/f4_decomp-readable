// AStarSearch.inl: member functions of the A* search that the searches have inline
// src: PC_PDB_2019 (names and parameters)
#pragma once
#include "AStarSearch.h"

namespace BSPathManagerUtils
{
bool QIsTaskletThread();
}

inline bool BSPrecisionTimer::IsSet() const { return iTargetTime != 0; }
inline bool BSPrecisionTimer::Check() const { return GetTimer() - iStartTime > iTargetTime; }

template<class NodeType, class LinkType> void AStarQueue<NodeType, LinkType>::RemoveNode(AStarNode<NodeType, LinkType>* apNode)
{
    if (apNode->ppPrevNode)
        *apNode->ppPrevNode = apNode->pNextNode;
    if (apNode->pNextNode)
        apNode->pNextNode->ppPrevNode = apNode->ppPrevNode;
    apNode->ppPrevNode = nullptr;
    apNode->pNextNode = nullptr;
}

template<class NodeType, class LinkType, int NodeCount> template<class HelperType>
CREATE_ASTARNODE_RESULT AStarSearch<NodeType, LinkType, NodeCount>::GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const HelperType& arHelper, NodeT*& arpRetNode)
{
    if (AStarNodeMap.GetAt(aiKey, arpRetNode))
    {
        if (afCost >= arpRetNode->QCost())
            return ASTAR_OLD_COST_IS_BETTER;
        SearchQueue.RemoveNode(arpRetNode);
        arpRetNode->SetCost(afCost);
        return ASTAR_MUST_SET_LINKDATA;
    }
    arpRetNode = arHelper.Create();
    arpRetNode->iKey = aiKey;
    arpRetNode->SetCost(afCost);
    AStarNodeMap.SetAt(aiKey, arpRetNode);
    return ASTAR_CREATED_NEW_NODE;
}

template<class NodeType, class LinkType> unsigned int AStarQueue<NodeType, LinkType>::GetBucketForNode(AStarNode<NodeType, LinkType>* apNode)
{
    float ffitness = apNode->QFitness();
    return ffitness >= fMaxFitness ? 19 : static_cast<unsigned int>(19.0f * ffitness / fMaxFitness);
}

// A bucket is a list that is sorted by fitness.
template<class NodeType, class LinkType> void AStarQueue<NodeType, LinkType>::AddNode(AStarNode<NodeType, LinkType>* apNode)
{
    unsigned int ibucket = GetBucketForNode(apNode);
    AStarNode<NodeType, LinkType>*& bucket = Buckets[ibucket];
    AStarNode<NodeType, LinkType>** ppcurrent = &bucket;
    while (*ppcurrent && (*ppcurrent)->QFitness() < apNode->QFitness())
        ppcurrent = &(*ppcurrent)->pNextNode;
    if (*ppcurrent)
        (*ppcurrent)->ppPrevNode = &apNode->pNextNode;
    apNode->pNextNode = *ppcurrent;
    apNode->ppPrevNode = ppcurrent;
    *ppcurrent = apNode;
}

template<class NodeType, class LinkType, int NodeCount>
AStarNode<NodeType, LinkType>* AStarSearch<NodeType, LinkType, NodeCount>::AddNode(unsigned __int64 aiKey, const NodeType& arNodeData, float afCost, float afHeuristic)
{
    NodeT* pastarNode = nullptr;
    switch (GetOrCreateAStarNode(aiKey, afCost, arNodeData, pastarNode))
    {
    case ASTAR_CREATED_NEW_NODE:
        pastarNode->SetHeuristic(afHeuristic);
        SearchQueue.AddNode(pastarNode);
        break;
    case ASTAR_MUST_SET_LINKDATA:
        break;
    default:
        pastarNode = nullptr;
        break;
    }
    return pastarNode;
}

template<class NodeType, class LinkType, int NodeCount>
AStarNode<NodeType, LinkType>* AStarSearch<NodeType, LinkType, NodeCount>::AddGoalNode(const NodeType& arNodeData, float afCost, float afHeuristic)
{
    NodeT* pastarNode = NodeHeap.AllocateNode(arNodeData);
    pastarNode->SetCost(afCost);
    pastarNode->SetHeuristic(afHeuristic);
    SearchQueue.AddNode(pastarNode);
    return pastarNode;
}

template<class NodeType, class LinkType, int NodeCount>
AStarNode<NodeType, LinkType>* AStarSearch<NodeType, LinkType, NodeCount>::AddStartNode(unsigned __int64 aiKey, const NodeType& arNodeData, float afHeuristic)
{
    return AddStartNode(aiKey, arNodeData, 0.0f, afHeuristic);
}

template<class NodeType, class LinkType, int NodeCount>
void AStarSearch<NodeType, LinkType, NodeCount>::BuildPathStart()
{
    if (!QSearchStarted())
    {
        pLastSearchedNode = SearchQueue.PopFront();
        pBestNodeSoFar = pLastSearchedNode;
    }
}

// one node of the queue; returns whether it is a goal
template<class NodeType, class LinkType, int NodeCount>
bool AStarSearch<NodeType, LinkType, NodeCount>::BuildPathStep()
{
    if (IsGoalNode(pLastSearchedNode))
    {
        pBestNodeSoFar = pLastSearchedNode;
        pLastSearchedNode = nullptr;
        return true;
    }

    ConnectedNodes.Clear(false);
    GetNodeConnections(pLastSearchedNode, ConnectedNodes);
    for (unsigned int i = 0; i < ConnectedNodes.size; ++i)
    {
        AStarNode<NodeType, LinkType>* pconnectedNode = ConnectedNodes[i];
        float fcost = pconnectedNode->QCost();
        float fheuristic = pconnectedNode->QHeuristic();
        SearchQueue.RemoveNode(pconnectedNode);
        if (fcost < pLastSearchedNode->QCost())
            pconnectedNode->SetCost(pLastSearchedNode->QCost());
        if (pLastSearchedNode->QParentNode() == pconnectedNode)
        {
            pLastSearchedNode = nullptr;    // the nodes would form a ring
            break;
        }
        pconnectedNode->SetParentNode(pLastSearchedNode);
        SearchQueue.AddNode(pconnectedNode);
        if (fheuristic < pBestNodeSoFar->QHeuristic())
            pBestNodeSoFar = pconnectedNode;
    }
    pLastSearchedNode = SearchQueue.PopFront();
    return false;
}

template<class NodeType, class LinkType, int NodeCount>
bool AStarSearch<NodeType, LinkType, NodeCount>::CheckSearchTimer() const
{
    return SearchTimer.IsSet() && SearchTimer.Check();
}

template<class NodeType, class LinkType, int NodeCount>
AStarNode<NodeType, LinkType>* AStarSearch<NodeType, LinkType, NodeCount>::BuildNodePath()
{
    BuildPathStart();
    bool bresult = false;
    while (!bresult && pLastSearchedNode && !CheckSearchTimer())
        bresult = BuildPathStep();
    return bresult ? pBestNodeSoFar : nullptr;
}

template<class NodeType, class LinkType, int NodeCount> template<class Alloc>
bool AStarSearch<NodeType, LinkType, NodeCount>::Search(BSTArray<NodeType, Alloc>& aReturnArray, BSTArray<LinkType, Alloc>& aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    bIsRunningInTasklet = BSPathManagerUtils::QIsTaskletThread();
    bool bretValue;
    AStarNode<NodeType, LinkType>* pbestNode;
    AStarNode<NodeType, LinkType>* psolutionNode = BuildNodePath();
    if (psolutionNode)
    {
        pbestNode = psolutionNode;
        bretValue = true;
    }
    else if (abReturnBestPathIfFailed)
    {
        pbestNode = pBestNodeSoFar;
        bretValue = false;
    }
    else
        return false;

    if (pbestNode && QSearchFinished())
        GetPathToNode(pbestNode, aReturnArray, aReturnLinkArray);
    return bretValue;
}
