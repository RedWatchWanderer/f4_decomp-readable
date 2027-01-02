// CombatPathingSearchPolicyWithdraw: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearchNode;

class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyWithdraw(float);
    CombatPathingSearchPolicyWithdraw() : fGoalDirection(0.0f) {}
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
    void operator=(const CombatPathingSearchPolicyWithdraw &arOther)
    {
        CombatPathingSearchPolicyStandard::operator=(arOther);
        fGoalDirection = arOther.fGoalDirection;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
    {
        CombatPathingSearchPolicyStandard::SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->SaveData(&fGoalDirection, sizeof(fGoalDirection), 0);
    }
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        CombatPathingSearchPolicyStandard::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadData(&fGoalDirection, sizeof(fGoalDirection));
    }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyWithdraw");
        return uiclassType;
    }

    float fGoalDirection;   // 0x18
};   // 0x20
