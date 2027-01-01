// ProcessLists: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ProcessLists
{
    char pad00[0x214];
    bool bRunSchedules;   // 0x214
    bool bRunMovement;   // 0x215
    bool bRunAnimations;   // 0x216
    char pad217[0x1];
};   // 0x218
}
