// CombatPathingGoalPolicyFindCover: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_CombatCoverSearch.h"

class CombatNavmeshSearch;

namespace layout {
struct CombatPathingGoalPolicyFindCover
{
    ::CombatNavmeshSearch* pSearch;   // 0x00
    NiPointer_CombatCoverSearch spCoverSearch;   // 0x08
};   // 0x10
}
