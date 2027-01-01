// CombatPathingSearchPolicyStandard: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class CombatNavmeshSearch;
class CombatPathingRequest;

namespace layout {
struct CombatPathingSearchPolicyStandard
{
    ::CombatNavmeshSearch* pSearch;   // 0x00
    ::CombatPathingRequest* pRequest;   // 0x08
    bool bBackwardSearch;   // 0x10
    bool bLargeActor;   // 0x11
    bool bCanWalk;   // 0x12
    bool bCanSwim;   // 0x13
    bool bCanFloat;   // 0x14
    char pad15[0x3];
};   // 0x18
}
