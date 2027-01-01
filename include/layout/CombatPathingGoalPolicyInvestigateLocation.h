// CombatPathingGoalPolicyInvestigateLocation: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/CombatPathingGoalPolicyLocation.h"
#include "layout/NiPointer_CombatCoverSearch.h"

class CombatNavmeshSearch;

namespace layout {
struct CombatPathingGoalPolicyInvestigateLocation
{
    ::CombatNavmeshSearch* pSearch;   // 0x00
    NiPointer_CombatCoverSearch spCoverSearch;   // 0x08
    CombatPathingGoalPolicyLocation GoalLocation;   // 0x10
    float fLOSDistance;   // 0x38
    char pad3c[0x4];
};   // 0x40
}
