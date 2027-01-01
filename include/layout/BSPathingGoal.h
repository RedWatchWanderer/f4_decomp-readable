// BSPathingGoal: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "layout/BSPathingLocation.h"

namespace layout {
struct BSPathingGoal
{
    ::NiPoint3 TargetPoint;   // 0x00
    float fTargetAngleTolerance;   // 0x0c
    BSPathingLocation Location;   // 0x10
    float fZDelta;   // 0x40
    float fGoalRadius;   // 0x44
    float fNormalizedSpeedAtGoal;   // 0x48
    char pad4c[0x4];
};   // 0x50
}
