// CombatPathingGoalPolicyFindAttackLocation: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "Actor.h"
#include "BSTHashMap.h"
#include "combat/CombatAimController.h"
#include "combat/CombatNavmeshSearchNode.h"
#include "combat/CombatPathingGoalPolicy.h"
#include "combat/CombatPathingGoalPolicyLocation.h"
#include "combat/CombatRange.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"

class Actor;
class CombatNavmeshSearch;
class NiPoint3;

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicyLocation
{
public:
    enum GOAL_INDEX
    {
        CHECK_RANGE,
        CHECK_AIM,
    };

    CombatPathingGoalPolicyFindAttackLocation(CombatAimController *, const CombatRange &, const CombatRange &);
    CombatPathingGoalPolicyFindAttackLocation();
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &);
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const;
    float GetHeuristic(const CombatNavmeshSearchNode &) const;
    bool GetGoalLocation(NiPoint3 &);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
    {
        CombatObject::Save(apSaveGameBuffer, spAimController);
        OptimalRange.SaveGame(apSaveGameBuffer);
        MaximumRange.SaveGame(apSaveGameBuffer);
    }
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
    {
        spAimController = static_cast<CombatAimController *>(CombatObject::Load(apLoadGameBuffer));
        OptimalRange.LoadGame(apLoadGameBuffer);
        MaximumRange.LoadGame(apLoadGameBuffer);
    }
    void operator=(const CombatPathingGoalPolicyFindAttackLocation &);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindAttackLocation");
        return uiclassType;
    }
protected:
    unsigned int CalculateKey(const NiPoint3 &);

public:
    NiPointer<CombatAimController> spAimController;   // 0x28
    CombatRange OptimalRange;   // 0x30
    CombatRange MaximumRange;   // 0x38
    NiPointer<Actor> spAttacker;   // 0x40
    NiPointer<Actor> spTarget;   // 0x48
    NiPoint3 LOSLocationOffset;   // 0x50
    NiPoint3 GoalLocation;   // 0x5c
    BSTHashMap<unsigned int, CombatNavmeshSearchNode> NodeMap;   // 0x68
};   // 0x98
