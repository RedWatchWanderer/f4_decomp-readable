// Functions of bsgraphics/BSGraphicsState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af67e0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSGraphicsState {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSGraphicsState;

void init_ISQRT_ADDITIVE_CONSTANT_BSGraphicsState()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSGraphicsState = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSGraphicsState

// @f4 0x142af6800
namespace ns_init_ISQRT_FACTOR_BSGraphicsState {
extern float ISQRT_FACTOR_BSGraphicsState;

void init_ISQRT_FACTOR_BSGraphicsState()
{
    const float exponentBase = 0.9590659737586975f;
    const float scale = 1.000311017036438f;
    ISQRT_FACTOR_BSGraphicsState = (-0.5f / (sqrtf(exponentBase) * exponentBase)) * scale;
}
}   // namespace ns_init_ISQRT_FACTOR_BSGraphicsState
