// hkbBlendCurveUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkbBlendCurveUtils
{
public:
    // src: PC_PDB_2019
    enum BlendCurve
    {
        BLEND_CURVE_SMOOTH,
        BLEND_CURVE_LINEAR,
        BLEND_CURVE_LINEAR_TO_SMOOTH,
        BLEND_CURVE_SMOOTH_TO_LINEAR,
    };

    static float evaluateBlendCurve(int, float);
    static float computeFractionOfRemaining(int, float, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x1
