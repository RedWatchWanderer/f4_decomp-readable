// CombatPathingGoalPolicyCharge: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatChargingSearchData.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingGoalPolicyFindTargetLocation.h"
#include "NiPointer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatTargetLocationSearch;
class NiPoint3;

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicyCharge(CombatChargingSearchData *, CombatTargetLocationSearch *);
    CombatPathingGoalPolicyCharge() {}
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
    {
        CombatPathingGoalPolicyFindTargetLocation::SaveGame(apSaveGameBuffer);
        CombatObject::Save(apSaveGameBuffer, spSearchData);
    }
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatChargingSearchData *>(CombatObject::Load(apLoadGameBuffer));
    }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyCharge");
        return uiclassType;
    }

    NiPointer<CombatChargingSearchData> spSearchData;   // 0x30
};   // 0x38
