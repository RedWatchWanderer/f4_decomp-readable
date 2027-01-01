// MovementData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct MovementData
{
    char pad00[0x20];
    float fMovementSpeed;   // 0x20
    char pad24[0xc];
};   // 0x30
}
