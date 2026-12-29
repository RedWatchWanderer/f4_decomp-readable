// CombatBehaviorContextBow: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/CombatBehaviorContext.h"

class BGSLoadFormBuffer;
class CombatProjectileAimController;

class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow>
{
public:
    bool DrawBow();
    void BowDrawn();
    bool ReleaseBow();
    void LowerBow();
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatProjectileAimController> spAimController;   // 0x0
    BGSEquipIndex EquipIndex;   // 0x8
};   // 0x10
