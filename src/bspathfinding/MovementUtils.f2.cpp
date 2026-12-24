// Functions of bspathfinding/MovementUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1424e9a20
namespace ns_MovementUtils_ComputeRotationFromDelta_float_float_float {
// MovementUtils_ComputeRotationFromDelta_float_float_float: 152 bytes.
// Real name (PC_PDB_2019): MovementUtils::ComputeRotationFromDelta
// Declaration: float MovementUtils::ComputeRotationFromDelta(float afCurrentAngle, float afTargetAngle, float afTimeDelta)
// Decorated: ?ComputeRotationFromDelta@MovementUtils@@YAMMMM@Z
// Original source file: BSPathfinding/MovementUtils.cpp
// Tag it: // src: PC_PDB_2019 0x1424e9a20
// Read it with `python3 f4check.py --disasm 0x1424e9a20` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace MovementUtils {

// src: PC_PDB_2019 0x1424e9a20
// Turn speed needed to go from the current angle to the target angle (wrapped to [-PI, PI]) within afTimeDelta.
float ComputeRotationFromDelta(float afCurrentAngle, float afTargetAngle, float afTimeDelta)
{
    if (afTimeDelta > 0.0f) {
        float fDelta = afTargetAngle - afCurrentAngle;
        if (fDelta > 3.1415927f) {
            fDelta = fmodf(fDelta - -3.1415927f, 6.2831855f) - 3.1415927f;
        } else if (fDelta < -3.1415927f) {
            fDelta = fmodf(fDelta - -3.1415927f, 6.2831855f) + 3.1415927f;
        }
        return fDelta / afTimeDelta;
    }
    return 0.0f;
}

}  // namespace MovementUtils
}   // namespace ns_MovementUtils_ComputeRotationFromDelta_float_float_float

// @f4 0x1424e9fc0
namespace ns_MovementUtils_ComputePitchFromVector {
// Returns the elevation angle of a direction: atan2 of its z against the length of its x/y part.
float MovementUtils_ComputePitchFromVector(const float* direction)
{
    return atan2f(direction[2], sqrtf(direction[0] * direction[0] + direction[1] * direction[1]));
}
}   // namespace ns_MovementUtils_ComputePitchFromVector

// @f4 0x1424e9ff0
namespace ns_MovementUtils_ComputeHeadingOffsetBetweenVectors {
extern "C" float atan2f_2(float y, float x);
extern "C" float real_c0490fdb;
extern "C" float real_40c90fdb;
extern "C" float real_40490fdb;
extern "C" float real_c0c90fdb;

struct Vec2 {
    float x;
    float y;
};

extern "C" float MovementUtils_ComputeHeadingOffsetBetweenVectors(const Vec2* a, const Vec2* b)
{
    float angle = atan2f_2(b->x, b->y);
    float result = angle - atan2f_2(a->x, a->y);
    if (result < real_c0490fdb) {
        result += real_40c90fdb;
    }
    if (result > real_40490fdb) {
        result += real_c0c90fdb;
    }
    return result;
}
}   // namespace ns_MovementUtils_ComputeHeadingOffsetBetweenVectors
