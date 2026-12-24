// Functions of gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af3b90
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysRadialFieldModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysRadialFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysRadialFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysRadialFieldModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysRadialFieldModifier

// @f4 0x142af3bb0
namespace ns_init_ISQRT_FACTOR_NiPSysRadialFieldModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysRadialFieldModifier;

void init_ISQRT_FACTOR_NiPSysRadialFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysRadialFieldModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysRadialFieldModifier
