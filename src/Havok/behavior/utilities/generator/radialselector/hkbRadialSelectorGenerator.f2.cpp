// Functions of Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkbRadialSelectorGenerator.h"

// @f4 0x141f53f80  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:367

float hkbRadialSelectorGenerator::computeFractionOfInterval(float angle, float minAngle, float maxAngle)
{
    if (minAngle == maxAngle)
    {
        if (angle == minAngle)
            return 0.0f;
        return -1.0f;
    }
    if (minAngle > maxAngle)
    {
        maxAngle += 6.2831855f;
        if (angle < minAngle)
            angle += 6.2831855f;
    }
    return (angle - minAngle) / (maxAngle - minAngle);
}
