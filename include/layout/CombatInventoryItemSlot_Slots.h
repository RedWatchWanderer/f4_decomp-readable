// CombatInventoryItemSlot::Slots: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CombatInventoryItemSlot_Slots
{
    unsigned short usUsedSlots;   // 0x00
    unsigned short usRequiredSlots;   // 0x02
};   // 0x4
}
