// Functions of lib/TheGame/AppPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142a9e060  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_AppPCH;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_AppPCH()
{
    float divisor = 0.959066f;
    float factor = 1.000311f;
    ISQRT_ADDITIVE_CONSTANT_AppPCH = factor / sqrtf(divisor);
}

// @f4 0x142a9e080  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float ISQRT_FACTOR_AppPCH;

void init_ISQRT_FACTOR_AppPCH()
{
    float value = 0.959066f;
    float numerator = -0.5f;
    float denominator = sqrtf(value) * value;
    ISQRT_FACTOR_AppPCH = (numerator / denominator) * 1.000311f;
}
