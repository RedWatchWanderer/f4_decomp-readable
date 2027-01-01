// TESGrass: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"
#include "layout/TESGrass_GRASS_DATA.h"

namespace layout {
struct TESGrass
{
    char pad00[0x10];
    unsigned int iFormFlags;   // 0x10
    char pad14[0x5c];
    BSFixedString cModel;   // 0x70
    char pad78[0x20];
    TESGrass_GRASS_DATA Data;   // 0x98
};   // 0xb8
}
