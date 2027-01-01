// TESObjectLAND: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct TESObjectLAND_LoadedLandData;

struct TESObjectLAND
{
    char pad00[0x40];
    TESObjectLAND_LoadedLandData* pLoadedData;   // 0x40
};   // 0x48
}
