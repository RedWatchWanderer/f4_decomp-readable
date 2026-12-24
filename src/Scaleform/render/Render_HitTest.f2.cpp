// Functions of Scaleform/render/Render_HitTest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142397920
namespace ns_Scaleform_Render_Math2D_LinePointDistanceAbs {
extern "C" float Scaleform_Render_Math2D_LinePointDistance_float_float_float_float_float_float(float a1, float a2, float a3, float a4, float a5, float a6);

// src: reasoned name — forwards the six values and returns the magnitude.
float Scaleform_Render_Math2D_LinePointDistanceAbs(float a1, float a2, float a3, float a4, float a5, float a6)
{
    float result = Scaleform_Render_Math2D_LinePointDistance_float_float_float_float_float_float(a1, a2, a3, a4, a5, a6);
    return fabsf(result);
}
}   // namespace ns_Scaleform_Render_Math2D_LinePointDistanceAbs
