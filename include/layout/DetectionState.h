// DetectionState: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/DetectionLevels.h"

namespace layout {
struct DetectionState
{
    char pad00[0x4c];
    DetectionLevels DetectionLevel;   // 0x4c
    char pad50[0x8];
};   // 0x58
}
