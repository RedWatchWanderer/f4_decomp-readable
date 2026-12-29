// Functions of bspathfinding/BSNavmeshGrid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <BSTArray.h>
#include <math.h>
#include "BSTArray_inst.h"

// @f4 0x14250c420
namespace ns_BSNavmeshGrid_GetTriangleData {
// src: PC_PDB_2019 0x14250c420
// BSPathfinding/BSNavmeshGrid.cpp


struct BSNavmeshGrid
{
    void GetTriangleData(const NiPoint3& aLoc, BSTArray<unsigned short, BSTArrayHeapAllocator> const*& apArray) const;

    unsigned int  iGridSize;          // +0x00
    float         fColumnSectionLen;  // +0x04
    float         fRowSectionLen;     // +0x08
    NiPoint3      GridBoundsMin;      // +0x0c
    NiPoint3      GridBoundsMax;      // +0x18
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;  // +0x28
};

void BSNavmeshGrid::GetTriangleData(const NiPoint3& aLoc, BSTArray<unsigned short, BSTArrayHeapAllocator> const*& apArray) const
{
    if (aLoc.x < GridBoundsMin.x || aLoc.x > GridBoundsMax.x ||
        aLoc.y < GridBoundsMin.y || aLoc.y > GridBoundsMax.y)
    {
        apArray = 0;
        return;
    }

    unsigned int iColumn = (unsigned int)floorf((aLoc.x - GridBoundsMin.x) / fColumnSectionLen);
    unsigned int iRow = (unsigned int)floorf((aLoc.y - GridBoundsMin.y) / fRowSectionLen);

    if (iColumn >= iGridSize)
        iColumn = iGridSize - 1;

    if (iRow >= iGridSize)
        iRow = iGridSize - 1;

    apArray = &GridData[iRow * iGridSize + iColumn];
}
}   // namespace ns_BSNavmeshGrid_GetTriangleData
