// GridCellArray: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

struct GridCell;

namespace layout {
struct GridCellArray
{
    char pad00[0x10];
    unsigned int iDimension;   // 0x10
    char pad14[0x4];
    ::GridCell* pGridCellA;   // 0x18
    char pad20[0x48];
};   // 0x68
}
