// OBJ_TREE: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct OBJ_TREE
{
    float fTrunkFlexibility;   // 0x00
    float fBranchFlexibility;   // 0x04
    float fTrunkAmplitude;   // 0x08
    float fFrontAmplitude;   // 0x0c
    float fBackAmplitude;   // 0x10
    float fSideAmplitude;   // 0x14
    float fFrontFrequency;   // 0x18
    float fBackFrequency;   // 0x1c
    float fSideFrequency;   // 0x20
    float fLeafFlexibility;   // 0x24
    float fLeafAmplitude;   // 0x28
    float fLeafFrequency;   // 0x2c
};   // 0x30
}
