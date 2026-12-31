// Functions of bsmovie/win32/MoviePlayer_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142b38290  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_MoviePlayer_Win32;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_MoviePlayer_Win32()
{
    float divisor = 0.959066f;
    float factor = 1.000311f;
    ISQRT_ADDITIVE_CONSTANT_MoviePlayer_Win32 = factor / sqrtf(divisor);
}

// @f4 0x142b382b0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float ISQRT_FACTOR_MoviePlayer_Win32;

void init_ISQRT_FACTOR_MoviePlayer_Win32()
{
    float value = 0.959066f;
    float numerator = -0.5f;
    float denominator = sqrtf(value) * value;
    ISQRT_FACTOR_MoviePlayer_Win32 = (numerator / denominator) * 1.000311f;
}
