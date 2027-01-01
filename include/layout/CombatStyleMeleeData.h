// CombatStyleMeleeData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CombatStyleMeleeData
{
    char pad00[0x24];
    float fAttackWhenIncapacitatedMult;   // 0x24
};   // 0x28
}
