// CombatBehaviorPursueTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class CombatPath;

class CombatBehaviorPursueTarget : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();

    NiPointer<CombatPath> spPath;   // 0x0
};   // 0x8
