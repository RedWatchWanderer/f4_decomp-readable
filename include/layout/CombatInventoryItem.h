// CombatInventoryItem: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSObjectInstance.h"
#include "layout/CombatFlagsT_int.h"
#include "layout/CombatInventoryItemSlot.h"

namespace layout {
struct CombatInventoryItem
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    BGSObjectInstance Item;   // 0x10
    char pad20[0x4];
    CombatFlagsT_int Flags;   // 0x24
    CombatInventoryItemSlot Slot;   // 0x28
};   // 0x38
}
