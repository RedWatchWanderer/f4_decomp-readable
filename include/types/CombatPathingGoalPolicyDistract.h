// CombatPathingGoalPolicyDistract: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/CombatPathingGoalPolicyLocation.h"

class BGSLoadGameBuffer;
class CombatFlankingSearchData;
class CombatNavmeshSearchNode;

class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicyLocation
{
public:
    int IsGoal(const CombatNavmeshSearchNode &);
    void LoadGame(BGSLoadGameBuffer *);

    NiPointer<CombatFlankingSearchData> spSearchData;   // 0x28
};   // 0x30
