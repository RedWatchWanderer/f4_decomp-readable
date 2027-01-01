// MovementControllerNPC: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct MovementControllerNPC
{
    char pad00[0x198];
    int eMovementType;   // 0x198
    char pad19c[0xc];
};   // 0x1a8
}
