// TESRegionObject::REGION_OBJECT_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct TESRegionObject_REGION_OBJECT_DATA
{
    float fDensity;   // 0x00
    unsigned char cCluster;   // 0x04
    char pad05[0x3];
    unsigned short sParentRadius;   // 0x08
    unsigned short sGenerateNearRadius;   // 0x0a
    float fMinimumZ;   // 0x0c
    float fMaximumZ;   // 0x10
    char pad14[0x14];
    unsigned int dVertexColor;   // 0x28
};   // 0x2c
}
