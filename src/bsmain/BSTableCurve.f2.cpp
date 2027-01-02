// Functions of bsmain/BSTableCurve in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "types/BSTableCurve.h"
#include "shared/bscoremath.h"

// @f4 0x141d09570  bsmain/BSTableCurve.cpp:135
inline float FloatTrim(float afVal) { return static_cast<float>(static_cast<int>(afVal)); }
inline float FloatFloor(float afVal)
{
    float fTrim = FloatTrim(afVal);
    if (afVal - fTrim < 0.0f)
        return fTrim - 1.0f;
    return fTrim;
}


// src: PC_PDB_2019 0x141d09570
float BSTableCurve::GetSample(float afWeight) const
{
    BSClamp(afWeight, 0.0f, 1.0f);
    if (afWeight == 1.0f)
        return pfTableA[uiTableSize - 1];
    const float findex = static_cast<float>(uiTableSize - 1) * afWeight;
    const float fFloor = FloatFloor(findex);
    const unsigned int uiIndex = static_cast<unsigned int>(findex);
    const float finterp = findex - fFloor;
    const float fLow = pfTableA[uiIndex];
    return (pfTableA[uiIndex + 1] - fLow) * finterp + fLow;
}
