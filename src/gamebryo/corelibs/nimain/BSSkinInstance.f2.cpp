// Functions of gamebryo/corelibs/nimain/BSSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142aef1d0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_BSSkinInstance;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_BSSkinInstance()
{
    float divisor = 0.959066f;
    float factor = 1.000311f;
    ISQRT_ADDITIVE_CONSTANT_BSSkinInstance = factor / sqrtf(divisor);
}

// @f4 0x142aef1f0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_BSSkinInstance;

void init_ISQRT_FACTOR_BSSkinInstance()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSSkinInstance = result;
}
