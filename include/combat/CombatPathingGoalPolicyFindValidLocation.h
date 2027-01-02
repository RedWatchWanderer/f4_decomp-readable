// CombatPathingGoalPolicyFindValidLocation: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "NiPoint3.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyFindValidLocation(unsigned char aucTraversalFlags = 0) : GoalLocation(NiPoint3::ZERO), ucTraversalFlags(aucTraversalFlags) {}
    bool IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &) const;
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindValidLocation");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadData(&GoalLocation, sizeof(GoalLocation));
        apLoadGameBuffer->LoadData(&ucTraversalFlags, sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;   // 0x8
    unsigned char ucTraversalFlags;   // 0x14
};   // 0x18
