// PowerArmorModMenu: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/WorkbenchMenuBase_ModChoiceData.h"

namespace layout {
struct PowerArmorModMenu
{
    char pad00[0x2f0];
    bool bRepairing;   // 0x2f0
    char pad2f1[0x51f];
    WorkbenchMenuBase_ModChoiceData RepairData;   // 0x810
    char pad848[0x8];
};   // 0x850
}
