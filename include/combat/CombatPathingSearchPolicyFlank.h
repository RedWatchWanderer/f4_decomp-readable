// CombatPathingSearchPolicyFlank: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTHashMap.h"
#include "combat/CombatFlankingSearchData.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatTargetLocationSearch.h"
#include "NiPointer.h"
#include "shared/BSTTuple.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
template<class Node, class Edge> class AStarNode;
template<class T0> class BSScrapArray;

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyFlank(CombatFlankingSearchData *, CombatTargetLocationSearch *);
    CombatPathingSearchPolicyFlank() {}
    unsigned int GetNodeKey(const CombatNavmeshSearchNode &);
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>> &);
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
    void Setup(CombatNavmeshSearch *);
    void SetupSearchData();
    void FinishSearch(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
    {
        CombatPathingSearchPolicyStandard::SaveGame(apSaveGameBuffer);
        CombatObject::Save(apSaveGameBuffer, spTargetLocationSearch);
        CombatObject::Save(apSaveGameBuffer, spSearchData);
    }
    void LoadGame(BGSLoadGameBuffer *);
    void operator=(const CombatPathingSearchPolicyFlank &);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyFlank");
        return uiclassType;
    }

    NiPointer<CombatFlankingSearchData> spSearchData;   // 0x18
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;   // 0x20
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>> NodeMap;   // 0x28
};   // 0x58
