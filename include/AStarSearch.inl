// AStarSearch.inl: member functions of the A* search that the searches have inline
// src: PC_PDB_2019 (names and parameters)
#pragma once
#include "AStarSearch.h"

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
    apNode->ppPrevNode = ppcurrent;
    apNode->pNextNode = *ppcurrent;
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
