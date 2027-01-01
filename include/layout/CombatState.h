// CombatState: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_CombatThreat.h"
#include "layout/BSTArray_CombatUnreachableTarget.h"
#include "layout/BSTArray_UnreachableLocation.h"

class CombatController;

namespace layout {
struct CombatState
{
    BSTArray_CombatUnreachableTarget UnreachableTargetArray;   // 0x00
    ::CombatController* pCombatController;   // 0x18
    char pad20[0x4f];
    unsigned char cCurrentConfidence;   // 0x6f
    char pad70[0x10];
    BSTArray_CombatThreat AnticipatedThreatArray;   // 0x80
    BSTArray_UnreachableLocation UnreachableLocations;   // 0x98
    char padb0[0x10];
};   // 0xc0
}
