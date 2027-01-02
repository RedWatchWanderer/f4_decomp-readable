// CombatNavmeshSearchTunnel.inl: the member functions of CombatPathingSearchPolicyTunnel and CombatNavmeshSearchTunnel
// src: PC_PDB_2019 (names and parameters; in the original they are in CombatPathBuilder.inl)
#pragma once
#include "CombatNavmeshSearchTunnel.h"
#include "CombatNavmeshSearchT.inl"
#include "combat/CombatTunnelPathController.h"

template<class SearchType> void CombatPathingSearchPolicyTunnel<SearchType>::Setup(CombatNavmeshSearch* apSearch)
{
    SearchType::Setup(apSearch);
    fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*SearchType::QRequest());
    bTunneled = false;
}

template<class GoalType, class SearchType>
CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<GoalType, SearchType>::Search()
{
    CombatNavmeshSearch::STATE eresult = CombatNavmeshSearchT<GoalType, CombatPathingSearchPolicyTunnel<SearchType> >::Search();
    if (this->QTunneled())
    {
        BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>& nodeArray = this->NodeArray;
        BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>& waypointArray = this->WaypointArray;
        BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>& linkArray = this->LinkArray;
        unsigned int uiindex = Find(linkArray, static_cast<unsigned short>(0xffff), 0, [](const BSFastNavmeshEdgeHandle& arLink, const unsigned short& arTriangle) { return arLink.usTriangle == arTriangle; });
        if (uiindex < static_cast<unsigned int>(-1))
        {
            // the way through the tunnel begins and ends in the middle of a triangle
            NiPoint3 tunnelLocation = BSNavmesh::GetCenter(nodeArray[uiindex]);
            if (uiindex == 0 && nodeArray.GetFirst().Location != tunnelLocation)
            {
                nodeArray.Insert(0, CombatNavmeshSearchNode(nodeArray.GetFirst()));
                linkArray.Insert(0, BSFastNavmeshEdgeHandle(static_cast<BSNavmesh*>(nodeArray.GetFirst().pNavMesh), 0xffff, 0xffff));
                waypointArray.Add(nodeArray.GetFirst());
                uiindex = 1;
            }
            nodeArray[uiindex].Location = tunnelLocation;
            waypointArray.Add(nodeArray[uiindex]);
        }
    }
    return eresult;
}
