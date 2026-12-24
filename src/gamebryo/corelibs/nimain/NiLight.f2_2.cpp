// Functions of gamebryo/corelibs/nimain/NiLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142aef270
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiLight {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiLight;

void init_ISQRT_ADDITIVE_CONSTANT_NiLight()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiLight = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiLight

// @f4 0x142aef290
namespace ns_init_ISQRT_FACTOR_NiLight {
extern float real_3f758559;
extern float real_bf000000;
extern float real_3f800a31;
extern float ISQRT_FACTOR_NiLight;

void init_ISQRT_FACTOR_NiLight()
{
    ISQRT_FACTOR_NiLight = real_bf000000 / (sqrtf(real_3f758559) * real_3f758559) * real_3f800a31;
}
}   // namespace ns_init_ISQRT_FACTOR_NiLight
