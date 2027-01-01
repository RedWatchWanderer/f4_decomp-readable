// Movement::TypeData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Movement_MaxSpeeds.h"

namespace layout {
struct Movement_TypeData
{
    char pad00[0x8];
    Movement_MaxSpeeds DefaultData;   // 0x08
    float fFloatHeight;   // 0x78
    float fFlightAngleGain;   // 0x7c
};   // 0x80
}
