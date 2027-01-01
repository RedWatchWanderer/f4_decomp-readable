// Functions of gamebryo/corelibs/niparticle/NiPSysInitialRotAngleCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af3880  gamebryo/corelibs/nimain/NiQuaternion.inl:220
// Reciprocal of the square root of a stored scale, cached back to a global.
// Original: dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT'. src: reasoned name - reads two globals, stores 1/sqrt(scale) into ISQRT_ADDITIVE_CONSTANT_NiPSysInitialRotAngleCtlr.
extern float ISQRT_ADDITIVE_CONSTANT_NiPSysInitialRotAngleCtlr;

void ComputeInverseSquareRoot()
{
    ISQRT_ADDITIVE_CONSTANT_NiPSysInitialRotAngleCtlr = 1.000311f / sqrtf(0.959066f);
}

// @f4 0x142af38a0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiPSysInitialRotAngleCtlr;

void init_ISQRT_FACTOR_NiPSysInitialRotAngleCtlr()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysInitialRotAngleCtlr = result;
}
