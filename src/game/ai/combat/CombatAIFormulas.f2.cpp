// Functions of game/ai/combat/CombatAIFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/CombatAIFormulas.h"

// @f4 0x14123ba50  game/ai/combat/CombatAIFormulas.cpp:138
// Maps value from [inMin, inMax] onto [outMin, outMax], clamping to the output range.
// src: PDB 1.10.155 name CombatAIFormulas::Interpolate; description (ours): (a clamped linear range remap)
float CombatAIFormulas_Interpolate(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin, float afOutputRangeMax)
{
    float finputRangeValue = (afValue - afInputRangeMin) / (afInputRangeMax - afInputRangeMin);
    if (finputRangeValue > 1.0f)
        finputRangeValue = 1.0f;
    else if (finputRangeValue < 0.0f)
        finputRangeValue = 0.0f;
    return (afOutputRangeMax - afOutputRangeMin) * finputRangeValue + afOutputRangeMin;
}

// @f4 0x14123bad0  game/ai/combat/CombatAIFormulas.cpp:169

float CombatAIFormulas::Interpolate(float afValue, float afMinValue, float afMidValue, float afMaxValue,
                    float afOutputRangeMin, float afOutputRangeMid, float afOutputRangeMax)
{
    float factor;

    if (afValue > afMidValue)
    {
        factor = (afValue - afMidValue) / (afMaxValue - afMidValue);
        if (factor > 1.0f)
            factor = 1.0f;
        else if (factor < 0.0f)
            factor = 0.0f;
        return (afOutputRangeMax - afOutputRangeMid) * factor + afOutputRangeMid;
    }
    else
    {
        factor = (afValue - afMinValue) / (afMidValue - afMinValue);
        if (factor > 1.0f)
            factor = 1.0f;
        else if (factor < 0.0f)
            factor = 0.0f;
        return (afOutputRangeMid - afOutputRangeMin) * factor + afOutputRangeMin;
    }
}
