// CombatPathBuilderT.h: CombatPathBuilderT<BuilderType, GoalType, SearchType>, the builder of a combat path that searches the navmesh
// with the policies of its request. One definition for all its types.
// src: PC_PDB_2019 (the type records: base, members, methods and their parameters)
#pragma once
#include "f4_common.h"
#include "CombatNavmeshSearchT.h"
#include "CombatNavmeshSearchTunnel.h"
#include "NewOverloads.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatPathingRequest.h"

template<class BuilderType, class GoalType, class SearchType> class CombatPathBuilderT : public BuilderType
{
public:
    CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution)
        : BuilderType(arspRequest, arspSolution) {}

    virtual CombatNavmeshSearch* CreateNavmeshSearch()
    {
        CombatNavmeshSearch* psearch = nullptr;
        switch (this->spRequest->QSearchType())
        {
        case CombatPathingRequest::SEARCH_NORMAL:
            psearch = new CombatNavmeshSearchT<GoalType, SearchType>(this, this->spRequest);
            break;
        case CombatPathingRequest::SEARCH_TUNNEL:
        case CombatPathingRequest::SEARCH_TUNNEL_RESTRICTED:
        case CombatPathingRequest::SEARCH_TUNNEL_EXIT:
            psearch = new CombatNavmeshSearchTunnel<GoalType, SearchType>(this, this->spRequest);
            break;
        }
        return psearch;
    }
};
