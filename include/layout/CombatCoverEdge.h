// CombatCoverEdge: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "layout/BSNavmeshEdgeHandle.h"

namespace layout {
struct CombatCoverEdge
{
    BSNavmeshEdgeHandle hEdge;   // 0x00
    ::NiPoint3 VertexArray[2];   // 0x18
    ::NiPoint3 Normal;   // 0x30
    ::NiPoint3 EdgeVector;   // 0x3c
    float fLength;   // 0x48
    unsigned int uiCoverKey;   // 0x4c
    unsigned short usCoverEdgeIndexArray[2];   // 0x50
    char pad54[0x4];
};   // 0x58
}
