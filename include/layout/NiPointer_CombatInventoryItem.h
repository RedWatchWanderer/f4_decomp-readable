// NiPointer<CombatInventoryItem>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class CombatInventoryItem;

namespace layout {
struct NiPointer_CombatInventoryItem
{
    ::CombatInventoryItem* m_pObject;   // 0x00
};   // 0x8
}
