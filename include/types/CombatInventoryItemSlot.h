// CombatInventoryItemSlot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSEquipSlot;
class BGSSaveFormBuffer;

class CombatInventoryItemSlot
{
public:
    unsigned int GetSlotCount() const;
    void SaveGame(BGSSaveFormBuffer *) const;

    const BGSEquipSlot *pEquipSlot;   // 0x0
    __declspec(align(4)) uint8_t Slot[0x4];   // CombatInventoryItemSlot::Slots, 0x8
};   // 0x10
