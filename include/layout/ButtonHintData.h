// ButtonHintData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ButtonHintData
{
    char pad00[0x91];
    bool bButtonDisabled;   // 0x91
    bool bSecondaryButtonDisabled;   // 0x92
    bool bButtonVisible;   // 0x93
    char pad94[0x4];
};   // 0x98
}
