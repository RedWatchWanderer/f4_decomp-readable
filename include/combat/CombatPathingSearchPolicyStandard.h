// CombatPathingSearchPolicyStandard: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingSearchPolicy.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathingRequest;

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard() : pRequest(nullptr), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &) const;
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    bool QLargeActor() const;
    void SetBackwardSearch(bool);
    void Setup(Actor *);
    void Setup(CombatPathingRequest *);
    void Setup(CombatNavmeshSearch *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyStandard");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    CombatPathingRequest *pRequest;   // 0x8
    bool bBackwardSearch;   // 0x10
    bool bLargeActor;   // 0x11
    bool bCanWalk;   // 0x12
    bool bCanSwim;   // 0x13
    bool bCanFloat;   // 0x14
};   // 0x18
