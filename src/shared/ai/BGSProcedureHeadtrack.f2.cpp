// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1400119b0
namespace ns_GetAngleDelta_BGSProcedureHeadtrack {
extern float real_c0490fdb;
extern float TWOPI_BGSProcedureHeadtrack;
extern float real_40490fdb;
float GetAngleDelta_BGSProcedureHeadtrack(float a, float b, float* sign) {
    float x = b - a;
    *sign = 0.0f;
    if (x == 0.0f)
        return x;
    *sign = 1.0f;
    if (x < 0.0f) {
        if (x > real_c0490fdb) {
            *sign = -1.0f;
            return -x;
        }
        return x + 6.2831854820251465f;
    }
    if (x > real_40490fdb) {
        float r = TWOPI_BGSProcedureHeadtrack - x;
        *sign = -1.0f;
        return r;
    }
    return x;
}
}   // namespace ns_GetAngleDelta_BGSProcedureHeadtrack

// @f4 0x140012970
namespace ns_abs {
// Absolute value of a float.
float abs_float(float value)
{
    return fabsf(value);
}
}   // namespace ns_abs
