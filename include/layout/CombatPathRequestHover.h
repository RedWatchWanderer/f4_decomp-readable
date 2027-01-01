// CombatPathRequestHover: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_BSPathingGoal.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"

namespace layout {
struct CombatPathRequestHover
{
    BSTSmartPointer_CombatPathingRequest spRequest;   // 0x00
    BSTArray_BSPathingGoal DestinationArray;   // 0x08
};   // 0x20
}
