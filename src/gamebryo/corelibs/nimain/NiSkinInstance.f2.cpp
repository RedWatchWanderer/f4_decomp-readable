// Functions of gamebryo/corelibs/nimain/NiSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142aefcd0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiSkinInstance {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiSkinInstance;

void init_ISQRT_ADDITIVE_CONSTANT_NiSkinInstance()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiSkinInstance = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiSkinInstance

// @f4 0x142aefcf0
namespace ns_init_ISQRT_FACTOR_NiSkinInstance {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiSkinInstance;

void init_ISQRT_FACTOR_NiSkinInstance()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiSkinInstance = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiSkinInstance
