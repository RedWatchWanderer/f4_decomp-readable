// BSNavmeshEdgeHandle: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BSNavmeshInfo;

namespace layout {
struct BSNavmeshEdgeHandle
{
    ::BSNavmeshInfo* pNavMeshInfo;   // 0x00
    unsigned short usTriangle;   // 0x08
    char pad0a[0x6];
    int iEdgeIndex;   // 0x10
    char pad14[0x4];
};   // 0x18
}
