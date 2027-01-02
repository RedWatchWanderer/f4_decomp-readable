// CombatPathingGoalPolicyReturnToCombatArea: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatArea.h"
#include "combat/CombatPathingGoalPolicyLocation.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyReturnToCombatArea : public CombatPathingGoalPolicyLocation
{
public:
    CombatPathingGoalPolicyReturnToCombatArea(CombatArea *apCombatArea = nullptr) : spCombatArea(apCombatArea) {}
    bool IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    void Setup(CombatNavmeshSearch *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyReturnToCombatArea");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        spCombatArea = static_cast<CombatArea *>(CombatObject::Load(apLoadGameBuffer));
        apLoadGameBuffer->LoadData(&GoalLocation, sizeof(GoalLocation));
    }

    NiPointer<CombatArea> spCombatArea;   // 0x28
    NiPoint3 GoalLocation;   // 0x30
};   // 0x40
