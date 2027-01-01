// CombatViewController: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/CombatFlagsT_int.h"

class CombatController;

namespace layout {
struct CombatViewController
{
    char pad00[0x20];
    ::CombatController* pCombatController;   // 0x20
    char pad28[0x4];
    CombatFlagsT_int Flags;   // 0x2c
};   // 0x30
}
