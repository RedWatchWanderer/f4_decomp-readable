// TESGrass::GRASS_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct TESGrass_GRASS_DATA
{
    char pad00[0x4];
    unsigned short sDistanceFromWaterLevel;   // 0x04
    char pad06[0x1a];
};   // 0x20
}
