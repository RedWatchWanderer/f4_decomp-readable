// CombatBehaviorSearchInvestigateFromCover: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorIdle.h"

class CombatAimController;

class CombatBehaviorSearchInvestigateFromCover : public CombatBehaviorIdle
{
public:
    void Enter();

    NiPointer<CombatAimController> spAimController;   // 0x8
};   // 0x10
