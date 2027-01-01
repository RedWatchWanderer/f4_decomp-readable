// CombatPathDestinationLocation: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSWorldLocation.h"

namespace layout {
struct CombatPathDestinationLocation
{
    BGSWorldLocation Destination;   // 0x00
    float fRadius;   // 0x18
    char pad1c[0x4];
};   // 0x20
}
