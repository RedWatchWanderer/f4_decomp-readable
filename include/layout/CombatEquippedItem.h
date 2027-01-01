// CombatEquippedItem: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AITimeStamp.h"
#include "layout/NiPointer_CombatInventoryItem.h"

namespace layout {
struct CombatEquippedItem
{
    NiPointer_CombatInventoryItem spItem;   // 0x00
    AITimeStamp fEquippedTimeStamp;   // 0x08
    char pad0c[0x4];
};   // 0x10
}
