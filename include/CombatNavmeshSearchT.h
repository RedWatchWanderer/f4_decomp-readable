// CombatNavmeshSearchT.h: CombatNavmeshSearchT<GoalType, SearchType>, the search of a combat path: GoalType knows where the path may end, SearchType
// what a step costs and which steps there are. One definition for all its types; the member functions are in CombatNavmeshSearchT.inl.
// src: PC_PDB_2019 (the type records: bases, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatNavmeshSearch.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingSearchPolicy.h"

template<class GoalType, class SearchType> class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalType, public SearchType
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual NodeT* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodeArray);
    virtual NodeT* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, NodeT* apParentNode, float afCostMult);
    virtual NodeT* AddGoalNode(NodeT& arNode, const NiPoint3& arLocation, unsigned short ausUserData);
    virtual STATE Search();
    GoalType& QGoalPolicy() { return *this; }
    SearchType& QSearchPolicy() { return *this; }
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiType);
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiType);
    NodeT& QCurrentNode() const { return CombatNavmeshSearch::QCurrentNode(); }

protected:
    bool StartSearch();
    void FinishSearch();
    NodeT* CreateNode(const NodeT* apParentNode, const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink);
    virtual bool GetNodeConnections(const NodeT* apNode, BSTSmallArray<NodeT*, 3>& arNodes);
    virtual bool IsGoalNode(const NodeT* apNode);
};
