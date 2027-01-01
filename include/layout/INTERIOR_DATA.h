// INTERIOR_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct INTERIOR_DATA
{
    char pad00[0x18];
    unsigned int iDirectionalZ;   // 0x18
    char pad1c[0x44];
    float fFogHeightRange;   // 0x60
    char pad64[0x4];
    unsigned int iFogColorHighFar;   // 0x68
    float fFogHighDensityScale;   // 0x6c
    float fFogNearColorScale;   // 0x70
    float fFogFarColorScale;   // 0x74
    float fFogHighNearColorScale;   // 0x78
    float fFogHighFarColorScale;   // 0x7c
    float fFogFarHeightMid;   // 0x80
    float fFogFarHeightRange;   // 0x84
    char pad88[0x4];
};   // 0x8c
}
