// Functions of bsshader/ImageSpaceEffectNoise in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428d6360
namespace ns_ImageSpaceEffectNoise_Gain {
// src: reasoned name — evaluates the transfer curve.
float ImageSpaceEffectNoise_Gain(void* unused, float x, float value)
{
    if (x < 0.001f)
        return 0.0f;

    if (x > 0.999f)
        return 1.0f;

    float exponent = logf(1.0f - value) * -1.442695f;

    if (x < 0.5f)
    {
        x *= 2.0f;
        return powf(x, exponent) * 0.5f;
    }

    float base = (1.0f - x) * 2.0f;
    return 1.0f - powf(base, exponent) * 0.5f;
}
}   // namespace ns_ImageSpaceEffectNoise_Gain
