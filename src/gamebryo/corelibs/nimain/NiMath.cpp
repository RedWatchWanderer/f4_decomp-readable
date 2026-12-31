// Functions of gamebryo/corelibs/nimain/NiMath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141ba8930  gamebryo/corelibs/nimain/NiMath.cpp:22
extern float NI_HALF_PI_NiMath;

// A polynomial arc tangent of y/x, placed in the quadrant given by the signs of x and y.
float NiFastATan2(float fY, float fX)
{
    if (fX == 0.0f && fY == 0.0f) {
        return 0.0f;
    }
    float fOffset = 0.0f;
    float ratio;
    if (fabsf(fY) > fabsf(fX)) {
        ratio = fX / fY;
        if (ratio > 0.0f) {
            fOffset = NI_HALF_PI_NiMath;
        } else if (ratio < 0.0f) {
            fOffset = -NI_HALF_PI_NiMath;
        } else {
            return fY > 0.0f ? NI_HALF_PI_NiMath : -NI_HALF_PI_NiMath;
        }
    } else {
        ratio = fY / fX;
        if (ratio == 0.0f) {
            return fX > 0.0f ? 0.0f : 3.14159274f;
        }
    }
    float fZ2 = ratio * ratio;
    float result = ((((fZ2 * 0.0208351f - 0.085133f) * fZ2 + 0.180141f) * fZ2 - 0.3302995f) * fZ2 + 0.999866f) * ratio;
    if (fOffset != 0.0f) {
        result = fOffset - result;
    }
    if (fY < 0.0f && fX < 0.0f) {
        result += -3.14159274f;
    }
    if (fY > 0.0f && fX < 0.0f) {
        result += 3.14159274f;
    }
    return result;
}
