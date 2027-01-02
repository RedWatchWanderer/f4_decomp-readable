// MovementDefines.h: limits that the movement code shares (bspathfinding/MovementDefines.h).
// src: PDB 1.10.155 (names, types and namespace); the values are those of the start-up functions
#pragma once
#include "bscoremath_constants.h"

namespace Movement {
namespace Constants {
const float fSmallAngleS = DEG_1;
const float fSmallAngleSpeedS = DEG_1;
const float fMaxAngleToConsiderForwardC = DEG_15;
}
}
