// Functions of gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af2610  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSPSysHavokUpdateModifier;

// Sets the scale from the ratio of the reference length to the square root of the
// squared unit length.  Original: dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT'. src: reasoned name
void UpdateLengthScale()
{
    ISQRT_ADDITIVE_CONSTANT_BSPSysHavokUpdateModifier = 1.000311f / sqrtf(0.959066f);
}

// @f4 0x142af2630  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_BSPSysHavokUpdateModifier;

void init_ISQRT_FACTOR_BSPSysHavokUpdateModifier()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSPSysHavokUpdateModifier = result;
}
