// BShkbUtils::SavedPoseMatchingGenData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BShkbUtils_SavedPoseMatchingGenData
{
    int iCurrentMatch;   // 0x00
    int iBestMatch;   // 0x04
    float fTimeSinceBetterMatch;   // 0x08
    float fError;   // 0x0c
    char pad10[0x4];
};   // 0x14
}
