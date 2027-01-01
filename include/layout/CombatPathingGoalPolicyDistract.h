// CombatPathingGoalPolicyDistract: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFastNavmeshTriLocation.h"
#include "layout/NiPointer_CombatFlankingSearchData.h"

class CombatNavmeshSearch;

namespace layout {
struct CombatPathingGoalPolicyDistract
{
    ::CombatNavmeshSearch* pSearch;   // 0x00
    BSFastNavmeshTriLocation Goal;   // 0x08
    NiPointer_CombatFlankingSearchData spSearchData;   // 0x28
};   // 0x30
}
