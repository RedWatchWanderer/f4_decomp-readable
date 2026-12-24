// Functions of gamebryo/corelibs/nimain/NiMath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141ba8930
namespace ns_NiFastATan2 {
extern float NI_HALF_PI_NiMath;

// A polynomial arc tangent of y/x, placed in the quadrant given by the signs of x and y.
float NiFastATan2(float x, float y)
{
    if (y == 0.0f && x == 0.0f) {
        return 0.0f;
    }
    float base = 0.0f;
    float ratio;
    if (fabsf(x) > fabsf(y)) {
        ratio = y / x;
        if (ratio > 0.0f) {
            base = NI_HALF_PI_NiMath;
        } else if (ratio < 0.0f) {
            base = -NI_HALF_PI_NiMath;
        } else {
            return x > 0.0f ? NI_HALF_PI_NiMath : -NI_HALF_PI_NiMath;
        }
    } else {
        ratio = x / y;
        if (ratio == 0.0f) {
            return y > 0.0f ? 0.0f : 3.14159274f;
        }
    }
    float square = ratio * ratio;
    float result = ((((square * 0.0208351f - 0.085133f) * square + 0.180141f) * square - 0.3302995f) * square + 0.999866f) * ratio;
    if (base != 0.0f) {
        result = base - result;
    }
    if (x < 0.0f && y < 0.0f) {
        result += -3.14159274f;
    }
    if (x > 0.0f && y < 0.0f) {
        result += 3.14159274f;
    }
    return result;
}
}   // namespace ns_NiFastATan2
