// BSGraphics::RenderTargetManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSGraphics_RenderTargetManager
{
    char pad00[0xf88];
    float fDynamicWidthRatio;   // 0xf88
    float fDynamicHeightRatio;   // 0xf8c
    char padf90[0x8];
    float fRatioIncreasePerSeconds;   // 0xf98
    float fRatioDecreasePerSeconds;   // 0xf9c
    char padfa0[0x5];
    bool bFreezeResolution;   // 0xfa5
    bool bUpdateResolutionOnlyWhenMoving;   // 0xfa6
    char padfa7[0x19];
};   // 0xfc0
}
