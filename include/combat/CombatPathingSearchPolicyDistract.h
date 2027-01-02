// CombatPathingSearchPolicyDistract: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingSearchPolicyFlank.h"
#include "shared/BSTTuple.h"

struct BSFastNavmeshEdgeHandle;
class CombatFlankingSearchData;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
template<class Node, class Edge> class AStarNode;
template<class T0> class BSScrapArray;

class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank
{
public:
    CombatPathingSearchPolicyDistract(CombatFlankingSearchData *);
    CombatPathingSearchPolicyDistract() {}
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>> &);
    void Setup(CombatNavmeshSearch *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyDistract");
        return uiclassType;
    }
};   // 0x58
