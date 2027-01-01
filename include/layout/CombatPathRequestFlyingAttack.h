// CombatPathRequestFlyingAttack: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"

namespace layout {
struct CombatPathRequestFlyingAttack
{
    BSTSmartPointer_CombatPathingRequest spRequest;   // 0x00
    BSPointerHandle_TESObjectREFR hTarget;   // 0x08
    char pad0c[0x4];
};   // 0x10
}
