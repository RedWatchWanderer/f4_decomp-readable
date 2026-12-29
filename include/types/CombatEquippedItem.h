// CombatEquippedItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "NiPointer.h"

class CombatInventoryItem;

class CombatEquippedItem
{
public:
    NiPointer<CombatInventoryItem> spItem;   // 0x0
    AITimeStamp fEquippedTimeStamp;   // 0x8
};   // 0x10
