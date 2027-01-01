// CombatPathBuilder: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_BSPathingSolution.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"

namespace layout {
struct CombatPathBuilder
{
    char pad00[0x8];
    BSTSmartPointer_CombatPathingRequest spRequest;   // 0x08
    BSTSmartPointer_BSPathingSolution spSolution;   // 0x10
    char pad18[0x30];
    int eState;   // 0x48
    unsigned int uiStage;   // 0x4c
    char pad50[0x30];
};   // 0x80
}
