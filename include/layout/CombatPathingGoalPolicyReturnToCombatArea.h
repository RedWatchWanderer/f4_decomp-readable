// CombatPathingGoalPolicyReturnToCombatArea: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "layout/BSFastNavmeshTriLocation.h"
#include "layout/NiPointer_CombatArea.h"

class CombatNavmeshSearch;

namespace layout {
struct CombatPathingGoalPolicyReturnToCombatArea
{
    ::CombatNavmeshSearch* pSearch;   // 0x00
    BSFastNavmeshTriLocation Goal;   // 0x08
    NiPointer_CombatArea spCombatArea;   // 0x28
    ::NiPoint3 GoalLocation;   // 0x30
    char pad3c[0x4];
};   // 0x40
}
