// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterPlanarAngleCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af3490  gamebryo/corelibs/nimain/NiQuaternion.inl:220
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr {
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr

// @f4 0x142af34b0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float ISQRT_FACTOR_NiPSysEmitterPlanarAngleCtlr;

// Static initializer: derives a constant from the first value as scale / (sqrt(v) * v) times the second value.
void init_ISQRT_FACTOR_NiPSysEmitterPlanarAngleCtlr()
{
    float value = 0.959066f;
    ISQRT_FACTOR_NiPSysEmitterPlanarAngleCtlr = -0.5f / (sqrtf(value) * value) * 1.000311f;
}
