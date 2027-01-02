// CombatPathingGoalPolicyFindFlankCover: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingGoalPolicyFindCover.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatCoverSearch;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
public:
    CombatPathingGoalPolicyFindFlankCover(CombatCoverSearch *, float);
    CombatPathingGoalPolicyFindFlankCover() {}
    bool CheckAngle(const NiPoint3 &) const;
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &) const;
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindFlankCover");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
    {
        CombatPathingGoalPolicyFindCover::SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->SaveData(&fThreatHeading, sizeof(fThreatHeading), 0);
    }
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadData(&fThreatHeading, sizeof(fThreatHeading));
    }

    float fThreatHeading;   // 0x10
};   // 0x18
