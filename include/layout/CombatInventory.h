// CombatInventory: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/CombatFlagsT_short.h"

class CombatController;

namespace layout {
struct BSTArray_EquipSlotData;

struct CombatInventory
{
    ::CombatController* pCombatController;   // 0x00
    char pad08[0xd8];
    const BSTArray_EquipSlotData* pEquipSlotArray;   // 0xe0
    char pade8[0x100];
    CombatFlagsT_short Flags;   // 0x1e8
    char pad1ea[0xe];
};   // 0x1f8
}
