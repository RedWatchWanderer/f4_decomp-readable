// BSFastNavmeshTriLocation: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSNavmesh;

namespace layout {
struct BSFastNavmeshTriLocation
{
    ::BSNavmesh* pNavMesh;   // 0x00
    unsigned short usTriangle;   // 0x08
    char pad0a[0x6];
    ::NiPoint3 Location;   // 0x10
    char pad1c[0x4];
};   // 0x20
}
