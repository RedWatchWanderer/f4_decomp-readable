#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class BGSLoadGameBuffer;
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);
};
