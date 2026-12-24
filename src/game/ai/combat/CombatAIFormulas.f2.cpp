// Functions of game/ai/combat/CombatAIFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14123ba50
namespace ns_CombatAIFormulas_Interpolate_float_float_float_float_float {
// Maps value from [inMin, inMax] onto [outMin, outMax], clamping to the output range.
// src: reasoned name (a clamped linear range remap)
float MapRangeClamped(float value, float inMin, float inMax, float outMin, float outMax)
{
    float t = (value - inMin) / (inMax - inMin);
    if (t > 1.0f)
        t = 1.0f;
    else if (t < 0.0f)
        t = 0.0f;
    return (outMax - outMin) * t + outMin;
}
}   // namespace ns_CombatAIFormulas_Interpolate_float_float_float_float_float

// @f4 0x14123bad0
namespace ns_CombatAIFormulas_Interpolate_float_float_float_float_float_float_float {
extern float real_3f800000;

float CombatAIFormulas_Interpolate_float_float_float_float_float_float_float(float value, float lowBound, float midBound, float highBound,
                    float lowResult, float midResult, float highResult)
{
    float factor;

    if (value > midBound)
    {
        factor = (value - midBound) / (highBound - midBound);
        if (factor > real_3f800000)
            factor = real_3f800000;
        else if (factor < 0.0f)
            factor = 0.0f;
        return (highResult - midResult) * factor + midResult;
    }
    else
    {
        factor = (value - lowBound) / (midBound - lowBound);
        if (factor > real_3f800000)
            factor = real_3f800000;
        else if (factor < 0.0f)
            factor = 0.0f;
        return (midResult - lowResult) * factor + lowResult;
    }
}
}   // namespace ns_CombatAIFormulas_Interpolate_float_float_float_float_float_float_float
