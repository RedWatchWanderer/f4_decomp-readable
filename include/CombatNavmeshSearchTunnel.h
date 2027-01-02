// CombatNavmeshSearchTunnel.h: the search of a combat path for actors that can tunnel: the steps of the search policy, and from a place where the actor can
// dig to every other such place. One definition for all types.
// src: PC_PDB_2019 (the type records: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "CombatNavmeshSearchT.h"

template<class SearchType> class CombatPathingSearchPolicyTunnel : public SearchType
{
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0.0f), bTunneled(false) {}
    void Setup(CombatNavmeshSearch* apSearch);
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);
    float CalculateCost(const CombatNavmeshSearchNode& arStartLocation, const CombatNavmeshSearchNode& arEndLocation, const BSFastNavmeshEdgeHandle& arConnection, float afDistance)
    {
        // the step through a tunnel has no edge
        if (arConnection.usTriangle == 0xffff)
            return fTunnelCost;
        return SearchType::CalculateCost(arStartLocation, arEndLocation, arConnection, afDistance);
    }
    bool QTunneled() const { return bTunneled; }

    float fTunnelCost;
    bool bTunneled;
};

template<class GoalType, class SearchType> class CombatNavmeshSearchTunnel : public CombatNavmeshSearchT<GoalType, CombatPathingSearchPolicyTunnel<SearchType> >
{
public:
    CombatNavmeshSearchTunnel(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
        : CombatNavmeshSearchT<GoalType, CombatPathingSearchPolicyTunnel<SearchType> >(apBuilder, arspRequest)
    {
    }
    virtual CombatNavmeshSearch::STATE Search();
};
