// InventoryUserUIInterface: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_InventoryUserUIInterfaceEntry.h"

namespace layout {
struct InventoryUserUIInterface
{
    char pad00[0x60];
    BSTArray_InventoryUserUIInterfaceEntry StackedEntriesA;   // 0x60
    bool bEntriesInvalid;   // 0x78
    char pad79[0x7];
};   // 0x80
}
