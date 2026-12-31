// Functions of bsmenu/win32/BSScaleformRenderer_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>

// @f4 0x142b14fb0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSScaleformRenderer_Win32;

void init_ISQRT_ADDITIVE_CONSTANT_BSScaleformRenderer_Win32()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSScaleformRenderer_Win32 = result;
}

// @f4 0x142b14fd0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_BSScaleformRenderer_Win32;

void init_ISQRT_FACTOR_BSScaleformRenderer_Win32()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSScaleformRenderer_Win32 = result;
}
