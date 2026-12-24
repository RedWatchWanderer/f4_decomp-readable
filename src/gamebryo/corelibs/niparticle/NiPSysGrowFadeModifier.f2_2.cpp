// Functions of gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af3810
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier {
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier = factor / sqrtf(divisor);
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier

// @f4 0x142af3830
namespace ns_init_ISQRT_FACTOR_NiPSysGrowFadeModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysGrowFadeModifier;

void init_ISQRT_FACTOR_NiPSysGrowFadeModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysGrowFadeModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysGrowFadeModifier
