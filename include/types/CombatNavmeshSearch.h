// CombatNavmeshSearch: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
class CombatNavmeshSearchNode;
class CombatPathingGoalPolicy;
class CombatPathingSearchPolicy;
class NiPoint3;

class CombatNavmeshSearch
{
public:
    // src: PC_PDB_2019
    enum STATE
    {
        NONE,
        FINISHED,
        FAILED,
    };

    virtual ~CombatNavmeshSearch();
    virtual bool GetNodeConnections(void *, void *);   // const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *; BSTSmallArray<AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *,3> &
    virtual bool IsGoalNode(void *);   // const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *
    virtual void *AddStartNode(const BSFastNavmeshTriLocation &, float);   // returns AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *
    virtual void AddStartNodes(void *);   // const BSScrapArray<BSFastNavmeshTriLocation> &
    virtual void *AddNode(const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, void *, float);   // returns AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *
    virtual void *AddGoalNode(void *, const NiPoint3 &, unsigned short);   // returns AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> *; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> &
    virtual int Search();
    virtual CombatPathingGoalPolicy *GetGoalPolicy(unsigned int);
    virtual CombatPathingSearchPolicy *GetSearchPolicy(unsigned int);
};
