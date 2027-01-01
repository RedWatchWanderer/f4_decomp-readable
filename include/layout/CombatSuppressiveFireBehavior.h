// CombatSuppressiveFireBehavior: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/CombatFlagsT_int.h"

namespace layout {
struct CombatSuppressiveFireBehavior
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x24];
    CombatFlagsT_int Flags;   // 0x30
    char pad34[0x4];
};   // 0x38
}
