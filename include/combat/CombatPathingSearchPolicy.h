// CombatPathingSearchPolicy: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSCRC32.h"
#include "enums/BSCRC32.h"
#include "shared/BSTTuple.h"

struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathBuilder;
class CombatPathingRequest;
template<class Node, class Edge> class AStarNode;
template<class T0> class BSScrapArray;

class CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicy() : pSearch(nullptr) {}
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &) const;
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    unsigned int GetNodeKey(const CombatNavmeshSearchNode &) const;
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > &) const { return false; }
    CombatNavmeshSearch &QSearch() const { return *pSearch; }
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &QCurrentNode() const;
    CombatPathBuilder &QBuilder() const;
    CombatPathingRequest *QRequest() const;
    void Update(CombatPathingRequest *);
    void Setup(CombatNavmeshSearch *apSearch) { pSearch = apSearch; }
    void StartSearch(CombatNavmeshSearch *) {}
    void FinishSearch(CombatNavmeshSearch *) {}
    void FinishPath(CombatPathBuilder *) {}
protected:
    static unsigned int GenerateClassType(const char *apName)
    {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, apName, BSCRC32::FORCE_CASE_NONE);
        return uicrc;
    }

public:
    CombatNavmeshSearch *pSearch;   // 0x0
};   // 0x8
