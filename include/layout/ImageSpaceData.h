// ImageSpaceData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ImageSpaceModData.h"

namespace layout {
struct ImageSpaceData
{
    char pad00[0x58];
    ImageSpaceModData kModData;   // 0x58
    char pada8[0x8];
};   // 0xb0
}
