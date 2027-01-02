// CombatPathingGoalPolicyFlank: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatFlankingSearchData.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingGoalPolicyFindTargetLocation.h"
#include "NiPointer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatNavmeshSearchNode;
class CombatTargetLocationSearch;
class NiPoint3;

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicyFlank(CombatFlankingSearchData *, CombatTargetLocationSearch *);
    CombatPathingGoalPolicyFlank() {}
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
    {
        CombatPathingGoalPolicyFindTargetLocation::SaveGame(apSaveGameBuffer);
        CombatObject::Save(apSaveGameBuffer, spSearchData);
    }
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatFlankingSearchData *>(CombatObject::Load(apLoadGameBuffer));
    }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFlank");
        return uiclassType;
    }

    NiPointer<CombatFlankingSearchData> spSearchData;   // 0x30
};   // 0x38
