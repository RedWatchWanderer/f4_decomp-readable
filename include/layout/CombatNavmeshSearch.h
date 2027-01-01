// CombatNavmeshSearch: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"

class CombatPathBuilder;

namespace layout {
struct CombatNavmeshSearch
{
    char pad00[0x168];
    ::CombatPathBuilder* pBuilder;   // 0x168
    BSTSmartPointer_CombatPathingRequest spRequest;   // 0x170
    char pad178[0x58];
};   // 0x1d0
}
