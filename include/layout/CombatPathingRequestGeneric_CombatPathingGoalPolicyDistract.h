// CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/CombatFlagsT_int.h"
#include "layout/CombatPathingGoalPolicyDistract.h"
#include "layout/CombatPathingSearchPolicyDistract.h"

namespace layout {
struct CombatPathingRequestGeneric_CombatPathingGoalPolicyDistract
{
    char pad00[0x144];
    CombatFlagsT_int Flags;   // 0x144
    char pad148[0x20];
    CombatPathingGoalPolicyDistract GoalData;   // 0x168
    CombatPathingSearchPolicyDistract SearchData;   // 0x198
};   // 0x1f0
}
