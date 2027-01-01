// hknpMotionManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkArray_hknpMotion.h"
#include "layout/hknpMotionId.h"

namespace layout {
struct hknpMotionManager
{
    char pad00[0x8];
    hkArray_hknpMotion m_motions;   // 0x08
    char pad18[0x4];
    hknpMotionId m_firstFreeMotionId;   // 0x1c
    char pad20[0x28];
};   // 0x48
}
