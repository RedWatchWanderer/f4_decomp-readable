// CombatBehaviorContextRangedMovement: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"

class BGSLoadFormBuffer;
class CombatTrackTargetAimController;

class CombatBehaviorContextRangedMovement : public CombatBehaviorContext<CombatBehaviorContextRangedMovement>
{
public:
    void Enter();
    void Exit();
    bool CheckOutOfRange();
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatTrackTargetAimController> spAimController;   // 0x0
};   // 0x8
