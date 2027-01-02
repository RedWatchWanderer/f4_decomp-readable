// CombatPathingGoalPolicyDistract: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatFlankingSearchData.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingGoalPolicyLocation.h"
#include "NiPointer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicyLocation
{
public:
    CombatPathingGoalPolicyDistract(CombatFlankingSearchData *);
    CombatPathingGoalPolicyDistract() {}
    void Setup(CombatNavmeshSearch *);
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &) const;
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
    {
        CombatObject::Save(apSaveGameBuffer, spSearchData);
    }
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        spSearchData = static_cast<CombatFlankingSearchData *>(CombatObject::Load(apLoadGameBuffer));
    }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyDistract");
        return uiclassType;
    }

    NiPointer<CombatFlankingSearchData> spSearchData;   // 0x28
};   // 0x30
