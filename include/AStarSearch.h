// AStarSearch.h: the A* search that the path builders of the navmesh are made from: its nodes, their memory, the queue of open nodes and the map from
// the key of a place to its node. One definition for all its types; the larger member functions are in AStarSearch.inl.
// src: PC_PDB_2019 (the type records: bases, members, methods)
#pragma once
#include "enums/CREATE_ASTARNODE_RESULT.h"
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTBTree.h"
#include "BSTObjectArena.h"
#include "BSTSmallArray.h"
#include "shared/BSPrecisionTimer.h"
#include "types/AStarSearchBase.h"

template<class NodeType, class LinkType> class AStarNode
{
public:
    AStarNode() : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}
    AStarNode(const NodeType& arNodeData) : fCost(0.0f), fHeuristic(0.0f), NodeData(arNodeData), iKey(0), pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}
    AStarNode* QParentNode() const { return pParentAStarNode; }
    void SetParentNode(AStarNode* apParentNode) { pParentAStarNode = apParentNode; }
    NodeType& QNodeData() { return NodeData; }
    const NodeType& QNodeData() const { return NodeData; }
    void SetNodeData(const NodeType& arNodeData) { NodeData = arNodeData; }
    LinkType& QParentLink() { return ParentLink; }
    const LinkType& QParentLink() const { return ParentLink; }
    void SetParentLink(const LinkType& arLink) { ParentLink = arLink; }
    float QCost() const { return fCost; }
    void SetCost(float afCost) { fCost = afCost; }
    float QHeuristic() const { return fHeuristic; }
    void SetHeuristic(float afHeuristic) { fHeuristic = afHeuristic; }
    float QFitness() const { return fCost + fHeuristic; }
    unsigned __int64 QKey() const { return iKey; }

    float fCost;
    float fHeuristic;
    NodeType NodeData;
    LinkType ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template<class NodeType, class LinkType, int PageSize> class AStarNodeHeap
{
public:
    AStarNodeHeap() {}
    ~AStarNodeHeap() {}
    AStarNode<NodeType, LinkType>* AllocateNode(const NodeType& arNodeData) { return Arena.Allocate(arNodeData); }
    AStarNode<NodeType, LinkType>* AllocateNode() { return Arena.Allocate(); }

    BSTObjectArena<AStarNode<NodeType, LinkType>, BSTObjectArenaHeapAlloc, PageSize> Arena;
};

template<class NodeType, class LinkType> class AStarQueue
{
public:
    AStarQueue() : fMaxFitness(-1.0f) { memset(Buckets, 0, sizeof(Buckets)); }
    ~AStarQueue() {}
    void SetMaxFitness(float afMaxFitness);
    void AddNode(AStarNode<NodeType, LinkType>* apNode);
    // the node with the least fitness: the first of the first bucket that is not empty
    AStarNode<NodeType, LinkType>* PopFront()
    {
        AStarNode<NodeType, LinkType>* pret = nullptr;
        for (unsigned int i = 0; i < 20; ++i)
        {
            AStarNode<NodeType, LinkType>*& bucket = Buckets[i];
            if (bucket)
            {
                pret = bucket;
                if (bucket->pNextNode)
                {
                    bucket->pNextNode->ppPrevNode = &bucket;
                    bucket = bucket->pNextNode;
                }
                else
                    bucket = nullptr;
                pret->ppPrevNode = nullptr;
                pret->pNextNode = nullptr;
                break;
            }
        }
        return pret;
    }
    void RemoveNode(AStarNode<NodeType, LinkType>* apNode);
    void Clear();
    unsigned int GetBucketForNode(AStarNode<NodeType, LinkType>* apNode);

    float fMaxFitness;
    AStarNode<NodeType, LinkType>* Buckets[20];
};

// how GetOrCreateAStarNode makes a node that is not there yet
template<class NodeType, class LinkType> struct CopyConstructNodeHelper
{
    CopyConstructNodeHelper(AStarNodeHeap<NodeType, LinkType, 512>& arHeap, const NodeType& arNodeData) : rHeap(arHeap), rNodeData(arNodeData) {}
    AStarNode<NodeType, LinkType>* Create() const { return rHeap.AllocateNode(rNodeData); }

    AStarNodeHeap<NodeType, LinkType, 512>& rHeap;
    const NodeType& rNodeData;
};

template<class NodeType, class LinkType> struct DefaultConstructNodeHelper
{
    DefaultConstructNodeHelper(AStarNodeHeap<NodeType, LinkType, 512>& arHeap) : rHeap(arHeap) {}
    AStarNode<NodeType, LinkType>* Create() const { return rHeap.AllocateNode(); }

    AStarNodeHeap<NodeType, LinkType, 512>& rHeap;
};


// NodeCount: how many nodes a node is connected with at most, as a rule
template<class NodeType, class LinkType, int NodeCount> class AStarSearch : public AStarSearchBase
{
public:
    typedef AStarNode<NodeType, LinkType> NodeT;

    struct MapEntry : protected BSTTuple<unsigned __int64, NodeT*>
    {
        MapEntry() {}
        MapEntry(unsigned __int64 aiKey, NodeT* apNode) : BSTTuple<unsigned __int64, NodeT*>(aiKey, apNode) {}
        void Set(unsigned __int64 aiKey, NodeT* apNode) { this->First = aiKey; this->Second = apNode; }
        void SetKey(unsigned __int64 aiKey) { this->First = aiKey; }
        void SetValue(NodeT* apNode) { this->Second = apNode; }
        unsigned __int64 QKey() const { return this->First; }
        NodeT* QValue() const { return this->Second; }
    };

    AStarSearch();
    virtual ~AStarSearch();
    void ClearSearchData();
    NodeT* AddStartNode(unsigned __int64 aiKey, const NodeType& arNodeData, float afCost, float afHeuristic)
    {
        NodeT* pnode = AddNode(aiKey, arNodeData, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pnode;
        return pnode;
    }
    NodeT* AddStartNode(unsigned __int64 aiKey, const NodeType& arNodeData, float afHeuristic);
    void AddNode(NodeT* apNode) { SearchQueue.AddNode(apNode); }
    NodeT* AddNode(unsigned __int64 aiKey, const NodeType& arNodeData, float afCost, float afHeuristic);
    NodeT* AddGoalNode(const NodeType& arNodeData, float afCost, float afHeuristic);
    NodeT* BuildNodePath();
    void BuildPathStart();
    bool BuildPathStep();
    NodeT* QStartNode() { return pStartAStarNode; }
    NodeT* QLastAStarNodeSearched() const { return pLastSearchedNode; }
    void ClearSearchNodes();
    bool QSearchStarted() const { return pLastSearchedNode != nullptr; }
    bool QSearchFinished() const { return pLastSearchedNode == nullptr; }
    template<class Alloc> bool Search(BSTArray<NodeType, Alloc>& arReturnArray, BSTArray<LinkType, Alloc>& arReturnLinkArray, bool abReturnBestPathIfFailed);
    template<class Alloc> void GetPathToNode(const NodeT* apFinalNode, BSTArray<NodeType, Alloc>& arReturnArray, BSTArray<LinkType, Alloc>& arReturnLinkArray);

protected:
    NodeT* GetAStarNode(unsigned __int64 aiKey);
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const NodeType& arNodeData, NodeT*& arpRetNode)
    {
        return GetOrCreateAStarNode(aiKey, afCost, CopyConstructNodeHelper<NodeType, LinkType>(NodeHeap, arNodeData), arpRetNode);
    }
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, NodeT*& arpRetNode)
    {
        return GetOrCreateAStarNode(aiKey, afCost, DefaultConstructNodeHelper<NodeType, LinkType>(NodeHeap), arpRetNode);
    }
    virtual bool GetNodeConnections(const NodeT* apNode, BSTSmallArray<NodeT*, NodeCount>& arNodes) = 0;
    virtual bool IsGoalNode(const NodeT* apNode) = 0;
    void SetSearchTime(float afTime);
    bool CheckSearchTimer() const;

    AStarNodeHeap<NodeType, LinkType, 512> NodeHeap;
    BSTBTree<unsigned __int64, NodeT*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<NodeType, LinkType> SearchQueue;
    NodeT* pBestNodeSoFar;
    NodeT* pLastSearchedNode;
    NodeT* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<NodeT*, NodeCount> ConnectedNodes;
    bool bIsRunningInTasklet;

private:
    template<class HelperType> CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const HelperType& arHelper, NodeT*& arpRetNode);
};
