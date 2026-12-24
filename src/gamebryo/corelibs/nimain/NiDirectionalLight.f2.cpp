// Functions of gamebryo/corelibs/nimain/NiDirectionalLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142aef530
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiDirectionalLight {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiDirectionalLight;

void init_ISQRT_ADDITIVE_CONSTANT_NiDirectionalLight()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiDirectionalLight = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiDirectionalLight

// @f4 0x142aef550
namespace ns_init_ISQRT_FACTOR_NiDirectionalLight {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiDirectionalLight;

void init_ISQRT_FACTOR_NiDirectionalLight()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiDirectionalLight = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiDirectionalLight
