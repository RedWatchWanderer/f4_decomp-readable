// bscoremath_constants.h: the mathematical constants of bscore/bscoremath.h (its functions are in shared/bscoremath.h). Angles are in radians.
// Every source file that includes this header has its own copy of the constants, and start-up functions that compute those which are made
// from other constants. They only appear when an object with a constructor stands before them in the file; else the compiler knows the values.
// src: PDB 1.10.155 (names and types); the values are those of the start-up functions
#pragma once
#include "f4_common.h"

const float PI = 3.14159265f;
const float DEG_TO_RAD = PI / 180.0f;

const float DEG_1 = DEG_TO_RAD;
const float DEG_5 = 5.0f * DEG_1;
const float DEG_10 = 10.0f * DEG_1;
const float DEG_15 = 15.0f * DEG_1;
const float DEG_30 = 30.0f * DEG_1;
const float DEG_45 = 45.0f * DEG_1;
const float DEG_60 = 60.0f * DEG_1;
const float DEG_75 = 75.0f * DEG_1;
const float DEG_90 = 90.0f * DEG_1;
const float DEG_120 = 120.0f * DEG_1;
const float DEG_135 = 135.0f * DEG_1;
const float DEG_150 = 150.0f * DEG_1;
const float DEG_180 = 180.0f * DEG_1;
const float DEG_270 = 270.0f * DEG_1;
const float DEG_360 = 360.0f * DEG_1;
