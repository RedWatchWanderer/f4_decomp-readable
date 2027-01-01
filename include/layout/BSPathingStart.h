// BSPathingStart: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPathingLocation.h"

namespace layout {
struct BSPathingStart
{
    BSPathingLocation Location;   // 0x00
    float Tangent;   // 0x30
    char pad34[0x4];
};   // 0x38
}
