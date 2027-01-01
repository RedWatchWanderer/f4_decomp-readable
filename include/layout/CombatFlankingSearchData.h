// CombatFlankingSearchData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CombatFlankingSearchData
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x38];
    float fGoalAngle;   // 0x44
    char pad48[0x18];
};   // 0x60
}
