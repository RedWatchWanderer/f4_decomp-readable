// MovementTweenerOutputData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

namespace layout {
struct MovementTweenerOutputData
{
    ::NiPoint3 Velocity;   // 0x00
    ::NiPoint3 RotationSpeed;   // 0x0c
};   // 0x18
}
