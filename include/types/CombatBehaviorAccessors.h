// CombatBehaviorAccessors: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CombatBehaviorThread;
class CombatBlackboard;
class CombatController;
class CombatInventory;
class CombatState;

class CombatBehaviorAccessors
{
public:
    static CombatBehaviorThread *GetThread();
    static CombatController *GetCombatController();
    static CombatState *GetCombatState();
    static CombatInventory *GetCombatInventory();
    static CombatBlackboard *GetCombatBlackboard();
    static void SetFailed(bool);
    static void Fail();
};   // 0x1
