// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af33b0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterInitialRadiusCtlr;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterInitialRadiusCtlr()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterInitialRadiusCtlr = result;
}

// @f4 0x142af33d0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiPSysEmitterInitialRadiusCtlr;

void init_ISQRT_FACTOR_NiPSysEmitterInitialRadiusCtlr()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysEmitterInitialRadiusCtlr = result;
}
