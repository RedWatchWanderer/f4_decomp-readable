// CombatTargetLocationSearch: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_CombatTargetLocationData.h"

namespace layout {
struct CombatTargetLocationSearch
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x24];
    BSTArray_CombatTargetLocationData GoalLocationArray;   // 0x30
    char pad48[0x24];
    unsigned int uiGoalLocationIndex;   // 0x6c
    char pad70[0x8];
};   // 0x78
}
