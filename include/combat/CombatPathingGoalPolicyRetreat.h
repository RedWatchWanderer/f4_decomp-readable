// CombatPathingGoalPolicyRetreat: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "NiPoint3.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyRetreat(const NiPoint3 &, float);
    CombatPathingGoalPolicyRetreat() : Location(NiPoint3::ZERO), fMinDistance(0.0f) {}
    bool IsGoal(const CombatNavmeshSearchNode &);
    float GetHeuristic(const CombatNavmeshSearchNode &);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyRetreat");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    NiPoint3 Location;   // 0x8
    float fMinDistance;   // 0x14
};   // 0x18
