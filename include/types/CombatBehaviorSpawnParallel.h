// CombatBehaviorSpawnParallel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatBehaviorParallel.h"

class CombatBehaviorSpawnParallel : public CombatBehaviorParallel
{
public:
    void Enter();

    unsigned int uiCount;   // 0x20
};   // 0x28
