// DetectionLevels: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct DetectionLevels
{
    short sVisualLevel;   // 0x00
    short sSoundLevel;   // 0x02
};   // 0x4
}
