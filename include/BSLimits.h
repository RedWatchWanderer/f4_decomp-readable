// BSLimits.h: the larger or smaller of two values, a value kept between two limits, and the square root
// src: PC_PDB_2019 (names and parameters)
#pragma once
#include <math.h>

inline float BSSqrt(float afValue) { return sqrt(afValue); }

template<class T> inline T BSMAX(T aFirst, T aSecond) { return aFirst > aSecond ? aFirst : aSecond; }
template<class T> inline T BSMIN(T aFirst, T aSecond) { return aFirst < aSecond ? aFirst : aSecond; }

template<class T> inline T BSLimit(T aValue, T aMin, T aMax)
{
    if (aValue > aMax)
        return aMax;
    if (aValue < aMin)
        return aMin;
    return aValue;
}

template<class T> inline void BSClamp(T& arValue, T aMin, T aMax)
{
    if (arValue > aMax)
        arValue = aMax;
    else if (arValue < aMin)
        arValue = aMin;
}
