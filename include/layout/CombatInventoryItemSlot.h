// CombatInventoryItemSlot: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/CombatInventoryItemSlot_Slots.h"

class BGSEquipSlot;

namespace layout {
struct CombatInventoryItemSlot
{
    const ::BGSEquipSlot* pEquipSlot;   // 0x00
    CombatInventoryItemSlot_Slots Slot;   // 0x08
    char pad0c[0x4];
};   // 0x10
}
