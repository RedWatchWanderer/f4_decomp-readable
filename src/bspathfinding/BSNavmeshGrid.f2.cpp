// Functions of bspathfinding/BSNavmeshGrid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <BSTArray.h>
#include <math.h>
#include "BSTArray_inst.h"
#include "types/BSNavmeshGrid.h"

// @f4 0x14250c420  bspathfinding/BSNavmeshGrid.cpp:57
// src: PC_PDB_2019 0x14250c420
// BSPathfinding/BSNavmeshGrid.cpp



void BSNavmeshGrid::GetTriangleData(const NiPoint3& aLoc, BSTArray<unsigned short, BSTArrayHeapAllocator> const*& apArray) const
{
    if (aLoc.x < GridBoundsMin.x || aLoc.x > GridBoundsMax.x ||
        aLoc.y < GridBoundsMin.y || aLoc.y > GridBoundsMax.y)
    {
        apArray = 0;
        return;
    }

    unsigned int icolumn = (unsigned int)floorf((aLoc.x - GridBoundsMin.x) / fColumnSectionLen);
    unsigned int irow = (unsigned int)floorf((aLoc.y - GridBoundsMin.y) / fRowSectionLen);

    if (icolumn >= iGridSize)
        icolumn = iGridSize - 1;

    if (irow >= iGridSize)
        irow = iGridSize - 1;

    apArray = &GridData[irow * iGridSize + icolumn];
}
