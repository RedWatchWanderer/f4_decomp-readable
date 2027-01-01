// CombatCoverLocation: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/CombatCoverEdge.h"

namespace layout {
struct CombatCoverLocation
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    CombatCoverEdge CoverEdge;   // 0x10
    char pad68[0x58];
};   // 0xc0
}
