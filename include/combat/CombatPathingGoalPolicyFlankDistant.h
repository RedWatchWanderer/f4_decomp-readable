// CombatPathingGoalPolicyFlankDistant: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "NiPoint3.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyFlankDistant(float);
    CombatPathingGoalPolicyFlankDistant() {}
    bool IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadData(&StartLocation, sizeof(StartLocation));
        apLoadGameBuffer->LoadData(&GoalLocation, sizeof(GoalLocation));
        apLoadGameBuffer->LoadData(&fFlankDistance, sizeof(fFlankDistance));
    }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFlankDistant");
        return uiclassType;
    }

    NiPoint3 StartLocation;   // 0x8
    NiPoint3 GoalLocation;   // 0x14
    float fFlankDistance;   // 0x20
};   // 0x28
