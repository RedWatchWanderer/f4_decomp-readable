// CombatStyleFlightData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CombatStyleFlightData
{
    char pad00[0x1c];
    float fFlyingAttackChance;   // 0x1c
};   // 0x20
}
