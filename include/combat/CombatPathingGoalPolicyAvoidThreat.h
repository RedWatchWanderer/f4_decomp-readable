// CombatPathingGoalPolicyAvoidThreat: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class Actor;
class CombatNavmeshSearchNode;

class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyAvoidThreat(Actor *, float);
    CombatPathingGoalPolicyAvoidThreat() {}
    bool IsGoal(const CombatNavmeshSearchNode &);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadData(&fCurrentThreatScore, sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadData(&fActorHealth, sizeof(fActorHealth));
    }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyAvoidThreat");
        return uiclassType;
    }

    float fCurrentThreatScore;   // 0x8
    float fActorHealth;   // 0xc
};   // 0x10
