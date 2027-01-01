// BSPrecisionTimer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSPrecisionTimer
{
    __int64 iStartTime;   // 0x00
    __int64 iTargetTime;   // 0x08
};   // 0x10
}
