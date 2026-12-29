// CombatBehaviorRepeat: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "types/CombatBehaviorBranch.h"

class BGSLoadFormBuffer;

class CombatBehaviorRepeat : public CombatBehaviorBranch
{
public:
    void Enter();
    void Update();
    void LoadGame(BGSLoadFormBuffer *);

    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0x0
    float fRepeatTime;   // 0x4
    AITimer RepeatTimer;   // 0x8
};   // 0x10
