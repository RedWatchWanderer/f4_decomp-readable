// CombatNavmeshSearch.h: the search of a combat path over the navmesh, without what the two policies of a path add (CombatNavmeshSearchT.h)
// src: PC_PDB_2019 (the type record: bases, members, virtual functions)
#pragma once
#include "f4_common.h"
#include "AStarSearch.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer.h"
#include "combat/CombatNavmeshSearchNode.h"
#include "combat/CombatPathingRequest.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSFastNavmeshTriLocation.h"

class BSPathingLocation;
class CombatPathBuilder;
class CombatPathingGoalPolicy;
class CombatPathingSearchPolicy;

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE,
        FINISHED,
        FAILED,
    };

    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();
    virtual NodeT* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodeArray) = 0;
    virtual NodeT* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, NodeT* apParentNode, float afCostMult) = 0;
    virtual NodeT* AddGoalNode(NodeT& arNode, const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    NodeT* GetOrAddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, NodeT* apParentNode, float afCostMult);
    virtual STATE Search() = 0;
    CombatNavmeshSearchNode CreateSearchNode(const BSPathingLocation& arLocation);
    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex, CombatFlagsT<char> aFlags);
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& QRequest() const { return spRequest; }
    CombatPathBuilder& QBuilder() const { return *pBuilder; }
    const BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>& QNodeArray() const { return NodeArray; }
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>& QNodeArray() { return NodeArray; }
    const BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>& QLinkArray() const { return LinkArray; }
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>& QLinkArray() { return LinkArray; }
    const BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>& QWaypointArray() const { return WaypointArray; }
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiType) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiType) = 0;
    template<class GoalType> GoalType* GetGoalPolicy() { return static_cast<GoalType*>(GetGoalPolicy(GoalType::GetClassType())); }
    template<class SearchType> SearchType* GetSearchPolicy() { return static_cast<SearchType*>(GetSearchPolicy(SearchType::GetClassType())); }
    NodeT& QCurrentNode() const { return *pLastSearchedNode; }
    bool QHasAlternateGoal() const { return pAlternateGoalNode != nullptr; }
    STATE QState() const { return eState; }
    void SetState(STATE aeState) { eState = aeState; }

protected:
    NodeT* AddWaypoint(const NodeT* apNode);
    void SetupSearch();

    CombatPathBuilder* pBuilder;   // 0x168
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;   // 0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;   // 0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray;   // 0x1a8
    const NodeT* pAlternateGoalNode;   // 0x1c0
    STATE eState;   // 0x1c8
};   // 0x1d0
