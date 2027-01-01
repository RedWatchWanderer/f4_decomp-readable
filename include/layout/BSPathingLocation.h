// BSPathingLocation: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "layout/BSTSmartPointer_BSPathingCell.h"

class BSNavmeshInfo;

namespace layout {
struct BSTArray_BSNavmeshInfo;

struct BSPathingLocation
{
    ::NiPoint3 Location;   // 0x00
    char pad0c[0x4];
    const ::BSNavmeshInfo* pNavMesh;   // 0x10
    const BSTArray_BSNavmeshInfo* pNavMeshes;   // 0x18
    BSTSmartPointer_BSPathingCell spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
    char pad2c[0x4];
};   // 0x30
}
