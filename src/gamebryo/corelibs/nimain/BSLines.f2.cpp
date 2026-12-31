// Functions of gamebryo/corelibs/nimain/BSLines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142b51490  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_BSLines;

void init_ISQRT_ADDITIVE_CONSTANT_BSLines()
{
    const float scaleSquared = 0.9590659737586975f;
    const float reference = 1.000311017036438f;
    ISQRT_ADDITIVE_CONSTANT_BSLines = reference / sqrtf(scaleSquared);
}

// @f4 0x142b514b0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_BSLines;

void init_ISQRT_FACTOR_BSLines()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSLines = result;
}
